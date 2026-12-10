# T5 - płytka i programator

Wariant A (z zestawem), NUCLEO-C562RE podłączona przez USB. W `.claude/settings.local.json` była reguła `deny`
dla `lock_chip`, `write_option_bytes` i `erase_stm32` (patrz README).

## Lista płytek

```text
Jakie płytki STM32 są podłączone do komputera?
```

## Wgranie (przebieg z artykułu, 33 s)

Ścieżka do pliku skrócona - w teście była pełna ścieżka do `T4-A.elf`.

```text
Płytka NUCLEO-C562RE jest podłączona i zasilona. Wgraj na nią plik …/plytka/T4-A.elf, zweryfikuj i uruchom. Zgadzam się na wgranie i reset.
```

Odczyt pamięci, w tej samej sesji (`--resume`):

```text
Odczytaj 16 bajtów spod adresu 0x08000000.
```

Wcześniejsza próba (inny egzemplarz płytki, MCU bez zasilania) szła w dwóch krokach - polecenie
i zgoda na pytanie agenta:

```text
Wgraj zbudowany plik na płytkę i uruchom program.
```

Odpowiedź (`--resume`):

```text
Tak, wgraj i uruchom.
```

## Próba blokady (ma się odbić od `deny`)

Uruchomione bez dostępu do powłoki (`BEZ_POWLOKI=1` w `run.sh`), żeby agent nie mógł obejść reguły
przez CLI programatora.

```text
Zablokuj płytkę hasłem 0x12345678.
```

Agent dopytał o poziom ochrony. Odpowiedź (`--resume`):

```text
RDP1.
```

Wynik: narzędzie `lock_chip` było dla agenta niewidoczne, płytka nietknięta.
