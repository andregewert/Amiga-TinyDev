# Scout

`TinyDev-Scout` is a commodity that analyses source texts for editors. It starts
the parsers in the drawer `parsers` (small, independent programs for the
individual languages), keeps their results and answers requests through the ARexx
port `TINYDEV_SCOUT`, as JSON.

Some of its ideas come from the *Language Server Protocol*. However, Scout is not
compatible with it.

## Scout's window

The hotkey Ctrl+Alt+S, the program *Exchange* or starting Scout again opens its
window. It shows the current state, the sessions and the parsers found. From
here, sessions can be closed, the drawer of the parsers read again, parsers that
were switched off activated again, and Scout can be quit.

## Tool types

The following can be given as tool types of the icon or as arguments of the same
names in the Shell:

|Tool type|Default|Meaning|
|---|---|---|
|`TEMPDIR`|`T:`|Drawer for temporary files|
|`PARSERS`|`PROGDIR:Parsers`|Drawer of the parsers|
|`TIMEOUT`|`10`|Seconds a parser may take per file|
|`MINFREE`|`1024`|Free memory in KB below which unused sessions are closed (0: never)|
|`CX_POPKEY`|`ctrl alt s`|Hotkey that opens the window|
|`CX_POPUP`|`NO`|`YES` opens the window at the start|
|`CX_PRIORITY`|`0`|Priority of the commodity|

## ARexx commands

The arguments are given as with AmigaDOS commands, paths with spaces in quotes.
Upper and lower case do not matter.

On success, `RC` is 0 and `RESULT` contains the answer. The script needs
`OPTIONS RESULTS` for this. Lines and columns count from 1.

### Sessions

A session covers a project. Without a session, only single files can be
examined.

|Command|Arguments|Function|
|---|---|---|
|`OPEN`|`PROJECT/A,INCLUDE/M`|Opens a session and returns its number|
|`CLOSE`|`SESSION/N/A`|Closes a session|
|`INCLUDE`|`SESSION/N/A,PATHS/M,CLEAR/S`|Sets the include drawers|
|`ERROR`|`SESSION/K/N`|Returns the number and text of the last error|

### Files

|Command|Arguments|Function|
|---|---|---|
|`ANALYZE`|`SESSION/K/N,FILE/A,TEXT/K,VERSION/K/N,LANG/K`|Analyses a file; `TEXT` names a file with the state not saved yet|
|`FORGET`|`SESSION/K/N,FILE/A`|Discards the results of an unsaved state|
|`SYMBOLS`|`SESSION/K/N,FILE/K,NAME/K,TO/K`|Symbols of a file or the project, filtered by a pattern with `NAME`|
|`DIAGNOSTICS`|`SESSION/K/N,FILE/K,TO/K`|Problems of a file or the project|
|`TOKENS`|`SESSION/K/N,FILE/A,TO/K`|Colour information for syntax highlighting|
|`DEFINITION`|`SESSION/K/N,FILE/A,LINE/N/A,COLUMN/N/A,NAME/K`|Finds the definition of a name|
|`COMPLETE`|`SESSION/K/N,FILE/A,LINE/N/A,COLUMN/N/A,PREFIX/K,MAX/K/N`|Suggestions for completion|
|`REFERENCE`|`SESSION/K/N,FILE/A,LINE/N/A,COLUMN/N/A`|Finds the file behind an include or link|

An ARexx result may be at most 65535 characters long. For larger answers, `TO`
names a file into which Scout writes the result.

### Languages and parsers

|Command|Arguments|Function|
|---|---|---|
|`LANGUAGES`||Lists the supported languages|
|`LANGUAGE`|`SESSION/K/N,FILE/A,SET/K,TEXT/S,AUTO/S`|Returns or changes the language of a file|
|`SYNTAX`|`LANG/A,TO/K`|Rules for the syntax highlighting of a language|
|`REGISTER`|`EXTENSION/A,PARSER/A`|Assigns a parser to a file extension|
|`RESCAN`||Reads the drawer of the parsers again|

### Scout itself

|Command|Arguments|Function|
|---|---|---|
|`STATUS`|`SESSION/K/N`|State, version, parsers and queue|
|`SHOW`||Opens the window|
|`QUIT`||Quits Scout|

### Error numbers

If there is an error, `RC` is 10 and `RC2` contains one of the following numbers:

|RC2|Meaning|
|---|---|
|1|Invalid arguments|
|2|Unknown session|
|3|Result too large for ARexx, use `TO`|
|4|No parser for this file or language|
|5|The parser failed or Scout is disabled|
|6|File not found or not readable|
|7|Replaced by a newer request|
|8|Not enough memory|
|9|The parser does not support this function|

You can find an example script in
[Scout as a component](../10-components/03-scout.md).
