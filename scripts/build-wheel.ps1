param(
    [string]$PythonExe = "python"
)

$ErrorActionPreference = "Stop"

$repoRoot = Resolve-Path (Join-Path $PSScriptRoot "..")
Set-Location $repoRoot

if (-not (Test-Path "pyproject.toml")) {
    throw "pyproject.toml not found in repo root."
}

& $PythonExe -m pip install --upgrade pip
& $PythonExe -m pip install -r requirements-build.txt
& $PythonExe -m build --wheel

$wheel = Get-ChildItem "dist\\*.whl" | Sort-Object LastWriteTime -Descending | Select-Object -First 1
if ($null -eq $wheel) {
    throw "Wheel was not created under dist/."
}

Write-Host "Wheel created:" $wheel.FullName

