# About the project

## The versions

A build is named after its version, and each of its programs `PROGRAM_PLATFORM_PROFILE`. Together they are the name of a version:
`1.10.155.0/fallout4_pc_final`. The folders in `config/`, `orig/` and `build/` and the targets of ninja have that name, and the option `-v` of the tools
takes a part that no other version has, such as `-v beta`.

| Version | Executable | Built (UTC) | |
|---|---|---|---|
| `1.10.155.0/fallout4_pc_final` | `Fallout4.exe` | Oct 20 2019 15:04:46 | `x64 Release Final`, optimized: very close to the release 1.10.163 |
| `1.10.155.0/fallout4_pc_beta` | `Fallout4Beta.exe` | Oct 20 2019 14:47:50 | `x64 Release Beta`, optimized, with assertions and more members in some classes: half again as many functions |

Both use the same source and the same compiled objects. Other flags for the beta, such as `/EHa` or `/Ob1`, gain next to nothing: what it lacks is its own code,
which the source could have under a macro.

## Where the source came from

It was written for 1.10.163 by the contributors of [f4_decomp](https://github.com/momusdigital/f4_decomp), function by function, without the original's files. Each
function was found in 1.10.155 by its size and its place among the others, and put in the file that the PDB names for its object. The comparison with
the program then confirmed it, and every address that two functions share had to be the same for both.

Comments such as `// src: PC_PDB_2019 0x141c02740` are from that project, and their addresses can be those of 1.10.163. The address after `// @f4` is that of 1.10.155.

## The headers

The PDB holds every class with its members, methods and the names of their parameters, and the file and line where it was defined. The headers were written from that:
over 5,000 files with 12,600 classes, in the original's order. Templates were generalized from their instantiations. Places marked `TODO` could not be told from
the PDB alone. Enumerations whose file it does not give are in `<folder>enums.h`, and classes of a `.cpp` in `<file>.local.h`.

## Layout

| Path | Contents |
|---|---|
| `config/<version>/config.json` | the executable, compiler and flags |
| `config/<version>/objects.json` | the source file of every original object, also of those without source yet |
| `config/<version>/matched.txt` | the functions that match, by address |
| `config/<build>/names/` | what the original calls things that have another name in the source: see [Matching](matching.md#names) |
| `versions/<build>/source` | the source and headers, in the folders of the original. Headers have lower-case names, as in the PDB |
| `versions/<build>/include` | older shared headers of f4_decomp, which the source still uses and the original's headers will replace |
| `versions/<build>/unplaced` | functions of 1.10.163 without a place in this build; not compiled |
| `versions/<build>/source/external` | among others libpng, PCRE, expat and zlib: the sources of their authors, unmodified, under their own licenses |
| `tools/` | the comparison, and what `bootstrap.py` needs |

The folders are those of `g:\_F4\Code\GameSln` in the PDB, in lower case as it has them. Havok, Scaleform and the other libraries were built elsewhere and have a
folder each. Files have the name of their object.
