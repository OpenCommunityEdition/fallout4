// The inline functions and templates of headers that the original's compiler wrote out for hknpCharacterProxy_Events.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/physics/physics/extensions/charactercontrol/proxy/hknpcharacterproxylistener.h"

template void hkArrayUtil::constructWithCopy<hknpCharacterProxyListener *>(hknpCharacterProxyListener **, int, hknpCharacterProxyListener *const &, hkTrait::TraitBool<1>);
template hknpCharacterProxyListener *const & hkArrayBase<hknpCharacterProxyListener *>::operator[](int) const;
template void hkArrayBase<hknpCharacterProxyListener *>::_pushBack(hkMemoryAllocator &, hknpCharacterProxyListener *const &);
template int hkArrayBase<hknpCharacterProxyListener *>::indexOf(hknpCharacterProxyListener *const &, int, int) const;
template hkBool hkArrayBase<hknpCharacterProxyListener *>::isEmpty() const;
template void hkArray<hknpCharacterProxyListener *, hkContainerHeapAllocator>::pushBack(hknpCharacterProxyListener *const &);
template void hkArrayBase<hknpCharacterProxyListener *>::removeAt(int);
