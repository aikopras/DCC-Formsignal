[🇬🇧 English](README.md) | [🇩🇪 Deutsch](README.de.md) | [🇳🇱 Nederlands](README.nl.md)

# DCC Armsein-decoder

<img src="Firmware/V2.0/extras/figures/Signal-Hp0-Hp1.jpg" align="right" width="220" hspace="30" alt="Armsein in Hp0 en in Hp1">

DCC Armsein-decoder voor printen met een ATtiny1616-processor. De seinarmen worden bewogen door (AliExpress) mini-stappenmotoren, aangestuurd via A4988-stappendrivers.

De bewegingen van de seinarmen zijn gebaseerd op video-opnamen van echte armseinen (zie deze [discussie op het Stummiforum](https://www.stummiforum.de/t245818f35-Wie-bewegen-sich-die-Fluegel-eines-Formsignals-wirklich.html#msg2969019), in het Duits). De bewegingsprofielen beschrijven de positie van de seinarm als functie van de tijd, inclusief de overschrijding aan het einde van de beweging en het daaropvolgende terugveren tegen de mechanische aanslag. Gekozen kan worden tussen drie paren bewegingsprofielen: één voor een lokale motor, één voor een sein dat op afstand vanuit een seinhuis via een steldraad wordt bediend, en één voor dezelfde opstelling waarbij de seinhuiswachter tijdens de beweging zijn greep moet verleggen. Welk paar wordt gebruikt, wordt bepaald door een CV en kan eenvoudig worden ingesteld (zie hieronder).

## Basisbediening

De decoder luistert naar één accesory decoderadres en ondersteunt vier uitgangen:

| Uitgang | Functie                                                                  |
| ------- | ------------------------------------------------------------------------ |
| 1       | De bovenste seinarm                                                      |
| 2       | Beide seinarmen                                                          |
| 3       | De seinlamp, aan of uit                                                  |
| 4       | Referentie: beide seinarmen worden tegen hun mechanische aanslag bewogen |

Uitgangen 1 en 2 bepalen samen welk seinbeeld wordt getoond:

| Seinbeeld | Uitgang 1 | Uitgang 2 |
| --------- | --------- | --------- |
| Hp0       | 0         | 0         |
| Hp1       | 1         | 0         |
| Hp2       | 0 of 1    | 1         |

Een centrale kan een seinbeeld als één of twee opdrachten versturen; de volgorde waarin deze opdrachten binnenkomen is niet van belang. De seinarmen beginnen 500 ms na ontvangst van de laatste opdracht te bewegen. Als er op dat moment nog een beweging bezig is, wacht de decoder totdat deze is voltooid.

Echte armseinen bewegen altijd tussen Hp0 en Hp1 of Hp2; rechtstreekse bewegingen tussen Hp1 en Hp2 komen niet voor. Als de decoder toch de opdracht krijgt om rechtstreeks van Hp1 naar Hp2 te bewegen, wordt de beweging uitgevoerd als twee bewegingen, via Hp0.

Het seinbeeld dat het sein toont, wordt opgeslagen in het EEPROM, in een circulaire buffer om slijtage te beperken.

Een stappenmotor heeft geen positiesensor: de decoder weet hoeveel stappen hij heeft aangestuurd, maar niet wat de werkelijke positie van de seinarmen is. Er kunnen stappen verloren gaan als een seinarm wordt geblokkeerd of met de hand wordt bewogen. Ook gaat de positie verloren als de voedingsspanning wegvalt tijdens een beweging.

Kleine positieafwijkingen worden automatisch gecorrigeerd doordat iedere beweging naar Hp0 eindigt met een aantal extra stappen (ingesteld met CV38) tegen de mechanische aanslag. Grotere afwijkingen kunnen worden gecorrigeerd met de Home-functie (uitgang 4): beide seinarmen worden over de volledige slag (plus de extra stappen) omlaag bewogen totdat ze de mechanische aanslag bereiken. Het sein staat daarna in de Hp0-positie.

## Het decoderadres instellen

Het accesoryadres waarop de decoder reageert, kan worden ingesteld met de drukknop op de print. De onboard-led brandt zolang de knop is ingedrukt. Na het loslaten knippert de led snel, en gebruikt de decoder het eerste accesoryadres dat hij ontvangt als zijn eigen adres. De led gaat uit zodra het adres is opgeslagen.

Zolang er nog geen adres is ingesteld, knippert de onboard-led langzaam: een halve seconde aan, een halve seconde uit.

Als de knop 5 seconden wordt ingedrukt, worden alle CV's teruggezet naar hun beginwaarden en wordt het decoderadres gewist. Het opgeslagen seinbeeld blijft behouden.

## Configuratie

De snelheid van de beweging van de seinarmen, de Hp2-positie van de seinarmen, het scenario en de helderheid van de lamp kunnen op drie manieren worden ingesteld:
- Met het programma [Programmer Formsignal-POM](Programmer/V1.0/README.nl.md), voor macOS, Windows en Linux. Dit programma helpt ook bij het inbouwen van een sein: het stelt het decoderadres in, en zet de motor in de positie waarin de draad moet worden vastgezet. Het vereist een Lenz LAN/USB-interface (23151).
- Met een handregelaar, zoals de multiMOUSE of LH100.
- Via Configuration Variables (CV's).

<details>
<summary><strong>Configuratie met een handregelaar</strong></summary>

<br>

De configuratiemodus wordt geactiveerd door locadres 7000 + het decoderadres te selecteren en binnen drie seconden vijf keer op F9 te drukken (3 × aan, 2 × uit). De onboard-led brandt zolang de decoder zich in de configuratiemodus bevindt. Door F9 uit te schakelen wordt de configuratiemodus verlaten.

In de configuratiemodus bepaalt elk van de functies F1..F6 wat wordt ingesteld:

| Functie | Instelling                                         |
| ------- | -------------------------------------------------- |
| F1      | De snelheid van de beweging                        |
| F2      | De seinarmen tegen hun mechanische aanslag bewegen |
| F3      | De Hp2-positie, dus de slag                        |
| F4      | Het scenario                                       |
| F5      | De helderheid van de lamp bij Hp0 (rood)           |
| F6      | De helderheid van de lamp bij Hp1 en Hp2 (groen)   |
| F0      | De instelling van de actieve functie opslaan       |

Van de functies F1..F6 is altijd slechts één actief: de eerste die wordt ingeschakeld. Als een tweede functie wordt ingeschakeld terwijl de eerste nog actief is, neemt deze het over zodra de eerste wordt uitgeschakeld. In iedere toestand wordt de snelheid van de loc gebruikt om de waarde in te stellen.

De snelheidsinstelling moet eerst weer op nul worden gezet voordat deze effect heeft. Dit geldt ook wanneer een functie actief wordt en nadat F0 is gebruikt om de huidige waarde op te slaan.

<p align="center">
  <img src="Firmware/V2.0/extras/StateMachine.png" alt="Configuratietoestanden" width="600">
</p>

**F2 - tegen de mechanische aanslag.** Beide seinarmen worden tegen hun mechanische aanslagen bewogen en blijven daar staan. Dit is de positie waarin de draad van iedere seinarm moet worden vastgeklemd en is daarom de eerste stap bij het monteren van een sein. Hoe hoger de ingestelde locsnelheid, hoe sneller de seinarmen bewegen. Er wordt niets opgeslagen: de positie van de aanslag wordt bepaald door de mechanische constructie en niet door een decoderinstelling.

**F3 - de Hp2-positie.** De seinarmen worden in de tegenovergestelde richting bewogen en blijven daar staan. Met de locsnelheid in een voorwaartse richting bewegen beide seinarmen iets verder omhoog; met de loc in de achterwaartse richting bewegen ze iets omlaag. Hoe hoger de locsnelheid, hoe sneller de seinarmen bewegen. Beide seinarmen worden gelijktijdig ingesteld. Het ingestelde aantal stappen bepaalt de maximale beweging van beide seinarmen. De juiste instelling is bereikt wanneer beide seinarmen parallel staan, onder een hoek van ongeveer 45 graden.


**F4 - het scenario.** De locsnelheid selecteert een van de drie hieronder beschreven scenario's. Stel de locsnelheid in op 1, 2 of 3 om respectievelijk scenario 1, 2 of 3 te selecteren. Het sein beweegt voortdurend tussen Hp0 en Hp2, zodat de beweging kan worden bekeken.

**F1 - de snelheid van de beweging.** Het sein beweegt voortdurend tussen Hp0 en Hp2. De locsnelheid stelt de bewegingssnelheid niet rechtstreeks in, maar het verschil ten opzichte van de opgeslagen snelheid: bij nul beweegt het sein met de opgeslagen snelheid; hoe verder de locsnelheid van nul wordt ingesteld, hoe groter het verschil. Vooruit maakt de beweging sneller, achteruit maakt deze langzamer. Een wijziging treedt in werking bij de volgende beweging, niet bij de huidige.

**F5 en F6 - de helderheid van de lamp.** F5 stelt de helderheid in voor Hp0 (rood), F6 voor Hp1 en Hp2 (groen); bij F6 gaat het sein daarom naar Hp1. Elk van de 28 rijstanden geeft een vaste helderheid: 1 is het donkerst, 28 het helderst. De rijrichting heeft geen betekenis, en bij rijstand 0 verandert de helderheid niet. Druk op F0 om op te slaan terwijl de rijstand nog is ingesteld: de helderheid die je ziet, wordt opgeslagen. De lamp brandt tijdens het instellen, ongeacht de positie van uitgang 3.

**F0 - opslaan.** Het opslaan vindt plaats wanneer F0 wordt geactiveerd; de huidige instelling wordt opgeslagen in de bijbehorende CV. Het sein beweegt niet zolang F0 actief blijft. Zonder F0 zijn wijzigingen tijdelijk: bij het uitschakelen van een functie wordt de eerder opgeslagen waarde hersteld.

</details>

<details>
<summary><strong>Configuration Variables</strong></summary>

<br>

CV 1..32 zijn de algemene CV's van de AP_DCC_Decoder_Core-bibliotheek. De onderstaande CV's zijn specifiek voor deze decoder en kunnen via Service Mode worden gelezen en geschreven. Via PoM kunnen ze alleen worden geschreven, omdat de decoder geen RS-Bus-terugmelding heeft.

| CV | Naam           | Standaard | Bereik  | Betekenis                                                              |
| -- | -------------- | --------- | ------- | ---------------------------------------------------------------------- |
| 33 | TotalStepsLow  | 188       | -       | Het aantal stappen voor de beweging, low byte                                      |
| 34 | TotalStepsHigh | 2         | -       | Aantal stappen, high byte                                                     |
| 35 | Speed          | 100       | 40..250 | Snelheid  x 100; 100 is de snelheid van de opgenomen armseinen |
| 36 | Scenario       | 2         | 1..3    | Zie de scenario's hieronder                                            |
| 37 | InvertDir      | 0         | 0/1     | 1 = de accesory commando's worden geïnverteerd            |
| 38 | ExtraSteps     | 10        | 0..255  | Stappen tegen de mechanische aanslag, ter compensatie van stapverlies  |
| 39 | PowerWhenIdle  | 0         | 0/1     | 0 = de A4988's worden tussen bewegingen gedisabled                  |
| 40 | PowerOnBefore  | 0         | 0..210  | In ms, de A4988's worden vóór de eerste stap ingeschakeld              |
| 41 | PowerOffAfter  | 0         | 0..210  | In ms, de A4988's blijven na de laatste stap ingeschakeld              |
| 42 | StepDelay      | 10        | 0..255  | In stappen van 100 µs, de minimale tijd tussen twee stappen            |
| 43 | LampMaxHp0     | 128       | 1..255  | De helderheid van de lamp / LED als het sein Hp0 toont (rood)          |
| 44 | LampMaxHp1     | 128       | 1..255  | De helderheid van de lamp / LED als het sein Hp1 of Hp2 toont (groen)  |

**TotalSteps** wordt opgeslagen in twee CV's en berekend als CV34 × 256 + CV33. De waarde is beperkt tot een bereik van 200 tot 800 stappen. De standaardwaarde van 700 komt overeen met een slag van 3,5 mm voor een Viessmann-armsein dat wordt aangedreven door een microstepper met 200 stappen/mm.

**Speed** wordt uitgedrukt als percentage van de gemeten referentiesnelheid: 200 betekent tweemaal zo snel als de gemeten referentiesnelheid, terwijl 50 de helft van de snelheid betekent. De maximale snelheid wordt begrensd door StepDelay en niet door deze CV.

**PowerWhenIdle** bepaalt of de stappenmotordrivers tussen bewegingen in- of uitgeschakeld zijn. Omdat microsteppers hun positie behouden wanneer ze stilstaan, is de standaardinstelling disabled (0).

**StepDelay** is een eigenschap van de stappenmotor. Als een deel van een bewegingsprofiel een hogere stapsnelheid vereist dan de motor aankan, wordt dat deel overeenkomstig begrensd en duurt de beweging iets langer dan door het bewegingsprofiel voorgeschreven.

</details>

## Scenario's

Mechanische armseinen kunnen op verschillende manieren worden bediend. Er kan een motor rechtstreeks aan een seinpaal worden gemonteerd, wat resulteert in een vloeiende beweging van Hp0 naar Hp1/Hp2. Het sein kan ook op afstand vanuit een seinhuis door een seinhuiswachter via draad worden bediend. In dat geval is vaak een korte terugvering zichtbaar wanneer de seinarm de mechanische aanslag bereikt. Een variant hierop is dat de seinhuiswachter tijdens de beweging zijn greep op de hendel moet verleggen, wat een korte pauze veroorzaakt.

| CV36 | Scenario                                                 | Beweging                                                                                       |
| ---- | -------------------------------------------------------- | ---------------------------------------------------------------------------------------------- |
| 1    | Een lokale motor                                         | Een vloeiende beweging in beide richtingen                                                     |
| 2    | Via draad bediend vanuit een op afstand gelegen seinhuis | De seinarm veert terug en stuitert tegen de aanslag                                            |
| 3    | Als 2, met verleggen van de greep                        | Een korte pauze tijdens het omhoog bewegen, waarbij de seinhuiswachter zijn greep op de hendel verlegt |

![Bewegingsprofielen](Firmware/V2.0/extras/figures/formsignal-curves.png)

## Versies

| Onderdeel | Versie | Opmerkingen |
|---|---|---|
| [Firmware](Firmware/V2.0) | V2.0 | CV7 = 20 |
| [Programmer Formsignal-POM](Programmer/V1.0/README.nl.md) | V1.0 | Gebruikt de CV-nummers van firmware V2.0 |
| [Print](https://github.com/aikopras/DCC-Hardware/tree/main/DCC-Formsignal) | V1.1 | V1.0-printen gebruiken dezelfde firmware |

## Software

De sketch zelf staat in de map [Firmware/V2.0/DCC-Formsignal](Firmware/V2.0/DCC-Formsignal). Deze is geschreven voor de Arduino IDE met de
[megaTinyCore](https://github.com/SpenceKonde/megaTinyCore)-boarddefinities en vereist de
[AP_DCC_Decoder_Core](https://github.com/aikopras/AP_DCC_Decoder_Core)-bibliotheek. RS-Bus-feedback wordt niet gebruikt.

| Instelling        | Waarde                                              |
| ----------------- | --------------------------------------------------- |
| Board             | megaTinyCore - ATtiny3216/1616/1606/816/806/416/406 |
| Chip              | ATtiny1616                                          |
| Klok              | Default (20 MHz, intern)                            |
| millis()/micros() | Default (TCD0)                                      |
| Programmer        | Seriële UPDI                                        |

##### RS-Bus-bibliotheek

Deze decoder heeft timer TCB1 nodig voor het genereren van de stappen. De RS-Bus-bibliotheek, die automatisch wordt opgenomen door de core-bibliotheek waarvan deze decoder afhankelijk is, *claimt* de TCB1-interruptvector bij gebruik met een ATtiny1616, hoewel de decoder de RS-Bus-pinnen expliciet als undefined configureert en daarmee de bibliotheek instrueert om timer TCB1 zelf niet te *gebruiken*.

Om de RS-Bus-bibliotheek ook zijn *claim* op de TCB1-interruptvector te laten vrijgeven, moet de regel `#define RSBUS_USES_SW` in het bestand `RSbusVariants.h` in de map van de RS-Bus-bibliotheek worden geactiveerd. Zonder deze wijziging stopt het compileren met een foutmelding.

##### UPDI

De software kan via UPDI worden geprogrammeerd. De print is ontworpen voor een 3-pins pogo-connector, die het UPDI-signaal, GND en 5 V beschikbaar maakt (zodat programmeren zonder externe voeding mogelijk is). Zie voor het programmeren via UPDI de
[instructies op de megaTinyCore-website](https://github.com/SpenceKonde/megaTinyCore/blob/master/megaavr/extras/Ref_UPDI.md).

![UPDI Pogo Pin](Firmware/V2.0/extras/figures/UPDI-Programmer.png)

## Hardware

De software draait op de [DCC-Armseindecoderprint](https://github.com/aikopras/DCC-Hardware/tree/main/DCC-Formsignal) (V1.0 en V1.1), die is voorzien van een ATtiny1616-processor. De print bevat een A4988-stappendriver voor de bovenste seinarm. Daarnaast zijn STEP2-, DIR2- en ENABLE2-soldeerpads aanwezig voor het aansluiten van een tweede, externe A4988-module, waarmee optioneel de onderste seinarm kan worden aangedreven.

![PCB - beide zijden](https://raw.githubusercontent.com/aikopras/DCC-Hardware/main/DCC-Formsignal/V1.1/docs/PCB-ready.jpg)

De motoren zijn de mini-stappenmotoren die door AliExpress en anderen worden verkocht. De houder en de loper voor deze motoren kunnen met een 3D-printer worden gemaakt; de bestanden staan in de [hardware-repository](https://github.com/aikopras/DCC-Hardware/tree/main/DCC-Formsignal/3D-print) en op [Printables](https://www.printables.com/model/607339-microsteppers-for-model-train-signals-version-1).

De decoder, de motor en de houder zitten direct onder het sein:

<img src="https://raw.githubusercontent.com/aikopras/DCC-Hardware/main/DCC-Formsignal/V1.1/docs/Signal-with-decoder.jpg" width="450" alt="Decoder en motor onder het sein">

[<img src="https://img.youtube.com/vi/WzQ2PCh7Bec/hqdefault.jpg" width="320" alt="Video: microstepper in actie">](https://www.youtube.com/watch?v=WzQ2PCh7Bec)

De seinlamp moet worden aangesloten op de LED / LAMP-soldeerpads en wordt aangestuurd met een PWM-signaal. De rode en de groene LED van de Viessmann-seinen staan in serie en branden dus altijd allebei; het gekleurde venster bepaalt welke je ziet. Omdat beide in helderheid kunnen verschillen, gebruikt de decoder een aparte helderheid voor Hp0 (rood) en voor Hp1 / Hp2 (groen). Halverwege de beweging van de arm schakelt hij om.

Het ontwerp van deze print (schema, print, productiebestanden en 3D-bestanden) is open source en beschikbaar in de [DCC-Hardware-repository](https://github.com/aikopras/DCC-Hardware/tree/main/DCC-Formsignal).

## Licentie

De software in deze repository valt onder de [GNU General Public License v3](LICENSE). Voor de hardware gelden eigen licenties; zie de hardware-repository.

## Externe links

* Implementatiedetails van deze decoder: [implementation.md](Firmware/V2.0/extras/implementation.md)
* AP_DCC_Decoder_Core-bibliotheek: https://github.com/aikopras/AP_DCC_Decoder_Core
* megaTinyCore-boarddefinities: https://github.com/SpenceKonde/megaTinyCore
* UPDI-programmeren: https://github.com/SpenceKonde/megaTinyCore/blob/master/megaavr/extras/Ref_UPDI.md
* A4988-datasheet: https://www.allegromicro.com/-/media/files/datasheets/a4988-datasheet.pdf
* Printplaat en 3D-bestanden: https://github.com/aikopras/DCC-Hardware/tree/main/DCC-Formsignal
* Houder voor de microstepper op Printables: https://www.printables.com/model/607339-microsteppers-for-model-train-signals-version-1
* Programma om de decoder in te bouwen en in te stellen: [Programmer Formsignal-POM](Programmer/V1.0/README.nl.md)
* Discussie over deze DCC Formsignaaldecoder op het Beneluxspoor-forum: https://forum.beneluxspoor.net/index.php?topic=108775.0 (in het Nederlands)
* Mijn baan "Grenzbahnhof Gibtsnicht" op het Stummiforum: https://www.stummiforum.de/t209897f15-Grenzbahnhof-Gibtsnicht.html (in het Duits)
* Discussie over hoe de armen van een echt armsein bewegen: https://www.stummiforum.de/t245818f35-Wie-bewegen-sich-die-Fluegel-eines-Formsignals-wirklich.html#msg2969019 (in het Duits)
* Video van een microstepper in actie: https://www.youtube.com/watch?v=WzQ2PCh7Bec
