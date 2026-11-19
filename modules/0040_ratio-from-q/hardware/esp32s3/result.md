# Q formátu na presný redukovaný zlomok

## Výsledok

**SPECIALIZED — úspešne otestované na ESP32-S3.** Pre unsigned Q hodnotu `q` a `f` zlomkových bitov vytvorí presný zlomok `q/2^f` v skrátenom tvare. Nula sa zapisuje ako `0/1`; menovateľ má 64 bitov, takže aj nepárny Q32 čitateľ má presný menovateľ `2^32`.

## Kategória a použitie

Kategória: **fixed-point / presná reprezentácia a výmena pomeru**.

Užitočné pri ukladaní alebo prenose kalibračných, senzorových či riadiacich hodnôt, keď ďalšia vrstva očakáva presný zlomok. Ak konzument už prijíma Q formát alebo mu stačí neskrátený pár `q/2^f`, táto funkcia nie je potrebná. Rozsah zostáva iba unsigned.

## Zariadenie a zostavenie

- ESP32-S3 revízia v0.2, CPU 240 MHz, USB Serial/JTAG, COM36.
- Arduino ESP32 core 3.3.10, Xtensa GCC 14.2.0, optimalizácia `-Os`.
- Skúšobný sketch: **310 468 B flash** z 1 310 720 B; globálna RAM **22 192 B** z 327 680 B. Zahŕňa runtime, referenčný GCD a testovací harness.
- Nahratie aj kontrola flash hashu prešli.

## Testy na zariadení

- Hranice: `0`, `7/2^3`, `12/2^3`, maximálny uint32 čitateľ pri `f=32` (menovateľ `4294967296`), `f=0`, najhorší počet odstraňovaných dvojkových faktorov, neplatné `f=33`, null a aliasované výstupy s kontrolou nezmenených sentinelov.
- **Stabilita: 1 000 000** deterministických plnorozsahových párov `(q,f)` (seed `0x524D0040`), `q` v celom `uint32_t` rozsahu a `f` 0–32. Nezávislý oracle použil všeobecný 64-bitový euklidovský GCD na presnom menovateli `2^f`, potom porovnal obe redukované hodnoty. Všetky prešli; checksum `3758884341`.
- Záťažový beh vrátane generovania vstupov a referencie: **2 151 542 873 cyklov**, približne 8,96 s pri 240 MHz.

## Rýchlosť

25 opakovaní po 10 000 volaniach pre `q=0x80000000`, `f=32`; tento vstup odstraňuje 31 spoločných faktorov dvoch. Pri 240 MHz: priemer **278,42 cyklu na volanie** (približne **1,160 μs**), pozorované minimum 278,36 a maximum 278,46 cyklu. Čas zahŕňa volaciu slučku a kontrolu výsledku; ide o vstup s dlhým redukčným priechodom.

Serial výsledok: `RMDEVICE|rm_ratio_from_q|PASS|stress=1000000|checksum=3758884341|stress_cycles=2151542873|batch=10000|min_cycles_x100=27836|mean_cycles_x100=27842|max_cycles_x100=27846|cpu_mhz=240`.

## Záver

Milión hodnôt na doske prešiel proti všeobecnému GCD orákulu. Implementácia odstraňuje iba mocniny dvoch a nemá všeobecné delenie, ale účelom je úzka konverzia medzi reprezentáciami. **SPECIALIZED** je vhodný verdikt.
