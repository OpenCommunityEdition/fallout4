// The inline functions and templates of headers that the original's compiler wrote out for hkxMeshSectionUtil.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkxBoneIndicesInt8Data;
class __declspec(dllexport) hkxIndexBuffer;
class __declspec(dllexport) hkxVertexBuffer;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/scenedata/mesh/hkxindexbuffer.h"
#include "havok/common/scenedata/mesh/hkxvertexbuffer.h"
#include "havok/common/scenedata/mesh/hkxvertexdescription.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/scenedata/mesh/hkxindexbuffer.h"
#include "havok/source/common/scenedata/mesh/hkxvertexbuffer.h"
#include "havok/source/common/scenedata/mesh/hkxvertexdescription.h"

template void hkArrayUtil::constructWithCopy<hkArray<short, hkContainerHeapAllocator> *>(hkArray<short, hkContainerHeapAllocator> **, int, hkArray<short, hkContainerHeapAllocator> *const &, hkTrait::TraitBool<1>);
template hkArray<hkxVertexDescription::ElementDecl, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkxVertexDescription::ElementDecl>::hkArrayBase();
template hkEnum<hkxIndexBuffer::IndexType, signed char>::hkEnum(hkxIndexBuffer::IndexType);
template hkRefPtr<hkxIndexBuffer>::hkRefPtr(hkxIndexBuffer *);
template void hkEnum<hkxVertexDescription::DataType, unsigned short>::operator=(hkxVertexDescription::DataType);
template void hkEnum<hkxIndexBuffer::IndexType, signed char>::operator=(hkxIndexBuffer::IndexType);
template void hkRefPtr<hkxVertexBuffer>::operator=(hkxVertexBuffer *);
template void hkArrayBase<hkArray<short, hkContainerHeapAllocator> *>::_pushBack(hkMemoryAllocator &, hkArray<short, hkContainerHeapAllocator> *const &);
template hkResult hkArrayBase<hkArray<short, hkContainerHeapAllocator> *>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkxVertexDescription::ElementDecl>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkxVertexDescription::ElementDecl>::_setSize(hkMemoryAllocator &, int);
template void hkArray<hkArray<short, hkContainerHeapAllocator> *, hkContainerHeapAllocator>::pushBack(hkArray<short, hkContainerHeapAllocator> *const &);
template hkResult hkArray<hkArray<short, hkContainerHeapAllocator> *, hkContainerHeapAllocator>::reserve(int);
template void hkArray<hkxVertexDescription::ElementDecl, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hkRefPtr<hkxIndexBuffer>, hkContainerHeapAllocator>::swap(hkArray<hkRefPtr<hkxIndexBuffer>, hkContainerHeapAllocator> &);
