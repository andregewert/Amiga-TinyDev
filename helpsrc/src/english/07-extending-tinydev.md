# Extending TinyDev

TinyDev can be extended in two places without changing the program itself: with
templates and with parsers of your own.

## Your own templates

Templates are kept in the drawer `Templates` next to TinyDev. A template is
either a drawer or an LhA archive with the following structure:

|Entry|Meaning|
|---|---|
|`template.json`|Description of the template (required)|
|`template.info`|Icon of the template (optional)|
|`files/`|Files that are copied into the new project|

The easiest way to start is the included project template &raquo;Template for
Sprout&laquo;, which creates a complete skeleton.

### The description

A simple `template.json` looks like this:

    {
      "version": 1,
      "kind": "project",
      "name": "Small program",
      "name[deutsch]": "Kleines Programm",
      "description": "A program with a Makefile.",
      "category": "C",
      "icon": { "type": "program" },
      "placeholders": [
        { "key": "NAME", "label": "Program name", "default": "{$PROJECT.ident}" },
        { "key": "CC", "label": "Compiler", "choices": ["vbcc", "gcc"] }
      ],
      "open": ["{$NAME}.c"]
    }

|Key|Meaning|
|---|---|
|`kind`|`project` for projects, `file` for single files|
|`name`, `description`, `category`|Texts shown; translations with the language in square brackets|
|`icon`|Symbol: `generic`, `program`, `library`, `class`, `script` or `document`|
|`placeholders`|Values asked for when the template is used|
|`open`|Files that TinyDev opens afterwards|
|`verbatim`|Patterns for files that are copied unchanged|

### Placeholders

Placeholders of the form `{$NAME}` are replaced in file names and in text
files. Besides those you define, the following are always available:

|Placeholder|Value|
|---|---|
|`{$PROJECT}`|Name of the project|
|`{$DRAWER}`|Name of the project drawer|
|`{$AUTHOR}`, `{$AUTHORMAIL}`|Name and e-mail address of the author|
|`{$DATE}`, `{$YEAR}`|Current date (YYYY-MM-DD) and year|

A suffix changes the value: `{$NAME.upper}` and `{$NAME.lower}` change the
case, `{$NAME.ident}` makes a valid C identifier of it, and `{$DATE.amiga}`
gives the date in the form DD.MM.YYYY.

### Files only for certain values

A condition in the file name decides whether the file is copied. For example,
`Makefile{@CC=gcc}` becomes the file `Makefile` if `gcc` was chosen as the
compiler; otherwise it is left out.

### Trying it out

Templates are processed by the Shell program
[Sprout](11-reference/03-sprout.md), so they can be tested with it directly:

    Sprout Work:MyTemplate RAM:Test AUTHOR=Me

After that, copy the drawer to `Templates`. The next time the window *New
Project* is opened, the template can be chosen there.

## Your own parsers

Each language is handled by a small program of its own in the drawer
`parsers`. To support another language, it is enough to copy a suitable
parser there. After that, Scout has to be started again, or the drawer has to
be read again with Scout's window.

A parser is started without arguments, reads requests from the standard input
and writes the answers to the standard output. Each request and each answer is
a JSON object on a single line. There are two methods:

|Method|Answer|
|---|---|
|`scout/describe`|Name, languages, file extensions, capabilities and rules for syntax highlighting|
|`scout/analyze`|Symbols, problems, references and colour information of a file|

For testing, the requests can be written into a file and redirected with the
Shell:

    parsers/c_parser <requests.json >answers.json

A request looks like this, for example:

    {"jsonrpc":"2.0","id":1,"method":"scout/describe"}

Even a parser that only gives a useful answer to `scout/describe` provides
syntax highlighting for its language.

When writing a parser, note the following:

- It has to answer every request, even if there is an error, and flush the
  output buffer after each answer.
- Nothing but the answers may be written.
- At the end of the input it exits with the return code 0.
- It should be finished after a few seconds and react to Ctrl-C.

The complete protocol is described in the
[GitHub project](https://github.com/andregewert/Amiga-TinyDev) in the file
`src/scout/docs/Scout-Protocol.md`, the format of the templates in
`src/sprout/docs/Sprout.md`.
