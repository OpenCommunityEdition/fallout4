#include "bscore/bsassert.h"
#include "bscore/bscorememory.h"
#include "bscore/bsspinlock.h"
#include "bscore/bsstring.h"

#undef BS_FILE
#define BS_FILE "BSCoreMemory.cpp"
const unsigned __int64 PlatformVirtualAllocLog::uiMaxLogItemsSC = 4096;
const unsigned __int64 PlatformVirtualAllocLog::uiMaxNameLenSC = 64;
BSTStaticHashMap<const void *, PlatformVirtualAllocLog, 4096, BSTScatterTableDefaultHashPolicy> *PlatformVirtualAllocLog::pLogS = nullptr;
BSSpinLock *PlatformVirtualAllocLog::pLockS = nullptr;

namespace {

BSTStaticHashMap<const void *, PlatformVirtualAllocLog, 4096, BSTScatterTableDefaultHashPolicy> logS;

BSSpinLock lockS;

}  // namespace

PlatformVirtualAllocLog::PlatformVirtualAllocLog() : uiReservedSize(0) {
    BSmemset(NameA, 0, sizeof(NameA));
}

PlatformVirtualAllocLog::PlatformVirtualAllocLog(const char *apNameC, unsigned __int64 auiReservedSize) : uiReservedSize(auiReservedSize) {
    BSmemset(NameA, 0, sizeof(NameA));
    if (apNameC)
        BSstrncpy(NameA, apNameC, uiMaxNameLenSC - 1);
}

void PlatformVirtualAllocLog::AddLog(const char *apNameC, const void *apStartAddrC, unsigned __int64 auiReserveSize) {
    if (!pLogS) {
        pLogS = &logS;
        pLockS = &lockS;
    }
    pLockS->Lock(nullptr);
    PlatformVirtualAllocLog reservedAlloc(apNameC, auiReserveSize);
    pLogS->SetAt(apStartAddrC, reservedAlloc);
    pLockS->Unlock();
}

void PlatformVirtualAllocLog::RemoveLog(const void *apStartAddrC) {
    BSASSERT(73, pLockS, "pLockS");
    pLockS->Lock(nullptr);
    bool bremoved = pLogS->Remove(apStartAddrC);
    BSASSERT(77, bremoved, "bremoved");
    pLockS->Unlock();
}
