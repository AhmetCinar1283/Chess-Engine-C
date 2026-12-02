# Builds a C program for debugging in VS Code (used by tasks.json).
#
# - Active file is a .c file outside chess-engine/src (tests, experiments):
#   builds that file together with every engine .c file.
# - Anything else (a file inside src, a header, no file open):
#   builds the CLI from every .c file in chess-engine/src.
#
# -Sanitize: build with Clang + AddressSanitizer/UBSan into debug-asan.exe
#            (catches out-of-bounds, use-after-free, undefined behavior...).
#            Without it: plain GCC build into debug.exe.
#
# New .c files are picked up automatically, no list to maintain.
param([string]$Active = "", [switch]$Sanitize)

$root   = [IO.Path]::GetFullPath((Join-Path $PSScriptRoot "..\chess-engine"))
$src    = Join-Path $root "src"
$engine = Join-Path $src "engine"
$outDir = Join-Path $root "build"
$out    = Join-Path $outDir ($(if ($Sanitize) { "debug-asan.exe" } else { "debug.exe" }))

# Delete the old exe first, so a failed build can never run a stale program.
New-Item -ItemType Directory -Force $outDir | Out-Null
if (Test-Path $out) { Remove-Item $out -Force }

$activeFull = if ($Active) { [IO.Path]::GetFullPath($Active) } else { "" }
$insideSrc  = $activeFull.StartsWith($src + "\", [StringComparison]::OrdinalIgnoreCase)
$ownProgram = $activeFull -like "*.c" -and -not $insideSrc

if ($ownProgram) {
    $engineFiles = Get-ChildItem $engine -Recurse -Filter *.c | ForEach-Object FullName
    $sources = @($activeFull) + $engineFiles
    $what = "$(Split-Path $activeFull -Leaf) + engine"
} else {
    $sources = Get-ChildItem $src -Recurse -Filter *.c | ForEach-Object FullName
    $what = "CLI (all files in src)"
}

$flags = @("-std=c17", "-Wall", "-Wextra", "-Wpedantic", "-g", "-O0", "-I", $src)

if ($Sanitize) {
    # Clang lives in the MSYS2 CLANG64 environment (not on the global PATH).
    $compiler = "C:/msys64/clang64/bin/clang.exe"
    $flags += @(
        "-fsanitize=address,undefined",   # ASan + UBSan checks
        "-fno-sanitize-recover=all",      # stop at the first UB too
        "-fno-omit-frame-pointer"         # clearer stack traces
    )
    Write-Host "Building $what with Clang + sanitizers"
} else {
    $compiler = "gcc"
    Write-Host "Building $what with GCC"
}

& $compiler @flags @sources -o $out
exit $LASTEXITCODE
