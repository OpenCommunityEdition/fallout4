// The inline functions and templates of headers that the original's compiler wrote out for hkbBehaviorContext.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/utilities/utils/hkbassetloader.h"
#include "havok/source/behavior/utilities/visualdebugger/hkbbehaviorcontext.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"
#endif

#ifdef BETAVERSION
template void hkArrayUtil::constructWithCopy<hkbBehaviorContextWorldListener *>(hkbBehaviorContextWorldListener **, int, hkbBehaviorContextWorldListener *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkbBehaviorContextWorldListener *>(hkbBehaviorContextWorldListener **, int, hkTrait::TraitBool<1>);
template hkArray<hkbBehaviorContextWorldListener *, hkContainerHeapAllocator>::hkArray<hkbBehaviorContextWorldListener *, hkContainerHeapAllocator>();
template hkArrayBase<hkbBehaviorContextWorldListener *>::hkArrayBase<hkbBehaviorContextWorldListener *>();
template hkRefPtr<hkbAssetLoader>::hkRefPtr(hkbAssetLoader *);
#endif
