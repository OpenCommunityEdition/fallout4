// The inline functions and templates of headers that the original's compiler wrote out for hknpProcessContext.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpViewerColorScheme;
class __declspec(dllexport) hknpProcessContext;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hksignalslots.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/physics/physics/dynamics/world/hknpworldsignals.h"
#include "havok/physics/physics/extensions/viewers/hknpprocesscontext.h"
#include "havok/physics/physics/extensions/viewers/hknpviewercolorscheme.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkptrandint.h"
#include "havok/source/common/base/types/hksignalslots.h"
#include "havok/source/common/base/types/hksignalslots.hxx"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"

template hkSignal1<hknpWorld *>::Slot::Slot(hkPtrAndInt<hkSlot, unsigned int, 3> &, hknpProcessContext *, char const *);
template void hkArrayUtil::constructWithCopy<hknpProcessContextListener *>(hknpProcessContextListener **, int, hknpProcessContextListener *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hknpWorld *>(hknpWorld **, int, hknpWorld *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hknpProcessContextListener *>(hknpProcessContextListener **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hknpWorld *>(hknpWorld **, int, hkTrait::TraitBool<1>);
template hkSignal1<hknpWorld *>::Slot * hkSignal1<hknpWorld *>::subscribe<hknpProcessContext, void (hknpProcessContext::*)(hknpWorld *)>(hknpProcessContext *, void (hknpProcessContext::*)(hknpWorld *), char const *);
template hkSignal1<hknpWorld *>::MemberSlot<hknpProcessContext, void (hknpProcessContext::*)(hknpWorld *)>::MemberSlot(hkPtrAndInt<hkSlot, unsigned int, 3> &, hknpProcessContext *, void (hknpProcessContext::*)(hknpWorld *), char const *);
template hkArray<hknpProcessContextListener *, hkContainerHeapAllocator>::hkArray();
template hkArray<hknpWorld *, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hknpProcessContextListener *>::hkArrayBase();
template hkArrayBase<hknpWorld *>::hkArrayBase();
template hkSignal1<hknpWorld *>::MemberSlot<hknpProcessContext, void (hknpProcessContext::*)(hknpWorld *)>::~MemberSlot();
template hkArray<hknpProcessContextListener *, hkContainerHeapAllocator>::~hkArray();
template hkArray<hknpWorld *, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hknpProcessContextListener *>::~hkArrayBase();
template hkArrayBase<hknpWorld *>::~hkArrayBase();
template void * hkSignal1<hknpWorld *>::MemberSlot<hknpProcessContext, void (hknpProcessContext::*)(hknpWorld *)>::operator new(unsigned __int64);
template void hkSignal1<hknpWorld *>::MemberSlot<hknpProcessContext, void (hknpProcessContext::*)(hknpWorld *)>::operator delete(void *, unsigned __int64);
template hknpProcessContextListener *& hkArrayBase<hknpProcessContextListener *>::operator[](int);
template hknpWorld *& hkArrayBase<hknpWorld *>::operator[](int);
template void hkArrayBase<hknpProcessContextListener *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hknpWorld *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hknpProcessContextListener *>::_pushBack(hkMemoryAllocator &, hknpProcessContextListener *const &);
template void hkArrayBase<hknpWorld *>::_pushBack(hkMemoryAllocator &, hknpWorld *const &);
template void hkSignal1<hknpWorld *>::MemberSlot<hknpProcessContext, void (hknpProcessContext::*)(hknpWorld *)>::call(hknpWorld *);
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
