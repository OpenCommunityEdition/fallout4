// The inline functions and templates of headers that the original's compiler wrote out for hknpConstraintCollisionFilter.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpConstraintCollisionFilter;

#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermap/hkmap.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/physics/physics/collide/filter/constraint/hknpconstraintcollisionfilter.h"
#include "havok/physics/physics/collide/filter/pair/hknppaircollisionfilter.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/physics/collide/filter/hknpcollisionfilter.h"

template hkMap<hknpPairCollisionFilter::Key, unsigned int, hknpPairCollisionFilter::MapOperations, hkContainerHeapAllocator>::~hkMap();
template hkRefPtr<hknpCollisionFilter const>::~hkRefPtr();
template void hkEnum<hknpCollisionFilter::Type, unsigned char>::operator=(hknpCollisionFilter::Type);
