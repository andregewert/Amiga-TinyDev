# Analyse-Funktionen

Die Quelltext-Analyse-Funktionen bieten neben einer Syntax-Hervorhebung
erweiterte Funktionen wie etwa eine Erkennung von Symboldefinitionen,
die (einfache) Erkennung von Fehlern im Quelltext, eine Autovervollständigung
im Editor und das Springen zu Definitionen oder eingebundenen Dateien.

Für die Analyse-Funktionen kommt mit Scout ein Commodity zum Einsatz.
Dieses wird von TinyDev bei Bedarf automatisch gestartet. Es muss also
nicht in das Verzeichnis `WBStartup` kopiert werden (ein automatischer
Start beim Laden der Workbench wäre in den seltensten Fällen sinnvoll).

Die Analyse kann unter *Einstellungen / Erweitert* abgeschaltet werden.
Ihren aktuellen Zustand zeigt das Ampelsymbol in der
[Statuszeile](02-edit.md).

## Unterstützte Sprachen

- C
- Assembler (68k, Motorola-Syntax)
- AmigaE
- Free Pascal
- ACE BASIC
- ARexx
- AmigaDOS-Skripte
- Installer-Skripte
- Makefiles
- HTML und XML
- Markdown
- AmigaGuide
- JSON

Weitere Sprachen lassen sich über
[eigene Parser](07-extending-tinydev.md) hinzufügen.

## Syntax-Hervorhebung

Kommentare, Zeichenketten und Schlüsselwörter werden sofort beim Tippen
eingefärbt. Namen von Typen, Funktionen, Makros und Variablen
folgen nach einer kurzen Tipp-Pause, weil Scout den Quelltext dafür erst
analysieren muss. Die Farben werden unter *Einstellungen / Farben*
festgelegt.

## Symbolliste

Das Fenster *Ansicht / Symbolliste* zeigt die gefundenen Definitionen der
aktuellen Datei oder des gesamten Projektes, also zum Beispiel Funktionen,
Strukturen und Makros oder bei Markdown- und HTML-Dateien die Überschriften.
Die Liste kann nach Namen und Art gefiltert werden. *Gehe zu* springt zur
jeweiligen Stelle im Quelltext.

## Problemliste

Das Fenster *Ansicht / Problemliste* führt die Stellen auf, an denen ein
Parser einen Fehler vermutet. Im Editor sind sie zusätzlich im linken Rand
markiert.

Die Parser ersetzen keinen Compiler: Sie prüfen den Quelltext nur
oberflächlich und finden längst nicht jeden Fehler. In seltenen Fällen
melden sie auch ein Problem, wo keines ist.

## Navigation

- *Gehe zu Definition* (Amiga+T) springt zur Definition des Namens unter dem
  Cursor. Gibt es mehrere Definitionen, führt jeder weitere Aufruf zur
  nächsten.
- *Eingebundene Datei öffnen* (Amiga+H) öffnet die Datei, die in der
  aktuellen Zeile eingebunden oder verlinkt ist.
- *Zurückspringen* (Amiga+U) kehrt an die vorherige Stelle zurück, auch über
  Dateigrenzen hinweg.

Damit auch Definitionen aus den System-Includes gefunden werden, müssen die
entsprechenden Verzeichnisse in den
[Projekteinstellungen](03-projects.md) hinterlegt sein.

## Vervollständigung

*Vervollständigen* (Amiga+L) öffnet am Cursor eine Liste passender Namen.
Sie enthält lokale Variablen, Symbole der Datei und des Projektes,
Schlüsselwörter sowie weitere Wörter aus dem aktuellen Dokument.

|Taste|Wirkung|
|---|---|
|Cursor hoch, Cursor runter|Eintrag auswählen|
|Return, Tab|Eintrag übernehmen|
|Esc|Liste schließen|
|Weitertippen, Backspace|Auswahl eingrenzen oder erweitern|

Unter der Liste steht die vollständige Deklaration des gewählten Eintrags.
Eine kontextabhängige Auswahl, zum Beispiel nur die Felder einer Struktur
nach `->`, gibt es nicht.
