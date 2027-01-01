// The inline functions and templates of headers that the original's compiler wrote out for hkbStateMachine.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbEvent;
class __declspec(dllexport) hkbEventBase;
class __declspec(dllexport) hkbEventProperty;

#include "havok/behavior/behavior/statemachine/hkbstatelistener.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/behavior/event/hkbevent.h"
#include "havok/source/behavior/behavior/variables/hkbvariablebindingset.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/types/hkrefptr.h"

template hkbStateListener ** hkMemoryAllocator::_bufAlloc<hkbStateListener *>(int &);
template void hkMemoryAllocator::_bufFree<hkbStateListener *>(void *, int);
template void hkArrayUtil::construct<hkbStateListener *>(hkbStateListener **, int, hkTrait::TraitBool<1>);
template hkbEventProperty const * hkAddByteOffsetConst<hkbEventProperty>(hkbEventProperty const *, __int64);
template void hkMemUtil::memCpyOneAligned<16, 4>(void *, void const *);
template void hkMemUtil::memCpyOneAligned<72, 8>(void *, void const *);
template hkArray<hkbEventProperty, hkContainerHeapAllocator>::hkArray<hkbEventProperty, hkContainerHeapAllocator>();
template hkArrayBase<hkbEventProperty>::hkArrayBase<hkbEventProperty>();
template hkRefPtr<hkbVariableBindingSet>::hkRefPtr(hkRefPtr<hkbVariableBindingSet> const &);
template hkRefPtr<hkbVariableBindingSet>::hkRefPtr<hkbVariableBindingSet>();
template hkArrayBase<hkbEventProperty>::~hkArrayBase<hkbEventProperty>();
template hkRefPtr<hkbVariableBindingSet>::~hkRefPtr<hkbVariableBindingSet>();
template void * hkPointerMap<int, int, hkContainerHeapAllocator>::operator new(unsigned __int64);
template hkArray<hkbStateListener *, hkContainerHeapAllocator> & hkArray<hkbStateListener *, hkContainerHeapAllocator>::operator=(hkArray<hkbStateListener *, hkContainerHeapAllocator> const &);
template hkbEventProperty const & hkArrayBase<hkbEventProperty>::operator[](int) const;
template hkResult hkArrayBase<hkbStateListener *>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<unsigned char>::_reserveExactly(hkMemoryAllocator &, int);
template void hkArrayBase<hkbStateListener *>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hkbStateListener *>::copy(hkbStateListener **, hkbStateListener *const *, int);
template hkArrayBase<hkbStateListener *> & hkArrayBase<hkbStateListener *>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hkbStateListener *> const &, hkTrait::TraitBool<1>);
template int hkArrayBase<hkbEventProperty>::getCapacity() const;
template int hkArrayBase<hkbEventProperty>::getSize() const;
template int hkArrayBase<hkbStateListener *>::indexOf(hkbStateListener *const &, int, int) const;
template hkBool hkArrayBase<unsigned char>::isEmpty() const;
template void hkPointerMap<int, int, hkContainerHeapAllocator>::remove(Dummy *);
template hkResult hkArray<unsigned char, hkContainerHeapAllocator>::reserveExactly(int);
template void hkArray<hkbStateListener *, hkContainerHeapAllocator>::setSize(int);
template hkbVariableBindingSet * hkRefPtr<hkbVariableBindingSet>::val() const;
