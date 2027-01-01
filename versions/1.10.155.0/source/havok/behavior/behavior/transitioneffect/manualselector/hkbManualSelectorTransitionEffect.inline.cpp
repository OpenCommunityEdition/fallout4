// The inline functions and templates of headers that the original's compiler wrote out for hkbManualSelectorTransitionEffect.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbManualSelectorTransitionEffect;

#include "havok/behavior/behavior/transitioneffect/manualselector/hkbmanualselectortransitioneffect.h"
#include "havok/behavior/behavior/utils/hkbcustomidselector.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/behavior/transitioneffect/hkbtransitioneffect.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

unsigned char (*phkMath_clamp_unsigned_char_unsigned_char_unsigned_char)(unsigned char, unsigned char, unsigned char) = &hkMath::clamp<unsigned char, unsigned char, unsigned char>;
template hkbTransitionEffect ** hkMemoryAllocator::_bufAlloc<hkbTransitionEffect *>(int &);
template void hkMemoryAllocator::_bufFree<hkbTransitionEffect *>(void *, int);
template void hkArrayUtil::destruct<hkbTransitionEffect *>(hkbTransitionEffect **, int, hkTrait::TraitBool<1>);
template hkArray<hkbTransitionEffect *, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkbTransitionEffect *, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkbTransitionEffect *>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkbTransitionEffect *>::hkArrayBase();
template hkRefPtr<hkbCustomIdSelector>::hkRefPtr(hkRefPtr<hkbCustomIdSelector> const &);
template hkArray<hkbTransitionEffect *, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkbTransitionEffect *>::~hkArrayBase();
template hkArray<hkbTransitionEffect *, hkContainerHeapAllocator> & hkArray<hkbTransitionEffect *, hkContainerHeapAllocator>::operator=(hkArray<hkbTransitionEffect *, hkContainerHeapAllocator> const &);
template hkbTransitionEffect *& hkArrayBase<hkbTransitionEffect *>::operator[](int);
template hkbTransitionEffect *const & hkArrayBase<hkbTransitionEffect *>::operator[](int) const;
template void hkArrayBase<hkbTransitionEffect *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbTransitionEffect *>::clear();
template void hkArray<hkbTransitionEffect *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArrayBase<hkbTransitionEffect *>::copy(hkbTransitionEffect **, hkbTransitionEffect *const *, int);
template hkArrayBase<hkbTransitionEffect *> & hkArrayBase<hkbTransitionEffect *>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hkbTransitionEffect *> const &, hkTrait::TraitBool<1>);
template int hkArrayBase<hkbTransitionEffect *>::getCapacity() const;
template int hkArrayBase<hkbTransitionEffect *>::getSize() const;
