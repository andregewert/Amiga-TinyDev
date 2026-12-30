# Projektverwaltung

TinyDev betrachtet grundsätzlich jedes Verzeichnis als Projekt,
d. h. jedes existierende Verzeichnis kann *als Projekt* geöffnet
werden. Es müssen keine TinyDev-spezifischen Projektdateien vorhanden
sein. Allerdings legt TinyDev (ungefragt) einen Unterordner
`.tinydev` und bestimmte Dateien an, wenn projektbezogene Einstellungen
(wie bspw. Lesezeichen) gespeichert werden.

Sobald ein Verzeichnis bzw. Projekt geöffnet worden ist, zeigt der
Verzeichnisbaum den zugehörigen Inhalt an, wobei standardmäßig `.info`-Dateien
ausgeblendet werden. Außerdem steht nun der Menüpunkt
*Projekt / Projekteinstellungen* zur Verfügung.

## Ein neues Projekt anlegen

Über den Menüpunkt *Projekt / Neues Projekt...* wird der Dialog für die
Erstellung eines neuen Projektes geöffnet. Der Dialog erlaubt die Auswahl
einer Projektvorlage einschließlich der Auswahl eines Zielverzeichnisses.

Ist die Git-Integration eingeschaltet, lässt sich auf Wunsch das anzulegende
Projektverzeichnis als Git-Repository initialisieren.

Auf der zweiten Dialogseite werden - abhängig von der Vorlage - verschiedene
Optionen abgefragt.

Folgende Projektvorlagen werden mitgeliefert:

|Vorlage|Inhalt|
|---|---|
|Hallo Welt|Kleines C-Programm für die Shell (vbcc, gcc oder SAS/C)|
|ReAction-Anwendung|C-Programm mit ReAction-Oberfläche|
|Commodity-Programm|Commodity in C|
|Shared Library|Eigene Amiga-Bibliothek|
|ReAction-Gadget-Klasse|Eigene Gadget-Klasse|
|Assembler-Programm|68k-Assembler|
|AmigaE-Programm|Programm in AmigaE|
|Free-Pascal-Programm|Programm in Free Pascal|
|ACE-BASIC-Programm|Programm in ACE BASIC|
|ARexx-Skript|Skript in ARexx|
|Applet für BenchBar|Kleines C-Programm mit einem Symbol neben der Uhr von BenchBar|
|Hilfeseiten|Hilfeseiten in Markdown für den [HelpViewer](10-components/01-helpviewer.md) oder als AmigaGuide-Datei|
|Vorlage für Sprout|Grundgerüst für [eigene Vorlagen](07-extending-tinydev.md)|

Beim AmigaE-Programm kann zwischen E-VO und dem klassischen EC gewählt werden.
Mit E-VO steht im Menü *Erstellen* zusätzlich der Befehl *Memory check* bereit.
Er erzeugt eine Programmversion, die nicht freigegebenen Speicher auflistet.

Name und E-Mail-Adresse des Autors sowie das übliche Verzeichnis für neue
Projekte lassen sich unter *Einstellungen / Projektvorgaben* hinterlegen und
werden dann vorgeschlagen.

## Neue Dateien aus Vorlagen

Auch für einzelne Dateien gibt es Vorlagen, etwa für ein C-Modul mit
Header-Datei, ein Makefile oder eine Aminet-Readme. Sie werden über
*Projekt / Neue Datei aus Vorlage...* angelegt.

Die Vorlage &raquo;Desktop-Datei&laquo; beschreibt ein Programm für Startmenüs
und Docks wie BenchBar. Die Datei gehört nach `SYS:S/Applications`. Alle
möglichen Schlüsselwörter sind als Kommentare enthalten und dort erklärt.

## Der Verzeichnisbaum

Ein Doppelklick auf eine Datei öffnet diese im Editor, ein Doppelklick auf
ein Verzeichnis klappt es auf oder zu. Änderungen, die andere Programme
im Projektverzeichnis vornehmen, werden automatisch übernommen, sofern
das Dateisystem dies unterstützt. Ansonsten hilft der Menüpunkt
*Projekt / Verzeichnisbaum / Aktualisieren*.

Mit den kleinen Schaltflächen über dem Baum (und im Menü
*Projekt / Verzeichnisbaum*) lassen sich Dateien und Verzeichnisse
anlegen, umbenennen und löschen. Zugehörige `.info`-Dateien
werden dabei mit umbenannt bzw. gelöscht. Vor dem Löschen erfolgt eine
Rückfrage.

## Projekteinstellungen

Im Dialog *Projekteinstellungen* (Menü: Projekt / Projekteinstellungen...)
stehen folgende Einstellungen zur Verfügung:

### Projektname

Der Projektname kann von Vorlagen ausgewertet werden und wird von TinyDev
im *AppIcon* angezeigt, wenn die Anwendung ikonifiziert wird.

### Erstellen, Ausführen, Debuggen

Die Einstellungen für diese drei Funktionen gleichen sich - der Unterschied
liegt darin, dass jede der drei Aktionen einen eigenen Befehl in Symbolleiste,
im Menü und in den Tastaturkürzeln besitzt.

Für jede Aktion können AmigaDOS-Befehle hinterlegt werden, die beim Auslösen
der Aktion ausgeführt werden. Mehrere Befehle müssen in jeweils einer
einzelnen Zeile notiert werden. Die mitgelieferten Projektvorlagen liefern
gute Beispiele für mögliche Skripte.

Es können jeweils mehrere Befehle für die Aktionen definiert werden und
jeweils ein Standardwert festgelegt werden. Für die Aktion &raquo;Erstellen&laquo;
ist es beispielsweise üblich, zwischen Release Build und Debug Build zu
unterscheiden. Ein schneller Wechsel zwischen den Einträgen ist über das
Menü *Erstellen* möglich.

In den Befehlen können folgende Platzhalter verwendet werden:

|Platzhalter|Bedeutung|
|---|---|
|`{project}`|Projektverzeichnis|
|`{file}`|Aktives Dokument mit vollständigem Pfad|
|`{base}`|Wie `{file}`, aber ohne Dateiendung|
|`{tinydev}`|Programmverzeichnis von TinyDev, z. B. `{tinydev}mdtohtml`|

Können in einem Pfad Leerzeichen vorkommen, muss der Platzhalter in
Anführungszeichen stehen: `"{file}"`.

Der Befehl für *Erstellen* läuft im Hintergrund. Seine Ausgaben erscheinen
im Ausgabefenster (*Ansicht / Ausgabefenster*), über das er sich auch
abbrechen lässt. Ein Doppelklick auf eine Fehlermeldung des Compilers öffnet
die betroffene Datei an der entsprechenden Zeile. Dies funktioniert
mit den Meldungen von gcc, vbcc, vasm, BAsm, SAS/C, Free Pascal und AmigaE.
Die Befehle für *Ausführen* und *Debuggen* werden dagegen in einem eigenen
Konsolenfenster gestartet.

Dauert das Erstellen länger, kann TinyDev das Ende
[melden](06-misc.md#benachrichtigungen), während in einem anderen Programm
gearbeitet wird.

### Include-Verzeichnisse

An dieser Stelle können (und sollten!) Include-Verzeichnisse hinterlegt
werden, die außerhalb des Projektes liegen und zusätzlich von Scout
ausgewertet werden sollen, um bspw. Vorschläge für die Code-Vervollständigung
machen zu können.

Bei C-Projekten ist es sinnvoll, hier die Compiler-spezifischen
Include-Verzeichnisse sowie das Verzeichnis `Include_H` des NDK zu
hinterlegen. Zu beachten ist, dass die Quelltext-Analyse des NDK-Verzeichnisses
auf langsamen Amigas eine Weile dauern kann.

Bei E-Projekten sollte hier das Modulverzeichnis hinterlegt werden.
Der E-Parser extrahiert auch aus kompilierten Modulen die Symboldefinitionen,
die dann für die Code-Vervollständigung zur Verfügung stehen.

### Git

Diese Seite ist nur vorhanden, wenn die [Git-Integration](05-git.md)
eingeschaltet und das Projekt ein Git-Repository ist. Hier wird die Adresse
des Remotes `origin` eingetragen, die für *Fetch*, *Pull* und *Push*
verwendet wird.

## Wo werden die Projektdaten gespeichert?

TinyDev legt die Daten im Unterverzeichnis `.tinydev` des Projektes ab:

- `project.json` enthält die Projekteinstellungen. Diese Datei enthält nichts
  Persönliches und kann mit dem Projekt weitergegeben werden.
- `bookmarks.json` enthält die Lesezeichen.

Beide Dateien können auch von Hand bearbeitet werden. Der Aufbau ist unter
[Einstellungsdateien](11-reference/04-settings-files.md) beschrieben.
