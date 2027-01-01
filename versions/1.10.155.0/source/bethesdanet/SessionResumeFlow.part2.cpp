#include "f4_common.h"
#include <new>

// @f4 0x14266eb10
// ??0SessionResumeFlow@bnet@@QEAA@AEBVGlobalInfo@1@PEBVIHttpConnectionProvider@1@PEBDW4Platform@1@AEAVIJobCollection@1@AEBVOnOperationCompleted@1@AEBV?$Callback@V?$UniquePtr@VAccountResult@bnet@@@bnet@@
#pragma push_macro("resumeFlowObserverTable")
namespace f4m_14266eb20 {
extern void* (*impl_Memory_s_allocator)(size_t);
extern void (*DAT_1465a34c0)(void*);
namespace bnet {
class Session;
class ResumeData;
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
    const void* observerMethods;
};
class SessionResumeFlow : public AuthenticationFlow_FUN_1426be9a0 {
public:
    SessionResumeFlow(Session*, Credentials*, const ResumeData*, unsigned, void*, void*, void*);
    virtual ~SessionResumeFlow();
    void bnet_AuthenticationFlow_OnSessionAuthenticated();
};
#define resumeFlowObserverTable DAT_14305f648
extern char resumeFlowObserverTable[];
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
class SessionResumeCallback {
public:
    virtual ~SessionResumeCallback() {}
};
template<class Result, class Info> class Callback : public SessionResumeCallback {
public:
    virtual ~Callback() { bnet_SessionAuthResult_dtor(&result); }
    int64_t id;
    bool enabled;
    Result result;
    void* request;
    Info info;
};
typedef Callback<SessionAuthResult, HttpResponseInfo> AuthCallback;
struct BoundCallback_FUN_14266e6e0 : AuthCallback {
    typedef void (SessionResumeFlow::*Method)();
    BoundCallback_FUN_14266e6e0(SessionResumeFlow*, Method);
    SessionResumeFlow* flow;
    Method method;
};
class SessionResumeRequest_FUN_1426b9ec0 {
public:
    SessionResumeRequest_FUN_1426b9ec0(const ResumeData*, const Session*, const SessionResumeCallback&);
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
extern OwnedRequest impl_UniquePtrFactory_Create(SessionResumeRequest_FUN_1426b9ec0*);
extern OwnedJob bnet_TransportFactory_Create(OwnedRequest&&, JobOptions);
extern void detail_Composite_Push(IJobCollection*, const JobHandle_FUN_1425eede0&);

typedef SessionResumeRequest_FUN_1426b9ec0 SessionResumeRequest;
typedef BoundCallback_FUN_14266e6e0 BoundCallback;
typedef JobHandle_FUN_1425eede0 JobHandle;

static inline SessionResumeRequest* makeRequest(
    const ResumeData* resumeData, Session* session, const BoundCallback& callback) {
    return new (impl_Memory_s_allocator(sizeof(SessionResumeRequest)))
        SessionResumeRequest(resumeData, session, callback);
}

// src: RTTI bnet::SessionResumeFlow
SessionResumeFlow::SessionResumeFlow(
    Session* session, Credentials* credentials, const ResumeData* resumeData, unsigned provider,
    void* observer, void* context, void* completion)
    : AuthenticationFlow_FUN_1426be9a0(session, credentials, provider, observer, context, completion) {
    observerMethods = resumeFlowObserverTable;
    if (credentials->Supports(2)) {
        detail_Composite_Push(this, JobHandle(bnet_TransportFactory_Create(
            impl_UniquePtrFactory_Create(makeRequest(resumeData, session, BoundCallback(this, &SessionResumeFlow::bnet_AuthenticationFlow_OnSessionAuthenticated))),
            JobOptions())));
    }
    CollectionState* current = GetJobs();
    const size_t count = pending;
    if (current->Count() + count == 0)
        Fail(0x1000000000001ULL);
}
}
}   // namespace f4m_14266eb20
#pragma pop_macro("resumeFlowObserverTable")
