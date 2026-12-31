# Known Problems

## Editor

- TinyDev works with 8-bit texts (ISO-8859-1). Files in UTF-8 can be opened, but
  umlauts and special characters then appear as several wrong characters.
- The editor always uses the default font of the screen. A font of its own
  cannot be set.
- The background of the editor always has the background colour of the
  Workbench. This is a limitation of the `texteditor.gadget` of AmigaOS 3.2.
- Files that contain null bytes (i.e. binary files) are not opened.
- The completion list may appear slightly beside the cursor, as the editor does
  not tell its exact position.

## Folder tree

- The tree shows at most 16 levels of drawers and 2048 entries.
- Some file systems do not report changes. The tree then has to be read again
  with *Project / Folder Tree / Refresh*.

## Source analysis

- The parsers examine each file on its own and do not replace a compiler. Errors
  may be missed or reported wrongly.
- After a large project has been opened, symbols and definitions are only
  completely available when Scout has read all files. Until then, the traffic
  light symbol is yellow.
- A parser that does not even react to being stopped is switched off. It can be
  activated again in Scout's window (Ctrl+Alt+S).

## Git

The following points concern am-git 0.12.1:

- When a branch is switched, untracked files may be deleted, including `.info`
  files. TinyDev therefore asks first.
- After a merge, the merged files may end up in a drawer named `.`. TinyDev
  offers to move them to the right place.
- Tags cannot be transferred to the server.
- A merge that has been started cannot be aborted, only finished.
- File names with umlauts look wrong in other git programs.

## Help and toolbar

- If the images in the toolbar are missing, AISS is not installed or the assign
  `TBIMAGES:` does not exist. See [Requirements](01-introduction.md).
- Classes installed globally in `SYS:Classes/Gadgets` take precedence over those
  supplied. If a part of the user interface behaves strangely, an outdated
  version may be the cause. In the Shell, `Version gadgets/html.gadget FULL`,
  for example, tells you more.

## Reporting errors

Errors can be reported in the
[GitHub project](https://github.com/andregewert/Amiga-TinyDev/issues) or by
[e-mail](12-author-and-credits.md). It helps to state the version of TinyDev, the
Amiga used and how the error can be triggered.
