# Settings Files

TinyDev saves its data in text files in JSON format (ISO-8859-1). They can also be
edited by hand. Unknown entries are kept when the files are saved. A file that
cannot be read is not overwritten.

## Global settings: `TinyDev.json`

This file is in TinyDev's program drawer and contains everything that is set in
the settings window. If it is deleted, TinyDev starts with the default values.

|Section|Contents|
|---|---|
|`settings`|Window, view, colours, toolbar, project defaults, Scout, git and notifications|
|`filetypes`|Tab size, indentation and further values per file type|

Logins for git are not in this file, see [Git Integration](../05-git.md).

## Project settings: `project.json`

The settings of a project are kept in its drawer in `.tinydev/project.json`. The
file can be passed on with the project:

    {
      "version": 1,
      "name": "TinyDev",
      "build": [
        { "name": "Build", "command": "make", "default": true },
        { "name": "Clean", "command": ["Delete build ALL QUIET", "Delete bin/TinyDev QUIET"] }
      ],
      "run": [ { "command": "TinyDev", "dir": "bin" } ],
      "debug": [],
      "include": [ "include", "NDK:Include_H" ],
      "languages": { "s/Startup-Sequence": "amigados" }
    }

|Key|Meaning|
|---|---|
|`name`|Name of the project; without it, the name of the drawer is used|
|`build`, `run`, `debug`|Commands for Build, Run and Debug|
|`include`|Include drawers, relative to the project or absolute|
|`languages`|File types chosen by hand; an empty value stands for plain text|

Each command can contain the following:

|Key|Meaning|
|---|---|
|`command`|Command line, or a list of lines that are run as a script|
|`name`|Name shown (optional)|
|`dir`|Drawer the command runs in, relative to the project (optional)|
|`default`|`true` marks the default command; without a mark, it is the first one|

The possible placeholders such as `{file}` are described in
[Project Management](../03-projects.md).

## Bookmarks: `bookmarks.json`

The bookmarks of a project are kept in `.tinydev/bookmarks.json`:

    {
      "version": 1,
      "bookmarks": [
        { "file": "src/ui.c", "line": 99, "text": "void tree_handle_event(EditorApp *app)" }
      ]
    }

The lines count from 1. With `text`, TinyDev finds the line again even if the file
was changed outside TinyDev.
