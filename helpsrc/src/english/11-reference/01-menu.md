# Application Menu

## Project

|Menu item|Shortcut|Function|
|---|---|---|
|New File|Amiga+N|Creates an empty document|
|New File from Template...||Creates files from a file template|
|Open File...|Amiga+O|Opens a file|
|Open Project...||Opens a drawer as the project|
|New Project...||Creates a project from a template|
|Folder Tree||Submenu, see below|
|Save File|Amiga+S|Saves the current document|
|Save File As...||Saves under another name|
|Close File|Amiga+W|Closes the current document|
|Close All Files||Closes all documents|
|Close Project||Closes the project|
|New Shell||Opens a Shell in the project drawer|
|Project Settings...||Commands, include drawers and git address of the project|
|Settings...|Amiga+,|Settings of TinyDev|
|Help...||Opens this help|
|About...|Amiga+?|Version and copyright|
|Iconify|Amiga+I|Puts TinyDev on the Workbench as an icon|
|Quit|Amiga+Q|Quits TinyDev|

The submenu *Folder Tree* refers to the entry selected in the folder tree:

|Menu item|Function|
|---|---|
|New File from Template...|Creates files from a file template|
|New File...|Creates an empty file|
|New Drawer...|Creates a drawer|
|Rename...|Renames the entry|
|Delete...|Deletes the entry after asking|
|Refresh|Reads the tree again|
|Hide Info Files|Hides or shows `.info` files|

## Edit

|Menu item|Shortcut|Function|
|---|---|---|
|Undo|Amiga+Z|Takes back the last change|
|Redo|Amiga+Y|Restores a change that was taken back|
|Cut|Amiga+X|Moves the selection to the clipboard|
|Copy|Amiga+C|Copies the selection to the clipboard|
|Paste|Amiga+V|Inserts the contents of the clipboard|
|Select All|Amiga+A|Selects the whole text|
|Rectangular Selection||Switches between selecting by lines and rectangular selection|
|Comment Lines|Amiga+P|Comments lines or removes the comment|
|Find...|Amiga+F|Opens the window for finding and replacing|
|Find Next|Amiga+G|Jumps to the next match|
|Go to Line...|Amiga+.|Jumps to a line, e.g. `12`, or `12:5` with a column|
|Go to Definition|Amiga+T|Jumps to the definition of the name at the cursor|
|Open Included File|Amiga+H|Opens the include or link of the line|
|Go Back|Amiga+U|Returns to the previous place|
|Complete|Amiga+L|Suggests names for the word begun|

## File Type

|Menu item|Function|
|---|---|
|Automatic|TinyDev determines the file type itself|
|Plain Text|Treats the file as plain text|
|(Languages)|Sets one of the languages supported by Scout|

## Bookmarks

|Menu item|Shortcut|Function|
|---|---|---|
|Set/Remove Bookmark|Amiga+B|Toggles the bookmark of the current line (in the editor also Amiga+M)|
|Next Bookmark|Amiga+J|Jumps forward|
|Previous Bookmark|Amiga+K|Jumps backward|
|Remove All in This File||Deletes all bookmarks of the document|

## Build

|Menu item|Shortcut|Function|
|---|---|---|
|Build Project|Amiga+E|Saves changed documents and starts the default command for *Build*|
|Run|Amiga+R|Starts the default command for *Run*|
|Debug|Amiga+D|Starts the default command for *Debug*|
|Stop Build||Stops a running job|
|Build Command, Run Command, Debug Command||Chooses the default command of the action|

## Git

This menu is only visible if the [git integration](../05-git.md) is switched on.

|Menu item|Function|
|---|---|
|Commit...|Select files and commit them|
|Show Changes of the File...|Differences between the document and the last commit|
|Resolve Conflicts...|Work on files with conflicts|
|Branches...|Create, switch, delete and merge branches|
|History...|Show commits, set and delete tags|
|Fetch|Load new commits from the server|
|Pull|Load new commits and apply them|
|Push|Transfer your own commits to the server|
|Refresh Status|Read the file status again|
|Create Repository...|Make the project a git repository|
|Clone Repository...|Load a repository from a server|

## View

|Menu item|Function|
|---|---|
|Folder Tree|Shows or hides the folder tree|
|Line Numbers|Shows or hides the line numbers|
|Minimap|Shows or hides the minimap|
|Bookmarks|Opens or closes the bookmark list|
|Symbol List|Opens or closes the symbol list|
|Problem List|Opens or closes the problem list|
|Output Window|Opens or closes the output window|
|Snapshot Tool Windows|Saves the arrangement of the tool windows|
|Unsnapshot Tool Windows|Restores the default arrangement|
