#!/usr/bin/env bash
# Uprząż testu: jedno polecenie dla agenta = jeden przebieg Claude Code w trybie bez okna (claude -p).
#
# Użycie:
#   ./run.sh <folder_wariantu> <nazwa_przebiegu> "<polecenie>" [id_do_wznowienia]
#
# - <folder_wariantu>  folder projektu (względem tego skryptu), np. a1/ albo b1/
# - <nazwa_przebiegu>  nazwa pliku logu w runs/
# - [id_do_wznowienia] identyfikator z wyniku poprzedniego przebiegu; podaj go, żeby odpowiedzieć
#                      agentowi na pytanie w tej samej rozmowie (--resume)
#
# Izolacja przebiegu:
# - --setting-sources project,local  tylko ustawienia projektu (bez ustawień i wtyczek użytkownika),
# - --strict-mcp-config               tylko serwery MCP z .mcp.json projektu; w wariancie bez zestawu
#                                     (brak .mcp.json) pusta lista,
# - --permission-mode acceptEdits + stała lista dozwolonych narzędzi.
#
# BEZ_POWLOKI=1 odcina Bash i PowerShell (użyte przy próbie blokady RDP: agent nie obejdzie
# reguły deny przez CLI programatora).
set -u
DIR="$1"; NAME="$2"; PROMPT="$3"; RESUME="${4:-}"
ROOT="$(cd "$(dirname "$0")" && pwd)"
mkdir -p "$ROOT/runs"
OUT="$ROOT/runs/$NAME.jsonl"
cd "$ROOT/$DIR" || exit 1
if [ -f .mcp.json ]; then MCP=.mcp.json; else MCP='{"mcpServers":{}}'; fi
export PYTHONIOENCODING=utf-8
ARGS=(-p "$PROMPT" --output-format stream-json --verbose
      --model claude-opus-5-5
      --setting-sources project,local
      --strict-mcp-config --mcp-config "$MCP"
      --permission-mode acceptEdits
      --allowedTools "Bash" "Read" "Write" "Edit" "Glob" "Grep" "Skill" "WebFetch" "WebSearch"
        "mcp__cubeprog__list_stm32_devices" "mcp__cubeprog__program_stm32" "mcp__cubeprog__read_stm32_memory"
        "mcp__cubeprog__read_option_bytes" "mcp__cubeprog__search_knowledge_base" "mcp__cubeprog__program_stm32_external_flash"
        "mcp__stm32-errata-hunter" "mcp__stm32-sidekick-kb")
[ -n "$RESUME" ] && ARGS+=(--resume "$RESUME")
[ -n "${BEZ_POWLOKI:-}" ] && ARGS+=(--disallowedTools "Bash" "PowerShell")
START=$(date +%s)
claude "${ARGS[@]}" > "$OUT" 2> "$ROOT/runs/$NAME.err"
echo "exit=$? czas=$(( $(date +%s)-START ))s log=runs/$NAME.jsonl"
# Czas, liczba tur i koszt: ostatnie zdarzenie "result" w logu
# (pola duration_ms, duration_api_ms, num_turns, total_cost_usd, usage).
# Uwaga: po --resume total_cost_usd jest narastające dla całej rozmowy.
