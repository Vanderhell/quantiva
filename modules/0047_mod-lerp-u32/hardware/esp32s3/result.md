# Lineárna interpolácia po doprednom modulo oblúku

## Výsledok

**SPECIALIZED — úspešne otestované na ESP32-S3.** Pre začiatok `from`, cieľ `to` a unsigned Q0.32 parameter `t` vypočíta `from + floor((((to-from) mod 2^32) × t)/2^32)` modulo `2^32`. Povolené `t` je od 0 po `2^32` vrátane; tým sú presne určené oba konce oblúka. Nepovolený parameter alebo null výstup vracia chybu bez zápisu.

## Kategória a použitie

Kategória: **kruhová interpolácia / fáza, encoder a modulo počítadlá**.

Vhodné pri interpolácii timer phase, encoder count alebo ring position pozdĺž známeho smeru, keď je potrebná presná celočíselná Q0.32 váha. Vždy ide dopredu od `from` k `to`, aj keď je to dlhší oblúk. Pre najkratší oblúk treba najprv explicitne zvoliť smer; pre obyčajnú lineárnu interpoláciu bez wrapu je vhodnejší jednoduchší lineárny vzorec.

## Zariadenie a zostavenie

- ESP32-S3 revízia v0.2, CPU 240 MHz, USB Serial/JTAG, COM36.
- Arduino ESP32 core 3.3.10, Xtensa GCC 14.2.0, optimalizácia `-Os`.
- Skúšobný sketch: **310 712 B flash** z 1 310 720 B; globálna RAM **22 192 B** z 327 680 B. Zahŕňa runtime, presný referenčný výpočet a testovací harness.
- Nahratie aj kontrola flash hashu prešli.

## Testy na zariadení

- Hranice: `t=0`, polovica a `t=2^32`; párne/nepárne dĺžky oblúka; wrap okolo nuly; maximálna vzdialenosť; neplatné `t=2^32+1`; null výstup; neplatné volanie zachovalo sentinel.
- **Stabilita: 1 000 000** deterministických plnorozsahových trojíc (seed `0x524D0047`), s `from` a `to` v celom uint32 rozsahu a `t` v `[0,2^32]` (každý 97. vstup presne endpoint). Referencia použila rozšírený `uint64_t` súčin a presný high-word offset; skontrolovala aj smerovanú vzdialenosť výsledku. Všetky prípady prešli; checksum `414072134`.
- Záťažový beh vrátane referencie: **161 595 136 cyklov**, približne 0,673 s pri 240 MHz.

## Rýchlosť

25 opakovaní po 10 000 volaniach pri wrapovom vstupe `UINT32_MAX-3 → 4`, `t=0.5`. Pri 240 MHz: priemer **45,22 cyklu na volanie** (približne **0,188 μs**), pozorované minimum 45,12 a maximum 45,27 cyklu. Meranie zahŕňa volaciu slučku a kontrolu výsledku; nepredstavuje worst-case čas pre všetky ciele toolchainu.

Serial výsledok: `RMDEVICE|rm_mod_lerp_u32|PASS|stress=1000000|checksum=414072134|stress_cycles=161595136|batch=10000|min_cycles_x100=4512|mean_cycles_x100=4522|max_cycles_x100=4527|cpu_mhz=240`.

## Záver

Milión testov prešiel na fyzickej doske vrátane invalid vstupu a wrapu. Primitíva poskytuje jasnú smerovanú Q0.32 sémantiku, ale pevný formát a 64-bitové násobenie obmedzujú jej všeobecnú využiteľnosť. Verdikt **SPECIALIZED** zostáva.
