#include "f4_common.h"
#include <new>

// @f4 0x142668ca0
// ??0GameAccountLinkFlow@bnet@@QEAA@AEBVGlobalInfo@1@PEBVIHttpConnectionProvider@1@AEBVUser@1@AEBW4AuthScheme@1@PEBDW4Platform@1@AEAVIJobCollection@1@AEBVOnOperationCompleted@1@AEBV?$Callback@V?$UniqueP
namespace f4m_142668cb0 {
extern void* (*impl_Memory_s_allocator)(size_t);
extern void (*DAT_1465a34c0)(void*);
extern char DAT_14305e4b8[];

namespace bnet {

class GlobalInfo;
class User;
enum AuthScheme : int;
struct Credentials {
    virtual bool Supports(unsigned method) const = 0;
};

struct CollectionState {
    virtual ~CollectionState();
    virtual void Start();
    virtual void Stop();
    virtual void Reset();
    virtual void SetError(unsigned __int64 error);
    virtual size_t Count() const;
};

struct Job {
    virtual ~Job();
    virtual void Start();
    virtual void Stop();
    virtual void Reset();
    virtual void SetError(unsigned __int64 error);
    virtual void Cancel();
    virtual void Finish();
    virtual CollectionState* GetCollectionState();
    void Fail(unsigned __int64 error) { SetError(error); }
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
    AuthenticationFlow_FUN_1426be9a0(GlobalInfo*, Credentials*, unsigned, void*, void*, void*);
    ~AuthenticationFlow_FUN_1426be9a0();
    const void* observerMethods;
};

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

class ResultCallback {
public:
    virtual ~ResultCallback() {}
};

template<class Result, class Info> class Callback : public ResultCallback {
public:
    virtual ~Callback() { bnet_SessionAuthResult_dtor(&result); }
    __int64 id;
    bool enabled;
    Result result;
    void* request;
    Info info;
};

typedef Callback<SessionAuthResult, HttpResponseInfo> AuthCallback;

class GameAccountLinkFlow : public AuthenticationFlow_FUN_1426be9a0 {
public:
    typedef void (GameAccountLinkFlow::*Method)();
    GameAccountLinkFlow(GlobalInfo* session, Credentials* httpConnectionProvider, const User& user, const AuthScheme& scheme, const char* token,
                                          unsigned platform, void* jobCollection, void* onOperationCompleted,
                                          void* callback);
    virtual ~GameAccountLinkFlow();
    void bnet_AuthenticationFlow_OnSessionAuthenticated();
};

struct AuthCallbackBind_FUN_142668850 : AuthCallback {
    AuthCallbackBind_FUN_142668850(GameAccountLinkFlow* flow,
                                   GameAccountLinkFlow::Method method);
    GameAccountLinkFlow* flow;
    GameAccountLinkFlow::Method method;
};

class GameAccountLinkRequest {
public:
    GameAccountLinkRequest(const GlobalInfo&, const User&, const AuthScheme&, const char*, const AuthCallback&);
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

struct JobOptions {
    void* context;
    JobOptions() : context(0) {}
};

struct JobHandle_FUN_1425eede0 {
    JobHandle_FUN_1425eede0(OwnedJob&&);
    void* job;
    void (*destroy)(void*);
};

extern OwnedRequest impl_UniquePtrFactory_Create(GameAccountLinkRequest*);
extern OwnedJob bnet_TransportFactory_Create(OwnedRequest&&, JobOptions);
extern void detail_Composite_Push(IJobCollection*, const JobHandle_FUN_1425eede0&);

static inline GameAccountLinkRequest* makeRequest(
    GlobalInfo* const& session, const User& user, const AuthScheme& scheme, const char* token, const AuthCallback& callback) {
    return new (impl_Memory_s_allocator(sizeof(GameAccountLinkRequest)))
        GameAccountLinkRequest(*session, user, scheme, token, callback);
}

// src: PDB 1.10.155 bnet::GameAccountLinkFlow::GameAccountLinkFlow
GameAccountLinkFlow::GameAccountLinkFlow(
    GlobalInfo* session, Credentials* httpConnectionProvider, const User& user, const AuthScheme& scheme, const char* token, unsigned platform,
    void* jobCollection, void* onOperationCompleted, void* callback)
    : AuthenticationFlow_FUN_1426be9a0(session, httpConnectionProvider, platform, jobCollection,
                                        onOperationCompleted, callback) {
    observerMethods = DAT_14305e4b8;
    if (!httpConnectionProvider->Supports(2)) {
        Fail(0x1000000000001ULL);
    } else {
        detail_Composite_Push(this, JobHandle_FUN_1425eede0(bnet_TransportFactory_Create(
                                impl_UniquePtrFactory_Create(makeRequest(
                                    session, user, scheme, token,
                                    AuthCallbackBind_FUN_142668850(this,
                                                                   &GameAccountLinkFlow::bnet_AuthenticationFlow_OnSessionAuthenticated))),
                                JobOptions())));
    }
}
}
}   // namespace f4m_142668cb0
