// The inline functions and templates of headers that the original's compiler wrote out for hkpEntity.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/debugutil/determinismutil/hkcheckdeterminismutil.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/geometry/localframe/hklocalframe.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/base/types/properties/hksimpleproperty.h"
#endif

#ifdef BETAVERSION
template hkRefPtr<hkLocalFrame>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkArray<hkSimpleProperty, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkSimpleProperty>::~hkArrayBase();
template void hkArrayBase<hkSimpleProperty>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkSimpleProperty>::clear();
template void hkArray<hkSimpleProperty, hkContainerHeapAllocator>::clearAndDeallocate();
#endif
