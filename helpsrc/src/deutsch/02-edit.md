# Dateien bearbeiten

## Allgemeines

Dateien können - auch ohne dass ein Projekt angelegt werden muss -
geöffnet und bearbeitet werden. Die Verwendung der integrierten
[Projektverwaltung](03-projects.md) ist optional.

Sofern die Quelltext-Analyse eingeschaltet ist, versucht TinyDev,
den Dateityp automatisch zu bestimmen, um so Syntax-Hervorhebung
und andere Funktionen bereitzustellen. Ist die Quelltext-Analyse
ausgeschaltet, werden alle Dateien als *plain text* behandelt und
erweiterte Funktionen wie Symbolliste und Problemliste sind nicht
verfügbar.

Wurde ein Dateityp nicht richtig erkannt, lässt er sich über das Menü
*Dateityp* von Hand festlegen. Für Dateien eines Projektes merkt sich
TinyDev diese Auswahl.

Beim Speichern bleiben die Zeilenenden (LF, CR oder CRLF) einer Datei so,
wie sie beim Laden waren. Wird eine geöffnete Datei von einem anderen
Programm verändert, lädt TinyDev sie neu. Enthält das Dokument ungespeicherte
Änderungen, wird vorher nachgefragt.

## Wichtige Tastaturkürzel

|Kürzel|Funktion|
|---|---|
|Amiga+N|Neue Datei|
|Amiga+O|Datei öffnen|
|Amiga+S|Datei speichern|
|Amiga+W|Datei schließen|
|Amiga+Z, Amiga+Y|Rückgängig, Wiederherstellen|
|Amiga+X, Amiga+C, Amiga+V|Ausschneiden, Kopieren, Einfügen|
|Amiga+A|Alles auswählen|
|Amiga+P|Zeilen kommentieren oder Kommentar entfernen|
|Amiga+F, Amiga+G|Suchen, Weitersuchen|
|Amiga+.|Gehe zu Zeile|
|Amiga+T|Gehe zu Definition|
|Amiga+H|Eingebundene Datei öffnen|
|Amiga+U|Zurückspringen|
|Amiga+L|Vervollständigen|
|Amiga+B, Amiga+M|Lesezeichen setzen oder entfernen|
|Amiga+J, Amiga+K|Nächstes, vorheriges Lesezeichen|
|Amiga+E, Amiga+R, Amiga+D|Projekt erstellen, ausführen, debuggen|

Eine vollständige Übersicht bietet die [Menü-Referenz](11-reference/01-menu.md).

## Zeilen kommentieren

*Bearbeiten / Zeilen kommentieren* wandelt die markierten Zeilen (oder die
Zeile, in der der Cursor steht) in Kommentare um. Ein zweiter Aufruf macht
das wieder rückgängig. Welche Kommentarzeichen verwendet werden, ergibt sich
aus dem Dateityp. Die Funktion steht deshalb nur zur Verfügung, wenn die
Quelltext-Analyse eingeschaltet ist und die Sprache Kommentare kennt.

## Lesezeichen

Lesezeichen lassen sich über das Menü, per Tastaturkürzel oder mit einem
Mausklick in den schmalen Rand links neben dem Text setzen und
wieder entfernen. Beim Einfügen und Löschen von Zeilen wandern sie mit dem
Text mit.

Das Fenster *Ansicht / Lesezeichen* listet die Lesezeichen der aktuellen
Datei, aller geöffneten Dateien oder des gesamten Projektes auf. Die
Lesezeichen eines Projektes werden im Projektverzeichnis gespeichert und
stehen beim nächsten Öffnen wieder zur Verfügung.

## Einrückung und Tabulatoren

Tab-Breite, Einrückung mit Leerzeichen oder Tabulatoren, automatische
Einrückung, das Verhalten der Tab-Taste und die Anzeige der Zeilennummern
werden unter *Einstellungen / Dateitypen* festgelegt. Die Werte
unter *Standard (Text)* gelten für alle Dateitypen, für die keine eigenen
Einstellungen hinterlegt sind. So kann für Makefiles beispielsweise
die Einrückung mit Tabulatoren eingestellt werden, während alle anderen
Dateien Leerzeichen verwenden.

## Dateien durchsuchen
Die Suchfunktion ist in der Lage, neben der geöffneten Datei auch in
*allen* geöffneten Dateien zu suchen oder in allen Projektdateien.

Optional können reguläre Ausdrücke in der Suche verwendet werden.
Dabei kommt die Syntax der *POSIX Extended Regular Expressions* zum
Einsatz.

Einige Beispiele:

|Ausdruck|Findet|
|---|---|
|`[[:digit:]]+`|eine oder mehrere Ziffern (statt `\d+`)|
|`^#include`|`#include` am Zeilenanfang|
|`[[:space:]]+$`|Leerraum am Zeilenende|

Alternativen werden mit einem senkrechten Strich getrennt:
`(Open|Close)Window` findet `OpenWindow` und `CloseWindow`.

Im Ersetzungstext steht `\0` für den gesamten Treffer, `\1` bis `\9` stehen
für die geklammerten Teilausdrücke und `\\` für einen Backslash. Ein Treffer
kann sich nicht über mehrere Zeilen erstrecken.

Bei der Suche in Projektdateien schränkt das *Dateimuster* die durchsuchten
Dateien ein. Es verwendet die Muster von AmigaDOS, zum Beispiel `#?.(c|h)`.
Die Treffer werden im Suchfenster aufgelistet.

## Statuszeile

In der Statuszeile werden folgende Informationen angezeigt
(von links nach rechts):

- Anzahl der geöffneten Dokumente
- Anzahl der Zeilen im angezeigten Dokument
- Anzahl der vom Parser gefundenen Symboldefinitionen im angezeigten Dokument
- Anzahl der vom Parser gefundenen Probleme im angezeigten Dokument
- Art der Einrückung (Leerzeichen / Tabs)
- Eingestellter Dateityp bzw. verwendeter Parser
- Art der Zeilenenden (LF, CR oder CRLF)

In der rechten unteren Ecke zeigt ein Ampelfarben-Symbol den aktuellen
Status von Scout:

- Grün: Scout ist bereit und wartet auf Befehle
- Gelb: Scout ist aktuell beschäftigt
- Rot: Scout ließ sich nicht starten
- Grau: Die Scout-Nutzung wurde in den Einstellungen abgeschaltet
