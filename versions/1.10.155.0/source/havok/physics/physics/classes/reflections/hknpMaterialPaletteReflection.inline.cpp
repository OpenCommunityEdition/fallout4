// The inline functions and templates of headers that the original's compiler wrote out for hknpMaterialPaletteReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpMaterialPalette;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/physics/physics/dynamics/material/hknpmaterialpalette.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/physics/physics/dynamics/material/hknpmaterial.h"
#include "havok/source/physics/physics/dynamics/material/hknpmaterialpalette.h"

template void hkArrayUtil::destruct<hknpMaterialDescriptor>(hknpMaterialDescriptor *, int, hkTrait::TraitBool<0>);
template hkArray<hknpMaterialDescriptor, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hknpMaterialDescriptor>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArray<hknpMaterialDescriptor, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hknpMaterialDescriptor>::~hkArrayBase();
template void hkArrayBase<hknpMaterialDescriptor>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hknpMaterialDescriptor>::clear();
template void hkArray<hknpMaterialDescriptor, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hknpMaterialDescriptor>::getCapacity() const;
