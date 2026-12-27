# Snapmaker Orca 2.4.2-alpha Spoolman Edition

Basis ist der offizielle Tag v2.4.2-alpha (19df6ce6516ef68b5bb30a543af954e69d6d7844)
mit den Spoolman-Anpassungen der zuvor erstellten Version 2.4.1.
Dies ist eine Vorabversion; die bisherige stabile Version bleibt separat verfügbar.
Die Filamentprofile enthalten Spoolman URL und Spoolman filament ID.
Beim Speichern wird das zugehörige Profil am Spoolman-Filament hinterlegt.
Der Sync wählt kompatible eigene Profile über die gemeldete Spulen-ID aus.
Fehlt die Spulen-ID, verwendet er Material, Farbe, Hersteller und die Filament-ID.
Die Serveradresse wird unter Einstellungen > Spoolman > Server URL gespeichert.
Das Feld ist anfangs leer. Ein Hostname oder eine IP mit Port genügt, HTTP wird ergänzt.
Die globale Adresse gilt für Sync und Profilverknüpfung.
Bei leerer globaler Adresse werden vorhandene Profiladressen weiter verwendet.
Die Gateway-Geräteanbindung übernimmt auch filament_spool_id.
Änderungen der Spulen-ID aktualisieren die Slotdaten.
Die Anwendung verwendet das bisherige Konfigurationsverzeichnis Snapmaker_Orca.

Der Windows-Workflow erstellt Installer und portable Anwendung als Build-Artefakte.
Der Funktionstest auf dem Zielrechner umfasst Profil speichern, Sync und Farben
sowie die Kontrolle des Flussverhältnisses und Pressure Advance nach dem Sync.

## Version 2.4.2 Final

Diese Edition basiert auf Snapmaker Orca v2.4.2 Final. Der Windows-x64-Build wird bei Pushes auf `spoolman-v2.4.2-final` ausgelöst. Die Plugin-Kompatibilität ist noch nicht durch einen erfolgreichen Build oder Funktionstest bestätigt.

## Version 2.4.3 Stable (Plus)

Offizielle Grundlage: Snapmaker Orca v2.4.3 (`4e2cec3ab81a332c18b27d05e69ddbc63438189a`).
Die bisherige Plus-Branch `snapmaker-orca-plus/plugin-stage1` (Build #29) bleibt unverändert.
Die neue Branch übernimmt die offiziellen G-Code-/Speicheroptimierungen, Mehrplatten-Filamentstatistik und Fehlerbehebungen bei Erhalt der bisherigen Plus-Funktionen.
Die zusammengeführten G-Code-Regressionstests enthalten sowohl den bisherigen Test für eingerückte Tags als auch die neuen Stabilitäts-/Speicher-Tests.
Lokale Pluginpakete bleiben deaktiviert; kein Plugin-Code wird ausgeführt.
Windows-Workflow: `snapmaker-orca-plus/stable-2.4.3`.

### Profile und parallele Installation

Die Plus-Anwendung nutzt standardmäßig `Snapmaker_Orca_Plus`; ein vorhandener `data_dir` neben der ausführbaren Datei hat Vorrang.
Der allgemeine Windows-Installer kann eine vorhandene offizielle Snapmaker-Orca-Installation ersetzen.
Für einen parallelen Test das portable Archiv separat entpacken und vor dem ersten Start `data_dir` im Programmordner anlegen.
Vor einer Profilübernahme beide bisherigen AppData-Ordner (`Snapmaker_Orca` und `Snapmaker_Orca_Plus`) bei geschlossener Anwendung sichern.
Vor dem ersten Druck mit einer bekannten Spule die Geräte-/Spoolman-Synchronisierung, Profilzuordnung, Flow Ratio, Pressure Advance und den U1-Start-G-Code überprüfen.
