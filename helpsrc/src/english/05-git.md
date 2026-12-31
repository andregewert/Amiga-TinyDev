# Git Integration

Under Settings / Git, experimental support for basic git functions can be
switched on. The supported functions include:

- File status in the folder tree
- Commit, Fetch, Pull and Push
- A simple history view
- Showing the changes of a file
- Local tags

The git integration works through
[am-git](https://aminet.net/package/dev/misc/am-git)
by Anders Kjeldsen.
am-git must be installed separately.
TinyDev has been tested with am-git 0.12.1. This is an early release
that still has certain limitations. Overall, the git integration is
therefore still to be considered experimental.

Furthermore, working with it comfortably needs a fairly fast Amiga and a
hard disk as fast as possible. The am-git executable alone is almost
5 MB in size!

## Setting it up

The integration is switched on under *Settings / Git*. After that, the menu
*Git* is available. The same page has the following settings:

|Setting|Meaning|
|---|---|
|Command|Path of am-git; without a path it is looked for in the command path|
|Name, E-mail address|Entered as the author in commits|
|User name, Password or token|Login for the server|
|ssh client|External program for connections with ssh|
|Logins per server|Different logins for several servers|

Addresses with `https` need AmiSSL.

TinyDev does not save the identity and the login in its own settings, but in
the environment variables of am-git (`AM_GIT_...`). They are therefore also
used in the Shell. **Attention:** passwords and tokens are kept there
unencrypted, in `ENV:` and `ENVARC:`. A token with limited rights is therefore
better than a password.

With ssh, the connection to a new server has to be made once in the Shell, to
answer the question whether the server can be trusted. This is not possible
from within TinyDev.

## Creating or cloning a repository

A new project can be made a repository when it is created. For an existing
project, use *Git / Create Repository...*.

*Git / Clone Repository...* loads a repository from a server into a new drawer
and then opens it as the project.

## File status

New, staged and changed files and files with conflicts are shown in colour in
the folder tree. The colours can be changed under *Settings / Colours*. The
current branch is shown in the status line. After changes made outside TinyDev,
use *Git / Refresh Status* if necessary.

## Committing changes

The window *Git / Commit...* lists all changed files. The files selected become
part of the commit. *Show Changes...* shows the differences from the last
commit. Please note:

- Only saved changes are taken into account.
- The commit message has a single line.

## Fetch, Pull and Push

These functions need a remote named `origin`, whose address is entered in the
[project settings](03-projects.md) on the page *Git*. They run in the
background, and the messages of am-git appear in the output window. Before a
*Pull*, the open documents are saved, and afterwards they are loaded again if
necessary. If you like, TinyDev can [report](06-misc.md#notifications) the end of
these jobs.

## Resolving conflicts

If the same places of a file were changed on both sides, there is a conflict:

1. Choose *Git / Resolve Conflicts...* and open the file concerned.
2. Clean up the places marked with `<<<<<<<`, `=======` and `>>>>>>>` and
   save the file.
3. Choose *Mark as Resolved* for the file.
4. When all conflicts are resolved, finish the merge with *Commit...*.

## Branches

In the window *Git / Branches...*, branches can be created, switched to,
deleted and merged into the current branch. For switching and merging, all
changes have to be saved and committed.

**Caution:** when switching branches, am-git 0.12.1 may delete untracked files,
including `.info` files. TinyDev warns you beforehand if there are such files.

## History and tags

*Git / History...* shows the last 200 commits with the files changed in each and
their differences. Tags can be set and deleted there, too. They stay local, as
am-git cannot transfer tags to the server.
