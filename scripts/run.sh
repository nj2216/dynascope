#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
DYNAMORIO_HOME="${DYNAMORIO_HOME:-${HOME}/opt/DynamoRIO-Linux}"
export DYNAMORIO_HOME
[[ -d "$DYNAMORIO_HOME" ]] || { echo "DynamoRIO not found at $DYNAMORIO_HOME. Set DYNAMORIO_HOME to its install directory." >&2; exit 1; }
if [[ $# -lt 2 ]]; then
  echo "Usage: $0 <client-name> <program> [program-args...]" >&2
  echo "Clients: inscount opcode_frequency bbcount branch_count call_trace call_edges memory_operand_count syscall_trace instrace bbtrace" >&2
  exit 2
fi
CLIENT="$1"; shift
case "$CLIENT" in
  inscount|opcode_frequency|bbcount|branch_count|call_trace|call_edges|memory_operand_count|syscall_trace|instrace|bbtrace) ;;
  *) echo "Unknown client: $CLIENT" >&2; exit 2 ;;
esac
CLIENT_SO="$ROOT/build/lib${CLIENT}.so"
[[ -f "$CLIENT_SO" ]] || { echo "Missing $CLIENT_SO. Run scripts/build.sh first." >&2; exit 1; }
exec "$DYNAMORIO_HOME/bin64/drrun" -c "$CLIENT_SO" -- "$@"
