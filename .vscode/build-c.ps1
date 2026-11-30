# Builds a C program for debugging in VS Code (used by tasks.json).
#
# - Active file is a .c file outside chess-engine/src (tests, experiments):
#   builds that file together with every engine .c file.
# - Anything else (a file inside src, a header, no file open):
#   builds the CLI from every .c file in chess-engine/src.
#
# New .c files are picked up automatically, no list to maintain.
param([string]$Active = "")

$root   = [IO.Path]::GetFullPath((Join-Path $PSScriptRoot "..\chess-engine"))
$src    = Join-Path $root "src"
$engine = Join-Path $src "engine"
$outDir = Join-Path $root "build"
$out    = Join-Path $outDir "debug.exe"

# Delete the old exe first, so a failed build can never run a stale program.
New-Item -ItemType Directory -Force $outDir | Out-Null
if (Test-Path $out) { Remove-Item $out -Force }

$activeFull = if ($Active) { [IO.Path]::GetFullPath($Active) } else { "" }
$insideSrc  = $activeFull.StartsWith($src + "\", [StringComparison]::OrdinalIgnoreCase)
$ownProgram = $activeFull -like "*.c" -and -not $insideSrc

if ($ownProgram) {
    $engineFiles = Get-ChildItem $engine -Recurse -Filter *.c | ForEach-Object FullName
    $sources = @($activeFull) + $engineFiles
    Write-Host "Building $(Split-Path $activeFull -Leaf) + engine"
} else {
    $sources = Get-ChildItem $src -Recurse -Filter *.c | ForEach-Object FullName
    Write-Host "Building CLI (all files in src)"
}

$flags = @("-std=c17", "-Wall", "-Wextra", "-Wpedantic", "-g", "-O0", "-I", $src)
& gcc @flags @sources -o $out
exit $LASTEXITCODE
