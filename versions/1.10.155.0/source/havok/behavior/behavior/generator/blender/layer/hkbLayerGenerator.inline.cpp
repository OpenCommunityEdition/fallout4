// The inline functions and templates of headers that the original's compiler wrote out for hkbLayerGenerator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbLayer;
class __declspec(dllexport) hkbLayerGenerator;

#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/behavior/generator/blender/layer/hkblayer.h"
#include "havok/source/behavior/behavior/generator/blender/layer/hkblayergenerator.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template void hkArrayUtil::construct<hkbLayerGenerator::LayerInternalState>(hkbLayerGenerator::LayerInternalState *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkbLayer *>(hkbLayer **, int, hkbLayer *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkbLayer *>(hkbLayer **, int, hkTrait::TraitBool<1>);
template hkArray<hkbLayer *, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkbLayer *, hkContainerHeapAllocator>::hkArray<hkbLayer *, hkContainerHeapAllocator>();
template hkArray<hkbLayerGenerator::LayerInternalState, hkContainerHeapAllocator>::hkArray<hkbLayerGenerator::LayerInternalState, hkContainerHeapAllocator>();
template hkArrayBase<hkbLayer *>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkbLayer *>::hkArrayBase<hkbLayer *>();
template hkArrayBase<hkbLayerGenerator::LayerInternalState>::hkArrayBase<hkbLayerGenerator::LayerInternalState>();
template hkFlags<hkbLayerGenerator::LayerFlagBits, unsigned short>::hkFlags(unsigned short);
template hkFlags<hkbLayerGenerator::LayerFlagBits, unsigned short>::hkFlags<hkbLayerGenerator::LayerFlagBits, unsigned short>();
template hkArray<hkbLayer *, hkContainerHeapAllocator>::~hkArray<hkbLayer *, hkContainerHeapAllocator>();
template hkArrayBase<hkbLayer *>::~hkArrayBase<hkbLayer *>();
template hkBool hkEnum<hkbLayerGenerator::LayerInternalState::FadingState, signed char>::operator==(hkbLayerGenerator::LayerInternalState::FadingState) const;
template hkBool hkEnum<hkbLayerGenerator::LayerInternalState::FadingState, signed char>::operator!=(hkbLayerGenerator::LayerInternalState::FadingState) const;
template void hkArrayBase<hkbLayer *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbLayer *>::_pushBack(hkMemoryAllocator &, hkbLayer *const &);
template hkResult hkArrayBase<hkbLayer *>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkbLayerGenerator::LayerInternalState>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkbLayer *>::_reserveExactly(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkbLayerGenerator::LayerInternalState>::_reserveExactly(hkMemoryAllocator &, int);
template void hkArrayBase<hkbLayer *>::_setSize(hkMemoryAllocator &, int, hkbLayer *const &);
template void hkArrayBase<hkbLayerGenerator::LayerInternalState>::_setSize(hkMemoryAllocator &, int);
template unsigned int hkFlags<hkbLayerGenerator::LayerFlagBits, unsigned short>::anyIsSet(unsigned short) const;
template hkbLayerGenerator::LayerInternalState * hkArrayBase<hkbLayerGenerator::LayerInternalState>::begin();
template void hkArrayBase<hkbLayer *>::clear();
template void hkArray<hkbLayer *, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkbLayer *>::getCapacity() const;
template void hkArray<hkbLayer *, hkContainerHeapAllocator>::pushBack(hkbLayer *const &);
template hkResult hkArray<hkbLayer *, hkContainerHeapAllocator>::reserveExactly(int);
template hkResult hkArray<hkbLayerGenerator::LayerInternalState, hkContainerHeapAllocator>::reserveExactly(int);
template void hkArray<hkbLayer *, hkContainerHeapAllocator>::setSize(int, hkbLayer *const &);
template void hkArray<hkbLayerGenerator::LayerInternalState, hkContainerHeapAllocator>::setSize(int);
