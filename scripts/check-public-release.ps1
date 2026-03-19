param(
    [switch]$Strict
)

$ErrorActionPreference = "Stop"

$repoRoot = Resolve-Path (Join-Path $PSScriptRoot "..")
Set-Location $repoRoot

$blockerPaths = @(
    "include",
    "lib",
    "SDK Files",
    "XDPC SDK"
)

$reviewPaths = @(
    "examples"
)

$blockers = @()
foreach ($path in $blockerPaths) {
    if (Test-Path $path) {
        $blockers += (Resolve-Path $path).Path
    }
}

$reviews = @()
foreach ($path in $reviewPaths) {
    if (Test-Path $path) {
        $reviews += (Resolve-Path $path).Path
    }
}

$logFiles = Get-ChildItem -File -Filter "logfile_*.csv" -ErrorAction SilentlyContinue
foreach ($file in $logFiles) {
    $reviews += $file.FullName
}

if ($blockers.Count -gt 0) {
    Write-Host "Public release blockers found:" -ForegroundColor Red
    foreach ($item in $blockers) {
        Write-Host "  - $item"
    }
    Write-Host ""
    Write-Host "Remove these vendor SDK files from the public repository, or keep the repository private."
    exit 1
}

if ($reviews.Count -gt 0) {
    Write-Host "Items that still need manual review:" -ForegroundColor Yellow
    foreach ($item in $reviews) {
        Write-Host "  - $item"
    }
    Write-Host ""
    Write-Host "These items may be safe only if they were rewritten by you or intentionally kept private."
    if ($Strict) {
        exit 1
    }
}

Write-Host "No known public-release blockers were found."

