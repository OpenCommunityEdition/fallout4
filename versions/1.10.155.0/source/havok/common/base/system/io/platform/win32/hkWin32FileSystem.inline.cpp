// The inline functions and templates of headers that the original's compiler wrote out for hkWin32FileSystem.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkStringBuf;
namespace hkUtf8 { class __declspec(dllexport) Utf8FromWide; }
namespace hkUtf8 { class __declspec(dllexport) WideFromUtf8; }

#include <new>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/string/hkstringbuf.h"
#include "havok/common/base/container/string/hkutf8.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/system/io/filesystem/hkfilesystem.h"
#include "havok/common/base/system/io/platform/win32/hkwin32filesystem.h"
#include "havok/common/base/system/io/writer/hkstreamwriter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/system/io/filesystem/hkfilesystem.h"
#include "havok/source/common/base/system/io/reader/hkstreamreader.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

template void hkArrayUtil::destruct<wchar_t>(wchar_t *, int, hkTrait::TraitBool<0>);
template hkFlags<hkFileSystem::Entry::FlagValues, unsigned int>::hkFlags(unsigned int);
template hkRefNew<hkFileSystem::Iterator::Impl>::hkRefNew(hkFileSystem::Iterator::Impl *);
template hkRefNew<hkStreamReader>::hkRefNew(hkStreamReader *);
template hkRefNew<hkStreamWriter>::hkRefNew(hkStreamWriter *);
template hkArray<wchar_t, hkContainerTempAllocator>::~hkArray();
template hkArrayBase<wchar_t>::~hkArrayBase();
template char const & hkArrayBase<char>::operator[](int) const;
template void hkArrayBase<wchar_t>::_clearAndDeallocate(hkMemoryAllocator &);
template wchar_t const * hkArrayBase<wchar_t>::begin() const;
template void hkArrayBase<wchar_t>::clear();
template void hkArray<wchar_t, hkContainerTempAllocator>::clearAndDeallocate();
template int hkArrayBase<wchar_t>::getCapacity() const;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, unsigned __int64 a0) { ::new (p) hkFileSystem::TimeStamp(a0); }
#pragma inline_depth()
