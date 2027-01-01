// The inline functions and templates of headers that the original's compiler wrote out for hkxMeshReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkxAttributeHolder;
class __declspec(dllexport) hkxMesh;
struct __declspec(dllexport) hkxAttribute;
struct __declspec(dllexport) hkxAttributeGroup;

#include <new>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/scenedata/attributes/hkxattribute.h"
#include "havok/common/scenedata/attributes/hkxattributegroup.h"
#include "havok/common/scenedata/attributes/hkxattributeholder.h"
#include "havok/common/scenedata/mesh/hkxmesh.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/scenedata/attributes/hkxattribute.h"
#include "havok/source/common/scenedata/attributes/hkxattributegroup.h"
#include "havok/source/common/scenedata/attributes/hkxattributeholder.h"
#include "havok/source/common/scenedata/mesh/hkxmesh.h"
#include "havok/source/common/scenedata/mesh/hkxmeshsection.h"

template void hkArrayUtil::destruct<hkxAttribute>(hkxAttribute *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkxAttributeGroup>(hkxAttributeGroup *, int, hkTrait::TraitBool<0>);
template hkArray<hkxAttributeGroup, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hkxAttributeGroup>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArray<hkxAttribute, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkxAttributeGroup, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkxAttribute>::~hkArrayBase();
template hkArrayBase<hkxAttributeGroup>::~hkArrayBase();
template void hkArrayBase<hkxAttribute>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkxAttributeGroup>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkxAttribute>::clear();
template void hkArrayBase<hkxAttributeGroup>::clear();
template void hkArray<hkxAttribute, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkxAttributeGroup, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkxAttribute>::getCapacity() const;
template int hkArrayBase<hkxAttributeGroup>::getCapacity() const;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, hkFinishLoadedObjectFlag a0) { ::new (p) hkxMesh::UserChannelInfo(a0); }
#pragma inline_depth()
