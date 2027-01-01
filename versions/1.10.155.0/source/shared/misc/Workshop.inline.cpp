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
#ifdef BETAVERSION
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bspathfinding/bsdynamicnavmesh.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/common/base/math/vector/hkvector4fcomparison.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/relarray/hkrelarray.h"
#include "havok/source/common/base/monitor/hkmonitorstream.h"
#include "havok/source/common/base/thread/thread/hkthreadlocaldata.h"
#include "havok/source/physics/physics/dynamics/material/hknpmaterial.h"
#include "shared/formcomponents/tesproduceform.h"
#include "shared/misc/vatseffectcontrol.h"
#include "shared/pathfinding/navmesh/navmesh.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/gameplay/bgscomponent.h"
#include "shared/tesforms/world/bgslocationreftype.h"
#endif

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

#ifdef BETAVERSION
template BGSComponent * GetFormAsTypeChecked<BGSComponent>(TESForm *);
template unsigned int hkVector4fComparison::anyIsSet<7>() const;
template void hkMemUtil::memCpyOneAligned<128, 16>(void *, void const *);
template hknpBodyId && std::move<hknpBodyId &>(hknpBodyId &);
template void hkVector4fComparison::set<2>();
template void hkVector4fComparison::set<4>();
template void hkVector4fComparison::set<5>();
template void hkVector4fComparison::set<6>();
template BSScrapArray<BGSLocation *>::BSScrapArray<BGSLocation *>();
template BSScrapArray<BSTTuple<TESBoundObject *, unsigned int>>::BSScrapArray<BSTTuple<TESBoundObject *, unsigned int>>();
template BSScrapArray<BSTTuple<TESForm *, unsigned int>>::BSScrapArray(unsigned int);
template BSTArray<unsigned int, BSTSmallArrayHeapAllocator<16>>::BSTArray<unsigned int, BSTSmallArrayHeapAllocator<16>>();
template BSTArray<BSTEventSink<PickRefUpdateEvent> *, BSTArrayHeapAllocator>::BSTArray<BSTEventSink<PickRefUpdateEvent> *, BSTArrayHeapAllocator>();
template BSTArray<BGSLocation *, BSScrapArrayAllocator>::BSTArray<BGSLocation *, BSScrapArrayAllocator>();
template BSTArray<bhkNPCollisionObject *, BSTArrayHeapAllocator>::BSTArray<bhkNPCollisionObject *, BSTArrayHeapAllocator>();
template BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSScrapArrayAllocator>::BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSScrapArrayAllocator>();
template BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTArray<BSTTuple<TESForm *, unsigned int>, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::BSTArray<BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSTEventSink<PickRefUpdateEvent> *>::BSTArrayConstIterator(BSTEventSink<PickRefUpdateEvent> *const *);
template BSTArrayConstIterator<ActorValueInfo *>::BSTArrayConstIterator(ActorValueInfo *const *);
template BSTArrayConstIterator<BSTTuple<BGSLocationRefType *, unsigned int>>::BSTArrayConstIterator(BSTTuple<BGSLocationRefType *, unsigned int> const *);
template BSTArrayConstIterator<BSTTuple<TESBoundObject *, unsigned int>>::BSTArrayConstIterator(BSTTuple<TESBoundObject *, unsigned int> const *);
template BSTArrayConstIterator<BSTTuple<TESForm *, unsigned int>>::BSTArrayConstIterator(BSTTuple<TESForm *, unsigned int> const *);
template BSTArrayConstIterator<BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount>>::BSTArrayConstIterator(BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount> const *);
template BSTArrayIterator<BSTEventSink<PickRefUpdateEvent> *>::BSTArrayIterator(BSTEventSink<PickRefUpdateEvent> **);
template BSTArrayIterator<ActorValueInfo *>::BSTArrayIterator(ActorValueInfo **);
template BSTArrayIterator<BSTTuple<TESBoundObject *, unsigned int>>::BSTArrayIterator(BSTTuple<TESBoundObject *, unsigned int> *);
template BSTArrayIterator<BSTTuple<TESForm *, unsigned int>>::BSTArrayIterator(BSTTuple<TESForm *, unsigned int> *);
template BSTArrayIterator<BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount>>::BSTArrayIterator(BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount> *);
template BSTEventSource<PickRefUpdateEvent>::BSTEventSource<PickRefUpdateEvent>();
template BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>();
template BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32>();
template BSTSmallArray<unsigned int, 4>::BSTSmallArray<unsigned int, 4>();
template BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>();
template BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSConnectPoint::Parent *);
template BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount>();
template BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(VatsEffectTarget *);
template BSTTuple<TESBoundObject *, unsigned int>::BSTTuple(TESBoundObject *const &, unsigned int const &);
template BSTTuple<TESBoundObject *, unsigned int>::BSTTuple(BSTTuple<TESBoundObject *, unsigned int> const &);
template BSTTuple<TESBoundObject *, unsigned int>::BSTTuple<TESBoundObject *, unsigned int>();
template BSTTuple<TESForm *, unsigned int>::BSTTuple(TESForm *const &, unsigned int const &);
template hkRelArray<unsigned char>::hkRelArray<unsigned char>();
template BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(bhkNPCollisionObject **, BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(hknpBodyId *, BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTArray<BSTEventSink<PickRefUpdateEvent> *, BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<PickRefUpdateEvent> *, BSTArrayHeapAllocator>();
template BSTArray<BGSLocation *, BSScrapArrayAllocator>::~BSTArray<BGSLocation *, BSScrapArrayAllocator>();
template BSTArray<bhkNPCollisionObject *, BSTArrayHeapAllocator>::~BSTArray<bhkNPCollisionObject *, BSTArrayHeapAllocator>();
template BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSScrapArrayAllocator>::~BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSScrapArrayAllocator>();
template BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSTArrayHeapAllocator>::~BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSTArrayHeapAllocator>();
template BSTArray<BSTTuple<TESForm *, unsigned int>, BSScrapArrayAllocator>::~BSTArray<BSTTuple<TESForm *, unsigned int>, BSScrapArrayAllocator>();
template BSTArray<BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::~BSTArray<BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSTEventSink<PickRefUpdateEvent> *>::~BSTArrayConstIterator<BSTEventSink<PickRefUpdateEvent> *>();
template BSTArrayConstIterator<ActorValueInfo *>::~BSTArrayConstIterator<ActorValueInfo *>();
template BSTArrayConstIterator<BSTTuple<BGSLocationRefType *, unsigned int>>::~BSTArrayConstIterator<BSTTuple<BGSLocationRefType *, unsigned int>>();
template BSTArrayConstIterator<BSTTuple<TESBoundObject *, unsigned int>>::~BSTArrayConstIterator<BSTTuple<TESBoundObject *, unsigned int>>();
template BSTArrayConstIterator<BSTTuple<TESForm *, unsigned int>>::~BSTArrayConstIterator<BSTTuple<TESForm *, unsigned int>>();
template BSTArrayConstIterator<BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount>>::~BSTArrayConstIterator<BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount>>();
template BSTArrayIterator<BSTEventSink<PickRefUpdateEvent> *>::~BSTArrayIterator<BSTEventSink<PickRefUpdateEvent> *>();
template BSTArrayIterator<ActorValueInfo *>::~BSTArrayIterator<ActorValueInfo *>();
template BSTArrayIterator<BSTTuple<TESBoundObject *, unsigned int>>::~BSTArrayIterator<BSTTuple<TESBoundObject *, unsigned int>>();
template BSTArrayIterator<BSTTuple<TESForm *, unsigned int>>::~BSTArrayIterator<BSTTuple<TESForm *, unsigned int>>();
template BSTArrayIterator<BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount>>::~BSTArrayIterator<BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount>>();
template BSTEventSink<LocationLinked::Event>::~BSTEventSink<LocationLinked::Event>();
template BSTEventSink<TESHarvestEvent::ItemHarvested>::~BSTEventSink<TESHarvestEvent::ItemHarvested>();
template hkRelArray<unsigned char>::~hkRelArray<unsigned char>();
template BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount>::operator=(BSConnectPoint::Parent *);
template BSTTuple<TESBoundObject *, unsigned int> & BSTTuple<TESBoundObject *, unsigned int>::operator=(BSTTuple<TESBoundObject *, unsigned int> const &);
template void hkPadSpu<char *>::operator=(char *);
template bool BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTArrayConstIterator<BSTEventSink<PickRefUpdateEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<PickRefUpdateEvent> *> const &) const;
template bool BSTArrayConstIterator<ActorValueInfo *>::operator!=(BSTArrayConstIterator<ActorValueInfo *> const &) const;
template bool BSTArrayConstIterator<BSTTuple<BGSLocationRefType *, unsigned int>>::operator!=(BSTArrayConstIterator<BSTTuple<BGSLocationRefType *, unsigned int>> const &) const;
template bool BSTArrayConstIterator<BSTTuple<TESBoundObject *, unsigned int>>::operator!=(BSTArrayConstIterator<BSTTuple<TESBoundObject *, unsigned int>> const &) const;
template bool BSTArrayConstIterator<BSTTuple<TESForm *, unsigned int>>::operator!=(BSTArrayConstIterator<BSTTuple<TESForm *, unsigned int>> const &) const;
template bool BSTArrayConstIterator<BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount>>::operator!=(BSTArrayConstIterator<BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount>> const &) const;
template bool BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template BSTEventSink<PickRefUpdateEvent> *const & BSTArray<BSTEventSink<PickRefUpdateEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BGSLocation *const & BSTArray<BGSLocation *, BSScrapArrayAllocator>::operator[](unsigned int) const;
template bhkNPCollisionObject *& BSTArray<bhkNPCollisionObject *, BSTArrayHeapAllocator>::operator[](unsigned int);
template bhkNPCollisionObject *const & BSTArray<bhkNPCollisionObject *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTTuple<TESBoundObject *, unsigned int> & BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSTArrayHeapAllocator>::operator[](unsigned int);
template SpecialRefData const & BSTArray<SpecialRefData, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template bhkNPCollisionObject * NiPointer<bhkNPCollisionObject>::operator->() const;
template bhkNPCollisionObject *const & BSTArrayConstIterator<bhkNPCollisionObject *>::operator*() const;
template BSTTuple<BGSLocationRefType *, unsigned int> const & BSTArrayConstIterator<BSTTuple<BGSLocationRefType *, unsigned int>>::operator*() const;
template BSTTuple<TESBoundObject *, unsigned int> const & BSTArrayConstIterator<BSTTuple<TESBoundObject *, unsigned int>>::operator*() const;
template BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount> const & BSTArrayConstIterator<BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount>>::operator*() const;
template BSTEventSink<PickRefUpdateEvent> *& BSTArrayIterator<BSTEventSink<PickRefUpdateEvent> *>::operator*() const;
template ActorValueInfo *& BSTArrayIterator<ActorValueInfo *>::operator*() const;
template BSTTuple<TESBoundObject *, unsigned int> & BSTArrayIterator<BSTTuple<TESBoundObject *, unsigned int>>::operator*() const;
template BSTTuple<TESForm *, unsigned int> & BSTArrayIterator<BSTTuple<TESForm *, unsigned int>>::operator*() const;
template BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount> & BSTArrayIterator<BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount>>::operator*() const;
template BSTArrayConstIterator<bhkNPCollisionObject *> & BSTArrayConstIterator<bhkNPCollisionObject *>::operator++();
template BSTArrayConstIterator<BSTTuple<BGSLocationRefType *, unsigned int>> & BSTArrayConstIterator<BSTTuple<BGSLocationRefType *, unsigned int>>::operator++();
template BSTArrayConstIterator<BSTTuple<TESBoundObject *, unsigned int>> & BSTArrayConstIterator<BSTTuple<TESBoundObject *, unsigned int>>::operator++();
template BSTArrayConstIterator<BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount>> & BSTArrayConstIterator<BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount>>::operator++();
template BSTArrayIterator<BSTEventSink<PickRefUpdateEvent> *> & BSTArrayIterator<BSTEventSink<PickRefUpdateEvent> *>::operator++();
template BSTArrayIterator<ActorValueInfo *> & BSTArrayIterator<ActorValueInfo *>::operator++();
template BSTArrayIterator<BSTTuple<TESBoundObject *, unsigned int>> & BSTArrayIterator<BSTTuple<TESBoundObject *, unsigned int>>::operator++();
template BSTArrayIterator<BSTTuple<TESForm *, unsigned int>> & BSTArrayIterator<BSTTuple<TESForm *, unsigned int>>::operator++();
template BSTArrayIterator<BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount>> & BSTArrayIterator<BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount>>::operator++();
template bool ArrayEqualFunctor<BSTEventSink<PickRefUpdateEvent> *, BSTEventSink<PickRefUpdateEvent> *>::operator()(BSTEventSink<PickRefUpdateEvent> *const &, BSTEventSink<PickRefUpdateEvent> *const &) const;
template bool ArrayEqualFunctor<BGSLocation *, BGSLocation *>::operator()(BGSLocation *const &, BGSLocation *const &) const;
template bool ArrayEqualFunctor<hknpBodyId, hknpBodyId>::operator()(hknpBodyId const &, hknpBodyId const &) const;
template void BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor::operator()(unsigned int const &);
template unsigned int BSTArray<unsigned int, BSTSmallArrayHeapAllocator<16>>::Add(unsigned int const &);
template unsigned int BSTArray<BSTEventSink<PickRefUpdateEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<PickRefUpdateEvent> *const &);
template unsigned int BSTArray<bhkNPCollisionObject *, BSTArrayHeapAllocator>::Add(bhkNPCollisionObject *const &);
template unsigned int BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSTArrayHeapAllocator>::Add(BSTTuple<TESBoundObject *, unsigned int> const &);
template unsigned int BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32>::Add(hknpBodyId &&);
template unsigned int BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32>::Add(hknpBodyId const &);
template bool BSTScrapSet<unsigned int>::AddElement(unsigned int const &);
template unsigned int BSTArray<unsigned int, BSTSmallArrayHeapAllocator<16>>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<PickRefUpdateEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<bhkNPCollisionObject *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<TESForm *, unsigned int>, BSScrapArrayAllocator>::AddUninitialized();
template BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template void BSTArray<BSTEventSink<PickRefUpdateEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BGSLocation *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<bhkNPCollisionObject *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTTuple<TESForm *, unsigned int>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTHashMapBase<BSTHashMapTraits<unsigned int, unsigned int, BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::Clear(bool);
template void BSTScrapSet<unsigned int>::Clear(bool);
template void BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
template void BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
template void BSTArray<bhkNPCollisionObject *, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<unsigned int, BSTSmallArrayHeapAllocator<16>>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<PickRefUpdateEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BGSLocation *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<bhkNPCollisionObject *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<TESForm *, unsigned int>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>::End() const;
template BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32>::End() const;
template unsigned int BGSTypedKeywordValueArray<9>::FindKeyword(BGSKeyword *) const;
template bool BSTScrapSet<unsigned int>::GetIsElement(unsigned int const &) const;
template BGSKeyword * BGSTypedKeywordValue<9>::GetKeyword() const;
template bool BGSTypedKeywordValueArray<9>::HasKeyword(BGSKeyword *) const;
template bool BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSTTuple<TESForm *, unsigned int>, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template void BSTArray<BSTEventSink<PickRefUpdateEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template char const * BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>::Page const *);
template char const * BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32>::Page const *);
template bhkNPCollisionObject *const * BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>::Page const *);
template hknpBodyId const * BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32>::Page const *);
template unsigned int BSTArray<bhkNPCollisionObject *, BSTArrayHeapAllocator>::QAllocSize() const;
template unsigned int BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSTArrayHeapAllocator>::QAllocSize() const;
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, unsigned int, BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::QContainsKey(unsigned int const &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::QContainsKey(BSTScatterTableEntry<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &) const;
template bool BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::QContainsKeyImpl(unsigned int const &) const;
template bool BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template bool BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template DynamicNavmesh *& BSTSingletonSDMBase<BSTSDMTraits<DynamicNavmesh, BSTSingletonSDMOpStaticBuffer<DynamicNavmesh>>>::QInstancePtr();
template unsigned int BGSTypedKeywordValueArray<9>::QSize() const;
template unsigned int BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template unsigned int BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template void BSTEventSource<PickRefUpdateEvent>::RegisterSink(BSTEventSink<PickRefUpdateEvent> *);
template void BSTArray<unsigned int, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<PickRefUpdateEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTTuple<TESBoundObject *, unsigned int>::Set(BSTTuple<TESBoundObject *, unsigned int> const &);
template bool BSTArray<bhkNPCollisionObject *, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, unsigned int, BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::SetAt(unsigned int const &, unsigned int const &);
template bool BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::SetAtImpl(unsigned int const &, unsigned int const &);
template bool BSTArray<bhkNPCollisionObject *, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSTArrayHeapAllocator>::SetSize(unsigned int);
template void BSTEventSource<PickRefUpdateEvent>::UnregisterSink(BSTEventSink<PickRefUpdateEvent> *);
template void hkRelArray<unsigned char>::_setOffset(int);
template void hkRelArray<unsigned char>::_setSize(int);
template BSTArrayIterator<BSTEventSink<PickRefUpdateEvent> *> BSTArray<BSTEventSink<PickRefUpdateEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<ActorValueInfo *> BSTArray<ActorValueInfo *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<bhkNPCollisionObject *> BSTArray<bhkNPCollisionObject *, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<bhkNPCollisionObject *> BSTArray<bhkNPCollisionObject *, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<BSTTuple<BGSLocationRefType *, unsigned int>> BSTArray<BSTTuple<BGSLocationRefType *, unsigned int>, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<BSTTuple<TESBoundObject *, unsigned int>> BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSScrapArrayAllocator>::begin();
template BSTArrayConstIterator<BSTTuple<TESBoundObject *, unsigned int>> BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSScrapArrayAllocator>::begin() const;
template BSTArrayIterator<BSTTuple<TESBoundObject *, unsigned int>> BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTTuple<TESForm *, unsigned int>> BSTArray<BSTTuple<TESForm *, unsigned int>, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::begin() const;
template BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>::begin() const;
template BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32>::begin() const;
template BSTArrayIterator<BSTEventSink<PickRefUpdateEvent> *> BSTArray<BSTEventSink<PickRefUpdateEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<ActorValueInfo *> BSTArray<ActorValueInfo *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<bhkNPCollisionObject *> BSTArray<bhkNPCollisionObject *, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<bhkNPCollisionObject *> BSTArray<bhkNPCollisionObject *, BSTArrayHeapAllocator>::end() const;
template BSTArrayConstIterator<BSTTuple<BGSLocationRefType *, unsigned int>> BSTArray<BSTTuple<BGSLocationRefType *, unsigned int>, BSTArrayHeapAllocator>::end() const;
template BSTArrayIterator<BSTTuple<TESBoundObject *, unsigned int>> BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSScrapArrayAllocator>::end();
template BSTArrayConstIterator<BSTTuple<TESBoundObject *, unsigned int>> BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSScrapArrayAllocator>::end() const;
template BSTArrayIterator<BSTTuple<TESBoundObject *, unsigned int>> BSTArray<BSTTuple<TESBoundObject *, unsigned int>, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTTuple<TESForm *, unsigned int>> BSTArray<BSTTuple<TESForm *, unsigned int>, BSScrapArrayAllocator>::end();
template BSTArrayIterator<BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::end() const;
template BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>::end() const;
template BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32>::end() const;
template hkMonitorStream * hkThreadLocalData<hkMonitorStream *>::getData() const;
template int hkArrayBase<hknpMaterial>::getSize() const;
template char * hkPadSpu<char *>::val() const;
#endif
