// The inline functions and templates of headers that the original's compiler wrote out for hkMonitorStream.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkMonitorStream;

#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/source/common/base/monitor/hkmonitorstream.h"
#include "havok/source/common/base/thread/thread/hkthreadlocaldata.h"

template hkMonitorStream * hkMemoryAllocator::_blockAlloc<hkMonitorStream>(int);
template char * hkMemoryAllocator::_bufAlloc<char>(int &);
template void hkMemoryAllocator::_bufFree<char>(void *, int);
template hkMonitorStream * hkMemDebugBlockAlloc<hkMonitorStream>(int);
template void hkMemDebugBlockFree<hkMonitorStream>(hkMonitorStream *, int);
template char * hkMemDebugBufAlloc<char>(int &);
template void hkMemDebugBufFree<char>(char *, int);
template hkThreadLocalData<hkMonitorStream *>::hkThreadLocalData<hkMonitorStream *>();
template hkThreadLocalData<hkMonitorStream *>::~hkThreadLocalData<hkMonitorStream *>();
template void hkThreadLocalData<hkMonitorStream *>::setData(hkMonitorStream *);
