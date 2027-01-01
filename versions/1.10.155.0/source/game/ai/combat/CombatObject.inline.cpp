// The inline functions and templates of headers that the original's compiler wrote out for CombatObject.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bscore/bststatichashmap.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "game/ai/combat/combatobject.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<CombatObjectBase> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<CombatObjectBase> const *, 512, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<CombatObjectBase> const *, BSTScatterTableDefaultKVStorage>>, 512>>::GetAt<IBSTCreator<CombatObjectBase> const *>(BSTScatterTableEntry<unsigned int, IBSTCreator<CombatObjectBase> const *, BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &, IBSTCreator<CombatObjectBase> const *&) const;
template BSTScatterTableDefaultKVStorage<unsigned __int64, NiPointer<CombatObjectBase>>::BSTScatterTableDefaultKVStorage<unsigned __int64, NiPointer<CombatObjectBase>>(unsigned __int64 const &, NiPointer<CombatObjectBase> const &);
template NiPointer<CombatObjectBase>::NiPointer(NiPointer<CombatObjectBase> const &);
template NiPointer<CombatObjectBase>::NiPointer(CombatObjectBase *);
template NiPointer<CombatObjectBase> & NiPointer<CombatObjectBase>::operator=(NiPointer<CombatObjectBase> const &);
template NiPointer<CombatObjectBase>::operator CombatObjectBase *() const;
template CombatObjectBase * NiPointer<CombatObjectBase>::Acquire(CombatObjectBase *);
template BSTScatterTableEntry<unsigned __int64, NiPointer<CombatObjectBase>, BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<CombatObjectBase>, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template CombatObjectBase * BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>::Create(unsigned int const &);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, IBSTCreator<CombatObjectBase> const *, BSTStaticHashMapBase<unsigned int, IBSTCreator<CombatObjectBase> const *, 512, BSTScatterTableDefaultHashPolicy>::ScatterTableType<unsigned int, IBSTCreator<CombatObjectBase> const *>>>::GetAt(unsigned int const &, IBSTCreator<CombatObjectBase> const *&) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, IBSTCreator<CombatObjectBase> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<CombatObjectBase> const *, 512, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<CombatObjectBase> const *, BSTScatterTableDefaultKVStorage>>, 512>>::GetAtImpl(unsigned int const &, IBSTCreator<CombatObjectBase> const *&) const;
template IBSTCreator<CombatObjectBase> const * BSTFactoryManager<unsigned int, IBSTCreator<CombatObjectBase>, 512, BSTSingletonImplicit>::GetFactory(unsigned int const &);
template BSTScatterTableEntry<unsigned __int64, NiPointer<CombatObjectBase>, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, NiPointer<CombatObjectBase>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<CombatObjectBase>, BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<unsigned __int64, NiPointer<CombatObjectBase>, BSTScatterTableDefaultKVStorage> *);
template struct Emit<CombatObjectBase * (CombatObjectSaveLoadManager::*)(unsigned __int64) const, &CombatObjectSaveLoadManager::GetObjectA>;
template struct Emit<bool (CombatObjectSaveLoadManager::*)(unsigned __int64) const, &CombatObjectSaveLoadManager::HasObject>;
template BSTScatterTableEntry<unsigned int, IBSTCreator<CombatObjectBase> const *, BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<CombatObjectBase> const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<CombatObjectBase> const *, 512, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<CombatObjectBase> const *, BSTScatterTableDefaultKVStorage>>, 512>>::HashToEntry(BSTScatterTableEntry<unsigned int, IBSTCreator<CombatObjectBase> const *, BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template BSTScatterTableEntry<unsigned __int64, NiPointer<CombatObjectBase>, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, NiPointer<CombatObjectBase>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<CombatObjectBase>, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned __int64, NiPointer<CombatObjectBase>, BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<unsigned __int64, NiPointer<CombatObjectBase>, BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, NiPointer<CombatObjectBase>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<CombatObjectBase>, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned __int64, NiPointer<CombatObjectBase>, BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, NiPointer<CombatObjectBase>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<CombatObjectBase>, BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, NiPointer<CombatObjectBase>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<CombatObjectBase>, BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<unsigned __int64, NiPointer<CombatObjectBase>, BSTScatterTableDefaultKVStorage> *);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned __int64, NiPointer<CombatObjectBase>, BSTDefaultScatterTable<unsigned __int64, NiPointer<CombatObjectBase>>>>::QContainsKey(unsigned __int64 const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, NiPointer<CombatObjectBase>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<CombatObjectBase>, BSTScatterTableDefaultKVStorage>>, 8>>::QContainsKeyImpl(unsigned __int64 const &) const;
template CombatObjectSharedSaveLoadManager & BSTSingletonSDM<CombatObjectSharedSaveLoadManager, BSTSingletonSDMOpStaticBuffer>::QInstance();
template CombatObjectSharedSaveLoadManager & BSTSingletonSDMBase<BSTSDMTraits<CombatObjectSharedSaveLoadManager, BSTSingletonSDMOpStaticBuffer<CombatObjectSharedSaveLoadManager>>>::QInstance();
template struct Emit<CombatObjectSaveLoadManager & (*)(), &CombatObjectSaveLoadManager::QInstance>;
template struct Emit<CombatObjectSaveLoadManager & (*)(), &CombatObjectSharedSaveLoadManager::QInstance>;
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, NiPointer<CombatObjectBase>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<CombatObjectBase>, BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template bool BSTHashMapBase<BSTHashMapTraits<unsigned __int64, NiPointer<CombatObjectBase>, BSTDefaultScatterTable<unsigned __int64, NiPointer<CombatObjectBase>>>>::SetAt(unsigned __int64 const &, NiPointer<CombatObjectBase> const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, NiPointer<CombatObjectBase>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<CombatObjectBase>, BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(unsigned __int64 const &, NiPointer<CombatObjectBase> const &);
template struct Emit<void (CombatObjectSaveLoadManager::*)(unsigned __int64, CombatObjectBase *), &CombatObjectSaveLoadManager::SetObject>;
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, NiPointer<CombatObjectBase>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<CombatObjectBase>, BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<unsigned __int64, NiPointer<CombatObjectBase>>::SetValue(NiPointer<CombatObjectBase> const &);
template void BSTScatterTableEntry<unsigned __int64, NiPointer<CombatObjectBase>, BSTScatterTableDefaultKVStorage>::SetValue(NiPointer<CombatObjectBase> const &);
template void CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer>::SkipLoad(BGSLoadFormBuffer *);
template void CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::SkipLoad(BGSLoadGameBuffer *);

#ifdef BETAVERSION
template void CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::SkipLoad(BGSLoadGameBuffer *);
#endif
