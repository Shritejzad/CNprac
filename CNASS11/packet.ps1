
$ErrorActionPreference = "Stop"
$ProgressPreference = "SilentlyContinue"

$repo = "https://codeload.github.com/Shritejzad/CNprac/zip/refs/heads/main"
$temp = Join-Path $env:TEMP "CNprac_PT"
$zip = Join-Path $temp "repo.zip"

$map = @{
    "2"  = "CNASS2"
    "8"  = "CNASS8OSPF"
    "9"  = "CNASS9RIP"
    "15" = "CNASS15SUB"
}

Write-Host ""
Write-Host "=================================="
Write-Host "    PACKET TRACER ASSIGNMENTS"
Write-Host "=================================="
Write-Host "2.  Switch, Router and Wireless"
Write-Host "8.  OSPF Routing"
Write-Host "9.  RIP Routing"
Write-Host "15. Subnetting"
Write-Host "=================================="

$n = Read-Host "Enter assignment number"

if (-not $map.ContainsKey($n)) {
    Write-Host "Invalid selection."
    exit
}

Remove-Item $temp -Recurse -Force -ErrorAction SilentlyContinue
New-Item -ItemType Directory -Path $temp | Out-Null

Invoke-WebRequest -Uri $repo -OutFile $zip
Expand-Archive -Path $zip -DestinationPath $temp -Force

$source = Join-Path (Join-Path $temp "CNprac-main") $map[$n]
$dest = Join-Path (Get-Location).Path ("Assignment_{0:D2}" -f [int]$n)

if (-not (Test-Path $source)) {
    throw "Assignment folder not found in repository."
}

New-Item -ItemType Directory -Path $dest -Force | Out-Null
Get-ChildItem -LiteralPath $source -Force |
    Copy-Item -Destination $dest -Recurse -Force

Write-Host ""
Write-Host "Assignment downloaded successfully!"
Write-Host "Location: $dest"
