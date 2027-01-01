#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <functional>
#include <utility>
#include "BSFixedString.h"
#include <intrin.h>
#include <new>

// @f4 0x1425da4a0
// BSPlatform::BSCoreServicesManager::GetMOTDCached   bscoreservicesmanager.cpp:222
namespace f4m_1425da4b0 {
extern "C" void BSStringT_Set(void* logger, const char* text, int32_t level);
extern "C" const char DAT_142c4bb83[];

// A record whose enabled flag decides whether a name is reported.  src: reasoned name.
struct ReportRecord {
    uint32_t identity;   // +0x00
    uint32_t flags;      // +0x04
    uint16_t slot;       // +0x08
    uint8_t enabled;     // +0x0a
};

// The source of a report: the record to inspect and an optional name.  src: reasoned name.
struct ReportSource {
    ReportRecord* record;   // +0x00
    uint64_t reserved;      // +0x08
    const char* name;       // +0x10
};

// Reports the source name through the logger, or a dot when no name is given.  src: reasoned name.
extern "C" int32_t BSPlatform_BSCoreServicesManager_GetMOTDCached(ReportSource* source, void* logger)
{
    const char* label = DAT_142c4bb83;
    BSStringT_Set(logger, label, 0);

    ReportRecord* record = source->record;
    if (record == nullptr || record->enabled == 0)
        return 6;

    if (source->name != nullptr)
        label = source->name;
    BSStringT_Set(logger, label, 0);
    return 0;
}
}   // namespace f4m_1425da4b0

// @f4 0x1425da610
// BSPlatform::BSCoreServicesManager::GetExternalServerStatusAsync   bscoreservicesmanager.cpp:286
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_1425da620 {
#define _VARIADIC_MAX 10

extern "C" {
__declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void* DAT_14303b1d0[];
extern void* DAT_143049610[];
extern const char DAT_143049618[];
}
extern bool BSPlatform_BSBNetAccountManager_IsLoggedIn(const void* acctMgr, bool flag);
extern void BSPlatform_BSCoreServicesManager_OnGetExternalServerStatus();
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

typedef std::function<void(BNetResult, uint64_t, const BSExternalServerStatusInfo&)> Fn_1425da620;

struct AsyncOp_1425da620 {
    uint64_t raw[3];
    uint64_t uiRequestId;
    AsyncOp_1425da620() {}
    AsyncOp_1425da620(const AsyncOp_1425da620& o) { bnet_AsyncOperationProxy_ctor(this, (void*)&o); }
    ~AsyncOp_1425da620() { impl_Observer_Release(this); }
};

struct CallbackSub_1425da620 {
    uint64_t m00;
    uint8_t m08;
    CallbackSub_1425da620() : m00(0), m08(0) {}
};

struct BaseCallback_1425da620 {
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    void* m18;
    void (*m20)(void*);
    void* m28;
    int32_t m30;
    int32_t m34;
    uint64_t pad38;
    CallbackSub_1425da620 s1;
    uint8_t pad48[0x200];
    CallbackSub_1425da620 s2;
    uint8_t pad258[0x1f8];

    BaseCallback_1425da620()
        : m08((uint64_t)-1), m10(0), m18(0), m20(0), m28(0), m30(-1), m34(-1), s1(), s2() {}
    virtual ~BaseCallback_1425da620() { }
};

struct MidCallback_1425da620 : public BaseCallback_1425da620 {
    virtual ~MidCallback_1425da620() {
        if (m20) {
            m20(m18);
        }
        m18 = 0;
    }
};

struct CallbackBind_1425da620 : public MidCallback_1425da620 {
    void* pObj;
    void (*pHandler)();
    CallbackBind_1425da620(void* obj, void (*handler)()) : MidCallback_1425da620() {
        pObj = obj;
        pHandler = handler;
    }
};

struct BSFixedString_1425da620 {
    const char* pData;
    BSFixedString_1425da620() { BSFixedString_ctor(this); }
};

struct BSAsyncRequestBase_1425da620 {
    void* vtbl;
    AsyncOp_1425da620 kOp;
    int64_t iTimestamp;
    BSFixedString_1425da620 kName;
    uint32_t uiFlags;
    uint32_t pad3c;
    BSAsyncRequestBase_1425da620(const AsyncOp_1425da620& arOp)
        : vtbl(DAT_14303b1d0), kOp(arOp), iTimestamp(0), kName(), uiFlags(0) {
        iTimestamp = _Xtime_get_ticks() / 10000;
    }
    ~BSAsyncRequestBase_1425da620() {}
};

struct BSAsyncRequest_1425da620 : public BSAsyncRequestBase_1425da620 {
    Fn_1425da620 kCallback;
    __forceinline void* operator new(size_t sz) {
        if (DAT_1438cce00 != 2) MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(DAT_1438cc980, sz, 0, false);
    }
    void operator delete(void* p);
    Fn_1425da620&& SetVtbl(Fn_1425da620&& arCb) { vtbl = DAT_143049610; return std::move(arCb); }
    BSAsyncRequest_1425da620(const AsyncOp_1425da620& arOp, Fn_1425da620&& arCb)
        : BSAsyncRequestBase_1425da620(arOp), kCallback(SetVtbl(std::move(arCb))) {}
};

struct Platform_1425da620 { uint8_t pad00[0x0a]; uint8_t bInitialized; };

} // namespace BSPlatform

typedef BSPlatform::CallbackBind_1425da620 CallbackBind_t;
typedef BSPlatform::Fn_1425da620 Fn_t;
extern BSPlatform::AsyncOp_1425da620 bnet_Status_GetExtServerStatus(int32_t env, const BSPlatform::BaseCallback_1425da620& cb);

namespace BSPlatform {

struct BSCoreServicesManager {
    Platform_1425da620* pPlatform;
    int32_t iEnv;
    uint64_t GetExternalServerStatusAsync(Fn_t aCallback);
};

// Submits GetExternalServerStatusAsync request and registers its completion callback.
// src: PC_PDB_2019 0x1425da620
uint64_t BSCoreServicesManager::GetExternalServerStatusAsync(Fn_t aCallback) {
    uint64_t uiReqId = (uint64_t)-1;
    if (pPlatform && pPlatform->bInitialized) {
        AsyncOp_1425da620 op = bnet_Status_GetExtServerStatus(iEnv, CallbackBind_t(this, (void(*)())BSPlatform_BSCoreServicesManager_OnGetExternalServerStatus));
        uiReqId = op.uiRequestId;
        if (uiReqId != (uint64_t)-1) {
            BSAsyncRequest_1425da620* pReq = new BSAsyncRequest_1425da620(op, std::move(aCallback));
            BSPlatform_BSBethesdaPlatform_AddRequest(pPlatform, uiReqId, pReq);
            BSPlatform_BSBNetLogger_SubmitRequestForLogging(uiReqId, DAT_143049618);
        }
    }
    return uiReqId;
}

} // namespace BSPlatform
}   // namespace f4m_1425da620
#pragma pop_macro("_VARIADIC_MAX")

// @f4 0x1425da990
// BSPlatform::BSCoreServicesManager::OnGetExternalServerStatus   bscoreservicesmanager.cpp:312
#pragma push_macro("creationClubService")
#pragma push_macro("freeStringStorage")
#pragma push_macro("modsService")
#pragma push_macro("orphanStringIterators")
namespace f4m_1425da9a0 {
#define creationClubService DAT_143049640
#define modsService DAT_142d20320
#define orphanStringIterators DAT_142c176f8
#define freeStringStorage DAT_1465a34c0
extern const char creationClubService[], modsService[];
extern void (*orphanStringIterators)(std::_Container_base0*);
extern void (*freeStringStorage)(void*);
namespace bnet {
enum BNetError : uint64_t { kSuccess = 0 };
class HttpResponseInfo;
template <class T> class UniquePtr {
public:
    T* m_ptr;
    void (*m_deleter)(T*);
};

template <size_t N> class FixedString : public std::_Container_base0 {
public:
    char* first;
    char* last;
    char* limit;
    size_t length;
    char buffer[N];
    const char* c_str() const { return (limit - first) == 0 ? buffer : first; }
    __forceinline ~FixedString() {
        if (first) {
            orphanStringIterators(this);
            freeStringStorage(first);
            first = 0; last = 0; limit = 0;
        }
    }
};
namespace Status {
class ExtServerStatusResult {
public:
    class StatusEntry {
    public:
        enum Value { kUnknown = 2 };
        FixedString<56> service;
        Value status;
        FixedString<64> description;
        StatusEntry(const StatusEntry&);
    };
    StatusEntry* first;
    StatusEntry* last;
    StatusEntry* limit;
    size_t count;
    StatusEntry buffer[1];
    const StatusEntry* begin() const { return first == last ? buffer : first; }
};
}
}

namespace BSPlatform {
enum BNetResult { kSuccess = 0 };
struct BSExternalServerStatusInfo {
    enum Status { kUnknown = 2 };
    Status creationClub;
    Status mods;
};
BNetResult GetBNetResult(bnet::BNetError);
BSExternalServerStatusInfo::Status GetBNetExtServerStatus(bnet::Status::ExtServerStatusResult::StatusEntry::Value);
class BSBNetLogger {
public:
    static void SubmitResponseForLogging(uint64_t, bnet::BNetError, const bnet::HttpResponseInfo&);
};
class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase();
    unsigned char asyncProxy[32];
    int64_t iCreateTime;
    BSFixedString sName;
    unsigned uNameCrc32;
};
template <class Callback> class BSAsyncRequest : public BSAsyncRequestBase {
public:
    Callback callback;
};
class BSBethesdaPlatform {
    friend class BSCoreServicesManager;
    BSAsyncRequestBase* GetRequest(uint64_t) const;
public:
    bool DeleteRequest(uint64_t);
};
class BSCoreServicesManager {
    BSBethesdaPlatform* pParent;
    void OnGetExternalServerStatus(uint64_t, bnet::UniquePtr<bnet::Status::ExtServerStatusResult>&&, bnet::BNetError, const bnet::HttpResponseInfo&);
};

// src: symbol map
void BSCoreServicesManager::OnGetExternalServerStatus(uint64_t aOperationId, bnet::UniquePtr<bnet::Status::ExtServerStatusResult>&& aspResult, bnet::BNetError aeErrorCode, const bnet::HttpResponseInfo& arHttpResponseInfo) {
    BSBNetLogger::SubmitResponseForLogging(aOperationId, aeErrorCode, arHttpResponseInfo);
    BSAsyncRequestBase* base = pParent->GetRequest(aOperationId);
    if (base) {
        typedef std::function<void(BNetResult, uint64_t, const BSExternalServerStatusInfo&)> Callback;
        BSAsyncRequest<Callback>* request = dynamic_cast<BSAsyncRequest<Callback>*>(base);
        if (request) {
            BNetResult result = GetBNetResult(aeErrorCode);
            BSExternalServerStatusInfo status = { BSExternalServerStatusInfo::kUnknown, BSExternalServerStatusInfo::kUnknown };
            if (aspResult.m_ptr && result == kSuccess) {
                typedef bnet::Status::ExtServerStatusResult::StatusEntry Entry;
                size_t count = aspResult.m_ptr->count;
                const Entry* it = aspResult.m_ptr->begin();
                const Entry* end = it + count;
                for (; it != end; ++it) {
                    Entry entry(*it);
                    if (!_stricmp(creationClubService, entry.service.c_str()))
                        status.creationClub = GetBNetExtServerStatus(entry.status);
                    else if (!_stricmp(modsService, entry.service.c_str()))
                        status.mods = GetBNetExtServerStatus(entry.status);
                }
            }
            if (request->callback)
                request->callback(result, aOperationId, status);
        }
        pParent->DeleteRequest(aOperationId);
    }
}
}
}   // namespace f4m_1425da9a0
#pragma pop_macro("creationClubService")
#pragma pop_macro("freeStringStorage")
#pragma pop_macro("modsService")
#pragma pop_macro("orphanStringIterators")
