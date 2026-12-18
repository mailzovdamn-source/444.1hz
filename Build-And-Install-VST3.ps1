param(
    [ValidateSet("Release", "Debug")]
    [string]$Configuration = "Release"
)

$ErrorActionPreference = "Stop"
$root = $PSScriptRoot
$build = Join-Path $root "build"

cmake -S $root -B $build -G "Visual Studio 18 2026" -A x64
cmake --build $build --config $Configuration --target 4441hz

$plugin = Get-ChildItem -Path $build -Filter "*.vst3" -Recurse | Select-Object -First 1
if ($null -eq $plugin) {
    throw "VST3 file was not found. Check the build output above."
}

$vst3Folder = Join-Path ${env:CommonProgramFiles} "VST3"
New-Item -ItemType Directory -Force -Path $vst3Folder | Out-Null
Copy-Item -Path $plugin.FullName -Destination $vst3Folder -Recurse -Force

Write-Host "Installed 444.1 hz to $vst3Folder"
Write-Host "Restart FL Studio and run Plugin Manager > Find installed plugins."

