param(
    [Parameter(Mandatory=$true)][string]$EngineRoot,
    [string]$GeneratorBuildDir
)
$ErrorActionPreference = 'Stop'
$engine = (Resolve-Path -LiteralPath $EngineRoot).Path
$head = (& git -C $engine rev-parse HEAD).Trim()
if ($LASTEXITCODE -ne 0 -or $head -ne '743f52e73ec5cc90478b3591632406ac7764b45c') {
    throw "Expected mstan/gbrecompiled 743f52e73ec5cc90478b3591632406ac7764b45c; found $head"
}
$rbengine = Join-Path $engine 'external\rbengine'
$rbHead = (& git -C $rbengine rev-parse HEAD 2>$null).Trim()
if ($LASTEXITCODE -ne 0 -or $rbHead -ne '28a2a472986a7d692d0378a22e756b0936413507') {
    throw "Expected rbengine 28a2a472986a7d692d0378a22e756b0936413507; found $rbHead"
}
if (-not $GeneratorBuildDir) { $GeneratorBuildDir = Join-Path $engine 'build' }
$GeneratorBuildDir = [IO.Path]::GetFullPath($GeneratorBuildDir)
$cmake = Get-Command cmake -ErrorAction Stop
& $cmake.Source -G Ninja -S $engine -B $GeneratorBuildDir '-DCMAKE_BUILD_TYPE=Release' '-DRBE_BUILD_TESTS=OFF'
if ($LASTEXITCODE -ne 0) { throw "Recompiler configure failed ($LASTEXITCODE)" }
& $cmake.Source --build $GeneratorBuildDir --target gbrecomp --parallel 4
if ($LASTEXITCODE -ne 0) { throw "gbrecomp build failed ($LASTEXITCODE)" }
Write-Host "Built pinned gbrecomp. Generated game code must remain local and untracked."
