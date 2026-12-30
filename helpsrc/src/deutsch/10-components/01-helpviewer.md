# HelpViewer

Der `HelpViewer` zeigt ein Verzeichnis mit HTML-Seiten an: links ein
Inhaltsverzeichnis mit den Titeln der Seiten, rechts die ausgewählte Seite.
TinyDev verwendet ihn für die eigene Hilfe, er funktioniert aber mit jedem
Verzeichnis aus HTML-Seiten.

## Aufruf

    HelpViewer [DIR] <Verzeichnis oder Seite> [TTF] [FONTSET Vera|DejaVu|Noto]
               [SIZE n] [PORTNAME <Name>]

Die Optionen können in der Shell oder als Tooltypes angegeben werden:

|Option|Bedeutung|
|---|---|
|`DIR`|Anzuzeigendes Verzeichnis oder Seite; ohne Angabe erscheint ein Begrüßungstext|
|`TTF`|`htmlttf.gadget` (Truetype-Schriften) statt `html.gadget` verwenden|
|`FONTSET`, `SIZE`|Schriftfamilie und Schriftgröße für `TTF` (Standardgröße: 10)|
|`PORTNAME`|Nur ein Fenster pro Name: Ein weiterer Start mit demselben Namen zeigt seine Seite im bereits laufenden HelpViewer an|

Die folgenden Tooltypes werden vom Programm selbst geschrieben:

|Tooltype|Bedeutung|
|---|---|
|`WINDOW=l,t,w,h`|Position und Größe des Fensters (*Projekt / Fenster fixieren*)|
|`PRINT_MODE`|Art der Ausgabe: `PRINTER`, `PS` oder `PDF`|
|`PS_LEVEL`|PostScript-Level: 1 oder 2|
|`PRINT_TO`, `PRINT_DEVICE`|Ziel der PostScript-Ausgabe: `FILE`, `PRT`, `PS` oder `DEVICE`|
|`PRINT_IMAGEDPI`|Auflösung der Bilder|
|`PAPER`|Papierformat: `A4`, `A5`, `LETTER` oder `LEGAL`|
|`MARGINS=l,t,r,b`|Seitenränder in Millimetern|
|`PRINT_SERIF`, `PRINT_SIZE`|Schriftart und Schriftgröße für PostScript und PDF|
|`NOPAGENUMBERS`|Keine Fußzeile|
|`NOPRINTBACKGROUNDS`|Keine Hintergrundfarben|

## Aufbau eines Hilfeverzeichnisses

- Die Seiten werden nach ihren Dateinamen sortiert, wobei Zahlen als Ganzes
  zählen: `2-...` steht vor `10-...`. Angezeigt wird der Titel der Seite.
- Ein Unterverzeichnis erscheint mit dem Titel seiner `index.html`.
- Die `index.html` im Hauptverzeichnis ist die Startseite. Ihr Titel steht
  über dem Inhaltsverzeichnis.
- Für mehrere Sprachen erhält jede Sprache ein eigenes Verzeichnis, benannt
  wie die Sprachen von AmigaOS (`english`, `deutsch` usw.). Der HelpViewer
  öffnet automatisch die passende Sprache.

Links zwischen den Seiten funktionieren wie gewohnt. Links ins Internet
(`http:` und `https:`) werden mit OpenURL im Browser geöffnet.

## Suchen

*Bearbeiten / Suchen...* (Amiga+F) oder der Knopf *Suchen* öffnet ein Fenster,
das alle Seiten der angezeigten Hilfe durchsucht. Groß- und Kleinschreibung
spielt dabei keine Rolle.

Die Liste zeigt zu jeder Textstelle den Titel der Seite und den umgebenden
Text. Ein Doppelklick oder *Anzeigen* öffnet die Seite an der letzten
Überschrift vor der Textstelle. Dazu muss die Überschrift einen Anker besitzen
(`<h2 id="name">`); `mdtohtml` legt solche Anker automatisch an. Ohne
Anker wird der Anfang der Seite angezeigt.

Die Textstelle selbst wird auf der Seite nicht hervorgehoben.

## Drucken

Die angezeigte Seite kann über den eingestellten Drucker als Grafik
ausgegeben oder als PostScript oder PDF gespeichert werden. Bei Verwendung von
TurboPrint ist nur der Weg über PostScript möglich.

## Eigene Hilfeseiten erstellen

Hilfeseiten lassen sich bequem in Markdown schreiben und mit dem
mitgelieferten Programm `mdtohtml` in HTML umwandeln:

    mdtohtml FROM src ALL TO Help TEMPLATE template.html

Die Projektvorlage &raquo;Hilfeseiten&laquo; richtet alles Notwendige ein:
*Erstellen* erzeugt die HTML-Seiten und meldet tote Links, *Ausführen* zeigt
das Ergebnis im HelpViewer an. Auch diese Hilfe ist auf diesem Weg
entstanden.

## Eine AmigaGuide-Datei erzeugen

Aus denselben Markdown-Dateien macht das Programm `mdtoguide` eine einzelne
AmigaGuide-Datei, die sich zum Beispiel mit MultiView anzeigen lässt:

    mdtoguide [FROM] <Datei oder Verzeichnis> [TO] <Guide-Datei>
              [TITLE <Text>] [AUTHOR <Name>] [VERSION <Text>]
              [WIDTH <n>] [SPLIT <Ebene>] [DIALECT GitHub|CommonMark]

|Argument|Bedeutung|
|---|---|
|`FROM`|Markdown-Datei oder Verzeichnis; jede Datei wird zu einer Seite|
|`TO`|Name der AmigaGuide-Datei|
|`TITLE`|Titel; ohne Angabe gilt der Titel der ersten Seite|
|`AUTHOR`, `VERSION`|Angaben zu Autor und Version in der Datei|
|`WIDTH`|Zeichen pro Zeile, 40 bis 250 (Standard: 74)|
|`SPLIT`|Überschriften bis zu dieser Ebene beginnen eine eigene Seite; 1 trennt nur nach Dateien|
|`DIALECT`|Markdown-Variante (Standard: `GitHub`)|

Links zwischen den Seiten bleiben erhalten, tote Links werden gemeldet. Bei
mehreren Seiten steht am Ende ein Inhaltsverzeichnis. Bilder werden
nur mit ihrem Namen erwähnt.

In der Projektvorlage &raquo;Hilfeseiten&laquo; ist dieser Weg bereits
vorbereitet: Im Menü *Erstellen* wird dazu jeweils der Befehl *AmigaGuide* für
*Erstellen* und *Ausführen* ausgewählt.
