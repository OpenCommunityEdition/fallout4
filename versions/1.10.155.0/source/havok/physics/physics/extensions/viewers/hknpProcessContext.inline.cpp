// The inline functions and templates of headers that the original's compiler wrote out for hknpProcessContext.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) hknpViewerColorScheme;
#endif

#ifdef BETAVERSION
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/physics/physics/extensions/viewers/hknpprocesscontext.h"
#include "havok/physics/physics/extensions/viewers/hknpviewercolorscheme.h"
#include "havok/source/common/base/container/array/hkarray.h"
#endif

#ifdef BETAVERSION
template void hkArrayUtil::constructWithCopy<hknpProcessContextListener *>(hknpProcessContextListener **, int, hknpProcessContextListener *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hknpProcessContextListener *>(hknpProcessContextListener **, int, hkTrait::TraitBool<1>);
template hkArray<hknpProcessContextListener *, hkContainerHeapAllocator>::hkArray<hknpProcessContextListener *, hkContainerHeapAllocator>();
template hkArrayBase<hknpProcessContextListener *>::hkArrayBase<hknpProcessContextListener *>();
template hkArray<hknpProcessContextListener *, hkContainerHeapAllocator>::~hkArray<hknpProcessContextListener *, hkContainerHeapAllocator>();
template hkArrayBase<hknpProcessContextListener *>::~hkArrayBase<hknpProcessContextListener *>();
template hknpProcessContextListener *& hkArrayBase<hknpProcessContextListener *>::operator[](int);
template void hkArrayBase<hknpProcessContextListener *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hknpProcessContextListener *>::_pushBack(hkMemoryAllocator &, hknpProcessContextListener *const &);
template void hkArrayBase<hknpProcessContextListener *>::clear();
template void hkArray<hknpProcessContextListener *, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hknpProcessContextListener *>::getCapacity() const;
template int hkArrayBase<hknpProcessContextListener *>::getSize() const;
template int hkArrayBase<hknpProcessContextListener *>::indexOf(hknpProcessContextListener *const &, int, int) const;
template void hkArray<hknpProcessContextListener *, hkContainerHeapAllocator>::pushBack(hknpProcessContextListener *const &);
template void hkArrayBase<hknpProcessContextListener *>::removeAt(int);
#endif
