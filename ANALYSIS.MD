# Evaluation and sample cases

## Mixed 5x5 demonstration
Press 4 at startup. The first result row is 31, 21, 5, 20, 27. All three methods produce the same matrix.

| Method | Products | Adds | Subs | Executed instructions | Peak stack bytes | Arena bytes used |
|---|---:|---:|---:|---:|---:|---:|
| Normal | 125 | 100 | 0 | 7,094 | 8 | 0 |
| Strassen | 343 | 1,116 | 558 | 167,478 | 234 | 2,196 |
| Moosbauer-Poole | 93 | 587 | 528 | 77,590 | 20 | 0 |

The 93-product scheme saves 25.6% of scalar multiplications against Normal. Forming and distributing its linear combinations adds 1,015 combined additions and subtractions. Strassen rounds 5 up to 8, requiring 7 cubed products. For an 8x8 pair its 343 products beat the Normal count of 512.

## Measurement scope
The on-screen counters track mathematical operations. The instruction and peak memory columns come from an external Unicorn 2.1.4 16-bit trace of the same assembly routines with the built-in 5x5 data. A temporary build exposed symbol addresses. The trace includes entry through return, helpers and recursion, excluding menu, reference verification and screen I/O. Consecutive callbacks for one REP instruction count once. Stack usage is relative to SP at routine entry. Arena use is the highest arena pointer minus its base. Instruction totals depend on inputs. Wall-clock times depend on emulator settings and are not measured here.

The COM file is 9,762 bytes. Its uninitialized data reserves 256 bytes for A and B, 512 for C and its reference, 25 flags, 4,096 bytes of Strassen workspace, 256 bytes for drafts and 4,000 bytes for the screen. Total reserved data is 9,145 bytes, excluding the stack, DOS and alignment.

## Reproducible checks
- **2x2**. Press 5, 1, 4. Expect rows [19, 22] and [43, 50]. Normal uses 8 products and Strassen uses 7.
- **Rectangular**. Press 6, 2, 1, 2. Enter -2, 3, 4 and -5, confirming each with Enter. Press 4. Expect rows [-8, 10] and [12, -15].
- **Invalid entry**. Enter 10001 and press Enter. Backspace corrects the value. Esc cancels the draft and restores the previous pair.
- **Wide output**. For a 1x1 times 1x8 pair, enter 2 and then 1 through 8. Compare and press Tab. The last two entries are 14 and 16.
- **Overflow**. Two 8x8 matrices filled with 10000 give 800000000 in every Normal cell. Strassen can overflow intermediate values. A failed single-method result is hidden. Comparison keeps the Normal baseline visible.
- **Scope**. Normal is the reference, so its own row is marked BASELINE. MATCH means agreement with that reference and no detected overflow.
