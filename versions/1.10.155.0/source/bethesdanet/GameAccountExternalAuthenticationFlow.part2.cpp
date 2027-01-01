#include "f4_common.h"
#include <new>

// @f4 0x14266c640
// ??0GameAccountExternalAuthenticationFlow@bnet@@QEAA@AEBVGlobalInfo@1@PEBVIHttpConnectionProvider@1@AEBUExternalAuthInfo@1@W4Platform@1@AEAVIJobCollection@1@AEBVOnOperationCompleted@1@AEBV?$Callback@V?
#pragma push_macro("externalFlowObserverTable")
namespace f4m_14266c650 {
extern void* (*impl_Memory_s_allocator)(size_t);
extern void (*DAT_1465a34c0)(void*);
namespace bnet {
class Session;
struct SessionInfo {
    char sessionState[0x1f8];
    char applicationId[1];
    const char *GetApplicationId() const { return applicationId; }
};
extern SessionInfo* bnet_GlobalInfo_GetProduct(Session*);
struct Credentials {
    virtual bool Supports(unsigned method) const = 0;
};
struct CollectionState {
    virtual ~CollectionState();
    virtual void Start();
    virtual void Stop();
    virtual void Reset();
    virtual void SetError(uint64_t);
    virtual size_t Count() const;
};
struct Job {
    virtual ~Job();
    virtual void Start();
    virtual void Stop();
    virtual void Reset();
    virtual void SetError(uint64_t);
    virtual void Cancel();
    virtual void Finish();
    virtual CollectionState* GetCollectionState();
    void Fail(uint64_t error) { SetError(error); }
    CollectionState* GetJobs() { return GetCollectionState(); }
    char jobState[16];
};
struct IJobCollection {
    virtual ~IJobCollection();
    char collectionHeader[0x18];
    size_t pending;
    char collectionState[0xe0];
};
class AuthenticationFlow_FUN_1426be9a0 : public Job, public IJobCollection {
public:
    AuthenticationFlow_FUN_1426be9a0(Session*, Credentials*, unsigned, void*, void*, void*);
    ~AuthenticationFlow_FUN_1426be9a0();
    const void *observerMethods;
    char observerState[0x58];
};
struct ExternalAuthInfo {
    virtual ~ExternalAuthInfo();
    unsigned provider;
    char *begin, *end, *capacityEnd;
    size_t length;
    char inlineText[1024];
};
struct SteamExternalAuthInfo : ExternalAuthInfo {
    SteamExternalAuthInfo(const SteamExternalAuthInfo &);
};
extern unsigned bnet_GlobalInfo_GetLanguage(Session *);
class GameAccountExternalAuthenticationFlow : public AuthenticationFlow_FUN_1426be9a0 {
public:
    SteamExternalAuthInfo externalAuthInfo;
    GameAccountExternalAuthenticationFlow(Session*, Credentials*, const SteamExternalAuthInfo &, unsigned, void*, void*, void*);
    virtual ~GameAccountExternalAuthenticationFlow();
    void bnet_GameAccountExternalAuthenticationFlow_OnSessionAuthenticated();
};
#define externalFlowObserverTable DAT_14305efa8
extern char externalFlowObserverTable[];
class SessionAuthResult {
public:
    void* handle;
    char storage[0xa20];
};
extern void bnet_SessionAuthResult_dtor(SessionAuthResult*);
class HttpResponseInfo {
public:
    int status, result;
    size_t headerCapacity, headerLength;
    char headers[512];
    size_t messageCapacity, messageLength;
    char message[512];
};
class AuthCallbackBase {
public:
    virtual ~AuthCallbackBase() {}
};
template<class Result, class Info> class Callback : public AuthCallbackBase {
public:
    virtual ~Callback() { bnet_SessionAuthResult_dtor(&result); }
    int64_t id;
    bool enabled;
    Result result;
    void* request;
    Info info;
};
typedef Callback<SessionAuthResult, HttpResponseInfo> AuthCallback;
struct BoundCallback_FUN_14266bdd0 : AuthCallback {
    typedef void (GameAccountExternalAuthenticationFlow::*Method)();
    BoundCallback_FUN_14266bdd0(GameAccountExternalAuthenticationFlow*, Method);
    GameAccountExternalAuthenticationFlow* flow;
    Method method;
};
struct OptionalLanguage {
    unsigned language;
    bool present;
    OptionalLanguage(unsigned value) { present = true; language = value; }
    OptionalLanguage(const OptionalLanguage &rhs) : present(rhs.present) { if (present) language = rhs.language; }
    ~OptionalLanguage() { present = false; }
};
class SessionExternalAuthRequest_FUN_1426c7eb0 {
public:
    SessionExternalAuthRequest_FUN_1426c7eb0(const Session*, const SteamExternalAuthInfo&, const char*, unsigned, OptionalLanguage, const AuthCallbackBase&);
    char requestStorage[0x22670];
    static void* operator new(size_t, void* storage) { return storage; }
};
struct OwnedRequest {
    void* job;
    void (*destroy)(void*);
    ~OwnedRequest() {
        if (destroy) destroy(job);
        job = 0;
    }
};

struct OwnedJob {
    void* job;
    void (*destroy)(void*);
    ~OwnedJob() {
        if (destroy) destroy(job);
        job = 0;
    }
};
struct JobOptions { void* context; JobOptions() : context(0) {} };
struct JobHandle_FUN_1425eede0 {
    JobHandle_FUN_1425eede0(OwnedJob&&);
    void* job;
    void (*destroy)(void*);
};
extern OwnedRequest impl_UniquePtrFactory_Create(SessionExternalAuthRequest_FUN_1426c7eb0*);
extern OwnedJob bnet_TransportFactory_Create(OwnedRequest&&, JobOptions);
extern void detail_Composite_Push(IJobCollection*, const JobHandle_FUN_1425eede0&);

typedef SessionExternalAuthRequest_FUN_1426c7eb0 SessionExternalAuthRequest;
typedef BoundCallback_FUN_14266bdd0 BoundCallback;
typedef JobHandle_FUN_1425eede0 JobHandle;

static inline SessionExternalAuthRequest* makeRequest(
    Session* const& session, const SteamExternalAuthInfo& info, const char* const& applicationId,
    const unsigned& provider, const unsigned& language, const BoundCallback& callback) {
    return new (impl_Memory_s_allocator(sizeof(SessionExternalAuthRequest)))
        SessionExternalAuthRequest(session, info, applicationId, provider, language, callback);
}

// src: RTTI bnet::GameAccountExternalAuthenticationFlow
GameAccountExternalAuthenticationFlow::GameAccountExternalAuthenticationFlow(
    Session* session, Credentials* credentials, const SteamExternalAuthInfo &info, unsigned provider,
    void* observer, void* context, void* completion)
    : AuthenticationFlow_FUN_1426be9a0(session, credentials, provider, observer, context, completion),
      externalAuthInfo((observerMethods = externalFlowObserverTable, info)) {
    if (credentials->Supports(2)) {
        detail_Composite_Push(this, JobHandle(bnet_TransportFactory_Create(
            impl_UniquePtrFactory_Create(makeRequest(
                session, info, bnet_GlobalInfo_GetProduct(session)->GetApplicationId(), provider,
                bnet_GlobalInfo_GetLanguage(session), BoundCallback(this, &GameAccountExternalAuthenticationFlow::bnet_GameAccountExternalAuthenticationFlow_OnSessionAuthenticated))),
            JobOptions())));
    }
    CollectionState* current = GetJobs();
    const size_t count = pending;
    if (current->Count() + count == 0)
        Fail(0x1000000000001ULL);
}
}
}   // namespace f4m_14266c650
#pragma pop_macro("externalFlowObserverTable")

// @f4 0x14266ccf0
// ?OnSessionAuthenticated@GameAccountExternalAuthenticationFlow@bnet@@AEAAX_K$$QEAVSessionAuthResult@2@W4BNetError@2@AEBVHttpResponseInfo@2@@Z
namespace f4m_14266cd00 {
extern void* (*impl_Memory_s_allocator)(unsigned int size);   // SDK alloc

namespace bnet
{
typedef void (*Deleter)(void*);

struct ConvertTag
{
    void* m_unused;
    ConvertTag() : m_unused(0) {}
};
}

class UpdateFirstPartyEntitlementRequest
{
public:
    UpdateFirstPartyEntitlementRequest(void* token, void* title, unsigned int flags, void* credentials, void* context, void* callback);
};

namespace bnet
{
namespace impl_UniquePtrFactory_Create
{
class RequestOwner
{
public:
    void* m_ptr;
    Deleter m_deleter;
    explicit RequestOwner(UpdateFirstPartyEntitlementRequest* ptr);
    ~RequestOwner()
    {
        if (m_deleter)
            m_deleter(m_ptr);
        m_ptr = 0;
    }
};
}
using impl_UniquePtrFactory_Create::RequestOwner;

namespace bnet_TransportFactory_Create
{
class HttpOwner
{
public:
    void* m_ptr;
    Deleter m_deleter;
    HttpOwner(RequestOwner&& other, ConvertTag tag = ConvertTag());
    ~HttpOwner()
    {
        if (m_deleter)
            m_deleter(m_ptr);
        m_ptr = 0;
    }
};
}
using bnet_TransportFactory_Create::HttpOwner;

namespace impl_UniquePtrFactory_StaticCast
{
class RequestPtr
{
public:
    void* m_ptr;
    Deleter m_deleter;
    RequestPtr(HttpOwner&& other);
    RequestPtr(const RequestPtr& other);
    ~RequestPtr();
};
}
using impl_UniquePtrFactory_StaticCast::RequestPtr;

struct TitleInfo
{
    char* bnet_GlobalInfo_GetProduct();
};

class SessionAuthResult
{
public:
    char* Token() { return m_end != m_begin ? m_begin : m_inline; }
    char* m_begin;
    char* m_unk08;
    char* m_end;
    char* m_unk18;
    char m_inline[0x200];
};

class Listener
{
public:
    virtual bool IsEnabled(int what) = 0;
};

struct CbBase
{
    virtual ~CbBase() {}
};

struct EntitlementCallback : CbBase
{
    EntitlementCallback(const EntitlementCallback& other);
    char m_data[0x458];
};

class Job
{
public:
    virtual void V0();
    __int64 m_unk08;
    __int64 m_unk10;
};

class IJobCollection
{
public:
    virtual void Add(RequestPtr request);
};

class GameAccountExternalAuthenticationFlow : public Job, public IJobCollection
{
public:
    void bnet_GameAccountExternalAuthenticationFlow_OnSessionAuthenticated(void* sender, SessionAuthResult& result, unsigned __int64 error, void* info);
    void bnet_GameAccountExternalAuthenticationFlow_OnVCCSFulfillmentFirstPartyUpdated(void* sender, void* result, unsigned __int64 error, void* info);
    void bnet_AuthenticationFlow_OnSessionAuthenticated(void* sender, SessionAuthResult& result, unsigned __int64 error, void* info);

    unsigned int Flags() const { return m_flags; }

    char m_unk20[0x138];
    Listener* m_listener;        // 158
    __int64 m_unk160;
    TitleInfo m_title;           // 168
    char m_unk169[3];
    unsigned int m_flags;        // 16c
    char m_unk170[0x10];
    struct Credentials { char m_data[0x430]; } m_credentials;   // 180
    bool m_updateEntitlement;    // 5b0
};

typedef void (GameAccountExternalAuthenticationFlow::*EntitlementMethod)(void* sender, void* result, unsigned __int64 error, void* info);

EntitlementCallback bnet_MakeCallback(GameAccountExternalAuthenticationFlow* flow, EntitlementMethod method);

template <class T, unsigned int Size, class A1, class A2, class A3, class A4, class A5, class A6>
__forceinline T* New(const A1& a1, const A2& a2, const A3& a3, const A4& a4, const A5& a5, const A6& a6)
{
    return new (impl_Memory_s_allocator(Size)) T(a1, a2, a3, const_cast<A4*>(&a4), a5, const_cast<A6*>(&a6));
}
}

// src: RTTI (bnet::GameAccountExternalAuthenticationFlow; the session handler its constructor binds)
void bnet::GameAccountExternalAuthenticationFlow::bnet_GameAccountExternalAuthenticationFlow_OnSessionAuthenticated(void* sender, SessionAuthResult& result, unsigned __int64 error, void* info)
{
    if (!error && m_listener->IsEnabled(10))
    {
        Add(HttpOwner(RequestOwner(New<UpdateFirstPartyEntitlementRequest, 0x22668>(
            result.Token(), &m_title, Flags(), m_credentials, m_title.bnet_GlobalInfo_GetProduct() + 0xb0,
            bnet_MakeCallback(this, &GameAccountExternalAuthenticationFlow::bnet_GameAccountExternalAuthenticationFlow_OnVCCSFulfillmentFirstPartyUpdated)))));
    }
    bnet_AuthenticationFlow_OnSessionAuthenticated(sender, result, error, info);
}
}   // namespace f4m_14266cd00
