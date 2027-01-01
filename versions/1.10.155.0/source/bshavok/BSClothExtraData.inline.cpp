// The inline functions and templates of headers that the original's compiler wrote out for BSClothExtraData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hclInstantiationOutput;

#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "gamebryo/corelibs/nimain/bsdynamictrishape.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/source/cloth/cloth/cloth/hclclothinstance.h"
#include "havok/source/cloth/cloth/utilities/instantiation/hclinstantiationutil.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/serialize/util/hkrootlevelcontainer.h"

template unsigned int BSTArray<hkRefPtr<hclClothInstance>, BSTArrayHeapAllocator>::Add<hclClothInstance *>(hclClothInstance *);
template void BSTArray<hkRefPtr<hclClothInstance>, BSTArrayHeapAllocator>::ConstructItems<hclClothInstance *>(unsigned int, unsigned int, hclClothInstance *);
template hkRootLevelContainer::NamedVariant const * hkAddByteOffsetConst<hkRootLevelContainer::NamedVariant>(hkRootLevelContainer::NamedVariant const *, __int64);
template BSTArray<hkRefPtr<hclClothInstance>, BSTArrayHeapAllocator>::BSTArray<hkRefPtr<hclClothInstance>, BSTArrayHeapAllocator>();
template BSTArrayIterator<hkRefPtr<hclClothInstance>>::BSTArrayIterator(hkRefPtr<hclClothInstance> *);
template hkArray<hkRootLevelContainer::NamedVariant, hkContainerHeapAllocator>::hkArray<hkRootLevelContainer::NamedVariant, hkContainerHeapAllocator>();
template hkArrayBase<hkRootLevelContainer::NamedVariant>::hkArrayBase<hkRootLevelContainer::NamedVariant>();
template hkRefPtr<hclClothInstance>::hkRefPtr(hclClothInstance *);
template BSTArray<BSDynamicTriShape *, BSScrapArrayAllocator>::~BSTArray<BSDynamicTriShape *, BSScrapArrayAllocator>();
template BSTArray<hkRefPtr<hclClothInstance>, BSTArrayHeapAllocator>::~BSTArray<hkRefPtr<hclClothInstance>, BSTArrayHeapAllocator>();
template BSTArrayIterator<hkRefPtr<hclClothInstance>>::~BSTArrayIterator<hkRefPtr<hclClothInstance>>();
template hkRefPtr<hclClothInstance>::~hkRefPtr<hclClothInstance>();
template void * hkRefPtr<hclClothInstance>::operator new(unsigned __int64, void *);
template void hkRefPtr<hclClothInstance>::operator delete(void *, unsigned __int64);
template hkRefPtr<hclClothInstance> & BSTArrayIterator<hkRefPtr<hclClothInstance>>::operator*() const;
template BSTArrayIterator<hkRefPtr<hclClothInstance>> & BSTArrayIterator<hkRefPtr<hclClothInstance>>::operator++();
template unsigned int BSTArray<hkRefPtr<hclClothInstance>, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSDynamicTriShape *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<hkRefPtr<hclClothInstance>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSDynamicTriShape *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<hkRefPtr<hclClothInstance>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSTArrayIterator<hkRefPtr<hclClothInstance>> BSTArray<hkRefPtr<hclClothInstance>, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<hkRefPtr<hclClothInstance>> BSTArray<hkRefPtr<hclClothInstance>, BSTArrayHeapAllocator>::end();

#ifdef BETAVERSION
template void hkRefPtr<hclClothInstance>::operator delete(void *, void *);
#endif
