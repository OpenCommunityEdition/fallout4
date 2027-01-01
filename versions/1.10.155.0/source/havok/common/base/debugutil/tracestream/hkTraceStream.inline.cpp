// The inline functions and templates of headers that the original's compiler wrote out for hkTraceStream.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) hkTraceStream;
#endif

#ifdef BETAVERSION
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/debugutil/tracestream/hktracestream.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/object/hksingleton.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/object/hksingleton.h"
#endif

#ifdef BETAVERSION
template void hkArrayUtil::destruct<hkTraceStream::Title>(hkTraceStream::Title *, int, hkTrait::TraitBool<0>);
template hkArray<hkTraceStream::Title, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkTraceStream::Title>::hkArrayBase();
template hkSingleton<hkTraceStream>::hkSingleton();
template hkArray<hkTraceStream::Title, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkTraceStream::Title>::~hkArrayBase();
template hkTraceStream::Title & hkArrayBase<hkTraceStream::Title>::operator[](int);
template void hkArrayBase<hkTraceStream::Title>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkTraceStream::Title>::clear();
template void hkArray<hkTraceStream::Title, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkTraceStream::Title>::getCapacity() const;
template int hkArrayBase<hkTraceStream::Title>::getSize() const;
#endif
