#!/usr/bin/env python3
"""Makes the pictures TinyDev shows on a Pixoo display: a green disc with a
tick (Pixoo-OK.iff) and a red one with a cross (Pixoo-Failed.iff), 64 x 64,
as uncompressed IFF ILBM. The rows from 48 on stay black for the text
(PIXOO_TEXT_Y in src/notifytext.c).

Usage: python3 tools/mkpixoo.py DRAWER OK|Failed
"""
import os
import struct
import sys

SIZE = 64
CENTRE = (32.0, 25.0)
RADIUS = 20.0
HALF = 3.2          # half the width of the strokes
STEPS = 15          # shades from black to the disc, and from it to white
SUB = 4             # samples per pixel and direction

TICK = [((22.5, 26.0), (29.0, 32.5)), ((29.0, 32.5), (41.5, 18.5))]
CROSS = [((24.5, 17.5), (39.5, 32.5)), ((39.5, 17.5), (24.5, 32.5))]


def distance(x, y, line):
    (ax, ay), (bx, by) = line
    dx, dy = bx - ax, by - ay
    t = max(0.0, min(1.0, ((x - ax) * dx + (y - ay) * dy) / (dx * dx + dy * dy)))
    return ((x - ax - t * dx) ** 2 + (y - ay - t * dy) ** 2) ** 0.5


def picture(colour, strokes):
    palette = [tuple(c * i // STEPS for c in colour) for i in range(STEPS + 1)]
    palette += [tuple(c + (255 - c) * i // STEPS for c in colour) for i in range(1, STEPS + 1)]
    palette += [(0, 0, 0)] * (32 - len(palette))
    pixels = []
    for py in range(SIZE):
        for px in range(SIZE):
            disc = mark = 0
            for sy in range(SUB):
                for sx in range(SUB):
                    x, y = px + (sx + 0.5) / SUB, py + (sy + 0.5) / SUB
                    if ((x - CENTRE[0]) ** 2 + (y - CENTRE[1]) ** 2) ** 0.5 <= RADIUS:
                        disc += 1
                        mark += min(distance(x, y, s) for s in strokes) <= HALF
            n = SUB * SUB
            pixels.append(STEPS + round(mark * STEPS / n) if mark else round(disc * STEPS / n))
    return palette, pixels


def chunk(name, data):
    return name + struct.pack('>I', len(data)) + data + b'\0' * (len(data) & 1)


def ilbm(palette, pixels):
    planes = 5
    body = bytearray()
    for y in range(SIZE):
        row = pixels[y * SIZE:(y + 1) * SIZE]
        for p in range(planes):
            for x in range(0, SIZE, 8):
                body.append(sum(((row[x + b] >> p) & 1) << (7 - b) for b in range(8)))
    head = struct.pack('>HHhhBBBBHBBhh', SIZE, SIZE, 0, 0, planes, 0, 0, 0, 0, 1, 1, SIZE, SIZE)
    data = b'ILBM' + chunk(b'BMHD', head) + chunk(b'CMAP', bytes(c for rgb in palette for c in rgb)) \
        + chunk(b'BODY', bytes(body))
    return chunk(b'FORM', data)


def main():
    drawer = sys.argv[1]
    os.makedirs(drawer, exist_ok=True)
    name = sys.argv[2]
    colour, strokes = {'OK': ((0, 170, 40), TICK), 'Failed': ((210, 20, 20), CROSS)}[name]
    with open(os.path.join(drawer, 'Pixoo-' + name + '.iff'), 'wb') as f:
        f.write(ilbm(*picture(colour, strokes)))


if __name__ == '__main__':
    main()
