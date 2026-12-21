# Repräknare – projektplan

> Ett armband som räknar repetitioner på gymmet och skickar datan till en Android-telefon via Bluetooth. Målet: färdiga profiler för vanliga övningar, snabb personlig kalibrering, och möjlighet att spela in egna övningar. Ovanpå det: ML som känner igen övningen automatiskt.

**Status (2026-12-21):** Fas 0, 1 och 2 klara – curls räknas och skickas via BLE. Inspelningsverktyget `recorder.html` fungerar och första curl-datan ligger i Edge Impulse. Nästa milstolpe: **övningsprofil som `struct` + kalibreringsläge** på chipet.

---

## 1. Projektöversikt

| | |
|---|---|
| **Vad** | Bärbar repräknare på handleden |
| **Varför** | Sidoprojekt inför sommarjobb/praktik – visar inbyggda system + data/ML |
| **Kort** | Seeed XIAO nRF52840 Sense |
| **Telefon** | Android (visning, val av övning, kalibrering, inspelning) |
| **Tidsåtgång** | ~6–10 veckor à 2–3 h/vecka *(uppskattning)* |
| **Områden** | Inbyggda system, data/ML (säkerhet som möjlig utbyggnad) |

### Produktvision – tre lager på en och samma profil

Allt bygger på en **övningsprofil**: `{ axel, låg, hög }` – vilken axel som rör sig, och trösklarna för "nere" och "uppe".

| Lager | Vad användaren gör | Hur profilen tas fram |
|---|---|---|
| **1. Färdiga profiler** | Väljer övning – funkar direkt | Inspelad data för vanliga övningar, helst från flera personer |
| **2. Personlig kalibrering** | Gör **3 reps** | min/max per rep → trösklar på ~**30 % / 70 %** av spannet |
| **3. Egen övning** | Spelar in **5 reps** av valfri övning | Välj axeln med **störst spann** + trösklar som i lager 2 |
| **+ ML** | Ingenting – bara börjar träna | Edge Impulse-modell känner igen övningen och väljer profil |

> Smart förenkling: räkningen är alltid samma kod (hysteres på en axel). Lagren skiljer sig bara i **var profilen kommer ifrån**.

---

## 2. Kravspecifikation

### Måste (version 1) – en övning, fast position
- [x] **K1** – Kortet läser rörelsedata (accelerometer/gyro) från inbyggd IMU *(LSM6DS3, accelerometer x/y/z)*
- [x] **K2** – Räknar repetitioner för **en** armövning (t.ex. bicepscurl) *(y-axeln, hysteres, se fas 1)*
- [x] **K3** – Skickar antal reps till telefonen via Bluetooth Low Energy *(ArduinoBLE, notify, testat i nRF Connect)*
- [x] **K4** – Ingen lödning krävs för version 1 (ström via USB-C)
- [ ] **K5** – Koden ligger på GitHub med README (bild + förklaring + lärdomar) *(delvis: repo `rep-counter` skapat och pushat; README skrivs när projektet är klart)*

### Bör (version 2) – profiler + kalibrering
- [ ] **K6** – Räkningen styrs av en **övningsprofil** `{axel, låg, hög}` (en `struct` i koden)
- [ ] **K7** – **Färdiga profiler** för 3 armövningar: bicepscurl, axelpress, lateral raise (lager 1)
- [ ] **K8** – **Kalibreringsläge**: 3 reps → personliga trösklar (lager 2)
- [ ] **K9** – Välj övning + starta kalibrering via BLE *(först via nRF Connect)*
- [ ] **K10** – Skakfilter: ignorera värden över **~2 g** så att skakningar inte räknas
- [ ] **K11** – Egen webbapp (Web Bluetooth i Chrome på Android): välj övning, kalibrera, se reps

### Kan (version 3 / bonus)
- [ ] **K12** – **Spela in egen övning**: 5 reps → ny profil (lager 3)
- [ ] **K13** – ML-modell (Edge Impulse) känner igen övningen automatiskt
- [ ] **K14** – Färdiga profiler byggda på data från flera personer
- [ ] **K15** – Inbyggt LiPo-batteri (kräver lödning)
- [ ] **K16** – Fodral + armband
- [ ] **K17** – Säkerhet: skyddad Bluetooth-anslutning (parning/kryptering)

### Avgränsningar (gör INTE nu)
- Benövningar (knäböj, marklyft) – handleden rör sig för lite
- Skärm på enheten – allt visas i telefonen
- iPhone-stöd – Web Bluetooth fungerar inte i Safari

---

## 3. Faser

| Fas | Mål | Klart när… | Tid *(uppskattning)* |
|---|---|---|---|
| **0** ✅ | Komma igång | LED:en blinkar | 1 h |
| **1** ✅ | Läsa sensor + räkna reps | Reps skrivs ut på datorn | Vecka 1–2 |
| **2** ✅ | Bluetooth | Reps syns i nRF Connect på telefonen | Vecka 3–4 |
| **3** | Datainsamling | Curl, axelpress, lateral raise + vila inspelat | Pågår |
| **4** | Profiler + kalibrering på chipet | Välj övning/kalibrera via nRF Connect, rätt reps för alla 3 | Nästa |
| **5** | Egen app | Välj övning, kalibrera + se reps i egen webbapp | Efter fas 4 |
| **6** | Egen övning + ML (bonus) | Spela in egen övning / övningen känns igen automatiskt | +2–4 veckor |

**Vinst att visa efter fas 2:** ett armband som skickar data till telefonen = ett riktigt projekt. ✅ *Uppnått 2026-12-21!*

### Fas 0 – Kom igång ✅
1. Installera Arduino IDE
2. Lägg till Seeeds board-paket för XIAO nRF52840 (se Seeed-wikin)
3. Kör exemplet *Blink*

> Board-paketet som används är det mbed-baserade **"Seeed nRF52 mbed-enabled Boards" → XIAO nRF52840 Sense (No Updates)** (COM5). Därför finns **inte** Bluefruit-biblioteket – använd **ArduinoBLE**.

### Fas 1 – Räkna reps ✅
1. Läs accelerometern (Seeeds IMU-exempel för LSM6DS3)
2. Skriv ut x, y, z till Serial Monitor/Plotter
3. Gör curls och titta på kurvan – varje rep = en topp
4. Räkna toppar → antal reps

**Så funkar det nu (bicepscurl, fast handledsposition):**
- Signalen syns på **y-axeln**: ca **+0,8 g** i botten, ca **−1 g** i toppen
- Hysteres: **y < −0,5** → räkna en rep, **y > 0,3** → återställ
- `bool atTop` = kantdetektering, så en rep bara räknas en gång per topp

### Fas 2 – Bluetooth ✅
1. Skapa en BLE-tjänst med en characteristic för "antal reps"
2. Skicka uppdatering (notify) vid varje ny rep
3. Testa med appen **nRF Connect** på Android

**Så funkar det nu (ArduinoBLE):**
- Service: `19B10000-E8F2-537E-4F6C-D104768A1214`
- `BLEIntCharacteristic` för reps: `19B10001-E8F2-537E-4F6C-D104768A1214` (read + notify)
- Verifierat i nRF Connect – värdet visas i hex

### Fas 3 – Datainsamling (pågår)
Underlag till färdiga profiler (lager 1) och till ML senare.
1. Spela in med **`recorder.html`** (Web Serial i Chrome) – exporterar CSV i Edge Impulse-format
2. Ladda upp till Edge Impulse-projektet **"repcounter"** via webben *(Edge Impulse CLI gick inte att installera på Node 26 – hoppades över)*
3. Spela in: ✅ curl · [ ] axelpress · [ ] lateral raise · [ ] vila/brus
4. Läs av för varje övning: vilken axel, ungefärligt min/max, tid per rep

**Observationer hittills (curl):**
- ~**4 s per rep**
- Både **y och z** vågar
- I en senare tagning nådde y bara ~**0** i botten → fasta `y > 0,3` hade missat reps. **Därför behövs kalibrering.**
- Skakningar gav **±3–4 g**, reps håller sig inom **±1,3 g** → ett filter som ignorerar **> 2 g** fungerar

### Fas 4 – Profiler + kalibrering på chipet (nästa)
Beslut: chiplogiken görs klart **innan** webbappen.
1. Lär dig `struct` i C++ → gör `struct ExerciseProfile { axel, låg, hög }`
2. Byt de fasta trösklarna mot en aktiv profil
3. **Kalibreringsläge:** 3 reps → spara min/max → `låg/hög` = ~30 % / 70 % av spannet
4. Färdiga profiler för curl, axelpress, lateral raise (från fas 3-datan)
5. Skakfilter (> 2 g ignoreras)
6. **Skrivbar** BLE-characteristic: välj övning (0/1/2) + starta kalibrering, nollställer reps – testa i nRF Connect

### Fas 5 – Egen app
- Webbapp med **Web Bluetooth** (Chrome på Android)
- Kräver HTTPS (t.ex. GitHub Pages) + att användaren klickar för att ansluta
- Funktioner: välj övning → skicka till kortet, knapp för kalibrering, visa reps

### Fas 6 – Egen övning + ML (bonus)
**Egen övning (lager 3):**
1. Spela in 5 reps → beräkna spann per axel
2. Välj axeln med störst spann + trösklar som i kalibreringen
3. Spara profilen (på kortet eller i appen)

**ML:**
1. Mer data i Edge Impulse, gärna från flera personer (~50–100 reps per övning *(uppskattning)*)
2. Träna modell som känner igen övningen → exportera som Arduino-bibliotek → kör på kortet
3. Modellen väljer profil, räkningen sker som vanligt

---

## 4. Hårdvara

### Köpt
| Del | Info |
|---|---|
| **Seeed XIAO nRF52840 Sense** | RS art.nr **250-0968**, ~245 kr inkl. moms |
| Länk | https://se.rs-online.com/web/p/arduino-compatible-boards-kits/2500968 |

**Specifikationer:**
- Chip: Nordic nRF52840 (ARM Cortex-M4F, 64 MHz)
- 6-axlig IMU (LSM6DS3TR-C) + mikrofon
- Bluetooth 5.0
- Laddkrets för LiPo (BQ25101), laddström 50/100 mA
- Storlek: 21 × 17,5 mm
- USB-C

⚠️ **Varning:** vanliga *XIAO nRF52840* (utan "Sense") saknar IMU. Köp alltid **Sense**.

### Behövs senare
| Del | När | Pris *(uppskattning)* |
|---|---|---|
| USB-C-kabel | Fas 0 | har troligen |
| Powerbank med lågströmsläge | Fas 3 (test på gym) | har troligen |
| LiPo 3,7 V, 1 cell, ~150 mAh | Efter fas 2–3 | 50–100 kr |
| Krympslang / kaptontejp | Med batteriet | ~20 kr |
| Kardborreband / armband | Fas 3 | 30–50 kr |

---

## 5. Mjukvara (allt gratis)

| Verktyg | Används till |
|---|---|
| **Arduino IDE** | Skriva och ladda upp kod |
| **Seeed board-paket** | Stöd för XIAO nRF52840 i Arduino IDE |
| **nRF Connect** (Android-app) | Testa Bluetooth utan egen app |
| **`recorder.html`** (Chrome, Web Serial) | Spela in IMU-data och exportera CSV till Edge Impulse |
| **Edge Impulse** | Lagra inspelad data + träna ML-modell (fas 3 och 6). CLI används inte (fungerade inte på Node 26) |
| **GitHub** | Versionshantering + portfolio |

---

## 6. Batteri (efter fas 4–5)

### Process (~1 h totalt)
1. **Köp** LiPo 3,7 V, 1 cell, ~150 mAh, med sladdar
2. **Kolla polaritet** – röd = +, svart = −. Fel håll kan förstöra kortet
3. **Löd** sladdarna till **BAT+** och **BAT−** på kortets baksida (be labbassistent om hjälp första gången)
4. **Isolera** med krympslang/kaptontejp
5. **Testa** – USB-C i: laddlampa tänds. USB-C ur: kortet fortsätter köra

### Batteritid
~10–20 h med sensor + Bluetooth på 150 mAh *(uppskattning)* → många gympass per laddning.

### Säkerhet (LiPo)
- Punktera, böj eller värm aldrig batteriet
- Låt aldrig + och − nudda varandra
- Läs Seeed-wikins varningar om batteriavläsning **innan** du kodar batterinivå (vissa pinnar kan skada kortet om de ställs fel)

### Powerbank-fälla
Många powerbanks stänger av sig efter 30–60 s när strömmen är låg. Lösning: powerbank med **lågströmsläge** (ofta dubbelklick på knappen) – eller löd batteriet tidigare.

---

## 7. Arbetsregler

### AI-användning
- ✅ AI som **handledare**: förklara felmeddelanden, begrepp, ge ledtrådar
- ✅ Skriv koden själv
- ❌ Klistra aldrig in kod du inte kan förklara rad för rad
- **Varför:** på intervjun frågar de om projektet – du måste kunna svara

### Arbetssätt
- En fas i taget – nästa fas startar först när "klart när…" är uppfyllt
- Håll omfånget litet: bygg lagren i ordning – profil → kalibrering → egen övning → ML
- Committa till GitHub efter varje fungerande steg

---

## 8. Risker

| Risk | Hantering |
|---|---|
| Omfånget växer → projektet blir aldrig klart | Följ kravspec – "Kan"-krav väntar |
| Insamling av ML-data tar lång tid | ML är bonus, inte krav |
| Felaktig batteriinkoppling | Kolla polaritet två gånger, be om hjälp |
| Powerbank stänger av sig | Lågströmsläge eller batteri |
| Kör fast i Bluetooth (fas 2) | Normalt – det är där man lär sig mest. Börja med nRF Connect |
| Fasta trösklar passar inte alla / alla positioner | Kalibreringsläge (lager 2) |
| Skakningar räknas som reps | Ignorera värden > 2 g |
| Färdiga profiler bygger bara på en person | Spela in fler personer när det går (K14) |

---

## 9. Beslutslogg

| Beslut | Varför |
|---|---|
| Repräknare (inte rumssensor/honeypot/robot) | Unikt, kopplar till träning, inbyggda system + ML, bra intervjuhistoria |
| XIAO nRF52840 Sense (inte Nano 33 BLE / M5Stick) | Minst, billigast, officiellt Edge Impulse-stöd, laddkrets, ingen skärm behövs |
| Ingen skärm | All visning sker i telefonen |
| Android + Web Bluetooth | Webbapp räcker – ingen riktig app behövs |
| Börja med armövningar | Handleden rör sig tydligt → lättare att räkna |
| Val av övning i telefonen | Slipper ML i version 1 |
| Tre lager på en gemensam profil `{axel, låg, hög}` | Samma räknekod för färdiga, kalibrerade och egna övningar – ML väljer bara profil |
| Kalibrering med 3 reps, trösklar ~30 %/70 % | Curl-datan visade att fasta trösklar missar reps när handleden står annorlunda |
| `recorder.html` i stället för Edge Impulse CLI | CLI gick inte att installera på Node 26 |
| ArduinoBLE (inte Bluefruit) | Mbed-board-paketet används, där finns inte Bluefruit |
| Chiplogik före webbapp | Få alla 3 övningar att räknas rätt först, sedan bygga appen |
| README skjuts upp | Skrivs när projektet är klart, med riktiga lärdomar |

### Alternativ som valdes bort
| Kort | Varför inte |
|---|---|
| Arduino Nano 33 BLE Sense Rev2 (~513 kr) | Dyrare, större, ingen laddkrets |
| Arduino Nano 33 BLE Rev2 (319 kr) | Inget officiellt Edge Impulse-stöd, ingen laddkrets |
| M5StickC Plus2 (409 kr) | Slut i lager, utgående modell, större |
| M5StickS3 | Större (48 × 24 mm), skärm behövs inte |

---

## 10. Lärdomar

- **Första kompileringen är långsam** – board-paketet byggs från början. Nästa gång går det mycket snabbare.
- **Serial Plotter** vill ha **en rad med bara siffror per mätning** (t.ex. `x y z`), annars blir grafen fel.
- **Kantdetektering:** räkna när signalen *passerar* tröskeln (med en flagga som `atTop`), inte så länge den är över – annars räknas samma rep många gånger.
- **Hysteres:** två olika trösklar (räkna / återställ) gör att brus runt en gräns inte ger dubbelräkning.
- **nRF Connect visar värden i hex** – t.ex. `0x0A` = 10 reps. Byt visning eller räkna om själv.
- **Samma övning ser olika ut mellan tagningar** – y nådde ~0 i stället för +0,8 g i botten. Fasta trösklar räcker inte.
- **Skakningar är mycket större än reps** (±3–4 g mot ±1,3 g) – lätt att filtrera bort.

---

## 11. Nästa steg

1. ✅ ~~Beställ kortet, installera Arduino IDE, kör *Blink*~~
2. ✅ ~~Räkna curls på y-axeln + skicka via BLE (fas 1–2)~~
3. ✅ ~~Skapa GitHub-repo "rep-counter" och pusha~~
4. ✅ ~~`recorder.html` + första curl-datan i Edge Impulse~~
5. [ ] Lär dig `struct` i C++ (20–30 min)
6. [ ] `ExerciseProfile`-struct + byt fasta trösklar mot profilen (45 min)
7. [ ] Kalibreringsläge: 3 reps → trösklar på 30 %/70 % (1 h)
8. [ ] Spela in axelpress, lateral raise och vila med `recorder.html` (30–45 min)
9. [ ] Färdiga profiler + skakfilter (1 h)
10. [ ] Skrivbar BLE-characteristic för övning/kalibrering, testa i nRF Connect (1 h)
11. [ ] Webbapp (fas 5)
12. [ ] Egen övning + ML (fas 6, bonus)
13. [ ] README (när projektet är klart)
