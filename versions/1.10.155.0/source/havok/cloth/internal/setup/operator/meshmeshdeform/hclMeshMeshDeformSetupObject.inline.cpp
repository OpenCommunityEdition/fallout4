// The inline functions and templates of headers that the original's compiler wrote out for hclMeshMeshDeformSetupObject.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclDeformerSetupInput;
class __declspec(dllexport) hclBoneSpaceMeshMeshDeformPNOperator;
class __declspec(dllexport) hclBoneSpaceMeshMeshDeformPNTBOperator;
class __declspec(dllexport) hclBoneSpaceMeshMeshDeformPNTOperator;
class __declspec(dllexport) hclBoneSpaceMeshMeshDeformPOperator;
class __declspec(dllexport) hclMeshMeshDeformOperator;
class __declspec(dllexport) hclObjectSpaceMeshMeshDeformPNOperator;
class __declspec(dllexport) hclObjectSpaceMeshMeshDeformPNTBOperator;
class __declspec(dllexport) hclObjectSpaceMeshMeshDeformPNTOperator;
class __declspec(dllexport) hclObjectSpaceMeshMeshDeformPOperator;

#include <xmmintrin.h>
#include "havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclbonespacemeshmeshdeformoperator.h"
#include "havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclbonespacemeshmeshdeformpnoperator.h"
#include "havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclbonespacemeshmeshdeformpntboperator.h"
#include "havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclbonespacemeshmeshdeformpntoperator.h"
#include "havok/cloth/cloth/operator/bonespacemeshmeshdeform/hclbonespacemeshmeshdeformpoperator.h"
#include "havok/cloth/cloth/operator/deformer/bonespacedeformer/hclbonespacedeformer.h"
#include "havok/cloth/cloth/operator/deformer/objectspacedeformer/hclobjectspacedeformer.h"
#include "havok/cloth/cloth/operator/meshmeshdeform/hclmeshmeshdeformoperator.h"
#include "havok/cloth/cloth/operator/objectspacemeshmeshdeform/hclobjectspacemeshmeshdeformoperator.h"
#include "havok/cloth/cloth/operator/objectspacemeshmeshdeform/hclobjectspacemeshmeshdeformpnoperator.h"
#include "havok/cloth/cloth/operator/objectspacemeshmeshdeform/hclobjectspacemeshmeshdeformpntboperator.h"
#include "havok/cloth/cloth/operator/objectspacemeshmeshdeform/hclobjectspacemeshmeshdeformpntoperator.h"
#include "havok/cloth/cloth/operator/objectspacemeshmeshdeform/hclobjectspacemeshmeshdeformpoperator.h"
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
template hclMeshMeshDeformOperator::TriangleVertexPair * hkMemoryAllocator::_bufAlloc<hclMeshMeshDeformOperator::TriangleVertexPair>(int &);
template void hkMemoryAllocator::_bufFree<hkMatrix4f>(void *, int);

template void hkArrayUtil::construct<hclBoneSpaceDeformer::LocalBlockP>(hclBoneSpaceDeformer::LocalBlockP *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hclObjectSpaceDeformer::LocalBlockP>(hclObjectSpaceDeformer::LocalBlockP *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hclBoneSpaceDeformer::LocalBlockPN>(hclBoneSpaceDeformer::LocalBlockPN *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hclObjectSpaceDeformer::LocalBlockPN>(hclObjectSpaceDeformer::LocalBlockPN *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hclBoneSpaceDeformer::LocalBlockPNT>(hclBoneSpaceDeformer::LocalBlockPNT *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hclObjectSpaceDeformer::LocalBlockPNT>(hclObjectSpaceDeformer::LocalBlockPNT *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hclBoneSpaceDeformer::LocalBlockUnpackedP>(hclBoneSpaceDeformer::LocalBlockUnpackedP *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hclObjectSpaceDeformer::LocalBlockUnpackedP>(hclObjectSpaceDeformer::LocalBlockUnpackedP *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hclBoneSpaceDeformer::LocalBlockUnpackedPN>(hclBoneSpaceDeformer::LocalBlockUnpackedPN *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hclObjectSpaceDeformer::LocalBlockUnpackedPN>(hclObjectSpaceDeformer::LocalBlockUnpackedPN *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hclBoneSpaceDeformer::LocalBlockUnpackedPNT>(hclBoneSpaceDeformer::LocalBlockUnpackedPNT *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hclObjectSpaceDeformer::LocalBlockUnpackedPNT>(hclObjectSpaceDeformer::LocalBlockUnpackedPNT *, int, hkTrait::TraitBool<0>);

template void hkArrayUtil::construct<hclMeshMeshDeformOperator::TriangleVertexPair>(hclMeshMeshDeformOperator::TriangleVertexPair *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkArray<hclMeshMeshDeformOperator::TriangleVertexPair, hkContainerTempAllocator>>(hkArray<hclMeshMeshDeformOperator::TriangleVertexPair, hkContainerTempAllocator> *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithArray<hclBoneSpaceDeformer::LocalBlockPNTB>(hclBoneSpaceDeformer::LocalBlockPNTB *, int, hclBoneSpaceDeformer::LocalBlockPNTB const *, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithArray<hclObjectSpaceDeformer::LocalBlockPNTB>(hclObjectSpaceDeformer::LocalBlockPNTB *, int, hclObjectSpaceDeformer::LocalBlockPNTB const *, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithArray<hclBoneSpaceDeformer::LocalBlockUnpackedPNTB>(hclBoneSpaceDeformer::LocalBlockUnpackedPNTB *, int, hclBoneSpaceDeformer::LocalBlockUnpackedPNTB const *, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithArray<hclObjectSpaceDeformer::LocalBlockUnpackedPNTB>(hclObjectSpaceDeformer::LocalBlockUnpackedPNTB *, int, hclObjectSpaceDeformer::LocalBlockUnpackedPNTB const *, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithArray<hclMeshMeshDeformOperator::TriangleVertexPair>(hclMeshMeshDeformOperator::TriangleVertexPair *, int, hclMeshMeshDeformOperator::TriangleVertexPair const *, hkTrait::TraitBool<0>);









template hclMeshMeshDeformOperator::TriangleVertexPair const * hkAddByteOffsetConst<hclMeshMeshDeformOperator::TriangleVertexPair>(hclMeshMeshDeformOperator::TriangleVertexPair const *, __int64);









template hkArray<hclMeshMeshDeformOperator::TriangleVertexPair, hkContainerTempAllocator>::hkArray(hkArray<hclMeshMeshDeformOperator::TriangleVertexPair, hkContainerTempAllocator> const &);
template hkArray<hclMeshMeshDeformOperator::TriangleVertexPair, hkContainerTempAllocator>::hkArray();
template hkArray<hkArray<hclMeshMeshDeformOperator::TriangleVertexPair, hkContainerTempAllocator>, hkContainerTempAllocator>::hkArray();
template hkArray<hkBool, hkContainerTempAllocator>::hkArray();



template hkArrayBase<hkArray<hclMeshMeshDeformOperator::TriangleVertexPair, hkContainerTempAllocator>>::hkArrayBase();
template hkEnum<hclMeshMeshDeformOperator::ScaleNormalBehaviour, unsigned int>::hkEnum(hclMeshMeshDeformOperator::ScaleNormalBehaviour);



template hkArray<hclMeshMeshDeformOperator::TriangleVertexPair, hkContainerTempAllocator>::~hkArray();
template hkArray<hkArray<hclMeshMeshDeformOperator::TriangleVertexPair, hkContainerTempAllocator>, hkContainerTempAllocator>::~hkArray();
template hkArray<hkBool, hkContainerTempAllocator>::~hkArray();



template hkArrayBase<hkArray<hclMeshMeshDeformOperator::TriangleVertexPair, hkContainerTempAllocator>>::~hkArrayBase();
template void hkArrayBase<hclMeshMeshDeformOperator::TriangleVertexPair>::operator delete(void *, unsigned __int64);
template hkArray<unsigned short, hkContainerHeapAllocator> & hkArray<unsigned short, hkContainerHeapAllocator>::operator=(hkArrayBase<unsigned short> const &);
template hkArray<hclBoneSpaceDeformer::LocalBlockPNTB, hkContainerHeapAllocator> & hkArray<hclBoneSpaceDeformer::LocalBlockPNTB, hkContainerHeapAllocator>::operator=(hkArray<hclBoneSpaceDeformer::LocalBlockPNTB, hkContainerHeapAllocator> const &);
template hkArray<hclObjectSpaceDeformer::LocalBlockPNTB, hkContainerHeapAllocator> & hkArray<hclObjectSpaceDeformer::LocalBlockPNTB, hkContainerHeapAllocator>::operator=(hkArray<hclObjectSpaceDeformer::LocalBlockPNTB, hkContainerHeapAllocator> const &);
template hkArray<hclBoneSpaceDeformer::LocalBlockUnpackedPNTB, hkContainerHeapAllocator> & hkArray<hclBoneSpaceDeformer::LocalBlockUnpackedPNTB, hkContainerHeapAllocator>::operator=(hkArray<hclBoneSpaceDeformer::LocalBlockUnpackedPNTB, hkContainerHeapAllocator> const &);
template hkArray<hclObjectSpaceDeformer::LocalBlockUnpackedPNTB, hkContainerHeapAllocator> & hkArray<hclObjectSpaceDeformer::LocalBlockUnpackedPNTB, hkContainerHeapAllocator>::operator=(hkArray<hclObjectSpaceDeformer::LocalBlockUnpackedPNTB, hkContainerHeapAllocator> const &);
template hkArray<hclMeshMeshDeformOperator::TriangleVertexPair, hkContainerTempAllocator> & hkArray<hclMeshMeshDeformOperator::TriangleVertexPair, hkContainerTempAllocator>::operator=(hkArray<hclMeshMeshDeformOperator::TriangleVertexPair, hkContainerTempAllocator> const &);
template hkArray<hkMatrix4f, hkContainerHeapAllocator> & hkArray<hkMatrix4f, hkContainerHeapAllocator>::operator=(hkArrayBase<hkMatrix4f> const &);
template void hkEnum<hclBoneSpaceMeshMeshDeformOperator::ScaleNormalBehaviour, unsigned int>::operator=(hclBoneSpaceMeshMeshDeformOperator::ScaleNormalBehaviour);
template void hkEnum<hclObjectSpaceMeshMeshDeformOperator::ScaleNormalBehaviour, unsigned int>::operator=(hclObjectSpaceMeshMeshDeformOperator::ScaleNormalBehaviour);


template hclBoneSpaceDeformer::LocalBlockP & hkArrayBase<hclBoneSpaceDeformer::LocalBlockP>::operator[](int);
template hclObjectSpaceDeformer::LocalBlockP & hkArrayBase<hclObjectSpaceDeformer::LocalBlockP>::operator[](int);
template hclBoneSpaceDeformer::LocalBlockPN & hkArrayBase<hclBoneSpaceDeformer::LocalBlockPN>::operator[](int);
template hclObjectSpaceDeformer::LocalBlockPN & hkArrayBase<hclObjectSpaceDeformer::LocalBlockPN>::operator[](int);
template hclBoneSpaceDeformer::LocalBlockPNT & hkArrayBase<hclBoneSpaceDeformer::LocalBlockPNT>::operator[](int);
template hclObjectSpaceDeformer::LocalBlockPNT & hkArrayBase<hclObjectSpaceDeformer::LocalBlockPNT>::operator[](int);
template hclBoneSpaceDeformer::LocalBlockPNTB & hkArrayBase<hclBoneSpaceDeformer::LocalBlockPNTB>::operator[](int);
template hclObjectSpaceDeformer::LocalBlockPNTB & hkArrayBase<hclObjectSpaceDeformer::LocalBlockPNTB>::operator[](int);
template hclBoneSpaceDeformer::LocalBlockUnpackedP & hkArrayBase<hclBoneSpaceDeformer::LocalBlockUnpackedP>::operator[](int);
template hclObjectSpaceDeformer::LocalBlockUnpackedP & hkArrayBase<hclObjectSpaceDeformer::LocalBlockUnpackedP>::operator[](int);
template hclBoneSpaceDeformer::LocalBlockUnpackedPN & hkArrayBase<hclBoneSpaceDeformer::LocalBlockUnpackedPN>::operator[](int);
template hclObjectSpaceDeformer::LocalBlockUnpackedPN & hkArrayBase<hclObjectSpaceDeformer::LocalBlockUnpackedPN>::operator[](int);
template hclBoneSpaceDeformer::LocalBlockUnpackedPNT & hkArrayBase<hclBoneSpaceDeformer::LocalBlockUnpackedPNT>::operator[](int);
template hclObjectSpaceDeformer::LocalBlockUnpackedPNT & hkArrayBase<hclObjectSpaceDeformer::LocalBlockUnpackedPNT>::operator[](int);
template hclBoneSpaceDeformer::LocalBlockUnpackedPNTB & hkArrayBase<hclBoneSpaceDeformer::LocalBlockUnpackedPNTB>::operator[](int);
template hclObjectSpaceDeformer::LocalBlockUnpackedPNTB & hkArrayBase<hclObjectSpaceDeformer::LocalBlockUnpackedPNTB>::operator[](int);

template hclMeshMeshDeformOperator::TriangleVertexPair & hkArrayBase<hclMeshMeshDeformOperator::TriangleVertexPair>::operator[](int);
template hclMeshMeshDeformOperator::TriangleVertexPair const & hkArrayBase<hclMeshMeshDeformOperator::TriangleVertexPair>::operator[](int) const;
template hkArray<hclMeshMeshDeformOperator::TriangleVertexPair, hkContainerTempAllocator> & hkArrayBase<hkArray<hclMeshMeshDeformOperator::TriangleVertexPair, hkContainerTempAllocator>>::operator[](int);
template hkArray<hclMeshMeshDeformOperator::TriangleVertexPair, hkContainerTempAllocator> const & hkArrayBase<hkArray<hclMeshMeshDeformOperator::TriangleVertexPair, hkContainerTempAllocator>>::operator[](int) const;



template void hkArrayBase<hkArray<hclMeshMeshDeformOperator::TriangleVertexPair, hkContainerTempAllocator>>::_clearAndDeallocate(hkMemoryAllocator &);


template hkArray<hclMeshMeshDeformOperator::TriangleVertexPair, hkContainerTempAllocator> & hkArrayBase<hkArray<hclMeshMeshDeformOperator::TriangleVertexPair, hkContainerTempAllocator>>::_expandOne(hkMemoryAllocator &);



template void hkArrayBase<hclMeshMeshDeformOperator::TriangleVertexPair>::_pushBack(hkMemoryAllocator &, hclMeshMeshDeformOperator::TriangleVertexPair const &);
template hkResult hkArrayBase<hclBoneSpaceDeformer::LocalBlockP>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hclObjectSpaceDeformer::LocalBlockP>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hclBoneSpaceDeformer::LocalBlockPN>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hclObjectSpaceDeformer::LocalBlockPN>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hclBoneSpaceDeformer::LocalBlockPNT>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hclObjectSpaceDeformer::LocalBlockPNT>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hclBoneSpaceDeformer::LocalBlockPNTB>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hclObjectSpaceDeformer::LocalBlockPNTB>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hclBoneSpaceDeformer::LocalBlockUnpackedP>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hclObjectSpaceDeformer::LocalBlockUnpackedP>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hclBoneSpaceDeformer::LocalBlockUnpackedPN>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hclObjectSpaceDeformer::LocalBlockUnpackedPN>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hclBoneSpaceDeformer::LocalBlockUnpackedPNT>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hclObjectSpaceDeformer::LocalBlockUnpackedPNT>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hclBoneSpaceDeformer::LocalBlockUnpackedPNTB>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hclObjectSpaceDeformer::LocalBlockUnpackedPNTB>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hclMeshMeshDeformOperator::TriangleVertexPair>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkArray<hclMeshMeshDeformOperator::TriangleVertexPair, hkContainerTempAllocator>>::_reserve(hkMemoryAllocator &, int);

template void hkArrayBase<hclBoneSpaceDeformer::LocalBlockP>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hclObjectSpaceDeformer::LocalBlockP>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hclBoneSpaceDeformer::LocalBlockPN>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hclObjectSpaceDeformer::LocalBlockPN>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hclBoneSpaceDeformer::LocalBlockPNT>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hclObjectSpaceDeformer::LocalBlockPNT>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hclBoneSpaceDeformer::LocalBlockUnpackedP>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hclObjectSpaceDeformer::LocalBlockUnpackedP>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hclBoneSpaceDeformer::LocalBlockUnpackedPN>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hclObjectSpaceDeformer::LocalBlockUnpackedPN>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hclBoneSpaceDeformer::LocalBlockUnpackedPNT>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hclObjectSpaceDeformer::LocalBlockUnpackedPNT>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hclMeshMeshDeformOperator::TriangleVertexPair>::_setSize(hkMemoryAllocator &, int);


template hclMeshMeshDeformOperator::TriangleVertexPair * hkArrayBase<hclMeshMeshDeformOperator::TriangleVertexPair>::begin();




template void hkArrayBase<hkArray<hclMeshMeshDeformOperator::TriangleVertexPair, hkContainerTempAllocator>>::clear();



template void hkArray<hclMeshMeshDeformOperator::TriangleVertexPair, hkContainerTempAllocator>::clearAndDeallocate();
template void hkArray<hkArray<hclMeshMeshDeformOperator::TriangleVertexPair, hkContainerTempAllocator>, hkContainerTempAllocator>::clearAndDeallocate();
template void hkArray<hkBool, hkContainerTempAllocator>::clearAndDeallocate();
template void hkArrayBase<hclBoneSpaceDeformer::LocalBlockPNTB>::copy(hclBoneSpaceDeformer::LocalBlockPNTB *, hclBoneSpaceDeformer::LocalBlockPNTB const *, int);
template void hkArrayBase<hclObjectSpaceDeformer::LocalBlockPNTB>::copy(hclObjectSpaceDeformer::LocalBlockPNTB *, hclObjectSpaceDeformer::LocalBlockPNTB const *, int);
template void hkArrayBase<hclBoneSpaceDeformer::LocalBlockUnpackedPNTB>::copy(hclBoneSpaceDeformer::LocalBlockUnpackedPNTB *, hclBoneSpaceDeformer::LocalBlockUnpackedPNTB const *, int);
template void hkArrayBase<hclObjectSpaceDeformer::LocalBlockUnpackedPNTB>::copy(hclObjectSpaceDeformer::LocalBlockUnpackedPNTB *, hclObjectSpaceDeformer::LocalBlockUnpackedPNTB const *, int);
template void hkArrayBase<hclMeshMeshDeformOperator::TriangleVertexPair>::copy(hclMeshMeshDeformOperator::TriangleVertexPair *, hclMeshMeshDeformOperator::TriangleVertexPair const *, int);
template void hkArrayBase<hkArray<hclMeshMeshDeformOperator::TriangleVertexPair, hkContainerTempAllocator>>::copy(hkArray<hclMeshMeshDeformOperator::TriangleVertexPair, hkContainerTempAllocator> *, hkArray<hclMeshMeshDeformOperator::TriangleVertexPair, hkContainerTempAllocator> const *, int);
template void hkArrayBase<hkMatrix4f>::copy(hkMatrix4f *, hkMatrix4f const *, int);
template hkArrayBase<hclBoneSpaceDeformer::LocalBlockPNTB> & hkArrayBase<hclBoneSpaceDeformer::LocalBlockPNTB>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hclBoneSpaceDeformer::LocalBlockPNTB> const &, hkTrait::TraitBool<0>);
template hkArrayBase<hclObjectSpaceDeformer::LocalBlockPNTB> & hkArrayBase<hclObjectSpaceDeformer::LocalBlockPNTB>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hclObjectSpaceDeformer::LocalBlockPNTB> const &, hkTrait::TraitBool<0>);
template hkArrayBase<hclBoneSpaceDeformer::LocalBlockUnpackedPNTB> & hkArrayBase<hclBoneSpaceDeformer::LocalBlockUnpackedPNTB>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hclBoneSpaceDeformer::LocalBlockUnpackedPNTB> const &, hkTrait::TraitBool<0>);
template hkArrayBase<hclObjectSpaceDeformer::LocalBlockUnpackedPNTB> & hkArrayBase<hclObjectSpaceDeformer::LocalBlockUnpackedPNTB>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hclObjectSpaceDeformer::LocalBlockUnpackedPNTB> const &, hkTrait::TraitBool<0>);
template hkArrayBase<hclMeshMeshDeformOperator::TriangleVertexPair> & hkArrayBase<hclMeshMeshDeformOperator::TriangleVertexPair>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hclMeshMeshDeformOperator::TriangleVertexPair> const &, hkTrait::TraitBool<0>);
template hkArrayBase<hkMatrix4f> & hkArrayBase<hkMatrix4f>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hkMatrix4f> const &, hkTrait::TraitBool<1>);


template hkArray<hclMeshMeshDeformOperator::TriangleVertexPair, hkContainerTempAllocator> & hkArray<hkArray<hclMeshMeshDeformOperator::TriangleVertexPair, hkContainerTempAllocator>, hkContainerTempAllocator>::expandOne();




template int hkArrayBase<hkArray<hclMeshMeshDeformOperator::TriangleVertexPair, hkContainerTempAllocator>>::getCapacity() const;


template int hkArrayBase<hclBoneSpaceDeformer::LocalBlockUnpackedPNTB>::getSize() const;
template int hkArrayBase<hclObjectSpaceDeformer::LocalBlockUnpackedPNTB>::getSize() const;
template int hkArrayBase<hclMeshMeshDeformOperator::TriangleVertexPair>::getSize() const;
template int hkArrayBase<hkArray<hclMeshMeshDeformOperator::TriangleVertexPair, hkContainerTempAllocator>>::getSize() const;
template hkBool hkArrayBase<int>::isEmpty() const;
template void hkArray<hclMeshMeshDeformOperator::TriangleVertexPair, hkContainerTempAllocator>::optimizeCapacity(int, unsigned int);
template void hkArrayBase<hclMeshMeshDeformOperator::TriangleVertexPair>::popBack(int);


template void hkArray<hclMeshMeshDeformOperator::TriangleVertexPair, hkContainerHeapAllocator>::pushBack(hclMeshMeshDeformOperator::TriangleVertexPair const &);
template void hkArray<hclMeshMeshDeformOperator::TriangleVertexPair, hkContainerTempAllocator>::pushBack(hclMeshMeshDeformOperator::TriangleVertexPair const &);

template hkResult hkArray<hclMeshMeshDeformOperator::TriangleVertexPair, hkContainerTempAllocator>::reserve(int);
template hkResult hkArray<hkArray<hclMeshMeshDeformOperator::TriangleVertexPair, hkContainerTempAllocator>, hkContainerTempAllocator>::reserve(int);

template void hkArray<hclBoneSpaceDeformer::LocalBlockP, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hclObjectSpaceDeformer::LocalBlockP, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hclBoneSpaceDeformer::LocalBlockPN, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hclObjectSpaceDeformer::LocalBlockPN, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hclBoneSpaceDeformer::LocalBlockPNT, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hclObjectSpaceDeformer::LocalBlockPNT, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hclBoneSpaceDeformer::LocalBlockUnpackedP, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hclObjectSpaceDeformer::LocalBlockUnpackedP, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hclBoneSpaceDeformer::LocalBlockUnpackedPN, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hclObjectSpaceDeformer::LocalBlockUnpackedPN, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hclBoneSpaceDeformer::LocalBlockUnpackedPNT, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hclObjectSpaceDeformer::LocalBlockUnpackedPNT, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hclMeshMeshDeformOperator::TriangleVertexPair, hkContainerTempAllocator>::setSize(int);
template void hkArray<hkBool, hkContainerTempAllocator>::setSize(int, hkBool const &);
