# Tetris on Landtiger - LPC1768 Arm Cortex M3

## Development

The code is edited in VS Code and built by Keil µVision, which VS Code runs in the background. µVision itself is only opened for debugging and for the LandTiger emulator.

### Setup (Windows)

1. Install [Keil MDK](https://learn.arm.com/install-guides/mdk/) in its default folder. The project uses Arm Compiler 6
2. Install the device pack: download [Keil.LPC1700_DFP.2.7.2.pack](https://www.keil.com/pack/Keil.LPC1700_DFP.2.7.2.pack) and double-click it
3. Activate a license. The Community one is free for non-commercial use:
- open Keil uVision
- go to File -> Licence Managment ...
- User-Based License -> Activate / Deactive
- insert `https://mdk-preview.keil.arm.com` and then activate the license
4. For the emulator, install `VC_redist.x86.exe`, then extract `emulatore_v1.2.3.rar` into `Keil_v5\ARM\BIN`, so that `LandTiger.dll` is directly in that folder. Both files come with the course material and are not in this repository
5. Open the project folder in VS Code and install the recommended C/C++ extension

If Keil is not in `%LOCALAPPDATA%\Keil_v5` or `C:\Keil_v5`, set the `KEIL_UV4` environment variable to the full path of `UV4.exe`.

### Build and run

Press `Ctrl+Shift+B` to build for the board. For everything else, use `Ctrl+Shift+P` > *Tasks: Run Task*:

| Task | What it does |
|---|---|
| Build: board | Rebuilds the program for the real board |
| Build: emulator | Rebuilds it for the emulator (defines `SIMULATOR`) |
| Run: emulator (uVision debug) | Rebuilds for the emulator and opens µVision in debug mode; press `F5` there to start |
| Run: flash the board | Rebuilds for the board and downloads the program to it |
| Audio: preview on the PC (.wav) | Renders the songs to `Tools/audio_preview/out` and plays one. It needs `gcc` in the `PATH` |

Good to know:

- Both targets write to the same `Objects/sample_TIMER.axf`, so the tasks always do a full rebuild. Do the same (*Project > Rebuild*) when you switch target inside µVision.
- New source files must be added to `sample.uvprojx`, in both targets, or they will not be compiled.
- The emulator is too slow to judge the music. Use the audio preview or the board.
- On the board, jumper JP2 connects the speaker and JP12 the potentiometer.
- The project is set up for a ULINK2/ME debug probe. For a different one, change it in *Options for Target > Debug* within Keil uVision GUI.

### Troubleshooting

- **`L6050U: The code size of this image exceeds the maximum allowed`**: no license is active, so Keil is limited to 32 KB. Repeat step 3.
- **Pack Installer fails with `Fatal Error parsing node`**: a file of the online pack index is broken. Close µVision and the Pack Installer, delete the file named in the error from `%LOCALAPPDATA%\Arm\Packs\.Web`, then install the pack as in step 2.
