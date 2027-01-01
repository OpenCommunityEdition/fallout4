#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <stdlib.h>
#include <intrin.h>
#include "MemoryManager.h"
#include <functional>
#include <utility>

// @f4 0x142572ad0
// BSPlatform::BSBethesdaPlatform::LoginSteamAsync   bsbethesdaplatform.cpp:435
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142572ae0 {
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(int32_t, uint64_t)> Fn_142572ae0;

} // namespace BSPlatform

typedef BSPlatform::Fn_142572ae0 Fn_t;
extern uint64_t BSPlatform_BSBNetAccountManager_LoginSteamAsync(void* apMgr, void*, uint64_t, Fn_t);

namespace BSPlatform {

struct SubMgr_142572ae0 {
    uint8_t dummy;
};

struct Platform_142572ae0 {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x96];
    SubMgr_142572ae0* pMgr;

    uint64_t LoginSteamAsync(void* apData, uint64_t uSize, Fn_t cb);
};

// Forwards LoginSteamAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142572ae0
uint64_t Platform_142572ae0::LoginSteamAsync(void* apData, uint64_t uSize, Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSBNetAccountManager_LoginSteamAsync(pMgr, apData, uSize, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace f4m_142572ae0
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142572bf0
// BSPlatform::BSBethesdaPlatform::LoginPS4Async   bsbethesdaplatform.cpp:482
namespace f4m_142572c00 {
// src: PDB 1.10.155


namespace BSPlatform
{
enum BNetResult
{
    BNET_RESULT_OK = 0
};

class BSBNetAccountManager;

class BSBethesdaPlatform
{
public:
    uint64_t LoginPS4Async(std::function<void(BNetResult, uint64_t)> callback);

private:
    uint8_t m_unk00[0x09];                    // 0x000
    bool m_bReady;                            // 0x009
    uint8_t m_unk0A[0x96];                    // 0x00A
    BSBNetAccountManager* m_pAccountManager;  // 0x0A0
};

class BSBNetAccountManager
{
public:
    uint64_t LoginPS4Async(std::function<void(BNetResult, uint64_t)> callback);
};

uint64_t BSBethesdaPlatform::LoginPS4Async(std::function<void(BNetResult, uint64_t)> callback)
{
    uint64_t result = (uint64_t)-1;
    if (m_bReady && m_pAccountManager)
        result = m_pAccountManager->LoginPS4Async(callback);
    return result;
}
}  // namespace BSPlatform
}   // namespace f4m_142572c00

// @f4 0x142572cf0
// BSPlatform::BSBethesdaPlatform::LoginXboxOneAsync   bsbethesdaplatform.cpp:529
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142572d00 {
#define _VARIADIC_MAX 10

namespace BSPlatform {

typedef std::function<void(int32_t, uint64_t)> Fn_142572d00;

} // namespace BSPlatform

typedef BSPlatform::Fn_142572d00 Fn_t;
extern uint64_t BSPlatform_BSBNetAccountManager_LoginXboxOneAsync(void* apMgr, Fn_t);

namespace BSPlatform {

struct SubMgr_142572d00 {
    uint8_t dummy;
};

struct Platform_142572d00 {
    uint8_t pad00[9];
    bool bInitialized;
    uint8_t pad0a[0x96];
    SubMgr_142572d00* pMgr;

    uint64_t LoginXboxOneAsync(Fn_t cb);
};

// Forwards LoginXboxOneAsync request to the sub-manager when initialized.
// src: PC_PDB_2019 0x142572d00
uint64_t Platform_142572d00::LoginXboxOneAsync(Fn_t cb) {
    uint64_t uiRet = (uint64_t)-1;
    if (bInitialized && pMgr) {
        uiRet = BSPlatform_BSBNetAccountManager_LoginXboxOneAsync(pMgr, cb);
    }
    return uiRet;
}

} // namespace BSPlatform
}   // namespace f4m_142572d00
#pragma pop_macro("_VARIADIC_MAX")
