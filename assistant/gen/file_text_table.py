#!/usr/bin/env python3
# Writes assistant/src/FileTextTable.inc: the code points a file's text may keep on its way to Claude (FileText.h).
# Kept: General_Category L*, M*, N*, P*, S*, and U+0020; minus every Default_Ignorable_Code_Point. Everything else
# goes: Cc, Cf, Cs, Co, Cn, Zl, Zp, the other Zs, and the default-ignorables (variation selectors, the fillers, the tag
# block). Categories: Python's unicodedata (its unidata_version is written into the table, and checked). The
# default-ignorables: Unicode 15.1's DerivedCoreProperties.txt, Default_Ignorable_Code_Point, copied below.
# Run: python3 -I assistant/gen/file_text_table.py > assistant/src/FileTextTable.inc
import sys
import unicodedata

VERSION = "15.1.0"
if unicodedata.unidata_version != VERSION:
    sys.exit("this table is Unicode %s; this Python's is %s" % (VERSION, unicodedata.unidata_version))

DEFAULT_IGNORABLE = [  # DerivedCoreProperties-15.1.0.txt, Default_Ignorable_Code_Point
    (0x00AD, 0x00AD), (0x034F, 0x034F), (0x061C, 0x061C), (0x115F, 0x1160), (0x17B4, 0x17B5), (0x180B, 0x180F),
    (0x200B, 0x200F), (0x202A, 0x202E), (0x2060, 0x206F), (0x3164, 0x3164), (0xFE00, 0xFE0F), (0xFEFF, 0xFEFF),
    (0xFFA0, 0xFFA0), (0xFFF0, 0xFFF8), (0x1BCA0, 0x1BCA3), (0x1D173, 0x1D17A), (0xE0000, 0xE0FFF),
]


def ignorable(c):
    return any(lo <= c <= hi for lo, hi in DEFAULT_IGNORABLE)


def kind(c):
    if c == 0x20:
        return 1
    if ignorable(c):
        return 0
    cat = unicodedata.category(chr(c))
    if cat[0] == "M":
        return 2  # a mark: kept only after a base
    if cat[0] in "LNPS":
        return 1
    return 0


ranges = []
for c in range(0x110000):
    k = kind(c)
    if k == 0:
        continue
    if ranges and ranges[-1][2] == k and ranges[-1][1] == c - 1:
        ranges[-1][1] = c
    else:
        ranges.append([c, c, k])

print("// Written by assistant/gen/file_text_table.py: do not edit. Unicode %s." % VERSION)
print("// {first, last, 1 kept | 2 a mark, kept after a base}; every code point not in a range goes.")
print("inline constexpr const char* kFileTextUnicode = \"%s\";" % VERSION)
print("inline constexpr FileTextRange kFileTextRanges[] = {")
for lo, hi, k in ranges:
    print("    {0x%X, 0x%X, %d}," % (lo, hi, k))
print("};")
