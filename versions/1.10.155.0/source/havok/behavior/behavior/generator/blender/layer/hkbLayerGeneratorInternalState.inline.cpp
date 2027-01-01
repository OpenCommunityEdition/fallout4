// The inline functions and templates of headers that the original's compiler wrote out for hkbLayerGeneratorInternalState.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbLayerGeneratorInternalState;

#include "havok/behavior/behavior/generator/blender/layer/hkblayergeneratorinternalstate.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/behavior/generator/blender/layer/hkblayergenerator.h"
#include "havok/source/common/base/container/array/hkarray.h"

template hkbLayerGenerator::LayerInternalState * hkMemoryAllocator::_bufAlloc<hkbLayerGenerator::LayerInternalState>(int &);
template void hkMemoryAllocator::_bufFree<hkbLayerGenerator::LayerInternalState>(void *, int);
template hkArray<hkbLayerGenerator::LayerInternalState, hkContainerHeapAllocator> & hkArray<hkbLayerGenerator::LayerInternalState, hkContainerHeapAllocator>::operator=(hkArray<hkbLayerGenerator::LayerInternalState, hkContainerHeapAllocator> const &);
template void hkArrayBase<hkbLayerGenerator::LayerInternalState>::copy(hkbLayerGenerator::LayerInternalState *, hkbLayerGenerator::LayerInternalState const *, int);
template hkArrayBase<hkbLayerGenerator::LayerInternalState> & hkArrayBase<hkbLayerGenerator::LayerInternalState>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hkbLayerGenerator::LayerInternalState> const &, hkTrait::TraitBool<1>);
