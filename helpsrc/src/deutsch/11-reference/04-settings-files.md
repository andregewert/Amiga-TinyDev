# Einstellungsdateien

TinyDev speichert seine Daten in Textdateien im JSON-Format (ISO-8859-1). Sie
können auch von Hand bearbeitet werden. Unbekannte Einträge bleiben beim
Speichern erhalten. Eine Datei, die sich nicht lesen lässt, wird nicht
überschrieben.

## Globale Einstellungen: `TinyDev.json`

Diese Datei liegt im Programmverzeichnis von TinyDev und enthält alles, was im
Einstellungsfenster festgelegt wird. Wird sie gelöscht, startet TinyDev mit den
Standardwerten.

|Bereich|Inhalt|
|---|---|
|`settings`|Fenster, Ansicht, Farben, Symbolleiste, Projektvorgaben, Scout, Git und Benachrichtigungen|
|`filetypes`|Tab-Breite, Einrückung und weitere Werte je Dateityp|

Zugangsdaten für Git stehen nicht in dieser Datei, siehe
[Git-Integration](../05-git.md).

## Projekteinstellungen: `project.json`

Die Einstellungen eines Projektes stehen in dessen Verzeichnis unter
`.tinydev/project.json`. Die Datei kann mit dem Projekt weitergegeben werden:

    {
      "version": 1,
      "name": "TinyDev",
      "build": [
        { "name": "Build", "command": "make", "default": true },
        { "name": "Clean", "command": ["Delete build ALL QUIET", "Delete bin/TinyDev QUIET"] }
      ],
      "run": [ { "command": "TinyDev", "dir": "bin" } ],
      "debug": [],
      "include": [ "include", "NDK:Include_H" ],
      "languages": { "s/Startup-Sequence": "amigados" }
    }

|Schlüssel|Bedeutung|
|---|---|
|`name`|Name des Projektes; ohne Angabe gilt der Name des Verzeichnisses|
|`build`, `run`, `debug`|Befehle für Erstellen, Ausführen und Debuggen|
|`include`|Include-Verzeichnisse, relativ zum Projekt oder absolut|
|`languages`|Von Hand gewählte Dateitypen; ein leerer Wert steht für einfachen Text|

Jeder Befehl kann folgende Angaben enthalten:

|Schlüssel|Bedeutung|
|---|---|
|`command`|Befehlszeile oder eine Liste von Zeilen, die als Skript ausgeführt werden|
|`name`|Angezeigter Name (optional)|
|`dir`|Verzeichnis, in dem der Befehl läuft, relativ zum Projekt (optional)|
|`default`|`true` markiert den Standardbefehl; ohne Markierung gilt der erste|

Die möglichen Platzhalter wie `{file}` sind unter
[Projektverwaltung](../03-projects.md) beschrieben.

## Lesezeichen: `bookmarks.json`

Die Lesezeichen eines Projektes stehen in `.tinydev/bookmarks.json`:

    {
      "version": 1,
      "bookmarks": [
        { "file": "src/ui.c", "line": 99, "text": "void tree_handle_event(EditorApp *app)" }
      ]
    }

Die Zeilen zählen ab 1. Anhand von `text` findet TinyDev die Zeile auch dann
wieder, wenn die Datei außerhalb von TinyDev verändert wurde.
