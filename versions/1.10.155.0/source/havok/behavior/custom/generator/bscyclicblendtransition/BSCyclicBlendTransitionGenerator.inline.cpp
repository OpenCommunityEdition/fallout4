// The inline functions and templates of headers that the original's compiler wrote out for BSCyclicBlendTransitionGenerator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSCyclicBlendTransitionGenerator;

#include "havok/behavior/behavior/generator/blender/hkbblendergenerator.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/custom/generator/bscyclicblendtransition/bscyclicblendtransitiongenerator.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template void hkArrayUtil::destruct<hkbBlenderGenerator *>(hkbBlenderGenerator **, int, hkTrait::TraitBool<1>);
template hkArray<hkbBlenderGenerator *, hkContainerHeapAllocator>::hkArray<hkbBlenderGenerator *, hkContainerHeapAllocator>();
template hkArrayBase<hkbBlenderGenerator *>::hkArrayBase<hkbBlenderGenerator *>();
template hkEnum<BSCyclicBlendTransitionGenerator::CurrentBlendMode, signed char>::hkEnum(BSCyclicBlendTransitionGenerator::CurrentBlendMode);
template hkArray<hkbBlenderGenerator *, hkContainerHeapAllocator>::~hkArray<hkbBlenderGenerator *, hkContainerHeapAllocator>();
template hkArrayBase<hkbBlenderGenerator *>::~hkArrayBase<hkbBlenderGenerator *>();
template void hkEnum<BSCyclicBlendTransitionGenerator::CurrentBlendMode, signed char>::operator=(BSCyclicBlendTransitionGenerator::CurrentBlendMode);
template hkBool hkEnum<BSCyclicBlendTransitionGenerator::CurrentBlendMode, signed char>::operator==(BSCyclicBlendTransitionGenerator::CurrentBlendMode) const;
template hkBool hkEnum<BSCyclicBlendTransitionGenerator::CurrentBlendMode, signed char>::operator!=(BSCyclicBlendTransitionGenerator::CurrentBlendMode) const;
template void hkArrayBase<hkbBlenderGenerator *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbBlenderGenerator *>::clear();
template void hkArray<hkbBlenderGenerator *, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkbBlenderGenerator *>::getCapacity() const;
