#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <functional>
#include <utility>

// @f4 0x14257efa0
// BSPlatform::BSModsManager::DownloadImageAsync   bsmodsmanager.cpp:986
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_14257efb0 {
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern void* DAT_14303b1d0[];
extern void* DAT_14303b1e0[];
extern const char DAT_14303b560[];
}
extern bool BSPlatform_BSBNetAccountManager_IsLoggedIn(const void* acctMgr, bool flag);
extern void BSPlatform_BSModsManager_OnDownloadImage();
extern void* op_new(size_t size);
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

typedef std::function<void(BNetResult, uint64_t)> Fn_14257efb0;

struct AsyncOp_14257efb0 {
    uint64_t raw[3];
    uint64_t uiRequestId;
    AsyncOp_14257efb0() {}
    AsyncOp_14257efb0(const AsyncOp_14257efb0& o) { bnet_AsyncOperationProxy_ctor(this, (void*)&o); }
    ~AsyncOp_14257efb0() { impl_Observer_Release(this); }
};

struct CallbackSub_14257efb0 {
    uint64_t m00;
    uint8_t m08;
    CallbackSub_14257efb0() : m00(0), m08(0) {}
};

struct BaseCallback_14257efb0 {
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    void* m18;
    void (*m20)(void*);
    void* m28;
    int32_t m30;
    int32_t m34;
    uint64_t pad38;
    CallbackSub_14257efb0 s1;
    uint8_t pad48[0x200];
    CallbackSub_14257efb0 s2;
    uint8_t pad258[0x1f8];

    BaseCallback_14257efb0()
        : m08((uint64_t)-1), m10(0), m18(0), m20(0), m28(0), m30(-1), m34(-1), s1(), s2() {}
    virtual ~BaseCallback_14257efb0() { }
};

struct MidCallback_14257efb0 : public BaseCallback_14257efb0 {
    virtual ~MidCallback_14257efb0() {
        if (m20) {
            m20(m18);
        }
        m18 = 0;
    }
};

struct CallbackBind_14257efb0 : public MidCallback_14257efb0 {
    void* pObj;
    void (*pHandler)();
    CallbackBind_14257efb0(void* obj, void (*handler)()) : MidCallback_14257efb0() {
        pObj = obj;
        pHandler = handler;
    }
};

struct BSFixedString_14257efb0 {
    const char* pData;
    BSFixedString_14257efb0() { BSFixedString_ctor(this); }
};

struct BSAsyncRequestBase_14257efb0 {
    void* vtbl;
    AsyncOp_14257efb0 kOp;
    int64_t iTimestamp;
    BSFixedString_14257efb0 kName;
    uint32_t uiFlags;
    uint32_t pad3c;
    BSAsyncRequestBase_14257efb0(const AsyncOp_14257efb0& arOp)
        : vtbl(DAT_14303b1d0), kOp(arOp), iTimestamp(0), kName(), uiFlags(0) {
        iTimestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase_14257efb0() {}
};

struct BSAsyncRequest_14257efb0 : public BSAsyncRequestBase_14257efb0 {
    Fn_14257efb0 kCallback;
    __forceinline void* operator new(size_t sz) { return op_new(sz); }
    void operator delete(void* p);
    Fn_14257efb0&& SetVtbl(Fn_14257efb0&& arCb) { vtbl = DAT_14303b1e0; return std::move(arCb); }
    BSAsyncRequest_14257efb0(const AsyncOp_14257efb0& arOp, Fn_14257efb0&& arCb)
        : BSAsyncRequestBase_14257efb0(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct Platform_14257efb0 { uint8_t pad00[0x0a]; uint8_t bInitialized; };

} // namespace BSPlatform

typedef BSPlatform::CallbackBind_14257efb0 CallbackBind_t;
typedef BSPlatform::Fn_14257efb0 Fn_t;
extern BSPlatform::AsyncOp_14257efb0 bnet_Ugc_DownloadPreview(void* sess, const char* url, size_t sz1, uint8_t* buf, size_t sz2, const BSPlatform::BaseCallback_14257efb0& cb);

namespace BSPlatform {

struct AccountMgr_14257efb0 { uint8_t pad00[0x10]; void* pSession; void* GetSession() const { return pSession; } };
struct BSModsManager {
    Platform_14257efb0* pPlatform;
    AccountMgr_14257efb0* pAccountMgr;
    uint64_t DownloadImageAsync(const char* apUrl, uint8_t* apBuf, size_t aBufSize, Fn_t aCallback);
};

// Submits DownloadImageAsync request and registers its completion callback.
// src: PC_PDB_2019 0x14257efb0
uint64_t BSModsManager::DownloadImageAsync(const char* apUrl, uint8_t* apBuf, size_t aBufSize, Fn_t aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (pPlatform && pPlatform->bInitialized && pAccountMgr && BSPlatform_BSBNetAccountManager_IsLoggedIn(pAccountMgr, true) && apUrl && *apUrl && apBuf && aBufSize) {
        AsyncOp_14257efb0 op = bnet_Ugc_DownloadPreview(pAccountMgr->GetSession(), apUrl, aBufSize, apBuf, aBufSize, CallbackBind_t(this, (void(*)())BSPlatform_BSModsManager_OnDownloadImage));
        uiReqId = op.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest_14257efb0* pReq = new BSAsyncRequest_14257efb0(op, std::move(aCallback));
            BSPlatform_BSBethesdaPlatform_AddRequest(pPlatform, uiReqId, pReq);
            BSPlatform_BSBNetLogger_SubmitRequestForLogging(uiReqId, DAT_14303b560);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace f4m_14257efb0
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x14257f310
// BSPlatform::BSModsManager::SubscribeAsync   bsmodsmanager.cpp:1111
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_14257f320 {
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* DAT_14303b330[];
extern void* DAT_143038348[];
extern void* DAT_14303b1d0[];
extern void* DAT_14303b1e0[];
extern const char DAT_14303b580[];
}

extern bool BSPlatform_BSBNetAccountManager_IsLoggedIn(const void* acctMgr, bool flag);
extern void BSPlatform_BSModsManager_OnSubscribe();
extern void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool aligned);
extern void bnet_AsyncOperationProxy_ctor(void* dstOp, void* srcOp);
extern void BSFixedString_ctor(void* str);
extern bool BSPlatform_BSBethesdaPlatform_AddRequest(void* platform, uint64_t reqId, void* req);
extern void BSPlatform_BSBNetLogger_SubmitRequestForLogging(uint64_t reqId, const char* name);
extern void impl_Observer_Release(void* op);

namespace BSPlatform {

enum BNetResult : int32_t { kOk = 0 };
typedef std::function<void(BNetResult, uint64_t)> Func_14257f320;

struct AsyncOp_14257f320 {
    uint64_t raw[3];
    uint64_t uiRequestId;
    AsyncOp_14257f320() {}
    AsyncOp_14257f320(const AsyncOp_14257f320& o) { bnet_AsyncOperationProxy_ctor(this, (void*)&o); }
    ~AsyncOp_14257f320() { impl_Observer_Release(this); }
};

struct CallbackSub_14257f320 {
    uint64_t m00;
    uint8_t m08;
    CallbackSub_14257f320() : m00(0), m08(0) {}
};

struct BaseCallback_14257f320 {
    void* volatile vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint64_t m18;
    int32_t m20;
    int32_t m24;
    uint64_t pad28;
    CallbackSub_14257f320 s1;
    uint8_t pad40[0x200];
    CallbackSub_14257f320 s2;
    uint8_t pad250[0x1f8];

    BaseCallback_14257f320()
        : m08((uint64_t)-1), m10(0), m18(0), m20(-1), m24(-1), s1(), s2() {}
    ~BaseCallback_14257f320() { vtbl = DAT_143038348; }
};

struct CallbackBind_14257f320 : public BaseCallback_14257f320 {
    void* pObj;
    void (*pHandler)();
    CallbackBind_14257f320(void* obj, void (*handler)()) : BaseCallback_14257f320() {
        vtbl = DAT_14303b330; pObj = obj; pHandler = handler;
    }
};

struct BSFixedString_14257f320 {
    const char* pData;
    BSFixedString_14257f320() { BSFixedString_ctor(this); }
};

struct BSAsyncRequestBase_14257f320 {
    void* vtbl;
    AsyncOp_14257f320 kOp;
    int64_t iTimestamp;
    BSFixedString_14257f320 kName;
    uint32_t uiFlags;
    uint32_t pad3c;
    BSAsyncRequestBase_14257f320(const AsyncOp_14257f320& arOp)
        : vtbl(DAT_14303b1d0), kOp(arOp), iTimestamp(0), kName(), uiFlags(0) {
        iTimestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase_14257f320() {}
};

struct BSAsyncRequest_14257f320 : public BSAsyncRequestBase_14257f320 {
    Func_14257f320 kCallback;
    __forceinline void* operator new(size_t sz) {
        if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(DAT_1438cc980, sz, 0, false);
    }
    void operator delete(void* p);
    Func_14257f320&& SetVtbl(Func_14257f320&& arCb) { vtbl = DAT_14303b1e0; return std::move(arCb); }
    BSAsyncRequest_14257f320(const AsyncOp_14257f320& arOp, Func_14257f320&& arCb)
        : BSAsyncRequestBase_14257f320(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct Platform_14257f320 { uint8_t pad00[0x0a]; uint8_t bInitialized; };
struct AccountMgr_14257f320 { uint8_t pad00[0x10]; void* pSession; void* GetSession() const { return pSession; } };
struct Manager_14257f320 {
    Platform_14257f320* pPlatform;
    AccountMgr_14257f320* pAccountMgr;
    uint64_t SubmitAsync(const char* apContentId, Func_14257f320 aCallback);
};

} // namespace BSPlatform

extern BSPlatform::AsyncOp_14257f320 bnet_Ugc_Subscribe(void* session, const char* apStr, const BSPlatform::BaseCallback_14257f320& cb);

namespace BSPlatform {

// Submits an asynchronous platform request and registers its completion callback.
// src: PC_PDB_2019 0x14257f320
uint64_t Manager_14257f320::SubmitAsync(const char* apContentId, Func_14257f320 aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (pPlatform && pPlatform->bInitialized && pAccountMgr && BSPlatform_BSBNetAccountManager_IsLoggedIn(pAccountMgr, true) && apContentId && *apContentId) {
        AsyncOp_14257f320 op = bnet_Ugc_Subscribe(pAccountMgr->GetSession(), apContentId, CallbackBind_14257f320(this, BSPlatform_BSModsManager_OnSubscribe));
        uiReqId = op.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest_14257f320* pReq = new BSAsyncRequest_14257f320(op, std::move(aCallback));
            BSPlatform_BSBethesdaPlatform_AddRequest(pPlatform, uiReqId, pReq);
            BSPlatform_BSBNetLogger_SubmitRequestForLogging(uiReqId, DAT_14303b580);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace f4m_14257f320
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x14257f640
// BSPlatform::BSModsManager::UnsubscribeAsync   bsmodsmanager.cpp:1219
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_14257f650 {
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* DAT_14303b330[];
extern void* DAT_143038348[];
extern void* DAT_14303b1d0[];
extern void* DAT_14303b1e0[];
extern const char DAT_14303b598[];
}

extern bool BSPlatform_BSBNetAccountManager_IsLoggedIn(const void* acctMgr, bool flag);
extern void BSPlatform_BSModsManager_OnUnsubscribe();
extern void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool aligned);
extern void bnet_AsyncOperationProxy_ctor(void* dstOp, void* srcOp);
extern void BSFixedString_ctor(void* str);
extern bool BSPlatform_BSBethesdaPlatform_AddRequest(void* platform, uint64_t reqId, void* req);
extern void BSPlatform_BSBNetLogger_SubmitRequestForLogging(uint64_t reqId, const char* name);
extern void impl_Observer_Release(void* op);

namespace BSPlatform {

enum BNetResult : int32_t { kOk = 0 };
typedef std::function<void(BNetResult, uint64_t)> Func_14257f650;

struct AsyncOp_14257f650 {
    uint64_t raw[3];
    uint64_t uiRequestId;
    AsyncOp_14257f650() {}
    AsyncOp_14257f650(const AsyncOp_14257f650& o) { bnet_AsyncOperationProxy_ctor(this, (void*)&o); }
    ~AsyncOp_14257f650() { impl_Observer_Release(this); }
};

struct CallbackSub_14257f650 {
    uint64_t m00;
    uint8_t m08;
    CallbackSub_14257f650() : m00(0), m08(0) {}
};

struct BaseCallback_14257f650 {
    void* volatile vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint64_t m18;
    int32_t m20;
    int32_t m24;
    uint64_t pad28;
    CallbackSub_14257f650 s1;
    uint8_t pad40[0x200];
    CallbackSub_14257f650 s2;
    uint8_t pad250[0x1f8];

    BaseCallback_14257f650()
        : m08((uint64_t)-1), m10(0), m18(0), m20(-1), m24(-1), s1(), s2() {}
    ~BaseCallback_14257f650() { vtbl = DAT_143038348; }
};

struct CallbackBind_14257f650 : public BaseCallback_14257f650 {
    void* pObj;
    void (*pHandler)();
    CallbackBind_14257f650(void* obj, void (*handler)()) : BaseCallback_14257f650() {
        vtbl = DAT_14303b330; pObj = obj; pHandler = handler;
    }
};

struct BSFixedString_14257f650 {
    const char* pData;
    BSFixedString_14257f650() { BSFixedString_ctor(this); }
};

struct BSAsyncRequestBase_14257f650 {
    void* vtbl;
    AsyncOp_14257f650 kOp;
    int64_t iTimestamp;
    BSFixedString_14257f650 kName;
    uint32_t uiFlags;
    uint32_t pad3c;
    BSAsyncRequestBase_14257f650(const AsyncOp_14257f650& arOp)
        : vtbl(DAT_14303b1d0), kOp(arOp), iTimestamp(0), kName(), uiFlags(0) {
        iTimestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase_14257f650() {}
};

struct BSAsyncRequest_14257f650 : public BSAsyncRequestBase_14257f650 {
    Func_14257f650 kCallback;
    __forceinline void* operator new(size_t sz) {
        if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(DAT_1438cc980, sz, 0, false);
    }
    void operator delete(void* p);
    Func_14257f650&& SetVtbl(Func_14257f650&& arCb) { vtbl = DAT_14303b1e0; return std::move(arCb); }
    BSAsyncRequest_14257f650(const AsyncOp_14257f650& arOp, Func_14257f650&& arCb)
        : BSAsyncRequestBase_14257f650(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct Platform_14257f650 { uint8_t pad00[0x0a]; uint8_t bInitialized; };
struct AccountMgr_14257f650 { uint8_t pad00[0x10]; void* pSession; void* GetSession() const { return pSession; } };
struct Manager_14257f650 {
    Platform_14257f650* pPlatform;
    AccountMgr_14257f650* pAccountMgr;
    uint64_t SubmitAsync(const char* apContentId, Func_14257f650 aCallback);
};

} // namespace BSPlatform

extern BSPlatform::AsyncOp_14257f650 bnet_Ugc_Unsubscribe(void* session, const char* apStr, const BSPlatform::BaseCallback_14257f650& cb);

namespace BSPlatform {

// Submits an asynchronous platform request and registers its completion callback.
// src: PC_PDB_2019 0x14257f650
uint64_t Manager_14257f650::SubmitAsync(const char* apContentId, Func_14257f650 aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (pPlatform && pPlatform->bInitialized && pAccountMgr && BSPlatform_BSBNetAccountManager_IsLoggedIn(pAccountMgr, true) && apContentId && *apContentId) {
        AsyncOp_14257f650 op = bnet_Ugc_Unsubscribe(pAccountMgr->GetSession(), apContentId, CallbackBind_14257f650(this, BSPlatform_BSModsManager_OnUnsubscribe));
        uiReqId = op.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest_14257f650* pReq = new BSAsyncRequest_14257f650(op, std::move(aCallback));
            BSPlatform_BSBethesdaPlatform_AddRequest(pPlatform, uiReqId, pReq);
            BSPlatform_BSBNetLogger_SubmitRequestForLogging(uiReqId, DAT_14303b598);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace f4m_14257f650
#pragma pop_macro("_VARIADIC_MAX")
