// The inline functions and templates of headers that the original's compiler wrote out for hkInspectProcess.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkInspectProcess;
class __declspec(dllexport) hkVisualDebugger;
class __declspec(dllexport) hkIArchive;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/system/io/iarchive/hkiarchive.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/visualize/hkvisualdebugger.h"
#include "havok/common/visualize/process/hkinspectprocess.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/system/io/reader/hkstreamreader.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template void hkArrayUtil::construct<hkInspectProcess::ObjectPair>(hkInspectProcess::ObjectPair *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkInspectProcess::ObjectPair>(hkInspectProcess::ObjectPair *, int, hkTrait::TraitBool<0>);
template hkArray<unsigned short, hkContainerHeapAllocator>::hkArray(int);
template hkArray<hkInspectProcess::ObjectPair, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkInspectProcess::ObjectPair>::hkArrayBase();
template hkArray<hkInspectProcess::ObjectPair, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkInspectProcess::ObjectPair>::~hkArrayBase();
template hkInspectProcess::ObjectPair & hkArrayBase<hkInspectProcess::ObjectPair>::operator[](int);
template hkVisualDebuggerTrackedObject const & hkArrayBase<hkVisualDebuggerTrackedObject>::operator[](int) const;
template void hkArrayBase<hkInspectProcess::ObjectPair>::_clearAndDeallocate(hkMemoryAllocator &);
template hkInspectProcess::ObjectPair & hkArrayBase<hkInspectProcess::ObjectPair>::_expandOne(hkMemoryAllocator &);
template void hkArrayBase<unsigned short>::_setDataUnchecked(unsigned short *, int, int);
template void hkArrayBase<hkInspectProcess::ObjectPair>::clear();
template void hkPointerMap<void const *, hkClass const *, hkContainerHeapAllocator>::clear();
template void hkArray<hkInspectProcess::ObjectPair, hkContainerHeapAllocator>::clearAndDeallocate();
template hkInspectProcess::ObjectPair & hkArray<hkInspectProcess::ObjectPair, hkContainerHeapAllocator>::expandOne();
template int hkArrayBase<hkInspectProcess::ObjectPair>::getCapacity() const;
template int hkArrayBase<hkInspectProcess::ObjectPair>::getSize() const;
template struct Emit<const hkArray<hkVisualDebuggerTrackedObject, hkContainerHeapAllocator> & (hkVisualDebugger::*)() const, &hkVisualDebugger::getTrackedObjects>;
template void hkArrayBase<hkInspectProcess::ObjectPair>::removeAt(int);
