param(
    [Parameter(Mandatory=$true)][ValidateSet('SML_DX','SML2_DX')][string]$Game,
    [Parameter(Mandatory=$true)][string]$EngineRoot,
    [Parameter(Mandatory=$true)][string]$RomPath,
    [Parameter(Mandatory=$true)][string]$OutputRoot
)
$ErrorActionPreference = 'Stop'
$repo = Split-Path -Parent $PSScriptRoot
$engine = (Resolve-Path -LiteralPath $EngineRoot).Path
$rom = (Resolve-Path -LiteralPath $RomPath).Path
$outRoot = [IO.Path]::GetFullPath($OutputRoot)
$expected = @{
    'SML_DX' = @{ Size = 131072L; Sha = 'cc71de49e45c331c4a2aeb70ccc5bcb4dfb182b7ba4ec584290bf045ab8bf258' }
    'SML2_DX' = @{ Size = 1048576L; Sha = '1dd604a91b9ee99ef381cc795da3ae28c72d04ba9de78b355df829e56ce49c46' }
}[$Game]
if ((Get-Item -LiteralPath $rom).Length -ne $expected.Size) { throw 'ROM size does not match the selected game.' }
if ((Get-FileHash -LiteralPath $rom -Algorithm SHA256).Hash.ToLowerInvariant() -ne $expected.Sha) { throw 'ROM SHA-256 does not match the selected game.' }
$gbrecomp = Join-Path $engine 'build\bin\gbrecomp.exe'
if (-not (Test-Path -LiteralPath $gbrecomp)) { throw "Build gbrecomp first; missing $gbrecomp" }
New-Item -ItemType Directory -Force $outRoot | Out-Null
$configTemplate = Get-Content -LiteralPath (Join-Path $PSScriptRoot "configs\$Game.toml.in") -Raw
$gameOut = Join-Path $outRoot $Game
$dispatch = Join-Path $PSScriptRoot "configs\${Game}_dispatch.toml"
$config = $configTemplate.Replace('@ROM@', $rom.Replace('\','/')).Replace('@OUTPUT@', $gameOut.Replace('\','/')).Replace('@RUNTIME@', (Join-Path $engine 'runtime').Replace('\','/')).Replace('@DISPATCH@', $dispatch.Replace('\','/'))
$localConfig = Join-Path $outRoot "$Game.local.toml"
[IO.File]::WriteAllText($localConfig,$config,[Text.UTF8Encoding]::new($false))
try {
    & $gbrecomp --config $localConfig
    if ($LASTEXITCODE -ne 0) { throw "gbrecomp failed ($LASTEXITCODE)" }
} finally { Remove-Item -LiteralPath $localConfig -Force -ErrorAction SilentlyContinue }
Write-Host "Generated $Game locally at $gameOut. Keep that folder out of Git; it contains game-derived source."

