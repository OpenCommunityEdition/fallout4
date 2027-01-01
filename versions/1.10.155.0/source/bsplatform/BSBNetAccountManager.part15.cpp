#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <functional>
#include <utility>
#include "BSTArray.h"
#include <chrono>
#include <new>
#include <type_traits>

// @f4 0x1425b5180
// BSPlatform::BSBNetAccountManager::RequestCodeAsync   bsbnetaccountmanager.cpp:1415
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_1425b5190 {
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* DAT_143038348[];
extern void* DAT_14303b1d0[];
extern void* DAT_143045d28[];
extern void* DAT_14303b1e0[];
extern const char DAT_143045d98[];
}
extern bool BSPlatform_BSBNetAccountManager_IsLoggedIn(const void* acctMgr, bool flag);
extern void BSPlatform_BSBNetAccountManager_OnAddFingerprint();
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

typedef std::function<void(BNetResult, uint64_t)> Fn_1425b5190;

struct AsyncOp_1425b5190 {
    uint64_t raw[3];
    uint64_t uiRequestId;
    AsyncOp_1425b5190() {}
    AsyncOp_1425b5190(const AsyncOp_1425b5190& o) { bnet_AsyncOperationProxy_ctor(this, (void*)&o); }
    ~AsyncOp_1425b5190() { impl_Observer_Release(this); }
};

struct CallbackSub_1425b5190 {
    uint64_t m00;
    uint8_t m08;
    CallbackSub_1425b5190() : m00(0), m08(0) {}
};

struct BaseCallback_1425b5190 {
    void* volatile vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint64_t m18;
    int32_t m20;
    int32_t m24;
    uint64_t pad28;
    CallbackSub_1425b5190 s1;
    uint8_t pad40[0x200];
    CallbackSub_1425b5190 s2;
    uint8_t pad250[0x1f8];

    BaseCallback_1425b5190()
        : m08((uint64_t)-1), m10(0), m18(0), m20(-1), m24(-1), s1(), s2() {}
    ~BaseCallback_1425b5190() { vtbl = DAT_143038348; }
};

struct CallbackBind_1425b5190 : public BaseCallback_1425b5190 {
    void* pObj;
    void (*pHandler)();
    CallbackBind_1425b5190(void* obj, void (*handler)()) : BaseCallback_1425b5190() {
        vtbl = DAT_143045d28;
        pObj = obj;
        pHandler = handler;
    }
};

struct BSFixedString_1425b5190 {
    const char* pData;
    BSFixedString_1425b5190() { BSFixedString_ctor(this); }
};

struct BSAsyncRequestBase_1425b5190 {
    void* vtbl;
    AsyncOp_1425b5190 kOp;
    int64_t iTimestamp;
    BSFixedString_1425b5190 kName;
    uint32_t uiFlags;
    uint32_t pad3c;
    BSAsyncRequestBase_1425b5190(const AsyncOp_1425b5190& arOp)
        : vtbl(DAT_14303b1d0), kOp(arOp), iTimestamp(0), kName(), uiFlags(0) {
        iTimestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase_1425b5190() {}
};

struct BSAsyncRequest_1425b5190 : public BSAsyncRequestBase_1425b5190 {
    Fn_1425b5190 kCallback;
    __forceinline void* operator new(size_t sz) {
        if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(DAT_1438cc980, sz, 0, false);
    }
    void operator delete(void* p);
    Fn_1425b5190&& SetVtbl(Fn_1425b5190&& arCb) { vtbl = DAT_14303b1e0; return std::move(arCb); }
    BSAsyncRequest_1425b5190(const AsyncOp_1425b5190& arOp, Fn_1425b5190&& arCb)
        : BSAsyncRequestBase_1425b5190(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct Platform_1425b5190 { uint8_t pad00[0x0a]; uint8_t bInitialized; };

} // namespace BSPlatform

typedef BSPlatform::CallbackBind_1425b5190 CallbackBind_t;
typedef BSPlatform::Fn_1425b5190 Fn_t;
extern BSPlatform::AsyncOp_1425b5190 bnet_Account_AddFingerprint(void* sess, const BSPlatform::BaseCallback_1425b5190& cb);

namespace BSPlatform {

struct BSBNetAccountManager {
    Platform_1425b5190* pPlatform;
    int32_t iEnv;
    uint32_t pad0c;
    void* pSession;
    uint64_t RequestCodeAsync(Fn_t aCallback);
};

// Submits RequestCodeAsync request and registers its completion callback.
// src: PC_PDB_2019 0x1425b5190
uint64_t BSBNetAccountManager::RequestCodeAsync(Fn_t aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (BSPlatform_BSBNetAccountManager_IsLoggedIn(this, true)) {
        AsyncOp_1425b5190 op = bnet_Account_AddFingerprint(pSession, CallbackBind_t(this, (void(*)())BSPlatform_BSBNetAccountManager_OnAddFingerprint));
        uiReqId = op.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest_1425b5190* pReq = new BSAsyncRequest_1425b5190(op, std::move(aCallback));
            BSPlatform_BSBethesdaPlatform_AddRequest(pPlatform, uiReqId, pReq);
            BSPlatform_BSBNetLogger_SubmitRequestForLogging(uiReqId, DAT_143045d98);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace f4m_1425b5190
#pragma pop_macro("_VARIADIC_MAX")
