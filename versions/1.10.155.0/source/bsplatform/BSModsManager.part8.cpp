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

// @f4 0x1425826b0
// BSPlatform::BSModsManager::GetBlacklistAsync   bsmodsmanager.cpp:2591
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_1425826c0 {
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* DAT_14303b1d0[];
extern void* DAT_14303b7f0[];
extern const char DAT_14303b888[];
}
extern bool BSPlatform_BSBNetAccountManager_IsLoggedIn(const void* acctMgr, bool flag);
extern void BSPlatform_BSModsManager_OnUnsubscribe();
extern void BSPlatform_BSModsManager_OnGetBlacklist();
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

typedef std::function<void(BNetResult, uint64_t, const BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator>&)> Fn_1425826c0;

struct AsyncOp_1425826c0 {
    uint64_t raw[3];
    uint64_t uiRequestId;
    AsyncOp_1425826c0() {}
    AsyncOp_1425826c0(const AsyncOp_1425826c0& o) { bnet_AsyncOperationProxy_ctor(this, (void*)&o); }
    ~AsyncOp_1425826c0() { impl_Observer_Release(this); }
};

struct CallbackSub_1425826c0 {
    uint64_t m00;
    uint8_t m08;
    CallbackSub_1425826c0() : m00(0), m08(0) {}
};

struct BaseCallback_1425826c0 {
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    void* m18;
    void (*m20)(void*);
    void* m28;
    int32_t m30;
    int32_t m34;
    uint64_t pad38;
    CallbackSub_1425826c0 s1;
    uint8_t pad48[0x200];
    CallbackSub_1425826c0 s2;
    uint8_t pad258[0x1f8];

    BaseCallback_1425826c0()
        : m08((uint64_t)-1), m10(0), m18(0), m20(0), m28(0), m30(-1), m34(-1), s1(), s2() {}
    virtual ~BaseCallback_1425826c0() { }
};

struct MidCallback_1425826c0 : public BaseCallback_1425826c0 {
    virtual ~MidCallback_1425826c0() {
        if (m20) {
            m20(m18);
        }
        m18 = 0;
    }
};

struct CallbackBind_1425826c0 : public MidCallback_1425826c0 {
    void* pObj;
    void (*pHandler)();
    CallbackBind_1425826c0(void* obj, void (*handler)()) : MidCallback_1425826c0() {
        pObj = obj;
        pHandler = handler;
    }
};

struct BSFixedString_1425826c0 {
    const char* pData;
    BSFixedString_1425826c0() { BSFixedString_ctor(this); }
};

struct BSAsyncRequestBase_1425826c0 {
    void* vtbl;
    AsyncOp_1425826c0 kOp;
    int64_t iTimestamp;
    BSFixedString_1425826c0 kName;
    uint32_t uiFlags;
    uint32_t pad3c;
    BSAsyncRequestBase_1425826c0(const AsyncOp_1425826c0& arOp)
        : vtbl(DAT_14303b1d0), kOp(arOp), iTimestamp(0), kName(), uiFlags(0) {
        iTimestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase_1425826c0() {}
};

struct BSAsyncRequest_1425826c0 : public BSAsyncRequestBase_1425826c0 {
    Fn_1425826c0 kCallback;
    __forceinline void* operator new(size_t sz) {
        if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(DAT_1438cc980, sz, 0, false);
    }
    void operator delete(void* p);
    Fn_1425826c0&& SetVtbl(Fn_1425826c0&& arCb) { vtbl = DAT_14303b7f0; return std::move(arCb); }
    BSAsyncRequest_1425826c0(const AsyncOp_1425826c0& arOp, Fn_1425826c0&& arCb)
        : BSAsyncRequestBase_1425826c0(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct Platform_1425826c0 { uint8_t pad00[0x0a]; uint8_t bInitialized; };

} // namespace BSPlatform

typedef BSPlatform::CallbackBind_1425826c0 CallbackBind_t;
typedef BSPlatform::Fn_1425826c0 Fn_t;
extern BSPlatform::AsyncOp_1425826c0 bnet_Ugc_ListBlacklistedContent(const BSPlatform::BaseCallback_1425826c0& cb);

namespace BSPlatform {

struct AccountMgr_1425826c0 { uint8_t pad00[0x10]; void* pSession; void* GetSession() const { return pSession; } };
struct BSModsManager {
    Platform_1425826c0* pPlatform;
    AccountMgr_1425826c0* pAccountMgr;
    uint64_t GetBlacklistAsync(Fn_t aCallback);
};

// Submits GetBlacklistAsync request and registers its completion callback.
// src: PC_PDB_2019 0x1425826c0
uint64_t BSModsManager::GetBlacklistAsync(Fn_t aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (pPlatform && pPlatform->bInitialized) {
        AsyncOp_1425826c0 op = bnet_Ugc_ListBlacklistedContent(CallbackBind_t(this, (void(*)())BSPlatform_BSModsManager_OnGetBlacklist));
        uiReqId = op.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest_1425826c0* pReq = new BSAsyncRequest_1425826c0(op, std::move(aCallback));
            BSPlatform_BSBethesdaPlatform_AddRequest(pPlatform, uiReqId, pReq);
            BSPlatform_BSBNetLogger_SubmitRequestForLogging(uiReqId, DAT_14303b888);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace f4m_1425826c0
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425828e0
// BSPlatform::BSModsManager::IsValidForCurrentPlatform   bsmodsmanager.cpp:2681
namespace f4m_1425828f0 {
namespace bnet
{
    enum Platform
    {
        Platform_Unknown = 0
    };

    // A small array with inline storage: the heap block is in use when its two pointers differ.
    struct PlatformArray
    {
        Platform* pHeapBegin;        // 0x00
        Platform* pHeapEnd;          // 0x08
        unsigned long long uiUnk10;  // 0x10
        unsigned long long uiSize;   // 0x18
        Platform kInline[1];         // 0x20

        const Platform* data() const { return pHeapBegin != pHeapEnd ? pHeapBegin : kInline; }
        const Platform* begin() const { return data(); }
        const Platform* end() const { return pHeapBegin != pHeapEnd ? pHeapBegin + uiSize : kInline + uiSize; }
    };

    struct UgcContent
    {
        char cUnk0000[0x20d8];
        PlatformArray kPlatforms;  // 0x20D8
    };
}

namespace BSPlatform
{
    class BSModsManager
    {
    public:
        static bool IsValidForCurrentPlatform(const bnet::UgcContent& arContent);
    };
}

unsigned int bnet_GetCurrentPlatform();

// src: PC_PDB_2019 0x1425828f0
bool BSPlatform::BSModsManager::IsValidForCurrentPlatform(const bnet::UgcContent& arContent)
{
    bool bValid = false;
    for (const bnet::Platform* it = arContent.kPlatforms.begin(), *itEnd = arContent.kPlatforms.end(); it != itEnd; ++it)
    {
        const unsigned int uiPlatform = *it;
        if (uiPlatform == bnet_GetCurrentPlatform())
        {
            bValid = true;
            break;
        }
    }
    return bValid;
}
}   // namespace f4m_1425828f0

// @f4 0x142582980
// BSPlatform::BSModsManager::OnCreateUGC   bsmodsmanager.cpp:194
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_142582990 {
// src: PC_PDB_2019 0x142582990
#define _VARIADIC_MAX 10

namespace bnet {
enum BNetError : unsigned long long { BNETERROR_NONE = 0 };

class HttpResponseInfo {
public:
  int m_status;
  int m_code;
};

template <class T>
class UniquePtr {
public:
  T* get() const { return m_ptr; }

  T* m_ptr;
  void* m_deleter;
};

class CreationId {
public:
  const char* c_str() const { return m_alt != m_data ? m_data : m_buffer; }

  const char* m_data;
  uint64_t unk08;
  const char* m_alt;
  uint64_t unk18;
  char m_buffer[0x40];
};

class UgcCreationResult {
public:
  uint64_t unk00;
  CreationId id;
};
}

extern const char DAT_142c4bb83[];

namespace BSPlatform {
enum BNetResult { BNETRESULT_OK = 0 };
BNetResult GetBNetResult(bnet::BNetError aeError);

class BSBNetLogger {
public:
  static void SubmitResponseForLogging(uint64_t aOperationId, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arInfo);
};

class BSAsyncRequestBase {
public:
  virtual ~BSAsyncRequestBase();
  uint64_t unk08;
  uint64_t unk10;
  uint64_t unk18;
  uint64_t unk20;
  uint64_t unk28;
  uint64_t unk30;
  uint64_t unk38;
};

template <class T>
class BSAsyncRequest : public BSAsyncRequestBase {
public:
  T callback;
};

class BSBethesdaPlatform {
  friend class BSModsManager;

public:
  bool DeleteRequest(uint64_t aOperationId);

private:
  BSAsyncRequestBase* GetRequest(uint64_t aOperationId) const;
};

class BSModsManager {
private:
  void OnCreateUGC(uint64_t aOperationId, bnet::UniquePtr<bnet::UgcCreationResult>&& aspResult, bnet::BNetError aeErrorCode,
          const bnet::HttpResponseInfo& arHttpResponseInfo);

  BSBethesdaPlatform* pParent;
};

void BSModsManager::OnCreateUGC(uint64_t aOperationId, bnet::UniquePtr<bnet::UgcCreationResult>&& aspResult, bnet::BNetError aeErrorCode,
          const bnet::HttpResponseInfo& arHttpResponseInfo) {
  BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);

  BSAsyncRequestBase* pRequest = pParent->GetRequest(aOperationId);
  if (pRequest) {
    typedef std::function<void(BNetResult, uint64_t, const char*)> Callback;
    BSAsyncRequest<Callback>* pTypedRequest = dynamic_cast<BSAsyncRequest<Callback>*>(pRequest);
    if (pTypedRequest) {
      BNetResult result;
      if (arHttpResponseInfo.m_status == 409 && arHttpResponseInfo.m_code == 13002)
        result = static_cast<BNetResult>(0x111);
      else if (arHttpResponseInfo.m_status == 400 && arHttpResponseInfo.m_code == 5001)
        result = static_cast<BNetResult>(0x112);
      else
        result = GetBNetResult(aeErrorCode);
      if (pTypedRequest->callback) {
        if (aspResult.get() && result == BNETRESULT_OK) {
          pTypedRequest->callback(result, aOperationId, aspResult.get()->id.c_str());
        } else {
          pTypedRequest->callback(result, aOperationId, DAT_142c4bb83);
        }
      }
    }
    pParent->DeleteRequest(aOperationId);
  }
}
}
}   // namespace f4m_142582990
#pragma pop_macro("_VARIADIC_MAX")
