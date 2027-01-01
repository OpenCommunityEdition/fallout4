#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <functional>
#include <utility>

// @f4 0x14257e000
// BSPlatform::BSModsManager::GetUGCAsync   bsmodsmanager.cpp:430
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_14257e010 {
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* DAT_14303b1d0[];
extern void* DAT_14303b3f0[];
extern const char DAT_14303b3f8[];
}
extern bool BSPlatform_BSBNetAccountManager_IsLoggedIn(const void* acctMgr, bool flag);
extern void BSPlatform_BSModsManager_OnUnsubscribe();
extern void BSPlatform_BSModsManager_OnGetUGC();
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

typedef std::function<void(BNetResult, uint64_t, const BSUserContent&)> Fn_14257e010;

struct AsyncOp_14257e010 {
    uint64_t raw[3];
    uint64_t uiRequestId;
    AsyncOp_14257e010() {}
    AsyncOp_14257e010(const AsyncOp_14257e010& o) { bnet_AsyncOperationProxy_ctor(this, (void*)&o); }
    ~AsyncOp_14257e010() { impl_Observer_Release(this); }
};

struct CallbackSub_14257e010 {
    uint64_t m00;
    uint8_t m08;
    CallbackSub_14257e010() : m00(0), m08(0) {}
};

struct BaseCallback_14257e010 {
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    void* m18;
    void (*m20)(void*);
    void* m28;
    int32_t m30;
    int32_t m34;
    uint64_t pad38;
    CallbackSub_14257e010 s1;
    uint8_t pad48[0x200];
    CallbackSub_14257e010 s2;
    uint8_t pad258[0x1f8];

    BaseCallback_14257e010()
        : m08((uint64_t)-1), m10(0), m18(0), m20(0), m28(0), m30(-1), m34(-1), s1(), s2() {}
    virtual ~BaseCallback_14257e010() { }
};

struct MidCallback_14257e010 : public BaseCallback_14257e010 {
    virtual ~MidCallback_14257e010() {
        if (m20) {
            m20(m18);
        }
        m18 = 0;
    }
};

struct CallbackBind_14257e010 : public MidCallback_14257e010 {
    void* pObj;
    void (*pHandler)();
    CallbackBind_14257e010(void* obj, void (*handler)()) : MidCallback_14257e010() {
        pObj = obj;
        pHandler = handler;
    }
};

struct BSFixedString_14257e010 {
    const char* pData;
    BSFixedString_14257e010() { BSFixedString_ctor(this); }
};

struct BSAsyncRequestBase_14257e010 {
    void* vtbl;
    AsyncOp_14257e010 kOp;
    int64_t iTimestamp;
    BSFixedString_14257e010 kName;
    uint32_t uiFlags;
    uint32_t pad3c;
    BSAsyncRequestBase_14257e010(const AsyncOp_14257e010& arOp)
        : vtbl(DAT_14303b1d0), kOp(arOp), iTimestamp(0), kName(), uiFlags(0) {
        iTimestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase_14257e010() {}
};

struct BSAsyncRequest_14257e010 : public BSAsyncRequestBase_14257e010 {
    Fn_14257e010 kCallback;
    __forceinline void* operator new(size_t sz) {
        if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(DAT_1438cc980, sz, 0, false);
    }
    void operator delete(void* p);
    Fn_14257e010&& SetVtbl(Fn_14257e010&& arCb) { vtbl = DAT_14303b3f0; return std::move(arCb); }
    BSAsyncRequest_14257e010(const AsyncOp_14257e010& arOp, Fn_14257e010&& arCb)
        : BSAsyncRequestBase_14257e010(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct Platform_14257e010 { uint8_t pad00[0x0a]; uint8_t bInitialized; };

} // namespace BSPlatform

typedef BSPlatform::CallbackBind_14257e010 CallbackBind_t;
typedef BSPlatform::Fn_14257e010 Fn_t;
extern BSPlatform::AsyncOp_14257e010 bnet_Ugc_GetDetailedContent(void* sess, const char* apId, const BSPlatform::BaseCallback_14257e010& cb);

namespace BSPlatform {

struct AccountMgr_14257e010 { uint8_t pad00[0x10]; void* pSession; void* GetSession() const { return pSession; } };
struct BSModsManager {
    Platform_14257e010* pPlatform;
    AccountMgr_14257e010* pAccountMgr;
    uint64_t GetUGCAsync(const char* apId, Fn_t aCallback);
};

// Submits GetUGCAsync request and registers its completion callback.
// src: PC_PDB_2019 0x14257e010
uint64_t BSModsManager::GetUGCAsync(const char* apId, Fn_t aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (pPlatform && pPlatform->bInitialized && pAccountMgr && BSPlatform_BSBNetAccountManager_IsLoggedIn(pAccountMgr, true) && apId && *apId) {
        AsyncOp_14257e010 op = bnet_Ugc_GetDetailedContent(pAccountMgr->GetSession(), apId, CallbackBind_t(this, (void(*)())BSPlatform_BSModsManager_OnGetUGC));
        uiReqId = op.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest_14257e010* pReq = new BSAsyncRequest_14257e010(op, std::move(aCallback));
            BSPlatform_BSBethesdaPlatform_AddRequest(pPlatform, uiReqId, pReq);
            BSPlatform_BSBNetLogger_SubmitRequestForLogging(uiReqId, DAT_14303b3f8);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace f4m_14257e010
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x14257e370
// BSPlatform::BSModsManager::DeleteUGCAsync   bsmodsmanager.cpp:547
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_14257e380 {
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* DAT_14303b330[];
extern void* DAT_143038348[];
extern void* DAT_14303b1d0[];
extern void* DAT_14303b1e0[];
extern const char DAT_14303b418[];
}

extern bool BSPlatform_BSBNetAccountManager_IsLoggedIn(const void* acctMgr, bool flag);
extern void BSPlatform_BSModsManager_OnDeleteUGC();
extern void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool aligned);
extern void bnet_AsyncOperationProxy_ctor(void* dstOp, void* srcOp);
extern void BSFixedString_ctor(void* str);
extern bool BSPlatform_BSBethesdaPlatform_AddRequest(void* platform, uint64_t reqId, void* req);
extern void BSPlatform_BSBNetLogger_SubmitRequestForLogging(uint64_t reqId, const char* name);
extern void impl_Observer_Release(void* op);

namespace BSPlatform {

enum BNetResult : int32_t { kOk = 0 };
typedef std::function<void(BNetResult, uint64_t)> Func_14257e380;

struct AsyncOp_14257e380 {
    uint64_t raw[3];
    uint64_t uiRequestId;
    AsyncOp_14257e380() {}
    AsyncOp_14257e380(const AsyncOp_14257e380& o) { bnet_AsyncOperationProxy_ctor(this, (void*)&o); }
    ~AsyncOp_14257e380() { impl_Observer_Release(this); }
};

struct CallbackSub_14257e380 {
    uint64_t m00;
    uint8_t m08;
    CallbackSub_14257e380() : m00(0), m08(0) {}
};

struct BaseCallback_14257e380 {
    void* volatile vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint64_t m18;
    int32_t m20;
    int32_t m24;
    uint64_t pad28;
    CallbackSub_14257e380 s1;
    uint8_t pad40[0x200];
    CallbackSub_14257e380 s2;
    uint8_t pad250[0x1f8];

    BaseCallback_14257e380()
        : m08((uint64_t)-1), m10(0), m18(0), m20(-1), m24(-1), s1(), s2() {}
    ~BaseCallback_14257e380() { vtbl = DAT_143038348; }
};

struct CallbackBind_14257e380 : public BaseCallback_14257e380 {
    void* pObj;
    void (*pHandler)();
    CallbackBind_14257e380(void* obj, void (*handler)()) : BaseCallback_14257e380() {
        vtbl = DAT_14303b330; pObj = obj; pHandler = handler;
    }
};

struct BSFixedString_14257e380 {
    const char* pData;
    BSFixedString_14257e380() { BSFixedString_ctor(this); }
};

struct BSAsyncRequestBase_14257e380 {
    void* vtbl;
    AsyncOp_14257e380 kOp;
    int64_t iTimestamp;
    BSFixedString_14257e380 kName;
    uint32_t uiFlags;
    uint32_t pad3c;
    BSAsyncRequestBase_14257e380(const AsyncOp_14257e380& arOp)
        : vtbl(DAT_14303b1d0), kOp(arOp), iTimestamp(0), kName(), uiFlags(0) {
        iTimestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase_14257e380() {}
};

struct BSAsyncRequest_14257e380 : public BSAsyncRequestBase_14257e380 {
    Func_14257e380 kCallback;
    __forceinline void* operator new(size_t sz) {
        if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(DAT_1438cc980, sz, 0, false);
    }
    void operator delete(void* p);
    Func_14257e380&& SetVtbl(Func_14257e380&& arCb) { vtbl = DAT_14303b1e0; return std::move(arCb); }
    BSAsyncRequest_14257e380(const AsyncOp_14257e380& arOp, Func_14257e380&& arCb)
        : BSAsyncRequestBase_14257e380(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct Platform_14257e380 { uint8_t pad00[0x0a]; uint8_t bInitialized; };
struct AccountMgr_14257e380 { uint8_t pad00[0x10]; void* pSession; void* GetSession() const { return pSession; } };
struct Manager_14257e380 {
    Platform_14257e380* pPlatform;
    AccountMgr_14257e380* pAccountMgr;
    uint64_t SubmitAsync(const char* apContentId, Func_14257e380 aCallback);
};

} // namespace BSPlatform

extern BSPlatform::AsyncOp_14257e380 bnet_Ugc_Delete(void* session, const char* apStr, const BSPlatform::BaseCallback_14257e380& cb);

namespace BSPlatform {

// Submits an asynchronous platform request and registers its completion callback.
// src: PC_PDB_2019 0x14257e380
uint64_t Manager_14257e380::SubmitAsync(const char* apContentId, Func_14257e380 aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (pPlatform && pPlatform->bInitialized && pAccountMgr && BSPlatform_BSBNetAccountManager_IsLoggedIn(pAccountMgr, true) && apContentId && *apContentId) {
        AsyncOp_14257e380 op = bnet_Ugc_Delete(pAccountMgr->GetSession(), apContentId, CallbackBind_14257e380(this, BSPlatform_BSModsManager_OnDeleteUGC));
        uiReqId = op.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest_14257e380* pReq = new BSAsyncRequest_14257e380(op, std::move(aCallback));
            BSPlatform_BSBethesdaPlatform_AddRequest(pPlatform, uiReqId, pReq);
            BSPlatform_BSBNetLogger_SubmitRequestForLogging(uiReqId, DAT_14303b418);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace f4m_14257e380
#pragma pop_macro("_VARIADIC_MAX")
