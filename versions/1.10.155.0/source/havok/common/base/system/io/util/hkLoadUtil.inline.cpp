// The inline functions and templates of headers that the original's compiler wrote out for hkLoadUtil.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/system/io/reader/hkstreamreader.h"
#include "havok/source/common/base/types/hkrefptr.h"

template void hkRefPtr<hkStreamReader>::operator=(hkRefPtr<hkStreamReader> const &);
template hkResult hkArrayBase<char>::_trySetSize(hkMemoryAllocator &, int);
