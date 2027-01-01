// The inline functions and templates of headers that the original's compiler wrote out for hkMonitorStream.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkMonitorStream;

#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/monitor/hkmonitorstream.h"
#include "havok/common/base/thread/thread/hkthreadlocaldata.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/monitor/hkmonitorstream.h"
#include "havok/source/common/base/thread/thread/hkthreadlocaldata.h"
#include "havok/source/common/base/types/hkbasetypes.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template hkMonitorStream * hkMemoryAllocator::_blockAlloc<hkMonitorStream>(int);
template char * hkMemoryAllocator::_bufAlloc<char>(int &);
template void hkMemoryAllocator::_bufFree<char>(void *, int);
template hkMonitorStream * hkMemDebugBlockAlloc<hkMonitorStream>(int);
template void hkMemDebugBlockFree<hkMonitorStream>(hkMonitorStream *, int);
template char * hkMemDebugBufAlloc<char>(int &);
template void hkMemDebugBufFree<char>(char *, int);
template hkThreadLocalData<hkMonitorStream *>::hkThreadLocalData();
template hkThreadLocalData<hkMonitorStream *>::~hkThreadLocalData();
template struct EmitConversion<hkPadSpu<char *>, char *>;
template void hkThreadLocalData<hkMonitorStream *>::setData(hkMonitorStream *);
