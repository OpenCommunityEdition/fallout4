// The inline functions and templates of headers that the original's compiler wrote out for BGSSceneActionStartScene.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) STARTSCENEACTIONDATA;
class __declspec(dllexport) BGSScene;
class __declspec(dllexport) BGSSceneAction;
class __declspec(dllexport) BGSScenePhase;
class __declspec(dllexport) BGSSceneActionStartScene;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bscrc32.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/character/bgsbasealias.h"
#include "shared/tesforms/character/bgsscene.h"
#include "shared/tesforms/character/bgssceneaction.h"
#include "shared/tesforms/character/bgssceneactionstartscene.h"
#include "shared/tesforms/character/bgsscenephase.h"
#include "shared/tesforms/character/tesquest.h"

template unsigned int BSCRC32::CRC<BGSScene *>(BGSScene *const &, unsigned int);
template unsigned int BSCRC32::CRC<BGSScene *>(BGSScene *const &, unsigned int, BSIntToType<8>);
template void ClearArray<STARTSCENEACTIONDATA, BSTArrayHeapAllocator>(BSTArray<STARTSCENEACTIONDATA *, BSTArrayHeapAllocator> &, bool);
template void BSTArray<STARTSCENEACTIONDATA *, BSTArrayHeapAllocator>::ConstructItems<STARTSCENEACTIONDATA *const &>(unsigned int, unsigned int, STARTSCENEACTIONDATA *const &);
template BSContainer::ForEachResult BSTArray<STARTSCENEACTIONDATA *, BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<STARTSCENEACTIONDATA>>(BSContainer::ArrayElementDeleter<STARTSCENEACTIONDATA> &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSScene *, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<float>(BSTScatterTableEntry<BGSScene *, float, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BGSScene *const &, float &) const;
template bool TESForm::InitItemT<TESQuest>(TESQuest *&, unsigned int &, TESForm *);
template bool TESForm::InitItemTT<TESQuest, TESForm::DefaultFormIDResolver<TESQuest>>(TESQuest *&, unsigned int &, TESForm *);
template BSContainer::ArrayElementDeleter<STARTSCENEACTIONDATA>::ArrayElementDeleter();
template BSTArray<STARTSCENEACTIONDATA *, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<STARTSCENEACTIONDATA *>::BSTArrayConstIterator(STARTSCENEACTIONDATA *const *);
template BSTArrayIterator<STARTSCENEACTIONDATA *>::BSTArrayIterator(STARTSCENEACTIONDATA **);
template BSTArray<STARTSCENEACTIONDATA *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<STARTSCENEACTIONDATA *>::~BSTArrayConstIterator();
template BSTArrayIterator<STARTSCENEACTIONDATA *>::~BSTArrayIterator();
template bool BSTArrayConstIterator<STARTSCENEACTIONDATA *>::operator!=(BSTArrayConstIterator<STARTSCENEACTIONDATA *> const &) const;
template STARTSCENEACTIONDATA *& BSTArray<STARTSCENEACTIONDATA *, BSTArrayHeapAllocator>::operator[](unsigned int);
template BGSScenePhase *const & BSTArray<BGSScenePhase *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template STARTSCENEACTIONDATA *& BSTArrayIterator<STARTSCENEACTIONDATA *>::operator*() const;
template BSTArrayIterator<STARTSCENEACTIONDATA *> & BSTArrayIterator<STARTSCENEACTIONDATA *>::operator++();
template BSContainer::ForEachResult BSContainer::ArrayElementDeleter<STARTSCENEACTIONDATA>::operator()(STARTSCENEACTIONDATA *);
template TESQuest * TESForm::DefaultFormIDResolver<TESQuest>::operator()(unsigned int &);
template unsigned int BSTArray<STARTSCENEACTIONDATA *, BSTArrayHeapAllocator>::Add(STARTSCENEACTIONDATA *const &);
template unsigned int BSTArray<STARTSCENEACTIONDATA *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<STARTSCENEACTIONDATA *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<STARTSCENEACTIONDATA *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<BGSScene *, float, BSTDefaultScatterTable<BGSScene *, float>>>::GetAt(BGSScene *const &, float &) const;
template BSTScatterTableEntry<BGSScene *, float, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BGSScene *, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<BGSScene *, float, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BGSScene *const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSScene *, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BGSScene *const &, float &) const;
template unsigned int BSTScatterTableDefaultHashPolicy<BGSScene *>::Hash(BGSScene *const &) const;
template BSTScatterTableEntry<BGSScene *, float, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BGSScene *, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BGSScene *, float, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BGSScene *, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template BGSScene *const & BSTScatterTableDefaultKVStorage<BGSScene *, float>::QKey() const;
template BGSScene *const & BSTScatterTableEntry<BGSScene *, float, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template float const & BSTScatterTableDefaultKVStorage<BGSScene *, float>::QValue() const;
template float const & BSTScatterTableEntry<BGSScene *, float, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template BSTArrayIterator<STARTSCENEACTIONDATA *> BSTArray<STARTSCENEACTIONDATA *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<STARTSCENEACTIONDATA *> BSTArray<STARTSCENEACTIONDATA *, BSTArrayHeapAllocator>::end();
