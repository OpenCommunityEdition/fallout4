// The inline functions and templates of headers that the original's compiler wrote out for hkbBehaviorContext.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/world/hkbworld.h"
#include "havok/source/behavior/utilities/visualdebugger/hkbbehaviorcontext.h"
#include "havok/source/behavior/utilities/visualdebugger/hkbcharacterdebugdata.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#endif

#ifdef BETAVERSION
template hkbCharacterDebugData * hkPointerMap<hkbCharacter *, hkbCharacterDebugData *, hkContainerHeapAllocator>::LoadCast<hkbCharacterDebugData *>(unsigned __int64);
template unsigned __int64 hkPointerMap<hkbCharacter *, hkbCharacterDebugData *, hkContainerHeapAllocator>::StoreCast<hkbCharacter *>(hkbCharacter *);
template unsigned __int64 hkPointerMap<hkbCharacter *, hkbCharacterDebugData *, hkContainerHeapAllocator>::StoreCast<hkbCharacterDebugData *>(hkbCharacterDebugData *);
template void hkArrayUtil::constructWithCopy<hkbBehaviorContextWorldListener *>(hkbBehaviorContextWorldListener **, int, hkbBehaviorContextWorldListener *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkbWorld *>(hkbWorld **, int, hkbWorld *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkbBehaviorContextWorldListener *>(hkbBehaviorContextWorldListener **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkbWorld *>(hkbWorld **, int, hkTrait::TraitBool<1>);
template hkArray<hkbBehaviorContextWorldListener *, hkContainerHeapAllocator>::hkArray();
template hkArray<hkbWorld *, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkbBehaviorContextWorldListener *>::hkArrayBase();
template hkArrayBase<hkbWorld *>::hkArrayBase();
template hkPointerMap<hkbCharacter *, hkbCharacterDebugData *, hkContainerHeapAllocator>::hkPointerMap();
#endif
