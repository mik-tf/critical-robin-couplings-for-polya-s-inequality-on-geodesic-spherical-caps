#!/usr/bin/env bash
# Build, audit, and run the zero-libm IEEE-754 interval certificate cert_robin.c.
# Verifies: 0 FMA, 0 hwsqrt, 0 x87, 0 libm, byte-identical -O0 == -O2, and sabotage rejection.
# Usage: bash verify_cert.sh [OUT_DIR]
#   Without OUT_DIR: writes cert_robin.txt, cert_robin_sabotage.txt, cert_audit.log, SHA256SUMS in code/.
#   With OUT_DIR:    builds and audits inside OUT_DIR (for read-only sandbox runs), writing OUT_DIR/cert_robin.txt.
set -euo pipefail

DIR="$(cd "$(dirname "$0")" && pwd)"
OUT_DIR="${1:-}"

FLAGS="-std=c99 -Wall -Wextra -mfpmath=sse -msse2 -mno-fma -fno-fast-math -ffp-contract=off -fno-builtin"
WORK="${OUT_DIR:-$DIR}"
mkdir -p "$WORK"
for tool in gcc objdump ldd sha256sum grep diff awk; do
  command -v "$tool" >/dev/null 2>&1 || { echo "ERROR: required tool '$tool' not found" >&2; exit 1; }
done
BIN_O2="$WORK/cert_robin_O2.bin"
BIN_O0="$WORK/cert_robin_O0.bin"
OUT_O2="$WORK/cert_robin_O2.out"
OUT_O0="$WORK/cert_robin_O0.out"
cleanup() { rm -f "$BIN_O2" "$BIN_O0" "$OUT_O2" "$OUT_O0"; }
trap cleanup EXIT

gcc $FLAGS -O2 "$DIR/cert_robin.c" -o "$BIN_O2"
gcc $FLAGS -O0 "$DIR/cert_robin.c" -o "$BIN_O0"

count_re() {
  local re="$1" text="$2" out rc=0
  out=$(printf '%s\n' "$text" | grep -Eic -- "$re") || rc=$?
  [ "$rc" -le 1 ] || return "$rc"
  printf '%s\n' "$out"
}

check_bin() {
  local bin="$1" tag="$2"
  local disasm deps fma hwsqrt x87 libm
  disasm=$(objdump -d "$bin")
  [ -n "$disasm" ]
  deps=$(ldd "$bin")
  [ -n "$deps" ]
  fma=$(count_re $'\t''(v?fn?m(add|sub)[a-z0-9]*)\b' "$disasm")
  hwsqrt=$(count_re $'\t''(v?sqrt[sp][sd])\b' "$disasm")
  x87=$(count_re $'\t''(f(i)?(ld|st)[a-z0-9]*|f(i)?(add|mul|div|sub)[a-z0-9]*|fsqrt|fxch|fu?com[a-z0-9]*)\b' "$disasm")
  libm=$(count_re 'libm\.so' "$deps")
  echo "[$tag] FMA=$fma hwsqrt=$hwsqrt x87=$x87 libm=$libm"
  [ "$fma" -eq 0 ] && [ "$hwsqrt" -eq 0 ] && [ "$x87" -eq 0 ] && [ "$libm" -eq 0 ]
}

AUDIT_LOG="$WORK/cert_audit.log"
{
  echo "C99 interval certificate audit (cert_robin.c)"
  check_bin "$BIN_O2" "O2"
  check_bin "$BIN_O0" "O0"
  control_rc=0
  "$BIN_O2" > "$OUT_O2" || control_rc=$?
  [ "$control_rc" -eq 0 ]
  control_o0_rc=0
  "$BIN_O0" > "$OUT_O0" || control_o0_rc=$?
  [ "$control_o0_rc" -eq 0 ]
  diff -u "$OUT_O2" "$OUT_O0"
  H_O2=$(sha256sum "$OUT_O2" | awk '{print $1}')
  H_O0=$(sha256sum "$OUT_O0" | awk '{print $1}')
  echo "SHA256(-O2) = $H_O2"
  echo "SHA256(-O0) = $H_O0"
  [ "$H_O2" = "$H_O0" ]
  echo "Comparison: -O0 == -O2 (byte-identical)"
  echo "Instruction audit: FMA=0 hwsqrt=0 x87=0 libm=0"
} > "$AUDIT_LOG"

cp "$OUT_O2" "$WORK/cert_robin.txt"

{
  for s in 1 2 3 4 5 6 7; do
    echo "== sabotage $s =="
    set +e
    out=$("$BIN_O2" "$s")
    sabotage_rc=$?
    set -e
    echo "$out" | grep -E 'FAIL|REJECTED'
    echo "exit code $sabotage_rc"
    [ "$sabotage_rc" -ne 0 ]
    [ "$sabotage_rc" -eq 1 ]
  done
} > "$WORK/cert_robin_sabotage.txt"

if [ -z "$OUT_DIR" ]; then
  (cd "$DIR" && sha256sum cert_robin.c cert_robin.txt cert_robin_sabotage.txt cert_audit.log \
    check_counting_law.c check_counting_law.txt verify_mpmath.py verify_mpmath.txt \
    generate_figures.py verify_cert.sh > SHA256SUMS)
  cat "$AUDIT_LOG"
fi
