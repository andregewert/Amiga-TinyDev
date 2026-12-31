# HelpViewer

The `HelpViewer` shows a drawer with HTML pages: on the left a table of contents
with the titles of the pages, on the right the selected page. TinyDev uses it for
its own help, but it works with any drawer of HTML pages.

## Starting it

    HelpViewer [DIR] <drawer or page> [TTF] [FONTSET Vera|DejaVu|Noto]
               [SIZE n] [PORTNAME <name>]

The options can be given in the Shell or as tool types:

|Option|Meaning|
|---|---|
|`DIR`|Drawer or page to show; without it, a welcome text appears|
|`TTF`|Use `htmlttf.gadget` (TrueType fonts) instead of `html.gadget`|
|`FONTSET`, `SIZE`|Font family and font size for `TTF` (default size: 10)|
|`PORTNAME`|Only one window per name: a later start with the same name shows its page in the HelpViewer already running|

The following tool types are written by the program itself:

|Tool type|Meaning|
|---|---|
|`WINDOW=l,t,w,h`|Position and size of the window (*Project / Snapshot Window*)|
|`PRINT_MODE`|Kind of output: `PRINTER`, `PS` or `PDF`|
|`PS_LEVEL`|PostScript level: 1 or 2|
|`PRINT_TO`, `PRINT_DEVICE`|Destination of the PostScript output: `FILE`, `PRT`, `PS` or `DEVICE`|
|`PRINT_IMAGEDPI`|Resolution of the pictures|
|`PAPER`|Paper size: `A4`, `A5`, `LETTER` or `LEGAL`|
|`MARGINS=l,t,r,b`|Page margins in millimetres|
|`PRINT_SERIF`, `PRINT_SIZE`|Font and font size for PostScript and PDF|
|`NOPAGENUMBERS`|No footer|
|`NOPRINTBACKGROUNDS`|No background colours|

## Structure of a help drawer

- The pages are sorted by their file names, with numbers counting as a whole:
  `2-...` comes before `10-...`. The title of the page is shown.
- A drawer in it appears with the title of its `index.html`.
- The `index.html` in the main drawer is the home page. Its title is shown above
  the table of contents.
- For several languages, each language gets a drawer of its own, named like the
  languages of AmigaOS (`english`, `deutsch` etc.). The HelpViewer opens the
  right language automatically.

Links between the pages work as usual. Links to the Internet (`http:` and
`https:`) are opened in the browser with OpenURL.

## Searching

*Edit / Search...* (Amiga+F) or the button *Search* opens a window that searches
all pages of the help shown. Upper and lower case do not matter.

The list shows the title of the page and the surrounding text for every passage.
A double-click or *Show* opens the page at the last heading before the
passage. For this the heading must have an anchor (`<h2 id="name">`); `mdtohtml`
makes such anchors by itself. Without an anchor, the start of the page is shown.

The passage itself is not highlighted in the page.

## Printing

The page shown can be printed as graphics on the selected printer, or saved as
PostScript or PDF. With TurboPrint, only the way through PostScript is
possible.

## Making your own help pages

Help pages can be written conveniently in Markdown and converted to HTML with the
supplied program `mdtohtml`:

    mdtohtml FROM src ALL TO Help TEMPLATE template.html

The project template &raquo;Help pages&laquo; sets up everything needed: *Build*
makes the HTML pages and reports dead links, *Run* shows the result in the
HelpViewer. This help was made this way, too.

## Making an AmigaGuide file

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

The project template &raquo;Help pages&laquo; is already prepared for this: in
the menu *Build*, choose the command *AmigaGuide* for both *Build* and *Run*.
