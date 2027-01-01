// The inline functions and templates of headers that the original's compiler wrote out for HeapBlocks.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) HeapBlock;
class __declspec(dllexport) HeapBlockFreeHead;

#include "bscore/bscoreutils.h"
#include "bscore/heapblocks.h"
#include "bscore/heapblocks.local.h"

template void BSSwap<HeapBlockFreeHead *>(HeapBlockFreeHead *&, HeapBlockFreeHead *&);
template HeapBlockFreeHead *&& std::move<HeapBlockFreeHead *&>(HeapBlockFreeHead *&);
