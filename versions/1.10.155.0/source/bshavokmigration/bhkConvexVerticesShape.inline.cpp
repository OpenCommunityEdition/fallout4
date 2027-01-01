// The inline functions and templates of headers that the original's compiler wrote out for bhkConvexVerticesShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) bhkConvexVerticesShape;
class __declspec(dllexport) hkConvexVerticesShapeCinfo;
class __declspec(dllexport) hkpConvexVerticesShape;
#endif

#ifdef BETAVERSION
#include "bshavokmigration/bhkmigrationconvert.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/geometry/sphere/hksphere.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#endif

#ifdef BETAVERSION
template void hkArrayUtil::construct<hkSphere>(hkSphere *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkSphere>(hkSphere *, int, hkTrait::TraitBool<0>);
template hkArray<hkSphere, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkSphere>::hkArrayBase();
template hkArray<hkSphere, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkSphere>::~hkArrayBase();
template void hkArrayBase<hkSphere>::_clearAndDeallocate(hkMemoryAllocator &);
template hkResult hkArrayBase<hkSphere>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkSphere>::_setSize(hkMemoryAllocator &, int);
template hkSphere * hkArrayBase<hkSphere>::begin();
template void hkArrayBase<hkSphere>::clear();
template void hkArray<hkSphere, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkSphere>::getCapacity() const;
template void hkArray<hkSphere, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hkVector4f, hkContainerHeapAllocator>::swap(hkArray<hkVector4f, hkContainerHeapAllocator> &);
#endif
