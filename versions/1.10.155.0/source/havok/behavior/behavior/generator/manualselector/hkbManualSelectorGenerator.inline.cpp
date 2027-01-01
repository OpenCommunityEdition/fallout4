// The inline functions and templates of headers that the original's compiler wrote out for hkbManualSelectorGenerator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbManualSelectorGenerator;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/behavior/generator/hkbgenerator.h"
#include "havok/source/behavior/behavior/generator/manualselector/hkbmanualselectorgenerator.h"
#include "havok/source/common/base/container/array/hkarray.h"

short (*phkMath_clamp_short_short_short)(short, short, short) = &hkMath::clamp<short, short, short>;
template hkbGenerator ** hkMemoryAllocator::_bufAlloc<hkbGenerator *>(int &);
template void hkMemoryAllocator::_bufFree<hkbGenerator *>(void *, int);
template hkArray<hkbGenerator *, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hkbGenerator *>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArray<hkbGenerator *, hkContainerHeapAllocator> & hkArray<hkbGenerator *, hkContainerHeapAllocator>::operator=(hkArray<hkbGenerator *, hkContainerHeapAllocator> const &);
template void hkArrayBase<hkbGenerator *>::_setSize(hkMemoryAllocator &, int, hkbGenerator *const &);
template void hkArrayBase<hkbGenerator *>::copy(hkbGenerator **, hkbGenerator *const *, int);
template hkArrayBase<hkbGenerator *> & hkArrayBase<hkbGenerator *>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hkbGenerator *> const &, hkTrait::TraitBool<1>);
template void hkArray<hkbGenerator *, hkContainerHeapAllocator>::setSize(int, hkbGenerator *const &);
