# ReAction-Gadgets

TinyDev selbst bringt zwei ReAction-Gadgets mit, die zwar
im Programmverzeichnis installiert werden, aber auch in eigene
Anwendungen kopiert oder auch global (`sys:classes/gadgets`)
installiert werden können.

## Verzeichnisbaum: dirtree.gadget
Dieses Gadget wird sowohl von TinyDev verwendet, um die Projektstruktur
darzustellen, als auch von HelpViewer, der damit das Inhaltsverzeichnis
anzeigt. Die Verwendung in HelpViewer demonstriert unter anderem, wie 
statt der tatsächlichen Dateinamen über einen Hook auch andere Titel
dargestellt werden können.

Die Superklasse ist `listbrowser.gadget`. Das Gadget liest Verzeichnisse erst
beim Aufklappen ein, zeichnet eigene Symbole und beobachtet die angezeigten
Verzeichnisse auf Änderungen. Die wichtigsten Attribute:

|Attribut|Bedeutung|
|---|---|
|`DIRTREE_Root`|Verzeichnis, dessen Inhalt angezeigt wird|
|`DIRTREE_HideIcons`|`.info`-Dateien ausblenden|
|`DIRTREE_Pattern`|AmigaDOS-Muster der angezeigten Dateien|
|`DIRTREE_HideEmpty`|Verzeichnisse ohne passende Dateien ausblenden|
|`DIRTREE_Sort`|Sortierung: Verzeichnisse zuerst oder natürliche Reihenfolge|
|`DIRTREE_NameHook`|Hook für die angezeigten Namen|
|`DIRTREE_PenHook`|Hook für die Textfarbe der Einträge|
|`DIRTREE_SelectedPath`|Pfad des ausgewählten Eintrags|

Dateizugriffe sind während der Eingabeverarbeitung von Intuition nicht
erlaubt. Deshalb meldet das Gadget nur, *dass* etwas passiert ist. Die
Anwendung stößt die eigentliche Arbeit nach jedem `WMHI_GADGETUP` selbst an:

    ULONG ev = DIRTREE_EV_NONE;
    SetGadgetAttrs((struct Gadget *)tree, window, NULL,
                   DIRTREE_HandleEvent, TRUE, TAG_END);
    GetAttr(DIRTREE_Event, tree, &ev);
    if (ev == DIRTREE_EV_ACTIVATE) {
        STRPTR path = NULL;
        GetAttr(DIRTREE_ActivePath, tree, (ULONG *)&path);
        /* Datei öffnen */
    }

Für die automatische Aktualisierung wartet die Anwendung zusätzlich auf die
Signale aus `DIRTREE_SignalMask` und setzt dann `DIRTREE_Refresh` auf
`DIRTREE_RF_CHANGED`.

## Editor-Minimap: minimap.gadget
Dieses Gadget stellt den Text eines `texteditor.gadget` verkleinert dar und
hebt den sichtbaren Bereich hervor. Gezeichnet wird in einem eigenen Prozess,
sodass die Anwendung auch bei langen Texten bedienbar bleibt.

|Attribut|Bedeutung|
|---|---|
|`MINIMAP_TextEditor`|Der Editor, dessen Text angezeigt wird|
|`MINIMAP_ColorHook`|Hook, der die Zeilen einfärbt|
|`MINIMAP_TextChanged`|Mitteilung, dass sich der Text geändert hat|
|`MINIMAP_Update`|Fertiges Bild anzeigen und bei Bedarf neu zeichnen|
|`MINIMAP_SignalMask`|Signale, auf die die Anwendung warten muss|
|`MINIMAP_Top`|Zeile, zu der der Editor scrollen soll|

Das Gadget bemerkt Änderungen im Editor nicht von selbst. Die Anwendung setzt
deshalb `MINIMAP_TextChanged` nach jeder Textänderung und `MINIMAP_Update`
nach jeder Verarbeitung von Eingaben sowie beim Eintreffen eines Signals.

Bevor der Editor freigegeben wird, muss `MINIMAP_TextEditor` auf `NULL`
gesetzt werden.

## HTML-Anzeige: html.gadget

Das HTML-Gadget ist nicht Bestandteil des TinyDev-Projektes,
sondern stammt aus einem eigenen
[Projekt](http://github.com/andregewert/Amiga-HTML-Gadget).
Es wird vom `HelpViewer` verwendet und deshalb in der Variante für
Bitmap-Schriften mit TinyDev ausgeliefert. Die Truetype-Variante
`htmlttf.gadget`, die Dokumentation und Beispiele sind im eigenständigen
[Paket](http://aminet.net/package/dev/gui/html_gadget) enthalten.

## Verwendung in eigenen Programmen

Die Header-Dateien `gadgets/dirtree.h` und `gadgets/minimap.h` liegen im
[Github-Projekt der Gadgets](https://github.com/andregewert/Amiga-ReAction-Gadgets)
im Verzeichnis `include`. Sie enthalten auch die vollständige Beschreibung aller Attribute.
Die Gadgets stehen unter der MIT-Lizenz und dürfen mit eigenen Programmen
weitergegeben werden.
