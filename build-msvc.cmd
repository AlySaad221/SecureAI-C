@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" || exit /b 1
cl /nologo /std:c11 /Zi tests.c core.c model.c winhttp.lib /Fe:tests.exe && tests.exe || exit /b 1
cl /nologo /std:c11 /Zi cli.c core.c model.c winhttp.lib /Fe:secure-cli.exe || exit /b 1
cl /nologo /std:c11 /Zi gui.c core.c model.c winhttp.lib user32.lib gdi32.lib /Fe:secure-gui.exe
