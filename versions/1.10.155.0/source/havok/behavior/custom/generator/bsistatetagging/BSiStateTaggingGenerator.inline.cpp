// The inline functions and templates of headers that the original's compiler wrote out for BSiStateTaggingGenerator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbGenerator;
struct __declspec(dllexport) hkbNodeChildInfo;
class __declspec(dllexport) hkbStateListener;
class __declspec(dllexport) BSiStateTaggingGenerator;
class __declspec(dllexport) hkbGeneratorSyncInfo;
class __declspec(dllexport) BSiStateTaggingStateListener;
class __declspec(dllexport) hkbNode;
struct __declspec(dllexport) hkbNodeInfo;
class __declspec(dllexport) IiStateTaggingListenerSingleton;

#include "havok/behavior/behavior/statemachine/hkbstatelistener.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/generator/hkbgenerator.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratorsyncinfo.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/behavior/behavior/node/hkbnodeinfo.h"
#include "havok/source/behavior/custom/generator/bsistatetagging/bsistatetagginggenerator.h"
#include "havok/source/behavior/custom/generator/bsistatetagging/iistatetagginglistenersingleton.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template hkbGeneratorSyncInfo & hkbBehaviorGraph::accessSyncInfo<1>(hkbGenerator const *);
template void hkArrayUtil::construct<hkbNodeChildInfo>(hkbNodeChildInfo *, int, hkTrait::TraitBool<0>);
template void hkbBehaviorGraph::copySyncInfo<0, 1>(hkbGenerator const *, hkbGenerator const *);
template hkbGeneratorSyncInfo const & hkbBehaviorGraph::getSyncInfo<0>(hkbGenerator const *) const;
template void hkEnum<hkbNodeType, unsigned char>::operator=(hkbNodeType);
template hkResult hkArrayBase<hkbNodeChildInfo>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkbNodeChildInfo>::_setSize(hkMemoryAllocator &, int);
template void hkArray<hkbNodeChildInfo, hkContainerHeapAllocator>::setSize(int);
