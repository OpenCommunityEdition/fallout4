#pragma once
#include "scaleform/kernel/sf_sysalloc.h"

namespace Scaleform { class SysAlloc; class SysAllocMalloc; }

namespace Scaleform {

class SysAllocMalloc : public Scaleform::SysAllocBase_SingletonSupport<Scaleform::SysAllocMalloc, Scaleform::SysAlloc> {
public:
    SysAllocMalloc() { }
    virtual ~SysAllocMalloc() { }
    virtual void * Alloc(unsigned __int64 size, unsigned __int64 align);
    virtual void Free(void * ptr, unsigned __int64 size, unsigned __int64 align);
    virtual void * Realloc(void * oldPtr, unsigned __int64 oldSize, unsigned __int64 newSize, unsigned __int64 align);
};

}  // namespace Scaleform
