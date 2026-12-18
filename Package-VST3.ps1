param(
    [ValidateSet("Release", "Debug")]
    [string]$Configuration = "Release"
)

$ErrorActionPreference = "Stop"
$root = $PSScriptRoot
$build = Join-Path $root "build"
$package = Join-Path $root "dist"

cmake -S $root -B $build -G "Visual Studio 18 2026" -A x64
cmake --build $build --config $Configuration --target 4441hz

$plugin = Get-ChildItem -Path $build -Filter "*.vst3" -Recurse | Select-Object -First 1
if ($null -eq $plugin) {
    throw "VST3 file was not found. Check the build output above."
}

Remove-Item $package -Recurse -Force -ErrorAction SilentlyContinue
New-Item -ItemType Directory -Force -Path $package | Out-Null
Copy-Item -Path $plugin.FullName -Destination $package -Recurse -Force
Compress-Archive -Path (Join-Path $package "*.vst3") -DestinationPath (Join-Path $package "444.1-hz-vst3.zip") -Force

Write-Host "Package created: $package\444.1-hz-vst3.zip"

