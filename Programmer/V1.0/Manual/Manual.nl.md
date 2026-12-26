[🇬🇧 English](Manual.md) | [🇩🇪 Deutsch](Manual.de.md) | [🇳🇱 Nederlands](Manual.nl.md)

# Programmer-Formsignal-POM – Handleiding

## Hoofdscherm ##
- **DCC-adres armsein**: het eerste van de vier wisseladressen van de decoder (1, 5, 9, ...). Voer je een van de andere drie adressen in, dan maakt het programma er het eerste van. Daaronder staan de adressen die daaruit volgen.
- **Laatst ingesteld**: de decoder kan niet gelezen worden, dus de tabs tonen de waarden die met dit programma geschreven zijn. "Nog niet ingesteld" betekent dat de standaardwaarden van de decoder getoond worden.
- **LED AAN**: de LED van de decoder knippert snel, om de decoder op de baan te vinden. **HERSTART** herstart de decoder.

De uitgangen van de decoder: het eerste wisseladres is Hp1, het tweede Hp2, het derde de lamp, en het vierde zet de motor(en) op het nulpunt.

**INSTELLEN** schrijft alle waarden van die tab naar de decoder. Een rode knop INSTELLEN betekent: waarden gewijzigd, maar nog niet geschreven. De arm gaat eerst naar Hp0; daarna worden de waarden geschreven en wordt de decoder herstart. Dat duurt enkele seconden, waarin je het venster niet kunt bedienen.

## Inbouwen ##
De stappen die je één keer uitvoert, van boven naar beneden.

1. **DCC-adres**: alleen voor een nieuwe decoder (de rode LED knippert langzaam). Sluit steeds maar één nieuwe decoder aan, want alle decoders zonder adres nemen dit adres over. Een decoder die al een adres heeft, houdt dat.
2. **Draad vastzetten**: kies eerst het type sein. NAAR NULPUNT zet de motor tegen de bovenste begrenzer. Zet de arm met de hand horizontaal en draai het schroefje vast.
3. **Afstellen op 45°**: verschuif de schuif een beetje, of gebruik - en +, en druk op INSTELLEN. De arm gaat daarna vanzelf omhoog. Herhaal dit tot de arm op 45° staat.
4. **Testen**: toont de seinbeelden.

![Inbouwen](Screenshots/Installation-1-nl.png)

Een sein met twee armen die door één motor bewogen worden:
![Twee gekoppelde armen](Screenshots/Installation-2-nl.png)

Een sein met een motor per arm:
![Twee motoren](Screenshots/Installation-3-nl.png)

## Sein ##
- **Beweging**: vloeiend, zoals een sein met een eigen motor; nawippend, zoals een sein dat via een draad bediend wordt; of nawippend met een pauze bij het ophalen, alsof de seinwachter de handel opnieuw vastpakt.
- **Snelheid**: 100% is zo snel als een echt armsein.
- **Helderheid rood (Hp0)** en **Helderheid groen (Hp1/Hp2)**: de rode en de groene LED kunnen in helderheid verschillen en hebben daarom elk een eigen instelling.

De testknoppen tonen de instellingen die in de decoder staan; druk dus eerst op INSTELLEN.
![Sein](Screenshots/Signal-nl.png)

## Overige ##
Deze instellingen hoef je normaal niet te wijzigen.
- **Extra stappen tegen de aanslag**: het aantal stappen dat de motor op weg naar Hp0 te veel maakt, zodat verloren stappen gecorrigeerd worden.
- **Kortste tijd tussen twee stappen**: begrenst de snelheid van de motor. Verhoog deze waarde als de motor stappen verliest.
- **Motorstroom aan vóór / uit na de beweging**: extra tijd waarin de motor onder stroom staat.
- **Motoren tussen bewegingen onder stroom houden**: de motor houdt dan zijn positie vast, maar wordt warm.
- **+ en - omwisselen**: voor centrales die de standen andersom nummeren.

![Overige](Screenshots/Other-nl.png)

## Overzicht ##
Alle seinen waarvan instellingen zijn opgeslagen, op volgorde van DCC-adres: het DCC-adres (het eerste van de vier), het PoM-adres, het aantal stappenmotoren en de datum van de laatste aanpassing. Het aantal motoren volgt uit het type sein op de tab Inbouwen.

Klik op een regel om dat sein te selecteren; links staat dan het adres, en de andere tabs tonen de instellingen van dat sein. De regel van het geselecteerde sein is vet.

**Verwijderen** wist de opgeslagen instellingen van het sein op die regel. De decoder zelf verandert niet; het programma toont voor dat adres daarna weer de standaardwaarden.
![Overzicht](Screenshots/Overview-nl.png)

## Voorkeuren ##
macOS: Voorkeuren in het programmamenu; Windows en Linux: Bestand → Voorkeuren.
- **IP-adres** van de Lenz LAN/USB-interface.
- **Opgeslagen instellingen van de seinen**: de directory van het bestand `Formsignals.ini`. Kies bijvoorbeeld een directory op een NAS om op meerdere computers dezelfde instellingen te gebruiken. Staat er in de nieuwe directory nog geen bestand, dan wordt het bestaande ernaartoe gekopieerd. Gebruik het programma niet tegelijk op twee computers voor hetzelfde sein.
- **Logfile** van de XpressNet-library.
- **Taal**: bij de eerste start wordt de taal van de computer gebruikt.

![Voorkeuren](Screenshots/Preferences-nl.png)

De voorkeuren worden bewaard in:
- macOS: `~/Library/Preferences/com.programmer-formsignal-pom.Settings.plist`
- Windows: het register, `HKEY_CURRENT_USER\Software\Programmer Formsignal-POM\Settings`
- Linux: `~/.config/Programmer Formsignal-POM/Settings.conf`

## Als iets niet werkt ##
- **De decoder reageert niet**: controleer het IP-adres en het DCC-adres. Druk ter controle op LED AAN.
- **Er worden PoM-berichten verzonden, maar er verandert niets**: het programma kan niet zien of de decoder ze ontvangen heeft. Staat F9 op de handregelaar aan? De decoder staat dan in de configuratiemodus en negeert PoM-berichten.
- **Een ander programma of een handregelaar heeft de instellingen gewijzigd**: de waarden op de tabs kunnen dan afwijken van die in de decoder. Druk op elke tab op INSTELLEN om ze opnieuw te schrijven.
- **Hp0 en Hp1 zijn verwisseld**: vink "+ en - omwisselen" aan op de tab Overige.
