# TODO

Geplante Erweiterungen von TinyDev und den zugehörigen Projekten, in der vorgeschlagenen
Reihenfolge. In Klammern steht das Projekt, wenn es nicht (nur) TinyDev ist.

## 1. Kleinigkeiten

- [x] **Anpassung an E-VO 3.10.0**
  - E-Parser: Variablen `exceptionline` und `exceptionsrc`; das Format der Module (`.m`) ist gleich
    geblieben.
  - Vorlage AmigaE: Debug-Build mit `DEBUGLINENOS`, neuer Befehl „Memory check“ mit `MEMDEBUG`
- [x] **Desktop-Datei für TinyDev (optional)**: Der Installer schreibt sie auf Wunsch nach
  `SYS:S/Applications` (Startmenü von BenchBar, AppDb), mit Kategorie und Dateitypen.
- [x] **Desktop-Datei für den HelpViewer (optional)** (Amiga-HelpViewer): ebenso
- [x] **Template für BenchBar-Applets**: C-Projekt nach `HelloApplet.c`, mit `benchbar_client.c` und
  den Headern aus Amiga-BenchBar
- [x] **Template für Desktop-Dateien**: Dateivorlage mit allen Schlüsselwörtern, in Kommentaren erklärt

## 2. Benachrichtigungen

Gemeinsame Grundlage: ein Modul, das das Ende eines Build- oder Git-Laufs meldet, mit
Einstellungen, wohin und wann (z. B. nur bei Fehlern oder nur nach längeren Läufen).

- [x] **Per Herald**: ARexx-Nachricht an den Port `HERALD`; Doppelklick holt TinyDev nach vorn
- [x] **Per PixooLib**: Ergebnis auf dem Pixoo über `PixooCtl`, in einem eigenen Skript, damit das
  Netzwerk den Editor nicht aufhält; danach kehrt das Display zum vorherigen Kanal zurück

## 3. Hilfe

- [ ] **mdtoguide** (Amiga-Kickdown): gibt einen Verzeichnisbaum mit Markdown-Dateien als AmigaGuide
  aus, Gegenstück zu `mdtohtml`. Danach in TinyDev das Submodule nachziehen und das Programm in der
  Vorlage HelpProject anbieten.
- [ ] **Einfache Suchfunktion im HelpViewer** (Amiga-HelpViewer): Suche über alle Hilfeseiten mit
  Trefferliste. Treffer in der Seite hervorzuheben, geht erst mit einer Erweiterung von
  html.gadget, das bisher keine Suche hat.
