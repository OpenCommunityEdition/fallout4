#pragma once
#include "gamebryo/corelibs/nisystem/nimemorydefines.h"

class NiAllocator {
public:
    virtual ~NiAllocator();
    virtual void * Allocate(unsigned __int64 &, unsigned __int64 &, NiMemEventType, bool, const char *, int, const char *) = 0;
    virtual void Deallocate(void *, NiMemEventType, unsigned __int64) = 0;
    virtual void * Reallocate(void *, unsigned __int64 &, unsigned __int64 &, NiMemEventType, bool, unsigned __int64, const char *, int, const char *) = 0;
    virtual void * AllocateExternal(unsigned __int64 &, unsigned __int64 &, NiMemEventType, bool, const char *, int, const char *) = 0;
    virtual void DeallocateExternal(void *, NiMemEventType, unsigned __int64) = 0;
    virtual void * ReallocateExternal(void *, unsigned __int64 &, unsigned __int64 &, NiMemEventType, bool, unsigned __int64, const char *, int, const char *) = 0;
    virtual void Initialize() = 0;
    virtual void Shutdown() = 0;
    virtual bool VerifyAddress(const void *) = 0;
};
