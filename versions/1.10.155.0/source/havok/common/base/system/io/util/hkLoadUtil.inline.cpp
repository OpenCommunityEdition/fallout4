// The inline functions and templates of headers that the original's compiler wrote out for hkLoadUtil.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/system/io/filesystem/hkfilesystem.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/system/io/filesystem/hkfilesystem.h"
#include "havok/source/common/base/system/io/reader/hkstreamreader.h"
#include "havok/source/common/base/types/hkrefptr.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

int (*phkMath_min2_int_int)(int, int) = &hkMath::min2<int, int>;
template void hkRefPtr<hkStreamReader>::operator=(hkRefPtr<hkStreamReader> const &);
template hkResult hkArrayBase<char>::_trySetSize(hkMemoryAllocator &, int);
template struct Emit<__int64 (hkFileSystem::Entry::*)() const, &hkFileSystem::Entry::getSize>;
