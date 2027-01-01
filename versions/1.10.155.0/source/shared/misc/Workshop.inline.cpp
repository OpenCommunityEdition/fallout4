// The inline functions and templates of headers that the original's compiler wrote out for Workshop.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstbtree.h"
#include "bscore/bstevent.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscrapset.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bsttuple.h"
#include "bshavok/bhknpcollisionobject.h"
#include "bshavok/bsconnectpoint.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/bgsplayerevents.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "shared/ai/actorvalue.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/gameplay/bgsacousticspace.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/gameplay/bgslistform.h"
#include "shared/tesforms/gameplay/bgsmaterialtype.h"
#include "shared/tesforms/objects/bgsconstructibleobject.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectmisc.h"
#include "shared/tesforms/world/bgslocation.h"

template bool BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount>::operator==<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount> const &) const;
template unsigned int BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSScrapArrayAllocator>::Add<TESBoundObject *, unsigned int>(TESBoundObject *, unsigned int);
template unsigned int BSTArray<BSTTuple<TESForm *, unsigned int>, BSScrapArrayAllocator>::Add<TESForm *, unsigned int>(TESForm *, unsigned int);
template unsigned int AddUnique<unsigned int, BSTArrayHeapAllocator>(BSTArray<unsigned int, BSTArrayHeapAllocator> &, unsigned int const &);
template unsigned int AddUnique<hknpBodyId, BSTObjectArenaScrapAlloc, 32>(BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32> &, hknpBodyId const &);
template hkPadSpu<float> BSAbs<hkPadSpu<float>>(hkPadSpu<float>);
template int BSCompare<unsigned short>(unsigned short, unsigned short);
template int BSCompare<int>(int, int);
template void BSTArray<unsigned int, BSTSmallArrayHeapAllocator<16>>::ConstructItems<unsigned int const &>(unsigned int, unsigned int, unsigned int const &);
template void BSTArray<BSTEventSink<PickRefUpdateEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<PickRefUpdateEvent> *const &>(unsigned int, unsigned int, BSTEventSink<PickRefUpdateEvent> *const &);
template void BSTArray<bhkNPCollisionObject *, BSTArrayHeapAllocator>::ConstructItems<bhkNPCollisionObject *const &>(unsigned int, unsigned int, bhkNPCollisionObject *const &);
template void BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSTArrayHeapAllocator>::ConstructItems<BSTTuple<TESBoundObject *, unsigned int> const &>(unsigned int, unsigned int, BSTTuple<TESBoundObject *, unsigned int> const &);
template void BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSScrapArrayAllocator>::ConstructItems<TESBoundObject *, unsigned int>(unsigned int, unsigned int, TESBoundObject *, unsigned int);
template void BSTArray<BSTTuple<TESForm *, unsigned int>, BSScrapArrayAllocator>::ConstructItems<TESForm *, unsigned int>(unsigned int, unsigned int, TESForm *, unsigned int);
template bool BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSScrapArrayAllocator>::CopyTo<BSTTuple<TESBoundObject *, unsigned int>, BSTArrayHeapAllocator>(BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSTArrayHeapAllocator> &) const;
template unsigned int Find<BSTEventSink<PickRefUpdateEvent> *, ArrayEqualFunctor<BSTEventSink<PickRefUpdateEvent> *, BSTEventSink<PickRefUpdateEvent> *>, BSTArrayHeapAllocator, BSTEventSink<PickRefUpdateEvent> *>(BSTArray<BSTEventSink<PickRefUpdateEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<PickRefUpdateEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<PickRefUpdateEvent> *, BSTEventSink<PickRefUpdateEvent> *> const &);
template unsigned int Find<BSTEventSink<PickRefUpdateEvent> *, BSTArrayHeapAllocator, BSTEventSink<PickRefUpdateEvent> *>(BSTArray<BSTEventSink<PickRefUpdateEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<PickRefUpdateEvent> *const &);
template unsigned int Find<BGSLocation *, ArrayEqualFunctor<BGSLocation *, BGSLocation *>, BSScrapArrayAllocator, BGSLocation *>(BSTArray<BGSLocation *, BSScrapArrayAllocator> const &, BGSLocation *const &, unsigned int, ArrayEqualFunctor<BGSLocation *, BGSLocation *> const &);
template unsigned int Find<BGSLocation *, BSScrapArrayAllocator, BGSLocation *>(BSTArray<BGSLocation *, BSScrapArrayAllocator> const &, BGSLocation *const &);
template unsigned int Find<hknpBodyId, ArrayEqualFunctor<hknpBodyId, hknpBodyId>, BSTObjectArenaScrapAlloc, hknpBodyId, 32>(BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32> const &, hknpBodyId const &, ArrayEqualFunctor<hknpBodyId, hknpBodyId> const &);
template unsigned int Find<hknpBodyId, BSTObjectArenaScrapAlloc, hknpBodyId, 32>(BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32> const &, hknpBodyId const &);
template BGSAcousticSpace * GetFormAsTypeChecked<BGSAcousticSpace>(TESForm *);
template BGSConstructibleObject * GetFormAsTypeChecked<BGSConstructibleObject>(TESForm *);
template BGSListForm * GetFormAsTypeChecked<BGSListForm>(TESForm *);
template BGSMaterialType * GetFormAsTypeChecked<BGSMaterialType>(TESForm *);
template TESObjectMISC * GetFormAsTypeChecked<TESObjectMISC>(TESForm *);
template bool IsInArray<BSTEventSink<PickRefUpdateEvent> *, ArrayEqualFunctor<BSTEventSink<PickRefUpdateEvent> *, BSTEventSink<PickRefUpdateEvent> *>, BSTArrayHeapAllocator, BSTEventSink<PickRefUpdateEvent> *>(BSTArray<BSTEventSink<PickRefUpdateEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<PickRefUpdateEvent> *const &, ArrayEqualFunctor<BSTEventSink<PickRefUpdateEvent> *, BSTEventSink<PickRefUpdateEvent> *> const &);
template bool IsInArray<BSTEventSink<PickRefUpdateEvent> *, BSTArrayHeapAllocator, BSTEventSink<PickRefUpdateEvent> *>(BSTArray<BSTEventSink<PickRefUpdateEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<PickRefUpdateEvent> *const &);
template ActorValueInfo * BGSDefaultObject::QFormT<ActorValueInfo>() const;
template bool BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Search<BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node const *, unsigned int const &, BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &);
template bool BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::SearchAtRoot<BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(unsigned int const &, BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &) const;
template bool BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::SetAtImpl<BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(unsigned int const &, unsigned int const &, BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &);
