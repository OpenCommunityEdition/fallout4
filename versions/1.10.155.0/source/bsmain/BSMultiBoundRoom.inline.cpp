// The inline functions and templates of headers that the original's compiler wrote out for BSMultiBoundRoom.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstarray.h"
#include "bsmain/bsocclusionshape.h"
#include "bsmain/bsportal.h"
#include "bsshader/bslight.h"
#include "gamebryo/corelibs/nimain/nitlistbase.h"
#include "gamebryo/corelibs/nimain/nitpointerallocator.h"
#include "gamebryo/corelibs/nimain/nitpointerlistbase.h"

template BSTArray<BSLight *, BSTArrayHeapAllocator>::BSTArray<BSLight *, BSTArrayHeapAllocator>();
template NiTListBase<NiTPointerAllocator<unsigned __int64>, BSOcclusionShape *>::NiTListBase<NiTPointerAllocator<unsigned __int64>, BSOcclusionShape *>();
template NiTListBase<NiTPointerAllocator<unsigned __int64>, BSPortal *>::NiTListBase<NiTPointerAllocator<unsigned __int64>, BSPortal *>();
template BSTArray<BSLight *, BSTArrayHeapAllocator>::~BSTArray<BSLight *, BSTArrayHeapAllocator>();
template NiTListBase<NiTPointerAllocator<unsigned __int64>, BSOcclusionShape *>::~NiTListBase<NiTPointerAllocator<unsigned __int64>, BSOcclusionShape *>();
template NiTListBase<NiTPointerAllocator<unsigned __int64>, BSPortal *>::~NiTListBase<NiTPointerAllocator<unsigned __int64>, BSPortal *>();
template NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, BSOcclusionShape *>::~NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, BSOcclusionShape *>();
template NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, BSPortal *>::~NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, BSPortal *>();
template void NiTListBase<NiTPointerAllocator<unsigned __int64>, BSOcclusionShape *>::AddNodeTail(NiTListItem<BSOcclusionShape *> *);
template void NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, BSOcclusionShape *>::AddTail(BSOcclusionShape *const &);
template void BSTArray<BSLight *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSLight *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void * NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, BSOcclusionShape *>::FindPos(BSOcclusionShape *const &, void *) const;
template NiTListItem<BSOcclusionShape *> * NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, BSOcclusionShape *>::NewItem();
template void NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, BSPortal *>::RemoveAll();
template BSOcclusionShape * NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, BSOcclusionShape *>::RemoveHead();
template BSOcclusionShape * NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, BSOcclusionShape *>::RemovePos(void *&);
template BSOcclusionShape * NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, BSOcclusionShape *>::RemoveTail();
