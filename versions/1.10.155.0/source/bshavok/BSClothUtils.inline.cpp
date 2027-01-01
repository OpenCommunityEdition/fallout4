// The inline functions and templates of headers that the original's compiler wrote out for BSClothUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hclInstantiationInput;
class __declspec(dllexport) hclInstantiationUtil;
class __declspec(dllexport) NiMatrix3;

#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstobjectarena.h"
#include "gamebryo/corelibs/nimain/bsdynamictrishape.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/cloth/cloth/operator/convert/hclruntimeconversioninfo.h"
#include "havok/source/cloth/cloth/operator/hcloperator.h"
#include "havok/source/cloth/cloth/operator/hcloperatortype.h"
#include "havok/source/cloth/cloth/state/hclclothstate.h"
#include "havok/source/cloth/cloth/transformset/hcltransformsetdefinition.h"
#include "havok/source/cloth/cloth/transformset/usage/hcltransformsetusage.h"
#include "havok/source/cloth/cloth/utilities/instantiation/hclinstantiationutil.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/bitfield/hkbitfield.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template unsigned int BSTObjectArena<NiAVObject *, BSTObjectArenaScrapAlloc, 32>::Add<NiPointer<NiAVObject>>(NiPointer<NiAVObject>);
template unsigned int BSTArray<NiPoint3A, BSTArrayHeapAllocator>::Add<NiPoint3>(NiPoint3);
template void BSTArray<NiPoint3A, BSTArrayHeapAllocator>::ConstructItems<NiPoint3>(unsigned int, unsigned int, NiPoint3);
template void hkArrayUtil::construct<hclTransformSetUsage::TransformTracker>(hclTransformSetUsage::TransformTracker *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hclTransformSetUsage::TransformTracker>(hclTransformSetUsage::TransformTracker *, int, hkTrait::TraitBool<0>);
template BSDynamicTriShape *&& std::move<BSDynamicTriShape *&>(BSDynamicTriShape *&);
template void hkAlgorithm::quickSort<unsigned short>(unsigned short *, int);
template void hkAlgorithm::quickSort<unsigned short, hkAlgorithm::less<unsigned short>>(unsigned short *, int, hkAlgorithm::less<unsigned short>);
template void hkAlgorithm::quickSortRecursive<unsigned short, hkAlgorithm::less<unsigned short>>(unsigned short *, int, int, hkAlgorithm::less<unsigned short>);
template int hkAlgorithm::removeDuplicatesFromSortedList<unsigned short>(unsigned short *__restrict, int);
template int hkAlgorithm::removeDuplicatesFromSortedList<unsigned short, hkAlgorithm::eq<unsigned short>>(unsigned short *__restrict, int, hkAlgorithm::eq<unsigned short>);
template BSScrapArray<BSDynamicTriShape *>::BSScrapArray();
template BSTArray<BSDynamicTriShape *, BSScrapArrayAllocator>::BSTArray();
template BSTArray<NiPoint3A, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayIterator<unsigned short>::BSTArrayIterator(unsigned short *);
template hkArray<unsigned short, hkContainerTempAllocator>::hkArray();
template hkArray<hclTransformSetUsage::TransformTracker, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hclTransformSetUsage::TransformTracker>::hkArrayBase();
template BSTArray<NiPoint3A, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayIterator<unsigned short>::~BSTArrayIterator();
template hkArray<unsigned short, hkContainerTempAllocator>::~hkArray();
template hkArray<hclTransformSetUsage::TransformTracker, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hclTransformSetUsage::TransformTracker>::~hkArrayBase();
template hkBool hkEnum<hclOperatorType, unsigned int>::operator==(hclOperatorType) const;
template hkBool hkEnum<hclRuntimeConversionInfo::VectorConversion, unsigned char>::operator!=(hclRuntimeConversionInfo::VectorConversion) const;
template BSDynamicTriShape *& BSTArray<BSDynamicTriShape *, BSScrapArrayAllocator>::operator[](unsigned int);
template NiPoint3A & BSTArray<NiPoint3A, BSTArrayHeapAllocator>::operator[](unsigned int);
template hclTransformSetDefinition const *const & hkArrayBase<hclTransformSetDefinition const *>::operator[](int) const;
template hclClothState::TransformSetAccess const & hkArrayBase<hclClothState::TransformSetAccess>::operator[](int) const;
template hclTransformSetUsage::TransformTracker & hkArrayBase<hclTransformSetUsage::TransformTracker>::operator[](int);
template hclTransformSetUsage::TransformTracker const & hkArrayBase<hclTransformSetUsage::TransformTracker>::operator[](int) const;
template unsigned int hkAlgorithm::eq<unsigned short>::operator()(unsigned short const &, unsigned short const &);
template unsigned int hkAlgorithm::less<unsigned short>::operator()(unsigned short const &, unsigned short const &);
template unsigned int BSTArray<BSDynamicTriShape *, BSScrapArrayAllocator>::Add(BSDynamicTriShape *&&);
template unsigned int BSTArray<BSDynamicTriShape *, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<NiPoint3A, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<NiPoint3A, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<NiPoint3A, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>::SetSize(unsigned int);
template void hkArrayBase<hclTransformSetUsage::TransformTracker>::_clearAndDeallocate(hkMemoryAllocator &);
template hkResult hkArrayBase<hclTransformSetUsage::TransformTracker>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hclTransformSetUsage::TransformTracker>::_setSize(hkMemoryAllocator &, int);
template BSTArrayIterator<unsigned short> BSTArray<unsigned short, BSTArrayHeapAllocator>::begin();
template hclClothState const *const * hkArrayBase<hclClothState const *>::begin() const;
template hclOperator const *const * hkArrayBase<hclOperator const *>::begin() const;
template void hkArrayBase<hclTransformSetUsage::TransformTracker>::clear();
template void hkArray<unsigned short, hkContainerTempAllocator>::clearAndDeallocate();
template void hkArray<hclTransformSetUsage::TransformTracker, hkContainerHeapAllocator>::clearAndDeallocate();
template BSTArrayIterator<unsigned short> BSTArray<unsigned short, BSTArrayHeapAllocator>::end();
template hclClothState const *const * hkArrayBase<hclClothState const *>::end() const;
template hclOperator const *const * hkArrayBase<hclOperator const *>::end() const;
template int hkArrayBase<hclTransformSetUsage::TransformTracker>::getCapacity() const;
template int hkArrayBase<hclClothState const *>::getSize() const;
template int hkArrayBase<hclTransformSetDefinition const *>::getSize() const;
template int hkArrayBase<hclClothState::TransformSetAccess>::getSize() const;
template int hkArrayBase<hclTransformSetUsage::TransformTracker>::getSize() const;
template int hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>>::getStartBit() const;
template hkBool hkArrayBase<hclClothState const *>::isEmpty() const;
template void hkArray<unsigned short, hkContainerTempAllocator>::pushBack(unsigned short const &);
template hkResult hkArray<unsigned short, hkContainerTempAllocator>::reserve(int);
template void hkArray<hclTransformSetUsage::TransformTracker, hkContainerHeapAllocator>::setSize(int);
