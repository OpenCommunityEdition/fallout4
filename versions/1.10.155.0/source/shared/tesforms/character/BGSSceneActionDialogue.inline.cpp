// The inline functions and templates of headers that the original's compiler wrote out for BGSSceneActionDialogue.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) Actor;
class __declspec(dllexport) BGSSceneActionDialogue;
class __declspec(dllexport) MenuTopicManager;

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bsdevices/bsinputenablemanager.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/dialogue/menutopic.h"
#include "shared/fileio/tesfile.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/bgssceneactiondialogue.h"

template bool TESFile::GetChunkDataStruct<FOVDATA>(FOVDATA &);
template void BSTScatterTableBase<BSTScatterTableTraits<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSSceneActionDialogue *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BGSSceneActionDialogue *const &, FOVDATA const &)>(void (&)(BGSSceneActionDialogue *const &, FOVDATA const &), bool);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSSceneActionDialogue *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSSceneActionDialogue *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BGSSceneActionDialogue *const &, FOVDATA const &, BSTScatterTableKernel<BSTScatterTableTraits<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSSceneActionDialogue *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSSceneActionDialogue *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSSceneActionDialogue *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BGSSceneActionDialogue *const &, FOVDATA const &, BSTScatterTableKernel<BSTScatterTableTraits<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSSceneActionDialogue *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template BSTDefaultScatterTable<BGSSceneActionDialogue *, FOVDATA>::BSTDefaultScatterTable();
template BSTHashMap<BGSSceneActionDialogue *, FOVDATA, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<BGSSceneActionDialogue *, FOVDATA, BSTDefaultScatterTable<BGSSceneActionDialogue *, FOVDATA>>>::BSTHashMapBase();
template BSTScatterTable<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSSceneActionDialogue *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<BGSSceneActionDialogue *>::BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultKVStorage<BGSSceneActionDialogue *, FOVDATA>::BSTScatterTableDefaultKVStorage(BGSSceneActionDialogue *const &, FOVDATA const &);
template BSTScatterTableEntry<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage> *, BGSSceneActionDialogue *const &, FOVDATA const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSSceneActionDialogue *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTDefaultScatterTable<BGSSceneActionDialogue *, FOVDATA>::~BSTDefaultScatterTable();
template BSTHashMap<BGSSceneActionDialogue *, FOVDATA, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<BGSSceneActionDialogue *, FOVDATA, BSTDefaultScatterTable<BGSSceneActionDialogue *, FOVDATA>>>::~BSTHashMapBase();
template BSTScatterTable<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSSceneActionDialogue *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<BGSSceneActionDialogue *>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSSceneActionDialogue *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSSceneActionDialogue *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(FOVDATA const &);
template BSTScatterTableEntry<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template void BSTHashMapBase<BSTHashMapTraits<BGSSceneActionDialogue *, FOVDATA, BSTDefaultScatterTable<BGSSceneActionDialogue *, FOVDATA>>>::Clear(bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSSceneActionDialogue *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage>>, 8>>::ClearImpl(bool);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSSceneActionDialogue *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage> *, BGSSceneActionDialogue *const &, FOVDATA const &);
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage> *) const;
template BSTScatterTableEntry<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSSceneActionDialogue *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSSceneActionDialogue *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSSceneActionDialogue *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BGSSceneActionDialogue *const &, FOVDATA const &);
template BSTScatterTableEntry<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSSceneActionDialogue *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template void BSTScatterTableBase<BSTScatterTableTraits<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSSceneActionDialogue *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template bool BSTHashMapBase<BSTHashMapTraits<BGSSceneActionDialogue *, FOVDATA, BSTDefaultScatterTable<BGSSceneActionDialogue *, FOVDATA>>>::SetAt(BGSSceneActionDialogue *const &, FOVDATA const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSSceneActionDialogue *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSSceneActionDialogue *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(BGSSceneActionDialogue *const &, FOVDATA const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSSceneActionDialogue *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<BGSSceneActionDialogue *, FOVDATA>::SetValue(FOVDATA const &);
template void BSTScatterTableEntry<BGSSceneActionDialogue *, FOVDATA, ::BSTScatterTableDefaultKVStorage>::SetValue(FOVDATA const &);
