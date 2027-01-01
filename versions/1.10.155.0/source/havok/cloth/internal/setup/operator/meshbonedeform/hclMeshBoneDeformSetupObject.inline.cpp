// The inline functions and templates of headers that the original's compiler wrote out for hclMeshBoneDeformSetupObject.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclMeshBoneDeformOperator;
class __declspec(dllexport) hclSimpleMeshBoneDeformOperator;

#include <xmmintrin.h>
#include "havok/cloth/cloth/operator/meshbonedeform/hclmeshbonedeformoperator.h"
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/cloth/cloth/operator/meshbonedeform/hclsimplemeshbonedeformoperator.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
float (*phkMath_fabs)(const float) = &hkMath::fabs;
template void hkArrayUtil::construct<hclMeshBoneDeformOperator::TriangleBonePair>(hclMeshBoneDeformOperator::TriangleBonePair *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkArray<hclMeshBoneDeformOperator::TriangleBonePair, hkContainerTempAllocator>>(hkArray<hclMeshBoneDeformOperator::TriangleBonePair, hkContainerTempAllocator> *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hclMeshBoneDeformOperator::TriangleBonePair>(hclMeshBoneDeformOperator::TriangleBonePair *, int, hclMeshBoneDeformOperator::TriangleBonePair const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hclSimpleMeshBoneDeformOperator::TriangleBonePair>(hclSimpleMeshBoneDeformOperator::TriangleBonePair *, int, hclSimpleMeshBoneDeformOperator::TriangleBonePair const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkArray<hclMeshBoneDeformOperator::TriangleBonePair, hkContainerTempAllocator>>(hkArray<hclMeshBoneDeformOperator::TriangleBonePair, hkContainerTempAllocator> *, int, hkTrait::TraitBool<0>);
template hclMeshBoneDeformOperator::TriangleBonePair const * hkAddByteOffsetConst<hclMeshBoneDeformOperator::TriangleBonePair>(hclMeshBoneDeformOperator::TriangleBonePair const *, __int64);
template hclSimpleMeshBoneDeformOperator::TriangleBonePair const * hkAddByteOffsetConst<hclSimpleMeshBoneDeformOperator::TriangleBonePair>(hclSimpleMeshBoneDeformOperator::TriangleBonePair const *, __int64);
template void hkAlgorithm::quickSort<hclMeshBoneDeformOperator::TriangleBonePair, bool (*)(hclMeshBoneDeformOperator::TriangleBonePair const &, hclMeshBoneDeformOperator::TriangleBonePair const &)>(hclMeshBoneDeformOperator::TriangleBonePair *, int, bool (*)(hclMeshBoneDeformOperator::TriangleBonePair const &, hclMeshBoneDeformOperator::TriangleBonePair const &));
template void hkAlgorithm::quickSortRecursive<hclMeshBoneDeformOperator::TriangleBonePair, bool (*)(hclMeshBoneDeformOperator::TriangleBonePair const &, hclMeshBoneDeformOperator::TriangleBonePair const &)>(hclMeshBoneDeformOperator::TriangleBonePair *, int, int, bool (*)(hclMeshBoneDeformOperator::TriangleBonePair const &, hclMeshBoneDeformOperator::TriangleBonePair const &));
template hkArray<hclMeshBoneDeformOperator::TriangleBonePair, hkContainerTempAllocator>::hkArray();
template hkArray<hkArray<hclMeshBoneDeformOperator::TriangleBonePair, hkContainerTempAllocator>, hkContainerTempAllocator>::hkArray();
template hkArray<hkMatrix4f, hkContainerTempAllocator>::hkArray();
template hkArray<bool, hkContainerTempAllocator>::hkArray();
template hkArrayBase<hkArray<hclMeshBoneDeformOperator::TriangleBonePair, hkContainerTempAllocator>>::hkArrayBase();



template hkArray<hclMeshBoneDeformOperator::TriangleBonePair, hkContainerTempAllocator>::~hkArray();
template hkArray<hkArray<hclMeshBoneDeformOperator::TriangleBonePair, hkContainerTempAllocator>, hkContainerTempAllocator>::~hkArray();
template hkArray<hkMatrix4f, hkContainerTempAllocator>::~hkArray();
template hkArray<bool, hkContainerTempAllocator>::~hkArray();
template hkArrayBase<hkArray<hclMeshBoneDeformOperator::TriangleBonePair, hkContainerTempAllocator>>::~hkArrayBase();
template void hkArrayBase<hclMeshBoneDeformOperator::TriangleBonePair>::operator delete(void *, unsigned __int64);
template hclMeshBoneDeformOperator::TriangleBonePair & hkArrayBase<hclMeshBoneDeformOperator::TriangleBonePair>::operator[](int);
template hkArray<hclMeshBoneDeformOperator::TriangleBonePair, hkContainerTempAllocator> & hkArrayBase<hkArray<hclMeshBoneDeformOperator::TriangleBonePair, hkContainerTempAllocator>>::operator[](int);


template void hkArrayBase<hkArray<hclMeshBoneDeformOperator::TriangleBonePair, hkContainerTempAllocator>>::_clearAndDeallocate(hkMemoryAllocator &);
template hkArray<hclMeshBoneDeformOperator::TriangleBonePair, hkContainerTempAllocator> & hkArrayBase<hkArray<hclMeshBoneDeformOperator::TriangleBonePair, hkContainerTempAllocator>>::_expandOne(hkMemoryAllocator &);

template void hkArrayBase<hclMeshBoneDeformOperator::TriangleBonePair>::_pushBack(hkMemoryAllocator &, hclMeshBoneDeformOperator::TriangleBonePair const &);
template void hkArrayBase<hclSimpleMeshBoneDeformOperator::TriangleBonePair>::_pushBack(hkMemoryAllocator &, hclSimpleMeshBoneDeformOperator::TriangleBonePair const &);
template hkResult hkArrayBase<hclMeshBoneDeformOperator::TriangleBonePair>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkArray<hclMeshBoneDeformOperator::TriangleBonePair, hkContainerTempAllocator>>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hclMeshBoneDeformOperator::TriangleBonePair>::_setSize(hkMemoryAllocator &, int);
template hclMeshBoneDeformOperator::TriangleBonePair * hkArrayBase<hclMeshBoneDeformOperator::TriangleBonePair>::begin();
template void hkArrayBase<hkArray<hclMeshBoneDeformOperator::TriangleBonePair, hkContainerTempAllocator>>::clear();
template void hkArray<hclMeshBoneDeformOperator::TriangleBonePair, hkContainerTempAllocator>::clearAndDeallocate();
template void hkArray<hkArray<hclMeshBoneDeformOperator::TriangleBonePair, hkContainerTempAllocator>, hkContainerTempAllocator>::clearAndDeallocate();
template void hkArray<hkMatrix4f, hkContainerTempAllocator>::clearAndDeallocate();
template void hkArray<bool, hkContainerTempAllocator>::clearAndDeallocate();
template hkArray<hclMeshBoneDeformOperator::TriangleBonePair, hkContainerTempAllocator> & hkArray<hkArray<hclMeshBoneDeformOperator::TriangleBonePair, hkContainerTempAllocator>, hkContainerTempAllocator>::expandOne();
template int hkArrayBase<hkArray<hclMeshBoneDeformOperator::TriangleBonePair, hkContainerTempAllocator>>::getCapacity() const;
template int hkArrayBase<hclMeshBoneDeformOperator::TriangleBonePair>::getSize() const;
template void hkArray<hclMeshBoneDeformOperator::TriangleBonePair, hkContainerTempAllocator>::optimizeCapacity(int, unsigned int);
template void hkArrayBase<hclMeshBoneDeformOperator::TriangleBonePair>::popBack(int);
template void hkArray<hclMeshBoneDeformOperator::TriangleBonePair, hkContainerHeapAllocator>::pushBack(hclMeshBoneDeformOperator::TriangleBonePair const &);
template void hkArray<hclMeshBoneDeformOperator::TriangleBonePair, hkContainerTempAllocator>::pushBack(hclMeshBoneDeformOperator::TriangleBonePair const &);
template void hkArray<hclSimpleMeshBoneDeformOperator::TriangleBonePair, hkContainerHeapAllocator>::pushBack(hclSimpleMeshBoneDeformOperator::TriangleBonePair const &);
template void hkArray<hkMatrix4f, hkContainerTempAllocator>::pushBack(hkMatrix4f const &);
template hkResult hkArray<hclMeshBoneDeformOperator::TriangleBonePair, hkContainerTempAllocator>::reserve(int);
template hkResult hkArray<hkArray<hclMeshBoneDeformOperator::TriangleBonePair, hkContainerTempAllocator>, hkContainerTempAllocator>::reserve(int);
template hkResult hkArray<hkMatrix4f, hkContainerTempAllocator>::reserve(int);

template void hkArray<hclMeshBoneDeformOperator::TriangleBonePair, hkContainerTempAllocator>::setSize(int);


