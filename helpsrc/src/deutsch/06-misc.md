# Sonstige Funktionen

## Werkzeugfenster

Lesezeichen, Symbolliste, Problemliste und Ausgabefenster sind eigenständige
Fenster, die über das Menü *Ansicht* ein- und ausgeblendet werden und neben
dem Hauptfenster geöffnet bleiben können.

Während einer Sitzung merkt sich TinyDev Größe und Position dieser Fenster.
Dauerhaft gespeichert wird die Anordnung erst mit
*Ansicht / Werkzeugfenster fixieren*. *Werkzeugfenster freigeben* stellt
die Standardwerte wieder her.

## Minimap

Die Minimap (*Ansicht / Minimap*) zeigt neben dem Editor eine verkleinerte
Darstellung des gesamten Textes. Der sichtbare Ausschnitt ist hervorgehoben.
Durch Klicken oder Ziehen lässt sich schnell an eine andere Stelle springen.

## Neue Shell

*Projekt / Neue Shell* öffnet ein Shell-Fenster, dessen aktuelles Verzeichnis
das Projektverzeichnis ist. Welche Konsole dafür verwendet
wird, kann unter *Einstellungen / Erweitert* festgelegt werden.

## Letztes Projekt öffnen

Auf Wunsch öffnet TinyDev beim Start das zuletzt verwendete Projekt. Die
Option *Letztes Projekt* befindet sich unter *Einstellungen / Allgemein*.
Sie wirkt nur, wenn TinyDev ohne Dateien gestartet wird.

## Benachrichtigungen

TinyDev kann das Ende von länger laufenden Vorgängen melden: von *Erstellen*
sowie von *Fetch*, *Pull*, *Push* und *Repository klonen* im Menü *Git*. Eine
Meldung erscheint nur, wenn gerade kein Fenster von TinyDev aktiv ist.
Abgebrochene Vorgänge werden nicht gemeldet.

Die Einstellungen befinden sich unter *Einstellungen / Benachrichtigungen*:

|Einstellung|Bedeutung|
|---|---|
|Melden|Immer, nur Fehlschläge oder nie|
|Mindestdauer|Kürzere Vorgänge werden nicht gemeldet (Standard: 10 Sekunden)|
|Mit Herald anzeigen|Zeigt die Meldung mit dem Benachrichtigungsprogramm *Herald* an|
|Auf einem Pixoo anzeigen|Zeigt die Meldung auf einem Pixoo-Display an|

### Herald

*Herald* muss separat installiert und gestartet sein. Läuft es nicht, entfällt
die Meldung. Ein Doppelklick auf die Meldung holt TinyDev in den Vordergrund.

### Pixoo-Display

Auf einem Pixoo-Display von Divoom (64 x 64 Pixel) erscheint ein Symbol
für Erfolg oder Fehlschlag mit dem Namen des Projektes. Dafür wird das Programm
`PixooCtl` aus dem Paket *PixooLib* benötigt.

|Einstellung|Bedeutung|
|---|---|
|Adresse|Adresse des Displays im Netzwerk|
|Befehl|Pfad zu `PixooCtl`; ohne Pfad wird es im Suchpfad gesucht|
|Anzeigedauer|So lange bleibt die Meldung stehen (Standard: 15 Sekunden)|
|Danach|Was das Display anschließend zeigt, zum Beispiel den vorherigen Kanal oder das Zifferblatt|

## Mitgelieferte Schriften

Der Editor verwendet immer die Standardschrift des Bildschirms. TinyDev
bringt mit *Holstein* (16 und 17 Pixel) und *Tamzen* (15 und 16 Pixel) zwei
Bitmap-Schriften mit fester Zeichenbreite mit, die sich für Quelltexte gut
eignen. Der Installer kopiert sie auf Wunsch nach `FONTS:`. Eingestellt
werden sie im Voreinsteller *Font* von AmigaOS.

Für das Ausgabefenster lässt sich unter *Einstellungen / Erweitert* eine
eigene Schrift wählen.

## Hilfeseiten

Die Hilfeseiten werden mit einem kleinen HTML-Anzeigeprogramm
dargestellt, das neben dem eigentlichen Inhalt eine Spalte mit
Inhaltsverzeichnis anzeigt.

Die Hilfetexte sind auf Englisch und auf Deutsch verfügbar und
sollten anhand der eingestellten Systemsprache automatisch
geöffnet werden.

Sollte nicht die korrekte Sprachversion geöffnet werden, kann
über den Button *Öffnen* oder den Menüpunkt *Verzeichnis öffnen*
das gewünschte Verzeichnis geöffnet werden.

Mit *Bearbeiten / Suchen...* (Amiga+F) lassen sich alle Hilfeseiten nach einem
Text [durchsuchen](10-components/01-helpviewer.md#suchen).

### Truetype-Rendering aktivieren

Über die Tooltypes des HelpViewers können verschiedene Optionen geändert
werden, unter anderem kann zwischen dem Truetype-Renderer und dem
Bitmap-Font-Renderer umgeschaltet werden. Auf RTG-Bildschirmen dürfte
in aller Regel die Truetype-Version die &raquo;netteren&laquo;
Ergebnisse liefern.

|Tooltype|Standard|Erläuterung|
|---|---|---|
|TTF|aus|Schaltet den Truetype-Renderer ein; benötigt `htmlttf.gadget`|
|FONTSET|Vera|Die zu verwendende Schriftartfamilie, wenn der Truetype-Renderer aktiv ist.|
|SIZE|10|Die Schriftgröße bei aktiviertem Truetype-Renderer|

Tooltypes in runden Klammern sind abgeschaltet: Um Truetype zu aktivieren,
wird also aus `(TTF)` der Eintrag `TTF`. Alle Optionen beschreibt die Seite
[HelpViewer](10-components/01-helpviewer.md).
