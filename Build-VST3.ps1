param(
    [ValidateSet("Release", "Debug")]
    [string]$Configuration = "Release"
)

$ErrorActionPreference = "Stop"

cmake -S $PSScriptRoot -B "$PSScriptRoot/build" -G "Visual Studio 18 2026" -A x64
cmake --build "$PSScriptRoot/build" --config $Configuration --target 4441hz 4441hz_CLAP

Write-Host "VST3 and CLAP build completed in $PSScriptRoot/build"
