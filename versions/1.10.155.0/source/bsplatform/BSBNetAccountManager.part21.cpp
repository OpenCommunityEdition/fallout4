#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <functional>
#include <utility>
#include "BSTArray.h"
#include <chrono>
#include <new>
#include <type_traits>

// @f4 0x1425b5450
// BSPlatform::BSBNetAccountManager::VerifyCodeAsync   bsbnetaccountmanager.cpp:1511
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_1425b5460 {
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* DAT_143045c38[];
extern void* DAT_143038348[];
extern void* DAT_14303b1d0[];
extern void* DAT_14303b1e0[];
extern const char DAT_143045db8[];
}

extern bool BSPlatform_BSBNetAccountManager_IsLoggedIn(const void* acctMgr, bool flag);
extern void BSPlatform_BSBNetAccountManager_OnVerifyFingerprint();
extern void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool aligned);
extern void bnet_AsyncOperationProxy_ctor(void* dstOp, void* srcOp);
extern void BSFixedString_ctor(void* str);
extern bool BSPlatform_BSBethesdaPlatform_AddRequest(void* platform, uint64_t reqId, void* req);
extern void BSPlatform_BSBNetLogger_SubmitRequestForLogging(uint64_t reqId, const char* name);
extern void impl_Observer_Release(void* op);

namespace BSPlatform {

enum BNetResult : int32_t { kOk = 0 };
typedef std::function<void(BNetResult, uint64_t)> Func_1425b5460;

struct AsyncOp_1425b5460 {
    uint64_t raw[3];
    uint64_t uiRequestId;
    AsyncOp_1425b5460() {}
    AsyncOp_1425b5460(const AsyncOp_1425b5460& o) { bnet_AsyncOperationProxy_ctor(this, (void*)&o); }
    ~AsyncOp_1425b5460() { impl_Observer_Release(this); }
};

struct CallbackSub_1425b5460 {
    uint64_t m00;
    uint8_t m08;
    CallbackSub_1425b5460() : m00(0), m08(0) {}
};

struct BaseCallback_1425b5460 {
    void* volatile vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint64_t m18;
    int32_t m20;
    int32_t m24;
    uint64_t pad28;
    CallbackSub_1425b5460 s1;
    uint8_t pad40[0x200];
    CallbackSub_1425b5460 s2;
    uint8_t pad250[0x1f8];

    BaseCallback_1425b5460()
        : m08((uint64_t)-1), m10(0), m18(0), m20(-1), m24(-1), s1(), s2() {}
    ~BaseCallback_1425b5460() { vtbl = DAT_143038348; }
};

struct CallbackBind_1425b5460 : public BaseCallback_1425b5460 {
    void* pObj;
    void (*pHandler)();
    CallbackBind_1425b5460(void* obj, void (*handler)()) : BaseCallback_1425b5460() {
        vtbl = DAT_143045c38; pObj = obj; pHandler = handler;
    }
};

struct BSFixedString_1425b5460 {
    const char* pData;
    BSFixedString_1425b5460() { BSFixedString_ctor(this); }
};

struct BSAsyncRequestBase_1425b5460 {
    void* vtbl;
    AsyncOp_1425b5460 kOp;
    int64_t iTimestamp;
    BSFixedString_1425b5460 kName;
    uint32_t uiFlags;
    uint32_t pad3c;
    BSAsyncRequestBase_1425b5460(const AsyncOp_1425b5460& arOp)
        : vtbl(DAT_14303b1d0), kOp(arOp), iTimestamp(0), kName(), uiFlags(0) {
        iTimestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase_1425b5460() {}
};

struct BSAsyncRequest_1425b5460 : public BSAsyncRequestBase_1425b5460 {
    Func_1425b5460 kCallback;
    __forceinline void* operator new(size_t sz) {
        if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(DAT_1438cc980, sz, 0, false);
    }
    void operator delete(void* p);
    Func_1425b5460&& SetVtbl(Func_1425b5460&& arCb) { vtbl = DAT_14303b1e0; return std::move(arCb); }
    BSAsyncRequest_1425b5460(const AsyncOp_1425b5460& arOp, Func_1425b5460&& arCb)
        : BSAsyncRequestBase_1425b5460(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct Manager_1425b5460 {
    void* pPlatform;
    uint64_t pad08;
    void* pSession;
    uint64_t SubmitAsync(const char* apStr, Func_1425b5460 aCallback);
};

} // namespace BSPlatform

extern BSPlatform::AsyncOp_1425b5460 bnet_Account_VerifyFingerprint(void* session, const char* apStr, const BSPlatform::BaseCallback_1425b5460& cb);

namespace BSPlatform {

// Submits an asynchronous platform request and registers its completion callback.
// src: PC_PDB_2019 0x1425b5460
uint64_t Manager_1425b5460::SubmitAsync(const char* apStr, Func_1425b5460 aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (BSPlatform_BSBNetAccountManager_IsLoggedIn(this, true) && apStr && *apStr) {
        AsyncOp_1425b5460 op = bnet_Account_VerifyFingerprint(pSession, apStr, CallbackBind_1425b5460(this, BSPlatform_BSBNetAccountManager_OnVerifyFingerprint));
        uiReqId = op.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest_1425b5460* pReq = new BSAsyncRequest_1425b5460(op, std::move(aCallback));
            BSPlatform_BSBethesdaPlatform_AddRequest(pPlatform, uiReqId, pReq);
            BSPlatform_BSBNetLogger_SubmitRequestForLogging(uiReqId, DAT_143045db8);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace f4m_1425b5460
#pragma pop_macro("_VARIADIC_MAX")
