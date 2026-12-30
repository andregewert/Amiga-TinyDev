# Sprout

`Sprout` legt in der Shell ein Projekt aus einer Vorlage an: Es erstellt das
Projektverzeichnis, kopiert die Dateien der Vorlage und ersetzt die Platzhalter
in Dateinamen und Texten. Eine Dateivorlage kopiert ihre Dateien dagegen
in ein bereits vorhandenes Verzeichnis. Auch der Dialog *Neues Projekt*
von TinyDev verwendet Sprout.

## Aufruf

    Sprout <Vorlage> <Projektverzeichnis> [KEY=Wert ...] [VALUES <Datei>]
           [DIR <Verzeichnis>] [FORCE] [QUIET]
    Sprout LIST [DIR <Verzeichnis>]
    Sprout <Vorlage> INFO [ICON <Datei>]

|Argument|Bedeutung|
|---|---|
|`<Vorlage>`|Name einer Vorlage aus `Templates` oder Pfad zu einem Verzeichnis oder Archiv|
|`KEY=Wert`|Wert für einen Platzhalter; die Groß- und Kleinschreibung des Namens ist egal|
|`VALUES`|JSON-Datei mit den Werten, z. B. `{ "NAME": "Hello" }`|
|`DIR`|Anderes Verzeichnis mit Vorlagen|
|`FORCE`|Auch in ein Verzeichnis schreiben, das nicht leer ist; gleichnamige Dateien werden ersetzt|
|`QUIET`|Keine Ausgaben außer Fehlern|
|`LIST`|Listet alle Vorlagen im JSON-Format auf|
|`INFO`|Beschreibt eine Vorlage im JSON-Format|
|`ICON`|Speichert zusätzlich das Icon der Vorlage|

## Beispiele

    Sprout HelloWorld Work:Hello AUTHOR=Ich
    Sprout HelloWorld Work:Hello PROJECT="Hallo Welt" AUTHOR=Ich CC=gcc
    Sprout HelloWorld INFO

Mit `PROJECT` wird der Name des Projektes festgelegt. Ohne diese Angabe heißt
es wie sein Verzeichnis. Tritt ein Fehler auf, löscht Sprout alle bereits
angelegten Dateien wieder.

Wie eigene Vorlagen aufgebaut sind, steht unter
[TinyDev erweitern](../07-extending-tinydev.md).
