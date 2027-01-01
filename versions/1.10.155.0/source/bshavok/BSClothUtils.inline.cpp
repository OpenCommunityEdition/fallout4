// The inline functions and templates of headers that the original's compiler wrote out for BSClothUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hclInstantiationInput;
class __declspec(dllexport) hclInstantiationUtil;
class __declspec(dllexport) hkBitField;
class __declspec(dllexport) hclBuffer;
class __declspec(dllexport) hclTransformSet;
class __declspec(dllexport) NiMatrix3;
class __declspec(dllexport) hkMatrix4f;
#ifdef BETAVERSION
class __declspec(dllexport) hclUserSetupRuntimeDisplayData;
class __declspec(dllexport) hclUserSetupRuntimeSkeletonData;
class __declspec(dllexport) hclSceneDataSetupMesh;
class __declspec(dllexport) hclSetupMesh;
class __declspec(dllexport) hclSkeletonTransformSetSetupObject;
class __declspec(dllexport) hclSimClothInstance;
struct __declspec(dllexport) hclTransformSetUsage;
#endif

#include <new>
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
#ifdef BETAVERSION
#include "bscore/bscoretypes.h"
#include "bscore/bscrc32.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstbtree.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscrapset.h"
#include "havok/source/animation/animation/rig/hkaskeleton.h"
#include "havok/source/cloth/cloth/buffer/hclbufferlayout.h"
#include "havok/source/cloth/cloth/cloth/hclclothdata.h"
#include "havok/source/cloth/cloth/simcloth/hclsimclothdata.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/scenedata/mesh/hkxvertexbuffer.h"
#endif

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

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

#ifdef BETAVERSION
template unsigned int BSTObjectArena<hkRefPtr<hclClothData>, BSTObjectArenaScrapAlloc, 32>::Add<hclClothData *>(hclClothData *);
template unsigned int BSCRC32::CRC<hclSetupMesh const *>(hclSetupMesh const *const &, unsigned int);
template void BSTBTreePolicy<NiPointer<NiAVObject>, NiPointer<NiAVObject>, BSTScrapSet<NiPointer<NiAVObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearEachImpl<BSTBTreePolicy<NiPointer<NiAVObject>, NiPointer<NiAVObject>, BSTScrapSet<NiPointer<NiAVObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<NiPointer<NiAVObject>, NiPointer<NiAVObject>, BSTScrapSet<NiPointer<NiAVObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template void BSTBTreePolicy<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, BSTScrapSet<hkRefPtr<hkaSkeleton>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearEachImpl<BSTBTreePolicy<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, BSTScrapSet<hkRefPtr<hkaSkeleton>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, BSTScrapSet<hkRefPtr<hkaSkeleton>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template bool BSTBTreePolicy<NiPointer<NiAVObject>, NiPointer<NiAVObject>, BSTScrapSet<NiPointer<NiAVObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::InsertEntry<BSTBTreePolicy<NiPointer<NiAVObject>, NiPointer<NiAVObject>, BSTScrapSet<NiPointer<NiAVObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<NiPointer<NiAVObject>, NiPointer<NiAVObject>, BSTScrapSet<NiPointer<NiAVObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *&, NiPointer<NiAVObject> const &, NiPointer<NiAVObject> const &, BSTBTreePolicy<NiPointer<NiAVObject>, NiPointer<NiAVObject>, BSTScrapSet<NiPointer<NiAVObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template bool BSTBTreePolicy<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, BSTScrapSet<hkRefPtr<hkaSkeleton>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::InsertEntry<BSTBTreePolicy<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, BSTScrapSet<hkRefPtr<hkaSkeleton>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, BSTScrapSet<hkRefPtr<hkaSkeleton>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *&, hkRefPtr<hkaSkeleton> const &, hkRefPtr<hkaSkeleton> const &, BSTBTreePolicy<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, BSTScrapSet<hkRefPtr<hkaSkeleton>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template bool BSTBTreePolicy<NiPointer<NiAVObject>, NiPointer<NiAVObject>, BSTScrapSet<NiPointer<NiAVObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::InsertEntryAtRoot<BSTBTreePolicy<NiPointer<NiAVObject>, NiPointer<NiAVObject>, BSTScrapSet<NiPointer<NiAVObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(NiPointer<NiAVObject> const &, NiPointer<NiAVObject> const &, BSTBTreePolicy<NiPointer<NiAVObject>, NiPointer<NiAVObject>, BSTScrapSet<NiPointer<NiAVObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template bool BSTBTreePolicy<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, BSTScrapSet<hkRefPtr<hkaSkeleton>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::InsertEntryAtRoot<BSTBTreePolicy<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, BSTScrapSet<hkRefPtr<hkaSkeleton>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(hkRefPtr<hkaSkeleton> const &, hkRefPtr<hkaSkeleton> const &, BSTBTreePolicy<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, BSTScrapSet<hkRefPtr<hkaSkeleton>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template bool BSTBTreePolicy<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, BSTScrapSet<hkRefPtr<hkaSkeleton>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::SetAtIfNotPresentImpl<BSTBTreePolicy<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, BSTScrapSet<hkRefPtr<hkaSkeleton>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(hkRefPtr<hkaSkeleton> const &, hkRefPtr<hkaSkeleton> const &, BSTBTreePolicy<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, BSTScrapSet<hkRefPtr<hkaSkeleton>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &);
template bool BSTBTreePolicy<NiPointer<NiAVObject>, NiPointer<NiAVObject>, BSTScrapSet<NiPointer<NiAVObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::SetAtImpl<BSTBTreePolicy<NiPointer<NiAVObject>, NiPointer<NiAVObject>, BSTScrapSet<NiPointer<NiAVObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(NiPointer<NiAVObject> const &, NiPointer<NiAVObject> const &, BSTBTreePolicy<NiPointer<NiAVObject>, NiPointer<NiAVObject>, BSTScrapSet<NiPointer<NiAVObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &);
template BSTBTree<NiPointer<NiAVObject>, NiPointer<NiAVObject>, BSTScrapSet<NiPointer<NiAVObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::BSTBTree(unsigned int);
template BSTBTree<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, BSTScrapSet<hkRefPtr<hkaSkeleton>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::BSTBTree();
template BSTBTreePolicy<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, BSTScrapSet<hkRefPtr<hkaSkeleton>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::BSTBTreePolicy();
template BSTHashMapBase<BSTHashMapTraits<NiPointer<NiAVObject>, NiPointer<NiAVObject>, BSTBTreePolicy<NiPointer<NiAVObject>, NiPointer<NiAVObject>, BSTScrapSet<NiPointer<NiAVObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::BSTHashMapBase(unsigned int);
template BSTHashMapBase<BSTHashMapTraits<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, BSTBTreePolicy<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, BSTScrapSet<hkRefPtr<hkaSkeleton>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::BSTHashMapBase();
template BSTObjectArena<hkRefPtr<hclClothData>, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template BSTScatterTableDefaultHashPolicy<hclSetupMesh const *>::BSTScatterTableDefaultHashPolicy();
template BSTScrapSet<NiPointer<NiAVObject>>::BSTScrapSet(unsigned int);
template BSTScrapSet<hkRefPtr<hkaSkeleton>>::BSTScrapSet();
template BSTBTreePolicy<NiPointer<NiAVObject>, NiPointer<NiAVObject>, BSTScrapSet<NiPointer<NiAVObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<NiPointer<NiAVObject>, NiPointer<NiAVObject>, BSTScrapSet<NiPointer<NiAVObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>::PreviousValueInvokedDetect(BSTBTreePolicy<NiPointer<NiAVObject>, NiPointer<NiAVObject>, BSTScrapSet<NiPointer<NiAVObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &);
template BSTBTreePolicy<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, BSTScrapSet<hkRefPtr<hkaSkeleton>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, BSTScrapSet<hkRefPtr<hkaSkeleton>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>::PreviousValueInvokedDetect(BSTBTreePolicy<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, BSTScrapSet<hkRefPtr<hkaSkeleton>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &);
template BSTScrapSet<NiPointer<NiAVObject>>::Entry::Entry(BSTScrapSet<NiPointer<NiAVObject>>::Entry const &);
template BSTScrapSet<NiPointer<NiAVObject>>::Entry::Entry();
template BSTScrapSet<hkRefPtr<hkaSkeleton>>::Entry::Entry(BSTScrapSet<hkRefPtr<hkaSkeleton>>::Entry const &);
template BSTScrapSet<hkRefPtr<hkaSkeleton>>::Entry::Entry();
template BSTBTreePolicy<NiPointer<NiAVObject>, NiPointer<NiAVObject>, BSTScrapSet<NiPointer<NiAVObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::EntryAccum();
template BSTBTreePolicy<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, BSTScrapSet<hkRefPtr<hkaSkeleton>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::EntryAccum();
template BSTObjectArena<hkRefPtr<hclClothData>, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<hkRefPtr<hclClothData>, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTBTree<NiPointer<NiAVObject>, NiPointer<NiAVObject>, BSTScrapSet<NiPointer<NiAVObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::~BSTBTree();
template BSTBTree<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, BSTScrapSet<hkRefPtr<hkaSkeleton>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::~BSTBTree();
template BSTBTreePolicy<NiPointer<NiAVObject>, NiPointer<NiAVObject>, BSTScrapSet<NiPointer<NiAVObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::~BSTBTreePolicy();
template BSTBTreePolicy<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, BSTScrapSet<hkRefPtr<hkaSkeleton>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::~BSTBTreePolicy();
template BSTHashMapBase<BSTHashMapTraits<NiPointer<NiAVObject>, NiPointer<NiAVObject>, BSTBTreePolicy<NiPointer<NiAVObject>, NiPointer<NiAVObject>, BSTScrapSet<NiPointer<NiAVObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::~BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, BSTBTreePolicy<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, BSTScrapSet<hkRefPtr<hkaSkeleton>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::~BSTHashMapBase();
template BSTObjectArena<hkRefPtr<hclClothData>, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template BSTScatterTableDefaultHashPolicy<hclSetupMesh const *>::~BSTScatterTableDefaultHashPolicy();
template BSTScrapSet<NiPointer<NiAVObject>>::~BSTScrapSet();
template BSTScrapSet<hkRefPtr<hkaSkeleton>>::~BSTScrapSet();
template BSTScrapSet<NiPointer<NiAVObject>>::Entry::~Entry();
template BSTScrapSet<hkRefPtr<hkaSkeleton>>::Entry::~Entry();
template BSTBTreePolicy<NiPointer<NiAVObject>, NiPointer<NiAVObject>, BSTScrapSet<NiPointer<NiAVObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::~EntryAccum();
template BSTBTreePolicy<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, BSTScrapSet<hkRefPtr<hkaSkeleton>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::~EntryAccum();
template BSTBTreePolicy<NiPointer<NiAVObject>, NiPointer<NiAVObject>, BSTScrapSet<NiPointer<NiAVObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<NiPointer<NiAVObject>, NiPointer<NiAVObject>, BSTScrapSet<NiPointer<NiAVObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor> const & BSTBTreePolicy<NiPointer<NiAVObject>, NiPointer<NiAVObject>, BSTScrapSet<NiPointer<NiAVObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<NiPointer<NiAVObject>, NiPointer<NiAVObject>, BSTScrapSet<NiPointer<NiAVObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>::operator=(NiPointer<NiAVObject> const &);
template BSTBTreePolicy<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, BSTScrapSet<hkRefPtr<hkaSkeleton>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, BSTScrapSet<hkRefPtr<hkaSkeleton>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor> const & BSTBTreePolicy<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, BSTScrapSet<hkRefPtr<hkaSkeleton>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, BSTScrapSet<hkRefPtr<hkaSkeleton>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>::operator=(hkRefPtr<hkaSkeleton> const &);
template void hkEnum<hclClothData::Platform, unsigned int>::operator=(hclClothData::Platform);
template void hkEnum<hclBufferLayout::SlotFlags, unsigned char>::operator=(hclBufferLayout::SlotFlags);
template void hkEnum<hclBufferLayout::TriangleFormat, unsigned char>::operator=(hclBufferLayout::TriangleFormat);
template void hkEnum<hclRuntimeConversionInfo::VectorConversion, unsigned char>::operator=(hclRuntimeConversionInfo::VectorConversion);
template void hkRefPtr<hkaSkeleton>::operator=(hkRefPtr<hkaSkeleton> const &);
template BSTScrapSet<NiPointer<NiAVObject>>::Entry const & BSTScrapSet<NiPointer<NiAVObject>>::Entry::operator=(BSTScrapSet<NiPointer<NiAVObject>>::Entry const &);
template BSTScrapSet<hkRefPtr<hkaSkeleton>>::Entry const & BSTScrapSet<hkRefPtr<hkaSkeleton>>::Entry::operator=(BSTScrapSet<hkRefPtr<hkaSkeleton>>::Entry const &);
template BSTBTreePolicy<NiPointer<NiAVObject>, NiPointer<NiAVObject>, BSTScrapSet<NiPointer<NiAVObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum const & BSTBTreePolicy<NiPointer<NiAVObject>, NiPointer<NiAVObject>, BSTScrapSet<NiPointer<NiAVObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::operator=(BSTBTreePolicy<NiPointer<NiAVObject>, NiPointer<NiAVObject>, BSTScrapSet<NiPointer<NiAVObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum const &);
template BSTBTreePolicy<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, BSTScrapSet<hkRefPtr<hkaSkeleton>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum const & BSTBTreePolicy<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, BSTScrapSet<hkRefPtr<hkaSkeleton>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::operator=(BSTBTreePolicy<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, BSTScrapSet<hkRefPtr<hkaSkeleton>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum const &);
template void BSTBTreePolicy<NiPointer<NiAVObject>, NiPointer<NiAVObject>, BSTScrapSet<NiPointer<NiAVObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor::operator=(NiPointer<NiAVObject> const &);
template void BSTBTreePolicy<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, BSTScrapSet<hkRefPtr<hkaSkeleton>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor::operator=(hkRefPtr<hkaSkeleton> const &);
template BSClothUtils::BSTransformSet::DeformationBone & BSTArray<BSClothUtils::BSTransformSet::DeformationBone, BSTArrayHeapAllocator>::operator[](unsigned int);
#ifndef BETAVERSION
template hkRefPtr<hclNamedSetupMesh> & hkArrayBase<hkRefPtr<hclNamedSetupMesh>>::operator[](int);
#endif
#ifndef BETAVERSION
template struct EmitConversion<hkRefPtr<hclClothSetupObject>, hclClothSetupObject *>;
#endif
#ifndef BETAVERSION
template struct EmitConversion<hkRefPtr<hclNamedSetupMesh>, hclNamedSetupMesh *>;
#endif
#ifndef BETAVERSION
template hclClothSetupObject * hkRefPtr<hclClothSetupObject>::operator->() const;
#endif
#ifndef BETAVERSION
template hclNamedSetupMesh * hkRefPtr<hclNamedSetupMesh>::operator->() const;
#endif
#ifndef BETAVERSION
template hclNamedTransformSetSetupObject * hkRefPtr<hclNamedTransformSetSetupObject>::operator->() const;
#endif
template hkxVertexBuffer * hkRefPtr<hkxVertexBuffer>::operator->() const;
template BSContainer::ForEachResult BSTBTreePolicy<NiPointer<NiAVObject>, NiPointer<NiAVObject>, BSTScrapSet<NiPointer<NiAVObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor::operator()(NiPointer<NiAVObject> const &, NiPointer<NiAVObject> const &);
template BSContainer::ForEachResult BSTBTreePolicy<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, BSTScrapSet<hkRefPtr<hkaSkeleton>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor::operator()(hkRefPtr<hkaSkeleton> const &, hkRefPtr<hkaSkeleton> const &);
template bool BSTScrapSet<NiPointer<NiAVObject>>::AddElement(NiPointer<NiAVObject> const &);
template bool BSTScrapSet<hkRefPtr<hkaSkeleton>>::AddElementUnique(hkRefPtr<hkaSkeleton> const &);
template void BSTBTreePolicy<NiPointer<NiAVObject>, NiPointer<NiAVObject>, BSTScrapSet<NiPointer<NiAVObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::AdoptNodeEntry(BSTBTreePolicy<NiPointer<NiAVObject>, NiPointer<NiAVObject>, BSTScrapSet<NiPointer<NiAVObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int);
template void BSTBTreePolicy<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, BSTScrapSet<hkRefPtr<hkaSkeleton>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::AdoptNodeEntry(BSTBTreePolicy<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, BSTScrapSet<hkRefPtr<hkaSkeleton>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int);
template void BSTObjectArena<hkRefPtr<hclClothData>, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTObjectArena<hkRefPtr<hclClothData>, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
template void BSTBTreePolicy<NiPointer<NiAVObject>, NiPointer<NiAVObject>, BSTScrapSet<NiPointer<NiAVObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearImpl(bool);
template void BSTBTreePolicy<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, BSTScrapSet<hkRefPtr<hkaSkeleton>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearImpl(bool);
template void BSTBTreePolicy<NiPointer<NiAVObject>, NiPointer<NiAVObject>, BSTScrapSet<NiPointer<NiAVObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::DeleteNode(BSTBTreePolicy<NiPointer<NiAVObject>, NiPointer<NiAVObject>, BSTScrapSet<NiPointer<NiAVObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, bool);
template void BSTBTreePolicy<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, BSTScrapSet<hkRefPtr<hkaSkeleton>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::DeleteNode(BSTBTreePolicy<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, BSTScrapSet<hkRefPtr<hkaSkeleton>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, bool);
template unsigned int BSTScatterTableDefaultHashPolicy<hclSetupMesh const *>::Hash(hclSetupMesh const *const &) const;
#ifndef BETAVERSION
template void BSTBTreePolicy<NiPointer<NiAVObject>, NiPointer<NiAVObject>, BSTScrapSet<NiPointer<NiAVObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::MoveToNode(BSTBTreePolicy<NiPointer<NiAVObject>, NiPointer<NiAVObject>, BSTScrapSet<NiPointer<NiAVObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int, BSTBTreePolicy<NiPointer<NiAVObject>, NiPointer<NiAVObject>, BSTScrapSet<NiPointer<NiAVObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int, unsigned int);
#endif
#ifndef BETAVERSION
template void BSTBTreePolicy<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, BSTScrapSet<hkRefPtr<hkaSkeleton>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::MoveToNode(BSTBTreePolicy<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, BSTScrapSet<hkRefPtr<hkaSkeleton>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int, BSTBTreePolicy<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, BSTScrapSet<hkRefPtr<hkaSkeleton>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int, unsigned int);
#endif
template BSTBTreePolicy<NiPointer<NiAVObject>, NiPointer<NiAVObject>, BSTScrapSet<NiPointer<NiAVObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<NiPointer<NiAVObject>, NiPointer<NiAVObject>, BSTScrapSet<NiPointer<NiAVObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NewNode();
template BSTBTreePolicy<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, BSTScrapSet<hkRefPtr<hkaSkeleton>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, BSTScrapSet<hkRefPtr<hkaSkeleton>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NewNode();
template bool BSTObjectArena<hkRefPtr<hclClothData>, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template NiPointer<NiAVObject> const & BSTScrapSet<NiPointer<NiAVObject>>::Entry::QKey() const;
template BSTBTreePolicy<NiPointer<NiAVObject>, NiPointer<NiAVObject>, BSTScrapSet<NiPointer<NiAVObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<NiPointer<NiAVObject>, NiPointer<NiAVObject>, BSTScrapSet<NiPointer<NiAVObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::QLeftEntryNode(unsigned int) const;
template BSTBTreePolicy<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, BSTScrapSet<hkRefPtr<hkaSkeleton>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, BSTScrapSet<hkRefPtr<hkaSkeleton>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::QLeftEntryNode(unsigned int) const;
template BSTBTreePolicy<NiPointer<NiAVObject>, NiPointer<NiAVObject>, BSTScrapSet<NiPointer<NiAVObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<NiPointer<NiAVObject>, NiPointer<NiAVObject>, BSTScrapSet<NiPointer<NiAVObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::QRightEntryNode(unsigned int) const;
template BSTBTreePolicy<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, BSTScrapSet<hkRefPtr<hkaSkeleton>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, BSTScrapSet<hkRefPtr<hkaSkeleton>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::QRightEntryNode(unsigned int) const;
template unsigned int BSTHashMapBase<BSTHashMapTraits<NiPointer<NiAVObject>, NiPointer<NiAVObject>, BSTBTreePolicy<NiPointer<NiAVObject>, NiPointer<NiAVObject>, BSTScrapSet<NiPointer<NiAVObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::QSize() const;
template unsigned int BSTObjectArena<hkRefPtr<hclClothData>, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template unsigned int BSTScrapSet<NiPointer<NiAVObject>>::QSize() const;
template unsigned int BSTBTreePolicy<NiPointer<NiAVObject>, NiPointer<NiAVObject>, BSTScrapSet<NiPointer<NiAVObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::QSizeImpl() const;
template NiPointer<NiAVObject> const & BSTScrapSet<NiPointer<NiAVObject>>::Entry::QValue() const;
template void BSTObjectArena<hkRefPtr<hclClothData>, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void * BSTObjectArena<hkRefPtr<hclClothData>, BSTObjectArenaScrapAlloc, 32>::Reserve();
template void BSTScrapSet<NiPointer<NiAVObject>>::Entry::Set(NiPointer<NiAVObject> const &, NiPointer<NiAVObject> const &);
template void BSTScrapSet<hkRefPtr<hkaSkeleton>>::Entry::Set(hkRefPtr<hkaSkeleton> const &, hkRefPtr<hkaSkeleton> const &);
template bool BSTHashMapBase<BSTHashMapTraits<NiPointer<NiAVObject>, NiPointer<NiAVObject>, BSTBTreePolicy<NiPointer<NiAVObject>, NiPointer<NiAVObject>, BSTScrapSet<NiPointer<NiAVObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::SetAt(NiPointer<NiAVObject> const &, NiPointer<NiAVObject> const &);
template bool BSTHashMapBase<BSTHashMapTraits<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, BSTBTreePolicy<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, BSTScrapSet<hkRefPtr<hkaSkeleton>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::SetAtIfNotPresent(hkRefPtr<hkaSkeleton> const &, hkRefPtr<hkaSkeleton> const &);
template bool BSTBTreePolicy<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, BSTScrapSet<hkRefPtr<hkaSkeleton>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::SetAtIfNotPresentImpl(hkRefPtr<hkaSkeleton> const &, hkRefPtr<hkaSkeleton> const &);
template bool BSTBTreePolicy<NiPointer<NiAVObject>, NiPointer<NiAVObject>, BSTScrapSet<NiPointer<NiAVObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::SetAtImpl(NiPointer<NiAVObject> const &, NiPointer<NiAVObject> const &);
template void BSTBTreePolicy<NiPointer<NiAVObject>, NiPointer<NiAVObject>, BSTScrapSet<NiPointer<NiAVObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::SetFromAccum(unsigned int, BSTBTreePolicy<NiPointer<NiAVObject>, NiPointer<NiAVObject>, BSTScrapSet<NiPointer<NiAVObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum const &);
template void BSTBTreePolicy<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, BSTScrapSet<hkRefPtr<hkaSkeleton>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::SetFromAccum(unsigned int, BSTBTreePolicy<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, BSTScrapSet<hkRefPtr<hkaSkeleton>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum const &);
#ifndef BETAVERSION
template void BSTBTreePolicy<NiPointer<NiAVObject>, NiPointer<NiAVObject>, BSTScrapSet<NiPointer<NiAVObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::SetLeftEntryNode(unsigned int, BSTBTreePolicy<NiPointer<NiAVObject>, NiPointer<NiAVObject>, BSTScrapSet<NiPointer<NiAVObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *);
#endif
#ifndef BETAVERSION
template void BSTBTreePolicy<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, BSTScrapSet<hkRefPtr<hkaSkeleton>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::SetLeftEntryNode(unsigned int, BSTBTreePolicy<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, BSTScrapSet<hkRefPtr<hkaSkeleton>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *);
#endif
#ifndef BETAVERSION
template void BSTBTreePolicy<NiPointer<NiAVObject>, NiPointer<NiAVObject>, BSTScrapSet<NiPointer<NiAVObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::SetRightEntryNode(unsigned int, BSTBTreePolicy<NiPointer<NiAVObject>, NiPointer<NiAVObject>, BSTScrapSet<NiPointer<NiAVObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *);
#endif
#ifndef BETAVERSION
template void BSTBTreePolicy<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, BSTScrapSet<hkRefPtr<hkaSkeleton>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::SetRightEntryNode(unsigned int, BSTBTreePolicy<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, BSTScrapSet<hkRefPtr<hkaSkeleton>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *);
#endif
template void BSTScrapSet<NiPointer<NiAVObject>>::Entry::SetValue(NiPointer<NiAVObject> const &);
template void BSTScrapSet<hkRefPtr<hkaSkeleton>>::Entry::SetValue(hkRefPtr<hkaSkeleton> const &);
#ifndef BETAVERSION
template void BSTBTreePolicy<NiPointer<NiAVObject>, NiPointer<NiAVObject>, BSTScrapSet<NiPointer<NiAVObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ShiftRight(BSTBTreePolicy<NiPointer<NiAVObject>, NiPointer<NiAVObject>, BSTScrapSet<NiPointer<NiAVObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int, unsigned int);
#endif
#ifndef BETAVERSION
template void BSTBTreePolicy<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, BSTScrapSet<hkRefPtr<hkaSkeleton>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ShiftRight(BSTBTreePolicy<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, BSTScrapSet<hkRefPtr<hkaSkeleton>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int, unsigned int);
#endif
#ifndef BETAVERSION
template hclOperatorSetupObject const *const * hkArrayBase<hclOperatorSetupObject const *>::begin() const;
#endif
template hclSimClothData const ** hkArrayBase<hclSimClothData const *>::begin();
#ifndef BETAVERSION
template hkRefPtr<hclClothSetupObject> * hkArrayBase<hkRefPtr<hclClothSetupObject>>::begin();
#endif
#ifndef BETAVERSION
template hkRefPtr<hclNamedSetupMesh> * hkArrayBase<hkRefPtr<hclNamedSetupMesh>>::begin();
#endif
#ifndef BETAVERSION
template hkRefPtr<hclNamedTransformSetSetupObject> * hkArrayBase<hkRefPtr<hclNamedTransformSetSetupObject>>::begin();
#endif
#ifndef BETAVERSION
template hclOperatorSetupObject const *const * hkArrayBase<hclOperatorSetupObject const *>::end() const;
#endif
template hclSimClothData const ** hkArrayBase<hclSimClothData const *>::end();
#ifndef BETAVERSION
template hkRefPtr<hclClothSetupObject> * hkArrayBase<hkRefPtr<hclClothSetupObject>>::end();
#endif
#ifndef BETAVERSION
template hkRefPtr<hclNamedSetupMesh> * hkArrayBase<hkRefPtr<hclNamedSetupMesh>>::end();
#endif
#ifndef BETAVERSION
template hkRefPtr<hclNamedTransformSetSetupObject> * hkArrayBase<hkRefPtr<hclNamedTransformSetSetupObject>>::end();
#endif
#ifndef BETAVERSION
template int hkArrayBase<hkRefPtr<hclNamedSetupMesh>>::getSize() const;
#endif
#ifndef BETAVERSION
template hclClothSetupObject * hkRefPtr<hclClothSetupObject>::val() const;
#endif
#ifndef BETAVERSION
template hclNamedSetupMesh * hkRefPtr<hclNamedSetupMesh>::val() const;
#endif
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) hclTransformSetUsage::TransformTracker(); }
#ifdef BETAVERSION
void EmitCall2(hclSetupMeshSection::Triangle *p) { p->hclSetupMeshSection::Triangle::~Triangle(); }
#endif
#pragma inline_depth()
