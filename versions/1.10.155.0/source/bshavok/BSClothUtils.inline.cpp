// The inline functions and templates of headers that the original's compiler wrote out for BSClothUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hclInstantiationInput;
class __declspec(dllexport) hclInstantiationUtil;
class __declspec(dllexport) hkBitField;
class __declspec(dllexport) hclBuffer;
class __declspec(dllexport) hclTransformSet;
class __declspec(dllexport) NiMatrix3;
class __declspec(dllexport) hkMatrix4f;

#include <xmmintrin.h>
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstset.h"
#include "bshavok/bhkconvert.h"
#include "bshavok/bsclothutils.h"
#include "bsmain/bsnodevisitation.h"
#include "gamebryo/corelibs/nimain/bsdynamictrishape.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/common/base/math/matrix/hkmatrix4util.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/cloth/cloth/buffer/hclbuffer.h"
#include "havok/source/cloth/cloth/operator/convert/hclruntimeconversioninfo.h"
#include "havok/source/cloth/cloth/operator/hcloperator.h"
#include "havok/source/cloth/cloth/operator/hcloperatortype.h"
#include "havok/source/cloth/cloth/operator/meshbonedeform/hclsimplemeshbonedeformoperator.h"
#include "havok/source/cloth/cloth/simcloth/hclsimclothinstance.h"
#include "havok/source/cloth/cloth/state/hclclothstate.h"
#include "havok/source/cloth/cloth/transformset/hcltransformset.h"
#include "havok/source/cloth/cloth/transformset/hcltransformsetdefinition.h"
#include "havok/source/cloth/cloth/transformset/usage/hcltransformsetusage.h"
#include "havok/source/cloth/cloth/utilities/instantiation/hclinstantiationutil.h"
#include "havok/source/common/base/algorithm/sort/hksort.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/bitfield/hkbitfield.h"
#include "havok/source/common/base/types/hkbasetypes.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
unsigned int (*phkBitFieldImpl_op_or)(unsigned int, unsigned int) = &hkBitFieldImpl::op_or;
int (*phkMath_max2_int_int)(int, int) = &hkMath::max2<int, int>;
int (*phkMath_min2_int_int)(int, int) = &hkMath::min2<int, int>;
void (*phkBitFieldImpl_inplaceBitwiseOp_hkBitFieldStorage_hkArray_unsigned_int_hkContainerHeapAllocator_hkBitFieldStorage_hkArray_unsigned_int_hkContainerHeapAllocator_unsigned_int___cdecl_unsigned_int_unsigned_int)(hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > > &, const hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > > &, unsigned int (*)(unsigned int, unsigned int)) = &hkBitFieldImpl::inplaceBitwiseOp<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> >, hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> >, unsigned int (__cdecl*)(unsigned int, unsigned int)>;
template unsigned int BSTObjectArena<NiAVObject *, BSTObjectArenaScrapAlloc, 32>::Add<NiPointer<NiAVObject>>(NiPointer<NiAVObject>);
template unsigned int BSTArray<NiPoint3A, BSTArrayHeapAllocator>::Add<NiPoint3>(NiPoint3);
template void BSTArray<NiPoint3A, BSTArrayHeapAllocator>::ConstructItems<NiPoint3>(unsigned int, unsigned int, NiPoint3);
template void hkArrayUtil::construct<hclTransformSetUsage::TransformTracker>(hclTransformSetUsage::TransformTracker *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkMatrix4f>(hkMatrix4f *, int, hkMatrix4f const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkQsTransformf>(hkQsTransformf *, int, hkQsTransformf const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hclTransformSetUsage::TransformTracker>(hclTransformSetUsage::TransformTracker *, int, hkTrait::TraitBool<0>);
template BSDynamicTriShape *&& std::move<BSDynamicTriShape *&>(BSDynamicTriShape *&);
template BSClothUtils::BSTransformSet::DeformationBone && std::move<BSClothUtils::BSTransformSet::DeformationBone &>(BSClothUtils::BSTransformSet::DeformationBone &);
template void hkAlgorithm::quickSort<unsigned short>(unsigned short *, int);
template void hkAlgorithm::quickSort<unsigned short, hkAlgorithm::less<unsigned short>>(unsigned short *, int, hkAlgorithm::less<unsigned short>);
template void hkAlgorithm::quickSortRecursive<unsigned short, hkAlgorithm::less<unsigned short>>(unsigned short *, int, int, hkAlgorithm::less<unsigned short>);
template int hkAlgorithm::removeDuplicatesFromSortedList<unsigned short>(unsigned short *__restrict, int);
template int hkAlgorithm::removeDuplicatesFromSortedList<unsigned short, hkAlgorithm::eq<unsigned short>>(unsigned short *__restrict, int, hkAlgorithm::eq<unsigned short>);
template BSScrapArray<BSDynamicTriShape *>::BSScrapArray();
template BSTArray<BSDynamicTriShape *, BSScrapArrayAllocator>::BSTArray();
template BSTArray<BSClothUtils::BSTransformSet::DeformationBone, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTArray<NiPoint3A, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSClothUtils::BSTransformSet::DeformationBone>::BSTArrayConstIterator(BSClothUtils::BSTransformSet::DeformationBone const *);
template BSTArrayIterator<unsigned short>::BSTArrayIterator(unsigned short *);
template BSTArrayIterator<BSClothUtils::BSTransformSet::DeformationBone>::BSTArrayIterator(BSClothUtils::BSTransformSet::DeformationBone *);
template BSTObjectArena<BSClothUtils::BSInstantiationUtil::Mesh, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template hkArray<unsigned short, hkContainerTempAllocator>::hkArray();
template hkArray<hclTransformSetUsage::TransformTracker, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hclTransformSetUsage::TransformTracker>::hkArrayBase();
template hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>>::hkBitFieldBase(hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>> const &);
template BSTObjectArena<BSClothUtils::BSInstantiationUtil::Mesh, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<BSClothUtils::BSInstantiationUtil::Mesh, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTArray<BSClothUtils::BSTransformSet::DeformationBone, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<NiPoint3A, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSClothUtils::BSTransformSet::DeformationBone>::~BSTArrayConstIterator();
template BSTArrayIterator<unsigned short>::~BSTArrayIterator();
template BSTArrayIterator<BSClothUtils::BSTransformSet::DeformationBone>::~BSTArrayIterator();
template hkArray<unsigned short, hkContainerTempAllocator>::~hkArray();
template hkArray<hclTransformSetUsage::TransformTracker, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hclTransformSetUsage::TransformTracker>::~hkArrayBase();
template hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>> & hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>>::operator=(hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>> const &);
template hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>> & hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>::operator=(hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>> const &);
template hkBool hkEnum<hclOperatorType, unsigned int>::operator==(hclOperatorType) const;
template bool BSTArrayConstIterator<BSClothUtils::BSTransformSet::DeformationBone>::operator!=(BSTArrayConstIterator<BSClothUtils::BSTransformSet::DeformationBone> const &) const;
template hkBool hkEnum<hclRuntimeConversionInfo::VectorConversion, unsigned char>::operator!=(hclRuntimeConversionInfo::VectorConversion) const;
template BSDynamicTriShape *& BSTArray<BSDynamicTriShape *, BSScrapArrayAllocator>::operator[](unsigned int);
template NiPoint3A & BSTArray<NiPoint3A, BSTArrayHeapAllocator>::operator[](unsigned int);
template hclSimClothInstance *& hkArrayBase<hclSimClothInstance *>::operator[](int);
template hclTransformSetDefinition const *const & hkArrayBase<hclTransformSetDefinition const *>::operator[](int) const;
template hclClothState::TransformSetAccess const & hkArrayBase<hclClothState::TransformSetAccess>::operator[](int) const;
template hclTransformSetUsage::TransformTracker & hkArrayBase<hclTransformSetUsage::TransformTracker>::operator[](int);
template hclTransformSetUsage::TransformTracker const & hkArrayBase<hclTransformSetUsage::TransformTracker>::operator[](int) const;
template unsigned short & BSTArrayIterator<unsigned short>::operator*() const;
template BSClothUtils::BSTransformSet::DeformationBone & BSTArrayIterator<BSClothUtils::BSTransformSet::DeformationBone>::operator*() const;
template BSTArrayIterator<unsigned short> & BSTArrayIterator<unsigned short>::operator++();
template BSTArrayIterator<BSClothUtils::BSTransformSet::DeformationBone> & BSTArrayIterator<BSClothUtils::BSTransformSet::DeformationBone>::operator++();
template unsigned int hkAlgorithm::eq<unsigned short>::operator()(unsigned short const &, unsigned short const &);
template unsigned int hkAlgorithm::less<unsigned short>::operator()(unsigned short const &, unsigned short const &);
template unsigned int BSTArray<BSDynamicTriShape *, BSScrapArrayAllocator>::Add(BSDynamicTriShape *&&);
template unsigned int BSTArray<BSClothUtils::BSTransformSet::DeformationBone, BSTArrayHeapAllocator>::Add(BSClothUtils::BSTransformSet::DeformationBone &&);
template unsigned int BSTArray<BSDynamicTriShape *, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BSClothUtils::BSTransformSet::DeformationBone, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<NiPoint3A, BSTArrayHeapAllocator>::AddUninitialized();
template BSClothUtils::BSInstantiationUtil::Mesh * BSTObjectArena<BSClothUtils::BSInstantiationUtil::Mesh, BSTObjectArenaScrapAlloc, 32>::Allocate();
template void BSTArray<BSClothUtils::BSTransformSet::DeformationBone, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NiPoint3A, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSClothUtils::BSTransformSet::DeformationBone, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NiPoint3A, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<BSClothUtils::BSTransformSet::DeformationBone, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template char const * BSTObjectArena<BSClothUtils::BSInstantiationUtil::Mesh, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<BSClothUtils::BSInstantiationUtil::Mesh, BSTObjectArenaScrapAlloc, 32>::Page const *);
template BSClothUtils::BSInstantiationUtil::Mesh const * BSTObjectArena<BSClothUtils::BSInstantiationUtil::Mesh, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<BSClothUtils::BSInstantiationUtil::Mesh, BSTObjectArenaScrapAlloc, 32>::Page const *);
template unsigned int BSTArray<BSClothUtils::BSTransformSet::DeformationBone, BSTArrayHeapAllocator>::QAllocSize() const;
template void * BSTObjectArena<BSClothUtils::BSInstantiationUtil::Mesh, BSTObjectArenaScrapAlloc, 32>::Reserve();
template bool BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>::SetSize(unsigned int);
template void hkArrayBase<hclTransformSetUsage::TransformTracker>::_clearAndDeallocate(hkMemoryAllocator &);
template hkResult hkArrayBase<hclTransformSetUsage::TransformTracker>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hclTransformSetUsage::TransformTracker>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hkMatrix4f>::_setSize(hkMemoryAllocator &, int, hkMatrix4f const &);
template void hkArrayBase<hkQsTransformf>::_setSize(hkMemoryAllocator &, int, hkQsTransformf const &);
template BSTArrayIterator<unsigned short> BSTArray<unsigned short, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSClothUtils::BSTransformSet::DeformationBone> BSTArray<BSClothUtils::BSTransformSet::DeformationBone, BSTArrayHeapAllocator>::begin();
template hclClothState const *const * hkArrayBase<hclClothState const *>::begin() const;
template hclOperator const *const * hkArrayBase<hclOperator const *>::begin() const;
template hclSimpleMeshBoneDeformOperator::TriangleBonePair const * hkArrayBase<hclSimpleMeshBoneDeformOperator::TriangleBonePair>::begin() const;
template void hkArrayBase<hclTransformSetUsage::TransformTracker>::clear();
template void hkArray<unsigned short, hkContainerTempAllocator>::clearAndDeallocate();
template void hkArray<hclTransformSetUsage::TransformTracker, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArrayBase<hclTransformSetUsage::TransformTracker>::copy(hclTransformSetUsage::TransformTracker *, hclTransformSetUsage::TransformTracker const *, int);
template BSTArrayIterator<unsigned short> BSTArray<unsigned short, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSClothUtils::BSTransformSet::DeformationBone> BSTArray<BSClothUtils::BSTransformSet::DeformationBone, BSTArrayHeapAllocator>::end();
template hclClothState const *const * hkArrayBase<hclClothState const *>::end() const;
template hclOperator const *const * hkArrayBase<hclOperator const *>::end() const;
template hclSimpleMeshBoneDeformOperator::TriangleBonePair const * hkArrayBase<hclSimpleMeshBoneDeformOperator::TriangleBonePair>::end() const;
template int hkArrayBase<hclTransformSetUsage::TransformTracker>::getCapacity() const;
template int hkArrayBase<hclSimClothInstance *>::getSize() const;
template int hkArrayBase<hclClothState const *>::getSize() const;
template int hkArrayBase<hclTransformSetDefinition const *>::getSize() const;
template int hkArrayBase<hclClothState::TransformSetAccess>::getSize() const;
template int hkArrayBase<hclTransformSetUsage::TransformTracker>::getSize() const;
template int hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>>::getStartBit() const;
template hkResult hkMatrix4UtilImpl<float>::invert(hkMatrix4f &, hkSimdFloat32 const &);
template hkBool hkArrayBase<hclClothState const *>::isEmpty() const;
template void hkArray<unsigned short, hkContainerTempAllocator>::pushBack(unsigned short const &);
template hkResult hkArray<unsigned short, hkContainerTempAllocator>::reserve(int);
template void hkArray<hclTransformSetUsage::TransformTracker, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hkMatrix4f, hkContainerHeapAllocator>::setSize(int, hkMatrix4f const &);
template void hkArray<hkQsTransformf, hkContainerHeapAllocator>::setSize(int, hkQsTransformf const &);
