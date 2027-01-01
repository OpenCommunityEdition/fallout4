# Matching

## What a match says

`tools/match.py` and `tools/progress.py` compare every function with the program itself. A function matches when

- all its bytes are the original's, apart from those that depend on where things are, and
- everything it refers to is where the original refers to: the function or variable with that name in the PDB. Constants are compared by what they
  hold. A variable without a name in the PDB has to be the same one everywhere in its object.

A match says nothing about names, types and comments, and the exception data is not compared. objdiff compares the same functions in the split objects, with its
own rules: see its percentage as a guide, and `match.py` for the verdict.

Functions count once, by address. The total is that of all functions in the PDB, also those nobody has written source for.

## Names

The PDB has the original's names. Where the source already says the same as the original, the compiler makes the same name. Elsewhere
`config/<build>/names/<file>.json` says what the original calls a function or variable: `{part: {our name: original name}}`. The names are put into the
object after compiling. When you give something its real declaration, take its line out.
Names of unnamed namespaces and lambdas hold a hash of the file's path, so they stand there as `?A0x@` and `<lambda_1>`, counted from the top of the object.

An original name that ends in `+0x10` is a place inside that variable: the source does not declare the whole of it yet.

Names such as `BSCullingGroup_AccumulatePasses` were made from the PDB's `BSCullingGroup::AccumulatePasses`. They stand where the source has no such class yet.

## Parts

The original compiled each file as one. Ours cannot always: code that matches with other flags, or that brings its own version of a shared header, does not go
together yet. So `AIProcess.cpp` can have `AIProcess.part2.cpp` and so on beside it. Each is compiled with the flags in `config.json`, and they are
joined into one object before the comparison. Fewer parts are better.

## What is left

- **One set of types.** A function in `namespace f4m_...` has its own copies of the types it uses. Move them into `include/`, and the function out of the namespace.
- **Real declarations**, with the class, the parameters and the return type that the PDB gives.
- **Parts** that can be joined.
- **`unplaced/`**: functions of 1.10.163 that have no certain counterpart in 1.10.155. They changed between the two, or are new.
- **Small inline functions.** f4_decomp never listed about 150,000 of them, 2.4 MB of code, because they have no exception entry.
- **The beta's own code**: assertions, which hold the original's file names and line numbers, and what the other program has inlined.

## Checking a change

`python tools/progress.py --check` compares with the list of functions that matched before, `config/<version>/matched.txt`. `--update` writes it.
