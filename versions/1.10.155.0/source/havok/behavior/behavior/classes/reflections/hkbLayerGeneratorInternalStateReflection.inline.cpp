// The inline functions and templates of headers that the original's compiler wrote out for hkbLayerGeneratorInternalStateReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbLayerGeneratorInternalState;

#include "havok/behavior/behavior/generator/blender/layer/hkblayergeneratorinternalstate.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/behavior/generator/blender/layer/hkblayergenerator.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::destruct<hkbLayerGenerator::LayerInternalState>(hkbLayerGenerator::LayerInternalState *, int, hkTrait::TraitBool<1>);
template hkArray<hkbLayerGenerator::LayerInternalState, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hkbLayerGenerator::LayerInternalState>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArray<hkbLayerGenerator::LayerInternalState, hkContainerHeapAllocator>::~hkArray<hkbLayerGenerator::LayerInternalState, hkContainerHeapAllocator>();
template hkArrayBase<hkbLayerGenerator::LayerInternalState>::~hkArrayBase<hkbLayerGenerator::LayerInternalState>();
template void hkArrayBase<hkbLayerGenerator::LayerInternalState>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbLayerGenerator::LayerInternalState>::clear();
template void hkArray<hkbLayerGenerator::LayerInternalState, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkbLayerGenerator::LayerInternalState>::getCapacity() const;
