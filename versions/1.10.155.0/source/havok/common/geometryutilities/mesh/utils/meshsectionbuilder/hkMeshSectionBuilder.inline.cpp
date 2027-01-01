// The inline functions and templates of headers that the original's compiler wrote out for hkMeshSectionBuilder.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hkMeshSectionCinfo;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/geometryutilities/mesh/hkmeshshape.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template void hkArrayUtil::construct<hkMeshSectionCinfo>(hkMeshSectionCinfo *, int, hkTrait::TraitBool<0>);
template void hkEnum<hkMeshSection::MeshSectionIndexType, unsigned char>::operator=(hkMeshSection::MeshSectionIndexType);
template void hkEnum<hkMeshSection::PrimitiveType, unsigned char>::operator=(hkMeshSection::PrimitiveType);
template hkBool hkEnum<hkMeshSection::PrimitiveType, unsigned char>::operator==(hkMeshSection::PrimitiveType) const;
template hkMeshSectionCinfo & hkArrayBase<hkMeshSectionCinfo>::operator[](int);
template hkMeshSectionCinfo & hkArrayBase<hkMeshSectionCinfo>::_expandOne(hkMemoryAllocator &);
template hkMeshSectionCinfo & hkArray<hkMeshSectionCinfo, hkContainerHeapAllocator>::expandOne();
template void hkArrayBase<hkMeshSectionCinfo>::popBack(int);
