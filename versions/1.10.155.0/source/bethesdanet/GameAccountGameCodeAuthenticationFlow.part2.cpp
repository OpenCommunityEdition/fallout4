#include "f4_common.h"
#include <new>

// @f4 0x14266e090
// ??0GameAccountGameCodeAuthenticationFlow@bnet@@QEAA@AEBVGlobalInfo@1@PEBVIHttpConnectionProvider@1@PEBDW4Platform@1@AEAVIJobCollection@1@AEBVOnOperationCompleted@1@AEBV?$Callback@V?$UniquePtr@VAccount
namespace f4m_14266e0a0 {
extern void* (*impl_Memory_s_allocator)(size_t);
extern void (*DAT_1465a34c0)(void*);
extern char DAT_14305f428[];

namespace bnet {

class Session;
struct SessionInfo {
    char sessionState[0x1f8];
    char applicationId[1];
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
    AuthenticationFlow_FUN_1426be9a0(Session*, Credentials*, unsigned, void*, void*, void*);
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

class GameAccountGameCodeAuthenticationFlow : public AuthenticationFlow_FUN_1426be9a0 {
public:
    typedef void (GameAccountGameCodeAuthenticationFlow::*Method)();
    GameAccountGameCodeAuthenticationFlow(Session* session, Credentials* httpConnectionProvider, char* gameCode,
                                          unsigned platform, void* jobCollection, void* onOperationCompleted,
                                          void* callback);
    virtual ~GameAccountGameCodeAuthenticationFlow();
    void bnet_AuthenticationFlow_OnSessionAuthenticated();
};

struct AuthCallbackBind_FUN_14266dc50 : AuthCallback {
    AuthCallbackBind_FUN_14266dc50(GameAccountGameCodeAuthenticationFlow* flow,
                                   GameAccountGameCodeAuthenticationFlow::Method method);
    GameAccountGameCodeAuthenticationFlow* flow;
    GameAccountGameCodeAuthenticationFlow::Method method;
};

class GameAccountGameCodeAuthRequest_FUN_1426c8420 {
public:
    GameAccountGameCodeAuthRequest_FUN_1426c8420(const Session*, char*, char*, const AuthCallback&);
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

extern OwnedRequest impl_UniquePtrFactory_Create(GameAccountGameCodeAuthRequest_FUN_1426c8420*);
extern OwnedJob bnet_TransportFactory_Create(OwnedRequest&&, JobOptions);
extern void detail_Composite_Push(IJobCollection*, const JobHandle_FUN_1425eede0&);

static inline GameAccountGameCodeAuthRequest_FUN_1426c8420* makeRequest(
    Session* const& session, char* const& gameCode, char* const& applicationId, const AuthCallback& callback) {
    return new (impl_Memory_s_allocator(sizeof(GameAccountGameCodeAuthRequest_FUN_1426c8420)))
        GameAccountGameCodeAuthRequest_FUN_1426c8420(session, gameCode, applicationId, callback);
}

// src: PDB 1.10.155 bnet::GameAccountGameCodeAuthenticationFlow::GameAccountGameCodeAuthenticationFlow
GameAccountGameCodeAuthenticationFlow::GameAccountGameCodeAuthenticationFlow(
    Session* session, Credentials* httpConnectionProvider, char* gameCode, unsigned platform,
    void* jobCollection, void* onOperationCompleted, void* callback)
    : AuthenticationFlow_FUN_1426be9a0(session, httpConnectionProvider, platform, jobCollection,
                                        onOperationCompleted, callback) {
    observerMethods = DAT_14305f428;
    if (!httpConnectionProvider->Supports(2)) {
        Fail(0x1000000000001ULL);
    } else {
        detail_Composite_Push(this, JobHandle_FUN_1425eede0(bnet_TransportFactory_Create(
                                impl_UniquePtrFactory_Create(makeRequest(
                                    session, gameCode, bnet_GlobalInfo_GetProduct(session)->applicationId,
                                    AuthCallbackBind_FUN_14266dc50(this,
                                                                   &GameAccountGameCodeAuthenticationFlow::bnet_AuthenticationFlow_OnSessionAuthenticated))),
                                JobOptions())));
    }
}
}
}   // namespace f4m_14266e0a0
