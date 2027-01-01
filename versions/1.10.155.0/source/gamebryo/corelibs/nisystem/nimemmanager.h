#pragma once
#include "gamebryo/corelibs/nisystem/nimemorydefines.h"
#include "gamebryo/corelibs/nisystem/niallocator.h"

class NiAllocator;
class NiMemManager;

class NiMemManager {
public:
    static NiMemManager &Get() { return *ms_pkMemManager; }
    static bool IsInitialized();
    void *Allocate(unsigned __int64 stSizeInBytes, unsigned __int64 stAlignment, NiMemEventType eEventType, bool bProvideAccurateSizeOnDeallocate, const char *pcSourceFile, int iSourceLine, const char *pcFunction);
    void *Reallocate(void *pvMem, unsigned __int64 stSizeInBytes, unsigned __int64 stAlignment, NiMemEventType eEventType, bool bProvideAccurateSizeOnDeallocate, unsigned __int64 stSizeCurrent, const char *pcSourceFile, int iSourceLine, const char *pcFunction);
    void Deallocate(void *pvMem, NiMemEventType eEventType, unsigned __int64 stSizeinBytes);
    void *AllocateExternal(unsigned __int64 stSizeInBytes, unsigned __int64 stAlignment, NiMemEventType eEventType, bool bProvideAccurateSizeOnDeallocate, const char *pcSourceFile, int iSourceLine, const char *pcFunction);
    void *ReallocateExternal(void *pvMem, unsigned __int64 stSizeInBytes, unsigned __int64 stAlignment, NiMemEventType eEventType, bool bProvideAccurateSizeOnDeallocate, unsigned __int64 stSizeCurrent, const char *pcSourceFile, int iSourceLine, const char *pcFunction);
    void DeallocateExternal(void *pvMem, NiMemEventType eEventType, unsigned __int64 stSizeinBytes);
    static void _SDMInit();
    static void _SDMShutdown();
    static bool VerifyAddress(const void *pvMemory);
    static const char *NiMemEventTypeToString(NiMemEventType);
protected:
    NiMemManager(const NiMemManager &);
    NiMemManager() : m_pkAllocator(0) {}
    static NiMemManager *ms_pkMemManager;
    NiAllocator *m_pkAllocator;
};

#include "gamebryo/corelibs/nisystem/nimemmanager.inl"
