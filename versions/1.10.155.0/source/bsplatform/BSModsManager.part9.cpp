#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <functional>
#include <utility>

// @f4 0x14257ffe0
// BSPlatform::BSModsManager::RateContentAsync   bsmodsmanager.cpp:1545
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_14257fff0 {
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* DAT_14303b330[];
extern void* DAT_143038348[];
extern void* DAT_14303b1d0[];
extern void* DAT_14303b1e0[];
extern const char DAT_14303b5e0[];
}

extern bool BSPlatform_BSBNetAccountManager_IsLoggedIn(const void* acctMgr, bool flag);
extern void BSPlatform_BSModsManager_OnRateContent();
extern void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool aligned);
extern void bnet_AsyncOperationProxy_ctor(void* dstOp, void* srcOp);
extern void BSFixedString_ctor(void* str);
extern bool BSPlatform_BSBethesdaPlatform_AddRequest(void* platform, uint64_t reqId, void* req);
extern void BSPlatform_BSBNetLogger_SubmitRequestForLogging(uint64_t reqId, const char* name);
extern void impl_Observer_Release(void* op);

namespace BSPlatform {

enum BNetResult : int32_t { kOk = 0 };
typedef std::function<void(BNetResult, uint64_t)> Func_14257fff0;

struct AsyncOp_14257fff0 {
    uint64_t raw[3];
    uint64_t uiRequestId;
    AsyncOp_14257fff0() {}
    AsyncOp_14257fff0(const AsyncOp_14257fff0& o) { bnet_AsyncOperationProxy_ctor(this, (void*)&o); }
    ~AsyncOp_14257fff0() { impl_Observer_Release(this); }
};

struct CallbackSub_14257fff0 {
    uint64_t m00;
    uint8_t m08;
    CallbackSub_14257fff0() : m00(0), m08(0) {}
};

struct BaseCallback_14257fff0 {
    void* volatile vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint64_t m18;
    int32_t m20;
    int32_t m24;
    uint64_t pad28;
    CallbackSub_14257fff0 s1;
    uint8_t pad40[0x200];
    CallbackSub_14257fff0 s2;
    uint8_t pad250[0x1f8];

    BaseCallback_14257fff0()
        : m08((uint64_t)-1), m10(0), m18(0), m20(-1), m24(-1), s1(), s2() {}
    ~BaseCallback_14257fff0() { vtbl = DAT_143038348; }
};

struct CallbackBind_14257fff0 : public BaseCallback_14257fff0 {
    void* pObj;
    void (*pHandler)();
    CallbackBind_14257fff0(void* obj, void (*handler)()) : BaseCallback_14257fff0() {
        vtbl = DAT_14303b330; pObj = obj; pHandler = handler;
    }
};

struct BSFixedString_14257fff0 {
    const char* pData;
    BSFixedString_14257fff0() { BSFixedString_ctor(this); }
};

struct BSAsyncRequestBase_14257fff0 {
    void* vtbl;
    AsyncOp_14257fff0 kOp;
    int64_t iTimestamp;
    BSFixedString_14257fff0 kName;
    uint32_t uiFlags;
    uint32_t pad3c;
    BSAsyncRequestBase_14257fff0(const AsyncOp_14257fff0& arOp)
        : vtbl(DAT_14303b1d0), kOp(arOp), iTimestamp(0), kName(), uiFlags(0) {
        iTimestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase_14257fff0() {}
};

struct BSAsyncRequest_14257fff0 : public BSAsyncRequestBase_14257fff0 {
    Func_14257fff0 kCallback;
    __forceinline void* operator new(size_t sz) {
        if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(DAT_1438cc980, sz, 0, false);
    }
    void operator delete(void* p);
    Func_14257fff0&& SetVtbl(Func_14257fff0&& arCb) { vtbl = DAT_14303b1e0; return std::move(arCb); }
    BSAsyncRequest_14257fff0(const AsyncOp_14257fff0& arOp, Func_14257fff0&& arCb)
        : BSAsyncRequestBase_14257fff0(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct Platform_14257fff0 { uint8_t pad00[0x0a]; uint8_t bInitialized; };
struct AccountMgr_14257fff0 { uint8_t pad00[0x10]; void* pSession; void* GetSession() const { return pSession; } };
struct Manager_14257fff0 {
    Platform_14257fff0* pPlatform;
    AccountMgr_14257fff0* pAccountMgr;
    uint64_t SubmitAsync(const char* apContentId, int32_t aiVal, Func_14257fff0 aCallback);
};

} // namespace BSPlatform

extern BSPlatform::AsyncOp_14257fff0 bnet_Ugc_Rate(void* session, const char* apStr, int32_t aiVal, const BSPlatform::BaseCallback_14257fff0& cb);

namespace BSPlatform {

// Submits an asynchronous platform request and registers its completion callback.
// src: PC_PDB_2019 0x14257fff0
uint64_t Manager_14257fff0::SubmitAsync(const char* apContentId, int32_t aiVal, Func_14257fff0 aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (pPlatform && pPlatform->bInitialized && pAccountMgr && BSPlatform_BSBNetAccountManager_IsLoggedIn(pAccountMgr, true) && apContentId && *apContentId) {
        AsyncOp_14257fff0 op = bnet_Ugc_Rate(pAccountMgr->GetSession(), apContentId, aiVal, CallbackBind_14257fff0(this, BSPlatform_BSModsManager_OnRateContent));
        uiReqId = op.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest_14257fff0* pReq = new BSAsyncRequest_14257fff0(op, std::move(aCallback));
            BSPlatform_BSBethesdaPlatform_AddRequest(pPlatform, uiReqId, pReq);
            BSPlatform_BSBNetLogger_SubmitRequestForLogging(uiReqId, DAT_14303b5e0);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace f4m_14257fff0
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142580350
// BSPlatform::BSModsManager::FlagContentAsync   bsmodsmanager.cpp:1650
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142580360 {
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* DAT_143038348[];
extern void* DAT_14303b1d0[];
extern void* DAT_14303b330[];
extern void* DAT_14303b1e0[];
extern const char DAT_14303b5f0[];
}
extern bool BSPlatform_BSBNetAccountManager_IsLoggedIn(const void* acctMgr, bool flag);
extern void BSPlatform_BSModsManager_OnUnsubscribe();
extern void BSPlatform_BSModsManager_OnFlagContent();
extern void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool aligned);
extern void bnet_AsyncOperationProxy_ctor(void* dstOp, void* srcOp);
extern void BSFixedString_ctor(void* str);
extern bool BSPlatform_BSBethesdaPlatform_AddRequest(void* platform, uint64_t reqId, void* req);
extern void BSPlatform_BSBNetLogger_SubmitRequestForLogging(uint64_t reqId, const char* name);
extern void impl_Observer_Release(void* op);
extern int32_t BSPlatform_GetBDKAbuseType(int32_t eType);

class DynamicMemoryManagementPol;
template <class T, int N, class Alloc> class BSStringT;
class BSTArrayHeapAllocator;
template <class T, class Alloc> class BSTArray;

namespace BSPlatform {

enum BNetResult { kBNetResult_OK = 0 };
class BSUserContent;
class BSEntitlement;
struct BSExternalServerStatusInfo;

typedef std::function<void(BNetResult, uint64_t)> Fn_142580360;

struct AsyncOp_142580360 {
    uint64_t raw[3];
    uint64_t uiRequestId;
    AsyncOp_142580360() {}
    AsyncOp_142580360(const AsyncOp_142580360& o) { bnet_AsyncOperationProxy_ctor(this, (void*)&o); }
    ~AsyncOp_142580360() { impl_Observer_Release(this); }
};

struct CallbackSub_142580360 {
    uint64_t m00;
    uint8_t m08;
    CallbackSub_142580360() : m00(0), m08(0) {}
};

struct BaseCallback_142580360 {
    void* volatile vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint64_t m18;
    int32_t m20;
    int32_t m24;
    uint64_t pad28;
    CallbackSub_142580360 s1;
    uint8_t pad40[0x200];
    CallbackSub_142580360 s2;
    uint8_t pad250[0x1f8];

    BaseCallback_142580360()
        : m08((uint64_t)-1), m10(0), m18(0), m20(-1), m24(-1), s1(), s2() {}
    ~BaseCallback_142580360() { vtbl = DAT_143038348; }
};

struct CallbackBind_142580360 : public BaseCallback_142580360 {
    void* pObj;
    void (*pHandler)();
    CallbackBind_142580360(void* obj, void (*handler)()) : BaseCallback_142580360() {
        vtbl = DAT_14303b330;
        pObj = obj;
        pHandler = handler;
    }
};

struct BSFixedString_142580360 {
    const char* pData;
    BSFixedString_142580360() { BSFixedString_ctor(this); }
};

struct BSAsyncRequestBase_142580360 {
    void* vtbl;
    AsyncOp_142580360 kOp;
    int64_t iTimestamp;
    BSFixedString_142580360 kName;
    uint32_t uiFlags;
    uint32_t pad3c;
    BSAsyncRequestBase_142580360(const AsyncOp_142580360& arOp)
        : vtbl(DAT_14303b1d0), kOp(arOp), iTimestamp(0), kName(), uiFlags(0) {
        iTimestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase_142580360() {}
};

struct BSAsyncRequest_142580360 : public BSAsyncRequestBase_142580360 {
    Fn_142580360 kCallback;
    __forceinline void* operator new(size_t sz) {
        if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(DAT_1438cc980, sz, 0, false);
    }
    void operator delete(void* p);
    Fn_142580360&& SetVtbl(Fn_142580360&& arCb) { vtbl = DAT_14303b1e0; return std::move(arCb); }
    BSAsyncRequest_142580360(const AsyncOp_142580360& arOp, Fn_142580360&& arCb)
        : BSAsyncRequestBase_142580360(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct Platform_142580360 { uint8_t pad00[0x0a]; uint8_t bInitialized; };

} // namespace BSPlatform

typedef BSPlatform::CallbackBind_142580360 CallbackBind_t;
typedef BSPlatform::Fn_142580360 Fn_t;
extern BSPlatform::AsyncOp_142580360 bnet_Ugc_Flag(void* sess, const char* apId, const char* apReason, int32_t eFlag, const BSPlatform::BaseCallback_142580360& cb);

namespace BSPlatform {

struct AccountMgr_142580360 { uint8_t pad00[0x10]; void* pSession; void* GetSession() const { return pSession; } };
struct BSModsManager {
    Platform_142580360* pPlatform;
    AccountMgr_142580360* pAccountMgr;
    uint64_t FlagContentAsync(const char* apId, int32_t eType, const char* apReason, Fn_t aCallback);
};

// Submits FlagContentAsync request and registers its completion callback.
// src: PC_PDB_2019 0x142580360
uint64_t BSModsManager::FlagContentAsync(const char* apId, int32_t eType, const char* apReason, Fn_t aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (pPlatform && pPlatform->bInitialized && pAccountMgr && BSPlatform_BSBNetAccountManager_IsLoggedIn(pAccountMgr, true) && apId && *apId) {
        AsyncOp_142580360 op = bnet_Ugc_Flag(pAccountMgr->GetSession(), apId, apReason, BSPlatform_GetBDKAbuseType(eType), CallbackBind_t(this, (void(*)())BSPlatform_BSModsManager_OnFlagContent));
        uiReqId = op.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest_142580360* pReq = new BSAsyncRequest_142580360(op, std::move(aCallback));
            BSPlatform_BSBethesdaPlatform_AddRequest(pPlatform, uiReqId, pReq);
            BSPlatform_BSBNetLogger_SubmitRequestForLogging(uiReqId, DAT_14303b5f0);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace f4m_142580360
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142581710
// BSPlatform::BSModsManager::GetFeaturedContentListAsync   bsmodsmanager.cpp:2152
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142581720 {
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* DAT_14303b1d0[];
extern void* DAT_14303b678[];
extern const char DAT_14303b748[];
}
extern bool BSPlatform_BSBNetAccountManager_IsLoggedIn(const void* acctMgr, bool flag);
extern void BSPlatform_BSModsManager_OnGetFeaturedContentList();
extern void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool aligned);
extern void bnet_AsyncOperationProxy_ctor(void* dstOp, void* srcOp);
extern void BSFixedString_ctor(void* str);
extern bool BSPlatform_BSBethesdaPlatform_AddRequest(void* platform, uint64_t reqId, void* req);
extern void BSPlatform_BSBNetLogger_SubmitRequestForLogging(uint64_t reqId, const char* name);
extern void impl_Observer_Release(void* op);

class DynamicMemoryManagementPol;
template <class T, int N, class Alloc> class BSStringT;
class BSTArrayHeapAllocator;
template <class T, class Alloc> class BSTArray;

namespace BSPlatform {

enum BNetResult { kBNetResult_OK = 0 };
class BSUserContent;
class BSEntitlement;
struct BSExternalServerStatusInfo;

typedef std::function<void(BNetResult, uint64_t, const BSTArray<BSUserContent, BSTArrayHeapAllocator>&)> Fn_142581720;

struct AsyncOp_142581720 {
    uint64_t raw[3];
    uint64_t uiRequestId;
    AsyncOp_142581720() {}
    AsyncOp_142581720(const AsyncOp_142581720& o) { bnet_AsyncOperationProxy_ctor(this, (void*)&o); }
    ~AsyncOp_142581720() { impl_Observer_Release(this); }
};

struct CallbackSub_142581720 {
    uint64_t m00;
    uint8_t m08;
    CallbackSub_142581720() : m00(0), m08(0) {}
};

struct BaseCallback_142581720 {
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    void* m18;
    void (*m20)(void*);
    void* m28;
    int32_t m30;
    int32_t m34;
    uint64_t pad38;
    CallbackSub_142581720 s1;
    uint8_t pad48[0x200];
    CallbackSub_142581720 s2;
    uint8_t pad258[0x1f8];

    BaseCallback_142581720()
        : m08((uint64_t)-1), m10(0), m18(0), m20(0), m28(0), m30(-1), m34(-1), s1(), s2() {}
    virtual ~BaseCallback_142581720() { }
};

struct MidCallback_142581720 : public BaseCallback_142581720 {
    virtual ~MidCallback_142581720() {
        if (m20) {
            m20(m18);
        }
        m18 = 0;
    }
};

struct CallbackBind_142581720 : public MidCallback_142581720 {
    void* pObj;
    void (*pHandler)();
    CallbackBind_142581720(void* obj, void (*handler)()) : MidCallback_142581720() {
        pObj = obj;
        pHandler = handler;
    }
};

struct BSFixedString_142581720 {
    const char* pData;
    BSFixedString_142581720() { BSFixedString_ctor(this); }
};

struct BSAsyncRequestBase_142581720 {
    void* vtbl;
    AsyncOp_142581720 kOp;
    int64_t iTimestamp;
    BSFixedString_142581720 kName;
    uint32_t uiFlags;
    uint32_t pad3c;
    BSAsyncRequestBase_142581720(const AsyncOp_142581720& arOp)
        : vtbl(DAT_14303b1d0), kOp(arOp), iTimestamp(0), kName(), uiFlags(0) {
        iTimestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase_142581720() {}
};

struct BSAsyncRequest_142581720 : public BSAsyncRequestBase_142581720 {
    Fn_142581720 kCallback;
    __forceinline void* operator new(size_t sz) {
        if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(DAT_1438cc980, sz, 0, false);
    }
    void operator delete(void* p);
    Fn_142581720&& SetVtbl(Fn_142581720&& arCb) { vtbl = DAT_14303b678; return std::move(arCb); }
    BSAsyncRequest_142581720(const AsyncOp_142581720& arOp, Fn_142581720&& arCb)
        : BSAsyncRequestBase_142581720(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct Platform_142581720 { uint8_t pad00[0x0a]; uint8_t bInitialized; };

} // namespace BSPlatform

typedef BSPlatform::CallbackBind_142581720 CallbackBind_t;
typedef BSPlatform::Fn_142581720 Fn_t;
extern BSPlatform::AsyncOp_142581720 bnet_Ugc_ListFeatured(const BSPlatform::BaseCallback_142581720& cb);

namespace BSPlatform {

struct AccountMgr_142581720 { uint8_t pad00[0x10]; void* pSession; void* GetSession() const { return pSession; } };
struct BSModsManager {
    Platform_142581720* pPlatform;
    AccountMgr_142581720* pAccountMgr;
    uint64_t GetFeaturedContentListAsync(Fn_t aCallback);
};

// Submits GetFeaturedContentListAsync request and registers its completion callback.
// src: PC_PDB_2019 0x142581720
uint64_t BSModsManager::GetFeaturedContentListAsync(Fn_t aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (pPlatform && pPlatform->bInitialized && pAccountMgr && BSPlatform_BSBNetAccountManager_IsLoggedIn(pAccountMgr, true)) {
        AsyncOp_142581720 op = bnet_Ugc_ListFeatured(CallbackBind_t(this, (void(*)())BSPlatform_BSModsManager_OnGetFeaturedContentList));
        uiReqId = op.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest_142581720* pReq = new BSAsyncRequest_142581720(op, std::move(aCallback));
            BSPlatform_BSBethesdaPlatform_AddRequest(pPlatform, uiReqId, pReq);
            BSPlatform_BSBNetLogger_SubmitRequestForLogging(uiReqId, DAT_14303b748);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace f4m_142581720
#pragma pop_macro("_VARIADIC_MAX")
