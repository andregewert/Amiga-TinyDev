# Editing Files

## General

Files can be opened and edited without creating a project first. Using the
built-in [project management](03-projects.md) is optional.

If the source analysis is switched on, TinyDev tries to recognise the file
type automatically, to provide syntax highlighting and other functions. If
the source analysis is switched off, all files are treated as *plain text*,
and extended functions such as the symbol list and the problem list are not
available.

If a file type was not recognised correctly, it can be set by hand in the
menu *File Type*. For the files of a project, TinyDev remembers this choice.

When a file is saved, its line endings (LF, CR or CRLF) stay as they were
when it was loaded. If another program changes an open file, TinyDev loads it
again. If the document has unsaved changes, TinyDev asks first.

## Important keyboard shortcuts

|Shortcut|Function|
|---|---|
|Amiga+N|New file|
|Amiga+O|Open a file|
|Amiga+S|Save the file|
|Amiga+W|Close the file|
|Amiga+Z, Amiga+Y|Undo, redo|
|Amiga+X, Amiga+C, Amiga+V|Cut, copy, paste|
|Amiga+A|Select all|
|Amiga+P|Comment or uncomment lines|
|Amiga+F, Amiga+G|Find, find next|
|Amiga+.|Go to line|
|Amiga+T|Go to definition|
|Amiga+H|Open included file|
|Amiga+U|Go back|
|Amiga+L|Complete|
|Amiga+B, Amiga+M|Set or remove a bookmark|
|Amiga+J, Amiga+K|Next, previous bookmark|
|Amiga+E, Amiga+R, Amiga+D|Build, run, debug the project|

A complete overview is given in the [menu reference](11-reference/01-menu.md).

## Commenting lines

*Edit / Comment Lines* turns the marked lines (or the line the cursor is in)
into comments. Calling it again reverses this. The file type determines which
comment characters are used. The function is therefore only available if the
source analysis is switched on and the language has comments.

## Bookmarks

Bookmarks can be set and removed with the menu, a keyboard shortcut or a mouse
click into the narrow margin left of the text. When lines are inserted or
deleted, they move along with the text.

The window *View / Bookmarks* lists the bookmarks of the current file, of all
open files or of the whole project. The bookmarks of a project are saved in
the project drawer and are available again the next time it is opened.

## Indentation and tabs

The tab size, indentation with spaces or tabs, automatic indentation, the
behaviour of the Tab key and the display of line numbers are set in
*Settings / File Types*. The values of *Standard (plain text)* apply to all
file types without settings of their own. Makefiles, for example, can thus be
indented with tabs, while all other files use spaces.

## Searching files

The search function can search the open file, *all* open files, or all files
of the project.

Regular expressions can be used optionally. Their syntax is that of the
*POSIX Extended Regular Expressions*.

Some examples:

|Expression|Finds|
|---|---|
|`[[:digit:]]+`|one or more digits (instead of `\d+`)|
|`^#include`|`#include` at the start of a line|
|`[[:space:]]+$`|white space at the end of a line|

Alternatives are separated by a vertical bar: `(Open|Close)Window` finds
`OpenWindow` and `CloseWindow`.

In the replacement text, `\0` stands for the whole match, `\1` to `\9` for the
subexpressions in parentheses and `\\` for a backslash. A match cannot extend
over several lines.

When project files are searched, the *File pattern* limits the files that are
searched. It uses the patterns of AmigaDOS, for example `#?.(c|h)`. The
matches are listed in the search window.

## Status line

The status line shows the following information (from left to right):

- Number of open documents
- Number of lines in the document shown
- Number of symbol definitions the parser found in the document shown
- Number of problems the parser found in the document shown
- Kind of indentation (spaces / tabs)
- File type set, or parser used
- Kind of line endings (LF, CR or CRLF)

In the lower right corner, a traffic light symbol shows the current state of
Scout:

- Green: Scout is ready and waits for commands
- Yellow: Scout is busy
- Red: Scout could not be started
- Grey: the use of Scout has been switched off in the settings
