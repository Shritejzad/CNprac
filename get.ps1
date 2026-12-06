$ErrorActionPreference = "Stop"

$repo = "https://codeload.github.com/Shritejzad/CNprac/zip/refs/heads/main"
$temp = Join-Path $env:TEMP "CNprac_download"
$zip = Join-Path $temp "repo.zip"

$map = @{
    "1"  = @("lineencoding.cpp")
    "2"  = @("CNASS2")
    "3"  = @("hamming.cpp")
    "4"  = @("crc.cpp")
    "6"  = @("gobackn.cpp")
    "7"  = @("selectiverepeat.cpp")
    "8"  = @("CNASS8OSPF")
    "9"  = @("CNASS9RIP")
    "10" = @("CNASS10")
    "11" = @("CNASS11")
    "12" = @("CNASS12")
    "13" = @("CNASS13")
    "15" = @("CNASS15SUB")
    "16" = @("CNASS16_dns.cpp")
    "17" = @("CNASS17_packet.cpp")
    "18" = @("CNASS18")
    "19" = @("CNASS19")
}

$n = Read-Host "Enter assignment number (1-19)"
if (-not $map.ContainsKey($n)) {
    Write-Host "That assignment is not available in this repository."
    exit
}

Remove-Item $temp -Recurse -Force -ErrorAction SilentlyContinue
New-Item $temp -ItemType Directory | Out-Null

Write-Host "Downloading assignment files..."
Invoke-WebRequest $repo -OutFile $zip
Expand-Archive $zip -DestinationPath $temp
$root = Join-Path $temp "CNprac-main"

$dest = Join-Path (Get-Location) ("Assignment_{0:D2}" -f [int]$n)
New-Item $dest -ItemType Directory -Force | Out-Null

foreach ($item in $map[$n]) {
    $source = Join-Path $root $item
    if (-not (Test-Path $source)) {
        throw "Repository file or folder missing: $item"
    }
    Copy-Item $source $dest -Recurse -Force
}

Write-Host "Downloaded successfully to: $dest"
