// The inline functions and templates of headers that the original's compiler wrote out for hkbAnimationBindingSet.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbAnimationBindingWithTriggers;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasedefs.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/animation/animation/animation/hkaanimationbinding.h"
#include "havok/source/behavior/behavior/character/hkbanimationbindingset.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasedefs.h"
#include "havok/source/common/base/types/hkrefptr.h"

template void hkArrayUtil::destruct<hkbAnimationBindingWithTriggers::Trigger>(hkbAnimationBindingWithTriggers::Trigger *, int, hkTrait::TraitBool<0>);
template hkArray<hkbAnimationBindingWithTriggers::Trigger, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkbAnimationBindingWithTriggers::Trigger>::hkArrayBase();
template hkDebugOnlyMember<hkStringPtr>::hkDebugOnlyMember();
template hkRefPtr<hkaAnimationBinding>::hkRefPtr(hkaAnimationBinding *);
template hkArray<hkbAnimationBindingWithTriggers::Trigger, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkbAnimationBindingWithTriggers::Trigger>::~hkArrayBase();
template hkDebugOnlyMember<hkStringPtr>::~hkDebugOnlyMember();
template hkRefPtr<hkaAnimationBinding>::~hkRefPtr();
template hkbAnimationBindingWithTriggers *& hkArrayBase<hkbAnimationBindingWithTriggers *>::operator[](int);
template void hkArrayBase<hkbAnimationBindingWithTriggers::Trigger>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbAnimationBindingWithTriggers::Trigger>::clear();
template void hkArray<hkbAnimationBindingWithTriggers::Trigger, hkContainerHeapAllocator>::clearAndDeallocate();

#ifdef BETAVERSION
template int hkArrayBase<hkbAnimationBindingWithTriggers::Trigger>::getCapacity() const;
#endif
