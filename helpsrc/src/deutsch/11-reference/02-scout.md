# Scout

`TinyDev-Scout` ist ein Commodity, das Quelltexte für Editoren analysiert. Es
startet die Parser aus dem Verzeichnis `parsers` (kleine, eigenständige
Programme für die einzelnen Sprachen), bewahrt ihre Ergebnisse auf und
beantwortet Anfragen über den ARexx-Port `TINYDEV_SCOUT` im JSON-Format.

Einige Ideen stammen vom *Language Server Protocol*. Scout ist damit aber
nicht kompatibel.

## Das Fenster von Scout

Mit der Tastenkombination Ctrl+Alt+S, über das Programm *Exchange* oder durch
einen erneuten Start öffnet sich das Fenster von Scout. Es zeigt den aktuellen
Zustand, die Sitzungen und die gefundenen Parser. Von hier aus lassen
sich Sitzungen schließen, das Parser-Verzeichnis neu einlesen, abgeschaltete
Parser wieder aktivieren und Scout beenden.

## Tooltypes

Die folgenden Angaben sind als Tooltypes des Icons oder als gleichnamige
Argumente in der Shell möglich:

|Tooltype|Standard|Bedeutung|
|---|---|---|
|`TEMPDIR`|`T:`|Verzeichnis für temporäre Dateien|
|`PARSERS`|`PROGDIR:Parsers`|Verzeichnis der Parser|
|`TIMEOUT`|`10`|Sekunden, die ein Parser pro Datei benötigen darf|
|`MINFREE`|`1024`|Freier Speicher in KB, unterhalb dessen unbenutzte Sitzungen geschlossen werden (0: nie)|
|`CX_POPKEY`|`ctrl alt s`|Tastenkombination zum Öffnen des Fensters|
|`CX_POPUP`|`NO`|`YES` öffnet das Fenster beim Start|
|`CX_PRIORITY`|`0`|Priorität des Commoditys|

## ARexx-Befehle

Die Argumente werden wie bei AmigaDOS-Befehlen angegeben, Pfade mit
Leerzeichen in Anführungszeichen. Die Groß- und Kleinschreibung spielt keine
Rolle.

Bei Erfolg ist `RC` 0 und `RESULT` enthält die Antwort. Dafür ist im Skript
`OPTIONS RESULTS` erforderlich. Zeilen und Spalten zählen ab 1.

### Sitzungen

Eine Sitzung umfasst ein Projekt. Ohne Sitzung lassen sich nur einzelne
Dateien untersuchen.

|Befehl|Argumente|Funktion|
|---|---|---|
|`OPEN`|`PROJECT/A,INCLUDE/M`|Öffnet eine Sitzung und liefert ihre Nummer|
|`CLOSE`|`SESSION/N/A`|Schließt eine Sitzung|
|`INCLUDE`|`SESSION/N/A,PATHS/M,CLEAR/S`|Legt die Include-Verzeichnisse fest|
|`ERROR`|`SESSION/K/N`|Liefert Nummer und Text des letzten Fehlers|

### Dateien

|Befehl|Argumente|Funktion|
|---|---|---|
|`ANALYZE`|`SESSION/K/N,FILE/A,TEXT/K,VERSION/K/N,LANG/K`|Analysiert eine Datei; `TEXT` nennt eine Datei mit dem noch ungespeicherten Stand|
|`FORGET`|`SESSION/K/N,FILE/A`|Verwirft die Ergebnisse eines ungespeicherten Standes|
|`SYMBOLS`|`SESSION/K/N,FILE/K,NAME/K,TO/K`|Symbole einer Datei oder des Projektes, mit `NAME` nach einem Muster gefiltert|
|`DIAGNOSTICS`|`SESSION/K/N,FILE/K,TO/K`|Probleme einer Datei oder des Projektes|
|`TOKENS`|`SESSION/K/N,FILE/A,TO/K`|Farbinformationen für die Syntax-Hervorhebung|
|`DEFINITION`|`SESSION/K/N,FILE/A,LINE/N/A,COLUMN/N/A,NAME/K`|Findet die Definition eines Namens|
|`COMPLETE`|`SESSION/K/N,FILE/A,LINE/N/A,COLUMN/N/A,PREFIX/K,MAX/K/N`|Vorschläge zur Vervollständigung|
|`REFERENCE`|`SESSION/K/N,FILE/A,LINE/N/A,COLUMN/N/A`|Findet die Datei hinter einem Include oder Link|

Ein ARexx-Ergebnis darf höchstens 65535 Zeichen lang sein. Für größere
Antworten wird mit `TO` eine Datei angegeben, in die Scout das Ergebnis
schreibt.

### Sprachen und Parser

|Befehl|Argumente|Funktion|
|---|---|---|
|`LANGUAGES`||Listet die unterstützten Sprachen auf|
|`LANGUAGE`|`SESSION/K/N,FILE/A,SET/K,TEXT/S,AUTO/S`|Liefert oder ändert die Sprache einer Datei|
|`SYNTAX`|`LANG/A,TO/K`|Regeln für die Syntax-Hervorhebung einer Sprache|
|`REGISTER`|`EXTENSION/A,PARSER/A`|Ordnet einer Dateiendung einen Parser zu|
|`RESCAN`||Liest das Parser-Verzeichnis neu ein|

### Scout selbst

|Befehl|Argumente|Funktion|
|---|---|---|
|`STATUS`|`SESSION/K/N`|Zustand, Version, Parser und Warteschlange|
|`SHOW`||Öffnet das Fenster|
|`QUIT`||Beendet Scout|

### Fehlernummern

Im Fehlerfall ist `RC` 10 und `RC2` enthält eine der folgenden Nummern:

|RC2|Bedeutung|
|---|---|
|1|Ungültige Argumente|
|2|Unbekannte Sitzung|
|3|Ergebnis zu groß für ARexx, `TO` verwenden|
|4|Kein Parser für diese Datei oder Sprache|
|5|Der Parser ist gescheitert oder Scout ist deaktiviert|
|6|Datei nicht gefunden oder nicht lesbar|
|7|Durch eine neuere Anfrage ersetzt|
|8|Nicht genug Speicher|
|9|Der Parser unterstützt diese Funktion nicht|

Ein Beispielskript steht unter
[Scout als Komponente](../10-components/03-scout.md).
