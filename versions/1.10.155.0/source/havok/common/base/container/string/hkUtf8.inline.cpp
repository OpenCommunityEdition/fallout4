// The inline functions and templates of headers that the original's compiler wrote out for hkUtf8.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace hkUtf8 { class __declspec(dllexport) Iterator; }

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/string/hkutf8.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::constructWithCopy<wchar_t>(wchar_t *, int, wchar_t const &, hkTrait::TraitBool<0>);
template wchar_t const * hkAddByteOffsetConst<wchar_t>(wchar_t const *, __int64);
template hkArray<wchar_t, hkContainerTempAllocator>::hkArray();
template hkArrayBase<wchar_t>::hkArrayBase();
template void hkArrayBase<wchar_t>::_pushBack(hkMemoryAllocator &, wchar_t const &);
template hkResult hkArrayBase<wchar_t>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<wchar_t>::popBack(int);
template void hkArray<wchar_t, hkContainerTempAllocator>::pushBack(wchar_t const &);
template hkResult hkArray<wchar_t, hkContainerTempAllocator>::reserve(int);
