// The inline functions and templates of headers that the original's compiler wrote out for hkDataObjectToNative.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkDataObject_Value;

#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/serialize/data/hkdataobject.h"
#include "havok/common/serialize/data/util/hkdataobjecttonative.h"
#include "havok/source/common/base/container/array/hkarray.h"

template char * hkMemoryAllocator::_blockAlloc<char>(int);
template signed char * hkMemoryAllocator::_bufAlloc<signed char>(int &);
template char ** hkMemoryAllocator::_bufAlloc<char *>(int &);
template void ** hkMemoryAllocator::_bufAlloc<void *>(int &);
template hkVariant * hkMemoryAllocator::_bufAlloc<hkVariant>(int &);
template hkBool * hkMemoryAllocator::_bufAlloc<hkBool>(int &);
template hkHalf * hkMemoryAllocator::_bufAlloc<hkHalf>(int &);
template hkStringPtr * hkMemoryAllocator::_bufAlloc<hkStringPtr>(int &);
template __int64 * hkMemoryAllocator::_bufAlloc<__int64>(int &);
template void hkArrayUtil::construct<hkDataObjectToNative::Alloc>(hkDataObjectToNative::Alloc *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkDataObjectToNative::PointerInfo>(hkDataObjectToNative::PointerInfo *, int, hkTrait::TraitBool<0>);
template char * hkMemHeapBlockAlloc<char>(int);
template signed char * hkMemHeapBufAlloc<signed char>(int &);
template char * hkMemHeapBufAlloc<char>(int &);
template unsigned char * hkMemHeapBufAlloc<unsigned char>(int &);
template short * hkMemHeapBufAlloc<short>(int &);
template unsigned short * hkMemHeapBufAlloc<unsigned short>(int &);
template int * hkMemHeapBufAlloc<int>(int &);
template unsigned int * hkMemHeapBufAlloc<unsigned int>(int &);
template float * hkMemHeapBufAlloc<float>(int &);
template char ** hkMemHeapBufAlloc<char *>(int &);
template void ** hkMemHeapBufAlloc<void *>(int &);
template hkVariant * hkMemHeapBufAlloc<hkVariant>(int &);
template hkBool * hkMemHeapBufAlloc<hkBool>(int &);
template hkHalf * hkMemHeapBufAlloc<hkHalf>(int &);
template hkStringPtr * hkMemHeapBufAlloc<hkStringPtr>(int &);
template __int64 * hkMemHeapBufAlloc<__int64>(int &);
template unsigned __int64 * hkMemHeapBufAlloc<unsigned __int64>(int &);
template hkDataObjectToNative::Alloc & hkArrayBase<hkDataObjectToNative::Alloc>::_expandOne(hkMemoryAllocator &);
template hkDataObjectToNative::PointerInfo & hkArrayBase<hkDataObjectToNative::PointerInfo>::_expandOne(hkMemoryAllocator &);
template hkDataObjectToNative::Alloc & hkArray<hkDataObjectToNative::Alloc, hkContainerTempAllocator>::expandOne();
template hkDataObjectToNative::PointerInfo & hkArray<hkDataObjectToNative::PointerInfo, hkContainerTempAllocator>::expandOne();
