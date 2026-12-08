
#!/bin/bash
set -e

REPO="https://codeload.github.com/Shritejzad/CNprac/zip/refs/heads/main"
TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT

echo ""
echo "=========================================="
echo "       COMPUTER NETWORKS PRACTICALS"
echo "=========================================="
echo "1.  Line Encoding"
echo "2.  Switch, Router and Wireless Networks"
echo "3.  Hamming Code"
echo "4.  CRC"
echo "5.  One-Bit ARQ"
echo "6.  Go-Back-N"
echo "7.  Selective Repeat"
echo "8.  OSPF"
echo "9.  RIP"
echo "10. TCP - Hello and File Transfer"
echo "11. TCP - Arithmetic and Trigonometric Calculator"
echo "12. TCP - Audio and Video Transfer"
echo "13. UDP - Script, Text, Audio and Video Transfer"
echo "15. Subnetting"
echo "16. DNS Lookup"
echo "17. Packet Format Analysis"
echo "18. TCP Multithreaded Chat"
echo "19. UDP Multithreaded Chat"
echo "=========================================="

read -r -p "Enter assignment number: " N

case "$N" in
  1) ITEMS=("lineencoding.cpp") ;;
  2) ITEMS=("CNASS2") ;;
  3) ITEMS=("hamming.cpp") ;;
  4) ITEMS=("crc.cpp") ;;
  5) ITEMS=("onebitarq.cpp") ;;
  6) ITEMS=("gobackn.cpp") ;;
  7) ITEMS=("selectiverepeat.cpp") ;;
  8) ITEMS=("CNASS8OSPF") ;;
  9) ITEMS=("CNASS9RIP") ;;
  10) ITEMS=("CNASS10") ;;
  11) ITEMS=("CNASS11") ;;
  12) ITEMS=("CNASS12") ;;
  13) ITEMS=("CNASS13") ;;
  15) ITEMS=("CNASS15SUB") ;;
  16) ITEMS=("CNASS16_dns.cpp") ;;
  17) ITEMS=("CNASS17_packet.cpp") ;;
  18) ITEMS=("CNASS18") ;;
  19) ITEMS=("CNASS19") ;;
  *) echo "Assignment unavailable."; exit 1 ;;
esac

echo ""
echo "Downloading assignment..."

curl -fsSL "$REPO" -o "$TMP/repo.zip"
unzip -q "$TMP/repo.zip" -d "$TMP"

ROOT="$TMP/CNprac-main"
DEST="$PWD/$(printf 'Assignment_%02d' "$N")"

mkdir -p "$DEST"

for ITEM in "${ITEMS[@]}"; do
    if [ ! -e "$ROOT/$ITEM" ]; then
        echo "Repository item missing: $ITEM"
        exit 1
    fi

    if [ -d "$ROOT/$ITEM" ]; then
        cp -R "$ROOT/$ITEM/." "$DEST/"
    else
        cp "$ROOT/$ITEM" "$DEST/"
    fi
done

echo ""
echo "Assignment downloaded successfully!"
echo "Location: $DEST"
