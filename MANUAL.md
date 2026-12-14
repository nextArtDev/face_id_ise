% Face Identification on an FPGA
% Complete Student Manual - VHDL, Xilinx ISE 14.7 and Visual Studio Code
% 40-person AT&T/ORL SAD nearest-neighbour core
% Project root: face_id_ise

# 1. Read this first (what you have, what to say)

This repository is a **complete digital design project**: a face-recognition
circuit written in **VHDL**, simulated with **GHDL** or **Xilinx ISim**, and
synthesised for a **Spartan-6 FPGA** with **Xilinx ISE 14.7**.

It is not a software face recogniser. The PC does the easy, slow part
(reading JPEG files and shrinking them to 16x16 pixels) **once, offline**.
The FPGA then stores 200 small face images in on-chip memory and, every time it
receives a new 16x16 image, compares it against all 200 and answers with a
person number from **1 to 40**.

If your teacher asks "what did you build?", the one-sentence answer is:

> I built a hardware nearest-neighbour classifier in VHDL that identifies one
> of 40 people from a 16x16 grayscale face image, using a sum-of-absolute-
> differences (SAD) distance computed by a single serial datapath and a
> six-state controller. It reaches 96.00% accuracy on 200 held-out images,
> matches a Python golden model bit-for-bit, and fits in a Spartan-6 LX9 using
> 140 LUTs, 62 registers and 26 of 32 block RAMs.

On this machine the whole regression was re-run while writing this manual and
all **11 testbenches reached `SIM OK`**, with the regression reporting
**192/200 = 96%**. That is the number you should quote.

---

# 2. Project at a glance

| Item | Value |
|---|---|
| Task | Face **identification** (who is this?), not verification (is this person X?) |
| Dataset | AT&T/ORL faces, 40 persons x 10 images (400 JPEGs), 92x112 grayscale |
| Image used by hardware | 16 x 16 = 256 pixels, 8 bits per pixel, raster order |
| Classifier | Nearest neighbour with Sum of Absolute Differences |
| Stored templates | K = 5 images per person -> 200 templates (51,200 bytes) |
| Test set | Images 6..10 of every person -> 200 held-out images |
| Accuracy | **96.00% (192/200)**, identical in Python and in RTL |
| Output | `person_id` (6 bits, 1..40), `best_distance` (16 bits), `done` pulse |
| Device | Spartan-6 **XC6SLX9-2TQG144**, 50 MHz target |
| Resources | 62 registers, 140 LUTs, 26/32 BRAMs (81%), Fmax 109.6 MHz |
| Latency | about 51,860 clock cycles = **1.04 ms at 50 MHz** |
| Language | VHDL-93 only (`ieee.std_logic_1164`, `ieee.numeric_std`) |
| Simulators | GHDL (`--std=93c`) and ISim (`fuse` + the fused exe) |
| Synthesis | XST 14.7 (0 errors, 0 warnings for the core) |
| Extra demo | UART receiver/transmitter, LEDs and two 7-segment displays |

Two important project rules that you should mention because teachers like them:

1. **Everything is synchronous.** One clock, one reset (`rst`, active high,
   synchronous), no latches, no tri-states, no gated clocks, no asynchronous
   reset. Every register is written inside `if rising_edge(clk) then`.
2. **The RTL is plain VHDL-93.** No VHDL-2008, no `std_logic_arith`, no
   `std_logic_unsigned`, no vendor IP, no file I/O in synthesizable code.
   File I/O (`textio`) exists only in testbenches.

---

# 3. The problem and the data

## 3.1 Identification versus verification

* **Verification** answers a yes/no question: "is this image person X?"
  It needs a threshold and produces `match / no-match`.
* **Identification** answers "which of the 40 people is this?" It always
  returns the closest person, so it needs no threshold at all.

This project is identification. `best_distance` is only a *confidence* number;
the design never rejects anybody. That is a deliberate design decision and it
is documented in `docs/01_spec.md`.

## 3.2 The ORL dataset

The AT&T/ORL set contains 40 subjects. Each subject folder `s1` ... `s40`
contains ten 92x112 grayscale JPEG images (`1.jpg` ... `10.jpg`) taken at
different times, with different expressions, glasses/no glasses and small head
rotations.

The raw JPEGs are **not** in this repository (they were part of the earlier
version of the project). The preprocessed results in `data/` are committed, so
the VHDL flow works without the JPEGs. If you want to regenerate `data/`, see
Chapter 10; you will need the 400 JPEGs again.

## 3.3 The train/test split (why this matters)

For every person, images **1..K** (K = 5) are stored in the FPGA as templates.
Images **K+1..10** (that is 6..10) are the **test set**.

A test image is *never* stored for its own person. This is what makes 96%
meaningful. If you stored all ten images, every query would find itself with
distance 0 and you would "measure" 100%, which proves nothing. The regression
testbench even proves this: a stored training image returns distance 0, and
that result is deliberately **not** reported as accuracy.

Counts:

* 40 persons x 5 stored images = **200 templates**
* 40 persons x 5 held-out images = **200 test images**
* 200 test images x 256 pixels = 51,200 bytes of test data
* 200 templates x 256 pixels = **51,200 bytes of template memory**

---

# 4. The algorithm: SAD nearest neighbour

## 4.1 Preprocessing (offline, Python)

Each JPEG is processed on the PC, never on the FPGA:

1. Open the image and convert to 8-bit grayscale (`PIL` mode `L`).
2. Resize to **16x16** with LANCZOS resampling.
3. Flatten to raster order: pixel index `p = y*16 + x`, one byte per pixel.
4. Store images 1..5 as templates, images 6..10 as tests.

Why 16x16? It was measured on this dataset: 16x16 gives the best multi-
exemplar accuracy (96.00%), ties with 24x24, and beats 8x8 (91.00%) and 32x32
(94.50%). It also makes the arithmetic exact in 16 bits (see 4.3). JPEG
decoding in VHDL is not realistic, so all image work happens on the PC.

## 4.2 Distance between two images

For a query image `Q` and a stored template `T`, both with 256 pixels:

```
SAD(Q,T) = sum over p = 0..255 of | Q[p] - T[p] |
```

This is the L1 (Manhattan) distance. The template with the smallest SAD wins,
and its `person_id` is the answer.

Example: if every pixel differs by 22 on average, SAD = 256 x 22 = 5,632. The
actual one-image test in this project classifies `s01_img06.txt` as person 1
with **SAD = 5681**.

## 4.3 Why the accumulator is exactly 16 bits (no overflow)

The largest possible difference between two 8-bit pixels is 255. There are 256
pixels:

```
maximum SAD = 256 x 255 = 65,280
2^16 - 1               = 65,535
65,280 <= 65,535  ->  a 16-bit unsigned accumulator can never overflow.
```

Therefore the design needs **no saturation logic and no overflow flag**. It is
also why the result is *bit-exact* between Python and VHDL: all arithmetic is
integer, there is no rounding anywhere in the matching. `sad_accumulator.vhd`
contains a concurrent `assert` that re-checks this inequality at elaboration
for whatever generics you choose.

## 4.4 Template index to person number, without a divider

Templates are numbered `t = 0..199`, ordered by person then exemplar:

```
person(t) = t / 5 + 1        -- integer division
```

So `t = 0..4 -> person 1`, `t = 5..9 -> person 2`, ..., `t = 199 -> person 40`.

Dividing by 5 in hardware is awkward, so the generator writes the answer into a
constant lookup table, `PERSON_ID_OF_TEMPLATE`, a 256 x 6-bit ROM. The hardware
just reads `PERSON_ID_OF_TEMPLATE(template_index)`. The testbench checks all
200 entries against `t/5 + 1`.

## 4.5 The tie-break rule

What if two different people give exactly the same minimum SAD? The rule is:

> **The lowest person ID wins.**

It is implemented without any extra comparator: templates are scanned in
ascending template index (therefore ascending person) order, and
`min_tracker` updates **only on a strictly smaller distance** (`<`, not `<=`).
An equal distance leaves the incumbent in place, so the first (lowest) person
keeps the result. This rule is explicitly tested in
`face_id_regression_tb.vhd`.

## 4.6 Why not PCA/eigenfaces or a neural network?

Because they need floating/fixed-point linear algebra, multipliers and MAC
arrays, and a training pipeline. On a small Spartan-6 in plain VHDL-93 that is
out of scope, and on this dataset it is not justified. SAD uses only an 8-bit
subtract, an absolute value, a 16-bit add and a 16-bit compare. It is also
deterministic, which makes the Python golden model and the RTL agree exactly,
and that is what makes the regression test meaningful.

## 4.7 Two storage options (and the one chosen)

| | (A) One mean template per person | (B) K = 5 stored images per person |
|---|---|---|
| Templates | 40 | 200 |
| Memory | 10,240 B | **51,200 B** |
| Distance | SAD to the mean image | minimum over the 5 images |
| Compare cycles | 10,240 | 51,200 |
| Accuracy (held out) | 85.50% (171/200) | **96.00% (192/200)** |
| BRAM | ~3 | ~13 (actually 26 on XST) |

The project ships **option B**, because +10.5 percentage points for about ten
extra BRAMs is a good trade on an LX9. Option A is still available through
`prepare_data.py --mode mean`, and the script prints its accuracy as a
cross-check.

> Important: a person's distance is the **minimum** over that person's
> exemplars, not the sum. Summing would reward people whose images happen to be
> "consistent" rather than people who look like the query.

---

# 5. System architecture

## 5.1 Where the work happens

```
            OFFLINE (PC, Python)                     ON THE FPGA (VHDL)
  +----------------------------------+     +----------------------------------+
  | 400 ORL JPEGs                    |     |  query image (256 x 8)           |
  |   -> grayscale, 16x16            |     |        |                         |
  |   -> 200 templates (images 1..5) |     |        v                         |
  |   -> 200 tests    (images 6..10) |     |  |q - t|  ->  SAD accumulator     |
  |   -> templates.mem               |     |        ^            |            |
  |   -> templates_pkg.vhd  -------- |---->|  template ROM       v            |
  |   -> expected_labels.csv          |     |  (200 x 256 x 8)  min_tracker    |
  +----------------------------------+     |                       |          |
                                           |                       v          |
                                           |            person_id + distance  |
                                           +----------------------------------+
```

The FPGA never sees a JPEG and never resizes an image. It receives the same
256 bytes the Python preprocessing produced.

## 5.2 Module hierarchy

`face_id_top` is the core top level. It is a **structural** design: it wires
together five child modules and one small memory process.

```
face_id_top
  |
  +-- face_id_fsm        controller: 6 states, counters, all control strobes
  +-- query memory       process p_query_mem: 256 x 8, write on load, read on compare
  +-- template_rom       51,200 x 8 synchronous ROM (from templates_pkg)
  +-- abs_diff           |a-b| for 8-bit unsigned, combinational
  +-- sad_accumulator    16-bit accumulator with clear/enable
  +-- min_tracker        minimum distance + matching person, tie-break, clear
```

The optional demo is a second top level:

```
uart_face_id_top
  |
  +-- uart_rx            8N1 receiver, 16x oversampling
  +-- face_id_top        the classifier above
  +-- uart_tx            8N1 transmitter
  +-- person_display     ID -> 6 LEDs + two 7-segment digits
        +-- seg7 (tens)
        +-- seg7 (ones)
```

## 5.3 Files and what each one is for

| File | Role |
|---|---|
| `rtl/templates_pkg.vhd` | **Generated** package: 200 templates + template-to-person table |
| `rtl/template_rom.vhd` | Flattens the package into a 1-D constant ROM with synchronous read |
| `rtl/abs_diff.vhd` | Combinational `y = abs(a-b)` |
| `rtl/sad_accumulator.vhd` | 16-bit SAD accumulator, clear/enable, width assertions |
| `rtl/min_tracker.vhd` | Keeps smallest distance + person ID, lowest-ID tie-break |
| `rtl/face_id_fsm.vhd` | The controller (state machine + counters + control signals) |
| `rtl/face_id_top.vhd` | Core top level, pixel-stream interface |
| `rtl/seg7.vhd` | Hex to 7-segment decoder (active high) |
| `rtl/person_display.vhd` | ID -> LEDs + tens/ones digits |
| `rtl/uart_rx.vhd` | Serial receiver 8N1 |
| `rtl/uart_tx.vhd` | Serial transmitter 8N1 |
| `rtl/uart_face_id_top.vhd` | Demo top level: UART in, UART out, LEDs, displays |
| `tb/*.vhd` | 11 self-checking testbenches (simulation only) |
| `scripts/prepare_data.py` | Offline preprocessing + Python golden model |
| `scripts/send_image.py` | PC side of the UART demo |
| `scripts/run_sim_ghdl.bat` | GHDL regression driver |
| `scripts/run_sim_isim.bat` | ISim regression driver |
| `scripts/create_ise_project.tcl` | Regenerates the `.xise` projects |
| `scripts/xst_check.md` | Recorded XST synthesis results |
| `data/templates.mem` | 51,200 hex bytes, one per line |
| `data/templates_pkg.vhd` | Copy of the generated package (identical to `rtl/`) |
| `data/test_images/*.txt` | 200 files, 256 hex bytes each |
| `data/training_images/*.txt` | 200 stored images (used for the distance-0 check) |
| `data/expected_labels.csv` | `file,person_id` for the 200 test images |
| `ise/face_id.xise` | ISE project for the core (top `face_id_top`) |
| `ise/face_id.ucf` | Clock constraint + placeholder pins for the core |
| `ise/face_id_demo.xise` | ISE project for the UART demo |
| `ise/uart_face_id.ucf` | Clock + placeholder pins for the demo |
| `docs/00_audit.md`, `docs/01_spec.md` | Design audit and specification |

---

# 6. How the main design works, step by step

This is the most important chapter for your presentation. It explains
`face_id_top` and `face_id_fsm` cycle by cycle.

## 6.1 The outside interface

```vhdl
entity face_id_top is
  port (
    clk           : in  std_logic;                      -- one clock, 50 MHz default
    rst           : in  std_logic;                      -- synchronous, active high
    start         : in  std_logic;                      -- one-cycle pulse
    pixel_i       : in  std_logic_vector(7 downto 0);   -- image byte
    pixel_valid   : in  std_logic;                      -- qualifies pixel_i
    done          : out std_logic;                      -- one-cycle result strobe
    person_id     : out std_logic_vector(5 downto 0);   -- 1..40, 0 = none
    best_distance : out std_logic_vector(15 downto 0)   -- winning SAD
  );
end entity;
```

The handshake is a simple streaming protocol:

1. The driver keeps `start` high for exactly **one clock** while the core is
   idle.
2. The driver presents 256 pixels in raster order (`p = 0` first, `p = 255`
   last), each accompanied by `pixel_valid = '1'` for one clock.
3. The core scans all templates and pulses `done` for one clock. At that moment
   `person_id` and `best_distance` are valid.
4. The driver samples the result on the `done` edge.

`start` is ignored unless the FSM is in `IDLE`, so a driver cannot accidentally
restart a classification in progress. If the driver sends fewer than 256
pixels, the FSM simply stays in `LOAD_QUERY` forever (a watchdog is the
driver's job).

## 6.2 Inside the core: the six states

```
        start='1'
IDLE ------------> LOAD_QUERY -----> COMPARE -----> CMP_LAST
 ^                    ^                 |              |
 |                    |                 | last template|
 |                    +-----------------+              v
 |                                                 UPDATE_MIN
 |                                                       |
 +------------------------- DONE <-----------------------+
                            (final template)
```

| State | What happens | Duration |
|---|---|---|
| `IDLE` | Waiting. `min_clear = 1` clears the previous result. `start` is sampled here. | until `start` |
| `LOAD_QUERY` | One pixel is written per `pixel_valid` clock into `query_mem`. | 256 clocks |
| `COMPARE` | One query pixel and one template pixel per clock flow through `abs_diff` into the accumulator; `pixel_idx` sweeps 0..255. | 256 clocks |
| `CMP_LAST` | The registered memories deliver the **last** pixel's difference one edge later, so it is accumulated here. | 1 clock |
| `UPDATE_MIN` | `min_valid = 1`: the finished SAD is compared with the running minimum. `acc_clear` zeroes the accumulator and `template_idx` advances. | 1 clock per template |
| `DONE` | `done = 1` for one clock, outputs valid. Then back to `IDLE`. | 1 clock |

`COMPARE -> CMP_LAST -> UPDATE_MIN` repeats 200 times, once per template.

## 6.3 The control signals (how the FSM drives the datapath)

The FSM is a "two-process" state machine: one combinational process computes
`next_state`, one clocked process stores the state and the counters. All
datapath strobes are decoded **combinationally from the current state**:

| State | `busy` | `done` | `load_we` | `acc_clear` | `acc_enable` | `min_clear` | `min_valid` |
|---|---:|---:|---:|---:|---:|---:|---:|
| `IDLE` | 0 | 0 | 0 | 0 | 0 | **1** | 0 |
| `LOAD_QUERY` | 1 | 0 | `pixel_valid` | **1** | 0 | 0 | 0 |
| `COMPARE` | 1 | 0 | 0 | 0 | `cmp_valid` | 0 | 0 |
| `CMP_LAST` | 1 | 0 | 0 | 0 | **1** | 0 | 0 |
| `UPDATE_MIN` | 1 | 0 | 0 | **1** | 0 | 0 | **1** |
| `DONE` | 1 | **1** | 0 | 0 | 0 | 0 | 0 |

`cmp_valid` is an internal flag that is 0 during the first `COMPARE` clock (the
"pipeline fill") and 1 afterwards. That is why `acc_enable` is written as
`(state = COMPARE and cmp_valid = '1') or state = CMP_LAST`.

## 6.4 Address generation and the one-cycle memory pipeline

Two addresses are generated:

* **Load address** (write): `pixel_count = load_count`, used while
  `load_we = 1` in `LOAD_QUERY`.
* **Read address** (compare): `pixel_addr = pixel_idx`, used in `COMPARE`.

The template ROM address is a concatenation:

```
rom_addr = template_idx & pixel_idx
         = template_idx * 256 + pixel_idx
         = template_idx * IMG_PIXELS + pixel_idx
```

Both memories are **synchronous** (registered read): the address is sampled on
a rising edge and the data appears after that edge. This is exactly how block
RAM behaves, so XST maps it to BRAM. The consequence is a one-cycle latency,
which the controller hides with `cmp_valid` and `CMP_LAST`:

```
cycle k : address k is present
edge k  : RAM/ROM capture address k
cycle k+1: data for pixel k is on the wires, abs_diff is valid,
           accumulator adds it (cmp_valid is now 1)
```

The last pixel would otherwise be lost, which is why the extra `CMP_LAST`
state exists.

## 6.5 A complete classification, cycle by cycle

Notation: `q[p]` is the query pixel, `t[t][p]` is template `t`, pixel `p`.

**Reset phase**

1. `rst = '1'` for at least one rising edge. The FSM goes to `IDLE`, all
   counters clear, `min_tracker` loads its "empty" value (distance 65,535,
   person 0).
2. `rst = '0'`. The core is idle and `person_id = 0`.

**Start**

3. The driver sets `start = '1'`. On the next rising edge the FSM enters
   `LOAD_QUERY`, resets `load_count`, `pixel_idx`, `template_idx` and
   `cmp_valid`. The driver drops `start` after one clock.

**Load (256 clocks)**

4. For `p = 0..255`: the driver sets `pixel_i = q[p]`, `pixel_valid = '1'`.
5. On each clock with `pixel_valid = '1'`, `load_we = '1'`, so
   `query_mem(load_count) <= pixel_i`, and `load_count` increments.
6. On the clock where `load_count = 255`, `next_state = COMPARE`.

**Compare one template (258 clocks)**

7. The FSM enters `COMPARE` with `pixel_idx = 0`, `template_idx = t`.
8. In the first `COMPARE` clock the ROM/RAM read address `t*256 + 0` is
   presented, `cmp_valid = 0`, so nothing is added yet.
9. On the next edges the outputs of the two memories are valid, `abs_diff`
   produces `|q[p] - t[t][p]|`, and the accumulator adds it (one pixel per
   clock). `pixel_idx` increments 0..255.
10. When `pixel_idx = 255`, `next_state = CMP_LAST`. The final memory read is
    already in flight.
11. `CMP_LAST`: `acc_enable = 1` adds the last pixel's difference. The
    accumulator now holds the complete `SAD(q, t)`.
12. `UPDATE_MIN`: `min_valid = 1`. `min_tracker` compares `SAD` with the
    current minimum. If it is strictly smaller, it latches the distance and
    `PERSON_ID_OF_TEMPLATE(t)`. At the same edge `acc_clear = 1` zeroes the
    accumulator, and `template_idx` increments.

**Repeat**

13. If `t < 199`, go back to `COMPARE` for the next template (steps 7..12).
14. If `t = 199`, go to `DONE`.

**Finish**

15. `DONE`: `done = '1'` for one clock. `min_dist` and `person_id` are the
    winning SAD and the person. The driver samples them here.
16. Back to `IDLE`. Note that `min_clear = 1` in `IDLE` clears the internal
    tracker one cycle later, so **sample the result while `done` is high**. The
    demo wrapper does exactly that and registers the ID for the LEDs.

## 6.6 Exact latency

Per template:

```
COMPARE   256 clocks
CMP_LAST    1 clock
UPDATE_MIN  1 clock
----------------------
            258 clocks per template
```

Total:

```
LOAD_QUERY          256
200 x 258        51,600
state overhead       ~5
IDLE / DONE           2
--------------------------
total            ~51,863 clocks

At 50 MHz (20 ns per clock): 51,863 x 20 ns = 1.037 ms
```

That is the number to quote: about **1.04 ms per classification**. Loading the
image dominates nothing; the template scan dominates everything (99.5%).

## 6.7 Memory map

| Memory | Depth x width | Inferred as | Contents |
|---|---|---|---|
| `query_mem` | 256 x 8 | block RAM (dual-port: 1 write, 1 read) | the current query image |
| `template_rom` | 51,200 x 8 | block RAM (single-port ROM) | all 200 templates, flattened |
| `PERSON_ID_OF_TEMPLATE` | 256 x 6 | block RAM (single-port ROM) | template index -> person 1..40 |

XST actually builds 25 x `RAMB16BWER` + 2 x `RAMB8BWER`, which is 26 of the 32
BRAMs on an XC6SLX9. Nothing is inferred as distributed RAM. The design is
**memory-bound, not logic-bound**: 81% BRAM but only 2% LUTs.

## 6.8 A small numeric example

Suppose a 2x2 image on a toy design:

```
query Q  = [10, 20]        template A = [12, 18]      template B = [40, 40]
           [30, 40]                      [31, 39]                  [39, 41]

SAD(Q,A) = |10-12| + |20-18| + |30-31| + |40-39| = 2+2+1+1 = 6
SAD(Q,B) = 30+20+9+1 = 60
```

A wins with 6. On the real design the same adder runs 256 times per template
and there are 200 templates, but the principle is identical.

## 6.9 What the design does *not* do

* It does not decode JPEG.
* It does not resize, normalise or histogram-equalise the image.
* It does not reject unknown people (no threshold).
* It does not train on the FPGA; templates are compile-time constants.
* It has no PLL/DCM and no clock divider. It runs at whatever clock you feed
  it; only the UART generic needs to know the frequency.

These are all reasonable answers if the teacher asks "what are the
limitations?". Being explicit about them is a strength, not a weakness.
---

# 7. VHDL explained from zero, using this project

This chapter teaches the VHDL you need to defend the project. Every construct
is shown with a real snippet from this repository, so you can point at the file
while explaining.

## 7.1 Libraries and `use` clauses

Every file starts like this:

```vhdl
library ieee;
use ieee.std_logic_1164.all;
use ieee.numeric_std.all;
```

* `library ieee;` makes the IEEE library visible.
* `use ieee.std_logic_1164.all;` gives you `std_logic`,
  `std_logic_vector`, `rising_edge`, `to_stdlogicvector`, etc.
* `use ieee.numeric_std.all;` gives you the **arithmetic**. It defines
  `unsigned`, `signed`, `to_integer`, `to_unsigned`, `resize` and overloads
  `+`, `-`, `<` for those types.
* `library work; use work.templates_pkg.all;` (in `face_id_top` and
  `template_rom`) makes the generated template package visible.

**Never** use `ieee.std_logic_arith` or `ieee.std_logic_unsigned`. They are not
IEEE standard, they conflict with `numeric_std`, and XST/ISim can behave
differently. This project uses only `numeric_std`, and that is worth saying.

## 7.2 Entity, port and generic

An **entity** is the outside of a block: its name, its ports (wires) and its
generics (compile-time parameters). Example, `abs_diff.vhd`:

```vhdl
entity abs_diff is
  generic (
    DATA_W : natural := 8              -- default value, can be overridden
  );
  port (
    a : in  std_logic_vector(DATA_W - 1 downto 0);
    b : in  std_logic_vector(DATA_W - 1 downto 0);
    y : out std_logic_vector(DATA_W - 1 downto 0)
  );
end entity abs_diff;
```

* `in`, `out` are the directions. There are no `inout`/buffer ports here.
* `std_logic_vector(DATA_W - 1 downto 0)` is a bus. `DATA_W = 8` gives
  `(7 downto 0)`, i.e. 8 bits, **bit 7 is the most significant**.
* A **generic** is a parameter resolved at elaboration (before simulation or
  synthesis). It does not exist in hardware; it lets one file be reused with
  different widths. `face_id_top` passes `DATA_W => PIXEL_W` (8),
  `N => IMG_PIXELS` (256), `ACC_W => 16`.

Generics used in this project:

| Generic | Where | Meaning |
|---|---|---|
| `DATA_W` | `abs_diff`, `sad_accumulator` | pixel / difference width (8) |
| `N` | `sad_accumulator` | pixels per template (256) |
| `ACC_W` | `sad_accumulator` | accumulator width (16) |
| `DIST_W`, `PERSON_ID_W` | `min_tracker` | 16 and 6 |
| `TEMPLATES_N`, `IMG_PIXELS`, `PIXEL_ADDR_W`, `TPL_IDX_W`, `ROM_ADDR_W` | `face_id_fsm` | loop limits and address widths |
| `ADDR_W` | `template_rom` | 16 |
| `CLK_HZ_G`, `BAUD_G` | UART blocks | used to compute clocks per bit at elaboration |
| `PIXELS_PER_CLK_G` | `face_id_top` | reserved for a future parallel datapath |

## 7.3 Architecture

The **architecture** is the inside of the entity. `architecture rtl of x is`
declares internal signals, constants, types, functions and processes between
`is` and `begin`, then the concurrent statements after `begin`.

```vhdl
architecture rtl of abs_diff is
begin
  ...
end architecture rtl;
```

The name `rtl` (or `sim` for testbenches) matters in this project because
instantiations use **direct entity instantiation**:
`entity work.abs_diff(rtl)`. That selects the entity and the architecture by
name, with no component declaration.

## 7.4 Constants vs signals vs variables

This distinction is the number-one source of confusion. Learn this table.

| Kind | Declared | Updates | Maps to |
|---|---|---|---|
| `constant` | architecture/package | never | wires or ROM contents, fixed at elaboration |
| `signal` | architecture | at the end of the process (delta cycle) | a wire or a flip-flop / memory |
| `variable` | inside a process/function | immediately, in program order | temporary combinational value; not a register |

Examples from the project:

```vhdl
constant PIXEL_ADDR_W_C : natural := bits_needed(IMG_PIXELS - 1);  -- 8
signal acc : unsigned(ACC_W - 1 downto 0) := (others => '0');      -- flip-flops
variable diff : integer range 0 to 2 ** DATA_W - 1;                 -- temporary
```

A signal assigned inside a clocked process becomes a **register** (flip-flops).
A signal assigned in a combinational process becomes **logic**. A variable
assigned inside a clocked process can also become a register, but this project
only uses variables as temporaries (in functions and in the testbench).

Why `signal` updates "at the end of the process"? VHDL simulates in **delta
cycles**: all signal assignments in a process take effect after the process
suspends. That is why the testbench writes `wait for 1 ns;` after
`wait until rising_edge(clk);` before reading an output: it lets the new values
settle. In hardware this is simply "the output of a flip-flop after the clock
edge".

## 7.5 `std_logic` and `std_logic_vector`

`std_logic` is a 9-value logic type: `'0'`, `'1'`, `'Z'` (high impedance),
`'X'` (unknown), `'U'` (uninitialised), `'-'` (don't care), and a few more.

* In **simulation** you can see `'U'` before reset. In **hardware** only `'0'`
  and `'1'` exist.
* This project never infers tri-states, so `'Z'` is never used.
* A `std_logic_vector` is just an array of `std_logic`. It carries bits but
  **no arithmetic meaning** until you convert it to `unsigned`.

Bit and slice syntax:

```vhdl
shift_reg(0)                 -- one bit (the LSB here)
shift_reg(7 downto 1)        -- bits 7..1, 7 bits
rx_sync(1) & rx_i            -- concatenation: 2 bits
std_logic_vector(to_unsigned(value, 6))
```

Literals:

```vhdl
x"5A"        -- 8-bit hexadecimal literal = 0101_1010
"000001"     -- 6-bit binary literal
'0'          -- single bit
(others => '0')   -- all bits zero, width comes from the context
```

## 7.6 `numeric_std`: unsigned arithmetic done correctly

`std_logic_vector` has no arithmetic. Convert first:

```vhdl
ia := to_integer(unsigned(a));                  -- vector -> integer
y  <= std_logic_vector(to_unsigned(diff, 8));   -- integer -> vector
acc <= acc + resize(unsigned(data_i), ACC_W);   -- widen, then add
```

* `unsigned` and `signed` are array types with numeric meaning. This design is
  entirely **unsigned** because pixels are 0..255 and distances are positive.
* `to_integer` is used only where an integer index is needed (memory address,
  counter conversion) or in assertions/testbenches. It is synthesizable within
  a bounded range.
* `resize(value, width)` zero-extends (for `unsigned`) or sign-extends (for
  `signed`). The accumulator adds an 8-bit difference into a 16-bit sum, so
  `resize(..., 16)` is required. Without it the add would be 8 bits wide and
  would wrap.
* Comparisons like `unsigned(dist_i) < min_reg` use the numeric overloads and
  are unsigned comparisons, exactly what we want.

Why not `integer` for the datapath? Integers synthesise to 32-bit logic and
their width is implicit. This project uses explicit `unsigned` widths so the
hardware size is obvious and documented.

## 7.7 Combinational vs clocked processes

**Combinational process** (no clock, sensitivity list contains every input):

```vhdl
p_abs : process(a, b)
begin
  ...
  y <= std_logic_vector(to_unsigned(diff, DATA_W));
end process p_abs;
```

* Runs whenever `a` or `b` changes.
* Must assign the output on **every path**, otherwise the synthesiser infers a
  **latch** (unwanted storage). `abs_diff` computes `diff` in both branches of
  the `if`, so no latch.
* In VHDL-93 you must list all read signals in the sensitivity list. VHDL-2008
  `process(all)` is not used because the target is VHDL-93.

**Clocked process** (state, registers, memories):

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

* Only `clk` in the sensitivity list.
* Anything assigned here becomes a flip-flop or a RAM.
* This is the standard template for **synchronous logic**: sample inputs only
  on the rising edge.

## 7.8 Synchronous reset (a project rule)

The required pattern is:

```vhdl
if rising_edge(clk) then
  if rst = '1' then
    -- reset all registers here
  else
    -- normal operation
  end if;
end if;
```

The wrong (asynchronous) pattern, which the old version of this project used
and which is forbidden here, is:

```vhdl
if rst = '1' then                 -- reset tested OUTSIDE the clock edge
  ...
elsif rising_edge(clk) then
  ...
end if;
```

Why synchronous reset?

* It is easier to time: the reset is just another synchronous input.
* It maps cleanly to the FPGA's synchronous set/reset resources and does not
  disturb BRAM inference.
* There is no recovery/removal timing hazard on the reset de-assertion edge.

Every sequential block in `rtl/` follows the synchronous pattern. `XST`
reports `Reset type: synchronous` for the FSM.

## 7.9 `if`, `elsif`, `case`

`if/elsif/else` is used for priority logic (reset > clear > enable in the
accumulator) and for counter limits.

`case` is used for state machines and decoders:

```vhdl
case state is
  when IDLE =>
    ...
  when LOAD_QUERY =>
    ...
  when others =>
    next_state <= IDLE;
end case;
```

`when others` is mandatory for an enumerated state type to keep the design
total and avoid a latch. The `seg7` decoder uses a selected signal assignment,
which is a concurrent `case`:

```vhdl
with bin_i select
  seg_o <= "1111110" when x"0",
           "0110000" when x"1",
           ...
           "0000000" when others;
```

## 7.10 Concurrent statements

Outside processes, statements run in parallel (they are wires):

```vhdl
best_distance <= min_dist;                                  -- direct wire
person_from_rom <= PERSON_ID_OF_TEMPLATE(to_integer(...));  -- ROM lookup
busy_o <= '0' when state = IDLE else '1';                   -- conditional
```

* `<=` outside a process is a continuous assignment: the left side follows the
  right side immediately (in hardware: a wire, possibly with logic).
* `when ... else` is a conditional assignment (a multiplexer).
* `with ... select` is a selected assignment (a decoder / case).

These are **not** executed in order; they all exist at the same time. That is
why VHDL is called a hardware description language, not a program.

## 7.11 Functions in VHDL

Functions are used in three important places here.

**(a) Elaboration-time computation of widths** (`face_id_top`):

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
end function;

constant PIXEL_ADDR_W_C : natural := bits_needed(IMG_PIXELS - 1);   -- 8
constant TPL_IDX_W_C    : natural := bits_needed(TEMPLATES_N - 1); -- 8
constant ROM_ADDR_W_C   : natural := TPL_IDX_W_C + PIXEL_ADDR_W_C; -- 16
```

This runs once at elaboration; no hardware is created. It keeps the address
widths correct if you change the image size or the template count.

**(b) Building a constant ROM** (`template_rom`): the function
`flatten_templates` loops over the 2-D package constant and copies it into a
1-D array. It runs at elaboration and produces a constant that XST can map to
ROM. This is much friendlier to the synthesiser than dynamic 2-D indexing.

**(c) Testbench helpers**: `hex_byte`, `basename`, `parse_dec`, `dec2`,
`make_name`, `join`. They convert text to numbers and build file names.

A function can only return a value; file I/O is a side effect, so the testbench
file helpers are **procedures** instead: `resolve_path` (which candidate path
exists) and `load_labels` (fills an array). That is also the portable choice —
ISim only resolves a `..`-relative path when `file_open` runs in a procedure or
a process body, and it returns `status_error` if one file object is opened
twice. GHDL accepts either form, so the procedure version is the common
denominator.

## 7.12 Packages, types and arrays

A **package** groups constants, types and functions under a name. `templates_pkg`
is the generated one:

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

  constant TEMPLATES : template_array_t(0 to TEMPLATES_N - 1) := ( ... );
  constant PERSON_ID_OF_TEMPLATE : id_vector_t(0 to TEMPLATES_N - 1) := ( ... );
end package templates_pkg;
```

* `natural range <>` means "unconstrained": the size is given when the type is
  used (`template_array_t(0 to 199)`).
* `TEMPLATES` is a 2-D constant: 200 entries, each a 256-element array of
  8-bit vectors. It is 51,200 bytes of data embedded in the design.
* The package has an empty `package body` because there are no function bodies.

## 7.13 Instantiating a module

Modern, preferred style (used everywhere here):

```vhdl
u_abs : entity work.abs_diff(rtl)
  generic map (DATA_W => PIXEL_W)
  port map (
    a => query_dout,
    b => rom_dout,
    y => diff
  );
```

Read it as: "instance `u_abs` of entity `abs_diff`, architecture `rtl`, with
generic `DATA_W` set to 8, connected by name". `=>` means association by name,
so port order does not matter. This is **direct instantiation**; it needs no
`component` declaration, which removes a whole class of copy-paste errors.

`open` means "leave this output unconnected", for example
`best_distance => open` in the demo wrapper.

## 7.14 `assert`, `report`, `severity`

VHDL can check conditions at elaboration or during simulation:

```vhdl
assert ACC_W >= DATA_W
  report "sad_accumulator: ACC_W must be at least DATA_W"
  severity failure;

assert (2 ** ACC_W - 1) >= N * (2 ** DATA_W - 1)
  report "sad_accumulator: accumulator too narrow for N * (2^DATA_W - 1)"
  severity failure;
```

* These are **concurrent assertions**, executed once at elaboration. If the
  inequality fails, the design refuses to build/simulate. This documents and
  enforces the 16-bit proof in code.
* `severity note` prints a message and continues.
* `severity failure` stops the simulation (and normally makes the simulator
  exit with an error status).

This last fact is used cleverly by every testbench:

```vhdl
assert false report "SIM OK" severity failure;
```

A *deliberately failing* assertion is the project's "simulation finished
successfully" signal. That is why `ghdl:error: assertion failed` together with
`SIM OK` in the log means **success**, not failure. If you see `FAIL:` in the
log instead, the self-check found a real error.

## 7.15 `textio`: reading files in testbenches only

The synthesizable RTL contains no file I/O. The testbenches use
`std.textio`:

```vhdl
use std.textio.all;

file f_image : text;
variable ln  : line;
variable hs  : string(1 to 2);

file_open(f_image, "data/test_images/s01_img06.txt", read_mode);
readline(f_image, ln);
read(ln, hs);                 -- read two characters, e.g. "37"
query(i) := hex_byte(hs);     -- convert hex text to an integer
file_close(f_image);
```

* `text`, `line`, `readline`, `read`, `write`, `writeline`, `endfile`,
  `file_open`, `file_close` are simulation-only. XST would reject them, which
  is why they never appear in `rtl/`.
* `resolve_path` tries `data/...`, then `../data/...`, then `../../data/...`,
  so a testbench runs from the repository root **or** from the `ise/`
  directory. That is a small but important usability trick: ISE's working
  directory is usually `ise/`, while the command-line drivers run from the
  repository root. It is a procedure with a separate file object per candidate
  for the two ISim reasons above — reuse one object and the second `file_open`
  reports `status_error` instead of probing the path.
* `expected_labels.csv` is parsed by hand (find the comma, parse the decimal
  digits). This keeps the testbench VHDL-93 and dependency-free.

## 7.16 Procedures and `wait` in testbenches

Procedures group statements:

```vhdl
procedure tick is
begin
  wait until rising_edge(clk);
  wait for 1 ns;
end procedure tick;
```

`wait` is allowed only in a process with no sensitivity list (a testbench
process), never in synthesizable RTL. The `wait for 1 ns` is the delta-cycle
settling delay mentioned in 7.4.

## 7.17 What "synthesizable" means

A construct is synthesizable if it can be turned into gates and memory. Not
synthesizable (or not used here):

* `after` delays, `wait for` in RTL
* file I/O (`textio`)
* `real` / floating point
* dynamic allocation, access types (pointers)
* VHDL-2008-only constructs such as `process(all)`, `std.env.stop`,
  `ieee.fixed_pkg`

The rules in `docs/00_audit.md` exist exactly to keep every RTL file inside the
synthesizable subset: VHDL-93, `std_logic_1164` + `numeric_std`, one clock,
synchronous reset, no latches, no tri-states, no file I/O.

## 7.18 Quick reference: construct -> hardware

| VHDL | Hardware it becomes |
|---|---|
| `signal x : std_logic;` assigned in a clocked process | 1 flip-flop |
| `signal v : std_logic_vector(15 downto 0);` clocked | 16 flip-flops |
| `a + b` | adder |
| `a < b` | comparator |
| `if/else` on a value | multiplexer |
| `case state` | next-state logic / decoder |
| `with sel select` | multiplexer/decoder |
| process reading `mem(addr)` on a clock edge | synchronous RAM/ROM (BRAM if large) |
| constant array read at elaboration | ROM contents |
| `abs(a-b)` written as two subtractions | subtractor + comparator/mux |
| `&` concatenation | wiring |
| `resize` | zero/sign extension wiring |

---

# 8. Every RTL file explained

This chapter walks through `rtl/` in dependency order. Read it with the source
open next to you.

## 8.1 `templates_pkg.vhd` (generated, 3,864 lines)

**What it is:** a VHDL package containing the complete face database as
constants. Do not edit it by hand; it is produced by
`scripts/prepare_data.py`.

Key declarations:

```vhdl
constant IMG_SIZE     : natural := 16;
constant IMG_PIXELS   : natural := 256;
constant PERSONS      : natural := 40;
constant EXEMPLARS    : natural := 5;
constant TEMPLATES_N  : natural := 200;
constant PIXEL_W      : natural := 8;
constant PERSON_ID_W  : natural := 6;
```

`TEMPLATES` has 200 entries; entry `t` is a 256-byte image:

```vhdl
-- template 0: person 01, training image 1
(
  x"2E", x"32", x"3B", ...   -- 16 bytes per line, 16 lines
),
```

`PERSON_ID_OF_TEMPLATE` maps each index to its person:

```vhdl
constant PERSON_ID_OF_TEMPLATE : id_vector_t(0 to TEMPLATES_N - 1) := (
  "000001", "000001", "000001", "000001", "000001",   -- templates 0..4  -> person 1
  "000010", ...                                        -- templates 5..9  -> person 2
  ...
  "101000"                                             -- template 199    -> person 40
);
```

Why a package and not a `.mem` file read at runtime? Because hardware cannot
read a text file. Constants are baked into the bitstream. XST turns the
synchronous read of this constant into a block ROM.

**What to say:** "The 200 templates are a compile-time constant package. The
generator writes both `data/templates_pkg.vhd` and `rtl/templates_pkg.vhd` so
the RTL always compiles exactly the data that was evaluated."

## 8.2 `template_rom.vhd`

**Purpose:** present the template package as a normal synchronous ROM with an
address input and a data output.

```vhdl
constant MEM_DEPTH : natural := TEMPLATES_N * IMG_PIXELS;  -- 51,200

type flat_rom_t is array (natural range <>) of std_logic_vector(PIXEL_W - 1 downto 0);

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
end function;

constant ROM : flat_rom_t(0 to MEM_DEPTH - 1) := flatten_templates;
```

The read is registered:

```vhdl
if rising_edge(clk) then
  if rst = '1' then
    dout_reg <= (others => '0');
  else
    idx := to_integer(unsigned(addr_i));
    if idx < MEM_DEPTH then
      dout_reg <= ROM(idx);
    else
      dout_reg <= (others => '0');   -- out-of-range reads as 0
    end if;
  end if;
end if;
```

**Why flatten the 2-D array?** The old design indexed a 2-D package constant
dynamically (`ROM(i)(bin)`), which XST does not like. A single flat address into
a 1-D constant array is the pattern XST maps reliably to BRAM. This is
documented in `docs/00_spec`/`scripts/xst_check.md` and is a good engineering
story to tell.

**Latency:** one clock. Address on edge N, data available after edge N.

## 8.3 `abs_diff.vhd`

Purely combinational. Two unsigned bytes in, their absolute difference out.

```vhdl
p_abs : process(a, b)
  variable ia, ib, diff : integer range 0 to 2 ** DATA_W - 1;
begin
  ia := to_integer(unsigned(a));
  ib := to_integer(unsigned(b));
  if ia >= ib then
    diff := ia - ib;
  else
    diff := ib - ia;
  end if;
  y <= std_logic_vector(to_unsigned(diff, DATA_W));
end process;
```

Why integer variables? For an 8-bit type the range is 0..255, so the
synthesiser knows the exact width. The alternative
`abs(signed(a) - signed(b))` would need a signed type and sign extension; this
version is explicit and exact for all 65,536 input pairs, which the testbench
proves exhaustively.

Hardware: a subtracter and a multiplexer (or a comparator plus subtracter),
about 8 LUTs.

## 8.4 `sad_accumulator.vhd`

One 16-bit register with three synchronous controls.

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
end process;
```

Priority: `rst` > `clear` > `enable`. Clear wins over enable so a new template
always starts from zero even if both are high.

The elaboration assertions enforce the width mathematics:

```vhdl
assert (2 ** ACC_W - 1) >= N * (2 ** DATA_W - 1)
  report "sad_accumulator: accumulator too narrow for N * (2^DATA_W - 1)"
  severity failure;
```

Hardware: 16 flip-flops, a 16-bit adder, and a 16-bit 2:1 multiplexer for the
clear.

## 8.5 `min_tracker.vhd`

Keeps the best result seen so far.

```vhdl
signal min_reg    : unsigned(DIST_W - 1 downto 0) := (others => '1');
signal person_reg : std_logic_vector(PERSON_ID_W - 1 downto 0) := (others => '0');

p_min : process(clk)
begin
  if rising_edge(clk) then
    if rst = '1' or clear = '1' then
      min_reg    <= (others => '1');   -- 65,535
      person_reg <= (others => '0');   -- "no result"
    elsif valid = '1' and unsigned(dist_i) < min_reg then
      min_reg    <= unsigned(dist_i);
      person_reg <= id_i;
    end if;
  end if;
end process;
```

Three details worth explaining:

1. **Empty value = all ones = 65,535.** The largest possible SAD is 65,280,
   so the first valid sample is always strictly smaller and always registers.
2. **Strict `<` is the tie-break.** Equal distances do not replace the
   incumbent. Because templates arrive in ascending person order, the lowest
   person ID wins ties. The comment in the file says exactly this.
3. **`clear` in IDLE.** The controller clears the tracker while idle, so a new
   classification starts clean. The result is valid during `DONE` and for the
   first idle cycle; the demo wrapper registers it so the display holds.

Hardware: 16-bit comparator, 16-bit register, 6-bit register.

## 8.6 `face_id_fsm.vhd`

The brain. Two processes plus concurrent output decoding.

**State type:**

```vhdl
type fsm_state_t is (IDLE, LOAD_QUERY, COMPARE, CMP_LAST, UPDATE_MIN, DONE);
```

**Next-state process (combinational):**

```vhdl
p_next : process(state, start, pixel_valid, load_count, pixel_idx, template_idx)
begin
  next_state <= state;                    -- default: stay (prevents a latch)
  case state is
    when IDLE =>
      if start = '1' then next_state <= LOAD_QUERY; end if;
    when LOAD_QUERY =>
      if pixel_valid = '1' and load_count = IMG_PIXELS - 1 then
        next_state <= COMPARE;
      end if;
    when COMPARE =>
      if pixel_idx = IMG_PIXELS - 1 then next_state <= CMP_LAST; end if;
    when CMP_LAST =>
      next_state <= UPDATE_MIN;
    when UPDATE_MIN =>
      if template_idx = TEMPLATES_N - 1 then
        next_state <= DONE;
      else
        next_state <= COMPARE;
      end if;
    when DONE =>
      next_state <= IDLE;
    when others =>
      next_state <= IDLE;
  end case;
end process;
```

The default `next_state <= state` before the `case` is important: it guarantees
that every path assigns the signal, so no latch is inferred.

**State register and counters (clocked):**

```vhdl
p_seq : process(clk)
begin
  if rising_edge(clk) then
    if rst = '1' then
      state <= IDLE; load_count <= 0; pixel_idx <= 0;
      template_idx <= 0; cmp_valid <= '0';
    else
      state <= next_state;
      case state is
        when IDLE =>
          load_count <= 0; cmp_valid <= 0;
        when LOAD_QUERY =>
          if pixel_valid = '1' and load_count < IMG_PIXELS - 1 then
            load_count <= load_count + 1;
          end if;
          if next_state = COMPARE then
            pixel_idx <= 0; template_idx <= 0; cmp_valid <= '0';
          end if;
        when COMPARE =>
          cmp_valid <= '1';                       -- pipeline has filled
          if pixel_idx < IMG_PIXELS - 1 then
            pixel_idx <= pixel_idx + 1;
          end if;
        when CMP_LAST =>
          cmp_valid <= '0';
        when UPDATE_MIN =>
          pixel_idx <= 0; cmp_valid <= '0';
          if template_idx < TEMPLATES_N - 1 then
            template_idx <= template_idx + 1;
          end if;
        when DONE =>
          null;
        when others =>
          state <= IDLE;
      end case;
    end if;
  end if;
end process;
```

Note the `case state is` uses the **current** state while `state <= next_state`
already queued the next one. This is the classic two-process FSM style: the
clocked process stores the state, the combinational process decides it. It is
easy to review and avoids mixing next-state logic with datapath registers.

**Counter ranges:** `load_count`, `pixel_idx` are
`integer range 0 to IMG_PIXELS - 1` (0..255) and `template_idx` is
`integer range 0 to TEMPLATES_N - 1` (0..199). The narrowed ranges let XST
minimise the counters; an earlier version with `0 to IMG_PIXELS` produced a
warning about a constant-zero flip-flop, which was fixed (see
`xst_check.md`).

**Why `cmp_valid`?** Because the memories are registered. On the first
`COMPARE` clock the data is not there yet, so `acc_enable` must stay low.
`cmp_valid` goes high on the next clock and stays high. This is the one and
only pipeline subtlety in the design.

## 8.7 `face_id_top.vhd` (the main module)

This is the file to open first in a presentation. It is structural: it
instantiates and wires the blocks.

**Address constants computed at elaboration:**

```vhdl
constant PIXEL_ADDR_W_C : natural := bits_needed(IMG_PIXELS - 1);     -- 8
constant TPL_IDX_W_C    : natural := bits_needed(TEMPLATES_N - 1);   -- 8
constant ROM_ADDR_W_C   : natural := TPL_IDX_W_C + PIXEL_ADDR_W_C;   -- 16
```

**The query memory:**

```vhdl
p_query_mem : process(clk)
begin
  if rising_edge(clk) then
    if load_we = '1' then
      query_mem(to_integer(unsigned(pixel_count))) <= pixel_i;
    end if;
    query_dout <= query_mem(to_integer(unsigned(pixel_addr)));
  end if;
end process;
```

One process gives both a write port (during load) and a registered read port
(during compare). XST maps it to a dual-port block RAM. Note that the write
address is `pixel_count` and the read address is `pixel_addr`; the FSM
generates both.

**The person lookup without a divider:**

```vhdl
person_from_rom <= PERSON_ID_OF_TEMPLATE(to_integer(unsigned(template_idx)));
```

**The datapath instantiation:**

```vhdl
u_rom : entity work.template_rom(rtl)
  generic map (ADDR_W => ROM_ADDR_W_C)
  port map (clk => clk, rst => rst, addr_i => rom_addr, dout_o => rom_dout);

u_abs : entity work.abs_diff(rtl)
  generic map (DATA_W => PIXEL_W)
  port map (a => query_dout, b => rom_dout, y => diff);

u_sad : entity work.sad_accumulator(rtl)
  generic map (N => IMG_PIXELS, DATA_W => PIXEL_W, ACC_W => 16)
  port map (clk => clk, rst => rst, clear => acc_clear, enable => acc_enable,
            data_i => diff, sum_o => sad_sum);

u_min : entity work.min_tracker(rtl)
  generic map (DIST_W => 16, PERSON_ID_W => 6)
  port map (clk => clk, rst => rst, clear => min_clear, valid => min_valid,
            dist_i => sad_sum, id_i => person_from_rom,
            min_o => min_dist, person_o => person_id);
```

The wiring is visible in one screen: query RAM and template ROM feed
`abs_diff`, which feeds the accumulator, which feeds the min tracker together
with the person lookup. The FSM drives every control input.

**The `PIXELS_PER_CLK_G` generic** is a documented placeholder for a future
4-pixel-wide datapath. Only 1 is implemented; any other value fails at
elaboration with an explicit assertion. This is honest: it shows the intended
extension point without pretending it exists.

## 8.8 `seg7.vhd`

A pure combinational hex-to-7-segment decoder. Bit order is
`seg_o(6..0) = (a, b, c, d, e, f, g)`, active high (common-cathode display).

```vhdl
with bin_i select
  seg_o <= "1111110" when x"0",   -- segments a b c d e f
           "0110000" when x"1",   -- b c
           ...
           "1000111" when x"F",
           "0000000" when others;
```

For a common-anode board, invert the outputs. The testbench checks all 16
inputs against an independent table.

## 8.9 `person_display.vhd`

Turns the 6-bit ID into LEDs and two decimal digits:

```vhdl
led_o <= person_id_i;                    -- raw binary on 6 LEDs

value := to_integer(unsigned(person_id_i));
tens_nibble <= std_logic_vector(to_unsigned(value / 10, 4));
ones_nibble <= std_logic_vector(to_unsigned(value rem 10, 4));

u_tens : entity work.seg7(rtl) port map (bin_i => tens_nibble, seg_o => tens_o);
u_ones : entity work.seg7(rtl) port map (bin_i => ones_nibble, seg_o => ones_o);
```

ID 0 (idle) displays "00". Division by the constant 10 is synthesised as small
combinational logic; no divider IP and no sequential logic are needed. The
testbench checks IDs 0, 1, 9, 10, 25, 40 and 63.

## 8.10 `uart_rx.vhd`

8N1 receiver with 16x oversampling. Three processes:

1. **Baud tick:** one pulse every `CLK_HZ_G / BAUD_G / 16` clocks. At 50 MHz
   and 115200 baud: 434 clocks/bit and 27 clocks/tick.
2. **Two-flop synchroniser** for the asynchronous `rx_i` pin:
   `rx_sync <= rx_sync(0) & rx_i;`. This is standard practice for any signal
   coming from outside the FPGA clock domain; it prevents metastability.
3. **Receive FSM:** `IDLE -> START_BIT -> DATA_BITS -> STOP_BIT`.
   * A falling edge (`rx_sync = "10"`) starts a frame.
   * The centre of the start bit is sampled after 8 ticks; if the line is
     already high it was a glitch and the receiver returns to `IDLE`.
   * Each data bit is sampled at its centre (16 ticks apart), LSB first,
     shifted into `shift_reg`.
   * A frame is accepted only if the stop bit is `'1'`; otherwise it is
     dropped. `valid_o` is a one-clock strobe.

Elaboration assertions reject impossible configurations
(`CLKS_PER_BIT_C >= 32`). This is a nice example of using `assert` as a
configuration check.

## 8.11 `uart_tx.vhd`

8N1 transmitter, LSB first. `start_i` is a one-clock request; `data_i` is
latched; the FSM is `IDLE -> START_BIT -> DATA_BITS -> STOP_BIT`. `busy_o` is
high during the frame and `done_o` pulses for one clock after the stop bit.
The shift register is `shift_reg <= '0' & shift_reg(7 downto 1)` and the output
bit is `shift_reg(0)`.

## 8.12 `uart_face_id_top.vhd` (demo top)

Wires the UART blocks to the classifier and the display. The receive side is a
five-state machine:

```
WAIT_HDR1 -> WAIT_HDR2 -> LOAD_IMAGE -> CLASSIFY -> REPLY -> WAIT_HDR1
```

* `WAIT_HDR1`: wait for `0xA5`.
* `WAIT_HDR2`: wait for `0x5A`; a wrong byte returns to `WAIT_HDR1`.
* On `0x5A`, `core_start = '1'` for one clock, starting the classifier.
* `LOAD_IMAGE`: `core_valid = rx_valid`, so the next 256 received bytes are
  streamed as pixels. `byte_count` counts 0..255.
* `CLASSIFY`: wait for `core_done`, latch `core_id` into `result_id`, start the
  reply.
* `REPLY`: send three ASCII bytes `tens`, `ones`, `LF`. `tx_idx` walks 0,1,2.

The reply bytes are computed combinationally:

```vhdl
with tx_idx select
  tx_data <= std_logic_vector(to_unsigned(48 + id_int / 10, 8)) when 0,
             std_logic_vector(to_unsigned(48 + id_int rem 10, 8)) when 1,
             x"0A" when others;               -- LF
```

48 is the ASCII code of `'0'`. So person 7 replies `0x37 0x30 0x0A` = `"70\n"`.

`result_id` drives both the LEDs and the 7-segment displays, and it holds until
the next successful classification. That is why the board keeps showing the
answer after the transfer ends.

---

# 9. Testbenches: how the design is proven correct

A **testbench** (TB) is VHDL that has no ports and instantiates the design
under test (DUT). It drives inputs, waits, reads outputs and checks them with
`assert`. Every entity in this project has one, and the final regression checks
the whole system.

## 9.1 The 11 testbenches

| Testbench | DUT | What it checks |
|---|---|---|
| `tb_abs_diff` | `abs_diff` | **all 65,536** input pairs, expected computed independently |
| `tb_sad_accumulator` | `sad_accumulator` | ramp sum, idle hold, clear, worst case 0xFF -> 65,280 |
| `tb_min_tracker` | `min_tracker` | first sample, larger ignored, smaller accepted, **tie keeps incumbent**, clear/reset |
| `tb_template_rom` | `template_rom` | all 51,200 addresses against `data/templates.mem`, reset, out-of-range |
| `tb_face_id_top_tb` | `face_id_top` | one held-out image, template mapping, golden SAD, exact ID and distance |
| `face_id_regression_tb` | `face_id_top` | **all 200 held-out images**, accuracy must be exactly 192/200, tie-break, stored image distance 0 |
| `tb_uart_rx` | `uart_rx` | six bytes including 0x00/0xFF/header, plus a corrupted frame that must be rejected |
| `tb_uart_tx` | `uart_tx` | four bytes decoded bit by bit (start, 8 LSB-first data, stop), `done` count |
| `tb_seg7` | `seg7` | all 16 nibbles against an independent pattern table |
| `tb_person_display` | `person_display` | LEDs, tens and ones for IDs 0,1,9,10,25,40,63 |
| `tb_uart_face_id_top` | `uart_face_id_top` | full end-to-end: header + 256 pixels -> reply + LEDs + displays |

## 9.2 What "self-checking" means

The TB computes the expected value **independently** (not by calling the DUT),
then compares:

```vhdl
if to_integer(unsigned(person_id)) /= expected_person then
  errors := errors + 1;
  report "FAIL: person_id=..." severity error;
end if;

assert errors = 0
  report "FAIL: tb_face_id_top_tb mismatches = " & integer'image(errors)
  severity failure;
report "PASS: ..." severity note;
assert false report "SIM OK" severity failure;
```

`tb_abs_diff` is exhaustive: two nested loops over 0..255 produce 65,536
comparisons, so that block is proven for every possible input, not sampled.
`tb_template_rom` compares all 51,200 bytes against the `.mem` file. The
regression compares the RTL against a Python golden model that was computed
offline; because SAD is integer-exact, any difference (even by 1) is a bug.

## 9.3 The one-image testbench (`tb_face_id_top_tb`)

This is the best one to show live. It:

1. Checks all 200 `PERSON_ID_OF_TEMPLATE` entries against `t/5 + 1`.
2. Reads `data/test_images/s01_img06.txt` (256 hex lines).
3. Reads the expected person from `data/expected_labels.csv`.
4. Reads `data/templates.mem` and recomputes the winning SAD in plain integer
   VHDL, independently of the RTL.
5. Resets the DUT, pulses `start`, streams the 256 pixels, waits for `done`.
6. Asserts `person_id = expected` and `best_distance = golden SAD`.

Its log on this machine:

```
checked 200 template->person mappings
golden person=1, distance=5681
PASS: face_id_top identified data/test_images/s01_img06.txt as person 1 with SAD 5681
SIM OK
```

## 9.4 The regression (`face_id_regression_tb`)

It loops over all 40 persons and images 6..10, runs each through the DUT, and
counts correct answers. It also:

* checks the label file agrees with the loop index;
* runs a stored training image (`s01_img01.txt`) and requires person 1,
  distance 0;
* drives a separate `min_tracker` instance with equal distances (person 5 then
  person 3) and requires the incumbent person 5 to survive, then a smaller
  distance (person 7) and requires an update.

The pass criteria are exact:

```vhdl
assert total   = GOLDEN_TOTAL     -- 200
assert correct = GOLDEN_CORRECT   -- 192
assert accuracy = 192*100/200     -- 96
assert errors  = 0
```

Verified output:

```
tie-break PASS (lowest person ID wins)
stored training image PASS (person 1, distance 0)
accuracy = 192/200 = 96%
PASS: face_id_regression matched the Python golden model exactly 96% (192/200)
SIM OK
```

## 9.5 Why a failing assert is the success signal

VHDL-93 has no `std.env.stop` (that is VHDL-2008). The project therefore ends
every TB with:

```vhdl
assert false report "SIM OK" severity failure;
```

The simulators treat it as an assertion failure and may return a non-zero exit
code, so the driver scripts look for the text `SIM OK` and the absence of
`FAIL:` instead of trusting the exit code. This is documented in the README and
in both `.bat` drivers. When you run a TB manually and see a red assertion, read
the message: if it says `SIM OK`, everything passed.

## 9.6 Testbench clocks

Simulation clocks are chosen for speed, not for the hardware:

* `tb_face_id_top_tb`: 5 ns half period -> 100 MHz.
* `face_id_regression_tb`: 2 ns half period -> 250 MHz (200 images x ~52k
  cycles is a long event-driven run).
* UART tests: 20 ns period (50 MHz) so the baud generator matches the real
  configuration.

The design itself has no absolute time assumptions; only the UART generics
depend on the clock frequency.

---

# 10. Regenerating the data (Python)

## 10.1 What `prepare_data.py` does

1. Finds the ORL folder (subject folders `s1..s40`, or flat names like
   `s1_1.jpg`). It prints the structure it found.
2. Converts every image to grayscale and resizes it to `--size` (default 16).
3. Splits images 1..K (default 5) into training and K+1..10 into test.
4. Writes:
   * `data/templates.mem` - every template pixel as 2 hex digits per line;
   * `data/templates_pkg.vhd` - the VHDL constant package;
   * `data/test_images/sXX_imgYY.txt` - 256 hex lines per test image;
   * `data/training_images/sXX_imgYY.txt` - 256 hex lines per stored image;
   * `data/expected_labels.csv` - `file,person_id`.
5. Copies the package to `rtl/templates_pkg.vhd` (unless `--no-rtl-copy`).
6. Reads the generated files back and runs a pure-Python integer SAD golden
   model, printing accuracy for the selected mode and a cross-check for the
   other mode.

Options:

```powershell
python scripts/prepare_data.py --K 5 --size 16 --mode exemplar
python scripts/prepare_data.py --mode mean
python scripts/prepare_data.py --dataset path\to\att_faces_jpg
python scripts/prepare_data.py --no-rtl-copy
```

Expected default output:

```
accuracy      : 96.00% (192/200)
cross-check   : mean mode = 85.50% (171/200)
```

## 10.2 The important caveat

The ORL JPEGs are **not** in this checkout (`legacy/` and
`att_faces_jpg/` are absent). `prepare_data.py` will stop with
"Dataset folder not found" unless you pass `--dataset` pointing at a folder of
40 subject directories with 10 images each.

This does not break anything: `data/` is already generated and committed, and
every testbench uses those files. To regenerate, obtain the AT&T/ORL set again
(40 folders `s1..s40`, files `1.jpg..10.jpg`) and run:

```powershell
python scripts/prepare_data.py --dataset C:\path\to\att_faces_jpg
```

You need Python 3 with `Pillow` and `numpy`:

```powershell
pip install pillow numpy
```

## 10.3 Why the golden model is trustworthy

`evaluate()` in `prepare_data.py` does exactly the same integer SAD as the
hardware, in the same order, with the same strict-`<` tie-break:

```python
for template_person, pixels in templates:
    distance = sad(query, pixels)
    if best_distance < 0 or distance < best_distance:
        best_distance = distance
        best_person = template_person
```

Because both models are exact integer arithmetic, the 192/200 result can be
reproduced bit-for-bit by the RTL, and the regression test asserts exactly
that. This is much stronger than "looks about right": the two independent
implementations must agree on every one of the 200 answers and on every
distance.
 ---

# 11. Running the project in Visual Studio Code

You do **not** need ISE to simulate. GHDL is a free, open-source VHDL
simulator that runs from the command line, and VS Code can drive it with tasks.
This is the fastest way to develop and debug.

## 11.1 What you need

| Tool | Purpose | Install |
|---|---|---|
| VS Code | editor + task runner | already installed on this machine |
| GHDL | VHDL analysis / elaboration / simulation | `winget install --id ghdl.ghdl.ucrt64.mcode` |
| GTKWave (optional) | view `.vcd` waveforms | `winget install gtkwave` |
| Python 3 + Pillow + numpy (optional) | regenerate data, golden model | `pip install pillow numpy` |

On this machine GHDL **6.0.0** is already installed and on `PATH`, and
`git` is available. If you install GHDL while VS Code is open, **restart VS
Code** (or open a new terminal) so the updated `PATH` is visible.

Check it in the VS Code terminal (`` Ctrl+` ``):

```powershell
ghdl --version
```

You should see a line starting with `GHDL`.

## 11.2 Open the right folder

Use **File > Open Folder** and choose the **repository root**:

```
C:\Users\aria\Desktop\uni-codes\face_id_ise
```

Open the root, **not** `rtl/` or `ise/`. Every path in the testbenches is
relative to the root (`data/test_images/...`), and the task definitions assume
the root as working directory.

## 11.3 Recommended extensions

* **VHDL** (publisher `puorc`) - syntax highlighting, snippets, basic
  navigation.
* **VHDL Language Server** (optional) - completion and go-to-definition; it
  uses GHDL under the hood.
* **Python** (Microsoft) - for `scripts/*.py`.
* **WaveTrace** (optional) - preview `.vcd` waveforms inside VS Code instead
  of GTKWave.

The project folder now contains `.vscode/extensions.json`, so VS Code will
offer these when you open the folder. The same folder also has `tasks.json`
(the tasks below) and `settings.json` (VHDL file associations, 80-column
ruler).

## 11.4 The included VS Code tasks

`.vscode/tasks.json` defines these tasks (press `Ctrl+Shift+P`, type
"Tasks: Run Task"):

| Task | What it runs |
|---|---|
| `VHDL: full GHDL regression` | `scripts\run_sim_ghdl.bat` - all 12 RTL files + 11 TBs |
| `VHDL: run one testbench` | asks which TB, then runs it and prints the log |
| `VHDL: waveform for one testbench` | runs with `--vcd` and opens GTKWave |
| `Python: list serial ports` | `python scripts/send_image.py --list` |
| `Python: UART dry run (dump frame)` | writes the exact UART bytes to a file |
| `Python: regenerate data (needs ORL)` | `python scripts/prepare_data.py` |

`Ctrl+Shift+B` runs the default build task, which is the full regression.

## 11.5 The 60-second workflow

1. Open the root folder in VS Code.
2. `` Ctrl+` `` opens the integrated terminal.
3. Run the regression:

```powershell
.\scripts\run_sim_ghdl.bat
```

4. Read the last lines:

```
=== SIMULATION SUMMARY ===
  All 11 testbenches reached SIM OK.
  Regression: 192/200 = 96% (exact match with the Python golden model).
  Serial demo: end-to-end UART -> ID -> reply / LEDs / 7-segment checked.
  Logs: ...\scripts\ghdl_work\*.log
```

5. To see one result in detail:

```powershell
Get-Content .\scripts\ghdl_work\tb_face_id_top_tb.log
Get-Content .\scripts\ghdl_work\face_id_regression_tb.log
```

## 11.6 Run a single testbench by hand

This is what `scripts/run_tb_ghdl.bat` automates:

```powershell
$work = "scripts\ghdl_work"
if (Test-Path $work) { Remove-Item -Recurse -Force $work }
New-Item -ItemType Directory -Path $work | Out-Null

$rtl = @(
  "rtl\templates_pkg.vhd","rtl\template_rom.vhd","rtl\abs_diff.vhd",
  "rtl\sad_accumulator.vhd","rtl\min_tracker.vhd","rtl\face_id_fsm.vhd",
  "rtl\face_id_top.vhd","rtl\seg7.vhd","rtl\person_display.vhd",
  "rtl\uart_rx.vhd","rtl\uart_tx.vhd","rtl\uart_face_id_top.vhd"
)
ghdl -a --std=93c --workdir=$work $rtl
ghdl -a --std=93c --workdir=$work tb\tb_face_id_top_tb.vhd
ghdl -e --std=93c --workdir=$work tb_face_id_top_tb
ghdl -r --std=93c --workdir=$work tb_face_id_top_tb
```

The last command prints the PASS report. GHDL then exits with a non-zero status
because of the deliberate `SIM OK` failing assert; that is expected. If you run
it in PowerShell, `$LASTEXITCODE` will be non-zero but the simulation passed.

**Analysis order matters.** `templates_pkg.vhd` must be analysed before
`template_rom.vhd`, because the ROM `use`s the package. The drivers already use
the correct order.

## 11.7 Waveforms

Add `--vcd` to the run command:

```powershell
ghdl -r --std=93c --workdir=$work tb_face_id_top_tb --vcd=$work\top.vcd
gtkwave $work\top.vcd
```

In GTKWave, useful signals to add:

* `clk`, `rst`, `start`, `pixel_valid`, `done`
* `person_id[5:0]`, `best_distance[15:0]`
* inside the DUT: `state`, `template_idx`, `pixel_idx`, `sad_sum`, `min_dist`

Do **not** generate a VCD for `face_id_regression_tb`: 200 images x 52k cycles
produces a very large file (the old project once had hundreds of megabytes of
waveforms). Use the one-image TB for waveforms.

## 11.8 Editing and re-running

* Change VHDL, save, run the task again. The driver wipes and rebuilds its work
  library every time, so there is no stale-library problem.
* GHDL error messages include `file:line:column`. Click them in the terminal
  (VS Code makes them jump to the file).
* If you change `data/` or the generated package, re-run the regression; the
  TBs read the files from disk.

## 11.9 VS Code troubleshooting

| Symptom | Cause / fix |
|---|---|
| `ghdl` is not recognised | GHDL not on PATH, or VS Code opened before installing it. Reopen VS Code. |
| `cannot open data/test_images/...` | You opened the wrong folder or run from `ise/`. Open the repository root. |
| Command exits with code 1 but log says `SIM OK` | Expected: the TB ends with a failing assert on purpose. |
| Red squiggles but GHDL is happy | The editor extension may not know `numeric_std` overloads. Trust GHDL. |
| Waveform task says GTKWave not found | `winget install gtkwave`, or open the `.vcd` with another viewer. |
| Simulation seems frozen on the regression | It simulates ~10 million cycles. Wait 30-60 s; it is not stuck. |

---

# 12. Running the project in Xilinx ISE 14.7

## 12.1 What ISE is and what it will do for you

ISE (Integrated Synthesis Environment) 14.7 is Xilinx's legacy toolchain for
Spartan-6 and older devices. It contains:

* **XST** - the VHDL synthesiser (VHDL -> gates/BRAM),
* **ISim** - the simulator (alternative to GHDL),
* **Project Navigator** - the GUI,
* **NGDBuild, MAP, PAR** - translate, map, place and route,
* **BitGen** - create the `.bit` file,
* **iMPACT** - program the FPGA over JTAG.

The project ships two ready-made ISE projects:

| Project | Top entity | Constraints | Use |
|---|---|---|---|
| `ise/face_id.xise` | `face_id_top` | `ise/face_id.ucf` | core, pixel-stream interface |
| `ise/face_id_demo.xise` | `uart_face_id_top` | `ise/uart_face_id.ucf` | UART + LEDs + 7-segment demo |

Both are **generated** by `scripts/create_ise_project.tcl`. You can open them,
or regenerate them if you add/remove files.

## 12.2 Open the project

1. Start **Xilinx ISE 14.7 > ISE Design Suite > ISE Design Tools > Project
   Navigator**.
2. **File > Open Project...** and select
   `ise\face_id.xise` (or `face_id_demo.xise`).
3. The Sources pane has a view selector at the top: **Implementation** or
   **Simulation**. This is the most important control in ISE:
   * **Implementation** shows only the synthesizable RTL + the UCF.
   * **Simulation** additionally shows the 11 testbenches.
   The generated project already puts the TBs in the Simulation view only, so
   they are never synthesised.

Device settings baked into the project: **Spartan-6, xc6slx9, tqg144, speed
-2**, synthesis **XST**, simulator **ISim**, VHDL standard **VHDL-93**.

## 12.3 Simulate with ISim

1. Switch the Sources view to **Simulation**.
2. Expand the tree. Select the testbench you want as the **top module**, e.g.
   `tb_face_id_top_tb`.
3. In the Processes pane, double-click **ISim Simulate Behavioral Model**.
4. ISim compiles the RTL and the TB, runs it, and opens the waveform window.
5. Look at the **Console** (or `Transcript`) for the `report` messages:
   `PASS: ...`, `accuracy = 192/200 = 96%`, and finally `SIM OK`.

The project sets **Simulation Run Time ISim** to `100 ms`. Keep it that high:
one image costs ~206 µs of simulated time (256 pixel loads + 200 × 256 SAD
cycles at 4 ns) and the 200-image regression needs ~41 ms. With the ISE
default of `1000 ns` ISim stops after a single cycle-ish and the testbench never
reaches its `SIM OK` assertion. (Right-click the testbench › **Properties...**
› **Simulation Properties** to change it.)

If **Behavioral Check Syntax** fails with `Cannot find <templates_pkg> in
library <isim_temp>`, the RTL files are missing from the Simulation view: ISE
then generates a compile list that contains nothing but the testbench, so
`use work.templates_pkg` cannot resolve. Regenerate the project with
`scripts/create_ise_project.tcl`, or add the RTL files to the Simulation view
(`xfile add ../rtl/foo.vhd -view all`, or *Project › Add Copy of Source...* and
`Add Source...` with the Simulation view selected).

Notes:

* Start with `tb_face_id_top_tb` (one image, quick). The regression simulates
  200 images and takes much longer.
* `tb_uart_face_id_top` is the end-to-end serial demo test.
* The TBs locate `data/` by trying `data/...`, `../data/...`, then
  `../../data/...`. ISim's working directory is normally `ise/`, so
  `../data` resolves. If a TB cannot find its files, set the process property
  **Working Directory** to the repository root, or launch ISim from the root.
  The probe runs inside a *procedure* with one file object per candidate
  because ISim only resolves a `..`-relative path from a procedure or process
  body, and returns `status_error` if the same file object is opened twice.
* The deliberate `SIM OK` failing assert may be reported as an assertion
  failure and make ISim exit non-zero. That is the project convention; the
  PASS/FAIL text is the real result.

`fuse.exe` but no `isim.exe` in `bin/nt64` is not a problem: fuse builds a
self-contained simulation executable (`<tb>.exe`) that is the ISim engine
itself — the same thing Project Navigator launches as `<tb>_isim_beh.exe`. Run
it directly, e.g. from `ise/`:

```
face_id_regression_tb_isim_beh.exe -intstyle ise -tclbatch run.tcl
```

with `run.tcl` holding `run 100 ms` and `exit`. ISim writes its scratch data to
`<cwd>/isim/`, so run the exe from the directory where it was built.
`scripts/run_sim_isim.bat` does exactly this for all 11 testbenches (and was
verified on the recorded environment, which has no `isim.exe`).

## 12.4 Synthesize with XST (the part that proves it is real hardware)

1. Switch to the **Implementation** view.
2. Select the top module (`face_id_top`).
3. In Processes, double-click **Synthesize - XST**.
4. Wait for the green tick. Open `ise/face_id_top_xst.xrpt` (or the Synthesis
   Report) and check:
   * Errors: **0**
   * Warnings: **0** for the core (2 benign warnings for the demo)
   * Slice registers: **62**
   * Slice LUTs: **140**
   * Block RAM/FIFO: **26 of 32** (81%)
   * Minimum period: **9.124 ns** -> **109.6 MHz** (the 50 MHz constraint is
     met with a lot of margin)

The demo top (`uart_face_id_top`) uses 139 registers and 254 LUTs, still 26
BRAMs. Its two warnings say that two bits of the TX shift register are always
zero because every reply byte is ASCII; they are harmless.

## 12.5 Implement and generate the bitstream

The full flow in Project Navigator is:

```
Synthesize - XST
  -> Implement Design
       -> Translate (NGDBuild)
       -> Map
       -> Place & Route (PAR)
  -> Generate Programming File
```

**This will fail at Translate/Map until you replace the placeholder pins.**
Both UCF files use `LOC = "Pxx"` on purpose. XST ignores the UCF, so synthesis
works, but the implementation tools need real pin numbers for your board.

### Fixing the pins

Open `ise/face_id.ucf` and replace every `"Pxx"` with the real package pin for
your board. For the core you need pins for:

```
clk, rst, start, done, person_id<0> .. person_id<5>
```

For the demo (`ise/uart_face_id.ucf`) you need:

```
clk, rst, rx_i, tx_o, busy_o,
led_o<0..5>, seg_tens_o<0..6>, seg_ones_o<0..6>
```

Rules:

* Use the **board schematic / master UCF** to get the pin names. Do not guess.
* Keep `IOSTANDARD = LVCMOS33` only if your bank is 3.3 V.
* The 7-segment outputs are **active high** (common cathode). For a
  common-anode display, invert them.
* `pixel_i`/`pixel_valid` are intentionally unconstrained: on the lab bench
  they come from a PC/test harness, not from a board connector.

### Clock

The UCF constrains `clk` to 50 MHz:

```
TIMESPEC "TS_clk" = PERIOD "clk" 20 ns HIGH 50%;
```

If your board runs at 100 MHz, change it to `10 ns`. The core itself has no
clock-frequency dependency; only the **UART generics** (`CLK_HZ_G`, `BAUD_G`)
must match the real clock, or the serial demo will not work. There is no PLL or
clock divider in the design, which is a deliberate simplification.

## 12.6 Program the FPGA

1. Connect the board and the JTAG/USB cable.
2. **Tools > iMPACT**.
3. Choose **Boundary Scan**, initialise the chain, assign the generated
   `face_id_top.bit` (or `uart_face_id_top.bit`) to the device, program.
4. For the demo, open a serial terminal at **115200 8N1** and send bytes, or
   use `scripts/send_image.py`.

## 12.7 Regenerate the ISE projects (command line)

If you add a file or change the device, regenerate instead of hand-editing the
`.xise`:

```powershell
# Core project (top face_id_top)
& 'J:\ISE\iseinstall\14.7\ISE_DS\ISE\bin\nt\xtclsh.exe' scripts\create_ise_project.tcl

# Demo project (top uart_face_id_top)
& 'J:\ISE\iseinstall\14.7\ISE_DS\ISE\bin\nt\xtclsh.exe' scripts\create_ise_project.tcl . xc6slx9 tqg144 -2 demo
```

Argument order:
`xtclsh scripts/create_ise_project.tcl [root] [device] [package] [speed] [core|demo]`.

On this machine ISE is installed under `J:\ISE\iseinstall\14.7\...`, which is
why the documentation uses that path. On another machine, use your own
`xtclsh.exe` path.

## 12.8 Standalone XST run (no GUI)

`scripts/xst_check.md` records the exact recipe. Summary:

* Write a `.prj` with one line per RTL file in dependency order:
  `work C:/.../rtl/templates_pkg.vhd`, then `template_rom.vhd`, ...
* Write a `.xst` starting with `run`, then `-ifn`, `-ifmt vhdl`, `-ofn`,
  `-ofmt NGC`, `-p xc6slx9tqg144-2`, `-top face_id_top`, `-opt_mode Speed`,
  `-rom_style Block`, and so on.
* Run `xst.exe -ifn face_id.xst -ofn face_id.srp`.

The recorded result is the one quoted in 12.4. The detail that matters: the
`.prj` line format must be `work <file>`, not `vhdl work "<file>"` (XST rejects
the latter with `Xst:2750`), and the `run` command must be the first line of
the `.xst`.

## 12.9 ISE troubleshooting

| Symptom | Cause / fix |
|---|---|
| `LOC` constraint error about `Pxx` | Replace placeholder pins with real board pins. |
| Synthesis warns "signal is constantly 0" | Usually a counter/register that can be trimmed. The shipped core has 0 warnings. |
| ISim cannot open `data/...` | Set the working directory to the repo root, or run from `ise/` (so `../data` works). |
| `isim.exe` not found | Irrelevant: `fuse` builds a self-contained exe that is the simulator. Run it with `-tclbatch`, or use `scripts/run_sim_isim.bat`. |
| Project opens with missing files | The repo was moved/copied without `rtl/` or `tb/`; the `.xise` uses relative paths (`../rtl`). |
| Bitstream builds but nothing works on the board | Wrong pins, wrong I/O standard, or wrong clock/baud generics. Check the UCF and `CLK_HZ_G`. |
| ISE crashes on Windows 11 | Run as administrator, install to a short path, or use a Windows 7/10 VM. ISE 14.7 is from 2013. |

---

# 13. The optional UART demo (send an image from your PC)

This turns the core into a standalone gadget: a PC sends 258 bytes over a
serial cable, the FPGA replies with the person number, lights six LEDs and two
7-segment displays.

## 13.1 Wire protocol

```
PC -> FPGA:  0xA5  0x5A  <256 pixel bytes, raster order y*16 + x>     (258 bytes)
FPGA -> PC:  <ASCII tens> <ASCII ones> 0x0A                            (3 bytes)
```

* 8 data bits, no parity, 1 stop bit, **115200 baud**, LSB first.
* The two header bytes are not pixels. `0xA5` arms the receiver; `0x5A`
  pulses `start`; the next 256 bytes are the image.
* The reply is decimal ASCII, e.g. person 7 -> `"70\n"` (0x37 0x30 0x0A).
* The ID stays on the LEDs/displays until the next successful classification.

## 13.2 Board wiring

| Signal | Connect to |
|---|---|
| `clk` | 50 MHz board clock (or change the UCF and `CLK_HZ_G`) |
| `rst` | push button (active high, synchronous) |
| `rx_i` | USB-UART adapter TX (3.3 V) |
| `tx_o` | USB-UART adapter RX |
| `led_o[5:0]` | six LEDs (binary ID) |
| `seg_tens_o[6:0]` | tens digit, segments a..g, active high |
| `seg_ones_o[6:0]` | ones digit, segments a..g, active high |
| `busy_o` | optional LED, high during a transaction |

Common ground between the board and the USB-UART adapter is mandatory.

## 13.3 PC script

```powershell
pip install pyserial

# list serial ports
python scripts\send_image.py --list

# send one preprocessed test image and read the ID
python scripts\send_image.py --port COM7 --image data\test_images\s01_img06.txt

# hardware-free dry run: write the exact byte stream to a file
python scripts\send_image.py --image data\test_images\s23_img10.txt --dump frame.bin
```

The script:

* loads a `data/test_images/*.txt` file (256 hex bytes) or any JPEG/PNG
  (converted with Pillow exactly like `prepare_data.py`);
* prepends `A5 5A`;
* sends the frame and reads three reply bytes;
* validates the reply (two digits + LF) and prints the person ID;
* prints the expected label from `data/expected_labels.csv` when it can.

## 13.4 Timing

At 115200 baud each byte takes 10 bit times (start + 8 data + stop):

```
258 bytes x 10 bits / 115200 = 22.4 ms   (transfer)
classification              =  1.04 ms
reply (3 bytes)             =  0.26 ms
total                       ~24 ms
```

So the round trip is about a fortieth of a second. The LED/display result is
updated immediately after classification, before the reply finishes.

## 13.5 Baud accuracy

At 50 MHz and 115200 baud the ideal is 434.03 clocks per bit. The receiver uses
16 oversampling ticks of 27 clocks = 432 clocks per bit, an error of -0.47%,
well inside the roughly +/-2% tolerance of 8N1. This is why `uart_rx.vhd` and
`uart_tx.vhd` compute their counters from generics at elaboration and assert
that the result is sane.

---

# 14. Results, accuracy and resource usage

## 14.1 Accuracy

| Mode (16x16) | Test images | Accuracy |
|---|---:|---:|
| K=5 exemplars (shipped) | 200 | **96.00% (192/200)** |
| K=5 mean template | 200 | 85.50% (171/200) |

Protocol: for each K, train on images 1..K of every person, test on images
K+1..10. No test image is stored for its own person. The regression fails
unless the RTL matches 96.00% **exactly**, so the number cannot drift silently.

Eight of the 200 held-out images are misclassified. That is the honest result
of a simple SAD classifier on 16x16 pixels; it is not hidden or rounded up.

## 14.2 Synthesis results (XST 14.7, XC6SLX9-2TQG144, 50 MHz target)

| | Errors | Warnings | Registers | LUTs | BRAMs | Min period |
|---|---:|---:|---:|---:|---:|---:|
| Core `face_id_top` | 0 | 0 | 62 | 140 | 26 / 32 | 9.124 ns (109.6 MHz) |
| Demo `uart_face_id_top` | 0 | 2 | 139 | 254 | 26 / 32 | 9.124 ns (109.6 MHz) |

Other core figures: 35 bonded IOBs, 1 BUFG. All three memories were mapped to
block RAM; nothing became distributed RAM. The two demo warnings are benign
(constant-zero TX bits, see 12.4).

## 14.3 Interpretation

* **Memory-bound:** 81% BRAM but only 2% LUTs. The 200 templates dominate the
  area. The optional mean mode (40 templates) would free about ten BRAMs but
  cost 10.5 accuracy points.
* **Logic is tiny:** 140 LUTs and 62 registers. The serial datapath is a very
  efficient use of a small FPGA.
* **Timing is easy:** 109.6 MHz on a -2 speed grade means the 50 MHz target has
  more than 2x margin. The critical path is the accumulator/compare logic, not
  the memories.
* **Latency is the trade-off:** one classification is about 1.04 ms because the
  design uses **one** SAD lane. A 40-lane parallel version would be about 40x
  faster but roughly 40x the datapath area; the `PIXELS_PER_CLK_G` generic is
  the documented placeholder for such a future variant (only 1 is implemented).

---

# 15. Common errors and how to fix them

| Message | Meaning | Fix |
|---|---|---|
| `ghdl: command not found` | GHDL not on PATH | install it, reopen VS Code |
| `cannot open data/test_images/...` | wrong working directory | run from repo root; TB also tries `../data` |
| `ghdl:error: assertion failed` + `SIM OK` | **success** (deliberate) | nothing |
| `FAIL: ... mismatches = N` | real self-check failure | read the message; do not ignore |
| `expected 200 labels, found 0` | `expected_labels.csv` missing | restore `data/` |
| `sad_accumulator: accumulator too narrow` | you changed N/DATA_W/ACC_W inconsistently | widen `ACC_W` or fix generics |
| `uart_rx: CLK_HZ_G / BAUD_G must be at least 32` | clock too low for the baud | raise clock or lower baud |
| `Dataset folder not found` | ORL JPEGs absent | pass `--dataset`, or use the committed `data/` |
| `ModuleNotFoundError: PIL` / `numpy` | Python deps missing | `pip install pillow numpy` |
| `LOC constraint "Pxx"` | placeholder pins | put real board pins in the UCF |
| `isim.exe` not found | harmless: the fused `<tb>.exe` is the simulator | run it directly / `scripts\run_sim_isim.bat` |
| XST "constantly 0" warning on a counter | over-wide counter range | narrow `integer range` (already fixed here) |
| Simulation runs "forever" | regression is ~10M cycles | wait; or run the one-image TB |
| Board shows wrong ID | wrong clock/baud, or pins | check `CLK_HZ_G`/`BAUD_G` and UCF |
| 7-segment looks inverted | common-anode display | invert the seven outputs |

---

# 16. Questions your teacher may ask (with answers)

**1. What exactly does the design compute?**
The nearest neighbour of a 256-pixel query among 200 stored templates, using
the sum of absolute differences, and outputs the person number 1..40 and the
winning distance.

**2. Why 16x16 pixels?**
Measured best accuracy/latency/memory trade-off on this dataset (96.00%), and
it makes 256 x 255 = 65,280 fit exactly in 16 bits, so the accumulator cannot
overflow.

**3. Why SAD instead of Euclidean distance?**
SAD needs no multiplier and no square root: only subtract, absolute value, add
and compare. It is exact in integer arithmetic, so the hardware and the Python
model agree bit-for-bit.

**4. Prove the accumulator cannot overflow.**
One pixel difference is at most 255. There are 256 pixels. 256 x 255 = 65,280,
which is less than 2^16 = 65,536. The code asserts this at elaboration.

**5. How is a tie handled?**
The lowest person ID wins. Templates are scanned in ascending person order and
the tracker updates only on a strictly smaller distance, so an equal distance
does not replace the incumbent.

**6. Why 5 stored images per person, not 10?**
Because images 6..10 are held out for testing. Storing all ten would make every
query match itself at distance 0, which measures nothing.

**7. What is the accuracy and how was it measured?**
96.00% (192/200) on images that are not stored for their own person. The RTL
regression and the Python golden model both produce exactly 192/200, and the
testbench fails if they differ by even one image.

**8. How do you get the person from the template index without dividing by 5?**
A constant lookup table, `PERSON_ID_OF_TEMPLATE`, maps index `t` to `t/5 + 1`.
It is inferred as a small ROM. The testbench checks all 200 entries.

**9. List the FSM states and what each does.**
IDLE (wait, clear), LOAD_QUERY (store 256 pixels), COMPARE (one pixel pair per
clock), CMP_LAST (accumulate the final pipelined pixel), UPDATE_MIN (compare and
latch the minimum, advance the template), DONE (pulse done). Then back to IDLE.

**10. Why is there a CMP_LAST state?**
The memories have registered (synchronous) reads, so the last pixel's data
arrives one clock after its address. CMP_LAST is that one extra clock, and it
also accumulates the final difference.

**11. Why synchronous reset?**
It is easier to time, avoids recovery/removal issues, maps cleanly to FPGA
resources, and does not confuse BRAM inference. The whole design follows
`if rising_edge(clk) then if rst = '1' then ...`.

**12. Why `numeric_std` and not `std_logic_arith`?**
`numeric_std` is the IEEE standard and is unambiguous with `unsigned`/`signed`.
The non-standard packages conflict with it and can behave differently between
tools. The project uses only `std_logic_1164` and `numeric_std`.

**13. What is mapped to block RAM?**
Three memories: the 51,200 x 8 template ROM, the 256 x 8 query RAM and the
256 x 6 person lookup ROM. 26 of the LX9's 32 BRAMs are used; nothing became
distributed RAM.

**14. What is the latency and the maximum frequency?**
About 51,860 clocks per classification = 1.04 ms at 50 MHz. XST reports a
9.124 ns minimum period, i.e. 109.6 MHz, so the 50 MHz constraint has 2x margin.

**15. How do you know the RTL is correct?**
Eleven self-checking testbenches: exhaustive checks for `abs_diff` (all 65,536
pairs) and the ROM (all 51,200 bytes), directed tests for the blocks and UART,
one-image integration, and a 200-image regression that must exactly match the
Python golden model. Plus the tie-break and distance-0 checks.

**16. Why does a failing assert mean success?**
VHDL-93 has no `std.env.stop`. The TBs end with
`assert false report "SIM OK" severity failure`, and the drivers treat the
presence of `SIM OK` and the absence of `FAIL:` as the pass condition.

**17. How does the image get into the FPGA?**
As a byte stream. The PC preprocesses the JPEG to 16x16 and sends 256 bytes
(with `pixel_valid`), or over UART in the demo. The FPGA never decodes JPEG.

**18. What happens if fewer than 256 pixels arrive?**
The FSM stays in LOAD_QUERY because the counter never reaches 255. That is a
driver responsibility; the core has no timeout.

**19. What happens if `start` is pulsed while busy?**
Nothing: `start` is only sampled in IDLE. A new classification cannot interrupt
one in progress.

**20. Why is `done` only one clock, and how do you keep the result?**
It is a strobe. The result registers are valid during DONE (and one idle
cycle), then the tracker is cleared. The demo wrapper registers `core_id` on
`core_done`, which is why the LEDs hold the answer.

**21. How would you scale to more people or bigger images?**
More people -> more templates, more BRAM (or mean mode). Bigger images -> the
accumulator must widen: the assertion `ACC_W >= ceil(log2(N*(2^DATA_W-1)+1))`
tells you the minimum; e.g. 32x32 needs 18 bits. Latency grows linearly with
pixels x templates. Regenerate `data/` and update the TB generics.

**22. Could you process 4 pixels per clock?**
Yes, with four `abs_diff` units and a 4-input adder, or time-multiplexing. The
`PIXELS_PER_CLK_G` generic is reserved for this, but only the serial value 1 is
implemented; other values fail at elaboration on purpose.

**23. What is `best_distance` for, if there is no threshold?**
It is a confidence measure and a debugging aid. The design always returns the
closest person; a future version could reject distances above a threshold.

**24. What is the difference between this and the old project?**
The old one was 10-image verification with LBP features, 64x64 images,
thresholds and `match_flag`. This one is 40-person identification with raw
pixel SAD, 16x16 images, no threshold, and 200 templates.

**25. Why can the Python and VHDL results be identical?**
Both use exact integer SAD, the same pixel order, the same template order and
the same strict-`<` tie-break. There is no rounding or floating point anywhere.

**26. Where is the clock divider or PLL?**
There is none. The design runs directly from the board clock. Only the UART
blocks need to know the frequency (generics), and only the UCF needs the period
for timing analysis.

**27. What would you improve with more time?**
Parallel SAD lanes to cut latency, an on-chip threshold for open-set rejection,
more exemplars or a mean+exemplar combination, and a proper AXI/streaming
interface instead of the simple valid handshake.

**28. What was the hardest bug?**
The memory pipeline: registered reads deliver data one cycle late, so the first
pixel must not be accumulated and the last pixel needs an extra CMP_LAST cycle.
`cmp_valid` and CMP_LAST solve it. The second classic issue is the VHDL-93
"failing assert as success" convention.

---

# 17. Glossary

| Term | Meaning |
|---|---|
| **FPGA** | Field-Programmable Gate Array: configurable logic and memory |
| **RTL** | Register-Transfer Level: the synthesizable subset of VHDL |
| **VHDL** | VHSIC Hardware Description Language |
| **Entity** | A block's interface (name, ports, generics) |
| **Architecture** | A block's implementation |
| **Generic** | Compile/elaboration-time parameter |
| **Port map** | Connecting an instance's ports by name |
| **Elaboration** | The step before simulation/synthesis that resolves generics and constants |
| **Synthesis** | Turning RTL into gates and memory (XST) |
| **P&R** | Place and Route: mapping gates onto the physical FPGA |
| **Bitstream** | The `.bit` file loaded into the FPGA |
| **LUT** | Look-Up Table: the basic combinational element |
| **FF** | Flip-flop: one bit of synchronous storage |
| **BRAM** | Block RAM: dedicated on-chip memory |
| **SAD** | Sum of Absolute Differences |
| **FSM** | Finite State Machine |
| **Testbench** | Simulation-only VHDL that drives and checks a design |
| **DUT** | Design Under Test |
| **UCF** | User Constraints File: pins and clock period |
| **XST** | Xilinx Synthesis Tool |
| **ISim** | Xilinx simulator |
| **GHDL** | Open-source VHDL simulator |
| **Delta cycle** | The zero-time step in which signal updates settle |
| **Synchronous reset** | Reset sampled on the clock edge |
| **Meta-stability** | Unpredictable flip-flop output when sampling an asynchronous input |
| **8N1** | UART: 8 data bits, no parity, 1 stop bit |
| **Oversampling** | Sampling each bit multiple times to find its centre |
| **Golden model** | An independent reference implementation used to check the RTL |
| **Person ID** | The output class, 1..40 |
| **Template** | A stored 16x16 face image |
| **Exemplar** | One stored image of a person (K per person) |
| **Held-out image** | A test image that is never stored for its own person |
| **Tie-break** | The rule for equal distances: lowest person ID |

---

# 18. One-page demo script (what to do in front of the teacher)

**Minute 0 - the goal**

> "This FPGA identifies which of 40 people is in a 16x16 face image. The PC
> preprocesses the JPEG offline; the FPGA stores 200 templates and does a
> nearest-neighbour search with sum of absolute differences."

**Minute 1 - show the data**

```
data/templates.mem          51,200 hex bytes = 200 x 256
data/test_images/           200 files, 256 bytes each
data/expected_labels.csv    ground truth
rtl/templates_pkg.vhd       the same 200 templates as a VHDL constant
```

**Minute 2 - show the main design**

Open `rtl/face_id_top.vhd` and point at the four instantiations: query RAM ->
abs_diff -> accumulator -> min_tracker, plus the template ROM and the FSM.

Open `rtl/face_id_fsm.vhd` and read the six states. Explain CMP_LAST in one
sentence: registered memories need one extra cycle for the last pixel.

**Minute 3 - run it**

```powershell
.\scripts\run_sim_ghdl.bat
```

Point at the summary: **11 testbenches, SIM OK, 192/200 = 96%**. Then open one
log:

```powershell
Get-Content .\scripts\ghdl_work\tb_face_id_top_tb.log
```

> "This one image is identified as person 1 with SAD 5681, and the expected
> distance was recomputed independently inside the testbench."

**Minute 4 - prove it is hardware, not just simulation**

Show `scripts/xst_check.md`:

> "XST 14.7 synthesises the core with 0 errors and 0 warnings: 140 LUTs, 62
> registers, 26 of 32 BRAMs, 109.6 MHz. It is memory-bound because of the 200
> templates."

**Minute 5 - the demo (if hardware is available)**

Send an image over UART and show the reply, LEDs and two digits:

```powershell
python scripts\send_image.py --port COM7 --image data\test_images\s01_img06.txt
```

**Minute 6 - limitations and future work**

> "No JPEG decode, no threshold (identification always answers), no PLL, one
> serial SAD lane so 1.04 ms per image. Future work: parallel lanes, open-set
> rejection, more exemplars."

**If asked "what is the most important design rule you followed?"**

> "One clock, synchronous reset, VHDL-93, `numeric_std` only, no latches, no
> file I/O in RTL, and every module has a self-checking testbench."

---

# Appendix A. File tree with roles

```
face_id_ise/
├── README.md                     project readme (result summary)
├── MANUAL.md / MANUAL.pdf        this manual
├── rtl/                          synthesizable VHDL-93 (12 files)
│   ├── templates_pkg.vhd         GENERATED 200-template package
│   ├── template_rom.vhd          51,200 x 8 synchronous ROM
│   ├── abs_diff.vhd              |a-b|
│   ├── sad_accumulator.vhd       16-bit accumulator
│   ├── min_tracker.vhd           min + person, tie-break
│   ├── face_id_fsm.vhd           6-state controller
│   ├── face_id_top.vhd           CORE TOP (pixel stream)
│   ├── seg7.vhd                  hex -> 7 segments
│   ├── person_display.vhd        ID -> LEDs + 2 digits
│   ├── uart_rx.vhd               8N1 receiver
│   ├── uart_tx.vhd               8N1 transmitter
│   └── uart_face_id_top.vhd      DEMO TOP (UART + display)
├── tb/                           11 self-checking testbenches
│   ├── tb_abs_diff.vhd
│   ├── tb_sad_accumulator.vhd
│   ├── tb_min_tracker.vhd
│   ├── tb_template_rom.vhd
│   ├── tb_face_id_top_tb.vhd
│   ├── face_id_regression_tb.vhd
│   ├── tb_uart_rx.vhd
│   ├── tb_uart_tx.vhd
│   ├── tb_seg7.vhd
│   ├── tb_person_display.vhd
│   └── tb_uart_face_id_top.vhd
├── scripts/
│   ├── prepare_data.py           offline preprocessing + golden model
│   ├── send_image.py             PC side of the UART demo
│   ├── run_sim_ghdl.bat          GHDL regression driver
│   ├── run_tb_ghdl.bat           run one TB (+ optional VCD)
│   ├── run_sim_isim.bat          ISim regression driver
│   ├── create_ise_project.tcl    regenerate the ISE projects
│   ├── build_manual_pdf.py       Markdown -> PDF renderer for this manual
│   └── xst_check.md              recorded XST results
├── data/
│   ├── templates.mem             51,200 hex bytes
│   ├── templates_pkg.vhd         generated package (copy)
│   ├── expected_labels.csv       file -> person
│   ├── test_images/              200 held-out images
│   └── training_images/          200 stored images
├── docs/
│   ├── 00_audit.md               Phase-0 audit of the old design
│   └── 01_spec.md                full specification
├── ise/
│   ├── face_id.xise/.gise        core ISE project
│   ├── face_id.ucf               core constraints (placeholder pins)
│   ├── face_id_demo.xise/.gise   demo ISE project
│   ├── uart_face_id.ucf          demo constraints
│   └── ...                       recorded build artifacts (safe to ignore)
└── .vscode/                      VS Code tasks and recommendations
```

Note: `ise/` also contains generated files from a real build
(`.ngc`, `.ngd`, `.map`, `.srp`, `fuse.log`, `isim/work/...`). They are outputs,
not sources. You can delete them; ISE regenerates them.

---

# Appendix B. Command reference

**Simulate (fast, no ISE):**

```powershell
.\scripts\run_sim_ghdl.bat
.\scripts\run_tb_ghdl.bat tb_face_id_top_tb
.\scripts\run_tb_ghdl.bat face_id_regression_tb
.\scripts\run_tb_ghdl.bat tb_face_id_top_tb --wave
```

**Simulate with ISim:**

```powershell
.\scripts\run_sim_isim.bat
```

**Recreate the ISE projects:**

```powershell
& 'J:\ISE\iseinstall\14.7\ISE_DS\ISE\bin\nt\xtclsh.exe' scripts\create_ise_project.tcl
& 'J:\ISE\iseinstall\14.7\ISE_DS\ISE\bin\nt\xtclsh.exe' scripts\create_ise_project.tcl . xc6slx9 tqg144 -2 demo
```

**Data / gold model:**

```powershell
pip install pillow numpy
python scripts\prepare_data.py --dataset C:\path\to\att_faces_jpg
python scripts\prepare_data.py --K 5 --size 16 --mode exemplar
```

**UART demo:**

```powershell
pip install pyserial
python scripts\send_image.py --list
python scripts\send_image.py --port COM7 --image data\test_images\s01_img06.txt
python scripts\send_image.py --image data\test_images\s23_img10.txt --dump frame.bin
```

**Inspect results:**

```powershell
Get-Content scripts\ghdl_work\tb_face_id_top_tb.log
Get-Content scripts\ghdl_work\face_id_regression_tb.log
Select-String -Path scripts\ghdl_work\*.log -Pattern "FAIL:"
```

---

# Appendix C. What to change for a different configuration

**Different image size or K:** regenerate the data, then:

1. `rtl/templates_pkg.vhd` is rewritten automatically (constants and tables).
2. Address widths in `face_id_top` and `face_id_fsm` are computed from the
   package constants, so they adapt automatically.
3. `sad_accumulator` needs `ACC_W` large enough:
   `ACC_W >= ceil(log2(N*(2^DATA_W-1)+1))`. The default 16 is exact for
   16x16/8-bit; 32x32 needs 18 bits. The elaboration assert will stop you if
   you forget.
4. Update the testbench generics and golden numbers:
   `PERSONS_N`, `IMAGES_N`, `K`, `GOLDEN_CORRECT`, `GOLDEN_TOTAL` in
   `face_id_regression_tb.vhd`, and the `TEST_IMAGE` in
   `tb_face_id_top_tb.vhd`.
5. `face_id_top` still outputs a 6-bit person ID, so it supports up to 63
   persons. More than that needs a wider `person_id` and `PERSON_ID_W`.

**Different FPGA / board:** regenerate the project with your device:

```powershell
xtclsh scripts\create_ise_project.tcl . xc6slx16 csg324 -2
```

Then replace the UCF pins with your board's pins and set the clock period.

**Different clock or baud (demo):** change `CLK_HZ_G` and `BAUD_G` in
`uart_face_id_top.vhd` (they propagate to RX/TX), and update the UCF period.
The core itself does not care about the clock frequency.

**Smaller memory (mean mode):**

```powershell
python scripts\prepare_data.py --mode mean
```

This stores 40 templates instead of 200, frees about ten BRAMs, and gives
85.50% instead of 96.00%. The TB golden numbers must be updated accordingly.

---

# Appendix D. What was verified on this machine

Everything below was run while producing this manual:

* `ghdl --version` -> GHDL 6.0.0.
* `scripts\run_sim_ghdl.bat` -> **all 11 testbenches reached `SIM OK`**.
* `tb_face_id_top_tb.log` -> `golden person=1, distance=5681`,
  `PASS ... person 1 with SAD 5681`.
* `face_id_regression_tb.log` -> `accuracy = 192/200 = 96%`,
  `tie-break PASS`, `stored training image PASS (person 1, distance 0)`.
* The recorded XST 14.7 run in `scripts/xst_check.md` -> 0 errors, 0 warnings,
  62 registers, 140 LUTs, 26 BRAMs, 109.6 MHz.

If you reproduce these, you can confidently present the project.

---

# Appendix E. Rebuilding this manual as a PDF

`MANUAL.md` is the source of truth. `MANUAL.pdf` is generated from it:

```powershell
pip install reportlab
python scripts\build_manual_pdf.py
```

The renderer understands the Markdown subset used here: headings, paragraphs,
bullet and numbered lists, fenced code blocks, pipe tables, `---` rules,
`> quotes`, and inline `code`, **bold** and *italic*. It adds a title page, a
table of contents with page numbers, running headers and page numbers.

If `pip` is broken on your machine (a known Windows issue where `pip` cannot
install its own launchers), install into a local folder instead:

```powershell
python -m pip install --target "$env:TEMP\pylibs" reportlab
$env:PYTHONPATH = "$env:TEMP\pylibs"
python scripts\build_manual_pdf.py
```

Arguments: `python scripts\build_manual_pdf.py [source.md] [output.pdf]`.
Defaults are `MANUAL.md` and `MANUAL.pdf` in the repository root.

Only edit `MANUAL.md`; do not edit the PDF by hand, because the next build
overwrites it.

