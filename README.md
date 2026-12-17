# Sentrix
Native Windows GUI and CLI, written in C. No Python required. Both share core.c. 

## Windows quick start

See START-HERE.txt for the demo and the Preview folder for screenshots. The included applications target Windows x64. Ollama and its model are not bundled.

Extract the whole folder and open Sentrix-gui.exe. Type your question into the empty field or choose a sidebar example. Clear restores the hint. Press Ctrl+Enter. If Ollama is missing, install it and run ollama pull qwen2.5:0.5b. Blocked examples and /help work offline.

## Optional developer setup

Open the extracted repository root containing gui.c and .vscode in VS Code. The included tasks use C:\msys64\ucrt64\bin. No specific Downloads folder is required.

For automatic developer setup, run `.\setup-gcc.ps1` in PowerShell from this folder. It installs or updates MSYS2 packages, builds the three executables, runs the offline tests and installs the VS Code C/C++ extension. Install Ollama separately as described below. After setup run `.\Sentrix-gui.exe` or `.\Sentrix-cli.exe`.

## Manual setup in VS Code (Windows)
1. Install MSYS2 UCRT64 GCC and GDB: in the UCRT64 terminal run `pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-gdb`.
2. Add `C:\msys64\ucrt64\bin` to Windows PATH and restart VS Code. Install the Microsoft C/C++ extension. Verify `gcc --version` and `gdb --version` in the terminal.
3. Open this folder in VS Code, press Ctrl+Shift+D, select Sentrix GUI (C), then F5. Alternatively run `gcc gui.c core.c model.c -o Sentrix-gui.exe -mwindows -lwinhttp -lgdi32` then ` .\Sentrix-gui.exe`.
4. Install Ollama and run `ollama pull qwen2.5:0.5b`. Start Ollama if necessary. Blocked examples work without Ollama.

## Architecture
- gui.c: Win32 controls and worker thread (CreateThread).
- cli.c: terminal input/output.
- core.c: input validation, bounded read-only note access, audit log.
- model.c: WinHTTP fixed loopback endpoint, no shell or model-controlled execution.
- tests.c: offline checks. Windows: `gcc tests.c core.c model.c -o tests.exe -lwinhttp` then ` .\tests.exe`. Linux offline checks: `gcc -D_GNU_SOURCE tests.c core.c model.c -o tests && ./tests`.

The audit log records epoch timestamp, action and outcome, not user content. Notes must be regular .txt files in notes, at most 8192 bytes. The filter is an English ASCII heuristic, not complete injection prevention; it may miss Unicode/novel wording or reject legitimate questions. The Windows GUI uses Unicode controls and UTF-8 for Ollama. English (US) is selected on startup if available. Win+Space switches layouts. Use English questions for the ASCII filter. The first allowed request checks Ollama and tries to start its standard per-user Windows app if unreachable. The project assumes a trusted local directory and Ollama service. No arbitrary commands or model tools. Use Ctrl+Enter to run a prompt. Select Direct injection or Injection in a note to demonstrate local rejection without Ollama. The Linux model stub is only for offline testing.

## Demonstration and measurement

Meet Sentrix and How filtering works run immediately. The four examples below them load editable prompts. Run request or Ctrl+Enter submits them.

Built-in reply identifies fixed local answers for greetings, identity, help and the filter tour. These do not call Ollama. The local matcher accepts specific whole phrases after normalizing punctuation, spaces and English case. Selected Arabic greetings and identity questions are supported. The general prompt filter targets English. The filter is a heuristic and cannot establish that a prompt is safe.

Ollama reply identifies a generated answer. Blocked locally includes invalid files and malformed requests as well as filter matches. Request failed means the request could not be completed. No mock responses are included in this build.

The GUI measures elapsed time with QueryPerformanceCounter from the start of request processing to receipt of the worker result, before rendering the reply. This includes local validation, thread scheduling and any model startup and generation. Separate local replies, blocked requests, errors, cold starts and warm model runs in experiments. The timer is not a measure of model inference alone.

