# Anwendungsmenü

## Projekt

|Menüpunkt|Kürzel|Funktion|
|---|---|---|
|Neue Datei|Amiga+N|Legt ein leeres Dokument an|
|Neue Datei aus Vorlage...||Erstellt Dateien aus einer Dateivorlage|
|Datei öffnen...|Amiga+O|Öffnet eine Datei|
|Projekt öffnen...||Öffnet ein Verzeichnis als Projekt|
|Neues Projekt...||Legt ein Projekt aus einer Vorlage an|
|Verzeichnisbaum||Untermenü, siehe unten|
|Datei speichern|Amiga+S|Speichert das aktuelle Dokument|
|Datei speichern als...||Speichert unter einem anderen Namen|
|Datei schließen|Amiga+W|Schließt das aktuelle Dokument|
|Alle Dateien schließen||Schließt alle Dokumente|
|Projekt schließen||Schließt das Projekt|
|Neue Shell||Öffnet eine Shell im Projektverzeichnis|
|Projekteinstellungen...||Befehle, Include-Verzeichnisse und Git-Adresse des Projektes|
|Einstellungen...|Amiga+,|Einstellungen von TinyDev|
|Hilfe...||Öffnet diese Hilfe|
|Über...|Amiga+?|Version und Copyright|
|Ikonifizieren|Amiga+I|Legt TinyDev als Icon auf der Workbench ab|
|Beenden|Amiga+Q|Beendet TinyDev|

Das Untermenü *Verzeichnisbaum* bezieht sich auf den Eintrag, der im
Verzeichnisbaum ausgewählt ist:

|Menüpunkt|Funktion|
|---|---|
|Neue Datei aus Vorlage...|Erstellt Dateien aus einer Dateivorlage|
|Neue Datei...|Legt eine leere Datei an|
|Neue Schublade...|Legt ein Verzeichnis an|
|Umbenennen...|Benennt den Eintrag um|
|Löschen...|Löscht den Eintrag nach einer Rückfrage|
|Aktualisieren|Liest den Baum neu ein|
|Info-Dateien ausblenden|Blendet `.info`-Dateien aus oder ein|

## Bearbeiten

|Menüpunkt|Kürzel|Funktion|
|---|---|---|
|Rückgängig|Amiga+Z|Nimmt die letzte Änderung zurück|
|Wiederherstellen|Amiga+Y|Stellt eine zurückgenommene Änderung wieder her|
|Ausschneiden|Amiga+X|Verschiebt die Auswahl in die Zwischenablage|
|Kopieren|Amiga+C|Kopiert die Auswahl in die Zwischenablage|
|Einfügen|Amiga+V|Fügt den Inhalt der Zwischenablage ein|
|Alles auswählen|Amiga+A|Markiert den gesamten Text|
|Rechteckige Auswahl||Schaltet zwischen zeilenweiser und rechteckiger Auswahl um|
|Zeilen kommentieren|Amiga+P|Kommentiert Zeilen oder entfernt den Kommentar|
|Suchen...|Amiga+F|Öffnet das Fenster zum Suchen und Ersetzen|
|Weitersuchen|Amiga+G|Springt zum nächsten Treffer|
|Gehe zu Zeile...|Amiga+.|Springt zu einer Zeile, z. B. `12` oder `12:5` mit Spalte|
|Gehe zu Definition|Amiga+T|Springt zur Definition des Namens am Cursor|
|Eingebundene Datei öffnen|Amiga+H|Öffnet das Include oder den Link der Zeile|
|Zurückspringen|Amiga+U|Kehrt zur vorherigen Stelle zurück|
|Vervollständigen|Amiga+L|Schlägt Namen für das angefangene Wort vor|

## Dateityp

|Menüpunkt|Funktion|
|---|---|
|Automatisch|TinyDev bestimmt den Dateityp selbst|
|Text|Behandelt die Datei als einfachen Text|
|(Sprachen)|Legt eine der von Scout unterstützten Sprachen fest|

## Lesezeichen

|Menüpunkt|Kürzel|Funktion|
|---|---|---|
|Lesezeichen setzen/entfernen|Amiga+B|Schaltet das Lesezeichen der aktuellen Zeile um (im Editor auch Amiga+M)|
|Nächstes Lesezeichen|Amiga+J|Springt vorwärts|
|Vorheriges Lesezeichen|Amiga+K|Springt rückwärts|
|Alle in dieser Datei entfernen||Löscht alle Lesezeichen des Dokumentes|

## Erstellen

|Menüpunkt|Kürzel|Funktion|
|---|---|---|
|Projekt erstellen|Amiga+E|Speichert geänderte Dokumente und startet den Standardbefehl für *Erstellen*|
|Ausführen|Amiga+R|Startet den Standardbefehl für *Ausführen*|
|Debuggen|Amiga+D|Startet den Standardbefehl für *Debuggen*|
|Erstellen abbrechen||Bricht einen laufenden Vorgang ab|
|Erstellen-Befehl, Ausführen-Befehl, Debuggen-Befehl||Wählt den Standardbefehl der jeweiligen Aktion|

## Git

Dieses Menü ist nur sichtbar, wenn die
[Git-Integration](../05-git.md) eingeschaltet ist.

|Menüpunkt|Funktion|
|---|---|
|Commit...|Dateien auswählen und committen|
|Änderungen der Datei zeigen...|Unterschiede des Dokumentes zum letzten Commit|
|Konflikte lösen...|Dateien mit Konflikten bearbeiten|
|Zweige...|Zweige anlegen, wechseln, löschen und mergen|
|Verlauf...|Commits anzeigen, Tags setzen und löschen|
|Fetch|Neue Commits vom Server laden|
|Pull|Neue Commits laden und übernehmen|
|Push|Eigene Commits zum Server übertragen|
|Status aktualisieren|Dateistatus neu einlesen|
|Repository anlegen...|Projekt als Git-Repository initialisieren|
|Repository klonen...|Repository von einem Server laden|

## Ansicht

|Menüpunkt|Funktion|
|---|---|
|Verzeichnisbaum|Blendet den Verzeichnisbaum ein oder aus|
|Zeilennummern|Blendet die Zeilennummern ein oder aus|
|Minimap|Blendet die Minimap ein oder aus|
|Lesezeichen|Öffnet oder schließt die Lesezeichen-Liste|
|Symbolliste|Öffnet oder schließt die Symbolliste|
|Problemliste|Öffnet oder schließt die Problemliste|
|Ausgabefenster|Öffnet oder schließt das Ausgabefenster|
|Werkzeugfenster fixieren|Speichert die Anordnung der Werkzeugfenster|
|Werkzeugfenster freigeben|Stellt die Standardanordnung wieder her|
