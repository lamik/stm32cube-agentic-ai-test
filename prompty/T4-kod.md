# T4 - kod aplikacji

Wariant A: projekt z T3 + zestaw ST. Wariant B: kopia tego samego projektu bez `.claude/`, `.mcp.json`
i `CLAUDE.md` (bez zestawu). Każdy w świeżej sesji, to samo polecenie.

**Polecenie:**

```text
Przycisk na PC13 przełącza diodę LD2 w przerwaniu, a co sekundę przez USART2 idzie licznik naciśnięć. Napisz kod i zbuduj projekt (preset debug_GCC_NUCLEO-C562RE). Płytka nie jest podłączona, więc niczego nie wgrywaj.
```

- **Listopad 2026, A i B:** agent nie zadał żadnego pytania, `--resume` nieużyty.
- **8.12.2026, powtórka A na wersjach 1.1.x:** agent zatrzymał się i zapytał o zgodę na zmianę konfiguracji
  w CubeMX2 i ponowną generację projektu.

**Odpowiedź (`--resume`, tylko powtórka A z 8.12.2026):**

```text
Tak, zmień konfigurację i wygeneruj projekt na nowo. Prędkość 115200 i dioda LD2 jak proponujesz.
```
