#include <string.h>
#include "bscore/memorymanager.h"
#include "gamebryo/corelibs/nisystem/bsniallocator.h"
#include "gamebryo/corelibs/nisystem/nimemorydefines.h"

BSNiAllocator::BSNiAllocator() {}

BSNiAllocator::~BSNiAllocator() {}

void *BSNiAllocator::Allocate(unsigned __int64 &stSizeInBytes, unsigned __int64 &stAlignment, NiMemEventType eEventType,
    bool bProvideAccurateSizeOnDeallocate, const char *pcFile, int iLine, const char *pcFunction) {
    void *pmem;
    if (eEventType == NI_ALIGNEDMALLOC)
        pmem = MemoryManager::Instance().AllocateAligned(stSizeInBytes, stAlignment);
    else
        pmem = MemoryManager::Instance().Allocate(stSizeInBytes);
    ourMemset(pmem, 0, stSizeInBytes);
    return pmem;
}

void BSNiAllocator::Deallocate(void *pvMemory, NiMemEventType eEventType, unsigned __int64 stSizeInBytes) {
    if (eEventType == NI_ALIGNEDFREE)
        MemoryManager::Instance().DeallocateAligned(pvMemory);
    else
        MemoryManager::Instance().Deallocate(pvMemory);
}

void *BSNiAllocator::Reallocate(void *pvMemory, unsigned __int64 &stSizeInBytes, unsigned __int64 &stAlignment,
    NiMemEventType eEventType, bool bProvideAccurateSizeOnDeallocate, unsigned __int64 stSizeCurrent, const char *pcFile, int iLine,
    const char *pcFunction) {
    if (eEventType == NI_ALIGNEDREALLOC)
        return MemoryManager::Instance().ReallocateAligned(pvMemory, stSizeInBytes, stAlignment);
    return MemoryManager::Instance().Reallocate(pvMemory, stSizeInBytes);
}

void *BSNiAllocator::AllocateExternal(unsigned __int64 &stSizeInBytes, unsigned __int64 &stAlignment, NiMemEventType eEventType,
    bool bProvideAccurateSizeOnDeallocate, const char *pcFile, int iLine, const char *pcFunction) {
    void *pmem;
    if (eEventType == NI_EXTERNAL_ALIGNEDMALLOC)
        pmem = MemoryManager::Instance().AllocateAligned(stSizeInBytes, stAlignment);
    else
        pmem = MemoryManager::Instance().Allocate(stSizeInBytes);
    ourMemset(pmem, 0, stSizeInBytes);
    return pmem;
}

void BSNiAllocator::DeallocateExternal(void *pvMemory, NiMemEventType eEventType, unsigned __int64 stSizeInBytes) {
    if (eEventType == NI_EXTERNAL_ALIGNEDFREE)
        MemoryManager::Instance().DeallocateAligned(pvMemory);
    else
        MemoryManager::Instance().Deallocate(pvMemory);
}

void *BSNiAllocator::ReallocateExternal(void *pvMemory, unsigned __int64 &stSizeInBytes, unsigned __int64 &stAlignment,
    NiMemEventType eEventType, bool bProvideAccurateSizeOnDeallocate, unsigned __int64 stSizeCurrent, const char *pcFile, int iLine,
    const char *pcFunction) {
    if (eEventType == NI_EXTERNAL_ALGINEDREALLOC)
        return MemoryManager::Instance().ReallocateAligned(pvMemory, stSizeInBytes, stAlignment);
    return MemoryManager::Instance().Reallocate(pvMemory, stSizeInBytes);
}

void BSNiAllocator::Initialize() {}

void BSNiAllocator::Shutdown() {}

bool BSNiAllocator::VerifyAddress(const void *apBuffer) {
    return true;
}
