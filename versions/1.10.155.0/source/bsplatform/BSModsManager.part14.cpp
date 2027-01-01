#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <functional>
#include <utility>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <string.h>
#include "BSTArray_inst.h"
#include <memory>
#include "BSFixedString.h"

// @f4 0x142582240
// BSPlatform::BSModsManager::GetCategoriesListAsync   bsmodsmanager.cpp:2435
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142582250 {
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* DAT_14303b1d0[];
extern void* DAT_14303b7f0[];
extern const char DAT_14303b7f8[];
}
extern bool BSPlatform_BSBNetAccountManager_IsLoggedIn(const void* acctMgr, bool flag);
extern void BSPlatform_BSModsManager_OnUnsubscribe();
extern void BSPlatform_BSModsManager_OnGetCategories();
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

typedef std::function<void(BNetResult, uint64_t, const BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator>&)> Fn_142582250;

struct AsyncOp_142582250 {
    uint64_t raw[3];
    uint64_t uiRequestId;
    AsyncOp_142582250() {}
    AsyncOp_142582250(const AsyncOp_142582250& o) { bnet_AsyncOperationProxy_ctor(this, (void*)&o); }
    ~AsyncOp_142582250() { impl_Observer_Release(this); }
};

struct CallbackSub_142582250 {
    uint64_t m00;
    uint8_t m08;
    CallbackSub_142582250() : m00(0), m08(0) {}
};

struct BaseCallback_142582250 {
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    void* m18;
    void (*m20)(void*);
    void* m28;
    int32_t m30;
    int32_t m34;
    uint64_t pad38;
    CallbackSub_142582250 s1;
    uint8_t pad48[0x200];
    CallbackSub_142582250 s2;
    uint8_t pad258[0x1f8];

    BaseCallback_142582250()
        : m08((uint64_t)-1), m10(0), m18(0), m20(0), m28(0), m30(-1), m34(-1), s1(), s2() {}
    virtual ~BaseCallback_142582250() { }
};

struct MidCallback_142582250 : public BaseCallback_142582250 {
    virtual ~MidCallback_142582250() {
        if (m20) {
            m20(m18);
        }
        m18 = 0;
    }
};

struct CallbackBind_142582250 : public MidCallback_142582250 {
    void* pObj;
    void (*pHandler)();
    CallbackBind_142582250(void* obj, void (*handler)()) : MidCallback_142582250() {
        pObj = obj;
        pHandler = handler;
    }
};

struct BSFixedString_142582250 {
    const char* pData;
    BSFixedString_142582250() { BSFixedString_ctor(this); }
};

struct BSAsyncRequestBase_142582250 {
    void* vtbl;
    AsyncOp_142582250 kOp;
    int64_t iTimestamp;
    BSFixedString_142582250 kName;
    uint32_t uiFlags;
    uint32_t pad3c;
    BSAsyncRequestBase_142582250(const AsyncOp_142582250& arOp)
        : vtbl(DAT_14303b1d0), kOp(arOp), iTimestamp(0), kName(), uiFlags(0) {
        iTimestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase_142582250() {}
};

struct BSAsyncRequest_142582250 : public BSAsyncRequestBase_142582250 {
    Fn_142582250 kCallback;
    __forceinline void* operator new(size_t sz) {
        if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(DAT_1438cc980, sz, 0, false);
    }
    void operator delete(void* p);
    Fn_142582250&& SetVtbl(Fn_142582250&& arCb) { vtbl = DAT_14303b7f0; return std::move(arCb); }
    BSAsyncRequest_142582250(const AsyncOp_142582250& arOp, Fn_142582250&& arCb)
        : BSAsyncRequestBase_142582250(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct Platform_142582250 { uint8_t pad00[0x0a]; uint8_t bInitialized; };

} // namespace BSPlatform

typedef BSPlatform::CallbackBind_142582250 CallbackBind_t;
typedef BSPlatform::Fn_142582250 Fn_t;
extern BSPlatform::AsyncOp_142582250 bnet_Ugc_ListCategories(const BSPlatform::BaseCallback_142582250& cb);

namespace BSPlatform {

struct AccountMgr_142582250 { uint8_t pad00[0x10]; void* pSession; void* GetSession() const { return pSession; } };
struct BSModsManager {
    Platform_142582250* pPlatform;
    AccountMgr_142582250* pAccountMgr;
    uint64_t GetCategoriesListAsync(Fn_t aCallback);
};

// Submits GetCategoriesListAsync request and registers its completion callback.
// src: PC_PDB_2019 0x142582250
uint64_t BSModsManager::GetCategoriesListAsync(Fn_t aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (pPlatform && pPlatform->bInitialized) {
        AsyncOp_142582250 op = bnet_Ugc_ListCategories(CallbackBind_t(this, (void(*)())BSPlatform_BSModsManager_OnGetCategories));
        uiReqId = op.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest_142582250* pReq = new BSAsyncRequest_142582250(op, std::move(aCallback));
            BSPlatform_BSBethesdaPlatform_AddRequest(pPlatform, uiReqId, pReq);
            BSPlatform_BSBNetLogger_SubmitRequestForLogging(uiReqId, DAT_14303b7f8);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace f4m_142582250
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x142582480
// BSPlatform::BSModsManager::GetCategoriesListCached   bsmodsmanager.cpp:2545
namespace f4m_142582490 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

struct CreationString_142582490
{
    char* data;
    uint16_t length, capacity;

    ~CreationString_142582490() throw()
    {
        char* p = data;
        if (p)
        {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            ((MemoryManager*)&DAT_1438cc980)->Deallocate(p, false);
            data = 0;
        }
    }
};

struct StringList_142582490 : public BSTArrayHeapAllocator
{
    BSTArrayBase elements;
};

struct Record_142582490
{
    uint8_t* info;                  // 0x00
    char pad[0x18];
    StringList_142582490 strings;   // 0x20
};

void BSTArray_CopyTo(const StringList_142582490* source, StringList_142582490* destination);

int BSPlatform_BSModsManager_GetCategoriesListCached(Record_142582490* self, StringList_142582490* list)
{
    int result = 0;
    CreationString_142582490* items = (CreationString_142582490*)list->data;
    if (items)
    {
        uint32_t count = list->elements.size;
        if (count)
        {
            uint64_t n = count;
            CreationString_142582490* e = items;
            do {
                e->~CreationString_142582490();
                ++e;
            } while (--n != 0);
        }
        list->Deallocate();
        list->elements.size = 0;
    }
    if (self->info && self->info[0xa])
        BSTArray_CopyTo(&self->strings, list);
    else
        result = 6;
    return result;
}
}   // namespace f4m_142582490
