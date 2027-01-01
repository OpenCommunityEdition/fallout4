// The inline functions and templates of headers that the original's compiler wrote out for BSFaceGenNiNode.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSFaceGenNiNode;
class __declspec(dllexport) BSFaceGenAnimationData;
class __declspec(dllexport) BSFaceGenManager;

#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstscraphashmap.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/facegen/bsfacegenanimationdata.h"
#include "shared/facegen/bsfacegenmanager.h"
#include "shared/facegen/bsfacegenninode.h"

template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiAVObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, NiAVObject *, BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<NiAVObject *>(BSTScatterTableEntry<BSFixedString, NiAVObject *, BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &, NiAVObject *&) const;
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, NiAVObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, NiAVObject *, BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BSFixedString const &, NiAVObject *const &)>(void (&)(BSFixedString const &, NiAVObject *const &), bool);
template BSTDefaultScrapScatterTable<BSFixedString, NiAVObject *>::BSTDefaultScrapScatterTable(unsigned int);
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, NiAVObject *, BSTDefaultScrapScatterTable<BSFixedString, NiAVObject *>>>::BSTHashMapBase<BSTHashMapTraits<BSFixedString, NiAVObject *, BSTDefaultScrapScatterTable<BSFixedString, NiAVObject *>>>(unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, NiAVObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, NiAVObject *, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, NiAVObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, NiAVObject *, BSTScatterTableDefaultKVStorage>>, 8>>(unsigned int);
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiAVObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, NiAVObject *, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiAVObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, NiAVObject *, BSTScatterTableDefaultKVStorage>>, 8>>(unsigned int);
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, NiAVObject *, BSTScatterTableDefaultKVStorage>>::BSTScatterTableScrapAllocator();
template BSTScrapHashMap<BSFixedString, NiAVObject *>::BSTScrapHashMap(unsigned int);
template NiPointer<BSFaceGenAnimationData>::NiPointer(BSFaceGenAnimationData *);
template BSTDefaultScrapScatterTable<BSFixedString, NiAVObject *>::~BSTDefaultScrapScatterTable();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, NiAVObject *, BSTDefaultScrapScatterTable<BSFixedString, NiAVObject *>>>::~BSTHashMapBase<BSTHashMapTraits<BSFixedString, NiAVObject *, BSTDefaultScrapScatterTable<BSFixedString, NiAVObject *>>>();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, NiAVObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, NiAVObject *, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, NiAVObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, NiAVObject *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableDefaultKVStorage<BSFixedString, NiAVObject *>::~BSTScatterTableDefaultKVStorage();
template BSTScatterTableEntry<BSFixedString, NiAVObject *, BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiAVObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, NiAVObject *, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiAVObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, NiAVObject *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, NiAVObject *, BSTScatterTableDefaultKVStorage>>::~BSTScatterTableScrapAllocator();
template BSTScrapHashMap<BSFixedString, NiAVObject *>::~BSTScrapHashMap();
template NiPointer<BSFaceGenAnimationData>::~NiPointer();
template NiPointer<BSFaceGenAnimationData> & NiPointer<BSFaceGenAnimationData>::operator=(NiPointer<BSFaceGenAnimationData> const &);
template NiPointer<BSFaceGenAnimationData> & NiPointer<BSFaceGenAnimationData>::operator=(BSFaceGenAnimationData *);
template BSFaceGenAnimationData * NiPointer<BSFaceGenAnimationData>::Acquire(BSFaceGenAnimationData *);
template BSTScatterTableEntry<BSFixedString, NiAVObject *, BSTScatterTableDefaultKVStorage> * BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, NiAVObject *, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template void BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, NiAVObject *, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BSFixedString, NiAVObject *, BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiAVObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, NiAVObject *, BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BSFixedString, NiAVObject *, BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<BSFixedString, NiAVObject *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiAVObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, NiAVObject *, BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<BSFixedString, NiAVObject *, BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<BSFixedString, NiAVObject *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiAVObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, NiAVObject *, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedString, NiAVObject *, BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<BSFixedString, NiAVObject *, BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiAVObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, NiAVObject *, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedString, NiAVObject *, BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiAVObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, NiAVObject *, BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiAVObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, NiAVObject *, BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<BSFixedString, NiAVObject *, BSTScatterTableDefaultKVStorage> *);
template BSFixedString const & BSTScatterTableDefaultKVStorage<BSFixedString, NiAVObject *>::QKey() const;
template BSFixedString const & BSTScatterTableEntry<BSFixedString, NiAVObject *, BSTScatterTableDefaultKVStorage>::QKey() const;
template BSTScatterTableEntry<BSFixedString, NiAVObject *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiAVObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, NiAVObject *, BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template NiAVObject *const & BSTScatterTableDefaultKVStorage<BSFixedString, NiAVObject *>::QValue() const;
template NiAVObject *const & BSTScatterTableEntry<BSFixedString, NiAVObject *, BSTScatterTableDefaultKVStorage>::QValue() const;
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, NiAVObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, NiAVObject *, BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void NiPointer<BSFaceGenAnimationData>::Release(BSFaceGenAnimationData *);
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiAVObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, NiAVObject *, BSTScatterTableDefaultKVStorage>>, 8>>::RoundUp(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiAVObject *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, NiAVObject *, BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<BSFixedString, NiAVObject *>::SetValue(NiAVObject *const &);
template void BSTScatterTableEntry<BSFixedString, NiAVObject *, BSTScatterTableDefaultKVStorage>::SetValue(NiAVObject *const &);
