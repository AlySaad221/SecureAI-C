@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" || exit /b 1
cl /nologo /std:c11 /utf-8 /Zi tests.c core.c model.c winhttp.lib /Fe:Sentrix-tests.exe && Sentrix-tests.exe || exit /b 1
cl /nologo /std:c11 /utf-8 /Zi cli.c core.c model.c winhttp.lib /Fe:Sentrix-cli.exe || exit /b 1
cl /nologo /std:c11 /utf-8 /Zi gui.c core.c model.c winhttp.lib user32.lib gdi32.lib /Fe:Sentrix-gui.exe
