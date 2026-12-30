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
