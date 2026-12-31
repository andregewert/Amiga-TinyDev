# Other Functions

## Tool windows

The bookmarks, the symbol list, the problem list and the output window are
windows of their own. They are shown and hidden with the menu *View* and can
stay open beside the main window.

During a session, TinyDev remembers the size and position of these windows. The
arrangement is only saved permanently with *View / Snapshot Tool Windows*.
*Unsnapshot Tool Windows* restores the default values.

## Minimap

The minimap (*View / Minimap*) shows a scaled-down view of the whole text beside
the editor. The visible part is highlighted. Click or drag in it to jump quickly
to another place.

## New Shell

*Project / New Shell* opens a Shell window whose current directory is the
project drawer. The console used for it can be set under
*Settings / Advanced*.

## Opening the last project

If you like, TinyDev opens the project used last when it starts. The option
*Last project* is found under *Settings / General*. It only has an effect if
TinyDev is started without files.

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

## Supplied fonts

The editor always uses the default font of the screen. With *Holstein* (16 and
17 pixels) and *Tamzen* (15 and 16 pixels), TinyDev comes with two monospaced
bitmap fonts that are well suited for source texts. If you like, the installer
copies them to `FONTS:`. They are selected in the preferences editor *Font* of
AmigaOS.

For the output window, a font of its own can be chosen under
*Settings / Advanced*.

## Help pages

The help pages are shown with a small HTML viewer, which has a column with a
table of contents beside the actual contents.

The help texts are available in English and German and should be opened
automatically in the language set for the system.

If the wrong language is opened, the drawer you want can be opened with the
button *Open* or the menu item *Open Directory*.

With *Edit / Search...* (Amiga+F), all help pages can be
[searched](10-components/01-helpviewer.md#searching) for a text.

### Switching on TrueType rendering

Various options can be changed with the tool types of the HelpViewer; among
other things, you can switch between the TrueType renderer and the bitmap font
renderer. On RTG screens, the TrueType version will usually give the
&raquo;nicer&laquo; results.

|Tool type|Default|Explanation|
|---|---|---|
|TTF|off|Switches on the TrueType renderer; needs `htmlttf.gadget`|
|FONTSET|Vera|The font family used if the TrueType renderer is active|
|SIZE|10|The font size if the TrueType renderer is active|

Tool types in parentheses are switched off: to activate TrueType, change
`(TTF)` to `TTF`. All options are described on the page
[HelpViewer](10-components/01-helpviewer.md).
