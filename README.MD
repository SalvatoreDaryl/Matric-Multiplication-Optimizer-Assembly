# Matric Multiplication Optimizer(Assembly)

## Group 12 · Computer Organization and Assembly Language Lab

| Group member | Roll number | Assigned module | Planned share |
|---|---|---|---:|
| Muhammad Saaib | 2501305 | [M1_CORE](M1_CORE/) - Core arithmetic and Normal multiplication | 25% |
| Hassan Riaz | 2501290 | [M2_RECUR](M2_RECUR/) - Recursive Strassen multiplication | 25% |
| Muhammad Waqas Ameer | 2501311 | [M3_PROD](M3_PROD/) - Moosbauer-Poole and verification | 25% |
| Syed Muhammad Bin Arif | 2501374 | [M4_UI](M4_UI/) - DOS interface and integration | 25% |

MatrixLab DOS is a 16-bit Intel 8086 Assembly program that multiplies integer matrices. It compares Normal, Strassen and Moosbauer–Poole multiplication, checks the optimized results against Normal and reports how many multiplications, additions and subtractions each method uses.

## Upload your module

The starter repository contains the shared tools, scripts, documentation and sample output. Each member should extract their assigned ZIP locally and upload only the files listed below, keeping the existing folder structure.

| Member | Files to add |
|---|---|
| Muhammad Saaib | All four include files in `M1_CORE/` |
| Hassan Riaz | `M2_RECUR/STRASSEN.INC` |
| Muhammad Waqas Ameer | All three include files and `SOURCE.MD` in `M3_PROD/` |
| Syed Muhammad Bin Arif | All three include files in `M4_UI/` and `MATOPT.ASM` at the repository root |

## Run on Windows after all four uploads

The repository includes both Windows tools needed to build and run the program offline.

1. Clone the repository or use **Code → Download ZIP** on GitHub. Extract the ZIP and open the folder containing `RUN.BAT` and `MATOPT.ASM`.
2. Double-click **`RUN.BAT`**. It calls `BUILD.BAT` to assemble the source into `MATOPT.COM`, then opens DOSBox-X using `LAB.CONF`.
3. Press **4** or **Enter** to compare all three methods on the preloaded 5×5 matrices.
4. Check for **BASELINE** beside Normal and **MATCH** beside both optimized methods. The multiplication counts should be **125**, **343** and **93**, respectively.
5. Press **Enter** to return to the workspace. Press **Esc** there to exit.

![MatrixLab workspace with the 5×5 example loaded](OUTPUT/HOME.PNG)

## Requirements and dependencies

| Component | When you need it | Where to find it |
|---|---|---|
| 64-bit Windows on an x64 processor | To use the bundled Windows tools | The host computer |
| NASM 3.02 | To assemble or rebuild the program | `TOOLS\nasm.exe` in the Windows bundle |
| DOSBox-X 2026.12.01 | To run the 16-bit DOS program on Windows | `TOOLS\dosbox-x.exe` in the Windows bundle |
| Keyboard and 80×25 color text display | To operate the calculator | DOSBox-X provides the DOS display and keyboard interface |

The calculator needs no Python, external libraries, internet connection or separate development environment. All three algorithms and the sample matrices are built into `MATOPT.COM`. The Windows scripts handle assembly and startup.

## Run the Assembly-only edition

The smaller `MatrixLab-DOS-8086-Source-and-COM.zip` includes the source and a ready-built `MATOPT.COM`. It requires a DOS environment or a separately installed DOS emulator. You only need NASM if you want to rebuild.

1. Extract the ZIP. For this example, place `MATOPT.COM` in `C:\MatrixLab` on Windows.
2. Open DOSBox-X and enter these commands at its DOS prompt, pressing Enter after each line.

```dos
mount c "C:\MatrixLab"
c:
MATOPT.COM
```

Replace the example path with the folder containing `MATOPT.COM`. If you already use DOS, change to the directory containing the program and type `MATOPT.COM`.

### Rebuild from source

Keep `MATOPT.ASM` and the four module directories together. Open a Windows Command Prompt in the folder containing `MATOPT.ASM`. With the Windows bundle, run `BUILD.BAT` to compile without launching. With a separate NASM installation on your PATH, run the following command.

```bat
nasm -f bin -Werror MATOPT.ASM -o MATOPT.COM
```

A successful build creates or replaces `MATOPT.COM`. Run it inside DOSBox-X as described above.

## Keyboard controls

Use the arrow keys and Enter to select a menu item, or press its number directly. Number shortcuts take effect immediately.

| Key | Action |
|---|---|
| 1 | Run Normal row-by-column multiplication |
| 2 | Run recursive Strassen with automatic zero padding |
| 3 | Run Moosbauer–Poole for two 5×5 matrices |
| 4 | Compare all supported methods |
| 5 | Load a demo, then press 1 for 2×2, 2 for 4×4 or 3 for 5×5 |
| 6 | Enter your own matrices |
| Tab | Switch between A and B in the workspace, or page through wide results |
| Esc | Cancel entry, return from results or exit from the workspace |

### Try your own matrices

Press **6**. Enter three single digits in order for the rows of A, columns of A and columns of B. The program uses the columns of A as the rows of B. Each dimension can be 1 through 8.

For a 2×1 matrix multiplied by a 1×2 matrix, press **2**, **1**, **2**. Enter `-2` and `3` for A, then `4` and `-5` for B. Press Enter after each value. Press **4** to compare the results. You should see the following product.

```text
 -8    10
 12   -15
```

Values may range from −10,000 to 10,000. An empty cell becomes zero when you press Enter. Backspace edits a value or revisits the previous cell. Esc discards the draft. The program keeps inputs in memory until you exit.

## Read the results

![Comparison of all three methods on the built-in 5×5 example](OUTPUT/RESULT.PNG)

**PAD** shows the square size Strassen uses internally. For example, it pads 5×5 inputs to 8×8. **OVERFLOW** indicates that a calculation exceeded the signed 32-bit range. Try smaller inputs or run Normal. **MISMATCH** indicates disagreement with the baseline. The counters measure arithmetic operations, so a smaller multiplication count alone does not establish a faster runtime.

## Troubleshooting

| Problem | What to do |
|---|---|
| Windows cannot open `MATOPT.COM` directly | Use `RUN.BAT` from the Windows bundle or launch the COM file from DOSBox-X. |
| `RUN.BAT` or `TOOLS` is missing | Check which ZIP you extracted. The smaller edition uses the manual DOS instructions above. |
| NASM cannot find an include file | Extract the whole project and run the build from the folder containing `MATOPT.ASM`. Keep all four module folder names intact. |
| The build cannot write `MATOPT.COM` | Extract the project to a writable folder and run it outside the ZIP. |
| Method 3 requires 5×5 matrices | Press **5**, then **3** to load the 5×5 demo. Press **3** again to run the method. |

## Source guide

| Directory | Responsibility |
|---|---|
| `M1_CORE` | Matrix entry, validation, signed arithmetic and Normal multiplication |
| `M2_RECUR` | Strassen recursion, padding and scratch memory |
| `M3_PROD` | Moosbauer–Poole coefficients, multiplication and result verification |
| `M4_UI` | DOS display, menu navigation and result paging |

See the [four-member development plan](TEAM.MD) and [performance analysis and test cases](ANALYSIS.MD). The 93-product scheme comes from `schemes/555m93_lifted.txt` in [symmetric-flips](https://github.com/jakobmoosbauer/symmetric-flips). The project includes the [source notice](M3_PROD/SOURCE.MD) and [coefficient table](M3_PROD/SCHEME.INC).
