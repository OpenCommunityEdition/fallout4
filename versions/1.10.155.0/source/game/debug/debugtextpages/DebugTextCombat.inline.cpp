// The inline functions and templates of headers that the original's compiler wrote out for DebugTextCombat.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) CombatManager;
class __declspec(dllexport) CombatAcquireObject;
#endif

#ifdef BETAVERSION
#include "bscore/bsscraparray.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstpoint2.h"
#include "bscore/bstpointbase.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bscore/bststatichashmap.h"
#include "bscore/bsttuple.h"
#include "bsmenu/bsguioverlay.h"
#include "bspathfinding/bsnavmeshhandles.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combataimcontroller.h"
#include "game/ai/combat/combatbehavioracquire.h"
#include "game/ai/combat/combatbehaviormelee.h"
#include "game/ai/combat/combatmanager.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/objects/tesobject.h"
#endif

#ifdef BETAVERSION
template bool BGSObjectInstance::operator!=<TESBoundObject>(TESBoundObject *) const;
template unsigned int BSTArray<BSTPoint2<float, BSTPointDefaultOps<float>>, BSScrapArrayAllocator>::Add<float, float>(float, float);
template void BSTArray<BSTPoint2<float, BSTPointDefaultOps<float>>, BSScrapArrayAllocator>::ConstructItems<float, float>(unsigned int, unsigned int, float, float);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<BSGUIOverlay> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<BSGUIOverlay> const *, 64, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<BSGUIOverlay> const *, BSTScatterTableDefaultKVStorage>>, 64>>::GetAt<IBSTCreator<BSGUIOverlay> const *>(BSTScatterTableEntry<BSFixedString, IBSTCreator<BSGUIOverlay> const *, BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &, IBSTCreator<BSGUIOverlay> const *&) const;
template BSScrapArray<BSTPoint2<float, BSTPointDefaultOps<float>>>::BSScrapArray(unsigned int);
template BSTArray<BSTPoint2<float, BSTPointDefaultOps<float>>, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArrayConstIterator<BSTTuple<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTTuple<unsigned char, unsigned char>>>::BSTArrayConstIterator(BSTTuple<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTTuple<unsigned char, unsigned char>> const *);
template BSTPoint2<unsigned int, BSTPointDefaultOps<unsigned int>>::BSTPoint2(BSTPoint2<unsigned int, BSTPointDefaultOps<unsigned int>> const &);
template BSTPoint2Base<unsigned int>::BSTPoint2Base(BSTPoint2Base<unsigned int> const &);
template BSTScatterTableDefaultKVStorage<BSFixedString, IBSTCreator<BSGUIOverlay> const *>::BSTScatterTableDefaultKVStorage(BSFixedString const &, IBSTCreator<BSGUIOverlay> const *const &);
template BSTSingletonImplicit<BSTFactoryManager<BSFixedString, IBSTCreator<BSGUIOverlay>, 64, BSTSingletonImplicit>>::BSTSingletonImplicit<BSTFactoryManager<BSFixedString, IBSTCreator<BSGUIOverlay>, 64, BSTSingletonImplicit>>();
template NiPointer<CombatAcquireSearchDebugData>::NiPointer(NiPointer<CombatAcquireSearchDebugData> const &);
template NiPointer<CombatAcquireSearchDebugData>::NiPointer(CombatAcquireSearchDebugData *);
template NiPointer<CombatProjectileDebugData>::NiPointer(NiPointer<CombatProjectileDebugData> const &);
template NiPointer<CombatProjectileDebugData>::NiPointer(CombatProjectileDebugData *);
template BSTArray<BSTPoint2<float, BSTPointDefaultOps<float>>, BSScrapArrayAllocator>::~BSTArray<BSTPoint2<float, BSTPointDefaultOps<float>>, BSScrapArrayAllocator>();
template BSTArrayConstIterator<BSTTuple<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTTuple<unsigned char, unsigned char>>>::~BSTArrayConstIterator<BSTTuple<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTTuple<unsigned char, unsigned char>>>();
template BSTFactoryManager<BSFixedString, IBSTCreator<BSGUIOverlay>, 64, BSTSingletonImplicit>::~BSTFactoryManager<BSFixedString, IBSTCreator<BSGUIOverlay>, 64, BSTSingletonImplicit>();
template BSTHashMap<BSFixedString, IBSTCreator<BSGUIOverlay> const *, BSTStaticHashMapBase<BSFixedString, IBSTCreator<BSGUIOverlay> const *, 64, BSTScatterTableDefaultHashPolicy>::ScatterTableType>::~BSTHashMap<BSFixedString, IBSTCreator<BSGUIOverlay> const *, BSTStaticHashMapBase<BSFixedString, IBSTCreator<BSGUIOverlay> const *, 64, BSTScatterTableDefaultHashPolicy>::ScatterTableType>();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, IBSTCreator<BSGUIOverlay> const *, BSTStaticHashMapBase<BSFixedString, IBSTCreator<BSGUIOverlay> const *, 64, BSTScatterTableDefaultHashPolicy>::ScatterTableType<BSFixedString, IBSTCreator<BSGUIOverlay> const *>>>::~BSTHashMapBase<BSTHashMapTraits<BSFixedString, IBSTCreator<BSGUIOverlay> const *, BSTStaticHashMapBase<BSFixedString, IBSTCreator<BSGUIOverlay> const *, 64, BSTScatterTableDefaultHashPolicy>::ScatterTableType<BSFixedString, IBSTCreator<BSGUIOverlay> const *>>>();
template BSTScatterTable<BSFixedString, IBSTCreator<BSGUIOverlay> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTStaticHashMapBase<BSFixedString, IBSTCreator<BSGUIOverlay> const *, 64, BSTScatterTableDefaultHashPolicy>::Allocator, 64>::~BSTScatterTable<BSFixedString, IBSTCreator<BSGUIOverlay> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTStaticHashMapBase<BSFixedString, IBSTCreator<BSGUIOverlay> const *, 64, BSTScatterTableDefaultHashPolicy>::Allocator, 64>();
template BSTScatterTableDefaultKVStorage<BSFixedString, IBSTCreator<BSGUIOverlay> const *>::~BSTScatterTableDefaultKVStorage<BSFixedString, IBSTCreator<BSGUIOverlay> const *>();
template BSTScatterTableEntry<BSFixedString, IBSTCreator<BSGUIOverlay> const *, BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry<BSFixedString, IBSTCreator<BSGUIOverlay> const *, BSTScatterTableDefaultKVStorage>();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<BSGUIOverlay> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<BSGUIOverlay> const *, 64, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<BSGUIOverlay> const *, BSTScatterTableDefaultKVStorage>>, 64>>::~BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<BSGUIOverlay> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<BSGUIOverlay> const *, 64, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<BSGUIOverlay> const *, BSTScatterTableDefaultKVStorage>>, 64>>();
template BSTSingletonImplicit<BSTFactoryManager<BSFixedString, IBSTCreator<BSGUIOverlay>, 64, BSTSingletonImplicit>>::~BSTSingletonImplicit<BSTFactoryManager<BSFixedString, IBSTCreator<BSGUIOverlay>, 64, BSTSingletonImplicit>>();
template BSTStaticHashMap<BSFixedString, IBSTCreator<BSGUIOverlay> const *, 64, BSTScatterTableDefaultHashPolicy>::~BSTStaticHashMap<BSFixedString, IBSTCreator<BSGUIOverlay> const *, 64, BSTScatterTableDefaultHashPolicy>();
template IBSTCreator<BSGUIOverlay>::~IBSTCreator<BSGUIOverlay>();
template NiPointer<CombatAcquireSearchDebugData>::~NiPointer<CombatAcquireSearchDebugData>();
template NiPointer<CombatProjectileDebugData>::~NiPointer<CombatProjectileDebugData>();
template BSTStaticHashMapBase<BSFixedString, IBSTCreator<BSGUIOverlay> const *, 64, BSTScatterTableDefaultHashPolicy>::ScatterTableType<BSFixedString, IBSTCreator<BSGUIOverlay> const *>::~ScatterTableType<BSFixedString, IBSTCreator<BSGUIOverlay> const *>();
template bool BSTArrayConstIterator<BSTTuple<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTTuple<unsigned char, unsigned char>>>::operator!=(BSTArrayConstIterator<BSTTuple<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTTuple<unsigned char, unsigned char>>> const &) const;
template BSStringT<char, -1, DynamicMemoryManagementPol> & BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator>::operator[](unsigned int);
template CombatAcquireSearchDebugData * NiPointer<CombatAcquireSearchDebugData>::operator->() const;
template CombatMeleeDebugData * NiPointer<CombatMeleeDebugData>::operator->() const;
template CombatProjectileDebugData * NiPointer<CombatProjectileDebugData>::operator->() const;
template BSTTuple<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTTuple<unsigned char, unsigned char>> const & BSTArrayConstIterator<BSTTuple<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTTuple<unsigned char, unsigned char>>>::operator*() const;
template BSTArrayConstIterator<BSTTuple<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTTuple<unsigned char, unsigned char>>> & BSTArrayConstIterator<BSTTuple<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTTuple<unsigned char, unsigned char>>>::operator++();
template CombatAcquireSearchDebugData * NiPointer<CombatAcquireSearchDebugData>::Acquire(CombatAcquireSearchDebugData *);
template CombatProjectileDebugData * NiPointer<CombatProjectileDebugData>::Acquire(CombatProjectileDebugData *);
template unsigned int BSTArray<BSTPoint2<float, BSTPointDefaultOps<float>>, BSScrapArrayAllocator>::AddUninitialized();
template BSTScatterTableEntry<BSFixedString, IBSTCreator<BSGUIOverlay> const *, BSTScatterTableDefaultKVStorage> * StaticAllocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<BSGUIOverlay> const *, BSTScatterTableDefaultKVStorage>, 64>::Allocate(unsigned int) const;
template void BSTArray<BSTPoint2<float, BSTPointDefaultOps<float>>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<BSGUIOverlay> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<BSGUIOverlay> const *, 64, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<BSGUIOverlay> const *, BSTScatterTableDefaultKVStorage>>, 64>>::ConstructEntry(BSTScatterTableEntry<BSFixedString, IBSTCreator<BSGUIOverlay> const *, BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedString, IBSTCreator<BSGUIOverlay> const *, BSTScatterTableDefaultKVStorage> *, BSFixedString const &, IBSTCreator<BSGUIOverlay> const *const &);
template void StaticAllocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<BSGUIOverlay> const *, BSTScatterTableDefaultKVStorage>, 64>::Deallocate(BSTScatterTableEntry<BSFixedString, IBSTCreator<BSGUIOverlay> const *, BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<BSGUIOverlay> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<BSGUIOverlay> const *, 64, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<BSGUIOverlay> const *, BSTScatterTableDefaultKVStorage>>, 64>>::DestructEntry(BSTScatterTableEntry<BSFixedString, IBSTCreator<BSGUIOverlay> const *, BSTScatterTableDefaultKVStorage> *);
template void BSTArray<BSTPoint2<float, BSTPointDefaultOps<float>>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template CombatProjectileDebugData::ProjectileData *const & BSTArray<CombatProjectileDebugData::ProjectileData *, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template BSTTuple<AITimeStamp, NiPointer<CombatAcquireSearchDebugData>> const & BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatAcquireSearchDebugData>>, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template BSTTuple<AITimeStamp, NiPointer<CombatMeleeDebugData>> const & BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatMeleeDebugData>>, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>> const & BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template CombatMeleeDebugData::AttackData const & BSTArray<CombatMeleeDebugData::AttackData, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template CombatAcquireSearchDebugData::ObjectData const & BSTArray<CombatAcquireSearchDebugData::ObjectData, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>> & BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatProjectileDebugData>>, BSTArrayHeapAllocator>::GetLast();
template BSTScatterTableEntry<BSFixedString, IBSTCreator<BSGUIOverlay> const *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<BSGUIOverlay> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<BSGUIOverlay> const *, 64, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<BSGUIOverlay> const *, BSTScatterTableDefaultKVStorage>>, 64>>::GetNewEntry(BSTScatterTableEntry<BSFixedString, IBSTCreator<BSGUIOverlay> const *, BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<BSFixedString, IBSTCreator<BSGUIOverlay> const *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<BSGUIOverlay> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<BSGUIOverlay> const *, 64, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<BSGUIOverlay> const *, BSTScatterTableDefaultKVStorage>>, 64>>::HashToEntry(BSTScatterTableEntry<BSFixedString, IBSTCreator<BSGUIOverlay> const *, BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<BSFixedString, IBSTCreator<BSGUIOverlay> const *, BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<BSGUIOverlay> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<BSGUIOverlay> const *, 64, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<BSGUIOverlay> const *, BSTScatterTableDefaultKVStorage>>, 64>>::HashToEntry(BSTScatterTableEntry<BSFixedString, IBSTCreator<BSGUIOverlay> const *, BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<BSGUIOverlay> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<BSGUIOverlay> const *, 64, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<BSGUIOverlay> const *, BSTScatterTableDefaultKVStorage>>, 64>>::HashToIndex(unsigned int) const;
template bool BSTArray<BSTPoint2<float, BSTPointDefaultOps<float>>, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<BSGUIOverlay> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<BSGUIOverlay> const *, 64, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<BSGUIOverlay> const *, BSTScatterTableDefaultKVStorage>>, 64>>::InitializeTable(BSTScatterTableEntry<BSFixedString, IBSTCreator<BSGUIOverlay> const *, BSTScatterTableDefaultKVStorage> *);
template void BSTArray<float, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<BSGUIOverlay> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<BSGUIOverlay> const *, 64, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<BSGUIOverlay> const *, BSTScatterTableDefaultKVStorage>>, 64>>::NoOpFunctor(BSFixedString const &, IBSTCreator<BSGUIOverlay> const *const &);
template BSFixedString const & BSTScatterTableDefaultKVStorage<BSFixedString, IBSTCreator<BSGUIOverlay> const *>::QKey() const;
template BSFixedString const & BSTScatterTableEntry<BSFixedString, IBSTCreator<BSGUIOverlay> const *, BSTScatterTableDefaultKVStorage>::QKey() const;
template BSTScatterTableEntry<BSFixedString, IBSTCreator<BSGUIOverlay> const *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<BSGUIOverlay> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<BSGUIOverlay> const *, 64, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<BSGUIOverlay> const *, BSTScatterTableDefaultKVStorage>>, 64>>::QTerminatorAddr();
template IBSTCreator<BSGUIOverlay> const *const & BSTScatterTableDefaultKVStorage<BSFixedString, IBSTCreator<BSGUIOverlay> const *>::QValue() const;
template IBSTCreator<BSGUIOverlay> const *const & BSTScatterTableEntry<BSFixedString, IBSTCreator<BSGUIOverlay> const *, BSTScatterTableDefaultKVStorage>::QValue() const;
template void NiPointer<CombatAcquireSearchDebugData>::Release(CombatAcquireSearchDebugData *);
template void NiPointer<CombatProjectileDebugData>::Release(CombatProjectileDebugData *);
template void BSTArray<float, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, IBSTCreator<BSGUIOverlay> const *, BSTStaticHashMapBase<BSFixedString, IBSTCreator<BSGUIOverlay> const *, 64, BSTScatterTableDefaultHashPolicy>::ScatterTableType<BSFixedString, IBSTCreator<BSGUIOverlay> const *>>>::SetAt(BSFixedString const &, IBSTCreator<BSGUIOverlay> const *const &);
template bool BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator>::SetSize(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<BSGUIOverlay> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<BSGUIOverlay> const *, 64, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<BSGUIOverlay> const *, BSTScatterTableDefaultKVStorage>>, 64>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<BSFixedString, IBSTCreator<BSGUIOverlay> const *>::SetValue(IBSTCreator<BSGUIOverlay> const *const &);
template void BSTScatterTableEntry<BSFixedString, IBSTCreator<BSGUIOverlay> const *, BSTScatterTableDefaultKVStorage>::SetValue(IBSTCreator<BSGUIOverlay> const *const &);
template BSTArrayConstIterator<BSTTuple<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTTuple<unsigned char, unsigned char>>> BSTArray<BSTTuple<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTTuple<unsigned char, unsigned char>>, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<BSTTuple<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTTuple<unsigned char, unsigned char>>> BSTArray<BSTTuple<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTTuple<unsigned char, unsigned char>>, BSTArrayHeapAllocator>::end() const;
#endif
