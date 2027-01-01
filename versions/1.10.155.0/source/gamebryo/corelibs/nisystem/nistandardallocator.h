#pragma once
#include "gamebryo/corelibs/nisystem/niallocator.h"
#include "gamebryo/corelibs/nisystem/nimemorydefines.h"

class NiSmallObjectAllocator;

class NiStandardAllocator : public NiAllocator {
public:
    virtual void * Allocate(unsigned __int64 & stSizeInBytes, unsigned __int64 & stAlignment, NiMemEventType eEventType, bool bProvideAccurateSizeOnDeallocate, const char * pcFile, int iLine, const char * pcFunction);
    virtual void Deallocate(void * pvMemory, NiMemEventType eEventType, unsigned __int64 stSizeInBytes);
    virtual void * Reallocate(void * pvMemory, unsigned __int64 & stSizeInBytes, unsigned __int64 & stAlignment, NiMemEventType eEventType, bool bProvideAccurateSizeOnDeallocate, unsigned __int64 stSizeCurrent, const char * pcFile, int iLine, const char * pcFunction);
    virtual void * AllocateExternal(unsigned __int64 & stSizeInBytes, unsigned __int64 & stAlignment, NiMemEventType eEventType, bool bProvideAccurateSizeOnDeallocate, const char * pcFile, int iLine, const char * pcFunction);
    virtual void DeallocateExternal(void * pvMemory, NiMemEventType eEventType, unsigned __int64 stSizeInBytes);
    virtual void * ReallocateExternal(void * pvMemory, unsigned __int64 & stSizeInBytes, unsigned __int64 & stAlignment, NiMemEventType eEventType, bool bProvideAccurateSizeOnDeallocate, unsigned __int64 stSizeCurrent, const char * pcFile, int iLine, const char * pcFunction);
    virtual void Initialize();
    virtual void Shutdown();
    virtual bool VerifyAddress(const void *);
    static NiSmallObjectAllocator * GetSmallAllocator();
protected:
    static unsigned __int64 GetSizeFromAddress(void * pMemory);
    static void SetSizeToAddress(void * pMemory, unsigned __int64 stSize);
    static NiSmallObjectAllocator * ms_pkSmallAlloc;
};
