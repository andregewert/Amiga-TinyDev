{$PROJECT}
{$PURPOSE}

  Build/Build Project (Amiga+E)  builds the applet with {$CC}
  Build/Run (Amiga+R)            starts "{$NAME}" in a console window
  Build/Debug (Amiga+D)          starts {$NAME}.debug in BDebug

An applet is a small program with a symbol beside the clock of BenchBar.
BenchBar has to be running to see it; without it the applet waits. "Quit"
in the menu of the symbol (right mouse button) or Ctrl-C ends it. Quit it
before you start or install it again.

{$NAME}.debug is the program with debug information. Choose "Debug build"
in Build/Build Command and build it before debugging; choose "Build"
again for the normal program.

"Install" in Build/Build Command copies the applet to SYS:Tools/Applets.
If BenchBar is installed in a drawer of its own, change APPLETS in the
Makefile to its drawer Applets. Then switch the applet on in BenchBarPrefs,
page Applets. The symbol must be called like the program file.

The colour of the lamp is the tooltype COLOR=#RRGGBB of the icon; make an
icon {$NAME}.info for that.

benchbar.h describes the interface of BenchBar and all it can do;
benchbar_client.c is compiled along. Both come from BenchBar and are under
the MIT License (benchbar.license), so keep that file with your sources.
More about applets is in the drawer Developer of BenchBar's archive.

BDebug is part of Barfly, available on Aminet.

The commands are in .tinydev/project.json (Project/Project Settings...).
