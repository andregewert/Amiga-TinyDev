# Sprout

`Sprout` creates a project from a template in the Shell: it makes the project
drawer, copies the template's files and replaces the placeholders in file names
and texts. A file template, on the other hand, copies its files into an existing
drawer. The window *New Project* of TinyDev uses Sprout, too.

## Starting it

    Sprout <template> <project drawer> [KEY=value ...] [VALUES <file>]
           [DIR <drawer>] [FORCE] [QUIET]
    Sprout LIST [DIR <drawer>]
    Sprout <template> INFO [ICON <file>]

|Argument|Meaning|
|---|---|
|`<template>`|Name of a template in `Templates`, or path of a drawer or archive|
|`KEY=value`|Value of a placeholder; upper and lower case of the name do not matter|
|`VALUES`|JSON file with the values, e.g. `{ "NAME": "Hello" }`|
|`DIR`|Another drawer with templates|
|`FORCE`|Also write into a drawer that is not empty; files of the same name are replaced|
|`QUIET`|No output except errors|
|`LIST`|Lists all templates as JSON|
|`INFO`|Describes a template as JSON|
|`ICON`|Also saves the icon of the template|

## Examples

    Sprout HelloWorld Work:Hello AUTHOR=Me
    Sprout HelloWorld Work:Hello PROJECT="Hello World" AUTHOR=Me CC=gcc
    Sprout HelloWorld INFO

`PROJECT` sets the name of the project. Without it, the project is named after its
drawer. If there is an error, Sprout deletes all files it has already created.

The structure of your own templates is described in
[Extending TinyDev](../07-extending-tinydev.md).
