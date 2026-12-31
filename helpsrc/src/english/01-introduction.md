# Introduction

TinyDev is a simple development environment for programmers on AmigaOS 3.2,
built with ReAction.

## Requirements

TinyDev requires AmigaOS 3.2. It does not work on older versions of the
system. It has only been tested on AmigaOS 3.2.3.

The toolbar icons need [AISS](http://aminet.net/package/util/misc/aiss46)
or [AISS Classic](http://aminet.net/package/util/misc/aissclassic).
Without AISS, TinyDev works, but shows no images in the toolbar.

The `HelpViewer` uses the ReAction class `html.gadget`. It comes with TinyDev
and does not have to be installed separately. To show the help pages with
TrueType fonts, you also need `htmlttf.gadget` from the package
[html_gadget](http://aminet.net/package/dev/gui/html_gadget).

To open Internet links from the `HelpViewer`, you need
[OpenURL](http://aminet.net/package/comm/www/OpenURL-7.18).

TinyDev itself includes no compilers, build tools or debuggers. These tools
have to be installed separately. However, TinyDev comes with project templates
for several compiler systems, so if one of them is installed, you can *get
going* right away.

## Installation

TinyDev is installed with the supplied Installer script. All parts go into one
common drawer; no assigns or changes to the `user-startup` are needed. To
uninstall TinyDev, simply delete this drawer.

If you like, the installer also sets up the following. TinyDev itself needs
none of it:

- the supplied fonts in `FONTS:`
- copies of `mdtohtml` and `mdtoguide` in `C:`
- the gadget classes in `SYS:Classes/Gadgets`, so that other programs can use
  them, too
- an entry in the start menu of BenchBar (`SYS:S/Applications`)

For an update, simply choose the same destination again. The settings are
kept.

## First steps

1. Enter your name and the drawer for new projects in
   *Project / Settings... / Project Defaults*.
2. Create a project from a template with *Project / New Project...*, for
   example &raquo;Hello World&laquo;, and choose the compiler you have
   installed.
3. Build the project with Amiga+E and run it with Amiga+R.

You can find out more in [Project Management](03-projects.md). All menu items
are listed in the [reference](11-reference/01-menu.md).
