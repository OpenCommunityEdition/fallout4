// The inline functions and templates of headers that the original's compiler wrote out for BSPathManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSPathManager;

#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstlocklessqueue.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bspathfinding/bsnavmeshrender.h"
#include "bspathfinding/bspathingnode.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingsearchraycast.h"
#include "bspathfinding/bspathingsolution.h"
#include "bspathfinding/bspathmanager.h"
#include "bspathfinding/movementmanager.h"
#include "bspathfinding/movementmessage.h"
#include "bssystem/bstmessagequeue.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template unsigned int BSCRC32::CRC<BSPathingRequest *>(BSPathingRequest *const &, unsigned int);
template unsigned int BSCRC32::CRC<BSPathingRequest *>(BSPathingRequest *const &, unsigned int, BSIntToType<8>);
template void BSTArray<BSRayCastPath *, BSTArrayHeapAllocator>::ConstructItems<BSRayCastPath *const &>(unsigned int, unsigned int, BSRayCastPath *const &);
template void BSTArray<BSRayCastPathRequest *, BSTArrayHeapAllocator>::ConstructItems<BSRayCastPathRequest *const &>(unsigned int, unsigned int, BSRayCastPathRequest *const &);
template void BSTArray<BSPathingNode, BSScrapArrayAllocator>::ConstructItems<BSPathingNode const &>(unsigned int, unsigned int, BSPathingNode const &);
template BSTArray<BSRayCastPath *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSRayCastPathRequest *, BSTArrayHeapAllocator>::BSTArray();
template BSTCommonStaticMessageQueue<NiPointer<NiAVObject>, 256>::BSTCommonStaticMessageQueue();
template BSTMessageQueue<NiPointer<NiAVObject>>::BSTMessageQueue();
template BSTScatterTableDefaultHashPolicy<BSPathingRequest *>::BSTScatterTableDefaultHashPolicy();
template BSTLocklessQueue::ObjMultiProdCons<NiPointer<NiAVObject>, 256, 0>::ObjMultiProdCons();
template BSTLocklessQueue::PtrMultiProdCons<NiPointer<NiAVObject>, 512, 0>::PtrMultiProdCons();
template BSTArray<BSRayCastPath *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSRayCastPathRequest *, BSTArrayHeapAllocator>::~BSTArray();
template BSTCommonStaticMessageQueue<NiPointer<NiAVObject>, 256>::~BSTCommonStaticMessageQueue();
template BSTMessageQueue<NiPointer<NiAVObject>>::~BSTMessageQueue();
template BSTScatterTableDefaultHashPolicy<BSPathingRequest *>::~BSTScatterTableDefaultHashPolicy();
template BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<NiPointer<NiAVObject>, 512, 0>, NiPointer<NiAVObject>, 256, 0>::~ObjQueueBase();
template BSRayCastPath *& BSTArray<BSRayCastPath *, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSRayCastPathRequest *& BSTArray<BSRayCastPathRequest *, BSTArrayHeapAllocator>::operator[](unsigned int);
template unsigned int BSTArray<BSRayCastPath *, BSTArrayHeapAllocator>::Add(BSRayCastPath *const &);
template unsigned int BSTArray<BSRayCastPathRequest *, BSTArrayHeapAllocator>::Add(BSRayCastPathRequest *const &);
template unsigned int BSTArray<BSPathingNode, BSScrapArrayAllocator>::Add(BSPathingNode const &);
template void BSTLocklessQueue::PtrMultiProdCons<NiPointer<NiAVObject>, 512, 0>::Add(NiPointer<NiAVObject> *);
template unsigned int BSTArray<BSRayCastPath *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSRayCastPathRequest *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSActorPathingMessage, BSTSmallArrayHeapAllocator<24>>::AddUninitialized();
template unsigned int BSTArray<BSPathingNode, BSScrapArrayAllocator>::AddUninitialized();
template NiPointer<NiAVObject> * BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<NiPointer<NiAVObject>, 512, 0>, NiPointer<NiAVObject>, 256, 0>::AllocObject();
template void BSTArray<BSRayCastPath *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSRayCastPathRequest *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTLocklessQueue::PtrMultiProdCons<NiPointer<NiAVObject>, 512, 0>::Clear();
template NiPointer<NiAVObject> * BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<NiPointer<NiAVObject>, 512, 0>, NiPointer<NiAVObject>, 256, 0>::Consume();
template void BSTArray<BSRayCastPath *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSRayCastPathRequest *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<NiPointer<NiAVObject>, 512, 0>, NiPointer<NiAVObject>, 256, 0>::FreeObject(NiPointer<NiAVObject> *);
template BSActorPathingMessage & BSTArray<BSActorPathingMessage, BSTSmallArrayHeapAllocator<24>>::GetFirst();
template unsigned int BSTScatterTableDefaultHashPolicy<BSPathingRequest *>::Hash(BSPathingRequest *const &) const;
template void BSTArray<BSActorPathingMessage, BSTSmallArrayHeapAllocator<24>>::MoveItems(unsigned int, unsigned int, unsigned int);
template NiPointer<NiAVObject> * BSTLocklessQueue::PtrMultiProdCons<NiPointer<NiAVObject>, 512, 0>::Next();
template void BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<NiPointer<NiAVObject>, 512, 0>, NiPointer<NiAVObject>, 256, 0>::Produce(NiPointer<NiAVObject> *);
template unsigned int BSTArray<BSPathingNode, BSScrapArrayAllocator>::QAllocSize() const;
template MovementManager & BSTSingletonExplicit<MovementManager>::QInstance();
template BSNavmeshRender & BSTSingletonSDM<BSNavmeshRender, BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSNavmeshRender & BSTSingletonSDMBase<BSTSDMTraits<BSNavmeshRender, BSTSingletonSDMOpStaticBuffer<BSNavmeshRender>>>::QInstance();
template BSNavmeshRender *& BSTSingletonSDMBase<BSTSDMTraits<BSNavmeshRender, BSTSingletonSDMOpStaticBuffer<BSNavmeshRender>>>::QInstancePtr();
template struct Emit<NiPointer<NiNode> & (BSNavmeshRender::*)(), &BSNavmeshRender::QRootDrawNode>;
template MovementManager *& BSTSingletonExplicit<MovementManager>::QinstancePtr();
template void BSTArray<BSActorPathingMessage, BSTSmallArrayHeapAllocator<24>>::Remove(unsigned int, unsigned int);
template bool BSTArray<BSPathingNode, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
template void BSTLocklessQueue::PtrMultiProdCons<NiPointer<NiAVObject>, 512, 0>::Sync(BSIntToType<0>);
template bool BSTCommonStaticMessageQueue<NiPointer<NiAVObject>, 256>::TryPop(NiPointer<NiAVObject> &);
template bool BSTCommonStaticMessageQueue<NiPointer<NiAVObject>, 256>::TryPush(NiPointer<NiAVObject> const &);

#ifdef BETAVERSION
template BSPathingNode & BSTArray<BSPathingNode, BSScrapArrayAllocator>::operator[](unsigned int);
template void BSTArray<BSPathingNode, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template bool BSTArray<BSPathingNode, BSScrapArrayAllocator>::SetSize(unsigned int);
#endif
