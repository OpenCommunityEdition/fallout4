#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <functional>
#include <utility>
#include "MemoryManager.h"
#include <chrono>
#include <new>
#include <memory>
#include <type_traits>

// @f4 0x1425c4000
// BSPlatform::BSCreationClubManager::IsLoggedIn   bscreationclubmanager.cpp:111
namespace f4m_1425c4010 {
extern "C" bool BSPlatform_BSBNetAccountManager_IsLoggedIn(void* self, uint8_t flag);

struct FUN_14257cca0_Struct {
    uint8_t* unk00;
    void* unk08;
};

extern "C" bool BSPlatform_BSCreationClubManager_IsLoggedIn(FUN_14257cca0_Struct* self)
{
    uint8_t* p = self->unk00;
    if (p != nullptr && p[0xA] != 0) {
        void* q = self->unk08;
        if (q != nullptr && BSPlatform_BSBNetAccountManager_IsLoggedIn(q, 1)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1425c4010

// @f4 0x1425c4150
// BSPlatform::BSCreationClubManager::GetCreationAsync   bscreationclubmanager.cpp:164
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_1425c4160 {
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* DAT_14303b1d0[];
extern void* DAT_143048450[];
}
extern bool BSPlatform_BSBNetAccountManager_IsLoggedIn(const void* acctMgr, bool flag);
extern void BSPlatform_BSCreationClubManager_OnGetCreation();
extern void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool aligned);
extern void bnet_AsyncOperationProxy_ctor(void* dstOp, void* srcOp);
extern void BSFixedString_ctor(void* str);
extern void std_Func_class_Resetm(void* dstFn, void* srcFn);
extern bool BSPlatform_BSBethesdaPlatform_AddRequest(void* platform, uint64_t reqId, void* req);
extern void BSPlatform_BSBNetLogger_SubmitRequestForLogging(uint64_t reqId, const char* name);
extern void impl_Observer_Release(void* op);

namespace BSPlatform {

enum BNetResult { kBNetResult_OK = 0 };
class BSCreation;

typedef std::function<void(BNetResult, uint64_t, const BSCreation&)> Fn_1425c4160;

struct AsyncOp_1425c4160 {
    uint64_t raw[3];
    uint64_t uiRequestId;
    AsyncOp_1425c4160() {}
    AsyncOp_1425c4160(const AsyncOp_1425c4160& o) { bnet_AsyncOperationProxy_ctor(this, (void*)&o); }
    ~AsyncOp_1425c4160() { impl_Observer_Release(this); }
};

struct CallbackSub_1425c4160 {
    uint64_t m00;
    uint8_t m08;
    CallbackSub_1425c4160() : m00(0), m08(0) {}
};

struct BaseCallback_1425c4160 {
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    void* m18;
    void (*m20)(void*);
    void* m28;
    int32_t m30;
    int32_t m34;
    uint64_t pad38;
    CallbackSub_1425c4160 s1;
    uint8_t pad48[0x200];
    CallbackSub_1425c4160 s2;
    uint8_t pad258[0x1f8];

    BaseCallback_1425c4160()
        : m08((uint64_t)-1), m10(0), m18(0), m20(0), m28(0), m30(-1), m34(-1), s1(), s2() {}
    virtual ~BaseCallback_1425c4160() { }
};

struct MidCallback_1425c4160 : public BaseCallback_1425c4160 {
    virtual ~MidCallback_1425c4160() {
        if (m20) {
            m20(m18);
        }
        m18 = 0;
    }
};

struct CallbackBind_1425c4160 : public MidCallback_1425c4160 {
    void* pObj;
    void (*pHandler)();
    CallbackBind_1425c4160(void* obj, void (*handler)()) : MidCallback_1425c4160() {
        pObj = obj;
        pHandler = handler;
    }
};

struct BSFixedString_1425c4160 {
    const char* pData;
    BSFixedString_1425c4160() { BSFixedString_ctor(this); }
};

struct BSAsyncRequestBase_1425c4160 {
    void* vtbl;
    AsyncOp_1425c4160 kOp;
    int64_t iTimestamp;
    BSFixedString_1425c4160 kName;
    uint32_t uiFlags;
    uint32_t pad3c;
    BSAsyncRequestBase_1425c4160(const AsyncOp_1425c4160& arOp)
        : vtbl(DAT_14303b1d0), kOp(arOp), iTimestamp(0), kName(), uiFlags(0) {
        iTimestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase_1425c4160() {}
};

struct BSAsyncRequest_1425c4160 : public BSAsyncRequestBase_1425c4160 {
    Fn_1425c4160 kCallback;
    __forceinline void* operator new(size_t sz) {
        if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(DAT_1438cc980, sz, 0, false);
    }
    void operator delete(void* p);
    Fn_1425c4160&& SetVtbl(Fn_1425c4160&& arCb) { vtbl = DAT_143048450; return std::move(arCb); }
    BSAsyncRequest_1425c4160(const AsyncOp_1425c4160& arOp, Fn_1425c4160&& arCb)
        : BSAsyncRequestBase_1425c4160(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct Platform_1425c4160 { uint8_t pad00[0x0a]; uint8_t bInitialized; };

}

typedef BSPlatform::CallbackBind_1425c4160 CallbackBind_t;
typedef BSPlatform::Fn_1425c4160 Fn_t;
extern BSPlatform::AsyncOp_1425c4160 bnet_Ugc_GetDetailedContent(void* sess, const char* apId, const BSPlatform::BaseCallback_1425c4160& cb);

namespace BSPlatform {

struct AccountMgr_1425c4160 { uint8_t pad00[0x10]; void* pSession; void* GetSession() const { return pSession; } };
struct BSCreationClubManager {
    Platform_1425c4160* pPlatform;
    AccountMgr_1425c4160* pAccountMgr;
    uint64_t BSPlatform_BSCreationClubManager_GetCreationAsync(const char* apId, Fn_t aCallback);
};

uint64_t BSCreationClubManager::BSPlatform_BSCreationClubManager_GetCreationAsync(const char* apId, Fn_t aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (pPlatform && pPlatform->bInitialized && pAccountMgr && BSPlatform_BSBNetAccountManager_IsLoggedIn(pAccountMgr, true) && apId && *apId) {
        AsyncOp_1425c4160 op = bnet_Ugc_GetDetailedContent(pAccountMgr->GetSession(), apId, CallbackBind_t(this, (void(*)())BSPlatform_BSCreationClubManager_OnGetCreation));
        uiReqId = op.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest_1425c4160* pReq = new BSAsyncRequest_1425c4160(op, std::move(aCallback));
            BSPlatform_BSBethesdaPlatform_AddRequest(pPlatform, uiReqId, pReq);
            BSPlatform_BSBNetLogger_SubmitRequestForLogging(uiReqId, "bnet::Ugc::GetDetailedContent");
        }
    }
    return uiReqId;
}

}
}   // namespace f4m_1425c4160
#pragma pop_macro("_VARIADIC_MAX")
