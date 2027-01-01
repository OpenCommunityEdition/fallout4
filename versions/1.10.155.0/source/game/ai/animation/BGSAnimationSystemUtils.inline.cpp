// The inline functions and templates of headers that the original's compiler wrote out for BGSAnimationSystemUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSILookAtModifierSingleton;
class __declspec(dllexport) BSIPassByTargetTriggerModifierSingleton;
class __declspec(dllexport) BSIRagdollContactListenerModifierSingleton;
class __declspec(dllexport) IAnimationClipLoaderSingleton;

#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bsttuple.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/animation/animationgraph.h"
#include "game/ai/animation/bslookatmodifierinterface.h"
#include "game/ai/animation/bspassbytargettriggermodifierinterface.h"
#include "game/ai/animation/bsragdollcontactlistenermodifierinterface.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/behavior/behavior/generator/clip/ianimationcliploadersingleton.h"
#include "havok/source/behavior/custom/modifier/bslookat/bsilookatmodifiersingleton.h"
#include "havok/source/behavior/custom/modifier/bspassbytargettrigger/bsipassbytargettriggermodifiersingleton.h"
#include "havok/source/behavior/custom/modifier/bsragdollcontactlistener/bsiragdollcontactlistenermodifiersingleton.h"
#include "havok/source/behavior/utilities/physics/interface/hkbragdollinterface.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "shared/animation/bgsbehaviorrootdata.h"

template void BSSwap<SubgraphHandle>(SubgraphHandle &, SubgraphHandle &);
template unsigned int BSCRC32::CRC<short>(short const &, unsigned int);
template unsigned int BSCRC32::CRC<short>(short const &, unsigned int, BSIntToType<2>);
template void BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32>::CopyTo<BSTObjectArenaHeapAlloc, 32>(BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaHeapAlloc, 32> &) const;
template bool BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8>>::CopyTo<BSFixedString, BSTObjectArenaScrapAlloc, 32>(BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<short, short, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<short, short, BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<short>(BSTScatterTableEntry<short, short, BSTScatterTableDefaultKVStorage> const *, unsigned int, short const &, short &) const;
template BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier> && std::move<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier> &>(BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier> &);
template BSTTuple<BSFixedString, bool> && std::move<BSTTuple<BSFixedString, bool> &>(BSTTuple<BSFixedString, bool> &);
template SubgraphHandle && std::move<SubgraphHandle &>(SubgraphHandle &);
template BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32>();
template BSTObjectArena<BGSBehaviorRootData, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena<BGSBehaviorRootData, BSTObjectArenaScrapAlloc, 32>();
template BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32>();
template BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>::BSTTuple(BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier> &&);
template BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>::BSTTuple(BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier> const &);
template BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>::BSTTuple(BSTTuple<BSFixedString, bool> const &, SubgraphIdentifier const &);
template BSTTuple<BSFixedString, bool>::BSTTuple(BSTTuple<BSFixedString, bool> &&);
template BSTTuple<BSFixedString, bool>::BSTTuple(BSTTuple<BSFixedString, bool> const &);
template BSTTuple<BSFixedString, bool>::BSTTuple(BSFixedString const &, bool const &);
template BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier> *, BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaHeapAlloc, 32>::Page::Page(BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaHeapAlloc, 32>::Page **&);
template BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32>();
template BSTObjectArena<BGSBehaviorRootData, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena<BGSBehaviorRootData, BSTObjectArenaScrapAlloc, 32>();
template BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32>();
template bool BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template BSFixedString & BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8>>::operator[](unsigned int);
template hkRefPtr<hkReferencedObject const> const & hkArrayBase<hkRefPtr<hkReferencedObject const>>::operator[](int) const;
template hkReferencedObject const * hkRefPtr<hkReferencedObject const>::operator->() const;
template BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier> & BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator*();
template BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32>::Iterator & BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator++();
template BSStaticStringT<260> & BSStaticStringT<260>::operator+=(BSStaticStringT<260> const &);
template unsigned int BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaHeapAlloc, 32>::Add(BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier> const &);
template unsigned int BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32>::Add(BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier> &&);
template unsigned int BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32>::Add(SubgraphHandle const &);
template BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template void BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTObjectArena<BGSBehaviorRootData, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
template void BSTObjectArena<BGSBehaviorRootData, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
template void BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8>>::ConstructDefaultItems(unsigned int, unsigned int);
template AnimationGraph * BSTSingletonSDMOpStaticBuffer<AnimationGraph>::Create();
template BSLookAtModifierInterface * BSTSingletonSDMOpStaticBuffer<BSLookAtModifierInterface>::Create();
template BSPassByTargetTriggerModifierInterface * BSTSingletonSDMOpStaticBuffer<BSPassByTargetTriggerModifierInterface>::Create();
template BSRagdollContactListenerModifierInterface * BSTSingletonSDMOpStaticBuffer<BSRagdollContactListenerModifierInterface>::Create();
template void BSTSingletonSDMOpStaticBuffer<AnimationGraph>::Destroy(AnimationGraph *);
template void BSTSingletonSDMOpStaticBuffer<BSLookAtModifierInterface>::Destroy(BSLookAtModifierInterface *);
template void BSTSingletonSDMOpStaticBuffer<BSPassByTargetTriggerModifierInterface>::Destroy(BSPassByTargetTriggerModifierInterface *);
template BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32>::End() const;
template bool BSTHashMapBase<BSTHashMapTraits<short, short, BSTDefaultScatterTable<short, short>>>::GetAt(short const &, short &) const;
template BSTScatterTableEntry<short, short, BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<short, short, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<short, short, BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<short, short, BSTScatterTableDefaultKVStorage> const *, unsigned int, short const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<short, short, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<short, short, BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(short const &, short &) const;
template unsigned int BSTScatterTableDefaultHashPolicy<short>::Hash(short const &) const;
template BSTScatterTableEntry<short, short, BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<short, short, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<short, short, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<short, short, BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<short, short, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<short>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<short, short, BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTSingletonSDM<AnimationGraph, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<BSLookAtModifierInterface, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<BSPassByTargetTriggerModifierInterface, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDM<BSRagdollContactListenerModifierInterface, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<AnimationGraph, BSTSingletonSDMOpStaticBuffer<AnimationGraph>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSLookAtModifierInterface, BSTSingletonSDMOpStaticBuffer<BSLookAtModifierInterface>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSPassByTargetTriggerModifierInterface, BSTSingletonSDMOpStaticBuffer<BSPassByTargetTriggerModifierInterface>>>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSRagdollContactListenerModifierInterface, BSTSingletonSDMOpStaticBuffer<BSRagdollContactListenerModifierInterface>>>::InitSDM();
template void BSTSingletonSDM<AnimationGraph, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSLookAtModifierInterface, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSPassByTargetTriggerModifierInterface, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<AnimationGraph, BSTSingletonSDMOpStaticBuffer<AnimationGraph>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSLookAtModifierInterface, BSTSingletonSDMOpStaticBuffer<BSLookAtModifierInterface>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSPassByTargetTriggerModifierInterface, BSTSingletonSDMOpStaticBuffer<BSPassByTargetTriggerModifierInterface>>>::KillSDM();
template char const * BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaHeapAlloc, 32>::PageEnd(BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaHeapAlloc, 32>::Page const *);
template char const * BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32>::Page const *);
template BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier> const * BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaHeapAlloc, 32>::PageEndT(BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaHeapAlloc, 32>::Page const *);
template BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier> const * BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32>::Page const *);
template BGSBehaviorRootData const * BSTObjectArena<BGSBehaviorRootData, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<BGSBehaviorRootData, BSTObjectArenaScrapAlloc, 32>::Page const *);
template void * BSTSingletonSDMOpStaticBuffer<AnimationGraph>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BSLookAtModifierInterface>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BSPassByTargetTriggerModifierInterface>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BSRagdollContactListenerModifierInterface>::QBuffer();
template bool BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template bool BSTObjectArena<BGSBehaviorRootData, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template bool BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template BSLookAtModifierInterface & BSTSingletonSDM<BSLookAtModifierInterface, BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSPassByTargetTriggerModifierInterface & BSTSingletonSDM<BSPassByTargetTriggerModifierInterface, BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSLookAtModifierInterface & BSTSingletonSDMBase<BSTSDMTraits<BSLookAtModifierInterface, BSTSingletonSDMOpStaticBuffer<BSLookAtModifierInterface>>>::QInstance();
template BSPassByTargetTriggerModifierInterface & BSTSingletonSDMBase<BSTSDMTraits<BSPassByTargetTriggerModifierInterface, BSTSingletonSDMOpStaticBuffer<BSPassByTargetTriggerModifierInterface>>>::QInstance();
template BSPassByTargetTriggerModifierInterface *& BSTSingletonSDMBase<BSTSDMTraits<BSPassByTargetTriggerModifierInterface, BSTSingletonSDMOpStaticBuffer<BSPassByTargetTriggerModifierInterface>>>::QInstancePtr();
template short const & BSTScatterTableDefaultKVStorage<short, short>::QKey() const;
template short const & BSTScatterTableEntry<short, short, BSTScatterTableDefaultKVStorage>::QKey() const;
template unsigned int BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaHeapAlloc, 32>::QSize() const;
template unsigned int BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template short const & BSTScatterTableDefaultKVStorage<short, short>::QValue() const;
template short const & BSTScatterTableEntry<short, short, BSTScatterTableDefaultKVStorage>::QValue() const;
template void BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void BSTObjectArena<BGSBehaviorRootData, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<16>>::RemoveLast();
template void * BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaHeapAlloc, 32>::Reserve();
template void * BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32>::Reserve();
template void * BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32>::Reserve();
template bool BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8>>::SetSize(unsigned int);
template BSTArrayIterator<BSFixedString> BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8>>::begin();
template BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32>::begin() const;
template BSTArrayIterator<BSFixedString> BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8>>::end();
template BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32>::end() const;
template int hkArrayBase<hkRefPtr<hkReferencedObject const>>::getSize() const;
template hkReferencedObject const * hkRefPtr<hkReferencedObject const>::val() const;
template hkbRagdollInterface * hkRefPtr<hkbRagdollInterface>::val() const;

#ifdef BETAVERSION
template void BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
#endif
