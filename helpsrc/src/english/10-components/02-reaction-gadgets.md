# ReAction Gadgets

TinyDev itself comes with two ReAction gadgets. They are installed in the program
drawer, but can also be copied into your own applications or installed globally
(`sys:classes/gadgets`).

## Folder tree: dirtree.gadget
This gadget is used by TinyDev to show the structure of the project, and also by
the HelpViewer, which shows its table of contents with it. Among other things,
its use in the HelpViewer demonstrates how a hook can show other titles instead
of the actual file names.

The superclass is `listbrowser.gadget`. The gadget reads drawers only when they
are expanded, draws its own symbols and watches the drawers shown for changes.
The most important attributes:

|Attribute|Meaning|
|---|---|
|`DIRTREE_Root`|Drawer whose contents are shown|
|`DIRTREE_HideIcons`|Hide `.info` files|
|`DIRTREE_Pattern`|AmigaDOS pattern of the files shown|
|`DIRTREE_HideEmpty`|Hide drawers without matching files|
|`DIRTREE_Sort`|Order: drawers first, or natural order|
|`DIRTREE_NameHook`|Hook for the names shown|
|`DIRTREE_PenHook`|Hook for the text colour of the entries|
|`DIRTREE_SelectedPath`|Path of the selected entry|

File access is not allowed while Intuition processes input. The gadget therefore
only reports *that* something has happened. The application starts the actual work
itself after each `WMHI_GADGETUP`:

    ULONG ev = DIRTREE_EV_NONE;
    SetGadgetAttrs((struct Gadget *)tree, window, NULL,
                   DIRTREE_HandleEvent, TRUE, TAG_END);
    GetAttr(DIRTREE_Event, tree, &ev);
    if (ev == DIRTREE_EV_ACTIVATE) {
        STRPTR path = NULL;
        GetAttr(DIRTREE_ActivePath, tree, (ULONG *)&path);
        /* open the file */
    }

For automatic updates, the application also waits for the signals in
`DIRTREE_SignalMask` and then sets `DIRTREE_Refresh` to `DIRTREE_RF_CHANGED`.

## Editor minimap: minimap.gadget
This gadget shows the text of a `texteditor.gadget` scaled down and highlights the
visible part. It draws in a process of its own, so the application stays
responsive even with long texts.

|Attribute|Meaning|
|---|---|
|`MINIMAP_TextEditor`|The editor whose text is shown|
|`MINIMAP_ColorHook`|Hook that colours the lines|
|`MINIMAP_TextChanged`|Tells the gadget that the text has changed|
|`MINIMAP_Update`|Show the finished picture and draw it again if necessary|
|`MINIMAP_SignalMask`|Signals the application has to wait for|
|`MINIMAP_Top`|Line the editor should scroll to|

The gadget does not notice changes in the editor by itself. The application
therefore sets `MINIMAP_TextChanged` after every change of the text, and
`MINIMAP_Update` after processing input and when a signal arrives.

Before the editor is disposed of, `MINIMAP_TextEditor` has to be set to `NULL`.

## Showing HTML: html.gadget

The HTML gadget is not part of the TinyDev project, but comes from a
[project](http://github.com/andregewert/Amiga-HTML-Gadget) of its own.
It is used by the `HelpViewer`, so its variant for bitmap fonts comes with
TinyDev. The TrueType variant `htmlttf.gadget`, the documentation and examples
are included in the separate
[package](http://aminet.net/package/dev/gui/html_gadget).

## Using them in your own programs

The header files `gadgets/dirtree.h` and `gadgets/minimap.h` are found in the
[GitHub project of the gadgets](https://github.com/andregewert/Amiga-ReAction-Gadgets)
in the drawer `include`. They also contain the complete description of all
attributes. The gadgets are under the MIT License and may be passed on with your
own programs.
