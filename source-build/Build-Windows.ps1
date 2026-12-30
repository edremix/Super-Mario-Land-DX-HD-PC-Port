param(
    [Parameter(Mandatory=$true)][ValidateSet('SML_DX','SML2_DX')][string]$Game,
    [Parameter(Mandatory=$true)][string]$GeneratedProject,
    [Parameter(Mandatory=$true)][string]$LlvmMingwRoot,
    [Parameter(Mandatory=$true)][string]$Sdl2CmakeDir,
    [Parameter(Mandatory=$true)][string]$ZlibStaticLibrary,
    [Parameter(Mandatory=$true)][string]$ZlibIncludeDir,
    [Parameter(Mandatory=$true)][string]$GlesIncludeDir,
    [Parameter(Mandatory=$true)][string]$GlesLibraryDir
)
$ErrorActionPreference = 'Stop'
$repo = Split-Path -Parent $PSScriptRoot
$launcherSource = Join-Path $repo 'launcher'
$compiler = Join-Path $LlvmMingwRoot 'bin\clang++.exe'
$cmake = Get-Command cmake -ErrorAction Stop
if (-not (Test-Path -LiteralPath $compiler)) { throw "clang++ not found: $compiler" }
foreach ($required in @($GeneratedProject,$Sdl2CmakeDir,$ZlibStaticLibrary,$ZlibIncludeDir,$GlesIncludeDir,$GlesLibraryDir)) {
    if (-not (Test-Path -LiteralPath $required)) { throw "Required build input not found: $required" }
}
$GeneratedProject = (Resolve-Path -LiteralPath $GeneratedProject).Path
$featureRoot = Join-Path $repo 'achievements\source\features'
$gameBuild = Join-Path $PSScriptRoot 'game_build.cmake'
if (-not (Test-Path -LiteralPath (Join-Path $featureRoot 'features.cmake'))) { throw "Public feature source missing: $featureRoot" }
Copy-Item -LiteralPath $gameBuild -Destination (Join-Path (Split-Path -Parent $GeneratedProject) 'game_build.cmake') -Force
$build = Join-Path $GeneratedProject 'build'
$common = @('-std=c++17','-O2','-municode','-mwindows')
& $compiler @common (Join-Path $launcherSource 'launcher.cpp') '-lbcrypt' '-lshell32' '-o' (Join-Path $GeneratedProject 'Launch.exe')
if ($LASTEXITCODE -ne 0) { throw "Launch.exe compilation failed ($LASTEXITCODE)" }
& $compiler @common (Join-Path $launcherSource 'settings_launcher.cpp') '-lcomdlg32' '-lshell32' '-o' (Join-Path $GeneratedProject 'Settings.exe')
if ($LASTEXITCODE -ne 0) { throw "Settings.exe compilation failed ($LASTEXITCODE)" }
$env:SML_FEATURE_ROOT = $featureRoot.Replace('\','/')
try {
& $cmake.Source -G Ninja -S $GeneratedProject -B $build `
    '-DCMAKE_C_COMPILER=clang' '-DCMAKE_CXX_COMPILER=clang++' `
    "-DCMAKE_C_FLAGS=-I$GlesIncludeDir" "-DCMAKE_CXX_FLAGS=-I$GlesIncludeDir" `
    "-DCMAKE_EXE_LINKER_FLAGS=-L$GlesLibraryDir" "-DSDL2_DIR=$Sdl2CmakeDir" `
    "-DZLIB_LIBRARY=$ZlibStaticLibrary" "-DZLIB_INCLUDE_DIR=$ZlibIncludeDir" `
    '-DGBRT_BOOT_IMPLEMENTATION=HLE' '-DGBRECOMP_RECOMP_UI=OFF' '-DRBE_BUILD_TESTS=OFF'
if ($LASTEXITCODE -ne 0) { throw "CMake configure failed ($LASTEXITCODE)" }
& $cmake.Source --build $build --parallel 4
if ($LASTEXITCODE -ne 0) { throw "Native game build failed ($LASTEXITCODE)" }
} finally { Remove-Item Env:SML_FEATURE_ROOT -ErrorAction SilentlyContinue }
Write-Host "Built $Game from the caller-provided generated project. No ROM or generated source is copied into this repository."
