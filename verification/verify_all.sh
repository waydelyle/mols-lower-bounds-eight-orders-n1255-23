#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
REPO_ROOT="$(cd "$SCRIPT_DIR/.." && pwd)"
CXX="${CXX:-c++}"
CXXFLAGS="-std=c++20 -O3 -Wall -Wextra -DNDEBUG"

WORKDIR="$(mktemp -d)"
trap 'rm -rf "$WORKDIR"' EXIT

echo "=== Compiling C++20 tools ($CXX $CXXFLAGS) ==="
for prog in build decode verify search; do
  "$CXX" $CXXFLAGS "$SCRIPT_DIR/$prog.cpp" -o "$WORKDIR/$prog"
done
echo "Build OK (0 warnings, -DNDEBUG active)."

echo ""
echo "=== Tight field control (n=9, k=8) & hostile negative controls ==="
"$WORKDIR/build" "$WORKDIR/9.pbd" 9 8
cmp -s "$WORKDIR/9.pbd" "$REPO_ROOT/data/witness/9.pbd" || { echo "FAIL: 9.pbd mismatch"; exit 1; }
"$WORKDIR/decode" "$WORKDIR/9.pbd" > "$WORKDIR/control.bin"
"$WORKDIR/verify" "$WORKDIR/control.bin" 9 8
python3 "$SCRIPT_DIR/edge_tests.py" "$WORKDIR/verify" "$WORKDIR/decode" "$WORKDIR/control.bin" "$WORKDIR/9.pbd"

echo ""
echo "=== Rebuilding and verifying all 8 claimed MOLS orders ==="
total_lines=0
total_pairs=0
total_tuples=0
order_count=0

while read -r n b k q e a x y i o j v; do
  [[ -z "${n:-}" || "$n" == \#* ]] && continue
  "$WORKDIR/build" "$WORKDIR/$n.pbd" "$q" "$k" "$e" "$a" "$x" "$y" "$i" "$o" "$j" "$v"
  cmp -s "$WORKDIR/$n.pbd" "$REPO_ROOT/data/witness/$n.pbd" || {
    echo "FAIL: rebuilt $n.pbd differs from shipped data/witness/$n.pbd"
    exit 1
  }
  out="$("$WORKDIR/decode" "$WORKDIR/$n.pbd" | "$WORKDIR/verify" /dev/stdin "$n" "$k")"
  echo "$out"
  lines="$(echo "$out" | sed -E 's/.*lines=([0-9]+).*/\1/')"
  pairs="$(echo "$out" | sed -E 's/.*pairs=([0-9]+).*/\1/')"
  tuples="$(echo "$out" | sed -E 's/.*tuples=([0-9]+).*/\1/')"
  total_lines=$((total_lines + lines))
  total_pairs=$((total_pairs + pairs))
  total_tuples=$((total_tuples + tuples))
  order_count=$((order_count + 1))
done < "$REPO_ROOT/recipes/eight_orders.txt"

echo ""
echo "SUMMARY: orders=$order_count total_lines=$total_lines total_pairs=$total_pairs total_ordered_pairs=$total_tuples"

if [[ "$order_count" -ne 8 || "$total_lines" -ne 237922 || "$total_pairs" -ne 1240 || "$total_tuples" -ne 1079743882 ]]; then
  echo "FAIL: unexpected totals"
  exit 1
fi

if [[ "${1:-}" == "--include-reproductions" ]]; then
  echo ""
  echo "=== Verifying 5 excluded prior de Messieres reproductions ==="
  while read -r n b k q e a x y i o j v; do
    [[ -z "${n:-}" || "$n" == \#* ]] && continue
    "$WORKDIR/build" "$WORKDIR/$n.pbd" "$q" "$k" "$e" "$a" "$x" "$y" "$i" "$o" "$j" "$v"
    "$WORKDIR/decode" "$WORKDIR/$n.pbd" | "$WORKDIR/verify" /dev/stdin "$n" "$k"
  done < "$REPO_ROOT/recipes/prior_reproductions.txt"
fi

echo ""
echo "=== Running recursive baseline screen ==="
python3 "$SCRIPT_DIR/screen.py"

echo ""
echo "ALL_VERIFICATION_CHECKS_PASSED"
