// The inline functions and templates of headers that the original's compiler wrote out for hkRemoteObjectProcess.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkRemoteObjectProcess;

#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/visualize/process/hkremoteobjectprocess.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/serialize/util/hkserializeutil.h"

template void hkArrayUtil::constructWithCopy<hkRemoteObjectServerSideListener *>(hkRemoteObjectServerSideListener **, int, hkRemoteObjectServerSideListener *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkRemoteObjectServerSideListener *>(hkRemoteObjectServerSideListener **, int, hkTrait::TraitBool<1>);
template hkArray<hkRemoteObjectServerSideListener *, hkContainerHeapAllocator>::hkArray<hkRemoteObjectServerSideListener *, hkContainerHeapAllocator>();
template hkArrayBase<hkRemoteObjectServerSideListener *>::hkArrayBase<hkRemoteObjectServerSideListener *>();
template hkArray<hkRemoteObjectServerSideListener *, hkContainerHeapAllocator>::~hkArray<hkRemoteObjectServerSideListener *, hkContainerHeapAllocator>();
template hkArrayBase<hkRemoteObjectServerSideListener *>::~hkArrayBase<hkRemoteObjectServerSideListener *>();
template hkBool hkEnum<hkSerializeUtil::ErrorDetails::ErrorID, int>::operator!=(hkSerializeUtil::ErrorDetails::ErrorID) const;
template hkRemoteObjectServerSideListener *& hkArrayBase<hkRemoteObjectServerSideListener *>::operator[](int);
template void hkArrayBase<hkRemoteObjectServerSideListener *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkRemoteObjectServerSideListener *>::_pushBack(hkMemoryAllocator &, hkRemoteObjectServerSideListener *const &);
template void hkArrayBase<hkRemoteObjectServerSideListener *>::clear();
template void hkArray<hkRemoteObjectServerSideListener *, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkRemoteObjectServerSideListener *>::getCapacity() const;
template int hkArrayBase<hkRemoteObjectServerSideListener *>::getSize() const;
template int hkArrayBase<hkRemoteObjectServerSideListener *>::indexOf(hkRemoteObjectServerSideListener *const &, int, int) const;
template void hkArray<hkRemoteObjectServerSideListener *, hkContainerHeapAllocator>::pushBack(hkRemoteObjectServerSideListener *const &);
template void hkArrayBase<hkRemoteObjectServerSideListener *>::removeAt(int);
