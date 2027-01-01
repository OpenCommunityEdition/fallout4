// The inline functions and templates of headers that the original's compiler wrote out for BSMTAManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSGeometry;

#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bsshader/bsmtamanager.local.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#ifdef BETAVERSION
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bsshader/bsfadenode.h"
#endif

template void BSTArray<BSMTAManager::CalculateBoneMatricesTask, BSTArrayHeapAllocator>::ConstructItems<BSMTAManager::CalculateBoneMatricesTask const &>(unsigned int, unsigned int, BSMTAManager::CalculateBoneMatricesTask const &);
template BSTArray<BSMTAManager::CalculateBoneMatricesTask, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSMTAManager::RegisterBatchRendererPassTask, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSMTAManager::RegisterGeometryGroupPassTask, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSMTAManager::RegisterObjectTask, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSMTAManager::CalculateBoneMatricesTask, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSMTAManager::RegisterBatchRendererPassTask, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSMTAManager::RegisterGeometryGroupPassTask, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSMTAManager::RegisterObjectTask, BSTArrayHeapAllocator>::~BSTArray();
template BSMTAManager::CalculateBoneMatricesTask & BSTArray<BSMTAManager::CalculateBoneMatricesTask, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSMTAManager::CalculateBoneMatricesTask const & BSTArray<BSMTAManager::CalculateBoneMatricesTask, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSMTAManager::RegisterBatchRendererPassTask & BSTArray<BSMTAManager::RegisterBatchRendererPassTask, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSMTAManager::RegisterGeometryGroupPassTask & BSTArray<BSMTAManager::RegisterGeometryGroupPassTask, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSMTAManager::RegisterObjectTask & BSTArray<BSMTAManager::RegisterObjectTask, BSTArrayHeapAllocator>::operator[](unsigned int);
template unsigned int BSTArray<BSMTAManager::CalculateBoneMatricesTask, BSTArrayHeapAllocator>::Add(BSMTAManager::CalculateBoneMatricesTask const &);
template unsigned int BSTArray<BSMTAManager::CalculateBoneMatricesTask, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSMTAManager::RegisterBatchRendererPassTask, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSMTAManager::RegisterGeometryGroupPassTask, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSMTAManager::RegisterObjectTask, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSMTAManager::CalculateBoneMatricesTask, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSMTAManager::RegisterBatchRendererPassTask, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSMTAManager::RegisterGeometryGroupPassTask, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSMTAManager::RegisterObjectTask, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSMTAManager::CalculateBoneMatricesTask, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSMTAManager::RegisterBatchRendererPassTask, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSMTAManager::RegisterGeometryGroupPassTask, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSMTAManager::RegisterObjectTask, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<BSMTAManager::CalculateBoneMatricesTask, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<BSMTAManager::RegisterObjectTask, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);

#ifdef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFadeNode const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFadeNode const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator::Iterator(BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFadeNode const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::~ConstIterator();
template BSTScatterTableBase<BSTScatterTableTraits<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFadeNode const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator::~Iterator();
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFadeNode const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator!=(BSTScatterTableBase<BSTScatterTableTraits<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFadeNode const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &) const;
template BSTScatterTableBase<BSTScatterTableTraits<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFadeNode const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator const & BSTScatterTableBase<BSTScatterTableTraits<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFadeNode const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator::operator++();
template BSTScatterTableBase<BSTScatterTableTraits<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFadeNode const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTHashMapBase<BSTHashMapTraits<BSFadeNode const *, unsigned int, BSTDefaultScatterTable<BSFadeNode const *, unsigned int>>>::Begin();
template BSTScatterTableBase<BSTScatterTableTraits<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFadeNode const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTScatterTableBase<BSTScatterTableTraits<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFadeNode const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::BeginImpl();
template BSTScatterTableBase<BSTScatterTableTraits<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFadeNode const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTHashMapBase<BSTHashMapTraits<BSFadeNode const *, unsigned int, BSTDefaultScatterTable<BSFadeNode const *, unsigned int>>>::End();
template BSTScatterTableBase<BSTScatterTableTraits<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFadeNode const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTScatterTableBase<BSTScatterTableTraits<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFadeNode const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::EndImpl();
template void BSTHashMapBase<BSTHashMapTraits<BSFadeNode const *, unsigned int, BSTDefaultScatterTable<BSFadeNode const *, unsigned int>>>::GetAt(BSTScatterTableBase<BSTScatterTableTraits<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFadeNode const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &, BSFadeNode const *&, unsigned int &) const;
template void BSTScatterTableBase<BSTScatterTableTraits<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFadeNode const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BSTScatterTableBase<BSTScatterTableTraits<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFadeNode const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &, BSFadeNode const *&, unsigned int &) const;
template BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFadeNode const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetOccupied(BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFadeNode const *, unsigned int, ::BSTScatterTableDefaultKVStorage> const *);
#endif
