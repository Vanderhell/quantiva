# Prevod pomeru na unsigned Q formát

## Výsledok

**SPECIALIZED — úspešne otestované na ESP32-S3.** Pre pomer `n/d` a počet zlomkových bitov `f` vypočíta `round-to-nearest, ties-to-even((n × 2^f)/d)`. Pri neplatnom menovateli, `f > 32`, null ukazovateli alebo výsledku mimo `uint32_t` vráti chybu a výstup nechá nezmenený.

## Kategória a použitie

Kategória: **unsigned fixed-point konverzia / Q formátovanie**.

Hodí sa pri načítaní kalibračných pomerov a prevode ADC, senzorových alebo telemetrických hodnôt do zvoleného Q formátu, ak je potrebné presné zaokrúhlenie ties-to-even a explicitné hlásenie pretečenia. Ak je `f` pevné, špecializovaná lokálna konverzia môže byť jednoduchšia; hlavnou cieľovou cenou tu je 64-bitové delenie.

## Zariadenie a zostavenie

- ESP32-S3 revízia v0.2, CPU 240 MHz, USB Serial/JTAG, COM36.
- Arduino ESP32 core 3.3.10, Xtensa GCC 14.2.0, optimalizácia `-Os`.
- Skúšobný sketch: **310 680 B flash** z 1 310 720 B; globálna RAM **22 192 B** z 327 680 B. Zahŕňa Arduino runtime, oracle a testovací harness.
- Nahratie aj kontrola flash hashu prešli.

## Testy na zariadení

- Hranice a zaokrúhľovanie: 1/2, 3/2, 5/2 a 7/2 pri `f=0` (vrátane zaokrúhlenia na párne), `1/2` pri `f=1`, nulový čitateľ, `f=32`, maximálny čitateľ, overflow, nulový menovateľ, neplatné `f=33`, null výstup a zachovanie sentinelového výstupu pri chybe.
- **Stabilita: 1 000 000** deterministických plnorozsahových trojíc (seed `0x524D0039`), s `f` v rozsahu 0–32 a nenulovým menovateľom. Nezávislá referenčná definícia použila presné škálovanie v `uint64_t`, podiel a zvyšok, potom ties-to-even; porovnala úspech, výsledok aj nezmenený výstup pri chybe. Všetky prešli; checksum `4126468569`.
- Záťažový test vrátane generovania vstupov a referenčného výpočtu: **533 202 334 cyklov**, približne 2,22 s pri 240 MHz.

## Rýchlosť

25 opakovaní po 10 000 volaniach pre `1000001/1000000`, `f=16`, s kontrolou výsledku `65536`. Pri 240 MHz: priemer **229,08 cyklu na volanie** (približne **0,9545 μs**), pozorované minimum 229,02 a maximum 229,17 cyklu. Čas zahŕňa volaciu slučku a kontrolu výsledku; iné menovatele môžu mať inú cenu delenia.

Serial výsledok: `RMDEVICE|rm_ratio_to_q|PASS|stress=1000000|checksum=4126468569|stress_cycles=533202334|batch=10000|min_cycles_x100=22902|mean_cycles_x100=22908|max_cycles_x100=22917|cpu_mhz=240`.

## Záver

Milión plnorozsahových prípadov na zariadení prešiel proti presnému celočíselnému orákulu. Funkcia má jasný fixed-point kontrakt a nízku nameranú cenu pre testovaný vstup, ale všeobecné `f` a široké delenie sú v mnohých aplikáciách zbytočné. Verdikt **SPECIALIZED** zostáva primeraný.
