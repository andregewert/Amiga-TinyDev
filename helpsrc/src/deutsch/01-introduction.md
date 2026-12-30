# Einführung

TinyDev ist eine einfache Entwicklungsumgebung für Programmierer unter
AmigaOS 3.2, gebaut mit ReAction.

## Anforderungen

TinyDev benötigt AmigaOS 3.2. Auf älteren Systemversionen funktioniert
TinyDev nicht. Getestet wurde es ausschließlich auf AmigaOS 3.2.3.

Für die Icons in der Symbolleiste wird [AISS](http://aminet.net/package/util/misc/aiss46)
oder [AISS Classic](http://aminet.net/package/util/misc/aissclassic)
benötigt. Ohne AISS funktioniert TinyDev, zeigt in der Symbolleiste aber keine
Bilder an.

Der `HelpViewer` benutzt die ReAction-Klasse `html.gadget`. Sie wird mit
TinyDev ausgeliefert und muss nicht separat installiert werden. Wer die
Hilfeseiten mit Truetype-Schriften anzeigen möchte, benötigt zusätzlich
`htmlttf.gadget` aus dem Paket
[html_gadget](http://aminet.net/package/dev/gui/html_gadget).

Sollen Internet-Links aus dem `HelpViewer` geöffnet werden, ist dafür
[OpenURL](http://aminet.net/package/comm/www/OpenURL-7.18) erforderlich.

TinyDev selbst enthält keine Compiler, keine Build-Werkzeuge und keinen
Debugger. Diese Werkzeuge müssen separat installiert werden.
Andererseits bringt TinyDev bereits fertige Projektvorlagen für einige
Compilersysteme mit, sodass bei Vorhandensein dieser Systeme direkt
*losgelegt* werden kann.

## Installation

Die Installation erfolgt über das beiliegende Installer-Skript. Alle
Bestandteile landen in einem gemeinsamen Verzeichnis; Assigns oder Änderungen
an der `user-startup` sind nicht notwendig. Zum Deinstallieren genügt es,
dieses Verzeichnis zu löschen. Lediglich die mitgelieferten Schriften und
eine Kopie von `mdtohtml` werden auf Wunsch zusätzlich nach `FONTS:`
bzw. `C:` kopiert.

Für ein Update wird bei der Installation einfach dasselbe Ziel noch einmal
ausgewählt. Die Einstellungen bleiben dabei erhalten.

## Erste Schritte

1. Unter *Projekt / Einstellungen... / Projektvorgaben* den eigenen Namen
   und das Verzeichnis für neue Projekte eintragen.
2. Über *Projekt / Neues Projekt...* ein Projekt aus einer Vorlage anlegen,
   zum Beispiel &raquo;Hallo Welt&laquo;, und dabei den installierten
   Compiler auswählen.
3. Das Projekt mit Amiga+E erstellen und mit Amiga+R ausführen.

Mehr dazu steht unter [Projektverwaltung](03-projects.md). Alle Menüpunkte
sind in der [Referenz](11-reference/01-menu.md) aufgeführt.
