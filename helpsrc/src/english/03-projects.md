# Project Management

TinyDev treats every drawer as a project, i.e. any existing drawer can be
opened *as a project*. No TinyDev-specific project files are needed.
However, TinyDev creates (without asking) a drawer `.tinydev` and certain
files in it when it saves settings that belong to the project (such as
bookmarks).

Once a drawer or project has been opened, the folder tree shows its
contents; `.info` files are hidden by default. The menu item
*Project / Project Settings* is now available as well.

## Creating projects

The menu item *Project / New Project...* opens the window for creating a new
project. There you choose a project template and the target drawer.

If the git integration is switched on, the new project drawer can be made a git
repository as well.

The second page of the window asks for various options, depending on the
template.

The following project templates are included:

|Template|Contents|
|---|---|
|Hello World|Small C program for the Shell (vbcc, gcc or SAS/C)|
|ReAction application|C program with a ReAction user interface|
|Commodity program|Commodity in C|
|Shared library|Your own Amiga library|
|ReAction gadget class|Your own gadget class|
|Assembler program|68k assembler|
|AmigaE program|Program in AmigaE|
|Free Pascal program|Program in Free Pascal|
|ACE BASIC program|Program in ACE BASIC|
|ARexx script|Script in ARexx|
|Applet for BenchBar|Small C program with a symbol beside the clock of BenchBar|
|Help pages|Help pages in Markdown for the [HelpViewer](06-misc.md) or as an AmigaGuide file|
|Template for Sprout|Framework for your own templates|

For the AmigaE program you can choose between E-VO and the classic EC. With
E-VO, the *Build* menu also offers the command *Memory check*. It makes a version
of the program that lists memory that was never freed.

The author's name and e-mail address and the usual drawer for new projects can
be set under *Settings / Project Defaults* and are then suggested.

## New files from templates

There are templates for single files, too, for example for a C module with its
header file, a Makefile or an Aminet readme. They are created with
*Project / New File from Template...*.

The template &raquo;Desktop file&laquo; describes a program for start menus and
docks such as BenchBar. The file belongs in `SYS:S/Applications`. It contains
all possible keys as comments, with explanations.

## Project settings

The project settings offer the following settings:

### Build, Run, Debug
...

If building takes longer, TinyDev can [report](06-misc.md#notifications) its end
while you are working in another program.

### Include drawers
...

### Git
...

## Sprout

`Sprout` creates a project from a template: it makes the project drawer,
copies the template's files and fills in placeholders (`{$NAME}`) in file
names and texts; files can depend on a value (e.g. a Makefile per
compiler). A file template copies its files into an existing
drawer instead. Templates are LhA archives (`<name>.lha`) or drawers in
`Templates/`.

    Sprout <template> <project drawer> [KEY=value ...] [VALUES <file>] [DIR <drawer>] [FORCE] [QUIET]
    Sprout LIST [DIR <drawer>]
    Sprout <template> INFO [ICON <file>]

For example `Sprout HelloWorld Work:Hello AUTHOR=Me`; keys may be written
in any case, and `PROJECT=<name>` names the project (otherwise it is named
after its drawer).

## Bookmarks file

The bookmarks of a project are kept in `.tinydev/bookmarks.json` in the
project directory, a file you may edit by hand (JSON, ISO-8859-1; `line`
counts from 1, `text` finds the line again after changes outside TinyDev):

    {
      "version": 1,
      "bookmarks": [
        { "file": "src/ui.c", "line": 99, "text": "void tree_handle_event(EditorApp *app)" }
      ]
    }

## Project file

The project settings are kept in `.tinydev/project.json` in the project
directory, a file you may edit by hand and keep with the project (JSON,
ISO-8859-1). `name` is the project's name, shown by the icon of the
iconified TinyDev (otherwise the directory's name). Each action has a list of commands; `command` is a Shell
command line or a list of lines run as a script, `name` and `dir` (relative
to the project) are optional, `default` marks the command the action runs.
`include` lists drawers with headers (relative to the project or absolute,
e.g. the NDK's) that TinyDev-Scout indexes for Go to Definition and
completion. `{file}`, `{base}` (without extension) and `{project}` are
replaced with the active document and the project directory, `{tinydev}` with
TinyDev's drawer (`"{tinydev}mdtohtml" ...`, as it is not on the command path):

    {
      "version": 1,
      "name": "TinyDev",
      "build": [
        { "name": "Build", "command": "make", "default": true },
        { "name": "Clean", "command": ["Delete build ALL QUIET", "Delete bin/TinyDev QUIET"] }
      ],
      "run": [ { "command": "TinyDev", "dir": "bin" } ],
      "debug": []
    }
