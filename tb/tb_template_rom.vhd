--------------------------------------------------------------------------------
-- tb_template_rom.vhd
--
-- Self-checking testbench for rtl/template_rom.vhd. The expected bytes are read
-- independently from data/templates.mem with VHDL-93 textio (testbench-only
-- file I/O) and compared against the registered ROM output for every one of
-- the 51,200 addresses. Also checks reset, an out-of-range address and
-- spot values at the first/last locations.
--
-- VHDL-93: textio is confined to this testbench; SIM OK via failing assert.
--------------------------------------------------------------------------------

library ieee;
use ieee.std_logic_1164.all;
use ieee.numeric_std.all;
use std.textio.all;

library work;
use work.templates_pkg.all;

entity tb_template_rom is
  generic (
    ADDR_W  : natural := 16;
    MEM_FILE : string := "data/templates.mem"
  );
end entity tb_template_rom;

architecture sim of tb_template_rom is

  constant CLK_HALF : time := 5 ns;   -- 100 MHz
  constant MEM_DEPTH : natural := TEMPLATES_N * IMG_PIXELS;  -- 51,200
  constant MAX_ADDR  : natural := 2 ** ADDR_W - 1;          -- 65,535
  constant PATH_W    : natural := 256;

  subtype path_t is string(1 to PATH_W);

  signal clk    : std_logic := '0';
  signal rst    : std_logic := '0';
  signal addr   : std_logic_vector(ADDR_W - 1 downto 0) := (others => '0');
  signal dout   : std_logic_vector(PIXEL_W - 1 downto 0);

  -- ISE/ISim starts in the project's ise/ folder, GHDL in the repository root,
  -- so accept "name", "../name" and "../../name" -- first one that opens wins.
  --
  -- Two ISim quirks shaped this procedure:
  --   * It must be a procedure, not a function. ISim only resolves a relative
  --     path containing ".." when file_open runs in a procedure or a process
  --     body; the same open inside a function always fails, even when the file
  --     exists.
  --   * Every candidate gets its own file object. Reusing one object for
  --     several file_open calls makes ISim return status_error on the second
  --     attempt instead of actually probing that path.
  -- GHDL has neither quirk.
  procedure resolve_path (name : in string;
                          path : out path_t;
                          len  : out natural) is
    file p1 : text;
    file p2 : text;
    file p3 : text;
    variable s1 : file_open_status;
    variable s2 : file_open_status;
    variable s3 : file_open_status;
    variable found : boolean := false;
  begin
    assert name'length <= PATH_W
      report "tb_template_rom: path too long" severity failure;
    path := (others => ' ');
    len  := 0;

    file_open(s1, p1, name, read_mode);
    if s1 = open_ok then
      file_close(p1);
      path(1 to name'length) := name;
      len  := name'length;
      found := true;
    end if;

    if not found then
      file_open(s2, p2, "../" & name, read_mode);
      if s2 = open_ok then
        file_close(p2);
        path(1 to 3 + name'length) := "../" & name;
        len  := 3 + name'length;
        found := true;
      end if;
    end if;

    if not found then
      file_open(s3, p3, "../../" & name, read_mode);
      if s3 = open_ok then
        file_close(p3);
        path(1 to 6 + name'length) := "../../" & name;
        len  := 6 + name'length;
        found := true;
      end if;
    end if;

    assert found
      report "tb_template_rom: cannot open " & name severity failure;
  end procedure resolve_path;

  function hex_byte(s : string) return integer is
    function nibble(c : character) return integer is
    begin
      case c is
        when '0' to '9' => return character'pos(c) - character'pos('0');
        when 'A' to 'F' => return character'pos(c) - character'pos('A') + 10;
        when 'a' to 'f' => return character'pos(c) - character'pos('a') + 10;
        when others => return -1;
      end case;
    end function nibble;
  begin
    assert s'length >= 2
      report "tb_template_rom: short hex byte in " & MEM_FILE severity failure;
    return nibble(s(s'left)) * 16 + nibble(s(s'left + 1));
  end function hex_byte;

begin

  clk <= not clk after CLK_HALF;

  dut : entity work.template_rom(rtl)
    generic map (ADDR_W => ADDR_W)
    port map (clk => clk, rst => rst, addr_i => addr, dout_o => dout);

  p_check : process

    file f        : text;
    variable ln   : line;
    variable hs   : string(1 to 2);
    variable expected : integer := 0;
    variable got       : integer := 0;
    variable errors    : integer := 0;
    variable rpath     : path_t;
    variable rlen      : natural;

    procedure tick is
    begin
      wait until rising_edge(clk);
      wait for 1 ns;
    end procedure tick;

    procedure check_at(a : natural; exp : integer; tag : string) is
    begin
      addr <= std_logic_vector(to_unsigned(a, ADDR_W));
      tick;
      got := to_integer(unsigned(dout));
      if got /= exp then
        errors := errors + 1;
        if errors <= 8 then
          report "FAIL: " & tag & " addr " & integer'image(a) &
                 " got " & integer'image(got) & ", expected " & integer'image(exp)
            severity error;
        end if;
      end if;
    end procedure check_at;

  begin
    rst <= '1';
    tick;
    if to_integer(unsigned(dout)) /= 0 then
      report "FAIL: ROM output not cleared by synchronous reset" severity error;
      errors := errors + 1;
    end if;
    rst <= '0';

    resolve_path(MEM_FILE, rpath, rlen);
    file_open(f, rpath(1 to rlen), read_mode);
    for i in 0 to MEM_DEPTH - 1 loop
      exit when endfile(f);
      readline(f, ln);
      read(ln, hs);
      expected := hex_byte(hs);
      check_at(i, expected, "full memory sweep");
    end loop;
    file_close(f);

    -- Out-of-range addresses read as 0x00 (ADDR_W=16 covers 0..65535).
    check_at(MEM_DEPTH, 0, "out of range");
    check_at(MAX_ADDR, 0, "last address space location");

    -- Re-check the boundaries after the sweep (data must be reproducible).
    check_at(0, to_integer(unsigned(TEMPLATES(0)(0))), "first byte");
    check_at(256, to_integer(unsigned(TEMPLATES(1)(0))), "second template");
    check_at(MEM_DEPTH - 1,
             to_integer(unsigned(TEMPLATES(TEMPLATES_N - 1)(IMG_PIXELS - 1))),
             "last byte");

    assert errors = 0
      report "FAIL: template_rom mismatches = " & integer'image(errors)
      severity failure;
    report "PASS: template_rom swept " & integer'image(MEM_DEPTH) &
           " addresses against " & MEM_FILE & ", 0 mismatches"
      severity note;
    assert false report "SIM OK" severity failure;
    wait;
  end process p_check;

end architecture sim;
