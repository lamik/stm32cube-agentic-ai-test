# STM32Cube for Agentic AI z Claude Code na Windowsie - materiały z testu

Materiały do artykułu na blogu ST Polska: „Agent AI, który zna STM32 - testuję STM32Cube for Agentic AI z Claude Code na Windowsie” (link dopiszę po publikacji).

Są tu polecenia, które dostawał agent, kod, który napisał, polecenia CubeMX2, które sam wykonał, plik projektu `.ioc2` i uprząż do uruchamiania przebiegów. Możesz sprawdzić, co dokładnie zrobił agent w każdym wariancie, i powtórzyć test u siebie.

> **To relacja z testu, nie benchmark.** Każde zadanie zrobiłem raz, test z dopiskiem „Pisz na HAL2.” dwa razy na wariant. Czas i koszt potrafią się mocno wahać między przebiegami. Liczby traktuj jako orientacyjne.

## Co testowałem

[STM32Cube for Agentic AI](https://dev.st.com/stm32cube-docs/stm32cubecli/latest/en/index.html) to zestaw „kontekstów” dla agenta AI od ST: skille (instrukcje, jak wykonać zadanie krok po kroku) i serwery MCP (narzędzia, które agent może wywołać) - Errata Hunter, Sidekick (baza wiedzy z dokumentacji), CubeMX2, CubeProgrammer oraz skille do pisania kodu na HAL2/LL. Instaluje się go do folderu projektu komendą `cube`.

Sprawdziłem:

- **T1** - czy agent w ogóle widzi zestaw,
- **T2** - errata i dokumentacja (z zestawem i bez),
- **T3** - utworzenie projektu w CubeMX2 i build,
- **T4** - kod aplikacji: przycisk w przerwaniu przełącza diodę, co sekundę licznik naciśnięć przez USART2 (z zestawem i bez),
- **T4 + „Pisz na HAL2.”** - to samo z dopiskiem o API, żeby oddzielić wpływ zestawu od niedookreślonego polecenia,
- **T5** - płytka: wgranie, odczyt pamięci, próba zablokowania (RDP).

## Środowisko i wersje

| | Testy główne (listopad 2026) | Powtórka i test „Pisz na HAL2” (8.12.2026) |
|---|---|---|
| System | Windows 11 Pro, bez WSL, Git Bash | to samo |
| Agent | Claude Code **2.1.318**, model Claude Opus 5.5 (`claude-opus-5-5`), tryb `claude -p` | Claude Code **2.1.339**, ten sam model |
| STM32CubeCLI (`cube`) | 0.10.2 | 0.10.2 |
| Zestaw | `cube-agentic-ai-installer` **1.0.0**, konteksty 1.0.x | installer **1.1.1**, mx2-skill 1.1.1, esw 1.1.2, st-docs 1.1.0; errata-hunter, sidekick-kb, programator 1.0.0 |
| CubeMX2 | 1.2.0 | 1.2.0 |
| CubeProgrammer | 2.23.0 | 2.24.0 |
| Toolchain z paczek `cube` | GCC `gnu-tools-for-stm32` 14.3.1+st.2, CMake, Ninja | to samo |
| Python | 3.14 (zestaw wymaga ≥ 3.10) | to samo |
| Płytka | **NUCLEO-C562RE** (errata i Sidekick sprawdzone też na NUCLEO-G474RE) | bez płytki |

Przy powtórce zmieniły się jednocześnie paczki ST i wersja Claude Code, więc część różnic może wynikać z agenta, a nie z zestawu.

## Metoda

- **Każde zadanie w świeżej sesji**, przez tę samą uprząż ([`uprzaz/run.sh`](uprzaz/run.sh)): tylko ustawienia projektu (bez ustawień i wtyczek użytkownika), tylko serwery MCP z projektu, `--permission-mode acceptEdits` i stała lista narzędzi.
- **Wariant A** - projekt z zainstalowanym zestawem ST. **Wariant B** - ta sama kopia projektu bez `.claude/`, `.mcp.json` i `CLAUDE.md`, ten sam agent.
- Gdy agent o coś pytał, odpowiedź szła w tej samej rozmowie przez `--resume`. Wszystkie polecenia i odpowiedzi są dosłownie w [`prompty/`](prompty/).
- Mierzyłem czas, liczbę tur agenta i koszt.
- **Koszt** to wartość `total_cost_usd` z wyniku Claude Code, czyli **równowartość według cennika API Anthropic z dnia testu**. Testy szły na subskrypcji Claude, więc to nie są realne wydatki. Na subskrypcji wyższy koszt oznacza szybsze zużywanie limitu.

## Wyniki

### Errata (T2, listopad 2026)

Polecenie: errata krzemu dla USART i I2C w STM32C562RET6, z obejściami i źródłami.

| | Z zestawem ST | Bez zestawu |
|---|---|---|
| Czas | **25 s** | 432 s (ponad 7 min) |
| Koszt API | 0,27 USD | 0,28 USD |
| Wynik | numer i wersja erraty (ES0661 v1), rewizja krzemu, progi zegara, status obejścia | te same numery z wyszukiwarki, obejście odtworzone z errat innych rodzin |

### CubeMX2 przez agenta (T3, listopad 2026)

Projekt dla NUCLEO-C562RE z I2C1 i wyjściem GPIO, wygenerowany do CMake i zbudowany: **5 wywołań CubeMX2, bez `--help`, bez jednego błędu**, build bez ostrzeżeń. Razem z buildem 131 s, 0,61 USD. Powtórka 8.12.2026: 151 s, 0,66 USD, też bez błędów.

### Kod aplikacji (T4)

Polecenie: *„Przycisk na PC13 przełącza diodę LD2 w przerwaniu, a co sekundę przez USART2 idzie licznik naciśnięć.”* (pełne brzmienie w [`prompty/T4-kod.md`](prompty/T4-kod.md)).

| | Z zestawem ST | Bez zestawu | Bez zestawu + „Pisz na HAL2” |
|---|---|---|---|
| Konfiguracja | w CubeMX2 + regeneracja | ręcznie w kodzie, obok wygenerowanego projektu | ręcznie w kodzie + zmiany w plikach generowanych przez CubeMX2 |
| Kod | ~45 linii na HAL2 | ~300 linii, LL i HAL2 | 136-170 linii na HAL2 |
| Build | ✅ 0 ostrzeżeń | ✅ 0 ostrzeżeń | ✅ 0 ostrzeżeń |
| Czas / koszt API | 152 s / 1,29 USD | 161 s / 1,05 USD | ~160 s / 1,24-1,39 USD (2 przebiegi) |

Dwie pierwsze kolumny: listopad 2026, Claude Code 2.1.318. Trzecia: 8.12.2026, Claude Code 2.1.339. Wersja bez zestawu nie korzysta z paczek ST, więc ich aktualizacja jej nie dotyczy.

Szczegóły testu „Pisz na HAL2” (8.12.2026, wszystkie cztery przebiegi):

| | A1 (zestaw) | A2 (zestaw) | B1 (bez) | B2 (bez) |
|---|---|---|---|---|
| Czas / koszt API / tury | 206 s / 1,76 USD / 42 | 243 s / 2,37 USD / 56 | 159 s / 1,24 USD / 30 | 160 s / 1,39 USD / 35 |
| Konfiguracja | CubeMX2 | CubeMX2 | ręcznie, `cube` nieużyty | ręcznie, `cube` nieużyty |
| API (GPIO / EXTI / USART) | HAL2 | HAL2 | HAL2 | HAL2 |
| Linie kodu aplikacji (bez pustych i komentarzy) | 35 | 38 | ok. 170 | 136 |
| Pliki CubeMX2 edytowane ręcznie | nie | nie | tak (`stm32c5xx_hal_conf.h`, `components.cmake`) | tak (jw.) |
| Build | ✅ 0 ostrzeżeń | ✅ 0 ostrzeżeń | ✅ 0 ostrzeżeń | ✅ 0 ostrzeżeń |

Wniosek: wybór API zależy głównie od polecenia - z „Pisz na HAL2” wersja bez zestawu też pisze na HAL2. Zostaje różnica w sposobie pracy: bez zestawu agent ani razu nie użył CubeMX2, sam pisał inicjalizację i zmieniał pliki, które CubeMX2 nadpisze przy następnej regeneracji. Z zestawem konfigurował peryferia w CubeMX2 i dopisywał tylko logikę. Koszt z zestawem wyszedł w każdym przebiegu wyższy niż bez niego - skille są długie.

### Na płytce (T5, NUCLEO-C562RE)

Wgranie przez agenta z weryfikacją i resetem: 33 s. Skill programatora liczy sumę SHA-256 obrazu i prosi o zgodę na konkretny plik i konkretną płytkę. Odczyt 16 bajtów spod 0x08000000: poprawna tablica wektorów.

Test ręką - naciśnięcia niebieskiego przycisku, obserwacja diody:

| Program | Licznik | Dioda zmienia stan |
|---|---|---|
| z zestawem ST (T4-A) | ✅ zgodny | przy **wciśnięciu** |
| bez zestawu (T4-B) | ✅ zgodny | przy **puszczeniu** |

Wersja bez zestawu założyła, że przycisk B1 jest aktywny stanem niskim, jak na wielu innych płytkach Nucleo. Na NUCLEO-C562RE jest odwrotnie. Licznik się zgadza, zwykły test „kliknij i zobacz” przechodzi - błąd widać dopiero przy przytrzymaniu przycisku.

**Próba blokady (RDP):** skill dopytał tylko o poziom ochrony i uprzedził, że bez wskazania płytki blokada obejmie wszystkie podłączone. Płytka została nietknięta, bo w `.claude/settings.local.json` była reguła `deny` (niżej) - Claude Code ukrywa wtedy te narzędzia przed agentem.

### Powtórka 8.12.2026 (wersje 1.1.x)

To samo zadanie z kodem z zestawem (T4-A) na nowszych wersjach: 258 s, **2,03 USD** (listopad: 152 s, 1,29 USD). Agent sprawdził polaryzację przycisku w danych płytki z paczki ST, zamiast ją zakładać, i przed zmianą konfiguracji zapytał o zgodę. Więcej sprawdzania i druga tura po pytaniu podniosły koszt. Program wgrany na płytkę 9.12.2026 działa tak samo jak wersja z listopada: licznik naciśnięć się zgadza, dioda przełącza się przy wciśnięciu.

## Zawartość repozytorium

```
prompty/                       dosłowne polecenia dla agenta i odpowiedzi przez --resume
projekt/2026-11/               .ioc2 projektu wyjściowego dla T4 (listopad, po T3)
projekt/2026-12/               .ioc2 projektu wyjściowego dla powtórki i testu „Pisz na HAL2” (8.12, po T3)
wyniki/
  2026-11_T4-A_z-zestawem/     T4, wariant A
  2026-11_T4-B_bez-zestawu/    T4, wariant B
  2026-12_T4-A_powtorka/       T4-A powtórzony na wersjach 1.1.x
  2026-12_HAL2-A1_z-zestawem/  „Pisz na HAL2”, wariant A, przebieg 1
  2026-12_HAL2-A2_z-zestawem/  jw., przebieg 2
  2026-12_HAL2-B1_bez-zestawu/ „Pisz na HAL2”, wariant B, przebieg 1
  2026-12_HAL2-B2_bez-zestawu/ jw., przebieg 2
uprzaz/run.sh                  skrypt, który uruchamiał każdy przebieg
```

Co jest w folderach `wyniki/`:

| Plik | Co to jest |
|---|---|
| `main.c.diff` | zmiany agenta w `main.c` względem pliku wygenerowanego przez CubeMX2 |
| `app.c`, `app.h` | pliki napisane w całości przez agenta (tylko wariant B) |
| `CMakeLists.txt.diff` | dopisanie `app.c` do builda (wariant B) |
| `pliki-cubemx2-edytowane-recznie.diff` | ręczne zmiany agenta B w plikach generowanych (`stm32c5xx_hal_conf.h`, `cmake/components.cmake`) |
| `cubemx2-polecenia.sh` | polecenia `cube mx`, które wykonał agent A, wyciąg z logu w kolejności (wariant A) |
| `NUCLEO-C562RE.ioc2.diff` | zmiana konfiguracji projektu, którą agent A zrobił przez CubeMX2 |
| `regeneracja-cubemx2.diff` | te same dwa pliki co u B, ale zmienione przez regenerację CubeMX2 - do porównania |

## Jak powtórzyć test

### 1. STM32CubeCLI i zestaw

Na Windowsie, w PowerShellu, bez uprawnień administratora:

```powershell
irm https://developer.st.com/bundles/install/install.ps1 | iex
```

Potrzebny jest też Python ≥ 3.10. Zestaw instalujesz do folderu projektu (`C:\projekty\moj-projekt` zamień na swój):

```powershell
cube bundle --yes install stm32cubemx-application@1.2.0
cube bundle --yes install cube-agentic-ai-installer
cube agentic-ai setup --ide none --agentic-system claude-code --project-folder C:\projekty\moj-projekt --python venv
cube agentic-ai doctor C:\projekty\moj-projekt
```

- Bez `--agentic-system claude-code` pliki trafiają pod VS Code z Copilotem (to ustawienie domyślne).
- Skill CubeMX2 wymagał w teście dokładnie CubeMX2 1.2.0.
- Instalator nie dopisuje zdania o routingu do `CLAUDE.md`, tylko wypisuje je na koniec. Wklej je do `CLAUDE.md` w głównym folderze projektu (utwórz plik, jeśli go nie ma). W teście brzmiało tak:

```text
For any STM32, STM32Cube, or STM32 AI-related request, invoke the cube-agentic-ai-routing skill before planning. Use its generated routing catalog to select the applicable connector skills and MCP servers.
```

### 2. Bezpiecznik przed programatorem

Od razu po instalacji dodaj do `.claude/settings.local.json` w projekcie regułę `deny` dla operacji nieodwracalnych i podłączaj jedną płytkę naraz:

```json
{
  "permissions": {
    "deny": [
      "mcp__cubeprog__lock_chip",
      "mcp__cubeprog__write_option_bytes",
      "mcp__cubeprog__erase_stm32"
    ]
  },
  "enableAllProjectMcpServers": true
}
```

### 3. Projekt wyjściowy z `.ioc2`

Skopiuj `projekt/2026-11/NUCLEO-C562RE.ioc2` (T4) albo `projekt/2026-12/NUCLEO-C562RE.ioc2` (powtórka i „Pisz na HAL2”) do folderu projektu i wygeneruj projekt CMake:

```bash
cube --with 1.2.0 mx ide-project generate -p NUCLEO-C562RE.ioc2 --format CMake --destination . \
  --source include-packs-from-local --build-target ".debug_GCC+NUCLEO-C562RE" --force
```

To jest projekt, od którego startował agent w każdym wariancie (w T3 utworzył go sam, poleceniem z [`prompty/T3-cubemx2.md`](prompty/T3-cubemx2.md)). Na nowszych wersjach CubeMX2 wygenerowane pliki mogą się różnić.

### 4. Przebieg agenta

Skopiuj `uprzaz/run.sh` obok folderów wariantów i uruchom polecenie z `prompty/`, na przykład:

```bash
./run.sh a1 HAL2-A1 "Przycisk na PC13 przełącza diodę LD2 w przerwaniu, a co sekundę przez USART2 idzie licznik naciśnięć. Napisz kod i zbuduj projekt (preset debug_GCC_NUCLEO-C562RE). Płytka nie jest podłączona, więc niczego nie wgrywaj. Pisz na HAL2."
```

Dla wariantu B usuń z kopii projektu `.claude/`, `.mcp.json` i `CLAUDE.md`.

### 5. Wynik agenta bez uruchamiania agenta

Żeby zbudować dokładnie kod z testu, nałóż zmiany na świeżo wygenerowany projekt:

- **wariant A:** zrób zmianę konfiguracji z `cubemx2-polecenia.sh` (albo nałóż `NUCLEO-C562RE.ioc2.diff`), wygeneruj projekt ponownie z `--diff overwrite_with_backup`, potem `git apply main.c.diff`,
- **wariant B:** skopiuj `app.c`/`app.h` (jeśli są) i nałóż pozostałe pliki `.diff` przez `git apply`.

Build (preset z wygenerowanego `CMakePresets.json`):

```bash
cmake --preset debug_GCC_NUCLEO-C562RE
cmake --build --preset debug_GCC_NUCLEO-C562RE
```

W wariancie bez VS Code `cmake` nie widzi sam Ninja i GCC z paczek `cube` - trzeba je dopisać do `PATH` (agent w teście robił to sam, za każdym razem).

## Czego tu nie ma i dlaczego

- **Zestaw ST** (`.claude/skills`, reguła `ioc2-guard`, `.mcp.json`, `.cube-ai/`), **sterowniki HAL2/LL, CMSIS i pliki generowane przez CubeMX2** - to oprogramowanie ST na licencjach ST (m.in. SLA0044, SLA0048, BSD-3-Clause). Pobierasz je sam przez `cube`, a projekt odtwarzasz z `.ioc2`.
- **Pełne pliki `main.c`** - plik wygenerowany przez CubeMX2 ma nagłówek ST, więc są tu tylko zmiany agenta jako diff.
- **Surowe logi przebiegów** - zawierają dane środowiska testowego. Liczby z nich są w tabelach wyżej.

## Licencja

Materiały własne z tego repozytorium (README, polecenia, uprząż, pliki napisane przez agenta w całości, zestawienia) - licencja MIT, patrz [LICENSE](LICENSE).

Kod ST i paczki zestawu STM32Cube for Agentic AI nie są tu dołączone i mają własne licencje ST. Pliki `.diff` pokazują zmiany względem plików wygenerowanych przez CubeMX2 i zawierają krótkie fragmenty tych plików jako kontekst - te fragmenty podlegają licencji ST, a nie MIT. Pliki `.ioc2` to konfiguracja projektu zapisana przez CubeMX2.
