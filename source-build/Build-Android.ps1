param(
    [Parameter(Mandatory=$true)][ValidateSet('SML_DX','SML2_DX')][string]$Game,
    [Parameter(Mandatory=$true)][string]$GeneratedAndroidProject,
    [Parameter(Mandatory=$true)][string]$JavaHome,
    [Parameter(Mandatory=$true)][string]$AndroidSdkRoot,
    [Parameter(Mandatory=$true)][string]$Sdl2SourceDir,
    [ValidateSet('Debug','Release')][string]$BuildType = 'Release'
)
$ErrorActionPreference = 'Stop'
$repo = Split-Path -Parent $PSScriptRoot
$GeneratedAndroidProject = (Resolve-Path -LiteralPath $GeneratedAndroidProject).Path
foreach ($required in @($JavaHome,$AndroidSdkRoot,$Sdl2SourceDir)) {
    if (-not (Test-Path -LiteralPath $required)) { throw "Required build input not found: $required" }
}
$overlay = Join-Path $repo ('android-overlay\' + $Game)
$featureRoot = Join-Path $repo 'achievements\source\features'
$appMain = Join-Path $GeneratedAndroidProject 'app\src\main'
if (-not (Test-Path -LiteralPath (Join-Path $appMain 'AndroidManifest.xml'))) { throw 'Generated Android project is missing AndroidManifest.xml.' }
$env:JAVA_HOME = (Resolve-Path -LiteralPath $JavaHome).Path
$env:ANDROID_HOME = (Resolve-Path -LiteralPath $AndroidSdkRoot).Path
$env:ANDROID_SDK_ROOT = $env:ANDROID_HOME
$env:SDL2_SOURCE_DIR = (Resolve-Path -LiteralPath $Sdl2SourceDir).Path.Replace('\','/')
$env:SML_FEATURE_ROOT = $featureRoot.Replace('\','/')
$nativeCmake = Join-Path $GeneratedAndroidProject 'app\jni\src\CMakeLists.txt'
if (-not (Test-Path -LiteralPath $nativeCmake)) { throw "Generated Android native CMake file missing: $nativeCmake" }
$nativeCmakeText = Get-Content -LiteralPath $nativeCmake -Raw
$featureInclude = 'include("$ENV{SML_FEATURE_ROOT}/features.cmake")'
$nativeCmakeText = [regex]::Replace($nativeCmakeText, 'include\("\$\{GBRECOMP_OUT_DIR\}/\.\./\.\./\.\./features/features\.cmake"\)', [System.Text.RegularExpressions.MatchEvaluator]{ param($m) $featureInclude })
if (-not $nativeCmakeText.Contains($featureInclude)) { throw 'Could not redirect Android feature include to the public source tree.' }
[IO.File]::WriteAllText($nativeCmake,$nativeCmakeText,[Text.UTF8Encoding]::new($false))
$gradle = Join-Path $GeneratedAndroidProject 'gradlew.bat'
if (-not (Test-Path -LiteralPath $gradle)) { throw 'Generated Android project is missing gradlew.bat.' }
Copy-Item -LiteralPath (Join-Path $overlay 'AndroidManifest.xml') -Destination (Join-Path $appMain 'AndroidManifest.xml') -Force
Copy-Item -LiteralPath (Join-Path $overlay 'java') -Destination $appMain -Recurse -Force
Push-Location $GeneratedAndroidProject
try {
    & $gradle --no-daemon --max-workers=4 ":app:assemble$BuildType"
    if ($LASTEXITCODE -ne 0) { throw "Android Gradle build failed ($LASTEXITCODE)" }
} finally {
    Pop-Location
    Remove-Item Env:SML_FEATURE_ROOT -ErrorAction SilentlyContinue
}
Write-Host "Built $Game Android $BuildType from generated project plus public host-app overlay. No ROM asset is copied."
