# Secure AI - C Edition
Native Windows GUI and CLI, written in C. No Python required. Both share core.c. 

## Windows quick start

Open the extracted repository root containing gui.c and .vscode in VS Code. The included tasks use C:\msys64\ucrt64\bin. No specific Downloads folder is required.

For automatic setup, run `.\setup-gcc.ps1` in PowerShell from this folder. It installs or updates MSYS2 packages, builds the three executables, runs the offline tests and installs the VS Code C/C++ extension. Install Ollama separately as described below. After setup run `.\secure-gui.exe` or `.\secure-cli.exe`.

## Manual setup in VS Code (Windows)
1. Install MSYS2 UCRT64 GCC and GDB: in the UCRT64 terminal run `pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-gdb`.
2. Add `C:\msys64\ucrt64\bin` to Windows PATH and restart VS Code. Install the Microsoft C/C++ extension. Verify `gcc --version` and `gdb --version` in the terminal.
3. Open this folder in VS Code, press Ctrl+Shift+D, select Secure AI GUI (C), then F5. Alternatively run `gcc gui.c core.c model.c -o secure-gui.exe -mwindows -lwinhttp -lgdi32` then ` .\secure-gui.exe`.
4. Install Ollama and run `ollama pull qwen2.5:0.5b`. Start Ollama if necessary. Blocked examples work without Ollama.

## Architecture
- gui.c: Win32 controls and worker thread (CreateThread).
- cli.c: terminal input/output.
- core.c: input validation, bounded read-only note access, audit log.
- model.c: WinHTTP fixed loopback endpoint, no shell or model-controlled execution.
- tests.c: offline checks. Windows: `gcc tests.c core.c model.c -o tests.exe -lwinhttp` then ` .\tests.exe`. Linux offline checks: `gcc -D_GNU_SOURCE tests.c core.c model.c -o tests && ./tests`.

The audit log records epoch timestamp, action and outcome, not user content. Notes must be regular .txt files in notes, at most 8192 bytes. The filter is an English ASCII heuristic, not complete injection prevention; it may miss Unicode/novel wording or reject legitimate questions. The Windows GUI uses ANSI controls and the response parser handles common JSON escapes but substitutes non-ASCII escaped Unicode with '?'. The project assumes a trusted local directory and Ollama service. No arbitrary commands or model tools. Windows GUI and live model integration were not tested in the Linux build environment. The Linux model stub is only for offline testing.
