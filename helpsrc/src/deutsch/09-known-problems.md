# Bekannte Probleme

## Editor

- TinyDev arbeitet mit 8-Bit-Texten (ISO-8859-1). Dateien in UTF-8 können zwar
  geöffnet werden, Umlaute und Sonderzeichen erscheinen dann aber als
  mehrere falsche Zeichen.
- Der Editor verwendet immer die Standardschrift des Bildschirms. Eine eigene
  Schrift lässt sich nicht einstellen.
- Der Hintergrund des Editors hat immer die Hintergrundfarbe der Workbench.
  Dies ist eine Einschränkung des `texteditor.gadget` von AmigaOS 3.2.
- Dateien, die Null-Bytes enthalten (also Binärdateien), werden nicht
  geöffnet.
- Die Vervollständigungsliste kann etwas neben dem Cursor erscheinen, weil der
  Editor dessen genaue Position nicht mitteilt.

## Verzeichnisbaum

- Der Baum zeigt höchstens 16 Verzeichnisebenen und 2048 Einträge an.
- Manche Dateisysteme melden Änderungen nicht. Dann muss der Baum über
  *Projekt / Verzeichnisbaum / Aktualisieren* neu eingelesen werden.

## Quelltext-Analyse

- Die Parser untersuchen jede Datei für sich und ersetzen keinen Compiler.
  Fehler können übersehen oder fälschlich gemeldet werden.
- Nach dem Öffnen eines großen Projektes stehen Symbole und Definitionen erst
  vollständig zur Verfügung, wenn Scout alle Dateien eingelesen hat.
  Währenddessen ist das Ampelsymbol gelb.
- Ein Parser, der auch auf einen Abbruch nicht reagiert, wird
  abgeschaltet. Im Fenster von Scout (Ctrl+Alt+S) kann er wieder aktiviert
  werden.

## Git

Die folgenden Punkte betreffen am-git 0.12.1:

- Beim Wechseln eines Zweiges können unversionierte Dateien gelöscht werden,
  auch `.info`-Dateien. TinyDev fragt deshalb vorher nach.
- Nach einem Merge können die zusammengeführten Dateien in einem
  Verzeichnis namens `.` landen. TinyDev bietet an, sie an die richtige
  Stelle zu verschieben.
- Tags können nicht zum Server übertragen werden.
- Ein begonnener Merge lässt sich nicht abbrechen, sondern nur abschließen.
- Dateinamen mit Umlauten sehen in anderen Git-Programmen falsch aus.

## Hilfe und Symbolleiste

- Fehlen die Bilder in der Symbolleiste, ist AISS nicht installiert oder das
  Assign `TBIMAGES:` nicht vorhanden. Siehe
  [Anforderungen](01-introduction.md).
- Global in `SYS:Classes/Gadgets` installierte Klassen haben Vorrang vor den
  mitgelieferten. Verhält sich ein Teil der Oberfläche merkwürdig, kann eine
  veraltete Version die Ursache sein. Auskunft gibt in der Shell zum Beispiel
  `Version gadgets/html.gadget FULL`.

## Fehler melden

Fehler können im
[Github-Projekt](https://github.com/andregewert/Amiga-TinyDev/issues) oder per
[E-Mail](12-author-and-credits.md) gemeldet werden. Hilfreich sind
Angaben zur TinyDev-Version, zum verwendeten Amiga und dazu, wie sich
der Fehler auslösen lässt.
