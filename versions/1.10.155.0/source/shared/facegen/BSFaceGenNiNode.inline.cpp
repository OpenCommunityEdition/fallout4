// The inline functions and templates of headers that the original's compiler wrote out for BSFaceGenNiNode.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiGeometryDataIteratorNiPoint3;
class __declspec(dllexport) BSFaceGenNiNode;
class __declspec(dllexport) BSFaceGenAnimationData;
class __declspec(dllexport) BSFaceGenManager;

#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstscraphashmap.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsnodevisitation.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/bsskininstance.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nigeometrydataiterators.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitconvertingstrideiterator.h"
#include "shared/facegen/bsfacegenanimationdata.h"
#include "shared/facegen/bsfacegendb.h"
#include "shared/facegen/bsfacegenmanager.h"
#include "shared/facegen/bsfacegenmodel.h"
#include "shared/facegen/bsfacegenninode.h"
#include "shared/facegen/bsfacegenutils.h"
#include "shared/misc/lipsynchanimdb.h"

template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<NiAVObject *>(BSTScatterTableEntry<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &, NiAVObject *&) const;
template BSFaceGenModelExtraData * BSFaceGenUtils::GetFaceGenExtraData<BSFaceGenModelExtraData>(BSTriShape *);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BSFixedString const &, NiAVObject *const &)>(void (&)(BSFixedString const &, NiAVObject *const &), bool);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSFixedString const &, NiAVObject *const &, BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSFixedString const &, NiAVObject *const &, BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template BSTDefaultScrapScatterTable<BSFixedString, NiAVObject *>::BSTDefaultScrapScatterTable(unsigned int);
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, NiAVObject *, BSTDefaultScrapScatterTable<BSFixedString, NiAVObject *>>>::BSTHashMapBase(unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase(unsigned int);
template BSTScatterTableDefaultKVStorage<BSFixedString, NiAVObject *>::BSTScatterTableDefaultKVStorage(BSFixedString const &, NiAVObject *const &);
template BSTScatterTableEntry<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage> *, BSFixedString const &, NiAVObject *const &);
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel(unsigned int);
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableScrapAllocator();
template BSTScrapHashMap<BSFixedString, NiAVObject *>::BSTScrapHashMap(unsigned int);
template NiPointer<BSFaceGenAnimationData>::NiPointer(BSFaceGenAnimationData *);
template NiTConvertingStrideIterator<NiPoint3>::NiTConvertingStrideIterator();
template BSTDefaultScrapScatterTable<BSFixedString, NiAVObject *>::~BSTDefaultScrapScatterTable();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, NiAVObject *, BSTDefaultScrapScatterTable<BSFixedString, NiAVObject *>>>::~BSTHashMapBase();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableDefaultKVStorage<BSFixedString, NiAVObject *>::~BSTScatterTableDefaultKVStorage();
template BSTScatterTableEntry<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableScrapAllocator();
template BSTScrapHashMap<BSFixedString, NiAVObject *>::~BSTScrapHashMap();
template NiPointer<BSFaceGenAnimationData>::~NiPointer();
template NiPointer<BSFaceGenAnimationData> & NiPointer<BSFaceGenAnimationData>::operator=(NiPointer<BSFaceGenAnimationData> const &);
template NiPointer<BSFaceGenAnimationData> & NiPointer<BSFaceGenAnimationData>::operator=(BSFaceGenAnimationData *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(NiAVObject *const &);
template BSFaceGenAnimationData * NiPointer<BSFaceGenAnimationData>::operator->() const;
template BSFaceGenAnimationData * NiPointer<BSFaceGenAnimationData>::Acquire(BSFaceGenAnimationData *);
template BSTScatterTableEntry<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage> *, BSFixedString const &, NiAVObject *const &);
template void BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, NiAVObject *, BSTDefaultScrapScatterTable<BSFixedString, NiAVObject *>>>::GetAt(BSFixedString const &, NiAVObject *&) const;
template BSTScatterTableEntry<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BSFixedString const &, NiAVObject *&) const;
template BSTScatterTableEntry<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BSFixedString const &, NiAVObject *const &);
template BSFixedString const & BSTScatterTableDefaultKVStorage<BSFixedString, NiAVObject *>::QKey() const;
template BSFixedString const & BSTScatterTableEntry<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BSTScatterTableEntry<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template NiAVObject *const & BSTScatterTableDefaultKVStorage<BSFixedString, NiAVObject *>::QValue() const;
template NiAVObject *const & BSTScatterTableEntry<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void NiPointer<BSFaceGenAnimationData>::Release(BSFaceGenAnimationData *);
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::RoundUp(unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, NiAVObject *, BSTDefaultScrapScatterTable<BSFixedString, NiAVObject *>>>::SetAt(BSFixedString const &, NiAVObject *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(BSFixedString const &, NiAVObject *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<BSFixedString, NiAVObject *>::SetValue(NiAVObject *const &);
template void BSTScatterTableEntry<BSFixedString, NiAVObject *, ::BSTScatterTableDefaultKVStorage>::SetValue(NiAVObject *const &);
