# Git-Integration

Unter Einstellungen / Git kann eine experimentelle Unterstützung
für grundlegende Git-Funktionen eingeschaltet werden. Zu den 
unterstützten Funktionen gehören:

- Dateistatus im Verzeichnisbaum
- Commit, Fetch, Pull und Push
- Einfache Verlaufsanzeige
- Darstellung von Dateiänderungen
- Lokale Tags

Die Git-Integration erfolgt über
[am-git](https://aminet.net/package/dev/misc/am-git)
von Anders Kjeldsen.
am-git muss separat installiert werden.
Getestet wurde TinyDev mit am-git 0.12.1. Dabei handelt
es sich um ein frühes Release, das noch bestimmte
Einschränkungen hat. Insgesamt ist die Git-Integration
damit noch als experimentell zu betrachten.

Außerdem wird für ein brauchbares Arbeiten ein relativ
schneller Amiga und eine möglichst schnelle Festplatte
benötigt. Alleine das Executable von am-git ist immerhin
fast 5 MB groß!

## Einrichtung

Unter *Einstellungen / Git* wird die Integration eingeschaltet. Danach steht
das Menü *Git* zur Verfügung. Auf derselben Seite befinden sich folgende
Angaben:

|Einstellung|Bedeutung|
|---|---|
|Befehl|Pfad zu am-git; ohne Pfad wird es im Suchpfad gesucht|
|Name, E-Mail-Adresse|Werden als Autor in Commits eingetragen|
|Benutzername, Passwort oder Token|Zugangsdaten für den Server|
|ssh-Client|Externes Programm für Verbindungen über ssh|
|Zugänge pro Server|Unterschiedliche Zugangsdaten für mehrere Server|

Für Adressen mit `https` wird AmiSSL benötigt.

Identität und Zugangsdaten speichert TinyDev nicht in seinen eigenen
Einstellungen, sondern in den Umgebungsvariablen von am-git (`AM_GIT_...`).
Sie gelten damit auch in der Shell. **Achtung:** Passwörter und Tokens liegen
dort unverschlüsselt in `ENV:` und `ENVARC:`. Ein Token mit eingeschränkten
Rechten ist deshalb einem Passwort vorzuziehen.

Bei ssh muss die Verbindung zu einem neuen Server einmal in der Shell
hergestellt werden, um die Rückfrage nach der Vertrauenswürdigkeit zu
beantworten. Aus TinyDev heraus ist das nicht möglich.

## Ein Repository anlegen oder klonen

Ein neues Projekt kann bereits beim Anlegen als Repository initialisiert
werden. Für ein vorhandenes Projekt erledigt dies
*Git / Repository anlegen...*.

*Git / Repository klonen...* lädt ein Repository von einem Server in ein neues
Verzeichnis und öffnet es anschließend als Projekt.

## Dateistatus

Neue, vorgemerkte und geänderte Dateien sowie Dateien mit Konflikten werden im
Verzeichnisbaum farbig dargestellt. Die Farben lassen sich unter
*Einstellungen / Farben* ändern. Der aktuelle Zweig steht in der
Statuszeile. Nach Änderungen außerhalb von TinyDev hilft bei Bedarf
*Git / Status aktualisieren*.

## Änderungen committen

Das Fenster *Git / Commit...* listet alle geänderten Dateien auf. Ausgewählte
Dateien werden Teil des Commits. *Änderungen zeigen...* stellt die
Unterschiede zum letzten Commit dar. Zu beachten ist:

- Nur gespeicherte Änderungen werden berücksichtigt.
- Die Commit-Nachricht ist einzeilig.

## Fetch, Pull und Push

Diese Funktionen benötigen ein Remote namens `origin`, dessen Adresse
in den [Projekteinstellungen](03-projects.md) auf der Seite *Git* eingetragen
wird. Sie laufen im Hintergrund, die Meldungen von am-git erscheinen
im Ausgabefenster. Vor einem *Pull* werden die offenen Dokumente
gespeichert und danach bei Bedarf neu geladen. Das Ende dieser Vorgänge kann
TinyDev auf Wunsch [melden](06-misc.md#benachrichtigungen).

## Konflikte lösen

Wurden dieselben Stellen einer Datei auf beiden Seiten geändert, entsteht ein
Konflikt:

1. *Git / Konflikte lösen...* aufrufen und die betroffene Datei öffnen.
2. Die mit `<<<<<<<`, `=======` und `>>>>>>>` markierten Stellen
   bereinigen und die Datei speichern.
3. Die Datei *als gelöst markieren*.
4. Sind alle Konflikte gelöst, den Merge mit *Commit...* abschließen.

## Zweige

Im Fenster *Git / Zweige...* können Zweige angelegt, gewechselt, gelöscht und
in den aktuellen Zweig gemergt werden. Zum Wechseln und Mergen müssen alle
Änderungen gespeichert und committet sein.

**Vorsicht:** am-git 0.12.1 kann beim Wechsel unversionierte Dateien löschen,
auch `.info`-Dateien. TinyDev warnt vorher, falls solche Dateien vorhanden
sind.

## Verlauf und Tags

*Git / Verlauf...* zeigt die letzten 200 Commits mit den jeweils geänderten
Dateien und deren Unterschieden. Dort lassen sich auch Tags setzen und
löschen. Diese bleiben lokal, weil am-git keine Tags zum Server
übertragen kann.
