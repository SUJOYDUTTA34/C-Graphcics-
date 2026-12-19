# Computer graphics in C

Each numbered file is a separate program with its own `main()`. The order matches the handwritten list. These programs use C11 and Windows GDI with MinGW GCC. Keep `canvas.h` and `graph.h` beside the source files. They supply the window, drawing helpers and Cartesian grid.

## Build and run on Windows

In VS Code, use **File > Open Folder** to open the folder containing the 16 source files, both headers and `.vscode`. Open a numbered `.c` file, select **Run C graphics (active file)** in Run and Debug, then press **F5**. Press **Ctrl+Shift+B** to build just the open program. Its executable is saved beside the source file.

If you use the Code Runner extension, save the file and press **Ctrl+Alt+N**. This project's `.vscode/settings.json` tells Code Runner to build the whole C file with the Windows graphics libraries. If the Output panel shows a command without `-lgdi32`, check that you opened the project folder and reload the VS Code window.

To build all 16 programs into `bin`, use **Terminal > Run Task > Build all C graphics programs**. The included VS Code settings use 32-bit MinGW GCC 6.3.0 and GDB in `C:\MinGW`. If your installation differs, update the compiler and debugger paths in `.vscode`.

Open PowerShell in this folder with GCC on your PATH. Build all 16 programs and open the first one with these commands.

```powershell
.\build.bat
.\bin\01_dda_line.exe
```

You can also open any program in `bin` by double-clicking it. Press **Esc** to close the window. If Windows Application Control blocks a locally built program, use a development computer where you have permission to run your own C programs.

To compile only one exercise, use its source filename in the following command.

```powershell
gcc -std=c11 -Wall -Wextra 05_house.c -o house.exe -mwindows -lgdi32 -luser32 -lm
.\house.exe
```

## Exercises and controls

| Source file | Demonstration | Controls |
| --- | --- | --- |
| `01_dda_line.c` | Digital differential analyzer line | Arrows move the endpoint |
| `02_bresenham_line.c` | Bresenham's integer line algorithm | Arrows move the endpoint |
| `03_midpoint_circle.c` | Midpoint circle | Up and down change the radius |
| `04_rotate_line.c` | Rotation about the first endpoint | Left and right rotate by 5 degrees |
| `05_house.c` | House with a roof, door and windows | Static |
| `06_face.c` | Smiling face | Static |
| `07_colored_rectangle.c` | Diagonals divide a rectangle into four colored triangles | Static |
| `08_four_circle_tile.c` | Four overlapping circles in a square tile | Static |
| `09_translation.c` | Translation of a triangle | Arrows change the displacement |
| `10_reflection.c` | Reflection of a triangle | X or Y selects an axis, O selects the origin |
| `11_scaling.c` | Scaling about the origin | Left and right change width, up and down change height |
| `12_nose_hindi.c` | “Nose” in Hindi, **नाक** | Static, uses the Nirmala UI font |
| `13_rotate_triangle.c` | Rotation about the origin | Left and right rotate by 5 degrees |
| `14_moving_car.c` | Moving car with rolling wheels | Space pauses or resumes |
| `15_polar_circle.c` | Circle from sine and cosine | Up and down change the radius |
| `16_bresenham_circle.c` | Bresenham's integer circle algorithm | Up and down change the radius |

Press **R** to reset the adjustable line, radius, rotation, translation or scaling. The grid uses positive x to the right and positive y upward. Each colored square represents one enlarged raster pixel. Gold marks the original object and green marks its transformed position.

## Save a drawing

Use `--save` with a BMP filename to export the default drawing without opening a window. The moving car also accepts a frame number after the filename.

```powershell
.\bin\05_house.exe --save house.bmp
.\bin\14_moving_car.exe --save car.bmp 50
```
