// The inline functions and templates of headers that the original's compiler wrote out for PipboyMapMenu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace LocalMapPostRendered { struct __declspec(dllexport) Event; }
class __declspec(dllexport) PipboyMapData;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoreutils.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bsfixedstring.h"
#include "game/interface/menus/pipboymapmenu.h"
#include "game/interface/pipboyarray.h"
#include "game/interface/pipboymapdata.h"
#include "game/interface/pipboyobject.h"
#include "game/interface/pipboyprimitivevalue.h"
#include "game/interface/pipboyvalue.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/extradata/mapmarkerdata.h"
#include "shared/misc/bgslocalizedstring.h"
#include "shared/misc/handletypes.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/world/tesobjectrefr.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template PipboyPrimitiveValue<unsigned char> * BSBetaDyncast<PipboyPrimitiveValue<unsigned char> *, PipboyValue *>(PipboyValue *);
template PipboyPrimitiveValue<unsigned int> * BSBetaDyncast<PipboyPrimitiveValue<unsigned int> *, PipboyValue *>(PipboyValue *);
template PipboyPrimitiveValue<BSStringT<char, -1, ::DynamicMemoryManagementPol>> * BSBetaDyncast<PipboyPrimitiveValue<BSStringT<char, -1, ::DynamicMemoryManagementPol>> *, PipboyValue *>(PipboyValue *);
template PipboyPrimitiveValue<BGSLocalizedString> * BSBetaDyncast<PipboyPrimitiveValue<BGSLocalizedString> *, PipboyValue *>(PipboyValue *);
template void BSTArray<BSTEventSink<LocalMapCameraUpdate::Event> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<LocalMapCameraUpdate::Event> *const &>(unsigned int, unsigned int, BSTEventSink<LocalMapCameraUpdate::Event> *const &);
template void BSTArray<BSTEventSink<LocalMapPostRendered::Event> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<LocalMapPostRendered::Event> *const &>(unsigned int, unsigned int, BSTEventSink<LocalMapPostRendered::Event> *const &);
template void BSTArray<BSTEventSink<LocalMapRendered::Event> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<LocalMapRendered::Event> *const &>(unsigned int, unsigned int, BSTEventSink<LocalMapRendered::Event> *const &);
template unsigned int Find<BSTEventSink<LocalMapCameraUpdate::Event> *, ArrayEqualFunctor<BSTEventSink<LocalMapCameraUpdate::Event> *, BSTEventSink<LocalMapCameraUpdate::Event> *>, BSTArrayHeapAllocator, BSTEventSink<LocalMapCameraUpdate::Event> *>(BSTArray<BSTEventSink<LocalMapCameraUpdate::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<LocalMapCameraUpdate::Event> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<LocalMapCameraUpdate::Event> *, BSTEventSink<LocalMapCameraUpdate::Event> *> const &);
template unsigned int Find<BSTEventSink<LocalMapCameraUpdate::Event> *, BSTArrayHeapAllocator, BSTEventSink<LocalMapCameraUpdate::Event> *>(BSTArray<BSTEventSink<LocalMapCameraUpdate::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<LocalMapCameraUpdate::Event> *const &);
template unsigned int Find<BSTEventSink<LocalMapPostRendered::Event> *, ArrayEqualFunctor<BSTEventSink<LocalMapPostRendered::Event> *, BSTEventSink<LocalMapPostRendered::Event> *>, BSTArrayHeapAllocator, BSTEventSink<LocalMapPostRendered::Event> *>(BSTArray<BSTEventSink<LocalMapPostRendered::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<LocalMapPostRendered::Event> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<LocalMapPostRendered::Event> *, BSTEventSink<LocalMapPostRendered::Event> *> const &);
template unsigned int Find<BSTEventSink<LocalMapPostRendered::Event> *, BSTArrayHeapAllocator, BSTEventSink<LocalMapPostRendered::Event> *>(BSTArray<BSTEventSink<LocalMapPostRendered::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<LocalMapPostRendered::Event> *const &);
template unsigned int Find<BSTEventSink<LocalMapRendered::Event> *, ArrayEqualFunctor<BSTEventSink<LocalMapRendered::Event> *, BSTEventSink<LocalMapRendered::Event> *>, BSTArrayHeapAllocator, BSTEventSink<LocalMapRendered::Event> *>(BSTArray<BSTEventSink<LocalMapRendered::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<LocalMapRendered::Event> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<LocalMapRendered::Event> *, BSTEventSink<LocalMapRendered::Event> *> const &);
template unsigned int Find<BSTEventSink<LocalMapRendered::Event> *, BSTArrayHeapAllocator, BSTEventSink<LocalMapRendered::Event> *>(BSTArray<BSTEventSink<LocalMapRendered::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<LocalMapRendered::Event> *const &);
template PipboyPrimitiveValue<unsigned int> const * PipboyArray::GetElement<PipboyPrimitiveValue<unsigned int>>(unsigned int) const;
template PipboyPrimitiveValue<unsigned char> const * PipboyObject::GetPrimitiveMember<unsigned char>(BSFixedString const &) const;
template PipboyPrimitiveValue<unsigned int> * PipboyObject::GetPrimitiveMember<unsigned int>(BSFixedString const &);
template PipboyPrimitiveValue<unsigned int> const * PipboyObject::GetPrimitiveMember<unsigned int>(BSFixedString const &) const;
template PipboyPrimitiveValue<BSStringT<char, -1, ::DynamicMemoryManagementPol>> const * PipboyObject::GetPrimitiveMember<BSStringT<char, -1, ::DynamicMemoryManagementPol>>(BSFixedString const &) const;
template PipboyPrimitiveValue<BGSLocalizedString> const * PipboyObject::GetPrimitiveMember<BGSLocalizedString>(BSFixedString const &) const;
template bool IsInArray<BSTEventSink<LocalMapCameraUpdate::Event> *, ArrayEqualFunctor<BSTEventSink<LocalMapCameraUpdate::Event> *, BSTEventSink<LocalMapCameraUpdate::Event> *>, BSTArrayHeapAllocator, BSTEventSink<LocalMapCameraUpdate::Event> *>(BSTArray<BSTEventSink<LocalMapCameraUpdate::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<LocalMapCameraUpdate::Event> *const &, ArrayEqualFunctor<BSTEventSink<LocalMapCameraUpdate::Event> *, BSTEventSink<LocalMapCameraUpdate::Event> *> const &);
template bool IsInArray<BSTEventSink<LocalMapCameraUpdate::Event> *, BSTArrayHeapAllocator, BSTEventSink<LocalMapCameraUpdate::Event> *>(BSTArray<BSTEventSink<LocalMapCameraUpdate::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<LocalMapCameraUpdate::Event> *const &);
template bool IsInArray<BSTEventSink<LocalMapPostRendered::Event> *, ArrayEqualFunctor<BSTEventSink<LocalMapPostRendered::Event> *, BSTEventSink<LocalMapPostRendered::Event> *>, BSTArrayHeapAllocator, BSTEventSink<LocalMapPostRendered::Event> *>(BSTArray<BSTEventSink<LocalMapPostRendered::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<LocalMapPostRendered::Event> *const &, ArrayEqualFunctor<BSTEventSink<LocalMapPostRendered::Event> *, BSTEventSink<LocalMapPostRendered::Event> *> const &);
template bool IsInArray<BSTEventSink<LocalMapPostRendered::Event> *, BSTArrayHeapAllocator, BSTEventSink<LocalMapPostRendered::Event> *>(BSTArray<BSTEventSink<LocalMapPostRendered::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<LocalMapPostRendered::Event> *const &);
template bool IsInArray<BSTEventSink<LocalMapRendered::Event> *, ArrayEqualFunctor<BSTEventSink<LocalMapRendered::Event> *, BSTEventSink<LocalMapRendered::Event> *>, BSTArrayHeapAllocator, BSTEventSink<LocalMapRendered::Event> *>(BSTArray<BSTEventSink<LocalMapRendered::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<LocalMapRendered::Event> *const &, ArrayEqualFunctor<BSTEventSink<LocalMapRendered::Event> *, BSTEventSink<LocalMapRendered::Event> *> const &);
template bool IsInArray<BSTEventSink<LocalMapRendered::Event> *, BSTArrayHeapAllocator, BSTEventSink<LocalMapRendered::Event> *>(BSTArray<BSTEventSink<LocalMapRendered::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<LocalMapRendered::Event> *const &);
template BSTArray<BSTEventSink<LocalMapCameraUpdate::Event> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTEventSink<LocalMapPostRendered::Event> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTEventSink<LocalMapRendered::Event> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSTEventSink<LocalMapCameraUpdate::Event> *>::BSTArrayConstIterator(BSTEventSink<LocalMapCameraUpdate::Event> *const *);
template BSTArrayConstIterator<BSTEventSink<LocalMapPostRendered::Event> *>::BSTArrayConstIterator(BSTEventSink<LocalMapPostRendered::Event> *const *);
template BSTArrayConstIterator<BSTEventSink<LocalMapRendered::Event> *>::BSTArrayConstIterator(BSTEventSink<LocalMapRendered::Event> *const *);
template BSTArrayConstIterator<PipboyObject *>::BSTArrayConstIterator(PipboyObject *const *);
template BSTArrayIterator<BSTEventSink<LocalMapCameraUpdate::Event> *>::BSTArrayIterator(BSTEventSink<LocalMapCameraUpdate::Event> **);
template BSTArrayIterator<BSTEventSink<LocalMapPostRendered::Event> *>::BSTArrayIterator(BSTEventSink<LocalMapPostRendered::Event> **);
template BSTArrayIterator<BSTEventSink<LocalMapRendered::Event> *>::BSTArrayIterator(BSTEventSink<LocalMapRendered::Event> **);
template BSTEventSource<LocalMapCameraUpdate::Event>::BSTEventSource();
template BSTEventSource<LocalMapPostRendered::Event>::BSTEventSource();
template BSTEventSource<LocalMapRendered::Event>::BSTEventSource();
#ifndef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MapMarkerData const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage> const *);
#endif
#ifndef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, PipboyObject *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, PipboyObject *, ::BSTScatterTableDefaultKVStorage> const *);
#endif
template BSTArray<BSTEventSink<LocalMapCameraUpdate::Event> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSink<LocalMapPostRendered::Event> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSink<LocalMapRendered::Event> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTEventSink<LocalMapCameraUpdate::Event> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<LocalMapPostRendered::Event> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<LocalMapRendered::Event> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<PipboyObject *>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<LocalMapCameraUpdate::Event> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<LocalMapPostRendered::Event> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<LocalMapRendered::Event> *>::~BSTArrayIterator();
template BSTScatterTableBase<BSTScatterTableTraits<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MapMarkerData const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::~ConstIterator();
template BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::~ConstIterator();
template bool BSTArrayConstIterator<BSTEventSink<LocalMapCameraUpdate::Event> *>::operator!=(BSTArrayConstIterator<BSTEventSink<LocalMapCameraUpdate::Event> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<LocalMapPostRendered::Event> *>::operator!=(BSTArrayConstIterator<BSTEventSink<LocalMapPostRendered::Event> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<LocalMapRendered::Event> *>::operator!=(BSTArrayConstIterator<BSTEventSink<LocalMapRendered::Event> *> const &) const;
template bool BSTArrayConstIterator<PipboyObject *>::operator!=(BSTArrayConstIterator<PipboyObject *> const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MapMarkerData const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator!=(BSTScatterTableBase<BSTScatterTableTraits<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MapMarkerData const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator!=(BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &) const;
template BSTEventSink<LocalMapCameraUpdate::Event> *const & BSTArray<BSTEventSink<LocalMapCameraUpdate::Event> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<LocalMapPostRendered::Event> *const & BSTArray<BSTEventSink<LocalMapPostRendered::Event> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<LocalMapRendered::Event> *const & BSTArray<BSTEventSink<LocalMapRendered::Event> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template struct EmitConversion<PipboyPrimitiveValue<unsigned char>, unsigned char>;
template struct EmitConversion<PipboyPrimitiveValue<unsigned int>, unsigned int>;
template struct EmitConversion<PipboyPrimitiveValue<BSStringT<char, -1, ::DynamicMemoryManagementPol>>, BSStringT<char, -1, ::DynamicMemoryManagementPol>>;
template struct EmitConversion<PipboyPrimitiveValue<BGSLocalizedString>, BGSLocalizedString>;
template PipboyObject *const & BSTArrayConstIterator<PipboyObject *>::operator*() const;
template BSTEventSink<LocalMapCameraUpdate::Event> *& BSTArrayIterator<BSTEventSink<LocalMapCameraUpdate::Event> *>::operator*() const;
template BSTEventSink<LocalMapPostRendered::Event> *& BSTArrayIterator<BSTEventSink<LocalMapPostRendered::Event> *>::operator*() const;
template BSTEventSink<LocalMapRendered::Event> *& BSTArrayIterator<BSTEventSink<LocalMapRendered::Event> *>::operator*() const;
template BSTArrayConstIterator<PipboyObject *> & BSTArrayConstIterator<PipboyObject *>::operator++();
template BSTArrayIterator<BSTEventSink<LocalMapCameraUpdate::Event> *> & BSTArrayIterator<BSTEventSink<LocalMapCameraUpdate::Event> *>::operator++();
template BSTArrayIterator<BSTEventSink<LocalMapPostRendered::Event> *> & BSTArrayIterator<BSTEventSink<LocalMapPostRendered::Event> *>::operator++();
template BSTArrayIterator<BSTEventSink<LocalMapRendered::Event> *> & BSTArrayIterator<BSTEventSink<LocalMapRendered::Event> *>::operator++();
template BSTScatterTableBase<BSTScatterTableTraits<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MapMarkerData const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const & BSTScatterTableBase<BSTScatterTableTraits<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MapMarkerData const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator++();
template BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const & BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator++();
template bool ArrayEqualFunctor<BSTEventSink<LocalMapCameraUpdate::Event> *, BSTEventSink<LocalMapCameraUpdate::Event> *>::operator()(BSTEventSink<LocalMapCameraUpdate::Event> *const &, BSTEventSink<LocalMapCameraUpdate::Event> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<LocalMapPostRendered::Event> *, BSTEventSink<LocalMapPostRendered::Event> *>::operator()(BSTEventSink<LocalMapPostRendered::Event> *const &, BSTEventSink<LocalMapPostRendered::Event> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<LocalMapRendered::Event> *, BSTEventSink<LocalMapRendered::Event> *>::operator()(BSTEventSink<LocalMapRendered::Event> *const &, BSTEventSink<LocalMapRendered::Event> *const &) const;
template unsigned int BSTArray<BSTEventSink<LocalMapCameraUpdate::Event> *, BSTArrayHeapAllocator>::Add(BSTEventSink<LocalMapCameraUpdate::Event> *const &);
template unsigned int BSTArray<BSTEventSink<LocalMapPostRendered::Event> *, BSTArrayHeapAllocator>::Add(BSTEventSink<LocalMapPostRendered::Event> *const &);
template unsigned int BSTArray<BSTEventSink<LocalMapRendered::Event> *, BSTArrayHeapAllocator>::Add(BSTEventSink<LocalMapRendered::Event> *const &);
template unsigned int BSTArray<BSTEventSink<LocalMapCameraUpdate::Event> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<LocalMapPostRendered::Event> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<LocalMapRendered::Event> *, BSTArrayHeapAllocator>::AddUninitialized();
template BSTScatterTableBase<BSTScatterTableTraits<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MapMarkerData const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MapMarkerData const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BeginImpl() const;
template BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BeginImpl() const;
template void BSTArray<BSTEventSink<LocalMapCameraUpdate::Event> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<LocalMapPostRendered::Event> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<LocalMapRendered::Event> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<LocalMapCameraUpdate::Event> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<LocalMapPostRendered::Event> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<LocalMapRendered::Event> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MapMarkerData const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MapMarkerData const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::EndImpl() const;
template BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::EndImpl() const;
template BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MapMarkerData const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetOccupied(BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage> const *);
template BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, PipboyObject *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetOccupied(BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, PipboyObject *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, PipboyObject *, ::BSTScatterTableDefaultKVStorage> const *);
template void BSTArray<BSTEventSink<LocalMapCameraUpdate::Event> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<LocalMapPostRendered::Event> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<LocalMapRendered::Event> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTEventSource<LocalMapCameraUpdate::Event>::Notify(LocalMapCameraUpdate::Event const &);
template void BSTEventSource<LocalMapPostRendered::Event>::Notify(LocalMapPostRendered::Event const &);
template void BSTEventSource<LocalMapRendered::Event>::Notify(LocalMapRendered::Event const &);
template BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> HandleDetail::AsKeyStorage<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, PipboyObject *>::QKey() const;
template MapMarkerData const *const & BSTScatterTableDefaultKVStorage<MapMarkerData const *, PipboyObject *>::QKey() const;
template MapMarkerData const *const & BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, PipboyObject *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template PipboyObject *const & HandleDetail::AsKeyStorage<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, PipboyObject *>::QValue() const;
template PipboyObject *const & BSTScatterTableDefaultKVStorage<MapMarkerData const *, PipboyObject *>::QValue() const;
template PipboyObject *const & BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template PipboyObject *const & BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, PipboyObject *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template void BSTEventSource<LocalMapCameraUpdate::Event>::RegisterSink(BSTEventSink<LocalMapCameraUpdate::Event> *);
template void BSTEventSource<LocalMapPostRendered::Event>::RegisterSink(BSTEventSink<LocalMapPostRendered::Event> *);
template void BSTEventSource<LocalMapRendered::Event>::RegisterSink(BSTEventSink<LocalMapRendered::Event> *);
template void BSTArray<BSTEventSink<LocalMapCameraUpdate::Event> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<LocalMapPostRendered::Event> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<LocalMapRendered::Event> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTEventSource<LocalMapCameraUpdate::Event>::UnregisterSink(BSTEventSink<LocalMapCameraUpdate::Event> *);
template void BSTEventSource<LocalMapPostRendered::Event>::UnregisterSink(BSTEventSink<LocalMapPostRendered::Event> *);
template void BSTEventSource<LocalMapRendered::Event>::UnregisterSink(BSTEventSink<LocalMapRendered::Event> *);
template BSTArrayIterator<BSTEventSink<LocalMapCameraUpdate::Event> *> BSTArray<BSTEventSink<LocalMapCameraUpdate::Event> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<LocalMapPostRendered::Event> *> BSTArray<BSTEventSink<LocalMapPostRendered::Event> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<LocalMapRendered::Event> *> BSTArray<BSTEventSink<LocalMapRendered::Event> *, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<PipboyObject *> BSTArray<PipboyObject *, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<BSTEventSink<LocalMapCameraUpdate::Event> *> BSTArray<BSTEventSink<LocalMapCameraUpdate::Event> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<LocalMapPostRendered::Event> *> BSTArray<BSTEventSink<LocalMapPostRendered::Event> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<LocalMapRendered::Event> *> BSTArray<BSTEventSink<LocalMapRendered::Event> *, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<PipboyObject *> BSTArray<PipboyObject *, BSTArrayHeapAllocator>::end() const;

#ifdef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MapMarkerData const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<MapMarkerData const *, PipboyObject *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, PipboyObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, PipboyObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, PipboyObject *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, PipboyObject *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int);
#endif
