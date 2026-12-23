#!/bin/sh
# Run from the lab12 directory. Stop as soon as a command fails.
set -e

program="${1:-./huffman}"
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT

# Make four small inputs for the byte-for-byte checks.
touch "$work/empty"
printf 'AAAAAAAAAAA' > "$work/one-symbol"
printf 'A\000B\377A\r\n' > "$work/mixed-bytes"

# printf uses octal escapes to write individual bytes.
for byte in $(seq 0 255); do
  octal=$(printf '%03o' "$byte")
  printf '%b' "\\0$octal"
done > "$work/all-bytes"

for input in texts/hamlet.txt texts/macbeth.txt texts/romeo-and-juliet.txt \
    "$work/empty" "$work/one-symbol" "$work/mixed-bytes" "$work/all-bytes"; do
  name=$(basename "$input")
  echo "Testing $name"

  "$program" -c "$input" "$work/packed.huf"
  "$program" -d "$work/packed.huf" "$work/restored"
  cmp "$input" "$work/restored"

  # Only the plays need to meet the compression ratio limit.
  case "$input" in
    texts/*)
      original=$(wc -c < "$input")
      compressed=$(wc -c < "$work/packed.huf")
      awk "BEGIN { printf \"  %d -> %d bytes (%.2f%%)\n\", $original, $compressed, 100 * $compressed / $original }"
      if [ "$((compressed * 100))" -gt "$((original * 70))" ]; then
        echo "  FAIL: compression ratio exceeds 70%." >&2
        exit 1
      fi
      ;;
  esac
done

echo "PASS: all 7 files restored byte for byte, and all 3 plays meet the 70% limit."
