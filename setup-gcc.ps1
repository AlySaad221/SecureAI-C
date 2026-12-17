$ErrorActionPreference = 'Stop'
Set-Location $PSScriptRoot
$compiler = 'C:\msys64\ucrt64\bin'
$bash = 'C:\msys64\usr\bin\bash.exe'
if (!(Test-Path $bash)) {
    winget install --id MSYS2.MSYS2 --exact --location C:\msys64 --accept-package-agreements --accept-source-agreements
    if (!(Test-Path $bash)) { throw 'MSYS2 installation failed.' }
}
foreach ($command in @('pacman -Syu --noconfirm','pacman -Syu --noconfirm','pacman -S --needed --noconfirm mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-gdb')) {
    & $bash -lc $command
    if ($LASTEXITCODE) { throw "Failed: $command" }
}
$env:Path = "$compiler;$env:Path"
foreach ($tool in @('gcc','gdb')) {
    & "$compiler\$tool.exe" --version
    if ($LASTEXITCODE) { throw "$tool failed" }
}
foreach ($target in @('tests','cli','gui')) {
    $flags = @('-g',"$target.c",'core.c','model.c','-lwinhttp','-o',"Sentrix-$target.exe")
    if ($target -eq 'gui') { $flags += @('-mwindows','-lgdi32') }
    & "$compiler\gcc.exe" @flags
    if ($LASTEXITCODE) { throw "$target build failed" }
}
.\Sentrix-tests.exe
if ($LASTEXITCODE) { throw 'Tests failed' }
code --install-extension ms-vscode.cpptools
if ($LASTEXITCODE) { throw 'VS Code extension installation failed' }
code -n .

