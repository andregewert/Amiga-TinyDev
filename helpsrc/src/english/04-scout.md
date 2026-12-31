# Analysis Functions

Besides syntax highlighting, the source analysis offers further functions:
it recognises the definitions of symbols, finds (simple) errors in the
source text, completes names in the editor and jumps to definitions or
included files.

The analysis is done by Scout, a commodity. TinyDev starts it automatically
when it is needed, so there is no need to copy it into the drawer
`WBStartup` (starting it with the Workbench would rarely be useful).

The analysis can be switched off in *Settings / Advanced*. The traffic light
at the right of the status line shows its current state: green (ready),
yellow (working), red (Scout could not be started) or off.

## Supported languages

- C
- Assembler (68k, Motorola syntax)
- AmigaE
- Free Pascal
- ACE BASIC
- ARexx
- AmigaDOS scripts
- Installer scripts
- Makefiles
- HTML and XML
- Markdown
- AmigaGuide
- JSON

Further languages can be added with parsers of your own.

## Syntax highlighting

Comments, strings and keywords are coloured at once while you type. The names
of types, functions, macros and variables follow after a short pause in
typing, as Scout has to analyse the source text for them first. The colours
are set in *Settings / Colours*.

## Symbol list

The window *View / Symbol List* shows the definitions found in the current
file or in the whole project, for example functions, structures and macros,
or the headings of Markdown and HTML files. The list can be filtered by name
and kind. *Go to* jumps to the place in the source text.

## Problem list

The window *View / Problem List* lists the places where a parser suspects an
error. In the editor they are also marked in the left margin.

The parsers do not replace a compiler: they check the source text only
superficially and are far from finding every error. In rare cases they also
report a problem where there is none.

## Navigation

- *Go to Definition* (Amiga+T) jumps to the definition of the name at the
  cursor. If there are several definitions, each further call goes to the
  next one.
- *Open Included File* (Amiga+H) opens the file that is included or linked
  in the current line.
- *Go Back* (Amiga+U) returns to the previous place, also in another file.

For definitions in the system's include files to be found, their drawers have
to be entered in the [project settings](03-projects.md).

## Completion

*Complete* (Amiga+L) opens a list of matching names at the cursor. It contains
local variables, symbols of the file and the project, keywords and other
words of the current document.

|Key|Effect|
|---|---|
|Cursor up, Cursor down|Select an entry|
|Return, Tab|Insert the entry|
|Esc|Close the list|
|Typing on, Backspace|Narrow or widen the selection|

Below the list, the full declaration of the selected entry is shown. There is
no selection by context, for example only the fields of a structure after
`->`.

## Scout's window and tool types

Ctrl+Alt+S, the program *Exchange* or starting Scout again opens its window.
It shows the current state, the sessions and the parsers found.

The following settings can be given as tool types of the icon of
`TinyDev-Scout`, or as Shell arguments of the same names:

|Tool type|Default|Meaning|
|---|---|---|
|`TEMPDIR`|`T:`|Drawer for temporary files|
|`PARSERS`|`PROGDIR:Parsers`|Drawer of the parsers|
|`TIMEOUT`|`10`|Seconds a parser may take per file|
|`MINFREE`|`1024`|Free memory in KB below which unused sessions are closed (0: never)|
|`CX_POPKEY`|`ctrl alt s`|Hotkey that opens the window|
|`CX_POPUP`|`NO`|`YES` opens the window at the start|
|`CX_PRIORITY`|`0`|Priority of the commodity|

Other programs can use Scout, too: its ARexx port `TINYDEV_SCOUT` answers in
JSON.
