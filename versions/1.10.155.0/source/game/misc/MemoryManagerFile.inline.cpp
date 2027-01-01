// The inline functions and templates of headers that the original's compiler wrote out for MemoryManagerFile.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstsingleton.h"
#include "bscore/imemorymanagerfile.h"

template BSTSingletonExplicit<IMemoryManagerFileFactory>::BSTSingletonExplicit<IMemoryManagerFileFactory>();
template BSTSingletonExplicit<IMemoryManagerFileFactory>::~BSTSingletonExplicit<IMemoryManagerFileFactory>();
template IMemoryManagerFileFactory *& BSTSingletonExplicit<IMemoryManagerFileFactory>::QinstancePtr();
