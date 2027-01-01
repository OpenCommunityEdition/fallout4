#include "f4_common.h"
#include <new>

// @f4 0x142654c30
// ??0SessionAnonymousCreateFlow@bnet@@QEAA@AEBVGlobalInfo@1@PEBVIHttpConnectionProvider@1@AEAVIJobCollection@1@AEBVOnOperationCompleted@1@AEBV?$Callback@V?$UniquePtr@VAccountResult@bnet@@@bnet@@VAccount
namespace f4m_142654c40 {
namespace bnet {
class Session;
extern unsigned bnet_GetCurrentPlatform();
struct Credentials {
    virtual bool Supports(unsigned provider) = 0;
};
struct Job {
    virtual ~Job();
    virtual void Start();
    virtual void Stop();
    virtual void Reset();
    virtual void SetError(unsigned long long error);
    void Fail(unsigned long long error) { SetError(error); }
    char jobState[16];
};
struct IJobCollection {
    virtual ~IJobCollection();
    char collectionState[0x100];
};

struct AuthenticationFlow_FUN_1426be9a0 : Job, IJobCollection {
    AuthenticationFlow_FUN_1426be9a0(Session *, Credentials *, unsigned, void *, void *, void *);
    ~AuthenticationFlow_FUN_1426be9a0();
    const void *observableMethods;
};
class SessionAnonymousCreateFlow : public AuthenticationFlow_FUN_1426be9a0 {
  public:
    SessionAnonymousCreateFlow(Session *, Credentials *, void *, void *, void *);
    virtual ~SessionAnonymousCreateFlow();
    void bnet_AuthenticationFlow_OnSessionAuthenticated();
};
class SessionAuthResult {
  public:
    void *handle;
    char storage[0xa20];
};
class HttpResponseInfo;
class AnonymousAccountCallback {
  public:
    virtual ~AnonymousAccountCallback() {}
};
template <class Result, class Info> class Callback : public AnonymousAccountCallback {
  public:
    Callback();
    virtual ~Callback();
    long long id;
    bool enabled;
    Result result;
    void *request;
    int httpStatus;
    int resultCode;
    void *context;
    size_t responseLength;
    char response[512];
    size_t infoCapacity;
    size_t infoLength;
    char info[512];
};
typedef void (SessionAnonymousCreateFlow::*BoundMethod)();
template <class Base, class Flow> class CallbackBind : public Base {
  public:
    CallbackBind(Flow *owner, BoundMethod target) : flow(owner), method(target) {}
    virtual ~CallbackBind() {}
    Flow *flow;
    BoundMethod method;
};
typedef Callback<SessionAuthResult, HttpResponseInfo> AuthCallback;
class SessionAnonymousAccountCreateRequest {
  public:
    SessionAnonymousAccountCreateRequest(const Session *, const AnonymousAccountCallback &);
    char content[0x22670];
    static void *operator new(size_t, void *storage) { return storage; }
    static void operator delete(void *, void *) {}
};
struct OwnedJob {
    void *job;
    void (*destroy)(void *);
    ~OwnedJob() {
        if (destroy)
            destroy(job);
        job = 0;
    }
};
struct JobHandle_FUN_1425eede0 {
    JobHandle_FUN_1425eede0(OwnedJob &&);
    void *job;
    void (*destroy)(void *);
};
} // namespace bnet

using namespace bnet;
extern char DAT_14305a9f8[];
extern void *(*impl_Memory_s_allocator)(size_t);
extern OwnedJob impl_UniquePtrFactory_Create(SessionAnonymousAccountCreateRequest *);
struct JobOptions {
    void *context;
    JobOptions() : context(0) {}
};
extern OwnedJob bnet_TransportFactory_Create(OwnedJob &&, JobOptions);
extern void detail_Composite_Push(IJobCollection *, const JobHandle_FUN_1425eede0 &);
extern void bnet_SessionAuthResult_dtor(void *);
extern void bnet_SessionAuthResult_ctor(SessionAuthResult *);
template <class Result, class Info> Callback<Result, Info>::Callback() : id(-1), enabled(false) {
    bnet_SessionAuthResult_ctor(&result);
    request = 0;
    httpStatus = -1;
    resultCode = -1;
    responseLength = 0;
    response[0] = 0;
    infoLength = 0;
    info[0] = 0;
}
template <class Result, class Info> Callback<Result, Info>::~Callback() { bnet_SessionAuthResult_dtor(&result); }

namespace bnet {
template <class Request, class CallbackType>
inline Request *New(Session *session, const CallbackType &callback) {
    return new (impl_Memory_s_allocator(sizeof(Request))) Request(session, callback);
}
} // namespace bnet

// src: RTTI bnet::SessionAnonymousCreateFlow
SessionAnonymousCreateFlow::SessionAnonymousCreateFlow(Session *session, Credentials *credentials,
                                                       void *observer, void *context, void *completion)
    : AuthenticationFlow_FUN_1426be9a0(session, credentials, bnet_GetCurrentPlatform(), observer, context, completion) {
    observableMethods = DAT_14305a9f8;
    if (!credentials->Supports(2)) {
        Fail(0x1000000000001ULL);
    } else {
        typedef CallbackBind<AuthCallback, SessionAnonymousCreateFlow> Bound;
        detail_Composite_Push(this, JobHandle_FUN_1425eede0(bnet_TransportFactory_Create(
                                impl_UniquePtrFactory_Create(bnet::New<SessionAnonymousAccountCreateRequest>(
                                    session, Bound(this, &SessionAnonymousCreateFlow::bnet_AuthenticationFlow_OnSessionAuthenticated))),
                                JobOptions())));
    }
}
}   // namespace f4m_142654c40
