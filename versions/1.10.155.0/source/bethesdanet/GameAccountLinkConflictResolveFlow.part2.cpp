#include "f4_common.h"


// @f4 0x142669750
// ??0GameAccountLinkConflictResolveFlow@bnet@@QEAA@AEBVGlobalInfo@1@PEBVIHttpConnectionProvider@1@AEBVUser@1@2W4Platform@1@AEAVIJobCollection@1@AEBVOnOperationCompleted@1@AEBV?$Callback@V?$UniquePtr@VAc
namespace f4m_142669760 {
extern char DAT_14305e6d8[];

namespace bnet {

class GlobalInfo;
class User;

struct IHttpConnectionProvider {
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
    AuthenticationFlow_FUN_1426be9a0(GlobalInfo*, IHttpConnectionProvider*, unsigned, void*, void*, void*);
    ~AuthenticationFlow_FUN_1426be9a0();
    const void* observerMethods;
};

class SessionAuthResult {
public:
    void* handle;
    char storage[0xa28];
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

class GameAccountLinkConflictResolveFlow : public AuthenticationFlow_FUN_1426be9a0 {
public:
    typedef void (GameAccountLinkConflictResolveFlow::*Method)();
    GameAccountLinkConflictResolveFlow(GlobalInfo* globalInfo, IHttpConnectionProvider* provider,
                                                     User& user, User& otherUser, unsigned platform,
                                                     void* jobCollection, void* onOperationCompleted,
                                                     void* callback);
    virtual ~GameAccountLinkConflictResolveFlow();
    void bnet_AuthenticationFlow_OnSessionAuthenticated();
};

struct AuthCallbackBind_FUN_142669310 : AuthCallback {
    AuthCallbackBind_FUN_142669310(GameAccountLinkConflictResolveFlow* flow,
                                   GameAccountLinkConflictResolveFlow::Method method);
    GameAccountLinkConflictResolveFlow* flow;
    GameAccountLinkConflictResolveFlow::Method method;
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

extern void* impl_Memory_New(GlobalInfo*, User*, User*, const AuthCallback&);
extern OwnedRequest impl_UniquePtrFactory_Create(void* request);
extern OwnedJob bnet_TransportFactory_Create(OwnedRequest&&, JobOptions);
extern void detail_Composite_Push(IJobCollection*, const JobHandle_FUN_1425eede0&);

// src: PDB 1.10.155 bnet::GameAccountLinkConflictResolveFlow::GameAccountLinkConflictResolveFlow
GameAccountLinkConflictResolveFlow::GameAccountLinkConflictResolveFlow(
    GlobalInfo* globalInfo, IHttpConnectionProvider* provider, User& user, User& otherUser, unsigned platform,
    void* jobCollection, void* onOperationCompleted, void* callback)
    : AuthenticationFlow_FUN_1426be9a0(globalInfo, provider, platform, jobCollection, onOperationCompleted, callback) {
    observerMethods = DAT_14305e6d8;
    if (!provider->Supports(2)) {
        Fail(0x1000000000001ULL);
    } else {
        detail_Composite_Push(this, JobHandle_FUN_1425eede0(bnet_TransportFactory_Create(
                                impl_UniquePtrFactory_Create(impl_Memory_New(
                                    globalInfo, &user, &otherUser,
                                    AuthCallbackBind_FUN_142669310(
                                        this, &GameAccountLinkConflictResolveFlow::bnet_AuthenticationFlow_OnSessionAuthenticated))),
                                JobOptions())));
    }
}

}  // namespace bnet
}   // namespace f4m_142669760
