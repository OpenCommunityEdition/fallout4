// The inline functions and templates of headers that the original's compiler wrote out for hkVisualDebugger.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkStopwatch;
class __declspec(dllexport) hkServerProcessHandler;
class __declspec(dllexport) hkVisualDebugger;
class __declspec(dllexport) hkRemoteObjectProcess;
class __declspec(dllexport) hkSocket;

#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/system/io/socket/hksocket.h"
#include "havok/common/base/system/io/writer/hkstreamwriter.h"
#include "havok/common/base/system/stopwatch/hkstopwatch.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/visualize/hkprocess.h"
#include "havok/common/visualize/hkprocesscontext.h"
#include "havok/common/visualize/hkserverprocesshandler.h"
#include "havok/common/visualize/hkvisualdebugger.h"
#include "havok/common/visualize/process/hkremoteobjectprocess.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
float (*phkMath_fabs)(const float) = &hkMath::fabs;
template void hkArrayUtil::construct<hkVisualDebuggerClient>(hkVisualDebuggerClient *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkVisualDebuggerTrackedObject>(hkVisualDebuggerTrackedObject *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithArray<hkProcess *>(hkProcess **, int, hkProcess *const *, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<void (*)(void *, hkClass const *, hkBool, unsigned __int64, void *)>(void (**)(void *, hkClass const *, hkBool, unsigned __int64, void *), int, void (*const &)(void *, hkClass const *, hkBool, unsigned __int64, void *), hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkProcessContext *>(hkProcessContext **, int, hkProcessContext *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<void (*)(void *, hkClass const *, hkBool, unsigned __int64, void *)>(void (**)(void *, hkClass const *, hkBool, unsigned __int64, void *), int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkProcess *>(hkProcess **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkProcessContext *>(hkProcessContext **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkVisualDebuggerClient>(hkVisualDebuggerClient *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkVisualDebuggerTrackedObject>(hkVisualDebuggerTrackedObject *, int, hkTrait::TraitBool<0>);
template hkArray<void (*)(void *, hkClass const *, hkBool, unsigned __int64, void *), hkContainerHeapAllocator>::hkArray();
template hkArray<hkProcess *, hkContainerHeapAllocator>::hkArray();
template hkArray<hkProcessContext *, hkContainerHeapAllocator>::hkArray();
template hkArray<hkVisualDebuggerClient, hkContainerHeapAllocator>::hkArray();
template hkArray<hkVisualDebuggerTrackedObject, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<void (*)(void *, hkClass const *, hkBool, unsigned __int64, void *)>::hkArrayBase();
template hkArrayBase<hkProcess *>::hkArrayBase();
template hkArrayBase<hkProcessContext *>::hkArrayBase();
template hkArrayBase<hkVisualDebuggerClient>::hkArrayBase();
template hkArrayBase<hkVisualDebuggerTrackedObject>::hkArrayBase();
template hkRefPtr<hkStreamWriter>::hkRefPtr(hkRefNew<hkStreamWriter>);
template hkArray<void (*)(void *, hkClass const *, hkBool, unsigned __int64, void *), hkContainerHeapAllocator>::~hkArray();
template hkArray<hkProcess *, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkProcessContext *, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkVisualDebuggerClient, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkVisualDebuggerTrackedObject, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<void (*)(void *, hkClass const *, hkBool, unsigned __int64, void *)>::~hkArrayBase();
template hkArrayBase<hkProcess *>::~hkArrayBase();
template hkArrayBase<hkProcessContext *>::~hkArrayBase();
template hkArrayBase<hkVisualDebuggerClient>::~hkArrayBase();
template hkArrayBase<hkVisualDebuggerTrackedObject>::~hkArrayBase();
template hkProcess *& hkArrayBase<hkProcess *>::operator[](int);
template hkProcessContext *& hkArrayBase<hkProcessContext *>::operator[](int);
template hkProcessContext *const & hkArrayBase<hkProcessContext *>::operator[](int) const;
template hkVisualDebuggerClient & hkArrayBase<hkVisualDebuggerClient>::operator[](int);
template hkVisualDebuggerClient const & hkArrayBase<hkVisualDebuggerClient>::operator[](int) const;
template hkVisualDebuggerTrackedObject & hkArrayBase<hkVisualDebuggerTrackedObject>::operator[](int);
template void hkArrayBase<void (*)(void *, hkClass const *, hkBool, unsigned __int64, void *)>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkProcess *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkProcessContext *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkVisualDebuggerClient>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkVisualDebuggerTrackedObject>::_clearAndDeallocate(hkMemoryAllocator &);
template hkVisualDebuggerClient * hkArrayBase<hkVisualDebuggerClient>::_expandBy(hkMemoryAllocator &, int);
template hkVisualDebuggerTrackedObject & hkArrayBase<hkVisualDebuggerTrackedObject>::_expandOne(hkMemoryAllocator &);
template hkStringPtr & hkArrayBase<hkStringPtr>::_expandOne(hkMemoryAllocator &);
template void hkArrayBase<hkProcess *>::_insertAt(hkMemoryAllocator &, int, hkProcess *const *, int);
template void hkArrayBase<void (*)(void *, hkClass const *, hkBool, unsigned __int64, void *)>::_pushBack(hkMemoryAllocator &, void (*const &)(void *, hkClass const *, hkBool, unsigned __int64, void *));
template void hkArrayBase<hkProcessContext *>::_pushBack(hkMemoryAllocator &, hkProcessContext *const &);
template hkResult hkArrayBase<hkProcess *>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkVisualDebuggerClient>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkProcess *>::_spliceInto(hkMemoryAllocator &, int, int, hkProcess *const *, int);
template hkVisualDebuggerClient & hkArrayBase<hkVisualDebuggerClient>::back();
template hkProcess *const * hkArrayBase<hkProcess *>::begin() const;
template void hkArrayBase<void (*)(void *, hkClass const *, hkBool, unsigned __int64, void *)>::clear();
template void hkArrayBase<hkProcess *>::clear();
template void hkArrayBase<hkProcessContext *>::clear();
template void hkArrayBase<hkVisualDebuggerClient>::clear();
template void hkArrayBase<hkVisualDebuggerTrackedObject>::clear();
template void hkArray<void (*)(void *, hkClass const *, hkBool, unsigned __int64, void *), hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkProcess *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkProcessContext *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkVisualDebuggerClient, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkVisualDebuggerTrackedObject, hkContainerHeapAllocator>::clearAndDeallocate();
template hkVisualDebuggerClient * hkArray<hkVisualDebuggerClient, hkContainerHeapAllocator>::expandBy(int);
template hkVisualDebuggerTrackedObject & hkArray<hkVisualDebuggerTrackedObject, hkContainerHeapAllocator>::expandOne();
template hkStringPtr & hkArray<hkStringPtr, hkContainerHeapAllocator>::expandOne();
template int hkArrayBase<void (*)(void *, hkClass const *, hkBool, unsigned __int64, void *)>::getCapacity() const;
template int hkArrayBase<hkProcess *>::getCapacity() const;
template int hkArrayBase<hkProcessContext *>::getCapacity() const;
template int hkArrayBase<hkVisualDebuggerClient>::getCapacity() const;
template int hkArrayBase<hkVisualDebuggerTrackedObject>::getCapacity() const;
template struct Emit<const hkArray<hkProcess *, hkContainerHeapAllocator> & (hkServerProcessHandler::*)() const, &hkServerProcessHandler::getProcessList>;
template int hkArrayBase<void (*)(void *, hkClass const *, hkBool, unsigned __int64, void *)>::getSize() const;
template int hkArrayBase<hkProcess *>::getSize() const;
template int hkArrayBase<hkProcessContext *>::getSize() const;
template int hkArrayBase<hkVisualDebuggerClient>::getSize() const;
template int hkArrayBase<hkVisualDebuggerTrackedObject>::getSize() const;
template int hkArrayBase<void (*)(void *, hkClass const *, hkBool, unsigned __int64, void *)>::indexOf(void (*const &)(void *, hkClass const *, hkBool, unsigned __int64, void *), int, int) const;
template int hkArrayBase<hkProcessContext *>::indexOf(hkProcessContext *const &, int, int) const;
template int hkArrayBase<hkStringPtr>::indexOf(hkStringPtr const &, int, int) const;
template void hkArray<hkProcess *, hkContainerHeapAllocator>::insertAt(int, hkProcess *const *, int);
template void hkArray<void (*)(void *, hkClass const *, hkBool, unsigned __int64, void *), hkContainerHeapAllocator>::pushBack(void (*const &)(void *, hkClass const *, hkBool, unsigned __int64, void *));
template void hkArray<hkProcessContext *, hkContainerHeapAllocator>::pushBack(hkProcessContext *const &);
template void hkArrayBase<void (*)(void *, hkClass const *, hkBool, unsigned __int64, void *)>::removeAt(int);
template void hkArrayBase<void *>::removeAt(int);
template void hkArrayBase<hkVisualDebuggerClient>::removeAt(int);
template void hkArrayBase<hkVisualDebuggerTrackedObject>::removeAt(int);
template void hkArrayBase<hkProcessContext *>::removeAtAndCopy(int);
template void hkArrayBase<hkStringPtr>::removeAtAndCopy(int);
