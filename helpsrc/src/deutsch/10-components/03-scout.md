# Scout

Die Komponenten für die Quelltext-Analyse - sowohl Scout als auch die
einzelnen Parser - können in eigene Anwendungen integriert werden.

Grundsätzlich gilt: die Parser untersuchen mit einem Programmaufruf
nur jeweils *eine* Datei. Scout dagegen kümmert sich um Sitzungen,
um Caches / Puffer usw. Eine IDE wird deshalb in der Regel mit dem
Scout-Commodity &raquo;reden&laquo;, bei einfacheren Anforderungen
kann es sinnvoll sein, direkt einen Parser aufzurufen.

In beiden Szenarien werden Anfragen und Antworten im JSON-Format
ausgetauscht, dementsprechend muss für eine Einbindung in eigene
Anwendungen mindestens ein JSON-Parser vorhanden sein.

## Scout über ARexx ansprechen

Scout stellt den ARexx-Port `TINYDEV_SCOUT` bereit. Das folgende Skript
analysiert eine einzelne Datei und gibt ihre Symbole im JSON-Format aus:

    /* Symbole einer Datei anzeigen */
    OPTIONS RESULTS
    ADDRESS 'TINYDEV_SCOUT'
    'SYMBOLS FILE "Work:Hello/hello.c"'
    IF RC = 0 THEN SAY RESULT
    ELSE DO
        'ERROR'
        SAY 'Fehler:' RESULT
    END

Scout muss dafür bereits laufen. Für ein ganzes Projekt wird zunächst eine
Sitzung eröffnet, deren Nummer bei allen weiteren Befehlen angegeben wird:

    'OPEN "Work:Hello"'
    'SYMBOLS SESSION 1'
    'DEFINITION SESSION 1 FILE "Work:Hello/hello.c" LINE 5 COLUMN 3'
    'CLOSE 1'

Die Nummer der Sitzung steht in der Antwort auf `OPEN`, im Beispiel ist es
die 1. Alle Befehle sind in der [Scout-Referenz](../11-reference/02-scout.md)
aufgeführt.

## Einen Parser direkt aufrufen

Parser sind einfache Shell-Programme, die JSON-Anfragen von der
Standardeingabe lesen. Mehr dazu steht unter
[TinyDev erweitern](../07-extending-tinydev.md).
