// The inline functions and templates of headers that the original's compiler wrote out for hkServerDebugDisplayHandler.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkServerDebugDisplayHandler;
class __declspec(dllexport) hkMatrix4f;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/visualize/hkserverdebugdisplayhandler.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/visualize/shape/hkdisplaygeometry.h"

int (*phkMath_min2_int_int)(int, int) = &hkMath::min2<int, int>;
template void hkArrayUtil::construct<hkServerDebugDisplayHandler::UnbuiltGeometryInfo>(hkServerDebugDisplayHandler::UnbuiltGeometryInfo *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkServerDebugDisplayHandler::UnbuiltGeometryInfo>(hkServerDebugDisplayHandler::UnbuiltGeometryInfo *, int, hkTrait::TraitBool<0>);
template hkArray<hkDisplayGeometry *, hkContainerHeapAllocator>::hkArray();
template hkArray<hkServerDebugDisplayHandler::UnbuiltGeometryInfo, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkDisplayGeometry *>::hkArrayBase();
template hkArrayBase<hkServerDebugDisplayHandler::UnbuiltGeometryInfo>::hkArrayBase();
template hkArray<hkServerDebugDisplayHandler::UnbuiltGeometryInfo, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkServerDebugDisplayHandler::UnbuiltGeometryInfo>::~hkArrayBase();
template hkDisplayGeometry *const & hkArrayBase<hkDisplayGeometry *>::operator[](int) const;
template hkServerDebugDisplayHandler::UnbuiltGeometryInfo & hkArrayBase<hkServerDebugDisplayHandler::UnbuiltGeometryInfo>::operator[](int);
template hkServerDebugDisplayHandler::UnbuiltGeometryInfo const & hkArrayBase<hkServerDebugDisplayHandler::UnbuiltGeometryInfo>::operator[](int) const;
template void hkArrayBase<hkServerDebugDisplayHandler::UnbuiltGeometryInfo>::_clearAndDeallocate(hkMemoryAllocator &);
template hkServerDebugDisplayHandler::UnbuiltGeometryInfo & hkArrayBase<hkServerDebugDisplayHandler::UnbuiltGeometryInfo>::_expandOne(hkMemoryAllocator &);
template void hkArrayBase<hkServerDebugDisplayHandler::UnbuiltGeometryInfo>::clear();
template void hkArray<hkServerDebugDisplayHandler::UnbuiltGeometryInfo, hkContainerHeapAllocator>::clearAndDeallocate();
template hkServerDebugDisplayHandler::UnbuiltGeometryInfo & hkArray<hkServerDebugDisplayHandler::UnbuiltGeometryInfo, hkContainerHeapAllocator>::expandOne();
template Dummy * hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator>::findKey(unsigned __int64) const;
template Dummy * hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator>::findOrInsertKey(unsigned __int64, int);
template int hkArrayBase<hkServerDebugDisplayHandler::UnbuiltGeometryInfo>::getCapacity() const;
template int hkArrayBase<hkServerDebugDisplayHandler::UnbuiltGeometryInfo>::getSize() const;
template int hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator>::getValue(Dummy *) const;
template void hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator>::remove(Dummy *);
template void hkArrayBase<hkServerDebugDisplayHandler::UnbuiltGeometryInfo>::removeAt(int);
template void hkPointerMap<unsigned __int64, int, hkContainerHeapAllocator>::setValue(Dummy *, int);
