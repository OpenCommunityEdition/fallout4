// The inline functions and templates of headers that the original's compiler wrote out for bhkVisualDebugger.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstset.h"
#include "bscore/bsttuple.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/visualize/hkprocess.h"
#include "havok/common/visualize/hkprocesscontext.h"
#include "havok/common/visualize/hkvisualdebugger.h"
#include "havok/physics/physics/extensions/viewers/hknpprocesscontext.h"
#include "havok/source/behavior/utilities/visualdebugger/hkbbehaviorcontext.h"
#include "havok/source/cloth/cloth/utilities/visualdebugger/hclclothcontext.h"
#include "havok/source/cloth/cloth/world/hclworld.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/common/base/monitor/hkmonitorstream.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#endif

#ifdef BETAVERSION
template unsigned int BSTArray<NiPointer<BSGeometry>, BSTArrayHeapAllocator>::Add<BSGeometry *>(BSGeometry *);
template unsigned int BSTArray<BSTTuple<hknpBodyId, unsigned int>, BSTArrayHeapAllocator>::Add<hknpBodyId, unsigned int>(hknpBodyId, unsigned int);
template unsigned int BSCRC32::CRC<hkMonitorStream *>(hkMonitorStream *const &, unsigned int);
template unsigned int BSCRC32::CRC<hkMonitorStream *>(hkMonitorStream *const &, unsigned int, BSIntToType<8>);
template void BSTArray<NiPointer<BSGeometry>, BSTArrayHeapAllocator>::ConstructItems<BSGeometry *>(unsigned int, unsigned int, BSGeometry *);
template void BSTArray<BSTTuple<hknpBodyId, unsigned int>, BSTArrayHeapAllocator>::ConstructItems<hknpBodyId, unsigned int>(unsigned int, unsigned int, hknpBodyId, unsigned int);
template bool BSTScatterTableKernel<BSTScatterTableTraits<hkMonitorStream *, hkMonitorStream *, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkMonitorStream *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, BSTSetKeyValuePolicy>>, 8>>::GetAt<hkMonitorStream *>(BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, BSTSetKeyValuePolicy> const *, unsigned int, hkMonitorStream *const &, hkMonitorStream *&) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<NiPointer<NiNode>>(BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned __int64 const &, NiPointer<NiNode> &) const;
template void hkDeallocateStack<hkProcessContext *>(hkProcessContext **, int);
template BSTArray<BSTTuple<hknpBodyId, unsigned int>, BSTArrayHeapAllocator>::BSTArray();
template BSTScatterTableDefaultHashPolicy<hkMonitorStream *>::BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultKVStorage<unsigned __int64, NiPointer<NiNode>>::BSTScatterTableDefaultKVStorage<unsigned __int64, NiPointer<NiNode>>(unsigned __int64 const &, NiPointer<NiNode> const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, BSTSetKeyValuePolicy>>::BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage>>();
template hkArray<hclClothContextWorldListener *, hkContainerHeapAllocator>::hkArray();
template hkArray<hclWorld *, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hclClothContextWorldListener *>::hkArrayBase();
template hkArrayBase<hclWorld *>::hkArrayBase();
template hkInplaceArray<char const *, 6, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkRefPtr<hclClothContext>::hkRefPtr();
template hkRefPtr<hkVisualDebugger>::hkRefPtr();
template hkRefPtr<hkbBehaviorContext>::hkRefPtr();
template hkRefPtr<hknpProcessContext>::hkRefPtr();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchExtractValueFunctor::AlwaysMatchExtractValueFunctor(NiPointer<NiNode> *);
template BSTArray<BSTTuple<hknpBodyId, unsigned int>, BSTArrayHeapAllocator>::~BSTArray();
template BSTDefaultScatterTable<unsigned __int64, NiPointer<NiNode>>::~BSTDefaultScatterTable<unsigned __int64, NiPointer<NiNode>>();
template BSTHashMap<unsigned __int64, NiPointer<NiNode>, BSTDefaultScatterTable>::~BSTHashMap<unsigned __int64, NiPointer<NiNode>, BSTDefaultScatterTable>();
template BSTHashMapBase<BSTHashMapTraits<unsigned __int64, NiPointer<NiNode>, BSTDefaultScatterTable<unsigned __int64, NiPointer<NiNode>>>>::~BSTHashMapBase<BSTHashMapTraits<unsigned __int64, NiPointer<NiNode>, BSTDefaultScatterTable<unsigned __int64, NiPointer<NiNode>>>>();
template BSTScatterTable<hkMonitorStream *, hkMonitorStream *, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTable<unsigned __int64, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::~BSTScatterTable<unsigned __int64, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>();
template BSTScatterTableDefaultHashPolicy<hkMonitorStream *>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultKVStorage<unsigned __int64, NiPointer<NiNode>>::~BSTScatterTableDefaultKVStorage<unsigned __int64, NiPointer<NiNode>>();
template BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, BSTSetKeyValuePolicy>::~BSTScatterTableEntry();
template BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage>();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, BSTSetKeyValuePolicy>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage>>();
template BSTScatterTableKernel<BSTScatterTableTraits<hkMonitorStream *, hkMonitorStream *, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkMonitorStream *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, BSTSetKeyValuePolicy>>, 8>>::~BSTScatterTableKernel<BSTScatterTableTraits<hkMonitorStream *, hkMonitorStream *, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkMonitorStream *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, BSTSetKeyValuePolicy>>, 8>>();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTSetBase<BSTSetTraits<hkMonitorStream *, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator>>::~BSTSetBase();
template BSTSetKeyValuePolicy<hkMonitorStream *, hkMonitorStream *>::~BSTSetKeyValuePolicy();
template hkArray<hclClothContextWorldListener *, hkContainerHeapAllocator>::~hkArray();
template hkArray<hclWorld *, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hclClothContextWorldListener *>::~hkArrayBase();
template hkArrayBase<hclWorld *>::~hkArrayBase();
template hkInplaceArray<char const *, 6, hkContainerHeapAllocator>::~hkInplaceArray();
template hkLocalArray<hkProcessContext *>::~hkLocalArray();
template hkRefPtr<hclClothContext>::~hkRefPtr();
template hkRefPtr<hkVisualDebugger>::~hkRefPtr();
template hkRefPtr<hkbBehaviorContext>::~hkRefPtr();
template hkRefPtr<hknpProcessContext>::~hkRefPtr();
template BSTScatterTableBase<BSTScatterTableTraits<hkMonitorStream *, hkMonitorStream *, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkMonitorStream *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, BSTSetKeyValuePolicy>>, 8>>::ConstIterator::~ConstIterator();
template void hkRefPtr<hclClothContext>::operator=(hclClothContext *);
template void hkRefPtr<hkVisualDebugger>::operator=(hkVisualDebugger *);
template void hkRefPtr<hkbBehaviorContext>::operator=(hkbBehaviorContext *);
template void hkRefPtr<hknpProcessContext>::operator=(hknpProcessContext *);
template bool BSTScatterTableBase<BSTScatterTableTraits<hkMonitorStream *, hkMonitorStream *, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkMonitorStream *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, BSTSetKeyValuePolicy>>, 8>>::ConstIterator::operator!=(BSTScatterTableBase<BSTScatterTableTraits<hkMonitorStream *, hkMonitorStream *, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkMonitorStream *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, BSTSetKeyValuePolicy>>, 8>>::ConstIterator const &) const;
template BSTTuple<hknpBodyId, unsigned int> & BSTArray<BSTTuple<hknpBodyId, unsigned int>, BSTArrayHeapAllocator>::operator[](unsigned int);
template hclWorld *& hkArrayBase<hclWorld *>::operator[](int);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchExtractValueFunctor::operator()(unsigned __int64 const &, NiPointer<NiNode> const &) const;
template bool BSTSetBase<BSTSetTraits<hkMonitorStream *, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator>>::AddElement(hkMonitorStream *const &);
template unsigned int BSTArray<BSTTuple<hknpBodyId, unsigned int>, BSTArrayHeapAllocator>::AddUninitialized();
template BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, BSTSetKeyValuePolicy> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, BSTSetKeyValuePolicy>>::Allocate(unsigned int) const;
template BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template void BSTArray<BSTTuple<hknpBodyId, unsigned int>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, BSTSetKeyValuePolicy>>::Deallocate(BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, BSTSetKeyValuePolicy> *) const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<hkMonitorStream *, hkMonitorStream *, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkMonitorStream *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, BSTSetKeyValuePolicy>>, 8>>::DestructEntry(BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, BSTSetKeyValuePolicy> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage> *);
template void BSTArray<BSTTuple<hknpBodyId, unsigned int>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<hkMonitorStream *, hkMonitorStream *, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkMonitorStream *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, BSTSetKeyValuePolicy>>, 8>>::GetNewEntry(BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, BSTSetKeyValuePolicy> *);
template BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<hkMonitorStream *, hkMonitorStream *, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkMonitorStream *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, BSTSetKeyValuePolicy>>, 8>>::GetOccupied(BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, BSTSetKeyValuePolicy> *, BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, BSTSetKeyValuePolicy> const *);
template unsigned int BSTScatterTableDefaultHashPolicy<hkMonitorStream *>::Hash(hkMonitorStream *const &) const;
template BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<hkMonitorStream *, hkMonitorStream *, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkMonitorStream *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, BSTSetKeyValuePolicy>>, 8>>::HashToEntry(BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, BSTSetKeyValuePolicy> *, unsigned int);
template BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, BSTSetKeyValuePolicy> const * BSTScatterTableKernel<BSTScatterTableTraits<hkMonitorStream *, hkMonitorStream *, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkMonitorStream *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, BSTSetKeyValuePolicy>>, 8>>::HashToEntry(BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, BSTSetKeyValuePolicy> const *, unsigned int) const;
template BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<hkMonitorStream *, hkMonitorStream *, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkMonitorStream *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, BSTSetKeyValuePolicy>>, 8>>::HashToIndex(unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<hkMonitorStream *, hkMonitorStream *, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkMonitorStream *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, BSTSetKeyValuePolicy>>, 8>>::InitializeTable(BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, BSTSetKeyValuePolicy> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(unsigned __int64 const &, NiPointer<NiNode> const &);
template unsigned __int64 const & BSTScatterTableDefaultKVStorage<unsigned __int64, NiPointer<NiNode>>::QKey() const;
template hkMonitorStream *const & BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, BSTSetKeyValuePolicy>::QKey() const;
template unsigned __int64 const & BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage>::QKey() const;
template hkMonitorStream *const & BSTSetKeyValuePolicy<hkMonitorStream *, hkMonitorStream *>::QKey() const;
template BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<hkMonitorStream *, hkMonitorStream *, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkMonitorStream *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, BSTSetKeyValuePolicy>>, 8>>::QTerminatorAddr();
template BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template NiPointer<NiNode> const & BSTScatterTableDefaultKVStorage<unsigned __int64, NiPointer<NiNode>>::QValue() const;
template hkMonitorStream *const & BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, BSTSetKeyValuePolicy>::QValue() const;
template NiPointer<NiNode> const & BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage>::QValue() const;
template hkMonitorStream *const & BSTSetKeyValuePolicy<hkMonitorStream *, hkMonitorStream *>::QValue() const;
template bool BSTHashMapBase<BSTHashMapTraits<unsigned __int64, NiPointer<NiNode>, BSTDefaultScatterTable<unsigned __int64, NiPointer<NiNode>>>>::SetAt(unsigned __int64 const &, NiPointer<NiNode> const &);
template void BSTScatterTableDefaultKVStorage<unsigned __int64, NiPointer<NiNode>>::SetValue(NiPointer<NiNode> const &);
template void BSTScatterTableEntry<hkMonitorStream *, hkMonitorStream *, BSTSetKeyValuePolicy>::SetValue(hkMonitorStream *const &);
template void BSTScatterTableEntry<unsigned __int64, NiPointer<NiNode>, BSTScatterTableDefaultKVStorage>::SetValue(NiPointer<NiNode> const &);
template void BSTSetKeyValuePolicy<hkMonitorStream *, hkMonitorStream *>::SetValue(hkMonitorStream *const &);
template void hkArrayBase<hclClothContextWorldListener *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hclWorld *>::_clearAndDeallocate(hkMemoryAllocator &);
template hkProcess ** hkArrayBase<hkProcess *>::begin();
template void hkArrayBase<hclClothContextWorldListener *>::clear();
template void hkArrayBase<hclWorld *>::clear();
template void hkArray<hclClothContextWorldListener *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hclWorld *, hkContainerHeapAllocator>::clearAndDeallocate();
template hkProcess ** hkArrayBase<hkProcess *>::end();
template int hkArrayBase<hclClothContextWorldListener *>::getCapacity() const;
template int hkArrayBase<hclWorld *>::getCapacity() const;
template int hkArrayBase<hclWorld *>::getSize() const;
template void hkRefPtr<hclClothContext>::setAndDontIncrementRefCount(hclClothContext *);
template void hkRefPtr<hkVisualDebugger>::setAndDontIncrementRefCount(hkVisualDebugger *);
template void hkRefPtr<hkbBehaviorContext>::setAndDontIncrementRefCount(hkbBehaviorContext *);
template void hkRefPtr<hknpProcessContext>::setAndDontIncrementRefCount(hknpProcessContext *);
template hclClothContext * hkRefPtr<hclClothContext>::val() const;
template hkVisualDebugger * hkRefPtr<hkVisualDebugger>::val() const;
template hkbBehaviorContext * hkRefPtr<hkbBehaviorContext>::val() const;
template hknpProcessContext * hkRefPtr<hknpProcessContext>::val() const;
template hkBool hkLocalArray<hkProcessContext *>::wasReallocated() const;
#endif
