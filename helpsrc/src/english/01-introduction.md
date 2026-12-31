# Introduction

TinyDev is an advanced editor intended primarily for programmers. It was
developed around the `texteditor` gadget of AmigaOS 3.2 and therefore requires
at least AmigaOS 3.2. It does not work on older versions of the system.

Among other things, TinyDev offers the following features:

- ReAction-based user interface with support for translations
- Settings per file type
- Integrated directory browser
- Minimap: a coloured overview of the document; click or drag in it to
  scroll.
- Simple project management
- File and project templates
- Syntax highlighting and simple code analysis for various languages  
  Currently: ACE BASIC, AmigaDOS, AmigaE, AmigaGuide, ARexx, Assembler, C,
  Free Pascal, HTML, Installer, JSON, Makefile, Markdown, XML
- Two monospaced bitmap fonts for the screen: Holstein (sizes 16 and 17,
  derived from DejaVu Sans Mono) and Tamzen (15 and 16)
- Bookmark management
- Static source code analysis
- Symbol list
- Auto-completion based on the symbols found  
(**not** a simple keyword list)
- Find and replace in multiple documents; supports regular expressions
- Go to definition, open included files, problem list
- Build, Run and Debug commands per project, with an output window
- Notifications when a build or git job ends, with Herald or on a Pixoo
  display
- Project templates for C (vbcc, gcc, SAS/C), assembler (vasm, BAsm),
  AmigaE, Free Pascal, ACE BASIC and ARexx; the C, E and assembler
  templates start a debug build in BDebug (Barfly), EDBG or CodeProbe
- Project template for applets of BenchBar
- Git integration through am-git (experimental): status in the folder
  tree, commit, branches, history, tags, fetch, pull and push
- Integrated documentation (work in progress)
    - The `HelpViewer` is a simple but functional tool for displaying the
      supplied documentation; it can search all pages
    - TinyDev includes a project template and all the tools needed to
      create and edit your own help pages, as HTML pages or as an
      AmigaGuide file
- Extensibility without changing TinyDev:
    - You can add your own templates
    - You can add your own source code parsers
- Reusable components:
    - The ReAction classes `dirtree` and `minimap` can be used in your own
      ReAction applications
    - The source code analysis tools (Scout) are designed so that they can
      be integrated into your own applications through a simple protocol
      (ARexx and JSON)
    - The `HelpViewer` is designed as a general-purpose tool. Its license
      allows it to be embedded in other projects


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


## Installation

An installation script is provided. All required components are installed
into the target drawer.

If you like, the installer also sets up the following. TinyDev itself needs
none of it:

- the supplied fonts in `FONTS:`
- copies of `mdtohtml` and `mdtoguide` in `C:`
- the gadget classes in `SYS:Classes/Gadgets`, so that other programs can use
  them, too
- an entry in the start menu of BenchBar (`SYS:S/Applications`)

Catalogs, gadgets and parsers are loaded from the application drawer and do
not have to be copied to the system partition. The commodity for source code
analysis (`TinyDev-Scout`) does not have to be copied to `WBStartup` either.
Starting it automatically would hardly be useful anyway: TinyDev starts the
commodity itself when needed (from the application drawer).

The installer does not change the `user-startup`. TinyDev needs no assigns
of its own.
