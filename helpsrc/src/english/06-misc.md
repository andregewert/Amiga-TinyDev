# Other Functions

## Notifications

TinyDev can report the end of jobs that take longer: of *Build* and of *Fetch*,
*Pull*, *Push* and *Clone Repository* in the *Git* menu. A message only appears
while no window of TinyDev is active. Jobs you stopped are not reported.

The settings are found under *Settings / Notifications*:

|Setting|Meaning|
|---|---|
|Report|Always, only failures or never|
|Minimum duration|Shorter jobs are not reported (default: 10 seconds)|
|Show with Herald|Shows the message with the notification program *Herald*|
|Show on a Pixoo|Shows the message on a Pixoo display|

### Herald

*Herald* must be installed separately and be running. If it is not running,
there is no message. A double-click on the message brings TinyDev to the
front.

### Pixoo display

A Pixoo display by Divoom (64 x 64 pixels) shows a symbol for success or failure
with the name of the project. This needs the program `PixooCtl` from the package
*PixooLib*.

|Setting|Meaning|
|---|---|
|Address|Address of the display in the network|
|Command|Path of `PixooCtl`; without a path it is looked for in the command path|
|Show for|How long the message stays (default: 15 seconds)|
|Then|What the display shows afterwards, for example the previous channel or the clock face|

## HelpViewer

`HelpViewer` shows a directory of HTML help pages: the pages by their
titles in a tree on the left, the page on the right, with Home, Back and
Forward; Project/Print prints the page, also as PostScript or PDF. TinyDev
uses it for its own help, but it works with any directory of HTML pages.

    HelpViewer [DIR] <directory or page> [TTF] [FONTSET Vera|DejaVu|Noto] [SIZE n]
               [PORTNAME <name>]

| Option / tool type | Meaning |
|---|---|
| `DIR` | Directory or page to show; without it, a welcome text |
| `TTF` | Use htmlttf.gadget (TrueType fonts) instead of html.gadget |
| `FONTSET`, `SIZE` | Font family and text size for `TTF` (default size 10) |
| `PORTNAME` | Only one viewer per name: a later start with the same name shows its page in the running viewer |
| `WINDOW=l,t,w,h` | Window position and size (tool type, written by Project/Snapshot Window) |
| `PRINT_MODE=PRINTER|PS|PDF`, `PS_LEVEL=1|2`, `PRINT_TO=FILE|PRT|PS|DEVICE`, `PRINT_DEVICE`, `PRINT_IMAGEDPI` | Print options: kind of output, PostScript level and destination, picture resolution (tool types, written by the print window) |
| `PAPER=A4|A5|LETTER|LEGAL`, `MARGINS=l,t,r,b`, `PRINT_SERIF`, `PRINT_SIZE`, `NOPAGENUMBERS`, `NOPRINTBACKGROUNDS` | Page options: paper, margins in mm, font and size for PostScript/PDF, footer, background colours |

- The tree lists the HTML files of the directory in natural order of their
  names (`2-...` before `10-...`); a drawer is shown by the title of its
  `index.html`. The `index.html` of the directory itself is the home page,
  its title the header of the tree.
- A help directory may hold one drawer per language, named like the Amiga
  locales (`english`, `deutsch` ...); the viewer opens the one of your
  language.
- Links between the pages are followed; `http:` and `https:` links open in
  a browser with OpenURL (without `openurl.library` the status line says so),
  other external links are only shown there.
- Project/Iconify (Amiga+I) or the iconify gadget puts the viewer on the
  Workbench as its icon, titled with the help's home page; a later start
  with the same `PORTNAME` opens it again.
- Printing needs html.gadget 1.2. It prints to the default printer as
  graphics, or writes PostScript (to a file, `PRT:`, TurboPrint's `PS:` or
  a device) or PDF; with TurboPrint only through PostScript.

The drawer `sample` of the
[HelpViewer project](https://github.com/andregewert/Amiga-HelpViewer) is a small
help directory to try it with.

### Searching

*Edit / Search...* (Amiga+F) or the button *Search* opens a window that searches
all pages of the help shown. Upper and lower case do not matter.

The list shows the title of the page and the surrounding text for every passage.
A double-click or *Show* opens the page at the last heading before the
passage. For this the heading must have an anchor (`<h2 id="name">`); `mdtohtml`
makes such anchors by itself. Without an anchor, the start of the page is shown.

The passage itself is not marked in the page.

## Making help pages

Help pages can be written in Markdown and converted to HTML with the
program `mdtohtml` (included):

    mdtohtml FROM src ALL TO Help TEMPLATE template.html

From the same Markdown files, the program `mdtoguide` makes a single AmigaGuide
file, which can be shown with MultiView, for example:

    mdtoguide [FROM] <file or drawer> [TO] <guide file>
              [TITLE <text>] [AUTHOR <name>] [VERSION <text>]
              [WIDTH <n>] [SPLIT <level>] [DIALECT GitHub|CommonMark]

|Argument|Meaning|
|---|---|
|`FROM`|Markdown file or drawer; every file becomes a page|
|`TO`|Name of the AmigaGuide file|
|`TITLE`|Title; by default the title of the first page|
|`AUTHOR`, `VERSION`|Author and version noted in the file|
|`WIDTH`|Characters per line, 40 to 250 (default: 74)|
|`SPLIT`|Headings down to this level begin a page of their own; 1 separates by files only|
|`DIALECT`|Kind of Markdown (default: `GitHub`)|

Links between the pages are kept, dead links are reported. If there are several
pages, a table of contents is added at the end. Pictures are only mentioned by
their names.

The project template &raquo;Help pages&laquo; is prepared for both ways: *Build*
makes the HTML pages and *Run* shows them in the HelpViewer. For the guide,
choose the command *AmigaGuide* for *Build* and *Run* in the *Build* menu.
