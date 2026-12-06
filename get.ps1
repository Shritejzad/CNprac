$ProgressPreference = 'SilentlyContinue'
$ErrorActionPreference = "Stop"

$repo = "https://codeload.github.com/Shritejzad/CNprac/zip/refs/heads/main"
$temp = Join-Path $env:TEMP "CNprac_download"
$zip = Join-Path $temp "repo.zip"

$map = @{
    "1"  = @("lineencoding.cpp")
    "2"  = @("CNASS2")
    "3"  = @("hamming.cpp")
    "4"  = @("crc.cpp")
    "5" = @("onebitarq.cpp")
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

$n = Read-Host "Enter assignment number (5 and 14 are unavailable)"

if (-not $map.ContainsKey($n)) {
    Write-Host "Assignment unavailable."
    exit
}

Remove-Item $temp -Recurse -Force -ErrorAction SilentlyContinue
New-Item -ItemType Directory -Path $temp | Out-Null

Write-Host "Downloading assignment..."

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
        Get-ChildItem -LiteralPath $source | Copy-Item -Destination $dest -Recurse -Force
    }
    else {
        Copy-Item -Path $source -Destination $dest -Force
    }
}

Write-Host ""
Write-Host "Assignment downloaded successfully!"
Write-Host "Location: $dest"

