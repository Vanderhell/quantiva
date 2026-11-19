# Nearest-even quantizácia plnorozsahovej unsigned hodnoty

## Výsledok

**SPECIALIZED — úspešne otestované na ESP32-S3.** Zaokrúhli ľubovoľnú `uint32_t` hodnotu na najbližší násobok kladného unsigned kroku. Remíza volí párny kvocient. Ak zaokrúhlený násobok prekročí `UINT32_MAX`, funkcia vráti chybu bez zmeny výstupu; nesaturuje ani nepreteká.

## Kategória a použitie

Kategória: **unsigned kvantovanie / čítače, ADC a timer tick mriežky**.

Hodí sa pre full-width encoder counts, unsigned ADC data alebo monotónne timer ticks, keď upper half hodnoty nemožno reprezentovať signed API a treba najbližší násobok. Pre hodnoty do `INT32_MAX` signed `rm_round_to_multiple_i32` poskytuje rovnakú policy. Pri kroku mocniny dvoch možno použiť jednoduchší shift/mask; pri jedinom volaní môže byť lokálny widened výraz vhodnejší.

## Zariadenie a zostavenie

- ESP32-S3 revízia v0.2, CPU 240 MHz, USB Serial/JTAG, COM36.
- Arduino ESP32 core 3.3.10, Xtensa GCC 14.2.0, optimalizácia `-Os`.
- Skúšobný sketch: **310 216 B flash** z 1 310 720 B; globálna RAM **22 192 B** z 327 680 B. Zahŕňa runtime, 64-bitový orákul a harness.
- Nahratie aj kontrola flash hashu prešli.

## Testy na zariadení

- Hranice: kladné nearest-even remízy, `UINT32_MAX` s krokom 3 (presný násobok), horná reprezentovateľná mriežka, overflow pri `UINT32_MAX` s krokom 2, krok nula a null output.
- **Stabilita: 1 000 000** deterministických full-width unsigned hodnota/krok dvojíc (seed `0x524D0067`), vrátane kroku 0. Nezávislý oracle použil rozšírený 64-bitový podiel, zvyšok, ties-to-even a násobok; pri úspechu sa testovala aj idempotencia. Všetky prešli; checksum `1544863934`.
- Záťažový beh: **181 490 623 cyklov**, približne 0,756 s pri 240 MHz.

## Rýchlosť

25 opakovaní po 10 000 volaniach pre `UINT32_MAX` a krok 3, ktoré vracajú presne `UINT32_MAX`. Pri 240 MHz: priemer **80,40 cyklu na volanie** (približne **0,335 μs**), pozorované minimum 80,34 a maximum 80,46 cyklu. Meranie zahŕňa slučku a kontrolu.

Serial výsledok: `RMDEVICE|rm_quantize_unsigned_u32|PASS|stress=1000000|checksum=1544863934|stress_cycles=181490623|batch=10000|min_cycles_x100=8034|mean_cycles_x100=8040|max_cycles_x100=8046|cpu_mhz=240`.

## Záver

Milión full-width unsigned dvojíc prešiel na doske proti presnej widened referencii. Táto primitíva rozširuje nearest-step službu za signed rozsah a má explicitné zlyhanie pri prekročení unsigned hranice. Ponechávam **SPECIALIZED**; úzky krok mocniny dvoch je lepšie obslúžiť špecializovaným shiftom.
