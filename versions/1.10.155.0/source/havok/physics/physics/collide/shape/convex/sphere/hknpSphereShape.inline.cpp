// The inline functions and templates of headers that the original's compiler wrote out for hknpSphereShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hkStridedVertices;
class __declspec(dllexport) hknpConvexShape;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/geometry/hkstridedvertices.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/physics/physics/collide/shape/convex/hknpconvexshape.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/geometry/hkstridedvertices.h"
#include "havok/source/physics/physics/collide/shape/convex/hknpconvexshape.h"

template void hkArrayUtil::constructWithCopy<hkVector4f>(hkVector4f *, int, hkVector4f const &, hkTrait::TraitBool<1>);
template void hkStridedVertices::set<hkVector4f>(hkVector4f const *, int);
template hkResult hkArrayBase<hkVector4f>::_reserve(hkMemoryAllocator &, int);
template hkVector4f const * hkArrayBase<hkVector4f>::begin() const;
template void hkArrayBase<hkVector4f>::pushBackUnchecked(hkVector4f const &);
template hkResult hkArray<hkVector4f, hkContainerHeapAllocator>::reserve(int);
