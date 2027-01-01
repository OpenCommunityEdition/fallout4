// The inline functions and templates of headers that the original's compiler wrote out for hkxMeshSection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hkMeshBoneIndexMapping;
class __declspec(dllexport) hkxVertexDescription;
class __declspec(dllexport) hkxVertexBuffer;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/geometryutilities/mesh/indexedtransformset/hkindexedtransformset.h"
#include "havok/common/scenedata/mesh/hkxvertexbuffer.h"
#include "havok/common/scenedata/mesh/hkxvertexdescription.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/scenedata/material/hkxmaterial.h"
#include "havok/source/common/scenedata/mesh/hkxindexbuffer.h"
#include "havok/source/common/scenedata/mesh/hkxvertexanimation.h"
#include "havok/source/common/scenedata/mesh/hkxvertexbuffer.h"
#include "havok/source/common/scenedata/mesh/hkxvertexdescription.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template void hkArrayUtil::construct<hkMeshBoneIndexMapping>(hkMeshBoneIndexMapping *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkRefPtr<hkxIndexBuffer>>(hkRefPtr<hkxIndexBuffer> *, int, hkRefPtr<hkxIndexBuffer> const &, hkTrait::TraitBool<0>);
template hkRefPtr<hkxIndexBuffer> const * hkAddByteOffsetConst<hkRefPtr<hkxIndexBuffer>>(hkRefPtr<hkxIndexBuffer> const *, __int64);
template hkArray<hkMeshBoneIndexMapping, hkContainerHeapAllocator>::hkArray();
template hkArray<hkRefPtr<hkxIndexBuffer>, hkContainerHeapAllocator>::hkArray();
template hkArray<hkRefPtr<hkxVertexAnimation>, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkMeshBoneIndexMapping>::hkArrayBase();
template hkArrayBase<hkRefPtr<hkxIndexBuffer>>::hkArrayBase();
template hkArrayBase<hkRefPtr<hkxVertexAnimation>>::hkArrayBase();
template hkRefPtr<hkxIndexBuffer>::hkRefPtr(hkRefPtr<hkxIndexBuffer> const &);
template hkRefPtr<hkxMaterial>::hkRefPtr();
template hkRefPtr<hkxVertexBuffer>::hkRefPtr();
template void hkRefPtr<hkxMaterial>::operator=(hkRefPtr<hkxMaterial> const &);
template void hkRefPtr<hkxVertexBuffer>::operator=(hkRefPtr<hkxVertexBuffer> const &);
template hkBool hkEnum<hkxVertexDescription::DataUsage, unsigned short>::operator==(hkxVertexDescription::DataUsage) const;
template hkxVertexDescription::ElementDecl & hkArrayBase<hkxVertexDescription::ElementDecl>::operator[](int);
template hkMeshBoneIndexMapping & hkArrayBase<hkMeshBoneIndexMapping>::operator[](int);
template hkMeshBoneIndexMapping const & hkArrayBase<hkMeshBoneIndexMapping>::operator[](int) const;
template hkRefPtr<hkxIndexBuffer> & hkArrayBase<hkRefPtr<hkxIndexBuffer>>::operator[](int);
template hkRefPtr<hkxIndexBuffer> const & hkArrayBase<hkRefPtr<hkxIndexBuffer>>::operator[](int) const;
template struct EmitConversion<hkEnum<hkxIndexBuffer::IndexType, signed char>, hkxIndexBuffer::IndexType>;
template struct EmitConversion<hkRefPtr<hkxIndexBuffer>, hkxIndexBuffer *>;
template struct EmitConversion<hkRefPtr<hkxVertexBuffer>, hkxVertexBuffer *>;
template void hkArrayBase<hkRefPtr<hkxIndexBuffer>>::_pushBack(hkMemoryAllocator &, hkRefPtr<hkxIndexBuffer> const &);
template hkResult hkArrayBase<hkMeshBoneIndexMapping>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkMeshBoneIndexMapping>::_setSize(hkMemoryAllocator &, int);
template int hkArrayBase<hkxVertexDescription::ElementDecl>::getSize() const;
template int hkArrayBase<hkMeshBoneIndexMapping>::getSize() const;
template int hkArrayBase<hkRefPtr<hkxIndexBuffer>>::getSize() const;
template void hkArray<hkRefPtr<hkxIndexBuffer>, hkContainerHeapAllocator>::pushBack(hkRefPtr<hkxIndexBuffer> const &);
template void hkArray<hkMeshBoneIndexMapping, hkContainerHeapAllocator>::setSize(int);
template hkxIndexBuffer * hkRefPtr<hkxIndexBuffer>::val() const;
template hkxVertexBuffer * hkRefPtr<hkxVertexBuffer>::val() const;
