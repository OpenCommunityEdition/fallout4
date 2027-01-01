// The inline functions and templates of headers that the original's compiler wrote out for hknpMinMaxQuadTree.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/collide/shape/composite/heightfield/hknpminmaxquadtree.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/physics/physics/collide/shape/composite/heightfield/hknpminmaxquadtree.h"

int (*phkMath_max2_int_int)(int, int) = &hkMath::max2<int, int>;
unsigned int (*phkMath_min2_unsigned_int_unsigned_int)(unsigned int, unsigned int) = &hkMath::min2<unsigned int, unsigned int>;
unsigned int (*phkMath_max2_unsigned_int_unsigned_int)(unsigned int, unsigned int) = &hkMath::max2<unsigned int, unsigned int>;
template hkResult hkArrayBase<hknpMinMaxQuadTree::MinMaxLevel>::_reserveExactly(hkMemoryAllocator &, int);
template int hkArrayBase<hknpMinMaxQuadTree::MinMaxLevel>::getSize() const;
template hkResult hkArray<hknpMinMaxQuadTree::MinMaxLevel, hkContainerHeapAllocator>::reserveExactly(int);
