// The inline functions and templates of headers that the original's compiler wrote out for hkaAnimationControl.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkaAnimationControl;

#include "havok/animation/animation/playback/control/hkaanimationcontrollistener.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/animation/animation/animation/hkaanimationbinding.h"
#include "havok/source/animation/animation/playback/control/hkaanimationcontrol.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

template void hkArrayUtil::constructWithCopy<hkaAnimationControlListener *>(hkaAnimationControlListener **, int, hkaAnimationControlListener *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkaAnimationControlListener *>(hkaAnimationControlListener **, int, hkTrait::TraitBool<1>);
template hkArray<hkaAnimationControlListener *, hkContainerHeapAllocator>::hkArray<hkaAnimationControlListener *, hkContainerHeapAllocator>();
template hkArrayBase<hkaAnimationControlListener *>::hkArrayBase<hkaAnimationControlListener *>();
template hkRefPtr<hkaAnimationBinding const>::hkRefPtr(hkaAnimationBinding const *);
template hkArray<hkaAnimationControlListener *, hkContainerHeapAllocator>::~hkArray<hkaAnimationControlListener *, hkContainerHeapAllocator>();
template hkArrayBase<hkaAnimationControlListener *>::~hkArrayBase<hkaAnimationControlListener *>();
template hkRefPtr<hkaAnimationBinding const>::~hkRefPtr<hkaAnimationBinding const>();
template hkaAnimationControlListener *& hkArrayBase<hkaAnimationControlListener *>::operator[](int);
template void hkArrayBase<hkaAnimationControlListener *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkaAnimationControlListener *>::_pushBack(hkMemoryAllocator &, hkaAnimationControlListener *const &);
template void hkArrayBase<hkaAnimationControlListener *>::clear();
template void hkArray<hkaAnimationControlListener *, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkaAnimationControlListener *>::getCapacity() const;
template int hkArrayBase<hkaAnimationControlListener *>::getSize() const;
template int hkArrayBase<hkaAnimationControlListener *>::indexOf(hkaAnimationControlListener *const &, int, int) const;
template void hkArray<hkaAnimationControlListener *, hkContainerHeapAllocator>::pushBack(hkaAnimationControlListener *const &);
template void hkArrayBase<hkaAnimationControlListener *>::removeAt(int);
