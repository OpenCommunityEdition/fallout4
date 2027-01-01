// The inline functions and templates of headers that the original's compiler wrote out for BSShaderAccumulator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiAlphaAccumulator;
class __declspec(dllexport) NiAVObject;
class __declspec(dllexport) ImageSpaceEffectRefraction;
class __declspec(dllexport) BSShaderProperty;
class __declspec(dllexport) BSShaderPropertyLightData;

#include "bsshader/bsshaderproperty.h"
#include "bsshader/bsshaderpropertylightdata.h"
#include "bsshader/imagespaceeffectrefraction.h"
#include "gamebryo/corelibs/nimain/nialphaaccumulator.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#ifdef BETAVERSION
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bsshader/bsfadenode.h"
#endif

#ifdef BETAVERSION
template BSTScatterTableDefaultHashPolicy<BSFadeNode const *>::BSTScatterTableDefaultHashPolicy<BSFadeNode const *>();
template BSTScatterTableDefaultKVStorage<BSFadeNode const *, unsigned int>::BSTScatterTableDefaultKVStorage(BSFadeNode const *const &, unsigned int const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFadeNode const *, unsigned int, BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFadeNode const *, unsigned int, BSTScatterTableDefaultKVStorage>>();
template BSTDefaultScatterTable<BSFadeNode const *, unsigned int>::~BSTDefaultScatterTable<BSFadeNode const *, unsigned int>();
template BSTHashMap<BSFadeNode const *, unsigned int, BSTDefaultScatterTable>::~BSTHashMap<BSFadeNode const *, unsigned int, BSTDefaultScatterTable>();
template BSTHashMapBase<BSTHashMapTraits<BSFadeNode const *, unsigned int, BSTDefaultScatterTable<BSFadeNode const *, unsigned int>>>::~BSTHashMapBase<BSTHashMapTraits<BSFadeNode const *, unsigned int, BSTDefaultScatterTable<BSFadeNode const *, unsigned int>>>();
template BSTScatterTable<BSFadeNode const *, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::~BSTScatterTable<BSFadeNode const *, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>();
template BSTScatterTableDefaultHashPolicy<BSFadeNode const *>::~BSTScatterTableDefaultHashPolicy<BSFadeNode const *>();
template BSTScatterTableEntry<BSFadeNode const *, unsigned int, BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry<BSFadeNode const *, unsigned int, BSTScatterTableDefaultKVStorage>();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFadeNode const *, unsigned int, BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFadeNode const *, unsigned int, BSTScatterTableDefaultKVStorage>>();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFadeNode const *, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFadeNode const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFadeNode const *, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel<BSTScatterTableTraits<BSFadeNode const *, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFadeNode const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFadeNode const *, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableEntry<BSFadeNode const *, unsigned int, BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFadeNode const *, unsigned int, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template void BSTHashMapBase<BSTHashMapTraits<BSFadeNode const *, unsigned int, BSTDefaultScatterTable<BSFadeNode const *, unsigned int>>>::Clear(bool);
template void BSTScatterTableBase<BSTScatterTableTraits<BSFadeNode const *, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFadeNode const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFadeNode const *, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::ClearImpl(bool);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFadeNode const *, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFadeNode const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFadeNode const *, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<BSFadeNode const *, unsigned int, BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFadeNode const *, unsigned int, BSTScatterTableDefaultKVStorage> *, BSFadeNode const *const &, unsigned int const &);
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFadeNode const *, unsigned int, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BSFadeNode const *, unsigned int, BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFadeNode const *, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFadeNode const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFadeNode const *, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BSFadeNode const *, unsigned int, BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<BSFadeNode const *, unsigned int, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFadeNode const *, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFadeNode const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFadeNode const *, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<BSFadeNode const *, unsigned int, BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<BSFadeNode const *, unsigned int, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFadeNode const *, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFadeNode const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFadeNode const *, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFadeNode const *, unsigned int, BSTScatterTableDefaultKVStorage> *, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFadeNode const *, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFadeNode const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFadeNode const *, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<BSFadeNode const *, unsigned int, BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFadeNode const *, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFadeNode const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFadeNode const *, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BSFadeNode const *const &, unsigned int const &);
template BSTScatterTableEntry<BSFadeNode const *, unsigned int, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFadeNode const *, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFadeNode const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFadeNode const *, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template bool BSTHashMapBase<BSTHashMapTraits<BSFadeNode const *, unsigned int, BSTDefaultScatterTable<BSFadeNode const *, unsigned int>>>::SetAt(BSFadeNode const *const &, unsigned int const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFadeNode const *, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFadeNode const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFadeNode const *, unsigned int, BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<BSFadeNode const *, unsigned int>::SetValue(unsigned int const &);
template void BSTScatterTableEntry<BSFadeNode const *, unsigned int, BSTScatterTableDefaultKVStorage>::SetValue(unsigned int const &);
#endif
