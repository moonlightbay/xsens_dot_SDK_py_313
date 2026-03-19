param(
    [string]$PythonExe = "python",
    [string]$WheelPath = ""
)

$ErrorActionPreference = "Stop"

$repoRoot = Resolve-Path (Join-Path $PSScriptRoot "..")
Set-Location $repoRoot

if (-not $WheelPath) {
    $wheel = Get-ChildItem "dist\\*.whl" | Sort-Object LastWriteTime -Descending | Select-Object -First 1
    if ($null -eq $wheel) {
        throw "No wheel found under dist/. Run scripts/build-wheel.ps1 first."
    }
    $WheelPath = $wheel.FullName
}

& $PythonExe -m pip install --force-reinstall $WheelPath

Write-Host "Installed wheel:" $WheelPath

