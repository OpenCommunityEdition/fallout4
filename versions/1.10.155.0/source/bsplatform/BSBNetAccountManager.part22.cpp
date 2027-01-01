#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <functional>
#include <utility>
#include "BSTArray.h"
#include <chrono>
#include <new>
#include <type_traits>

// @f4 0x1425b5f70
// BSPlatform::BSBNetAccountManager::AcceptLegalDocumentAsync   bsbnetaccountmanager.cpp:1786
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_1425b5f80 {
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* DAT_143045c38[];
extern void* DAT_143038348[];
extern void* DAT_14303b1d0[];
extern void* DAT_14303b1e0[];
extern const char DAT_143045eb8[];
}

extern bool BSPlatform_BSBNetAccountManager_IsLoggedIn(const void* acctMgr, bool flag);
extern void BSPlatform_BSBNetAccountManager_OnAcceptLegalDocument();
extern void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool aligned);
extern void bnet_AsyncOperationProxy_ctor(void* dstOp, void* srcOp);
extern void BSFixedString_ctor(void* str);
extern bool BSPlatform_BSBethesdaPlatform_AddRequest(void* platform, uint64_t reqId, void* req);
extern void BSPlatform_BSBNetLogger_SubmitRequestForLogging(uint64_t reqId, const char* name);
extern void impl_Observer_Release(void* op);

namespace BSPlatform {

enum BNetResult : int32_t { kOk = 0 };
typedef std::function<void(BNetResult, uint64_t)> Func_1425b5f80;

struct AsyncOp_1425b5f80 {
    uint64_t raw[3];
    uint64_t uiRequestId;
    AsyncOp_1425b5f80() {}
    AsyncOp_1425b5f80(const AsyncOp_1425b5f80& o) { bnet_AsyncOperationProxy_ctor(this, (void*)&o); }
    ~AsyncOp_1425b5f80() { impl_Observer_Release(this); }
};

struct CallbackSub_1425b5f80 {
    uint64_t m00;
    uint8_t m08;
    CallbackSub_1425b5f80() : m00(0), m08(0) {}
};

struct BaseCallback_1425b5f80 {
    void* volatile vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint64_t m18;
    int32_t m20;
    int32_t m24;
    uint64_t pad28;
    CallbackSub_1425b5f80 s1;
    uint8_t pad40[0x200];
    CallbackSub_1425b5f80 s2;
    uint8_t pad250[0x1f8];

    BaseCallback_1425b5f80()
        : m08((uint64_t)-1), m10(0), m18(0), m20(-1), m24(-1), s1(), s2() {}
    ~BaseCallback_1425b5f80() { vtbl = DAT_143038348; }
};

struct CallbackBind_1425b5f80 : public BaseCallback_1425b5f80 {
    void* pObj;
    void (*pHandler)();
    CallbackBind_1425b5f80(void* obj, void (*handler)()) : BaseCallback_1425b5f80() {
        vtbl = DAT_143045c38; pObj = obj; pHandler = handler;
    }
};

struct BSFixedString_1425b5f80 {
    const char* pData;
    BSFixedString_1425b5f80() { BSFixedString_ctor(this); }
};

struct BSAsyncRequestBase_1425b5f80 {
    void* vtbl;
    AsyncOp_1425b5f80 kOp;
    int64_t iTimestamp;
    BSFixedString_1425b5f80 kName;
    uint32_t uiFlags;
    uint32_t pad3c;
    BSAsyncRequestBase_1425b5f80(const AsyncOp_1425b5f80& arOp)
        : vtbl(DAT_14303b1d0), kOp(arOp), iTimestamp(0), kName(), uiFlags(0) {
        iTimestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase_1425b5f80() {}
};

struct BSAsyncRequest_1425b5f80 : public BSAsyncRequestBase_1425b5f80 {
    Func_1425b5f80 kCallback;
    __forceinline void* operator new(size_t sz) {
        if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(DAT_1438cc980, sz, 0, false);
    }
    void operator delete(void* p);
    Func_1425b5f80&& SetVtbl(Func_1425b5f80&& arCb) { vtbl = DAT_14303b1e0; return std::move(arCb); }
    BSAsyncRequest_1425b5f80(const AsyncOp_1425b5f80& arOp, Func_1425b5f80&& arCb)
        : BSAsyncRequestBase_1425b5f80(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct Manager_1425b5f80 {
    void* pPlatform;
    uint64_t pad08;
    void* pSession;
    uint64_t SubmitAsync(uint32_t auiVal, Func_1425b5f80 aCallback);
};

} // namespace BSPlatform

extern BSPlatform::AsyncOp_1425b5f80 bnet_Legal_AcceptLegalDocument(void* session, uint32_t auiVal, const BSPlatform::BaseCallback_1425b5f80& cb);

namespace BSPlatform {

// Submits an asynchronous platform request and registers its completion callback.
// src: PC_PDB_2019 0x1425b5f80
uint64_t Manager_1425b5f80::SubmitAsync(uint32_t auiVal, Func_1425b5f80 aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (BSPlatform_BSBNetAccountManager_IsLoggedIn(this, false)) {
        AsyncOp_1425b5f80 op = bnet_Legal_AcceptLegalDocument(pSession, auiVal, CallbackBind_1425b5f80(this, BSPlatform_BSBNetAccountManager_OnAcceptLegalDocument));
        uiReqId = op.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest_1425b5f80* pReq = new BSAsyncRequest_1425b5f80(op, std::move(aCallback));
            BSPlatform_BSBethesdaPlatform_AddRequest(pPlatform, uiReqId, pReq);
            BSPlatform_BSBNetLogger_SubmitRequestForLogging(uiReqId, DAT_143045eb8);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace f4m_1425b5f80
#pragma pop_macro("_VARIADIC_MAX")
