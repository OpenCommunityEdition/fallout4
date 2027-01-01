// The inline functions and templates of headers that the original's compiler wrote out for hknpVehicleViewer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/physics/physics/extensions/actions/hknpactionmanager.h"
#include "havok/physics/physics/extensions/vehicle/hknpvehicleinstance.h"
#include "havok/source/common/base/container/array/hkarray.h"
#endif

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
template void hkArrayUtil::constructWithCopy<hknpVehicleInstance *>(hknpVehicleInstance **, int, hknpVehicleInstance *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hknpVehicleInstance *>(hknpVehicleInstance **, int, hkTrait::TraitBool<1>);
template void hkReferencedObject::removeReferences<hknpVehicleInstance>(hknpVehicleInstance const *const *, int, int);
template hkArray<hknpVehicleInstance *, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hknpVehicleInstance *>::hkArrayBase();
template hkArray<hknpVehicleInstance *, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hknpVehicleInstance *>::~hkArrayBase();
template hknpVehicleInstance *& hkArrayBase<hknpVehicleInstance *>::operator[](int);
template void hkArrayBase<hknpVehicleInstance *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hknpVehicleInstance *>::_pushBack(hkMemoryAllocator &, hknpVehicleInstance *const &);
template hknpVehicleInstance ** hkArrayBase<hknpVehicleInstance *>::begin();
template void hkArrayBase<hknpVehicleInstance *>::clear();
template void hkArray<hknpVehicleInstance *, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hknpVehicleInstance *>::getCapacity() const;
template int hkArrayBase<hknpVehicleInstance *>::getSize() const;
template int hkArrayBase<hknpVehicleInstance *>::indexOf(hknpVehicleInstance *const &, int, int) const;
template void hkArray<hknpVehicleInstance *, hkContainerHeapAllocator>::pushBack(hknpVehicleInstance *const &);
template void hkArrayBase<hknpVehicleInstance *>::removeAt(int);
#endif
