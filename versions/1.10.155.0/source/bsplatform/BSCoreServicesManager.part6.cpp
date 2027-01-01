#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <functional>
#include <utility>
#include "BSFixedString.h"
#include <intrin.h>
#include <new>

// @f4 0x1425da110
// BSPlatform::BSCoreServicesManager::Shutdown   bscoreservicesmanager.cpp:82
namespace f4m_1425da120 {
// src: REASONED sets the field to the observed constant.
void BSPlatform_BSCoreServicesManager_Shutdown(uint32_t* fields) {
    fields[2] = 0x0;
}
}   // namespace f4m_1425da120

// @f4 0x1425da120
// BSPlatform::BSCoreServicesManager::Update   bscoreservicesmanager.cpp:90
namespace f4m_1425da130 {
// Does nothing (an empty override or callback).
void BSPlatform_BSCoreServicesManager_Update()
{
}
}   // namespace f4m_1425da130

// @f4 0x1425da130
// BSPlatform::BSCoreServicesManager::IsPlatformInitialized   bscoreservicesmanager.cpp:99
namespace f4m_1425da140 {
struct TargetObject
{
    uint64_t unk00;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0a;
    uint8_t unk0b;
};

extern "C" bool BSPlatform_BSCoreServicesManager_IsPlatformInitialized(TargetObject* self)
{
    TargetObject* target = (TargetObject*)self->unk00;
    if (target != nullptr && target->unk0a != 0)
    {
        return true;
    }
    return false;
}
}   // namespace f4m_1425da140

// @f4 0x1425da270
// BSPlatform::BSCoreServicesManager::GetMOTDAsync   bscoreservicesmanager.cpp:157
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_1425da280 {
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* DAT_14303b1d0[];
extern void* DAT_14303b1f0[];
extern const char DAT_143049580[];
}
extern bool BSPlatform_BSBNetAccountManager_IsLoggedIn(const void* acctMgr, bool flag);
extern void BSPlatform_BSModsManager_OnUnsubscribe();
extern void BSPlatform_BSCoreServicesManager_OnGetMOTD();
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

typedef std::function<void(BNetResult, uint64_t, const char*)> Fn_1425da280;

struct AsyncOp_1425da280 {
    uint64_t raw[3];
    uint64_t uiRequestId;
    AsyncOp_1425da280() {}
    AsyncOp_1425da280(const AsyncOp_1425da280& o) { bnet_AsyncOperationProxy_ctor(this, (void*)&o); }
    ~AsyncOp_1425da280() { impl_Observer_Release(this); }
};

struct CallbackSub_1425da280 {
    uint64_t m00;
    uint8_t m08;
    CallbackSub_1425da280() : m00(0), m08(0) {}
};

struct BaseCallback_1425da280 {
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    void* m18;
    void (*m20)(void*);
    void* m28;
    int32_t m30;
    int32_t m34;
    uint64_t pad38;
    CallbackSub_1425da280 s1;
    uint8_t pad48[0x200];
    CallbackSub_1425da280 s2;
    uint8_t pad258[0x1f8];

    BaseCallback_1425da280()
        : m08((uint64_t)-1), m10(0), m18(0), m20(0), m28(0), m30(-1), m34(-1), s1(), s2() {}
    virtual ~BaseCallback_1425da280() { }
};

struct MidCallback_1425da280 : public BaseCallback_1425da280 {
    virtual ~MidCallback_1425da280() {
        if (m20) {
            m20(m18);
        }
        m18 = 0;
    }
};

struct CallbackBind_1425da280 : public MidCallback_1425da280 {
    void* pObj;
    void (*pHandler)();
    CallbackBind_1425da280(void* obj, void (*handler)()) : MidCallback_1425da280() {
        pObj = obj;
        pHandler = handler;
    }
};

struct BSFixedString_1425da280 {
    const char* pData;
    BSFixedString_1425da280() { BSFixedString_ctor(this); }
};

struct BSAsyncRequestBase_1425da280 {
    void* vtbl;
    AsyncOp_1425da280 kOp;
    int64_t iTimestamp;
    BSFixedString_1425da280 kName;
    uint32_t uiFlags;
    uint32_t pad3c;
    BSAsyncRequestBase_1425da280(const AsyncOp_1425da280& arOp)
        : vtbl(DAT_14303b1d0), kOp(arOp), iTimestamp(0), kName(), uiFlags(0) {
        iTimestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase_1425da280() {}
};

struct BSAsyncRequest_1425da280 : public BSAsyncRequestBase_1425da280 {
    Fn_1425da280 kCallback;
    __forceinline void* operator new(size_t sz) {
        if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(DAT_1438cc980, sz, 0, false);
    }
    void operator delete(void* p);
    Fn_1425da280&& SetVtbl(Fn_1425da280&& arCb) { vtbl = DAT_14303b1f0; return std::move(arCb); }
    BSAsyncRequest_1425da280(const AsyncOp_1425da280& arOp, Fn_1425da280&& arCb)
        : BSAsyncRequestBase_1425da280(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct Platform_1425da280 { uint8_t pad00[0x0a]; uint8_t bInitialized; };

} // namespace BSPlatform

typedef BSPlatform::CallbackBind_1425da280 CallbackBind_t;
typedef BSPlatform::Fn_1425da280 Fn_t;
extern BSPlatform::AsyncOp_1425da280 bnet_CMS_ListMessages(int32_t env, int32_t mode, const BSPlatform::BaseCallback_1425da280& cb);

namespace BSPlatform {

struct BSCoreServicesManager {
    Platform_1425da280* pPlatform;
    int32_t iEnv;
    uint64_t GetMOTDAsync(Fn_t aCallback);
};

// Submits GetMOTDAsync request and registers its completion callback.
// src: PC_PDB_2019 0x1425da280
uint64_t BSCoreServicesManager::GetMOTDAsync(Fn_t aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (pPlatform && pPlatform->bInitialized) {
        AsyncOp_1425da280 op = bnet_CMS_ListMessages(iEnv, 1, CallbackBind_t(this, (void(*)())BSPlatform_BSCoreServicesManager_OnGetMOTD));
        uiReqId = op.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest_1425da280* pReq = new BSAsyncRequest_1425da280(op, std::move(aCallback));
            BSPlatform_BSBethesdaPlatform_AddRequest(pPlatform, uiReqId, pReq);
            BSPlatform_BSBNetLogger_SubmitRequestForLogging(uiReqId, DAT_143049580);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace f4m_1425da280
#pragma pop_macro("_VARIADIC_MAX")
