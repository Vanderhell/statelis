# Bezpečný floor priemer dvoch unsigned hodnôt

## Výsledok

**SPECIALIZED — úspešne otestované na ESP32-S3.** Vráti `floor((a+b)/2)` pre ľubovoľné `uint32_t` hodnoty bez pretečenia súčtu a bez potreby 64-bitového medzisúčtu. Pri nepárnom súčte zaokrúhli nadol. Napriek backlog názvu `mod` nejde o kruhový priemer.

## Kategória a použitie

Kategória: **unsigned štatistika / spracovanie senzorov**.

Hodí sa na floor priemer dvoch ADC čítaní, počítadiel alebo unsigned vzoriek, keď je 32-bitový typ pevný a široký súčet sa nechce použiť. Nepoužívať pre kruhovú fázu alebo uhol; tam treba špecifickú najkratšiu oblúkovú sémantiku. Ak je 64-bitová aritmetika dostupná a čitateľnosť dôležitejšia, `((uint64_t)a+b)/2` je priamočiare alternatívne vyjadrenie.

## Zariadenie a zostavenie

- ESP32-S3 revízia v0.2, CPU 240 MHz, USB Serial/JTAG, COM36.
- Arduino ESP32 core 3.3.10, Xtensa GCC 14.2.0, optimalizácia `-Os`.
- Skúšobný sketch: **310 156 B flash** z 1 310 720 B; globálna RAM **22 192 B** z 327 680 B. Zahŕňa runtime a testovací harness.
- Nahratie aj kontrola flash hashu prešli.

## Testy na zariadení

- Hranice: oba vstupy nula, susedné párne/nepárne súčty, `0` s `UINT32_MAX`, dvojica maximálnych hodnôt, opačné krajné hodnoty a argumenty v opačnom poradí.
- **Stabilita: 1 000 000** deterministických plnorozsahových dvojíc (seed `0x524D0046`). Nezávislá referenčná funkcia sčíta v `uint64_t` a delí dvoma. Každý prípad overil zhodu, symetriu a to, že výsledok zostáva medzi vstupmi. Všetky prešli; checksum `2968857449`.
- Záťažový beh vrátane referencie a vlastností: **112 563 730 cyklov**, približne 0,469 s pri 240 MHz.

## Rýchlosť

25 opakovaní po 10 000 volaniach pre `(0x80000000, UINT32_MAX)`. Pri 240 MHz: priemer **33,16 cyklu na volanie** (približne **0,138 μs**), pozorované minimum 33,11 a maximum 33,22 cyklu. Meranie zahŕňa volaciu slučku a kontrolu.

Serial výsledok: `RMDEVICE|rm_mod_average_u32|PASS|stress=1000000|checksum=2968857449|stress_cycles=112563730|batch=10000|min_cycles_x100=3311|mean_cycles_x100=3316|max_cycles_x100=3322|cpu_mhz=240`.

## Záver

Milión plnorozsahových dvojíc prešiel na doske; overflowové krajné prípady boli pokryté osobitne. Bitová identita je lacná a užitočná v úzkom embedded unsigned dátovom toku. Zachovávam **SPECIALIZED** a zdôrazňujem, že funkcia nie je circular average.
