# Project Management

TinyDev treats every drawer as a project, i.e. any existing drawer can be
opened *as a project*. No TinyDev-specific project files are needed.
However, TinyDev creates (without asking) a drawer `.tinydev` and certain
files in it when it saves settings that belong to the project (such as
bookmarks).

Once a drawer or project has been opened, the folder tree shows its
contents; `.info` files are hidden by default. The menu item
*Project / Project Settings* is now available as well.

## Creating a new project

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
|Help pages|Help pages in Markdown for the [HelpViewer](10-components/01-helpviewer.md) or as an AmigaGuide file|
|Template for Sprout|Skeleton for [your own templates](07-extending-tinydev.md)|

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

## The folder tree

A double-click on a file opens it in the editor, a double-click on a drawer
expands or collapses it. Changes that other programs make in the project drawer
are shown automatically if the file system supports this. Otherwise, use the
menu item *Project / Folder Tree / Refresh*.

With the small buttons above the tree (and in the menu
*Project / Folder Tree*), files and drawers can be created, renamed and
deleted. The `.info` files that belong to them are renamed or deleted as well.
TinyDev asks before it deletes anything.

## Project settings

The window *Project Settings* (menu: Project / Project Settings...) offers the
following settings:

### Project name

Templates can use the project name, and TinyDev shows it with its *AppIcon* when
it is iconified.

### Build, Run, Debug

The settings of these three functions are alike; the difference is that each of
the three actions has a command of its own in the toolbar, in the menu and as
a keyboard shortcut.

For each action you can enter AmigaDOS commands that are executed when the
action is started. If there are several commands, each has to be on a line of
its own. The included project templates are good examples of possible scripts.

Several commands can be defined for each action, one of them being the default.
For the action &raquo;Build&laquo;, for example, it is common to distinguish
between a release build and a debug build. The menu *Build* lets you switch
quickly between the entries.

The following placeholders can be used in the commands:

|Placeholder|Meaning|
|---|---|
|`{project}`|Project drawer|
|`{file}`|Active document with its full path|
|`{base}`|Like `{file}`, but without the file extension|
|`{tinydev}`|TinyDev's program drawer, e.g. `{tinydev}mdtohtml`|

If a path may contain spaces, the placeholder has to be put in quotes:
`"{file}"`.

The command for *Build* runs in the background. Its output appears in the
output window (*View / Output Window*), where it can also be stopped. A
double-click on an error message of the compiler opens the file concerned at
that line. This works with the messages of gcc, vbcc, vasm, BAsm, SAS/C, Free
Pascal and AmigaE. The commands for *Run* and *Debug*, on the other hand, are
started in a console window of their own.

If building takes longer, TinyDev can [report](06-misc.md#notifications) its end
while you are working in another program.

### Include drawers

Here you can (and should!) enter include drawers that are outside the project
and that Scout should read as well, for example to make suggestions for code
completion.

For C projects it makes sense to enter the include drawers of the compiler and
the drawer `Include_H` of the NDK. Note that analysing the NDK's drawer can
take a while on slow Amigas.

For E projects, the drawer with the modules should be entered. The E parser
extracts symbol definitions from compiled modules, too, which are then available
for code completion.

### Git

This page is only there if the [git integration](05-git.md) is switched on and
the project is a git repository. Here you enter the address of the remote
`origin`, which is used for *Fetch*, *Pull* and *Push*.

## Where is the project data saved?

TinyDev puts the data into the drawer `.tinydev` of the project:

- `project.json` contains the project settings. There is nothing personal in
  this file, and it can be passed on with the project.
- `bookmarks.json` contains the bookmarks.

Both files can also be edited by hand. Their structure is described in
[Settings Files](11-reference/04-settings-files.md).
