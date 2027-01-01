#include <string.h>
#include "bscore/memorymanager.h"
#include "bscore/newoverloads.h"
#include "gamebryo/corelibs/nisystem/nimemorydefines.h"
#include "gamebryo/corelibs/nisystem/nismallobjectallocator.h"
#include "gamebryo/corelibs/nisystem/nistandardallocator.h"

void NiStandardAllocator::DeallocateExternal(void *pvMemory, NiMemEventType eEventType, unsigned __int64 stSizeInBytes) {
    if (pvMemory) {
        if (eEventType != NI_EXTERNAL_ALIGNEDFREE)
            ourFree(pvMemory);
        else
            MemoryManager::Instance().DeallocateAligned(pvMemory);
    }
}

void *NiStandardAllocator::ReallocateExternal(void *pvMemory, unsigned __int64 &stSizeInBytes, unsigned __int64 &stAlignment,
    NiMemEventType eEventType, bool bProvideAccurateSizeOnDeallocate, unsigned __int64 stSizeCurrent, const char *pcFile, int iLine,
    const char *pcFunction) {
    void *pmem;
    if (eEventType != NI_EXTERNAL_ALGINEDREALLOC)
        pmem = ourRealloc(pvMemory, stSizeInBytes);
    else
        pmem = ourMemalignRealloc(pvMemory, static_cast<unsigned char>(stAlignment), stSizeInBytes);
    ourMemset(pmem, 0, stSizeInBytes);
    return pmem;
}

bool NiStandardAllocator::VerifyAddress(const void *apBuffer) {
    return true;
}

NiSmallObjectAllocator *NiStandardAllocator::GetSmallAllocator() {
    return ms_pkSmallAlloc;
}
