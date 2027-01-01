// The inline functions and templates of headers that the original's compiler wrote out for hknpVehicleViewer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpVehicleViewer;

#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hksignalslots.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/physics/physics/extensions/actions/hknpactionmanager.h"
#include "havok/physics/physics/extensions/vehicle/hknpvehicleinstance.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkptrandint.h"
#include "havok/source/common/base/types/hksignalslots.h"
#include "havok/source/common/base/types/hksignalslots.hxx"
#include "havok/source/physics/physics/extensions/actions/hknpaction.h"

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
template hkSignal1<hknpAction *>::Slot::Slot(hkPtrAndInt<hkSlot, unsigned int, 3> &, hknpVehicleViewer *, char const *);
template void hkArrayUtil::constructWithCopy<hknpVehicleInstance *>(hknpVehicleInstance **, int, hknpVehicleInstance *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hknpVehicleInstance *>(hknpVehicleInstance **, int, hkTrait::TraitBool<1>);
template void hkReferencedObject::removeReferences<hknpVehicleInstance>(hknpVehicleInstance const *const *, int, int);
template hkSignal1<hknpAction *>::Slot * hkSignal1<hknpAction *>::subscribe<hknpVehicleViewer, void (hknpVehicleViewer::*)(hknpAction *)>(hknpVehicleViewer *, void (hknpVehicleViewer::*)(hknpAction *), char const *);
template hkSignal1<hknpAction *>::MemberSlot<hknpVehicleViewer, void (hknpVehicleViewer::*)(hknpAction *)>::MemberSlot(hkPtrAndInt<hkSlot, unsigned int, 3> &, hknpVehicleViewer *, void (hknpVehicleViewer::*)(hknpAction *), char const *);
template hkArray<hknpVehicleInstance *, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hknpVehicleInstance *>::hkArrayBase();
template hkSignal1<hknpAction *>::MemberSlot<hknpVehicleViewer, void (hknpVehicleViewer::*)(hknpAction *)>::~MemberSlot();
template hkArray<hknpVehicleInstance *, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hknpVehicleInstance *>::~hkArrayBase();
template hkSignal1<hknpAction *>::Slot::~Slot();
template void * hkSignal1<hknpAction *>::MemberSlot<hknpVehicleViewer, void (hknpVehicleViewer::*)(hknpAction *)>::operator new(unsigned __int64);
template void hkSignal1<hknpAction *>::MemberSlot<hknpVehicleViewer, void (hknpVehicleViewer::*)(hknpAction *)>::operator delete(void *, unsigned __int64);
template void hkSignal1<hknpAction *>::Slot::operator delete(void *, unsigned __int64);
template hknpVehicleInstance *& hkArrayBase<hknpVehicleInstance *>::operator[](int);
template void hkArrayBase<hknpVehicleInstance *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hknpVehicleInstance *>::_pushBack(hkMemoryAllocator &, hknpVehicleInstance *const &);
template hknpVehicleInstance ** hkArrayBase<hknpVehicleInstance *>::begin();
template void hkSignal1<hknpAction *>::MemberSlot<hknpVehicleViewer, void (hknpVehicleViewer::*)(hknpAction *)>::call(hknpAction *);
template void hkArrayBase<hknpVehicleInstance *>::clear();
template void hkArray<hknpVehicleInstance *, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hknpVehicleInstance *>::getCapacity() const;
template int hkArrayBase<hknpVehicleInstance *>::getSize() const;
template int hkArrayBase<hknpVehicleInstance *>::indexOf(hknpVehicleInstance *const &, int, int) const;
template void hkArray<hknpVehicleInstance *, hkContainerHeapAllocator>::pushBack(hknpVehicleInstance *const &);
template void hkArrayBase<hknpVehicleInstance *>::removeAt(int);
