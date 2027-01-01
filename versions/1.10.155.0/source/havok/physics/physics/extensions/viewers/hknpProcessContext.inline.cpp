// The inline functions and templates of headers that the original's compiler wrote out for hknpProcessContext.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) hknpViewerColorScheme;
#endif

#ifdef BETAVERSION
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/physics/physics/dynamics/world/hknpworldsignals.h"
#include "havok/physics/physics/extensions/viewers/hknpprocesscontext.h"
#include "havok/physics/physics/extensions/viewers/hknpviewercolorscheme.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"
#endif

#ifdef BETAVERSION
template void hkArrayUtil::constructWithCopy<hknpProcessContextListener *>(hknpProcessContextListener **, int, hknpProcessContextListener *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hknpWorld *>(hknpWorld **, int, hknpWorld *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hknpProcessContextListener *>(hknpProcessContextListener **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hknpWorld *>(hknpWorld **, int, hkTrait::TraitBool<1>);
template hkArray<hknpProcessContextListener *, hkContainerHeapAllocator>::hkArray();
template hkArray<hknpWorld *, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hknpProcessContextListener *>::hkArrayBase();
template hkArrayBase<hknpWorld *>::hkArrayBase();
template hkArray<hknpProcessContextListener *, hkContainerHeapAllocator>::~hkArray();
template hkArray<hknpWorld *, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hknpProcessContextListener *>::~hkArrayBase();
template hkArrayBase<hknpWorld *>::~hkArrayBase();
template hknpProcessContextListener *& hkArrayBase<hknpProcessContextListener *>::operator[](int);
template hknpWorld *& hkArrayBase<hknpWorld *>::operator[](int);
template void hkArrayBase<hknpProcessContextListener *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hknpWorld *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hknpProcessContextListener *>::_pushBack(hkMemoryAllocator &, hknpProcessContextListener *const &);
template void hkArrayBase<hknpWorld *>::_pushBack(hkMemoryAllocator &, hknpWorld *const &);
template void hkArrayBase<hknpProcessContextListener *>::clear();
template void hkArrayBase<hknpWorld *>::clear();
template void hkArray<hknpProcessContextListener *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hknpWorld *, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hknpProcessContextListener *>::getCapacity() const;
template int hkArrayBase<hknpWorld *>::getCapacity() const;
template int hkArrayBase<hknpProcessContextListener *>::getSize() const;
template int hkArrayBase<hknpWorld *>::getSize() const;
template int hkArrayBase<hknpProcessContextListener *>::indexOf(hknpProcessContextListener *const &, int, int) const;
template int hkArrayBase<hknpWorld *>::indexOf(hknpWorld *const &, int, int) const;
template void hkArray<hknpProcessContextListener *, hkContainerHeapAllocator>::pushBack(hknpProcessContextListener *const &);
template void hkArray<hknpWorld *, hkContainerHeapAllocator>::pushBack(hknpWorld *const &);
template void hkArrayBase<hknpProcessContextListener *>::removeAt(int);
template void hkArrayBase<hknpWorld *>::removeAt(int);
#endif
