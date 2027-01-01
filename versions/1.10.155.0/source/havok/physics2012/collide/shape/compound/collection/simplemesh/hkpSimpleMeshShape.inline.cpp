// The inline functions and templates of headers that the original's compiler wrote out for hkpSimpleMeshShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkpSimpleMeshShape;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics2012/collide/shape/compound/collection/simplemesh/hkpsimplemeshshape.h"
#include "havok/source/common/base/container/array/hkarray.h"

template hkArray<hkpSimpleMeshShape::Triangle, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkpSimpleMeshShape::Triangle, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkpSimpleMeshShape::Triangle>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkpSimpleMeshShape::Triangle>::hkArrayBase();
template hkArray<hkpSimpleMeshShape::Triangle, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkpSimpleMeshShape::Triangle>::~hkArrayBase();
template hkpSimpleMeshShape::Triangle const & hkArrayBase<hkpSimpleMeshShape::Triangle>::operator[](int) const;
template void hkArrayBase<hkpSimpleMeshShape::Triangle>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkpSimpleMeshShape::Triangle>::clear();
template void hkArray<hkpSimpleMeshShape::Triangle, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkpSimpleMeshShape::Triangle>::getSize() const;
