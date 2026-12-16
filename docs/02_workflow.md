# 02 — How it works: from one image to a person ID

This document explains the whole project as a *process*: what data goes in,
which VHDL file does what, which function does what, why each number has the
value it has, how to verify it in ISE, and how to run it on the
Spartan-6 XC6SLX9.

It is the practical companion to `01_spec.md` (why this algorithm) and
`MANUAL.md` (full VHDL tutorial). Read this one when you want to *follow the
data through the hardware*.

---

## 0. The whole thing in one page

```
   ORL JPEG                 offline (Python)                on the FPGA
  ------------          -----------------------       --------------------------
   person 7,        ->  16x16 grayscale, 256 bytes ->  templates_pkg.vhd
   image 3              templates.mem                   (200 x 256 bytes of ROM)
                                                              |
                                                              v
  one 16x16 image  ->  start + 256 pixel bytes  ->  face_id_top
  (256 hex bytes)      (UART in the demo)             |
                                                      |  for each of the 200 templates:
                                                      |    SAD = sum |query[p] - tpl[t][p]|
                                                      |    keep the smallest SAD + its person
                                                      v
                                              person_id = 1..40
                                              best_distance = the SAD
```

One sentence: **the design computes, for every one of the 200 stored faces, the
sum of absolute pixel differences (SAD) against the incoming image, and outputs
the person who owns the smallest sum.**

The two numbers you will see in every result:

* `person_id` — 1…40, the answer;
* `best_distance` — the SAD of the winning template. Measured over the 200 test
  images it runs from **786** (best case) through a median of **3,812** to
  **7,072** (worst case); `0` only happens when you feed back one of the stored
  training images.

---

## 1. The data

### 1.1 Dataset

AT&T/ORL: 40 persons × 10 images, 92×112 grayscale. Images 1…5 of each person
are **training** (stored), images 6…10 are **held-out** (never stored). With
`K = 5` exemplars per person:

```
PERSONS      = 40
EXEMPLARS(K) = 5
TEMPLATES_N  = 40 * 5      = 200
IMG_SIZE     = 16          (16 x 16 pixels)
IMG_PIXELS   = 256
PIXEL_W      = 8           (one gray byte per pixel)
```

Template index → person: `person = t / 5 + 1` (t = 0…199). The generated
package provides the lookup table `PERSON_ID_OF_TEMPLATE(t)` so the hardware
never divides.

### 1.2 What a "16×16 image" looks like on disk

`data/test_images/s07_img06.txt` — exactly 256 lines, one hex byte each, raster
order (`index = y*16 + x`):

```
2E
32
3B
...
```

`data/templates.mem` — the same thing for all 200 templates, 51,200 lines, in
template order: template 0 pixels 0…255, template 1 pixels 0…255, …

`data/expected_labels.csv` — the ground truth for the 200 test images:

```
file,person_id
s01_img06.txt,1
...
s40_img10.txt,40
```

### 1.3 Generated VHDL

`rtl/templates_pkg.vhd` (identical copy in `data/`) is written by
`scripts/prepare_data.py`:

```vhdl
package templates_pkg is
  constant IMG_SIZE    : natural := 16;
  constant IMG_PIXELS  : natural := 256;
  constant PERSONS     : natural := 40;
  constant EXEMPLARS   : natural := 5;
  constant TEMPLATES_N : natural := 200;
  constant PIXEL_W     : natural := 8;
  constant PERSON_ID_W : natural := 6;

  type pixel_vector_t is array (natural range <>)
    of std_logic_vector(PIXEL_W - 1 downto 0);
  type template_array_t is array (natural range <>)
    of pixel_vector_t(0 to IMG_PIXELS - 1);
  type id_vector_t is array (natural range <>)
    of std_logic_vector(PERSON_ID_W - 1 downto 0);

  constant TEMPLATES : template_array_t(0 to TEMPLATES_N - 1) := (
    ( x"2E", x"32", ... 256 values ... ),   -- template 0
    ...
  );

  -- template index -> person (1..40): a constant lookup table, not a divider
  constant PERSON_ID_OF_TEMPLATE : id_vector_t(0 to TEMPLATES_N - 1) := (
    "000001", "000001", "000001", "000001", "000001",   -- templates 0..4  -> person 1
    "000010", ...                                       -- templates 5..9  -> person 2
  );
end package;
```

Three things worth noticing:

* the 2-D constant `TEMPLATES(t)(p)` — an array **of** arrays;
* the types are *unconstrained* (`natural range <>`), so a consumer can slice
  them freely;
* `PERSON_ID_OF_TEMPLATE` is a plain constant array indexed by the template
  number, so `PERSON_ID_OF_TEMPLATE(t)` in the RTL is an array read, not a
  division. (It is generated, so `K = 5` or `K = 7` costs the same.)

---

## 2. The algorithm

For a query image `q[0..255]` and template `t[0..255]`:

```
SAD(q, t) = Σ |q[p] - t[p]|        p = 0..255
winner    = argmin over all 200 templates
person_id = PERSON_ID_OF_TEMPLATE(winner)
```

Why this works: a face is mostly a smooth low-frequency pattern (where the
eyes, nose and mouth are dark/light), so the *sum of absolute differences*
already separates people well, and it needs only subtract/compare/add — no
multiplier, no divider, no floating point.

**Tie rule:** templates are scanned in ascending template index, which is
ascending person order, and `min_tracker` only replaces the incumbent on a
*strictly smaller* distance. So if two persons score identically, the lower
person ID wins. `face_id_regression_tb` has a dedicated test for this
(`p_tie`, line 277 of the file).

**Measured accuracy: 192/200 = 96 %** (the 200 held-out images, `img06`…`img10`
of every person). Eight images are genuinely hard and are misclassified by the
algorithm itself — the Python golden model and the RTL agree on all 200,
including the misses:

| image | label | RTL answer | winning SAD |
|---|---|---|---|
| `s05_img10.txt` | 5 | 40 | 4,088 |
| `s10_img10.txt` | 10 | 8 | 5,972 |
| `s17_img06.txt` | 17 | 36 | 5,694 |
| `s17_img07.txt` | 17 | 36 | 6,656 |
| `s17_img10.txt` | 17 | 36 | 6,472 |
| `s28_img08.txt` | 28 | 37 | 5,920 |
| `s32_img07.txt` | 32 | 15 | 6,619 |
| `s40_img06.txt` | 40 | 5 | 4,981 |

Notice that every miss has a high distance (≈4,100–6,700, while the median
winning SAD over all 200 images is 3,812): the query is far from every stored
face, so the winner is close to noise. A high SAD alone does not imply a wrong
answer, but a *miss* almost always comes with one. That is the failure mode to
expect at 16×16 with 5 exemplars — not a datapath bug. A "wrong" answer on
exactly these eight files is *correct behaviour* of this design.

You can reproduce the whole table without any VHDL, as a cross-check:

```powershell
python -c "import glob,os
rows=[[int(l,16) for l in open('data/templates.mem').read().split()][i*256:(i+1)*256] for i in range(200)]
for f in sorted(glob.glob('data/test_images/*.txt')):
    q=[int(l,16) for l in open(f).read().split()]
    d,i=min((sum(abs(a-b) for a,b in zip(r,q)),i) for i,r in enumerate(rows))
    print(os.path.basename(f), i//5+1, d)"
```

---

## 3. Block diagram and interface

```
                    ┌──────────────────────────── face_id_top ───────────────────────────┐
  pixel_i[7:0] ────►│ query_mem (256 x 8, distributed RAM)                               │
  pixel_valid ─────►│      │ write when load_we                                          │
  start ───────────►│      ▼                                                             │
                    │  query_dout[7:0] ──┐                                               │
                    │                    ├──► abs_diff ──► diff[7:0] ──┐                │
                    │  rom_dout[7:0] ────┘                            ▼                │
                    │        ▲                                  sad_accumulator         │
                    │        │                                   (16-bit sum)           │
  face_id_fsm ─────►│  template_rom (51200 x 8 BRAM)                  │                │
  (controls)        │        ▲                                        ▼                │
                    │   rom_addr[15:0]                          min_tracker            │
                    │   = template_idx & pixel_idx               (min + person)        │
                    │                                                 │                │
                    └─────────────────────────────────────────────────┼────────────────┘
                                                                      ├──► person_id[5:0]
                                                                      └──► best_distance[15:0]
```

Interface of the core (`rtl/face_id_top.vhd`):

| signal | dir | width | meaning |
|---|---|---|---|
| `clk` | in | 1 | single clock, rising edge |
| `rst` | in | 1 | **synchronous** reset, active high |
| `start` | in | 1 | one-clock pulse: begin a new classification |
| `pixel_i` | in | 8 | one pixel, raster order |
| `pixel_valid` | in | 1 | "`pixel_i` is valid this clock" (one per pixel) |
| `done` | out | 1 | one-clock pulse: result is valid |
| `person_id` | out | 6 | 1…40 (0 = idle/reset) |
| `best_distance` | out | 16 | winning SAD |

Handshake in one line: pulse `start`, stream exactly 256 pixels with
`pixel_valid`, wait for `done`, read the two outputs. `done` stays high for one
clock; the result registers hold their value until the next `start`.

---

## 4. The RTL, module by module

### 4.1 `rtl/abs_diff.vhd` — one pixel difference

Purpose: `y = |a - b|` for two unsigned bytes, purely combinational.

```vhdl
p_abs : process(a, b)
  variable ia   : integer range 0 to 2 ** DATA_W - 1;
  variable ib   : integer range 0 to 2 ** DATA_W - 1;
  variable diff : integer range 0 to 2 ** DATA_W - 1;
begin
  ia := to_integer(unsigned(a));
  ib := to_integer(unsigned(b));
  if ia >= ib then diff := ia - ib;
  else              diff := ib - ia;
  end if;
  y <= std_logic_vector(to_unsigned(diff, DATA_W));
end process p_abs;
```

Why integers instead of `unsigned` subtraction: `unsigned` arithmetic is
modular, so `a - b` on 8 bits would come back as `(a - b) mod 256` — `0 - 255`
would be `1`, not `-255`. Converting to `integer` first makes the comparison and
the subtraction exact for all 65,536 input pairs. `DATA_W = 8` keeps the result
in 0…255. This is eight subtractors plus a mux in hardware — XST reports it as
part of the core's 140 LUTs.

### 4.2 `rtl/sad_accumulator.vhd` — the sum

Purpose: add one `diff` per clock into a 16-bit register.

```vhdl
p_acc : process(clk)
begin
  if rising_edge(clk) then
    if rst = '1' then
      acc <= (others => '0');
    elsif clear = '1' then
      acc <= (others => '0');
    elsif enable = '1' then
      acc <= acc + resize(unsigned(data_i), ACC_W);
    end if;
  end if;
end process p_acc;
```

Two details:

* **priority** — `rst` > `clear` > `enable`; `clear` and `enable` are never
  both needed, but the order is explicit so the intent is unambiguous;
* **width proof** — the file contains an elaboration-time assertion, so a wrong
  generic fails at compile time instead of silently wrapping:

```vhdl
assert (2 ** ACC_W - 1) >= N * (2 ** DATA_W - 1)
  report "sad_accumulator: accumulator too narrow for N * (2^DATA_W - 1)"
  severity failure;
```

With the defaults: worst case `256 * 255 = 65,280`, and `2^16 - 1 = 65,535`,
so 16 bits is enough — but only just (255 spare codes).

### 4.3 `rtl/min_tracker.vhd` — keep the winner

```vhdl
if rst = '1' or clear = '1' then
  min_reg    <= (others => '1');      -- 65,535: above any possible SAD
  person_reg <= (others => '0');      -- 0 = "no answer yet"
elsif valid = '1' and unsigned(dist_i) < min_reg then
  min_reg    <= unsigned(dist_i);
  person_reg <= id_i;
end if;
```

* `clear` is driven in `IDLE`, so every new classification starts from
  65,535;
* the comparison is `<`, not `<=` — that is the whole tie-break rule;
* the maximum possible SAD is 65,280 < 65,535, so the first template always
  registers.

### 4.4 `rtl/template_rom.vhd` — the 200 stored faces

The package constant is 2-D; XST infers block RAM most reliably from a **single
flat address into a 1-D constant array**. So the file flattens it once, at
elaboration, with a pure function:

```vhdl
function flatten_templates return flat_rom_t is
  variable result : flat_rom_t(0 to MEM_DEPTH - 1);
  variable k      : natural := 0;
begin
  for t in 0 to TEMPLATES_N - 1 loop
    for p in 0 to IMG_PIXELS - 1 loop
      result(k) := TEMPLATES(t)(p);
      k := k + 1;
    end loop;
  end loop;
  return result;
end function flatten_templates;

constant ROM : flat_rom_t(0 to MEM_DEPTH - 1) := flatten_templates;
```

A function (not a process) because it is a *pure computation*: no clock, no
signals, just a value built from constants. It runs once during elaboration —
it costs zero hardware and zero simulation time.

The read is synchronous (registered output), which is what makes it BRAM:

```vhdl
p_read : process(clk)
begin
  if rising_edge(clk) then
    if rst = '1' then
      dout_reg <= (others => '0');
    else
      idx := to_integer(unsigned(addr_i));
      if idx < MEM_DEPTH then dout_reg <= ROM(idx);
      else                    dout_reg <= (others => '0');
      end if;
    end if;
  end if;
end process p_read;
```

Depth check: `MEM_DEPTH = 200*256 = 51,200`, `ADDR_W = 16` → 65,536 addresses,
so the range check is not optional bookkeeping; it is what makes out-of-range
reads well-defined instead of undefined.

### 4.5 `rtl/face_id_fsm.vhd` — the controller

States:

```
IDLE ──start──► LOAD_QUERY ──256th pixel──► COMPARE ──pixel 255──► CMP_LAST
                   ▲                             ▲                    │
                   │                             └──── UPDATE_MIN ◄────┘
                   │                                    │ (per template)
                   └──────────── DONE ◄─────────────────┘ (after template 199)
```

Why `CMP_LAST` exists: `query_mem` and `template_rom` both have **registered**
outputs, so the data for address *n* appears one clock after *n* is presented.
The accumulator is therefore enabled one cycle late (`cmp_valid`), and the last
pixel needs one extra cycle after `COMPARE` finishes. That single state is the
pipeline drain — without it the last pixel of every template would be dropped.

The controller is written in the classic **two-process** style:

```vhdl
p_next : process(state, start, pixel_valid, load_count, pixel_idx, template_idx)
begin
  next_state <= state;
  case state is
    when IDLE =>
      if start = '1' then next_state <= LOAD_QUERY; end if;
    when LOAD_QUERY =>
      if pixel_valid = '1' and load_count = IMG_PIXELS - 1 then
        next_state <= COMPARE;
      end if;
    when COMPARE =>
      if pixel_idx = IMG_PIXELS - 1 then next_state <= CMP_LAST; end if;
    when CMP_LAST   => next_state <= UPDATE_MIN;
    when UPDATE_MIN =>
      if template_idx = TEMPLATES_N - 1 then next_state <= DONE;
      else                                    next_state <= COMPARE;
      end if;
    when DONE       => next_state <= IDLE;
    when others     => next_state <= IDLE;
  end case;
end process p_next;
```

and a clocked process that owns every register (`state`, counters,
`cmp_valid`). The benefit: the combinational logic is *one* case statement with
an explicit sensitivity list, which is easy to read, and every state change
happens in exactly one place.

The outputs are plain concurrent assignments decoded from the state — no
output is registered separately, so there is no risk of a one-cycle skew
between the FSM and the datapath:

```vhdl
load_we_o    <= '1' when (state = LOAD_QUERY and pixel_valid = '1') else '0';
acc_clear_o  <= '1' when (state = LOAD_QUERY or state = UPDATE_MIN) else '0';
acc_enable_o <= '1' when ((state = COMPARE and cmp_valid = '1') or
                          state = CMP_LAST) else '0';
min_clear_o  <= '1' when state = IDLE else '0';
min_valid_o  <= '1' when state = UPDATE_MIN else '0';
```

And the flattened ROM address is just a concatenation — no multiplier:

```vhdl
rom_addr_o <= (std_logic_vector(to_unsigned(template_idx, TPL_IDX_W)) &
               std_logic_vector(to_unsigned(pixel_idx, PIXEL_ADDR_W)))
              when (state = COMPARE or state = CMP_LAST) else (others => '0');
```

`template_idx & pixel_idx` **is** `template_idx * 256 + pixel_idx` when the
pixel field is exactly 8 bits wide. That is why `ROM_ADDR_W = TPL_IDX_W +
PIXEL_ADDR_W` and why the whole address generation costs zero logic.

### 4.6 `rtl/face_id_top.vhd` — the wiring

Two things live here that are worth understanding.

**(a) Widths are computed, not typed in.** The helper

```vhdl
function bits_needed(n : natural) return natural is
  variable v     : natural := n;
  variable count : natural := 0;
begin
  if n <= 1 then return 1; end if;
  while v > 0 loop
    count := count + 1;
    v := v / 2;
  end loop;
  return count;
end function bits_needed;
```

gives `PIXEL_ADDR_W = bits_needed(255) = 8`, `TPL_IDX_W =
bits_needed(199) = 8`, `ROM_ADDR_W = 16`. Change the package to 1,024 pixels or
500 templates and the widths follow automatically — you do not hunt for magic
numbers.

**(b) The query image buffer** is a distributed-RAM array with one write port
and one registered read port:

```vhdl
p_query_mem : process(clk)
begin
  if rising_edge(clk) then
    if load_we = '1' then
      query_mem(to_integer(unsigned(pixel_count))) <= pixel_i;
    end if;
    query_dout <= query_mem(to_integer(unsigned(pixel_addr)));
  end if;
end process p_query_mem;
```

Note the two different addresses: `pixel_count` (write side, advances only
while `pixel_valid`) and `pixel_addr` (read side, sweeps 0…255 once per
template). Writing during `LOAD_QUERY` and reading during `COMPARE` means the
same memory is used at different times, which is why 256 bytes fit in LUT RAM
instead of a BRAM.

**(c) The template → person lookup** is one line, thanks to the package:

```vhdl
person_from_rom <= PERSON_ID_OF_TEMPLATE(to_integer(unsigned(template_idx)));
```

In hardware this is a small lookup/constant table (200 × 6 bits) — XST folds it
into LUTs. No divider, no `t / 5`.

### 4.7 The demo wrapper (optional hardware path)

`rtl/uart_face_id_top.vhd` connects the core to a serial port and a display:

```
PC ──A5 5A + 256 bytes──► uart_rx ──► face_id_top ──► uart_tx ──► "NN\n" to PC
                                        │
                                        └──► person_display ──► 6 LEDs + 2 x 7-segment
```

* `uart_rx` (`rtl/uart_rx.vhd`): 8N1, LSB first. A two-flop synchroniser
  (`rx_sync <= rx_sync(0) & rx_i;`) protects the asynchronous pin; a baud tick
  runs 16× the bit rate (`CLKS_PER_BIT = CLK_HZ/BAUD`, `TICK_DIV =
  CLKS_PER_BIT/16`), the start bit is confirmed at mid-bit, and each data bit is
  sampled at its centre. Elaboration assertions reject a clock/baud combination
  that cannot work (`CLK_HZ_G / BAUD_G >= 32`).
* `uart_tx` (`rtl/uart_tx.vhd`): start bit, 8 data bits, stop bit, with
  `busy_o`/`done_o` so the wrapper can send three bytes back to back.
* `seg7` (`rtl/seg7.vhd`): hex nibble → 7 segments, active high, via a single
  `with ... select` assignment.
* `person_display` (`rtl/person_display.vhd`): raw ID to the LEDs, plus a
  combinational BCD split (`value / 10`, `value rem 10`) feeding two `seg7`
  instances.
* the wrapper's own FSM is `WAIT_HDR1 → WAIT_HDR2 → LOAD_IMAGE → CLASSIFY →
  REPLY`. The second header byte pulses `start`; the next 256 bytes are
  forwarded with `pixel_valid`; `core_done` latches the result and starts the
  three-byte reply.

The reply is generated without a ROM:

```vhdl
with tx_idx select
  tx_data <= std_logic_vector(to_unsigned(ZERO_ASCII_C + id_int / 10, 8)) when 0,
             std_logic_vector(to_unsigned(ZERO_ASCII_C + id_int rem 10, 8)) when 1,
             x"0A" when others;
```

`id_int / 10` and `rem 10` by the constant 10 synthesise to a small
multiply-and-subtract network, not a divider block.

---

## 5. One classification, cycle by cycle

The cycle budget is the same everywhere; only the simulation clock period
differs:

* `face_id_regression_tb`: `CLK_HALF = 2 ns` → **4 ns period (250 MHz)**, chosen
  so 200 images finish in seconds rather than minutes;
* every other testbench: `CLK_HALF = 5 ns` → **10 ns period (100 MHz)**;
* on the board: **20 ns (50 MHz)** from the UCF.

| cycles | state | activity |
|---|---|---|
| 0 | `IDLE` | `start` sampled, `min_tracker` cleared |
| 1 … 256 | `LOAD_QUERY` | one pixel written per clock (256 writes) |
| per template *t* = 0…199 (258 cycles each) | | |
| +0 | `COMPARE` | addresses for pixel 0 presented; nothing accumulates yet (`cmp_valid = 0`) |
| +1 … +255 | `COMPARE` | accumulate pixels 0…254 (registered data, one cycle late) |
| +256 | `CMP_LAST` | accumulate pixel 255, drain the pipeline |
| +257 | `UPDATE_MIN` | `min_tracker` compares and latches if smaller |
| after template 199 | `DONE` | `done = '1'` for one clock |

Total:

```
1 + 256 + 200 * 258 + 1 = 51,858 clock cycles
simulation (4 ns):  51,858 * 4 ns  = 207.4 us   per image
200-image regression: 200 * 207.4 us = 41.5 ms simulated
board      (20 ns): 51,858 * 20 ns = 1.037 ms  per image
```

That is the number quoted everywhere: **~207 µs per image in simulation, ~1 ms
on a 50 MHz board**. For comparison the UART transfer of one image
(258 bytes × 10 bits / 115200) takes **22.4 ms**, so on hardware the serial link
is about 20× slower than the classifier.

---

## 6. Every function and procedure in the project

### 6.1 In synthesizable RTL

| function / procedure | file | kind | what it does |
|---|---|---|---|
| `bits_needed(n)` | `face_id_top.vhd` | pure function | number of bits to hold `0..n` |
| `flatten_templates` | `template_rom.vhd` | pure function | 2-D package constant → 1-D ROM constant, once at elaboration |
| `PERSON_ID_OF_TEMPLATE(t)` | `templates_pkg.vhd` (generated) | constant array | template index → person 1…40 |
| `p_abs` | `abs_diff.vhd` | combinational process | absolute difference via integers |
| `p_bcd` | `person_display.vhd` | combinational process | ID → tens/ones nibbles |

Pure functions here are used deliberately: they take constants and return a
value, so they are evaluated by the compiler and never become hardware. That is
why `flatten_templates` can copy 51,200 values "for free".

### 6.2 In the testbenches (simulation only)

| function / procedure | file | what it does |
|---|---|---|
| `hex_byte(s)` | the four file-reading TBs | two hex characters → integer 0…255 |
| `nibble(c)` | inside `hex_byte` | one hex character → 0…15 |
| `parse_dec(s)` | `tb_face_id_top_tb`, `face_id_regression_tb`, `tb_uart_face_id_top` | decimal text → integer |
| `basename(name)` | `tb_face_id_top_tb`, `tb_uart_face_id_top` | strip directory from a path |
| `dec2(n)` | `face_id_regression_tb` | 0…99 → two characters |
| `make_name(p, image_no)` | `face_id_regression_tb` | build `s07_img06.txt` |
| `join(dir, name)` | `face_id_regression_tb` | `dir & "/" & name` |
| `person_of(labels, name)` | `face_id_regression_tb` | look up the expected label |
| `resolve_path(name, path, len)` | the four file-reading TBs | find which of `name`, `../name`, `../../name` exists |
| `load_labels(file, array)` | `face_id_regression_tb` | parse `expected_labels.csv` |
| `person_of(labels, name)` | `face_id_regression_tb` | expected person for one file name |
| `expected_person_of(labels, base, person)` | `tb_face_id_top_tb` | label lookup for one image (CSV read inline) |
| `expected_person_of(name)` | `tb_uart_face_id_top` | `s07_img06.txt` → 7, by parsing the name |
| `tick` | four TBs | `wait until rising_edge(clk); wait for DELTA;` |
| `run_image(path, person, distance)` | `face_id_regression_tb` | read a file, drive one full classification, return the result |
| `check_sum(tag, exp)` | `tb_sad_accumulator` | assert the accumulator equals `exp` |
| `check_at(addr, exp, tag)` | `tb_template_rom` | assert `templates.mem[addr]` |
| `drive(dist, id, valid, clear, ...)` | `tb_min_tracker` | one stimulus vector for the tracker |
| `digit_seg(n)` | `tb_person_display`, `tb_uart_face_id_top` | expected 7-segment code for a digit |
| `send_frame(byte)` | `tb_uart_rx`, `tb_uart_face_id_top` | shift one byte into the RX pin at the baud rate |
| `check_frame(byte)` | `tb_uart_tx` | decode one byte from the TX pin |

#### `resolve_path` — the one everyone asks about

```vhdl
procedure resolve_path (name : in string;
                        path : out path_t;
                        len  : out natural) is
  file p1 : text;  file p2 : text;  file p3 : text;      -- one object per try
  variable s1, s2, s3 : file_open_status;
  variable found : boolean := false;
begin
  file_open(s1, p1, name, read_mode);
  if s1 = open_ok then
    file_close(p1);
    path(1 to name'length) := name;
    len := name'length;
    found := true;
  end if;
  if not found then
    file_open(s2, p2, "../" & name, read_mode);
    if s2 = open_ok then
      file_close(p2);
      path(1 to 3 + name'length) := "../" & name;
      len := 3 + name'length;
      found := true;
    end if;
  end if;
  if not found then
    file_open(s3, p3, "../../" & name, read_mode);
    if s3 = open_ok then
      file_close(p3);
      path(1 to 6 + name'length) := "../../" & name;
      len := 6 + name'length;
      found := true;
    end if;
  end if;
  assert found report "... cannot open " & name severity failure;
end procedure resolve_path;
```

Why it is a **procedure** and why there are **three file objects** — both are
ISim requirements, discovered experimentally:

1. ISim only resolves a relative path containing `..` when `file_open` is
   executed from a procedure or a process body. Inside a function it always
   fails, even when the file exists.
2. Reusing one `file` object for several `file_open` attempts makes the second
   attempt return `status_error` instead of probing the path.

GHDL is happy with either style, so the portable form is the one used here. It
also makes the testbenches work from three different working directories: the
repository root, `ise/` (where ISE starts ISim) and `scripts/isim_work/` (where
`run_sim_isim.bat` runs).

#### `run_image` — the whole handshake, one procedure

```vhdl
resolve_path(path, rpath, rlen);
file_open(fi, rpath(1 to rlen), read_mode);
for i in 0 to IMG_PIXELS - 1 loop
  readline(fi, ln); read(ln, hs); query(i) := hex_byte(hs);
end loop;
file_close(fi);

start <= '1'; tick; start <= '0';
for i in 0 to IMG_PIXELS - 1 loop
  pixel_i <= std_logic_vector(to_unsigned(query(i), PIXEL_W));
  pixel_valid <= '1';
  tick;
end loop;
pixel_valid <= '0';

wait until done = '1';
wait for DELTA;
got_person   := to_integer(unsigned(person_id));
got_distance := to_integer(unsigned(best_distance));
tick;                                  -- one idle cycle before the next start
```

Read it as the software equivalent of the hardware protocol: file → array →
`start` → 256 × (`pixel_i`, `pixel_valid`) → wait for `done` → sample the
outputs. `wait for DELTA` is essential: a signal assigned in a process only
takes its new value after a delta cycle, so without it the testbench would read
the *previous* value of `person_id` and `best_distance`.

---

## 7. The VHDL concepts used, mapped to the code

| concept | where | note |
|---|---|---|
| entity / architecture / `port map` | `face_id_top.vhd` | structural composition: FSM + ROM + 3 datapath blocks |
| generics as parameters | `sad_accumulator`, `min_tracker`, `uart_rx` | width/behaviour fixed at elaboration, no runtime cost |
| `generic map` | `face_id_top` → children | one source file, many widths |
| package + `use work.x.all` | `templates_pkg` | shared constants and types |
| unconstrained array types | `pixel_vector_t`, `template_array_t` | allows slices like `TEMPLATES(t)` |
| array of arrays | `template_array_t` | the 2-D template store |
| constant built by a function | `ROM := flatten_templates` | elaboration-time computation |
| `std_logic_vector` ↔ `unsigned` ↔ `integer` | everywhere | `to_integer`, `unsigned`, `to_unsigned`, `resize` |
| `numeric_std` vs `std_logic_arith` | all files | only the IEEE package is used; no vendor packages |
| concurrent `when / else` | FSM outputs | decoded control, no extra registers |
| `with ... select` | `seg7`, reply byte | lookup table / mux |
| clocked process | every register | `if rising_edge(clk)` |
| combinational process | `p_next`, `p_abs`, `p_bcd` | complete sensitivity list |
| two-process FSM | `face_id_fsm` | state register separate from next-state logic |
| synchronous reset | all sequential blocks | `rst` sampled on the edge only |
| default assignment to avoid latches | `p_seq`, `p_demo` | `tx_start <= '0';` before the `case` |
| elaboration-time `assert` | `sad_accumulator`, `uart_rx`, `face_id_top` | catches bad generics at compile time |
| registered memory read | `template_rom`, `query_mem` | BRAM/RAM inference + 1-cycle latency |
| textio | testbenches only | never in `rtl/` (XST would reject it) |
| `file_open_status` | `resolve_path` | portable file probing |
| procedures with `out` parameters | TB helpers | a function cannot return two values |

A rule the whole repository follows: **`rtl/` must stay synthesizable**, so no
`textio`, no `std.env`, no `report`-driven control flow, no VHDL-2008-only
constructs. Everything that needs files, delays or `wait` lives in `tb/`.

---

## 8. Verification workflow (simulation)

### 8.1 How a testbench gives the design an image

```
data/test_images/sNN_imgKK.txt
        │  textio: 256 hex lines
        ▼
   query(0..255) : integer array
        │  to_unsigned(...)
        ▼
   start / pixel_i / pixel_valid  ──► DUT ──► person_id, best_distance, done
        │
        ▼
   compare with data/expected_labels.csv   (+ independent SAD recomputation)
```

The testbenches are **self-checking**: they do not just print the answer, they
assert it. Three independent checks are made in `tb_face_id_top_tb`:

1. the template→person map (`t/5+1`) for all 200 templates;
2. the person ID against `expected_labels.csv`;
3. `best_distance` against a SAD recomputed in VHDL from `templates.mem`.

If any of the three disagrees, the testbench fails with a message; if all agree
it prints `PASS` and then the conventional `SIM OK` failing assert.

### 8.2 In the ISE GUI

1. **File ▸ Open Project** → `ise/face_id.xise`.
2. Sources pane: switch the view to **Simulation**.
3. Choose the testbench:
   * `tb_face_id_top_tb` — one image (edit its `TEST_IMAGE` generic, line 26);
   * `face_id_regression_tb` — all 200 images (project default);
   * `tb_template_rom`, `tb_min_tracker`, … — one block each.
   Right-click it in the Hierarchy pane → **Set as Top Module**.
4. Double-click **ISim Simulate Behavioral Model**.
5. Read the console:

```
Note: PASS: face_id_top identified data/test_images/s23_img10.txt as person 23 with SAD 2914
** Failure:SIM OK
```

`** Failure:SIM OK` is the success marker; every testbench ends with
`assert false report "SIM OK" severity failure`.

`Simulation Run Time ISim` is already set to **100 ms** — the 1000 ns default
would stop the regression before it finishes.

### 8.3 From the command line

```powershell
scripts\run_sim_ghdl.bat        # GHDL, no ISE needed
scripts\run_sim_isim.bat        # ISE: fuse + the fused exe, all 11 TBs
```

Both print a summary; both write per-testbench logs (`scripts/ghdl_work/`,
`scripts/isim_work/`). A single image without editing any file:

```
fuse -o one.exe --prj tb.prj -top work.tb_face_id_top_tb \
     -generic_top "TEST_IMAGE=data/test_images/s23_img10.txt"
```

### 8.4 What the expected output looks like

`face_id_regression_tb` (the one that proves all 40 persons), verbatim:

```
Note: face_id_regression_tb: tie-break PASS (lowest person ID wins)
Note: face_id_regression_tb: stored training image PASS (person 1, distance 0)
Note: face_id_regression_tb: accuracy = 192/200 = 96%
Note: PASS: face_id_regression matched the Python golden model exactly 96% (192/200)
** Failure: SIM OK
```

Between those lines it also prints one `held-out miss ...` note per known
misclassification, so you can see *which* eight images the algorithm gets wrong.

The regression asserts `total = 200`, `correct = 192` and `errors = 0`
**exactly**, so it cannot drift silently: if a change makes it 193/200 or
191/200, the testbench fails and tells you the new number.

---

## 9. Hardware workflow (Spartan-6 XC6SLX9)

### 9.1 What the device has to hold

| resource | core (`face_id_top`) | demo (`uart_face_id_top`) |
|---|---|---|
| registers | 62 | 139 |
| LUTs | 140 | 254 |
| BRAM (18 Kb) | 26 / 32 | 26 / 32 |
| Fmax (XST, `-2` speed grade) | 109.6 MHz | 109.6 MHz |

The 200 × 256 × 8-bit template ROM is 409,600 bits = 22.2 blocks minimum;
XST uses 26 because an 8-bit-wide ROM wastes some of each 18 Kb block. The
XC6SLX9 has 32, so there is room, but only 6 blocks to spare — that is the
reason the design does not store a second copy of the templates.

### 9.2 Clock and baud

```
CLK_HZ_G = 50000000   (50 MHz)      -> UCF: TIMESPEC ... PERIOD "clk" 20 ns
BAUD_G   = 115200                   -> 8N1, LSB first
CLKS_PER_BIT = 50e6 / 115200 = 434  -> 16x oversampling tick every 27 clocks
```

`CLK_HZ_G` must match the real clock or the serial link will not decode. There
is no PLL: if your board is 100 MHz, change the UCF period to `10 ns` **and**
`CLK_HZ_G` to `100000000`.

### 9.3 Pins

`ise/uart_face_id.ucf` ships with `LOC = "Pxx"` placeholders — replace them
before implementation:

| port | what to connect |
|---|---|
| `clk` | 50 MHz oscillator |
| `rst` | push button (active high, synchronous) |
| `rx_i` | USB-UART adapter **TX** |
| `tx_o` | USB-UART adapter **RX** |
| `busy_o` | LED (optional: lights during a transaction) |
| `led_o<5:0>` | six LEDs — the ID in binary |
| `seg_tens_o<6:0>`, `seg_ones_o<6:0>` | two 7-segment displays, segments a…g, **active high** |

For a common-anode display invert the seven segment bits. Keep
`IOSTANDARD = LVCMOS33` only if the bank is 3.3 V.

### 9.4 Build and program

1. Open `ise/face_id_demo.xise` (top = `uart_face_id_top`).
2. **Synthesize – XST** → **Implement Design** → **Generate Programming File**.
3. **Tools ▸ iMPACT** → Boundary Scan → initialise chain → assign
   `uart_face_id_top.bit` → Program.

### 9.5 Send an image from the PC

```powershell
pip install pyserial
python scripts\send_image.py --list
python scripts\send_image.py --port COM7 --image data\test_images\s23_img10.txt
```

The wire protocol is exactly what the wrapper expects:

```
PC  -> FPGA :  A5 5A  + 256 pixel bytes (raster order, one per byte)
FPGA -> PC  :  '2' '3' 0x0A           (two ASCII digits + LF)
```

`send_image.py` also accepts a JPEG/PNG (converted with Pillow like
`prepare_data.py`) and has a hardware-free dry run that writes the byte stream
and prints the expected label:

```powershell
python scripts\send_image.py --image data\test_images\s23_img10.txt --dump frame.bin
```

### 9.6 How to tell it worked on the board

| observation | meaning |
|---|---|
| reply `23\n` | core said person 23 |
| LEDs show binary 23 (`010111`) | same result, parallel output |
| 7-segment shows `2` `3` | same result, decimal |
| `busy_o` high during the transfer | wrapper is in a transaction |
| ID unchanged between runs | result register holds until the next `start` |
| wrong ID on `s17_img06` etc. | one of the 8 known algorithm misses |

End-to-end latency: 22.4 ms (UART) + 1.04 ms (classification) ≈ **23.5 ms**.

---

## 10. If you change something, change it here

| you want to… | edit | then |
|---|---|---|
| use a different dataset | `python scripts/prepare_data.py --dataset <dir>` | it rewrites `data/*` and `rtl/templates_pkg.vhd`; re-run the regression |
| change K (exemplars per person) | `prepare_data.py --K <n>` | `TEMPLATES_N`, `PERSON_ID_OF_TEMPLATE` and the expected accuracy all change; the regression's `GOLDEN_*` constants must be updated |
| use 32×32 images | `prepare_data.py` (`--size 32`) | `IMG_PIXELS = 1024` → `PIXEL_ADDR_W` becomes 10 automatically, `ROM_ADDR_W` 18, but **`ACC_W` must become 18** (1024×255 = 261,120) or the assertion fires; the UART wrapper's byte counter (0…255) must be widened too |
| run at 100 MHz | `ise/*.ucf` period and `CLK_HZ_G` | keep both in sync |
| add a person | dataset + regenerate | `PERSONS`, `TEMPLATES_N`, `PERSON_ID_OF_TEMPLATE` follow; `PERSON_ID_W` is still 6 (up to 63) |
| change the tie rule | `min_tracker.vhd` (`<` → `<=`) | update `p_tie` in the regression TB, which documents the rule |

Everything derived from the package (`IMG_PIXELS`, `TEMPLATES_N`, `PIXEL_W`,
`PERSON_ID_W`) propagates through generics and `bits_needed`, so the only
numbers you must reason about by hand are the accumulator width and the UART
byte count.

---

## 11. Troubleshooting

| symptom | cause | fix |
|---|---|---|
| `Cannot find <templates_pkg> in library <isim_temp>` | RTL missing from the Simulation view | regenerate with `scripts/create_ise_project.tcl`, or add RTL with `-view all` |
| `cannot open data/...` | wrong working directory, or `..`-relative open inside a function | run from `ise/`, repo root or `scripts/isim_work`; keep `resolve_path` a procedure with one file object per candidate |
| simulation stops after a few cycles | `Simulation Run Time ISim` too small | set 100 ms |
| `held-out miss s17_img06.txt as person 36` | one of the 8 known misses | not a bug; compare with §2 (the regression still passes) |
| `sad_accumulator: accumulator too narrow` | `ACC_W` too small for N × 255 | widen `ACC_W` |
| `uart_rx: CLK_HZ_G / BAUD_G must be at least 32` | clock too low for the baud | raise the clock or lower `BAUD_G` |
| `LOC constraint "Pxx"` at NGDBuild | placeholder pins | put real board pins in the UCF |
| board replies garbage | `CLK_HZ_G` ≠ real clock, wrong baud, or RX/TX not crossed | fix the generics / wiring |
| 7-segment looks inverted | common-anode display | invert the seven outputs |
| `isim.exe` not found | irrelevant | the fused `<tb>.exe` is the simulator; use `scripts/run_sim_isim.bat` |

---

## 12. Glossary

| term | meaning here |
|---|---|
| **template** | one stored 16×16 face (256 bytes) |
| **exemplar** | a training image of a person; `K` per person |
| **SAD** | sum of absolute differences over 256 pixels |
| **query** | the incoming image being identified |
| **`pixel_valid`** | "the byte on `pixel_i` is a real pixel this clock" |
| **registered read** | data appears one clock after the address is applied |
| **elaboration** | compile-time phase where constants and generics are resolved |
| **golden model** | the independent Python/VHDL reference used to check the RTL |
| **BRAM / distributed RAM** | block RAM (large, 18 Kb blocks) vs LUT RAM (small, 256×8 here) |
| **Fmax** | highest clock the placed-and-routed design can run at |

---

### Where to go next

* `MANUAL.md` §7 — a VHDL course using these exact files as examples.
* `MANUAL.md` §12 — ISE GUI walkthrough, synthesis, implementation, iMPACT.
* `docs/01_spec.md` — why SAD, why 16×16, the accuracy protocol.
* `scripts/xst_check.md` — the recorded command-line XST run and its numbers.
