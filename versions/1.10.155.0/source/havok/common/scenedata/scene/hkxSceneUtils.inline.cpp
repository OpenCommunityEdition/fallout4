// The inline functions and templates of headers that the original's compiler wrote out for hkxSceneUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkQuaternionf;

#include <xmmintrin.h>
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/scenedata/attributes/hkxattribute.h"
#include "havok/source/common/scenedata/attributes/hkxattributegroup.h"
#include "havok/source/common/scenedata/material/hkxmaterial.h"
#include "havok/source/common/scenedata/mesh/hkxmesh.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
unsigned int (*phkMath_max2_unsigned_int_unsigned_int)(unsigned int, unsigned int) = &hkMath::max2<unsigned int, unsigned int>;


template void hkArray<hkRefPtr<hkxMaterial>, hkContainerHeapAllocator>::append<hkRefPtr<hkxMaterial>>(hkArrayBase<hkRefPtr<hkxMaterial>> const &);
template void hkArray<hkRefPtr<hkxMesh>, hkContainerHeapAllocator>::append<hkRefPtr<hkxMesh>>(hkArrayBase<hkRefPtr<hkxMesh>> const &);








template void hkArrayUtil::constructWithArray<hkRefPtr<hkxMaterial>>(hkRefPtr<hkxMaterial> *, int, hkRefPtr<hkxMaterial> const *, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithArray<hkRefPtr<hkxMesh>>(hkRefPtr<hkxMesh> *, int, hkRefPtr<hkxMesh> const *, hkTrait::TraitBool<0>);













template hkArray<hkxMaterial *, hkContainerHeapAllocator>::hkArray();



template hkArrayBase<hkxMaterial *>::hkArrayBase();





template hkRefPtr<hkxMaterial>::hkRefPtr(hkRefPtr<hkxMaterial> const &);
template hkRefPtr<hkxMesh>::hkRefPtr(hkRefPtr<hkxMesh> const &);







template hkArray<hkxMaterial *, hkContainerHeapAllocator>::~hkArray();


template hkArrayBase<hkxMaterial *>::~hkArrayBase();


template void hkRefPtr<hkxMaterial>::operator=(hkxMaterial *);


template hkxMaterial *& hkArrayBase<hkxMaterial *>::operator[](int);



template hkxMaterial::TextureStage & hkArrayBase<hkxMaterial::TextureStage>::operator[](int);
template hkxAttribute & hkArrayBase<hkxAttribute>::operator[](int);
template hkxAttributeGroup & hkArrayBase<hkxAttributeGroup>::operator[](int);
template hkRefPtr<hkxMesh::UserChannelInfo> & hkArrayBase<hkRefPtr<hkxMesh::UserChannelInfo>>::operator[](int);


template hkRefPtr<hkxMaterial> & hkArrayBase<hkRefPtr<hkxMaterial>>::operator[](int);
template hkRefPtr<hkxMesh> & hkArrayBase<hkRefPtr<hkxMesh>>::operator[](int);
template hkRefPtr<hkxMesh> const & hkArrayBase<hkRefPtr<hkxMesh>>::operator[](int) const;






template struct EmitConversion<hkEnum<hkxAttribute::Hint, unsigned char>, hkxAttribute::Hint>;


template struct EmitConversion<hkRefPtr<hkxMesh>, hkxMesh *>;






template void hkArrayBase<hkRefPtr<hkxMaterial>>::_append(hkMemoryAllocator &, hkRefPtr<hkxMaterial> const *, int);
template void hkArrayBase<hkRefPtr<hkxMesh>>::_append(hkMemoryAllocator &, hkRefPtr<hkxMesh> const *, int);





template void hkArrayBase<hkxMaterial *>::_clearAndDeallocate(hkMemoryAllocator &);






template void hkArrayBase<hkMatrix4f>::_pushBack(hkMemoryAllocator &, hkMatrix4f const &);


template hkResult hkArrayBase<hkRefPtr<hkxMaterial>>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkRefPtr<hkxMesh>>::_reserve(hkMemoryAllocator &, int);







template void hkArray<hkRefPtr<hkxMaterial>, hkContainerHeapAllocator>::append(hkRefPtr<hkxMaterial> const *, int);
template void hkArray<hkRefPtr<hkxMesh>, hkContainerHeapAllocator>::append(hkRefPtr<hkxMesh> const *, int);







template hkRefPtr<hkxMaterial> const * hkArrayBase<hkRefPtr<hkxMaterial>>::begin() const;
template hkRefPtr<hkxMesh> const * hkArrayBase<hkRefPtr<hkxMesh>>::begin() const;






template void hkArrayBase<hkxMaterial *>::clear();


template void hkArray<hkxMaterial *, hkContainerHeapAllocator>::clearAndDeallocate();











template int hkArrayBase<hkRefPtr<hkxMesh>>::getSize() const;









template void hkArray<hkMatrix4f, hkContainerHeapAllocator>::pushBack(hkMatrix4f const &);
template void hkArrayBase<hkRefPtr<hkxMaterial>>::removeAt(int);
template void hkArrayBase<hkRefPtr<hkxMesh>>::removeAt(int);





template hkxMesh * hkRefPtr<hkxMesh>::val() const;




