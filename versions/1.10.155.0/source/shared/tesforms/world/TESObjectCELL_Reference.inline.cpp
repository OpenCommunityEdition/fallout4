// The inline functions and templates of headers that the original's compiler wrote out for TESObjectCELL_Reference.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSFadeNode;
class __declspec(dllexport) NiAVObject;
class __declspec(dllexport) BSNonReentrantSpinLock;

#include "bscore/bscoretypes.h"
#include "bscore/bsnonreentrantspinlock.h"
#include "bscore/bstscattertable.h"
#include "bsmain/bsmultibound.h"
#include "bsmain/bsmultiboundnode.h"
#include "bsmain/bsmultiboundshape.h"
#include "bsmain/bsportal.h"
#include "bsshader/bsfadenode.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/nimain/nitlistbase.h"
#include "gamebryo/corelibs/nimain/nitpointerallocator.h"
#include "gamebryo/corelibs/nimain/nitpointerlistbase.h"

template unsigned int BSCRC32::CRC<BSMultiBoundNode *>(BSMultiBoundNode *const &, unsigned int);
template unsigned int BSCRC32::CRC<BSMultiBoundNode *>(BSMultiBoundNode *const &, unsigned int, BSIntToType<8>);
template NiPointer<BSMultiBoundNode>::NiPointer(NiPointer<BSMultiBoundNode> const &);
template NiPointer<BSMultiBound> & NiPointer<BSMultiBound>::operator=(NiPointer<BSMultiBound> const &);
template NiPointer<BSMultiBoundNode> & NiPointer<BSMultiBoundNode>::operator=(BSMultiBoundNode *);
template bool NiPointer<NiNode>::operator==(NiPointer<NiNode> const &) const;
template BSMultiBoundShape * NiPointer<BSMultiBoundShape>::operator->() const;
template void NiTListBase<NiTPointerAllocator<unsigned __int64>, BSPortal *>::AddNodeTail(NiTListItem<BSPortal *> *);
template void NiTListBase<NiTPointerAllocator<unsigned __int64>, NiPointer<BSMultiBound>>::AddNodeTail(NiTListItem<NiPointer<BSMultiBound>> *);
template void NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, BSPortal *>::AddTail(BSPortal *const &);
template void NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, NiPointer<BSMultiBound>>::AddTail(NiPointer<BSMultiBound> const &);
template unsigned int NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject>>>::GetAllocatedSize() const;
template unsigned int NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject>>>::GetGrowBy() const;
template unsigned int BSTScatterTableDefaultHashPolicy<BSMultiBoundNode *>::Hash(BSMultiBoundNode *const &) const;
template NiTListItem<BSPortal *> * NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, BSPortal *>::NewItem();
template NiTListItem<NiPointer<BSMultiBound>> * NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, NiPointer<BSMultiBound>>::NewItem();
