#!/usr/bin/env python3
# mkdist.py - builds the Aminet archive TinyDev.lha from the built tree
#
# Copyright (c) 2026 André Gewert <agewert@ubergeek.de>, MIT License
#
# Creates dist/TinyDev/ with the installer script, the programs, classes,
# catalogs, help pages and the fonts (Holstein, Tamzen) from bin/ (laid out as on the Amiga, so it runs
# from the archive),
# the templates packed as LhA archives (Templates/<Id>.lha, for Sprout),
# the documentation (README.md converted to ISO-8859-1), the licences of
# the libraries used and icons (the Masonicons of icons/Masonicons/ next to
# the files, complete sets of every style in Icons/, see mkicons.py), then packs it with lha. The common parts
# come from amiga-devkit/tools/distlib.py. The sources are not in the
# archive, the readme names the repository. Run "make dist".

import os, shutil, subprocess, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from mkicons import ROOT, PARSER_C, PARSER_DOS, PARSER_MAKE, PARSER_MD, PARSER_JSON, PARSER_MARKUP, PARSER_AREXX, PARSER_ASM, PARSER_E, PARSER_ACE, PARSER_PASCAL, PARSER_GUIDE, PARSER_INSTALLER, WBDRAWER, WBTOOL, WBPROJECT  # noqa: E402  (registers the motifs)
from distlib import copy, copytree, latin1_copy, package_icons, pack, to_latin1_text  # noqa: E402

NAME = 'TinyDev'
DRAWER_ICON = NAME + '-Drawer'      # Icons/<Style>/: icon of the package drawer
DIST = os.path.join(ROOT, 'dist')
PKG = os.path.join(DIST, NAME)
MULTIVIEW = 'SYS:Utilities/MultiView'


def pack_templates(dest):
    """ templates/<Id>/ (drawers in the repository and in bin/) as archives
        dest/<Id>.lha, as Sprout reads them: template.json and files/ at
        the top                                                          """
    tool = shutil.which('jlha') or 'lha'
    top = os.path.join(ROOT, 'templates')
    os.makedirs(dest, exist_ok=True)
    for tid in sorted(os.listdir(top)):
        tdir = os.path.join(top, tid)
        if not os.path.isfile(os.path.join(tdir, 'template.json')):
            continue
        parts = ['template.json'] + [p for p in ('template.info', 'files') if os.path.exists(os.path.join(tdir, p))]
        subprocess.run([tool, 'ao5q', os.path.join(dest, tid + '.lha')] + parts, cwd=tdir, check=True)


def drawers(top):
    """ the drawers below top, relative to PKG, parents first """
    out = []
    for dirpath, dirnames, _ in os.walk(top):
        dirnames.sort()
        out.extend(os.path.relpath(os.path.join(dirpath, d), PKG) for d in dirnames)
    return out


def check_masonicons(icons):
    """ names what icons/Masonicons/ lacks (it stays a Modern Icon next to the
        files, but gets no icon from the installer) or has too much      """
    top = os.path.join(ROOT, 'icons', 'Masonicons')
    have = {os.path.relpath(os.path.join(d, f), top)[:-5]
            for d, _, files in os.walk(top) for f in files if f.endswith('.info')}
    want = {i[0] for i in icons} | {DRAWER_ICON, 'AUTHOR'}
    for name in sorted(want - have):
        print('warning: no Masonicon for', name)
    for name in sorted(have - want):
        print('warning: Masonicon without a file:', name)


def main():
    b = lambda *p: os.path.join(ROOT, *p)
    shutil.rmtree(DIST, ignore_errors=True)
    os.makedirs(PKG)

    copy(b('package', NAME + '.readme'), os.path.join(PKG, NAME + '.readme'))
    copy(b('package', 'Install'), os.path.join(PKG, 'Install'))
    copy(b('LICENSE'), os.path.join(PKG, 'LICENSE'))
    # the settings of a new installation (Makefiles indented with tabs)
    copy(b('build', 'TinyDev.json'), os.path.join(PKG, 'TinyDev.json'))
    # bin/ is laid out as on the Amiga: programs, classes, catalogs, help
    for f in ('TinyDev', 'TinyDev-Scout', 'HelpViewer', 'Sprout', 'mdtohtml', 'mdtoguide', os.path.join('parsers', 'c_parser'),
              os.path.join('parsers', 'dos_parser'), os.path.join('parsers', 'make_parser'),
              os.path.join('parsers', 'markdown_parser'), os.path.join('parsers', 'json_parser'),
              os.path.join('parsers', 'markup_parser'), os.path.join('parsers', 'arexx_parser'),
              os.path.join('parsers', 'asm_parser'),
              os.path.join('parsers', 'e_parser'), os.path.join('parsers', 'ace_parser'), os.path.join('parsers', 'pascal_parser'),
              os.path.join('parsers', 'guide_parser'), os.path.join('parsers', 'installer_parser')):
        copy(b('bin', f), os.path.join(PKG, f))
    for d in ('Classes', 'Catalogs', 'Help', 'Fonts', 'Images'):
        copytree(b('bin', d), os.path.join(PKG, d))
    pack_templates(os.path.join(PKG, 'Templates'))

    docs = os.path.join(PKG, 'Docs')
    latin1_copy(b('README.md'), os.path.join(docs, 'README.md'))
    # what the README shows or links to, at the same relative paths
    copy(b('screenshot.png'), os.path.join(docs, 'screenshot.png'))
    copy(b('logo.png'), os.path.join(docs, 'logo.png'))
    copy(b('icons', 'preview.png'), os.path.join(docs, 'icons', 'preview.png'))
    copy(b('icons', 'masonicons.png'), os.path.join(docs, 'icons', 'masonicons.png'))
    copy(b('LICENSE'), os.path.join(docs, 'LICENSE'))

    # licences of what is linked into the programs (html.gadget, mdtohtml and mdtoguide
    # itself are ours, see LICENSE); the fonts have theirs in Fonts/
    lic = os.path.join(PKG, 'Licenses')
    copy(b('external', 'regex', 'COPYRIGHT'), os.path.join(lic, 'regex.license'))
    with open(b('external', 'mdtools', 'md4c', 'LICENSE.md'), encoding='utf-8') as f:
        text = f.read().replace('\u0161', 's')      # no s with caron in ISO-8859-1
    with open(os.path.join(lic, 'md4c.license'), 'wb') as f:
        f.write(to_latin1_text(text))

    # icons: Masonicons next to the files, every style also in Icons/<Style>/
    icons = [('Install', 'install', WBPROJECT,
              dict(default_tool='Installer', tooltypes=('APPNAME=' + NAME, 'MINUSER=AVERAGE'))),
             ('TinyDev', 'tinydev', WBTOOL,
              dict(stack=32768)),
             ('TinyDev-Scout', 'scout', WBTOOL, dict(stack=16384)),
             ('parsers/c_parser', PARSER_C, WBTOOL, dict(stack=16384)),
             ('parsers/dos_parser', PARSER_DOS, WBTOOL, dict(stack=16384)),
             ('parsers/make_parser', PARSER_MAKE, WBTOOL, dict(stack=16384)),
             ('parsers/markdown_parser', PARSER_MD, WBTOOL, dict(stack=16384)),
             ('parsers/json_parser', PARSER_JSON, WBTOOL, dict(stack=16384)),
             ('parsers/markup_parser', PARSER_MARKUP, WBTOOL, dict(stack=16384)),
             ('parsers/arexx_parser', PARSER_AREXX, WBTOOL, dict(stack=16384)),
             ('parsers/asm_parser', PARSER_ASM, WBTOOL, dict(stack=16384)),
             ('parsers/e_parser', PARSER_E, WBTOOL, dict(stack=16384)),
             ('parsers/ace_parser', PARSER_ACE, WBTOOL, dict(stack=16384)),
             ('parsers/pascal_parser', PARSER_PASCAL, WBTOOL, dict(stack=16384)),
             ('parsers/guide_parser', PARSER_GUIDE, WBTOOL, dict(stack=16384)),
             ('parsers/installer_parser', PARSER_INSTALLER, WBTOOL, dict(stack=16384)),
             ('HelpViewer', 'helpviewer', WBTOOL,
              dict(stack=32768, tooltypes=('(TTF)', '(FONTSET=Vera)', '(SIZE=10)'))),
             (NAME + '.readme', 'readme', WBPROJECT, dict(default_tool=MULTIVIEW)),
             ('LICENSE', 'license', WBPROJECT, dict(default_tool=MULTIVIEW)),
             ('Docs/README.md', 'readme', WBPROJECT, dict(default_tool=MULTIVIEW))]
    # Images/ (read by TinyDev only) gets no icon;
    # Fonts/ gets an icon, its size drawers (Fonts/Holstein) none, as in FONTS:
    shown = ['Docs', 'Icons', 'Licenses', 'parsers', 'Classes', 'Catalogs', 'Help', 'Templates', 'Fonts']
    for top in ('Classes', 'Catalogs', 'Help'):
        shown += drawers(os.path.join(PKG, top))
    for d in shown:
        icons.append((d, 'drawer', WBDRAWER, {}))
    # The icon of the package drawer has a name of its own in Icons/<Style>/:
    # the drawer is called like the program, whose icon is TinyDev.info.
    check_masonicons(icons)
    package_icons(PKG, NAME, icons, DRAWER_ICON)

    pack(DIST, NAME)


if __name__ == '__main__':
    main()
