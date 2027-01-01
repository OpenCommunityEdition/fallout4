// The inline functions and templates of headers that the original's compiler wrote out for BSTreeNode.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSTreeNode;

#include "bscore/bstarray.h"
#include "bsmain/bsnodevisitation.h"
#include "bsshader/bstreenode.h"
#include "bsshader/bstreenode.local.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/gamebryoenums.h"

template bool BSTArray<NiAVObject *, BSTArrayHeapAllocator>::CopyTo<NiAVObject *, BSTArrayHeapAllocator>(BSTArray<NiAVObject *, BSTArrayHeapAllocator> &) const;
template BSVisit::BSVisitControl BSVisit::TraverseScenegraphAVObjects<DoFindBones>(NiAVObject *, DoFindBones &);
template BSTArray<NiAVObject *, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template bool BSTArray<NiAVObject *, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template void BSTArray<NiAVObject *, BSTArrayHeapAllocator>::SetAt(unsigned int, NiAVObject *const &);
template BSTArrayConstIterator<NiAVObject *> BSTArray<NiAVObject *, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<NiAVObject *> BSTArray<NiAVObject *, BSTArrayHeapAllocator>::end() const;
