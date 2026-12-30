# TinyDev erweitern

TinyDev lässt sich an zwei Stellen erweitern, ohne das Programm selbst zu
verändern: durch eigene Vorlagen und durch eigene Parser.

## Eigene Vorlagen

Vorlagen liegen im Verzeichnis `Templates` neben TinyDev. Eine Vorlage ist
entweder ein Verzeichnis oder ein LhA-Archiv mit folgendem Aufbau:

|Eintrag|Bedeutung|
|---|---|
|`template.json`|Beschreibung der Vorlage (erforderlich)|
|`template.info`|Icon der Vorlage (optional)|
|`files/`|Dateien, die in das neue Projekt kopiert werden|

Am einfachsten gelingt der Einstieg mit der mitgelieferten Projektvorlage
&raquo;Vorlage für Sprout&laquo;, die ein fertiges Grundgerüst erzeugt.

### Die Beschreibung

Eine einfache `template.json` sieht so aus:

    {
      "version": 1,
      "kind": "project",
      "name": "Small program",
      "name[deutsch]": "Kleines Programm",
      "description": "A program with a Makefile.",
      "category": "C",
      "icon": { "type": "program" },
      "placeholders": [
        { "key": "NAME", "label": "Program name", "default": "{$PROJECT.ident}" },
        { "key": "CC", "label": "Compiler", "choices": ["vbcc", "gcc"] }
      ],
      "open": ["{$NAME}.c"]
    }

|Schlüssel|Bedeutung|
|---|---|
|`kind`|`project` für Projekte, `file` für einzelne Dateien|
|`name`, `description`, `category`|Angezeigte Texte; Übersetzungen mit der Sprache in eckigen Klammern|
|`icon`|Symbol: `generic`, `program`, `library`, `class`, `script` oder `document`|
|`placeholders`|Werte, die beim Anlegen abgefragt werden|
|`open`|Dateien, die TinyDev anschließend öffnet|
|`verbatim`|Muster für Dateien, die unverändert kopiert werden|

### Platzhalter

Platzhalter der Form `{$NAME}` werden in Dateinamen und in Textdateien
ersetzt. Neben den selbst definierten stehen immer zur Verfügung:

|Platzhalter|Wert|
|---|---|
|`{$PROJECT}`|Name des Projektes|
|`{$DRAWER}`|Name des Projektverzeichnisses|
|`{$AUTHOR}`, `{$AUTHORMAIL}`|Name und E-Mail-Adresse des Autors|
|`{$DATE}`, `{$YEAR}`|Aktuelles Datum (JJJJ-MM-TT) und Jahr|

Mit einem Zusatz lässt sich der Wert umformen: `{$NAME.upper}` und
`{$NAME.lower}` ändern die Schreibweise, `{$NAME.ident}` macht daraus einen
gültigen C-Bezeichner und `{$DATE.amiga}` liefert das Datum in der Form
TT.MM.JJJJ.

### Dateien nur bei bestimmten Werten

Eine Bedingung im Dateinamen entscheidet, ob die Datei kopiert wird. So wird
aus `Makefile{@CC=gcc}` die Datei `Makefile`, wenn als Compiler `gcc`
ausgewählt wurde; andernfalls wird sie ausgelassen.

### Ausprobieren

Vorlagen werden vom Shell-Programm [Sprout](11-reference/03-sprout.md)
verarbeitet und können damit direkt getestet werden:

    Sprout Work:MeineVorlage RAM:Test AUTHOR=Ich

Danach wird das Verzeichnis nach `Templates` kopiert. Beim nächsten Öffnen
des Dialogs *Neues Projekt* steht die Vorlage zur Auswahl.

## Eigene Parser

Für jede Sprache ist ein eigenes kleines Programm im Verzeichnis `parsers`
zuständig. Um eine weitere Sprache zu unterstützen, genügt es, einen passenden
Parser dorthin zu kopieren. Danach muss Scout neu gestartet oder das
Verzeichnis über das Scout-Fenster neu eingelesen werden.

Ein Parser wird ohne Argumente gestartet, liest Anfragen von der
Standardeingabe und schreibt die Antworten auf die Standardausgabe. Jede
Anfrage und jede Antwort ist ein JSON-Objekt in einer einzelnen Zeile. Es gibt
zwei Methoden:

|Methode|Antwort|
|---|---|
|`scout/describe`|Name, Sprachen, Dateiendungen, Fähigkeiten und Regeln für die Syntax-Hervorhebung|
|`scout/analyze`|Symbole, Probleme, Verweise und Farbinformationen einer Datei|

Zum Testen lassen sich die Anfragen in eine Datei schreiben und mit
der Shell umleiten:

    parsers/c_parser <anfragen.json >antworten.json

Eine Anfrage sieht zum Beispiel so aus:

    {"jsonrpc":"2.0","id":1,"method":"scout/describe"}

Schon ein Parser, der nur `scout/describe` sinnvoll beantwortet, bringt eine
Syntax-Hervorhebung für seine Sprache mit.

Beim Schreiben eines Parsers ist zu beachten:

- Er muss jede Anfrage beantworten, auch im Fehlerfall, und nach jeder Antwort
  den Ausgabepuffer leeren.
- Außer den Antworten darf nichts ausgegeben werden.
- Am Ende der Eingabe beendet er sich mit dem Rückgabewert 0.
- Er sollte nach wenigen Sekunden fertig sein und auf Ctrl-C reagieren.

Das vollständige Protokoll ist im
[Github-Projekt](https://github.com/andregewert/Amiga-TinyDev) in der Datei
`src/scout/docs/Scout-Protocol.md` beschrieben, das Format der Vorlagen in
`src/sprout/docs/Sprout.md`. Beide Dokumente sind auf Englisch.
