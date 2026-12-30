param([Parameter(Mandatory=$true)][string]$EngineRoot)
$ErrorActionPreference = 'Stop'
$repo = Split-Path -Parent $PSScriptRoot
$engine = (Resolve-Path -LiteralPath $EngineRoot).Path
$head = (& git -C $engine rev-parse HEAD).Trim()
if ($LASTEXITCODE -ne 0 -or $head -ne '743f52e73ec5cc90478b3591632406ac7764b45c') {
    throw "Expected mstan/gbrecompiled 743f52e73ec5cc90478b3591632406ac7764b45c; found $head"
}
$rbengine = Join-Path $engine 'external\rbengine'
$rbHead = (& git -C $rbengine rev-parse HEAD 2>$null).Trim()
if ($LASTEXITCODE -ne 0 -or $rbHead -ne '28a2a472986a7d692d0378a22e756b0936413507') {
    throw "Expected rbengine 28a2a472986a7d692d0378a22e756b0936413507; found $rbHead. Initialize the submodule and check out that commit first."
}
if ((& git -C $engine status --porcelain).Length -ne 0) { throw 'Engine checkout must be clean before applying this overlay.' }
$patchFile = Join-Path $PSScriptRoot 'patches\gbrecompiled-runtime.patch'
& git -C $engine apply --check $patchFile
if ($LASTEXITCODE -ne 0) { throw 'Runtime patch does not apply cleanly.' }
& git -C $engine apply $patchFile
if ($LASTEXITCODE -ne 0) { throw 'Runtime patch application failed.' }
$additions = Join-Path $PSScriptRoot 'runtime-additions'
Get-ChildItem $additions -Recurse -File | ForEach-Object {
    $relative = $_.FullName.Substring($additions.Length).TrimStart('\')
    $destination = Join-Path $engine $relative
    New-Item -ItemType Directory -Force (Split-Path $destination) | Out-Null
    Copy-Item -LiteralPath $_.FullName -Destination $destination -Force
}
Write-Host 'Applied the common runtime overlay. Generated game output is untouched.'

