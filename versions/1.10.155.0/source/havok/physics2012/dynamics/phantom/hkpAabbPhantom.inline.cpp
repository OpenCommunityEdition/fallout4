// The inline functions and templates of headers that the original's compiler wrote out for hkpAabbPhantom.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <xmmintrin.h>
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/physics2012/collide/agent/query/hkplinearcastcollisioninput.h"
#include "havok/physics2012/dynamics/phantom/hkpaabbphantom.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/properties/hksimpleproperty.h"

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
template hkpPhantomListener ** hkMemoryAllocator::_bufAlloc<hkpPhantomListener *>(int &);
template hkpPhantomOverlapListener ** hkMemoryAllocator::_bufAlloc<hkpPhantomOverlapListener *>(int &);
template void hkMemoryAllocator::_bufFree<hkpPhantomListener *>(void *, int);
template void hkMemoryAllocator::_bufFree<hkpPhantomOverlapListener *>(void *, int);
template void hkArrayUtil::constructWithCopy<hkpCollidable *>(hkpCollidable **, int, hkpCollidable *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkpCollidable *>(hkpCollidable **, int, hkTrait::TraitBool<1>);
template void hkAlgorithm::quickSort<hkpCollidable *, hkpAabbPhantom::OrderByUid>(hkpCollidable **, int, hkpAabbPhantom::OrderByUid);
template hkArray<hkpCollidable *, hkContainerHeapAllocator>::hkArray();
template hkArray<hkpPhantomOverlapListener *, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkpCollidable *>::hkArrayBase();
template hkArrayBase<hkpPhantomOverlapListener *>::hkArrayBase();
template hkArray<hkpCollidable *, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkpCollidable *>::~hkArrayBase();
template hkArray<hkpPhantomListener *, hkContainerHeapAllocator> & hkArray<hkpPhantomListener *, hkContainerHeapAllocator>::operator=(hkArray<hkpPhantomListener *, hkContainerHeapAllocator> const &);
template hkArray<hkpPhantomOverlapListener *, hkContainerHeapAllocator> & hkArray<hkpPhantomOverlapListener *, hkContainerHeapAllocator>::operator=(hkArray<hkpPhantomOverlapListener *, hkContainerHeapAllocator> const &);
template hkpCollidable *& hkArrayBase<hkpCollidable *>::operator[](int);
template hkpCollidable *const & hkArrayBase<hkpCollidable *>::operator[](int) const;
template void hkArrayBase<hkpCollidable *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkpCollidable *>::_pushBack(hkMemoryAllocator &, hkpCollidable *const &);
template hkpCollidable ** hkArrayBase<hkpCollidable *>::begin();
template hkpCollidable *const * hkArrayBase<hkpCollidable *>::begin() const;
template void hkArrayBase<hkpCollidable *>::clear();
template void hkArray<hkpCollidable *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArrayBase<hkpPhantomListener *>::copy(hkpPhantomListener **, hkpPhantomListener *const *, int);
template void hkArrayBase<hkpPhantomOverlapListener *>::copy(hkpPhantomOverlapListener **, hkpPhantomOverlapListener *const *, int);
template hkArrayBase<hkpPhantomListener *> & hkArrayBase<hkpPhantomListener *>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hkpPhantomListener *> const &, hkTrait::TraitBool<1>);
template hkArrayBase<hkpPhantomOverlapListener *> & hkArrayBase<hkpPhantomOverlapListener *>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hkpPhantomOverlapListener *> const &, hkTrait::TraitBool<1>);
template int hkArrayBase<hkpCollidable *>::getCapacity() const;
template int hkArrayBase<hkpCollidable *>::getSize() const;
template int hkArrayBase<hkpCollidable *>::indexOf(hkpCollidable *const &, int, int) const;
template void hkArray<hkpCollidable *, hkContainerHeapAllocator>::pushBack(hkpCollidable *const &);
template void hkArrayBase<hkpCollidable *>::removeAt(int);
