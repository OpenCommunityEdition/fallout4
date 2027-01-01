// The inline functions and templates of headers that the original's compiler wrote out for hknpExternMeshShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpExternMeshShape;

#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/physics/physics/collide/shape/composite/mesh/extern/hknpexternmeshshape.h"
#include "havok/source/physics/physics/collide/shape/composite/mesh/extern/hknpexternmeshshape.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/geometry/hkgeometry.h"
#include "havok/source/common/base/container/array/hkarray.h"

int (*phkMath_min2_int_int)(int, int) = &hkMath::min2<int, int>;

template hkGeometry::Triangle * hkArrayBase<hkGeometry::Triangle>::_expandBy(hkMemoryAllocator &, int);
template hkGeometry::Triangle * hkArray<hkGeometry::Triangle, hkContainerHeapAllocator>::expandBy(int);
template hkVector4f * hkArray<hkVector4f, hkContainerHeapAllocator>::expandBy(int);
