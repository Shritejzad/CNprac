
#!/bin/bash
set -e

REPO="https://codeload.github.com/Shritejzad/CNprac/zip/refs/heads/main"
TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT

echo "Available assignments: 1-19 (except 5 and 14)"
read -r -p "Enter assignment number: " N

case "$N" in
  1) ITEMS=("lineencoding.cpp") ;;
  2) ITEMS=("CNASS2") ;;
  3) ITEMS=("hamming.cpp") ;;
  4) ITEMS=("crc.cpp") ;;
  6) ITEMS=("gobackn.cpp") ;;
  5) ITEMS=("onebitarq.cpp") ;;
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

echo "Downloading assignment..."

curl -fL "$REPO" -o "$TMP/repo.zip"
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

