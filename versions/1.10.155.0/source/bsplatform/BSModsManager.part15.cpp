#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <functional>
#include <utility>

// @f4 0x14257f970
// BSPlatform::BSModsManager::FollowAsync   bsmodsmanager.cpp:1327
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_14257f980 {
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* DAT_14303b330[];
extern void* DAT_143038348[];
extern void* DAT_14303b1d0[];
extern void* DAT_14303b1e0[];
extern const char DAT_14303b5b0[];
}

extern bool BSPlatform_BSBNetAccountManager_IsLoggedIn(const void* acctMgr, bool flag);
extern void BSPlatform_BSModsManager_OnFollow();
extern void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool aligned);
extern void bnet_AsyncOperationProxy_ctor(void* dstOp, void* srcOp);
extern void BSFixedString_ctor(void* str);
extern bool BSPlatform_BSBethesdaPlatform_AddRequest(void* platform, uint64_t reqId, void* req);
extern void BSPlatform_BSBNetLogger_SubmitRequestForLogging(uint64_t reqId, const char* name);
extern void impl_Observer_Release(void* op);

namespace BSPlatform {

enum BNetResult : int32_t { kOk = 0 };
typedef std::function<void(BNetResult, uint64_t)> Func_14257f980;

struct AsyncOp_14257f980 {
    uint64_t raw[3];
    uint64_t uiRequestId;
    AsyncOp_14257f980() {}
    AsyncOp_14257f980(const AsyncOp_14257f980& o) { bnet_AsyncOperationProxy_ctor(this, (void*)&o); }
    ~AsyncOp_14257f980() { impl_Observer_Release(this); }
};

struct CallbackSub_14257f980 {
    uint64_t m00;
    uint8_t m08;
    CallbackSub_14257f980() : m00(0), m08(0) {}
};

struct BaseCallback_14257f980 {
    void* volatile vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint64_t m18;
    int32_t m20;
    int32_t m24;
    uint64_t pad28;
    CallbackSub_14257f980 s1;
    uint8_t pad40[0x200];
    CallbackSub_14257f980 s2;
    uint8_t pad250[0x1f8];

    BaseCallback_14257f980()
        : m08((uint64_t)-1), m10(0), m18(0), m20(-1), m24(-1), s1(), s2() {}
    ~BaseCallback_14257f980() { vtbl = DAT_143038348; }
};

struct CallbackBind_14257f980 : public BaseCallback_14257f980 {
    void* pObj;
    void (*pHandler)();
    CallbackBind_14257f980(void* obj, void (*handler)()) : BaseCallback_14257f980() {
        vtbl = DAT_14303b330; pObj = obj; pHandler = handler;
    }
};

struct BSFixedString_14257f980 {
    const char* pData;
    BSFixedString_14257f980() { BSFixedString_ctor(this); }
};

struct BSAsyncRequestBase_14257f980 {
    void* vtbl;
    AsyncOp_14257f980 kOp;
    int64_t iTimestamp;
    BSFixedString_14257f980 kName;
    uint32_t uiFlags;
    uint32_t pad3c;
    BSAsyncRequestBase_14257f980(const AsyncOp_14257f980& arOp)
        : vtbl(DAT_14303b1d0), kOp(arOp), iTimestamp(0), kName(), uiFlags(0) {
        iTimestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase_14257f980() {}
};

struct BSAsyncRequest_14257f980 : public BSAsyncRequestBase_14257f980 {
    Func_14257f980 kCallback;
    __forceinline void* operator new(size_t sz) {
        if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(DAT_1438cc980, sz, 0, false);
    }
    void operator delete(void* p);
    Func_14257f980&& SetVtbl(Func_14257f980&& arCb) { vtbl = DAT_14303b1e0; return std::move(arCb); }
    BSAsyncRequest_14257f980(const AsyncOp_14257f980& arOp, Func_14257f980&& arCb)
        : BSAsyncRequestBase_14257f980(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct Platform_14257f980 { uint8_t pad00[0x0a]; uint8_t bInitialized; };
struct AccountMgr_14257f980 { uint8_t pad00[0x10]; void* pSession; void* GetSession() const { return pSession; } };
struct Manager_14257f980 {
    Platform_14257f980* pPlatform;
    AccountMgr_14257f980* pAccountMgr;
    uint64_t SubmitAsync(const char* apContentId, Func_14257f980 aCallback);
};

} // namespace BSPlatform

extern BSPlatform::AsyncOp_14257f980 bnet_Ugc_Follow(void* session, const char* apStr, const BSPlatform::BaseCallback_14257f980& cb);

namespace BSPlatform {

// Submits an asynchronous platform request and registers its completion callback.
// src: PC_PDB_2019 0x14257f980
uint64_t Manager_14257f980::SubmitAsync(const char* apContentId, Func_14257f980 aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (pPlatform && pPlatform->bInitialized && pAccountMgr && BSPlatform_BSBNetAccountManager_IsLoggedIn(pAccountMgr, true) && apContentId && *apContentId) {
        AsyncOp_14257f980 op = bnet_Ugc_Follow(pAccountMgr->GetSession(), apContentId, CallbackBind_14257f980(this, BSPlatform_BSModsManager_OnFollow));
        uiReqId = op.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest_14257f980* pReq = new BSAsyncRequest_14257f980(op, std::move(aCallback));
            BSPlatform_BSBethesdaPlatform_AddRequest(pPlatform, uiReqId, pReq);
            BSPlatform_BSBNetLogger_SubmitRequestForLogging(uiReqId, DAT_14303b5b0);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace f4m_14257f980
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x14257fca0
// BSPlatform::BSModsManager::UnfollowAsync   bsmodsmanager.cpp:1435
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_14257fcb0 {
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* DAT_14303b330[];
extern void* DAT_143038348[];
extern void* DAT_14303b1d0[];
extern void* DAT_14303b1e0[];
extern const char DAT_14303b5c8[];
}

extern bool BSPlatform_BSBNetAccountManager_IsLoggedIn(const void* acctMgr, bool flag);
extern void BSPlatform_BSModsManager_OnUnfollow();
extern void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool aligned);
extern void bnet_AsyncOperationProxy_ctor(void* dstOp, void* srcOp);
extern void BSFixedString_ctor(void* str);
extern bool BSPlatform_BSBethesdaPlatform_AddRequest(void* platform, uint64_t reqId, void* req);
extern void BSPlatform_BSBNetLogger_SubmitRequestForLogging(uint64_t reqId, const char* name);
extern void impl_Observer_Release(void* op);

namespace BSPlatform {

enum BNetResult : int32_t { kOk = 0 };
typedef std::function<void(BNetResult, uint64_t)> Func_14257fcb0;

struct AsyncOp_14257fcb0 {
    uint64_t raw[3];
    uint64_t uiRequestId;
    AsyncOp_14257fcb0() {}
    AsyncOp_14257fcb0(const AsyncOp_14257fcb0& o) { bnet_AsyncOperationProxy_ctor(this, (void*)&o); }
    ~AsyncOp_14257fcb0() { impl_Observer_Release(this); }
};

struct CallbackSub_14257fcb0 {
    uint64_t m00;
    uint8_t m08;
    CallbackSub_14257fcb0() : m00(0), m08(0) {}
};

struct BaseCallback_14257fcb0 {
    void* volatile vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint64_t m18;
    int32_t m20;
    int32_t m24;
    uint64_t pad28;
    CallbackSub_14257fcb0 s1;
    uint8_t pad40[0x200];
    CallbackSub_14257fcb0 s2;
    uint8_t pad250[0x1f8];

    BaseCallback_14257fcb0()
        : m08((uint64_t)-1), m10(0), m18(0), m20(-1), m24(-1), s1(), s2() {}
    ~BaseCallback_14257fcb0() { vtbl = DAT_143038348; }
};

struct CallbackBind_14257fcb0 : public BaseCallback_14257fcb0 {
    void* pObj;
    void (*pHandler)();
    CallbackBind_14257fcb0(void* obj, void (*handler)()) : BaseCallback_14257fcb0() {
        vtbl = DAT_14303b330; pObj = obj; pHandler = handler;
    }
};

struct BSFixedString_14257fcb0 {
    const char* pData;
    BSFixedString_14257fcb0() { BSFixedString_ctor(this); }
};

struct BSAsyncRequestBase_14257fcb0 {
    void* vtbl;
    AsyncOp_14257fcb0 kOp;
    int64_t iTimestamp;
    BSFixedString_14257fcb0 kName;
    uint32_t uiFlags;
    uint32_t pad3c;
    BSAsyncRequestBase_14257fcb0(const AsyncOp_14257fcb0& arOp)
        : vtbl(DAT_14303b1d0), kOp(arOp), iTimestamp(0), kName(), uiFlags(0) {
        iTimestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase_14257fcb0() {}
};

struct BSAsyncRequest_14257fcb0 : public BSAsyncRequestBase_14257fcb0 {
    Func_14257fcb0 kCallback;
    __forceinline void* operator new(size_t sz) {
        if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(DAT_1438cc980, sz, 0, false);
    }
    void operator delete(void* p);
    Func_14257fcb0&& SetVtbl(Func_14257fcb0&& arCb) { vtbl = DAT_14303b1e0; return std::move(arCb); }
    BSAsyncRequest_14257fcb0(const AsyncOp_14257fcb0& arOp, Func_14257fcb0&& arCb)
        : BSAsyncRequestBase_14257fcb0(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct Platform_14257fcb0 { uint8_t pad00[0x0a]; uint8_t bInitialized; };
struct AccountMgr_14257fcb0 { uint8_t pad00[0x10]; void* pSession; void* GetSession() const { return pSession; } };
struct Manager_14257fcb0 {
    Platform_14257fcb0* pPlatform;
    AccountMgr_14257fcb0* pAccountMgr;
    uint64_t SubmitAsync(const char* apContentId, Func_14257fcb0 aCallback);
};

} // namespace BSPlatform

extern BSPlatform::AsyncOp_14257fcb0 bnet_Ugc_Unfollow(void* session, const char* apStr, const BSPlatform::BaseCallback_14257fcb0& cb);

namespace BSPlatform {

// Submits an asynchronous platform request and registers its completion callback.
// src: PC_PDB_2019 0x14257fcb0
uint64_t Manager_14257fcb0::SubmitAsync(const char* apContentId, Func_14257fcb0 aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (pPlatform && pPlatform->bInitialized && pAccountMgr && BSPlatform_BSBNetAccountManager_IsLoggedIn(pAccountMgr, true) && apContentId && *apContentId) {
        AsyncOp_14257fcb0 op = bnet_Ugc_Unfollow(pAccountMgr->GetSession(), apContentId, CallbackBind_14257fcb0(this, BSPlatform_BSModsManager_OnUnfollow));
        uiReqId = op.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest_14257fcb0* pReq = new BSAsyncRequest_14257fcb0(op, std::move(aCallback));
            BSPlatform_BSBethesdaPlatform_AddRequest(pPlatform, uiReqId, pReq);
            BSPlatform_BSBNetLogger_SubmitRequestForLogging(uiReqId, DAT_14303b5c8);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace f4m_14257fcb0
#pragma pop_macro("_VARIADIC_MAX")
