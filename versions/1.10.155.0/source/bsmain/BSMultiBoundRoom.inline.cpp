// The inline functions and templates of headers that the original's compiler wrote out for BSMultiBoundRoom.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSMultiBoundRoom;
class __declspec(dllexport) BSCullingProcess;
#ifdef BETAVERSION
class __declspec(dllexport) NiCullingProcess;
#endif

#include "bscore/bstarray.h"
#include "bsmain/bscullingprocess.h"
#include "bsmain/bsmultibound.h"
#include "bsmain/bsmultiboundroom.h"
#include "bsmain/bsocclusionshape.h"
#include "bsmain/bsportal.h"
#include "bsshader/bslight.h"
#include "gamebryo/corelibs/nimain/niaccumulator.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitlistbase.h"
#include "gamebryo/corelibs/nimain/nitpointerallocator.h"
#include "gamebryo/corelibs/nimain/nitpointerlistbase.h"
#ifdef BETAVERSION
#include "gamebryo/corelibs/nimain/nicullingprocess.h"
#endif

template BSTArray<BSLight *, BSTArrayHeapAllocator>::BSTArray();
template NiTListBase<NiTPointerAllocator<unsigned __int64>, BSOcclusionShape *>::NiTListBase();
template NiTListBase<NiTPointerAllocator<unsigned __int64>, BSPortal *>::NiTListBase();
template NiTListBase<NiTPointerAllocator<unsigned __int64>, NiPointer<BSMultiBound>>::NiTListBase();
template BSTArray<BSLight *, BSTArrayHeapAllocator>::~BSTArray();
template NiTListBase<NiTPointerAllocator<unsigned __int64>, BSOcclusionShape *>::~NiTListBase();
template NiTListBase<NiTPointerAllocator<unsigned __int64>, BSPortal *>::~NiTListBase();
template NiTListBase<NiTPointerAllocator<unsigned __int64>, NiPointer<BSMultiBound>>::~NiTListBase();
template NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, BSOcclusionShape *>::~NiTPointerListBase();
template NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, BSPortal *>::~NiTPointerListBase();
template NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, NiPointer<BSMultiBound>>::~NiTPointerListBase();
template void NiTListBase<NiTPointerAllocator<unsigned __int64>, BSOcclusionShape *>::AddNodeTail(NiTListItem<BSOcclusionShape *> *);
template void NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, BSOcclusionShape *>::AddTail(BSOcclusionShape *const &);
template void BSTArray<BSLight *, BSTArrayHeapAllocator>::Clear(bool);
template void NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, NiPointer<BSMultiBound>>::DeleteItem(NiTListItem<NiPointer<BSMultiBound>> *);
template void BSTArray<BSLight *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void * NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, BSOcclusionShape *>::FindPos(BSOcclusionShape *const &, void *) const;
template NiTListItem<BSOcclusionShape *> * NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, BSOcclusionShape *>::NewItem();
template void NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, BSPortal *>::RemoveAll();
template void NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, NiPointer<BSMultiBound>>::RemoveAll();
template BSOcclusionShape * NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, BSOcclusionShape *>::RemoveHead();
template BSOcclusionShape * NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, BSOcclusionShape *>::RemovePos(void *&);
template BSOcclusionShape * NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, BSOcclusionShape *>::RemoveTail();

#ifdef BETAVERSION
template unsigned int NiTListBase<NiTPointerAllocator<unsigned __int64>, NiPointer<BSMultiBound>>::GetSize() const;
#endif
