# Setup

## The original files

Each program needs its executable and its PDB:

| Version | Files |
|---|---|
| `1.10.155.0/fallout4_pc_final` | `Fallout4.exe`, `Fallout4.pdb` |
| `1.10.155.0/fallout4_pc_beta` | `Fallout4Beta.exe`, `Fallout4Beta.pdb` |

`python bootstrap.py --orig FOLDER` checks their SHA-256 and links or copies them to `orig/<version>/`. One program is enough; the other is left out.
Never commit them.

## What bootstrap.py does

1. It downloads [delink](https://github.com/HaydnTrigg/delink), [objdiff-cli](https://github.com/encounter/objdiff) and, except on Windows,
   [wibo](https://github.com/decompals/wibo), which runs the compiler without Wine. Each has a fixed SHA-256.
2. It gets Visual C++ 2012 Update 5 (`cl` 17.00.61030) and the headers of the Windows 8 SDK from Microsoft's own disc images. Only the packages
   that are needed are downloaded, 270 MB of 3 GB, and nothing is installed: see [tools/get_compiler.py](../tools/get_compiler.py).
3. It splits each program into the original's objects with the help of its PDB, in `build/<version>/target`. This takes some minutes, and only happens
   again when something changed.
4. It writes `build.ninja`, `objdiff.json` and `compile_commands.json`. Run it again after adding a file or a part, or editing `config/`.

Everything it makes is in `build/`, about 4 GB.

## Other compilers

About a thousand functions of libpng, PCRE, expat, nvapi and DirectX were built with Visual C++ 2005, 2008 and 2010. Their source is there, but
`bootstrap.py` does not get these compilers, so it is not built: `config.json` names the compiler of such files. f4_decomp has scripts for them.

## Large classes on Linux

wibo 1.3.0 ends without a message for some files: those with a class of more than about 1,000 methods, such as `Actor`, and those for which the compiler throws and catches an
exception of its own, as it does for `d3d11.h`. [`tools/wibo/exceptions.patch`](../tools/wibo/exceptions.patch) adds both to wibo: memory that is committed when it is touched, and
structured exception handling. Apply it to the source of version 1.3.0, build it with `docker build --platform linux/386 --target export --output out .`, and set `WIBO` to the full
path of `out/wibo` before you run `bootstrap.py`. The compiled code is the same as on Windows, where none of this is needed.
