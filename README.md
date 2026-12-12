# T-Libraries

Zentrale Sammlung gemeinsam genutzter Arduino-Bibliotheken
für die T-Beam-Projekte.

## Verwendende Projekte

- **T-BEAM-V12** – T-Beam V1.2
- **T-BEAM-S3_Core** – LilyGO T-Beam Supreme mit ESP32-S3

## Bibliotheken

| Bibliothek | Funktion |
|---|---|
| NimBLE-Arduino | BLE-Stack für ESP32 |
| OGNTP | OGNTP-Protokoll |
| RadioLib | Funkbibliothek, unter anderem für SX1262 |
| T-Bluetooth | Bluetooth-Verwaltung und NUS-Serial |
| T-WebConfig | Web-Konfiguration |
| TinyGPSPlus | GPS-Datenverarbeitung |
| DebugWiFi | Projektspezifische WLAN-Debugfunktionen |
| XPowersLib | PMU-Verwaltung |

## Einbindung

Die Projekte binden die gemeinsam verwendeten Bibliotheken
über symbolische Links aus ihrem jeweiligen Verzeichnis
`libraries/` ein.

Dadurch existiert jede gemeinsame Bibliothek nur an einer
zentralen Stelle. Änderungen müssen nicht in mehreren
Projektverzeichnissen nachgeführt werden.

## Entwicklungsprinzip

- Gemeinsam genutzte Bibliotheken und Funktionen liegen in
  diesem Repository.
- Board-spezifische Konfigurationen und Funktionen verbleiben
  in den jeweiligen Projekten.
- Änderungen an gemeinsamen Bibliotheken werden nach Möglichkeit
  in beiden Projekten kompiliert und getestet.

## Lizenzen

Die Eigenentwicklungen dieses Projekts werden unter der
MIT-Lizenz veröffentlicht:

- OGNTP – MIT
- T-Bluetooth – MIT
- T-WebConfig – MIT
- DebugWiFi – MIT

Die vollständigen Lizenztexte befinden sich jeweils in der
Datei `LICENSE` des betreffenden Bibliotheksverzeichnisses.

Für die übernommenen Drittanbieter-Bibliotheken gelten weiterhin
deren jeweilige ursprüngliche Lizenzbedingungen und
Copyright-Hinweise:

- NimBLE-Arduino – siehe `LICENSE` und `NOTICE`
- RadioLib – siehe `license.txt`
- XPowersLib – siehe `LICENSE`
- TinyGPSPlus – LGPL 2.1 oder neuer (siehe Quelltexthinweise)


Die Zusammenführung der Bibliotheken in diesem Repository
ändert nichts an den ursprünglichen Lizenzbedingungen
der Drittanbieter-Bibliotheken.

Copyright- und Lizenzhinweise der jeweiligen Originalprojekte
bleiben erhalten.
