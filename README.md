<h1 align="center">Fallout 4 Decompilation</h1>

<p align="center">
  A matching decompilation of Fallout 4: source that compiles to the same code.
</p>

<p align="center">
  <a href="#progress"><img src="https://img.shields.io/badge/Programs_complete-0%20of%202-brightgreen?style=for-the-badge" alt="Programs complete"></a>
  <a href="LICENSE"><img src="https://img.shields.io/badge/License-AGPL--3.0-blue?style=for-the-badge" alt="License: AGPL-3.0"></a>
</p>

<p align="center">
  <a href="https://discord.gg/opence"><img src="https://raw.githubusercontent.com/OpenCommunityEdition/halo2/main/docs/discord.svg" alt="Join our Discord" width="470"></a>
</p>

> [!IMPORTANT]
> No game files, SDKs or compilers are included. You need your own copy of a build below.

## Progress

<!-- progress: written by `ninja readme`, do not edit -->
### In progress

| Build | Date | Description | Program&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp; | Profile | Code matched | Functions |
|---|---|---|---|---|---|--:|
| [`1.10.155.0`](versions/1.10.155.0/source) | Oct&nbsp;20&nbsp;2019<br>15:04:46 | Release build | <img src="docs/icons/windows.svg" width="14" height="14" alt="Windows">&nbsp;fallout4 | <img src="https://img.shields.io/badge/final-2471a3" height="16" alt="final"> | `██████████████████░░` **93.4%** | 376,914 / 418,816 |
| [`1.10.155.0`](versions/1.10.155.0/source) | Oct&nbsp;20&nbsp;2019<br>14:47:50 | Test build | <img src="docs/icons/windows.svg" width="14" height="14" alt="Windows">&nbsp;fallout4 | <img src="https://img.shields.io/badge/beta-c0392b" height="16" alt="beta"> | `████████░░░░░░░░░░░░` **44.6%** | 340,050 / 616,793 |
<!-- /progress -->

How to read a version, `1.10.155.0`: it is the one that the programs carry. The release that followed is `1.10.163.0`. The two programs are of the same
version and the same source, built 17 minutes apart:

- **final** is the configuration `x64 Release Final`, that of the released game.
- **beta** is `x64 Release Beta`, a test build: it has assertions, and some classes have more members. The source is that of the final program so far, so the
  functions in which the two differ do not match yet.

[What each version is](docs/project.md#the-versions). The comparison covers individual functions, all that the PDB names: [what a match says](docs/matching.md#what-a-match-says).
Most of those that are missing are small inline functions nobody has written out yet. The project does not link a playable game.

The source is that of [f4_decomp](https://github.com/momusdigital/f4_decomp), which matches 1.10.163, sorted into the original's files and given the original's
names. Most functions still stand in a namespace of their own, with their own copy of the types they use.

## Getting started

You need Python 3.12+, [ninja](https://ninja-build.org/), [7-Zip](https://www.7-zip.org/) and the original files of a build with their PDB, on Linux (x86-64) or
Windows.

```shell
python -m pip install -r requirements.txt
python bootstrap.py --orig "path/to/the/build"
ninja 1.10.155.0    # or just ninja for all
ninja progress      # compare with the programs
```

`bootstrap.py` downloads the tools and Microsoft's compiler: see [docs/setup.md](docs/setup.md).

## Contributing

Pick a file in `versions/<build>/source`, open this folder in [objdiff](https://github.com/encounter/objdiff) 3.x or run
`python tools/match.py <file>`, and check with `python tools/progress.py --check` that everything else still matches.
What is left: [shared types, real declarations, and one part for each file](docs/matching.md#what-is-left). Questions are welcome on
[Discord](https://discord.gg/opence).

**Guides:** [Matching](docs/matching.md) · [Setup](docs/setup.md) · [About the project](docs/project.md)

## Credits

The contributors of [f4decomp.com](https://f4decomp.com), who wrote this source for 1.10.163: see [CREDITS.md](CREDITS.md).

## License

[AGPL-3.0](LICENSE), for the code in this repository only; libpng, PCRE, expat and zlib keep their own licenses. The source this began with was dedicated to
the public domain (CC0 1.0) by the contributors of f4_decomp, and stays so in their repository. An unofficial fan project, not made or endorsed by Bethesda
Softworks, ZeniMax or Microsoft. Fallout is a trademark of ZeniMax Media Inc. To have something changed or removed as its rights holder, write to
contact@f4decomp.com.
