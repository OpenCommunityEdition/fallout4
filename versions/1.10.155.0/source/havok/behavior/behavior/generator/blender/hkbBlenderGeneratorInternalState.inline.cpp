// The inline functions and templates of headers that the original's compiler wrote out for hkbBlenderGeneratorInternalState.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbBlenderGeneratorInternalState;

#include "havok/behavior/behavior/generator/blender/hkbblendergenerator.h"
#include "havok/behavior/behavior/generator/blender/hkbblendergeneratorinternalstate.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"

template hkbBlenderGenerator::ChildInternalState * hkMemoryAllocator::_bufAlloc<hkbBlenderGenerator::ChildInternalState>(int &);
template void hkMemoryAllocator::_bufFree<hkbBlenderGenerator::ChildInternalState>(void *, int);
template hkArray<hkbBlenderGenerator::ChildInternalState, hkContainerHeapAllocator> & hkArray<hkbBlenderGenerator::ChildInternalState, hkContainerHeapAllocator>::operator=(hkArray<hkbBlenderGenerator::ChildInternalState, hkContainerHeapAllocator> const &);
template void hkArrayBase<hkbBlenderGenerator::ChildInternalState>::copy(hkbBlenderGenerator::ChildInternalState *, hkbBlenderGenerator::ChildInternalState const *, int);
template hkArrayBase<hkbBlenderGenerator::ChildInternalState> & hkArrayBase<hkbBlenderGenerator::ChildInternalState>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hkbBlenderGenerator::ChildInternalState> const &, hkTrait::TraitBool<1>);
