#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <functional>
#include <utility>

// @f4 0x1425b3c60
// BSPlatform::BSBNetAccountManager::IsAccountLinkableAsync   bsbnetaccountmanager.cpp:749
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_1425b3c70 {
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* DAT_143045c38[];
extern void* DAT_143038348[];
extern void* DAT_14303b1d0[];
extern void* DAT_14303b1e0[];
extern const char DAT_143045c68[];
}

extern bool BSPlatform_BSBNetAccountManager_IsLoggedIn(const void* acctMgr, bool flag);
extern void BSPlatform_BSBNetAccountManager_OnIsAccountLinkable();
extern void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool aligned);
extern void bnet_AsyncOperationProxy_ctor(void* dstOp, void* srcOp);
extern void BSFixedString_ctor(void* str);
extern bool BSPlatform_BSBethesdaPlatform_AddRequest(void* platform, uint64_t reqId, void* req);
extern void BSPlatform_BSBNetLogger_SubmitRequestForLogging(uint64_t reqId, const char* name);
extern void impl_Observer_Release(void* op);

namespace BSPlatform {

enum BNetResult : int32_t { kOk = 0 };
typedef std::function<void(BNetResult, uint64_t)> Func_1425b3c70;

struct AsyncOp_1425b3c70 {
    uint64_t raw[3];
    uint64_t uiRequestId;
    AsyncOp_1425b3c70() {}
    AsyncOp_1425b3c70(const AsyncOp_1425b3c70& o) { bnet_AsyncOperationProxy_ctor(this, (void*)&o); }
    ~AsyncOp_1425b3c70() { impl_Observer_Release(this); }
};

struct CallbackSub_1425b3c70 {
    uint64_t m00;
    uint8_t m08;
    CallbackSub_1425b3c70() : m00(0), m08(0) {}
};

struct BaseCallback_1425b3c70 {
    void* volatile vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint64_t m18;
    int32_t m20;
    int32_t m24;
    uint64_t pad28;
    CallbackSub_1425b3c70 s1;
    uint8_t pad40[0x200];
    CallbackSub_1425b3c70 s2;
    uint8_t pad250[0x1f8];

    BaseCallback_1425b3c70()
        : m08((uint64_t)-1), m10(0), m18(0), m20(-1), m24(-1), s1(), s2() {}
    ~BaseCallback_1425b3c70() { vtbl = DAT_143038348; }
};

struct CallbackBind_1425b3c70 : public BaseCallback_1425b3c70 {
    void* pObj;
    void (*pHandler)();
    CallbackBind_1425b3c70(void* obj, void (*handler)()) : BaseCallback_1425b3c70() {
        vtbl = DAT_143045c38; pObj = obj; pHandler = handler;
    }
};

struct BSFixedString_1425b3c70 {
    const char* pData;
    BSFixedString_1425b3c70() { BSFixedString_ctor(this); }
};

struct BSAsyncRequestBase_1425b3c70 {
    void* vtbl;
    AsyncOp_1425b3c70 kOp;
    int64_t iTimestamp;
    BSFixedString_1425b3c70 kName;
    uint32_t uiFlags;
    uint32_t pad3c;
    BSAsyncRequestBase_1425b3c70(const AsyncOp_1425b3c70& arOp)
        : vtbl(DAT_14303b1d0), kOp(arOp), iTimestamp(0), kName(), uiFlags(0) {
        iTimestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase_1425b3c70() {}
};

struct BSAsyncRequest_1425b3c70 : public BSAsyncRequestBase_1425b3c70 {
    Func_1425b3c70 kCallback;
    __forceinline void* operator new(size_t sz) {
        if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(DAT_1438cc980, sz, 0, false);
    }
    void operator delete(void* p);
    Func_1425b3c70&& SetVtbl(Func_1425b3c70&& arCb) { vtbl = DAT_14303b1e0; return std::move(arCb); }
    BSAsyncRequest_1425b3c70(const AsyncOp_1425b3c70& arOp, Func_1425b3c70&& arCb)
        : BSAsyncRequestBase_1425b3c70(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct Manager_1425b3c70 {
    void* pPlatform;
    uint64_t pad08;
    void* pSession;
    uint64_t SubmitAsync(Func_1425b3c70 aCallback);
};

} // namespace BSPlatform

extern BSPlatform::AsyncOp_1425b3c70 bnet_Account_IsAccountLinkable(void* session, uint32_t auiType, const BSPlatform::BaseCallback_1425b3c70& cb);

namespace BSPlatform {

// Submits an asynchronous platform request and registers its completion callback.
// src: PC_PDB_2019 0x1425b3c70
uint64_t Manager_1425b3c70::SubmitAsync(Func_1425b3c70 aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (BSPlatform_BSBNetAccountManager_IsLoggedIn(this, true)) {
        AsyncOp_1425b3c70 op = bnet_Account_IsAccountLinkable(pSession, 2, CallbackBind_1425b3c70(this, BSPlatform_BSBNetAccountManager_OnIsAccountLinkable));
        uiReqId = op.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest_1425b3c70* pReq = new BSAsyncRequest_1425b3c70(op, std::move(aCallback));
            BSPlatform_BSBethesdaPlatform_AddRequest(pPlatform, uiReqId, pReq);
            BSPlatform_BSBNetLogger_SubmitRequestForLogging(uiReqId, DAT_143045c68);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace f4m_1425b3c70
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425b3f40
// BSPlatform::BSBNetAccountManager::LinkSteamAsync   bsbnetaccountmanager.cpp:862
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_1425b3f50 {
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern void (*DAT_142c176f8)(void*);
extern void (*DAT_1465a34c0)(void*);
extern void* DAT_14303b1d0[];
extern void* DAT_14303b1e0[];
extern void* DAT_143045aa8[];
extern void* DAT_143045ac0[];
extern const char DAT_143045d00[];
}
extern void* op_new(size_t size);
extern bool BSPlatform_BSBNetAccountManager_IsLoggedIn(const void* acctMgr, bool flag);
extern void BSPlatform_BSBNetAccountManager_OnLinkAccount();
extern void detail_FixedString_ctor(void* dst, const void* src);
extern void bnet_AsyncOperationProxy_ctor(void* dstOp, void* srcOp);
extern void BSFixedString_ctor(void* str);
extern bool BSPlatform_BSBethesdaPlatform_AddRequest(void* platform, uint64_t reqId, void* req);
extern void BSPlatform_BSBNetLogger_SubmitRequestForLogging(uint64_t reqId, const char* name);
extern void impl_Observer_Release(void* op);

namespace BSPlatform {

enum BNetResult { kBNetResult_OK = 0 };
typedef std::function<void(BNetResult, uint64_t)> Fn_1425b3f50;

struct AsyncOp_1425b3f50 {
    uint64_t raw[3];
    uint64_t uiRequestId;
    AsyncOp_1425b3f50() {}
    AsyncOp_1425b3f50(const AsyncOp_1425b3f50& o) { bnet_AsyncOperationProxy_ctor(this, (void*)&o); }
    ~AsyncOp_1425b3f50() { impl_Observer_Release(this); }
};

struct CallbackSub_1425b3f50 {
    uint64_t m00;
    uint8_t m08;
    CallbackSub_1425b3f50() : m00(0), m08(0) {}
};

struct BaseCallback_1425b3f50 {
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    void* m18;
    void (*m20)(void*);
    void* m28;
    int32_t m30;
    int32_t m34;
    uint64_t pad38;
    CallbackSub_1425b3f50 s1;
    uint8_t pad48[0x200];
    CallbackSub_1425b3f50 s2;
    uint8_t pad258[0x1f8];

    BaseCallback_1425b3f50()
        : m08((uint64_t)-1), m10(0), m18(0), m20(0), m28(0), m30(-1), m34(-1), s1(), s2() {}
    virtual ~BaseCallback_1425b3f50() { }
};

struct MidCallback_1425b3f50 : public BaseCallback_1425b3f50 {
    virtual ~MidCallback_1425b3f50() {
        if (m20) {
            m20(m18);
        }
        m18 = 0;
    }
};

struct CallbackBind_1425b3f50 : public MidCallback_1425b3f50 {
    void* pObj;
    void (*pHandler)();
    CallbackBind_1425b3f50(void* obj, void (*handler)()) : MidCallback_1425b3f50() {
        pObj = obj;
        pHandler = handler;
    }
};

struct SteamVec_1425b3f50 {
    uint8_t* pBegin;
    uint8_t* pEnd;
    uint8_t* pCap;
    uint8_t pad18[0x408];
    SteamVec_1425b3f50() {}
    SteamVec_1425b3f50(const SteamVec_1425b3f50& o) { detail_FixedString_ctor(this, &o); }
    ~SteamVec_1425b3f50() {
        if (pBegin) {
            DAT_142c176f8(this);
            DAT_1465a34c0(pBegin);
            pBegin = 0;
            pEnd = 0;
            pCap = 0;
        }
    }
};

} // namespace BSPlatform

extern BSPlatform::SteamVec_1425b3f50 bnet_SteamExternalAuthInfo_SetPayload(const uint8_t* data, size_t sz);

namespace BSPlatform {

struct SteamCredsBase_1425b3f50 {
    void* volatile vtbl;
    int32_t iPlatform;
    uint32_t pad0c;
    SteamVec_1425b3f50 kTicket;
    SteamCredsBase_1425b3f50(const SteamVec_1425b3f50& v) : vtbl(DAT_143045aa8), iPlatform(2), kTicket(v) {}
    ~SteamCredsBase_1425b3f50() { vtbl = DAT_143045aa8; }
};

struct SteamCreds_1425b3f50 : public SteamCredsBase_1425b3f50 {
    __forceinline SteamCreds_1425b3f50(const uint8_t* data, size_t sz) : SteamCredsBase_1425b3f50(bnet_SteamExternalAuthInfo_SetPayload(data, sz)) { vtbl = DAT_143045ac0; }
};

struct BSFixedString_1425b3f50 {
    const char* pData;
    BSFixedString_1425b3f50() { BSFixedString_ctor(this); }
};

struct BSAsyncRequestBase_1425b3f50 {
    void* vtbl;
    AsyncOp_1425b3f50 kOp;
    int64_t iTimestamp;
    BSFixedString_1425b3f50 kName;
    uint32_t uiFlags;
    uint32_t pad3c;
    BSAsyncRequestBase_1425b3f50(const AsyncOp_1425b3f50& arOp)
        : vtbl(DAT_14303b1d0), kOp(arOp), iTimestamp(0), kName(), uiFlags(0) {
        iTimestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase_1425b3f50() {}
};

struct BSAsyncRequest_1425b3f50 : public BSAsyncRequestBase_1425b3f50 {
    Fn_1425b3f50 kCallback;
    __forceinline void* operator new(size_t sz) { return op_new(sz); }
    void operator delete(void* p);
    Fn_1425b3f50&& SetVtbl(Fn_1425b3f50&& arCb) { vtbl = DAT_14303b1e0; return std::move(arCb); }
    BSAsyncRequest_1425b3f50(const AsyncOp_1425b3f50& arOp, Fn_1425b3f50&& arCb)
        : BSAsyncRequestBase_1425b3f50(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct Platform_1425b3f50 { uint8_t pad00[0x0a]; uint8_t bInitialized; };

} // namespace BSPlatform

typedef BSPlatform::CallbackBind_1425b3f50 CallbackBind_t;
typedef BSPlatform::Fn_1425b3f50 Fn_t;
extern BSPlatform::AsyncOp_1425b3f50 bnet_Account_LinkAccount(void* sess, const BSPlatform::SteamCredsBase_1425b3f50& creds, const BSPlatform::BaseCallback_1425b3f50& cb);

namespace BSPlatform {

struct BSBNetAccountManager {
    Platform_1425b3f50* pPlatform;
    int32_t iEnv;
    uint32_t pad0c;
    void* pSession;
    uint64_t LinkSteamAsync(const uint8_t* apTicket, size_t aTicketSize, Fn_t aCallback);
};

// Submits LinkSteamAsync request with Steam ticket credentials and registers its completion callback.
// src: PC_PDB_2019 0x1425b3f50
uint64_t BSBNetAccountManager::LinkSteamAsync(const uint8_t* apTicket, size_t aTicketSize, Fn_t aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (BSPlatform_BSBNetAccountManager_IsLoggedIn(this, false) && apTicket && aTicketSize) {
        AsyncOp_1425b3f50 op = bnet_Account_LinkAccount(pSession, SteamCreds_1425b3f50(apTicket, aTicketSize), CallbackBind_t(this, (void(*)())BSPlatform_BSBNetAccountManager_OnLinkAccount));
        uiReqId = op.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest_1425b3f50* pReq = new BSAsyncRequest_1425b3f50(op, std::move(aCallback));
            BSPlatform_BSBethesdaPlatform_AddRequest(pPlatform, uiReqId, pReq);
            BSPlatform_BSBNetLogger_SubmitRequestForLogging(uiReqId, DAT_143045d00);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace f4m_1425b3f50
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425b6290
// BSPlatform::BSBNetAccountManager::GetEntitlementsListAsync   bsbnetaccountmanager.cpp:1889
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_1425b62a0 {
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* DAT_14303b1d0[];
extern void* DAT_143045f58[];
extern const char DAT_143045f60[];
}
extern bool BSPlatform_BSBNetAccountManager_IsLoggedIn(const void* acctMgr, bool flag);
extern void BSPlatform_BSModsManager_OnUnsubscribe();
extern void BSPlatform_BSBNetAccountManager_OnListEntitlements();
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

typedef std::function<void(BNetResult, uint64_t, const BSTArray<BSEntitlement, BSTArrayHeapAllocator>&)> Fn_1425b62a0;

struct AsyncOp_1425b62a0 {
    uint64_t raw[3];
    uint64_t uiRequestId;
    AsyncOp_1425b62a0() {}
    AsyncOp_1425b62a0(const AsyncOp_1425b62a0& o) { bnet_AsyncOperationProxy_ctor(this, (void*)&o); }
    ~AsyncOp_1425b62a0() { impl_Observer_Release(this); }
};

struct CallbackSub_1425b62a0 {
    uint64_t m00;
    uint8_t m08;
    CallbackSub_1425b62a0() : m00(0), m08(0) {}
};

struct BaseCallback_1425b62a0 {
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    void* m18;
    void (*m20)(void*);
    void* m28;
    int32_t m30;
    int32_t m34;
    uint64_t pad38;
    CallbackSub_1425b62a0 s1;
    uint8_t pad48[0x200];
    CallbackSub_1425b62a0 s2;
    uint8_t pad258[0x1f8];

    BaseCallback_1425b62a0()
        : m08((uint64_t)-1), m10(0), m18(0), m20(0), m28(0), m30(-1), m34(-1), s1(), s2() {}
    virtual ~BaseCallback_1425b62a0() { }
};

struct MidCallback_1425b62a0 : public BaseCallback_1425b62a0 {
    virtual ~MidCallback_1425b62a0() {
        if (m20) {
            m20(m18);
        }
        m18 = 0;
    }
};

struct CallbackBind_1425b62a0 : public MidCallback_1425b62a0 {
    void* pObj;
    void (*pHandler)();
    CallbackBind_1425b62a0(void* obj, void (*handler)()) : MidCallback_1425b62a0() {
        pObj = obj;
        pHandler = handler;
    }
};

struct BSFixedString_1425b62a0 {
    const char* pData;
    BSFixedString_1425b62a0() { BSFixedString_ctor(this); }
};

struct BSAsyncRequestBase_1425b62a0 {
    void* vtbl;
    AsyncOp_1425b62a0 kOp;
    int64_t iTimestamp;
    BSFixedString_1425b62a0 kName;
    uint32_t uiFlags;
    uint32_t pad3c;
    BSAsyncRequestBase_1425b62a0(const AsyncOp_1425b62a0& arOp)
        : vtbl(DAT_14303b1d0), kOp(arOp), iTimestamp(0), kName(), uiFlags(0) {
        iTimestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase_1425b62a0() {}
};

struct BSAsyncRequest_1425b62a0 : public BSAsyncRequestBase_1425b62a0 {
    Fn_1425b62a0 kCallback;
    __forceinline void* operator new(size_t sz) {
        if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(DAT_1438cc980, sz, 0, false);
    }
    void operator delete(void* p);
    Fn_1425b62a0&& SetVtbl(Fn_1425b62a0&& arCb) { vtbl = DAT_143045f58; return std::move(arCb); }
    BSAsyncRequest_1425b62a0(const AsyncOp_1425b62a0& arOp, Fn_1425b62a0&& arCb)
        : BSAsyncRequestBase_1425b62a0(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct Platform_1425b62a0 { uint8_t pad00[0x0a]; uint8_t bInitialized; };

} // namespace BSPlatform

typedef BSPlatform::CallbackBind_1425b62a0 CallbackBind_t;
typedef BSPlatform::Fn_1425b62a0 Fn_t;
extern BSPlatform::AsyncOp_1425b62a0 bnet_Entitlements_List(void* sess, int32_t env, const BSPlatform::BaseCallback_1425b62a0& cb);

namespace BSPlatform {

struct BSBNetAccountManager {
    Platform_1425b62a0* pPlatform;
    int32_t iEnv;
    uint32_t pad0c;
    void* pSession;
    uint64_t GetEntitlementsListAsync(Fn_t aCallback);
};

// Submits GetEntitlementsListAsync request and registers its completion callback.
// src: PC_PDB_2019 0x1425b62a0
uint64_t BSBNetAccountManager::GetEntitlementsListAsync(Fn_t aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (BSPlatform_BSBNetAccountManager_IsLoggedIn(this, false)) {
        AsyncOp_1425b62a0 op = bnet_Entitlements_List(pSession, iEnv, CallbackBind_t(this, (void(*)())BSPlatform_BSBNetAccountManager_OnListEntitlements));
        uiReqId = op.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest_1425b62a0* pReq = new BSAsyncRequest_1425b62a0(op, std::move(aCallback));
            BSPlatform_BSBethesdaPlatform_AddRequest(pPlatform, uiReqId, pReq);
            BSPlatform_BSBNetLogger_SubmitRequestForLogging(uiReqId, DAT_143045f60);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace f4m_1425b62a0
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425b64c0
// BSPlatform::BSBNetAccountManager::IsValidUsernameCharacters   bsbnetaccountmanager.cpp:1976
namespace f4m_1425b64d0 {
bool BSPlatform_BSBNetAccountManager_IsValidUsernameCharacters(void* unused, const unsigned char* s)
{
    if (s && *s)
    {
        do
        {
            unsigned char c = *s;
            if ((unsigned char)(c - '0') <= 9)
                s += 1;
            else if ((unsigned char)(c - 'A') <= 25)
                s += 1;
            else if ((unsigned char)(c - 'a') <= 25)
                s += 1;
            else if (c == '+' || c == '-' || c == '.' || c == '_')
                s += 1;
            else if (c == 0xc3)
            {
                unsigned char d = s[1];
                if ((unsigned char)(d + 0x80) > 0x3f || d == 0xb7)
                    return false;
                s += 2;
            }
            else if (c == 0xc5)
            {
                unsigned char d = s[1];
                if (d != 0x92 && d != 0x93 && d != 0xa0 && d != 0xa1 && d != 0xb8 && d != 0xbd && d != 0xbe)
                    return false;
                s += 2;
            }
            else
                return false;
        } while (*s);
        return true;
    }
    return false;
}
}   // namespace f4m_1425b64d0
