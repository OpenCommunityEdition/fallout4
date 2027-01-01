#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include <stdlib.h>
#include "BSTArray.h"

// @f4 0x14010b230
// IOManager::PauseIfNotInIOManagerThread   iomanager.h:300
namespace f4m_14010b240 {
uint64_t IOManager_Pause(uint64_t);

uint8_t IOManager_PauseIfNotInIOManagerThread(uint64_t arg1)
{
    const uint32_t callResult1 = static_cast<uint32_t>(GetCurrentThreadId());
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x1420);
    if (!(callResult1 == value2)) {
        IOManager_Pause(arg1);
        return 1;
    }
    return 0;
}
}   // namespace f4m_14010b240

// @f4 0x14010b260
// BSResource::Streamer<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> >::CArgs>,BSResource::EntryDB   bsresourcestreamer.h:653
namespace f4m_14010b270 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_14010b270 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_14010b270 {
    uint64_t uiKey;
    uint8_t pad08[0x10];
    StreamRequest_14010b270* pNextDead;
    uint8_t pad20[0x10];
    StreamRequest_14010b270** ppSlot;
    Entry_14010b270* pEntry;
};

struct LightLock_14010b270 {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock_14010b270 {
    LightLock_14010b270* pLock;
    explicit AutoLightLock_14010b270(LightLock_14010b270& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_14010b270() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct BSFixedString_14010b270 {
    const char* pData;
    BSFixedString_14010b270& operator=(const BSFixedString_14010b270& rhs);
};

struct CArgs_14010b270 {
    uint8_t bFlag;
    BSFixedString_14010b270 str;
};

} // namespace BSResource

extern "C" {
void __fastcall BSResource_Streamer_ConsumeToSchedule(void* streamer, BSResource::StreamRequest_14010b270** appDeadHead);
BSResource::StreamRequest_14010b270* __fastcall BSResource_Streamer_TableFind(void* streamer, const BSResource::Entry_14010b270* entry);
void* __fastcall BSFixedString_op_assign(void* dst, const void* src);
BSResource::StreamRequest_14010b270* __fastcall BSTIntrusiveRBTree_Iterate(BSResource::StreamRequest_14010b270* node);
void __fastcall BSTIntrusiveRBTree_Remove(BSResource::StreamRequest_14010b270* node);
void __fastcall BSResource_Streamer_ReleaseRequestList(void* streamer, BSResource::StreamRequest_14010b270*& arpDeadHead);
}

inline BSResource::BSFixedString_14010b270& BSResource::BSFixedString_14010b270::operator=(const BSResource::BSFixedString_14010b270& rhs) {
    BSFixedString_op_assign(this, &rhs);
    return *this;
}

namespace BSResource {

struct Streamer_14010b270 {
    uint8_t pad00[0x20000];
    StreamRequest_14010b270 aRequests[1];
    uint8_t padMid[0xc03c0];
    CArgs_14010b270 aArgs[8192];
    LightLock_14010b270 kLock;
    uint8_t padLock[0x8c];
    StreamRequest_14010b270* pBestNode;
    StreamRequest_14010b270* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry_14010b270* PopMatchingEntry(const Entry_14010b270* apEntry, CArgs_14010b270& arArgs);
};

// Pops a matching stream request for the given entry from the streamer queue.
// src: PC_PDB_2019 0x14010b270
Entry_14010b270* Streamer_14010b270::PopMatchingEntry(const Entry_14010b270* apEntry, CArgs_14010b270& arArgs) {
    Entry_14010b270* pResult = 0;
    StreamRequest_14010b270* pDeadHead = 0;
    BSResource_Streamer_ConsumeToSchedule(this, &pDeadHead);
    {
        AutoLightLock_14010b270 guard(kLock);
        StreamRequest_14010b270* pReq = BSResource_Streamer_TableFind(this, apEntry);
        if (pReq) {
            pResult = pReq->pEntry;
            arArgs = aArgs[static_cast<uint32_t>(pReq - aRequests)];
            pReq->pEntry = 0;
            if (pReq == pBestNode) {
                pBestNode = BSTIntrusiveRBTree_Iterate(pReq);
            }
            BSTIntrusiveRBTree_Remove(pReq);
            StreamRequest_14010b270** ppSlot = pReq->ppSlot;
            *ppSlot = pSentinel;
            StreamRequest_14010b270* pOld = pDeadHead;
            pReq->ppSlot = 0;
            --uiActiveCount;
            pDeadHead = pReq;
            pReq->pNextDead = pOld;
        }
    }
    BSResource_Streamer_ReleaseRequestList(this, pDeadHead);
    return pResult;
}

} // namespace BSResource
}   // namespace f4m_14010b270

// @f4 0x14010b3b0
// AddCellGrassTask::PostProcess   tes.h:171
namespace f4m_14010b3c0 {
// Does nothing (an empty override or callback).
void AddCellGrassTask_PostProcess()
{
}
}   // namespace f4m_14010b3c0

// @f4 0x14010b670
// SettingT<INIPrefSettingCollection>::QCollection   setting.h:1131
namespace f4m_14010b680 {
extern void* SettingT_pCollection;
void SettingT_InitCollection();

void* SettingT_QCollection()
{
    SettingT_InitCollection();
    return SettingT_pCollection;
}
}   // namespace f4m_14010b680

// @f4 0x14010bd60
// BSSystemUtility::QUserDisengaged   bssystemutility.h:89
namespace f4m_14010bd70 {
struct Object;

struct Object
{
	char pad00[0xe4];
	unsigned char ue4;
};

unsigned char BSSystemUtility_GetUserSignedIn();

unsigned char BSSystemUtility_QUserDisengaged(Object* apThis)
{
	if (apThis->ue4)
	{
	unsigned char r0 = BSSystemUtility_GetUserSignedIn();
	unsigned __int64 v0 = r0;
	if (!(unsigned char)v0)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_14010bd70
