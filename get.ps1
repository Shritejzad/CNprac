
$ErrorActionPreference = "Stop"
$ProgressPreference = "SilentlyContinue"

$repo = "https://codeload.github.com/Shritejzad/CNprac/zip/refs/heads/main"
$temp = Join-Path $env:TEMP "CNprac_download"
$zip = Join-Path $temp "repo.zip"

$map = @{
    "1"  = @("lineencoding.cpp")
    "2"  = @("CNASS2")
    "3"  = @("hamming.cpp")
    "4"  = @("crc.cpp")
    "5"  = @("onebitarq.cpp")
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

Write-Host ""
Write-Host "=========================================="
Write-Host "       COMPUTER NETWORKS PRACTICALS"
Write-Host "=========================================="
Write-Host "1.  Line Encoding"
Write-Host "2.  Switch, Router and Wireless Networks"
Write-Host "3.  Hamming Code"
Write-Host "4.  CRC"
Write-Host "5.  One-Bit ARQ"
Write-Host "6.  Go-Back-N"
Write-Host "7.  Selective Repeat"
Write-Host "8.  OSPF"
Write-Host "9.  RIP"
Write-Host "10. TCP - Hello and File Transfer"
Write-Host "11. TCP - Arithmetic and Trigonometric Calculator"
Write-Host "12. TCP - Audio and Video Transfer"
Write-Host "13. UDP - Script, Text, Audio and Video Transfer"
Write-Host "15. Subnetting"
Write-Host "16. DNS Lookup"
Write-Host "17. Packet Format Analysis"
Write-Host "18. TCP Multithreaded Chat"
Write-Host "19. UDP Multithreaded Chat"
Write-Host "=========================================="

$n = Read-Host "Enter assignment number"

if (-not $map.ContainsKey($n)) {
    Write-Host "Assignment unavailable."
    exit
}

Remove-Item $temp -Recurse -Force -ErrorAction SilentlyContinue
New-Item -ItemType Directory -Path $temp | Out-Null

Write-Host "`nDownloading assignment..."

Invoke-WebRequest -Uri $repo -OutFile $zip
Expand-Archive -Path $zip -DestinationPath $temp -Force

$root = Join-Path $temp "CNprac-main"
$dest = Join-Path (Get-Location).Path ("Assignment_{0:D2}" -f [int]$n)

New-Item -ItemType Directory -Path $dest -Force | Out-Null

foreach ($item in $map[$n]) {
    $source = Join-Path $root $item

    if (-not (Test-Path $source)) {
        throw "Repository item missing: $item"
    }

    if (Test-Path $source -PathType Container) {
        Get-ChildItem -LiteralPath $source -Force |
            Copy-Item -Destination $dest -Recurse -Force
    }
    else {
        Copy-Item -Path $source -Destination $dest -Force
    }
}

Write-Host "`nAssignment downloaded successfully!"
Write-Host "Location: $dest"
