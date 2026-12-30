param([string]$Mode="dev")
$ErrorActionPreference='Stop'
Set-Location -LiteralPath $PSScriptRoot
$llvm=Join-Path $PSScriptRoot 'vendor\llvm-mingw-20240619-ucrt-x86_64\bin'
$sdl='vendor/SDL2-2.30.11/x86_64-w64-mingw32'
$env:PATH=$llvm+';'+$env:PATH
foreach($dir in @('build','game','game/data','tests')){if(!(Test-Path -LiteralPath $dir)){New-Item -ItemType Directory -Path $dir|Out-Null}}
$cc=Join-Path $llvm 'clang.exe'
$cxx=Join-Path $llvm 'clang++.exe'
if(!(Test-Path -LiteralPath $cc)){$cc='clang.exe';$cxx='clang++.exe'}
if(!(Test-Path build/codec.o) -or (Get-Item code/codec.c).LastWriteTime -gt (Get-Item build/codec.o).LastWriteTime){
 & $cc -O2 -DNDEBUG -Ivendor -c code/codec.c -o build/codec.o
 if($LASTEXITCODE -ne 0){throw 'media libraries did not compile'}
}
$opts=@('-O1','-g0')
if($Mode -eq 'release'){$opts=@('-O3','-DNDEBUG','-g0')}
if($Mode -eq 'studio'){$opts=@('-O3','-DNDEBUG','-g0','-DSTUDIO')}
$source='code/main.cpp'
$target='Campus.exe'
if($Mode -eq 'survey'){
 $opts=@('-O3','-DNDEBUG','-g0')
 $source='tests/review.cpp'
 $target='CampusReview.exe'
}
$res=Join-Path $llvm 'windres.exe'
if(!(Test-Path -LiteralPath $res)){$res='windres.exe'}
& $res -I code -i code/app.rc -O coff -o build/rc.o
if($LASTEXITCODE -ne 0){throw 'Resource compiler failed'}
& $cxx @opts -std=c++17 -fno-strict-aliasing -finput-charset=UTF-8 -Wall -Wno-unused-function -Wno-unused-parameter -Wno-unused-variable -Wno-missing-braces -I"$sdl/include/SDL2" -Ivendor $source build/codec.o build/rc.o -static -lopengl32 "$sdl/lib/libSDL2.dll.a" -luser32 -limm32 -lshell32 -lgdi32 -lcomdlg32 '-Wl,--subsystem,windows' '-Wl,-s' -o "build/$target"
if($LASTEXITCODE -ne 0){throw 'Campus C++ build failed'}
Copy-Item -LiteralPath "build/$target" -Destination "game/$target" -Force
Copy-Item -LiteralPath "$sdl/bin/SDL2.dll" -Destination game/SDL2.dll -Force
Get-Item "game/$target" | Select-Object Name,Length

