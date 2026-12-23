# Waveshare ESP32-S3-Touch-AMOLED-2.16

Das Profil `TP_BOARD_216` verwendet 16 MB Flash und 8 MB OPI-PSRAM. Die
GPIO-Zuordnung steht in `board_216.h`. Ohne Profil bleibt das runde 1,75-Zoll-Board
der Standard. Der lokale Web-Installer enthält eigene Firmware für beide Displays.
Die Originalseite von botero50 und `tools/flash.sh` enthalten das neue Profil nicht.

Im lokalen Installer starten beide Modelle mit levelabhängiger Entwicklung
und 5 % Lautstärke. Gespeicherte Einstellungen bleiben bei Updates erhalten.
Saisonale Events und Geschenke bleiben aktiv, die Dekoration entfällt.
Das Fußsymbol links öffnet jederzeit die Schrittübersicht. Die Raute rechts
erscheint erst nach Erreichen des Arena-Schrittziels. Eine kleine Uhr zeigt
eine verbleibende Wartezeit an, ein Ausrufezeichen die verfügbare Herausforderung.

## Beide Geräte mit leerem Spielstand einrichten

1. Auf dem Mac `TamaPoke-Installer.command` doppelklicken. Der lokale Server
   öffnet den Installer in Chrome. Das Terminal geöffnet lassen. Die Seite
   lädt ESP Web Tools aus dem Internet. Ein GitHub-Deployment ist unnötig.
2. Jeweils nur ein Board mit USB-Datenkabel verbinden. **Round ball (1.75")**
   oder **Square (2.16", 480 × 480)** auswählen. Der USB-Chip identifiziert
   bei beiden denselben ESP32-S3. Die Displaygröße muss man selbst auswählen.
3. Das Kästchen zur Sicherung bestätigen, **Install now** drücken und den
   USB-Port auswählen. Für einen leeren Start **Erase device** aktivieren.
   Das löscht den gesamten internen Flash inklusive Box, Spielstand und
   Einstellungen. Bei späteren Updates ohne Löschen installieren.
4. Eine eigene leere FAT32-microSD pro Board benutzen. Über **Connect board**
   Kanto, Backgrounds und Scenery laden, nach Wunsch auch weitere Regionen.
   Alternativ die entpackten Dateien aus `tools/sdcard/mons` auf beide Karten
   nach `/mons` kopieren. Keine alten `/save`-Ordner übernehmen.
5. Neu starten und für das zweite Gerät wiederholen. Danach im Terminal
   Ctrl+C drücken. Die Geräte behalten getrennte Spielstände.

## LAN-Kampf

Auf beiden Hauptbildschirmen nach links wischen, auf der Regionsauswahl
**LAN KAMPF** antippen, auf einem Gerät **HOSTEN**, auf dem anderen
**BEITRETEN**. Teams auswählen, bestätigen und bei „bereit!“ auf beiden
**KAEMPFEN** wählen. Die Funkverbindung nutzt ESP-NOW auf Kanal 1. Sie
benötigt keinen Router. Eine laufende WLAN-Synchronisierung erst beenden lassen.
Für beide Geräte die zusammen gebauten Versionen nehmen.

## Firmware für den Installer neu bauen

```bash
bash tools/build_board.sh 175
bash tools/build_board.sh 216
python3 tools/package_pair.py
```

Der letzte Schritt benötigt Node.js für den Backup-Test. Er gleicht die vier
Teildateien jedes Builds mit dem Arduino-Image ab und prüft die Partitionen.
Für die erste Installation sind keine neuen Builds erforderlich.

## macOS

Im Repository ausführen. Beim ersten Mal lädt das Skript die versionierten
Abhängigkeiten nach `build/arduino`. Auf diesem Mac sind sie bereits vorhanden.

```bash
brew install arduino-cli sdl2
bash tools/build_216.sh --setup
```

Danach genügen diese Befehle für Firmware, Vorschau und Tests.

```bash
bash tools/build_216.sh
./TamaPoke-480.command
TP_BOARD=216 bash tools/emu/tests/run.sh
```

Die Vorschau lässt sich auch per Doppelklick starten. Klick und Ziehen
simulieren Tippen und Wischen. Esc beendet das Spiel. Der separate Spielstand
liegt unter `tools/emu/tamapoke.nvs.480`. Die Tests starten für reproduzierbare
Level- und Pflegeprüfungen im klassischen Modus mit normalem Pflegetempo.

## Anzeige und Touch

Der CO5300 nutzt QSPI mit 40 MHz, Rotation 0 und Offset 0. Das Spiel zeichnet
weiterhin auf 466 × 466. Beim Übertragen skaliert `square216.h` das vollständige
RGB565-Bild ohne Beschnitt auf 480 × 480. Der zusätzliche Bildspeicher belegt
460.800 Byte im PSRAM. Seitenhintergründe füllen die Ecken. Die fünf unteren
Tasten stehen in einer Reihe. Die Grafikpakete bleiben unverändert.

Der CST9220 verwendet I²C-Adresse 0x5A, vertauschte Achsen und gespiegeltes X.
Nach der Ausrichtung rechnet dieselbe Abbildung wie beim Display jede Berührung
zurück in Spielkoordinaten. Das Spiel nutzt den ersten Kontakt.

Grundlage sind die [Pinbelegung](https://docs.waveshare.com/ESP32-S3-Touch-AMOLED-2.16)
und das [Waveshare-Beispiel](https://github.com/waveshareteam/ESP32-S3-Touch-AMOLED-2.16/blob/dd4f388ac2744fe4abb0f7df08d87c35c09f3bf2/examples/arduino/examples/05_LVGL_Widgets/05_LVGL_Widgets.ino).

## Ersttest am Gerät

Die Dateien liegen in `build/216/firmware/`. Das vollständige Image
`TamaPoke.ino.merged.bin` ist für ein leeres Board ab Adresse 0 gedacht.
Es enthält auch leere Bereiche und kann Spielstände überschreiben. Vorhandene
Daten vorher sichern. `TamaPoke.ino.bin` enthält nur die Anwendung.

1. Beim ersten Start im seriellen Monitor mit 115200 Baud die Boardkennung,
   die Initialisierung von Display, RTC, IMU, PMU und SD sowie den freien PSRAM prüfen.
2. Orientierung und Bildränder kontrollieren, alle fünf Tasten und Wischrichtungen
   testen. Bei Problemen zuerst die Touch-Achsen und den Offset überprüfen.
3. Mit einer Testkarte die bisherigen Grafiken aus `tools/sdcard/mons` unter
   `/mons` prüfen. Das Profil formatiert bei einem fehlgeschlagenen Mount keine Karte.
4. Ton, Schrittzähler, Uhr nach Neustart, Helligkeit, Aufwachen und Akkubetrieb
   testen. Die Mikrofone haben im bestehenden Spiel keine Eingabefunktion.

## Entwicklung nach Level

Im Hauptbild oben auf den Namen tippen, Einstellungen öffnen und von der
Uhrzeit aus dreimal nach rechts wischen. Unter Spielmodus auf „Wechsel alle“
tippen, bis „Nie“ erscheint, dann OK. Das deaktiviert den periodischen
Austausch. Die Entwicklung erfolgt automatisch auf dem aktiven Hauptbildschirm,
sobald Level und Pflegewerte ausreichen. Neue Spielstände nutzen diese Einstellung automatisch. Ein
vorhandener Spielstand behält seinen gewählten Modus.
