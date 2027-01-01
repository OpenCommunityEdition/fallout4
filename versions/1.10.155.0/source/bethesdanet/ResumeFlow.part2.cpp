#include "f4_common.h"
#include <intrin.h>
#include <memory>

// @f4 0x1425fd6f0
// ??$DefaultData@VSessionAuthResult@bnet@@@?$Callback@VSessionAuthResult@bnet@@VHttpResponseInfo@2@@bnet@@AEAAXXZ
namespace f4m_1425fd700 {
void bnet_SessionAuthResult_op_assign(void* self, void* arg);
void bnet_SessionAuthResult_dtor(void* obj);

struct _FUN_1425fea60 {
    char data[0xa30];
    _FUN_1425fea60();
    ~_FUN_1425fea60() { bnet_SessionAuthResult_dtor(this); }
    operator void*() { return this; }
};

struct Target {
    char pad[0x18];
    void* field;
};

void bnet_Callback_DefaultData(Target* self) {
    bnet_SessionAuthResult_op_assign(&self->field, _FUN_1425fea60());
}
}   // namespace f4m_1425fd700

// @f4 0x1425ff93c
// ??_EResumeFlow@bnet@@WBCA@EAAPEAXI@Z
namespace f4m_1425ff790 {
// FUN_1425ff93c: bnet request completion step (reasoned: bnet unit, works on a request result
// that holds a 2000-character message plus two status words).

extern void (*DAT_1465a34c0)(void*);

struct Result_1425ff790
{
    Result_1425ff790() : pFirst(0), pEnd(0), uiSize(0)
    {
        aStorage[0] = 0;
        pLast = pFirst;
        pUnknown7F0 = 0;
        pUnknown7F8 = 0;
    }
    ~Result_1425ff790()
    {
        if (pFirst)
            DAT_1465a34c0(pFirst);
    }

    char* pFirst;
    char* pLast;
    char* pEnd;
    uint64_t uiSize;
    char aStorage[2000];   // inline text buffer
    void* pUnknown7F0;     // meaning unknown
    void* pUnknown7F8;     // meaning unknown
};

struct Handler_1425ff790
{
    virtual void UnknownVirtual00();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual void* UnknownVirtual18();

    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    void* pTarget;          // meaning unknown

    void bnet_Callback_SetStatus(void* pArg);
};


struct Context_1425ff790;
void bnet_InternalUser_SetSessionToken(Context_1425ff790* pContext, const Result_1425ff790* pResult);

struct State_1425ff790
{
    char aUnknown000[0x148];   // fields not used here
    Handler_1425ff790* pHandler;
    Handler_1425ff790* GetHandler() const { return pHandler; }
    uint64_t uiUnknown150;     // meaning unknown
    uint64_t uiUnknown158;     // meaning unknown
    float fTime;               // name is a guess
    float fStep;               // name is a guess
    long lPending;             // name is a guess (counter dropped by one)
};

struct Extra_1425ff790
{
    char aUnknown000[0x190];   // fields not used here
    uint64_t uiValue;
};

struct Network_1425ff790
{
    char aUnknown00000[0x1a5cc];   // fields not used here
    long lShutdown;                // name is a guess (non-zero skips the work)
};

extern Network_1425ff790* bnet_g_bnet;

struct Request_1425ff790
{
    State_1425ff790* pState;
    Extra_1425ff790* pExtra;
    Context_1425ff790* pContext;

    void FUN_1425ff93c(void* pUnused, const Result_1425ff790* pResult, void* pTarget, void* pArg);
};

void Request_1425ff790::FUN_1425ff93c(void* pUnused, const Result_1425ff790* pResult, void* pTarget, void* pArg)
{
    long lValue = _InterlockedOr(&bnet_g_bnet->lShutdown, 0);

    if (lValue == 0)
    {
        if (pTarget)
        {
            if (pState->GetHandler()->UnknownVirtual18() == 0)
            {
                pState->GetHandler()->pTarget = pTarget;
                pState->GetHandler()->bnet_Callback_SetStatus(pArg);
            }
            Result_1425ff790 kResult;
            bnet_InternalUser_SetSessionToken(pContext, &kResult);
        }
        else
        {
            bnet_InternalUser_SetSessionToken(pContext, pResult);
        }
        pExtra->uiValue = 0;
    }

    _InterlockedExchangeAdd(&pState->lPending, -1);
    pState->fTime += pState->fStep;
}
}   // namespace f4m_1425ff790

// @f4 0x142600100
// ?LogResume@ResumeFlow@bnet@@AEAAHAEBVGlobalInfo@2@@Z
namespace f4m_142600110 {
namespace bnet {
    enum BNetError : int;
    namespace _impl {
        class AsyncOperation;
        template<class Operation, class Error> class Observable;
        template<class T> class Observer {
        public:
            ~Observer() { Release(); }
            void Release();
        private:
            void* fields[4];
        };
    }
    class BaseCallback {
    public:
        virtual ~BaseCallback() {}
    };
}
typedef bnet::_impl::Observer<bnet::_impl::Observable<bnet::_impl::AsyncOperation, bnet::BNetError> > OperationObserver;

struct RequestContext;
struct RequestCapture {
    RequestContext* context;
    explicit RequestCapture(RequestContext* ctx) : context(ctx) {}
};

struct ResponseCallback : bnet::BaseCallback {
    unsigned char fields[0x440];
    RequestContext* context;
};

struct PlainResponseCallback : bnet::BaseCallback {
    unsigned char fields[0x440];
    RequestContext* context;
};

struct ServiceState {
    unsigned char beforeHandle[0x5a0];
    void* handle;
    unsigned char beforeFlag[0x634 - 0x5a8];
    bool flag;
};

struct ServiceHandle {
    void* value;
};
struct Services {
    const ServiceState& bnet_GlobalInfo_GetProduct();
    ServiceHandle bnet_GlobalInfo_GetSuspendTimePoint();
};
ResponseCallback bnet_MakeCallback(const RequestCapture&);
PlainResponseCallback bnet_MakeCallback_2(const RequestCapture&);
OperationObserver bnet_EventLog_LogDelayedGameStopEvent(unsigned int, void*, const bnet::BaseCallback&);
OperationObserver bnet_EventLog_LogGameStartEvent(unsigned int, const bnet::BaseCallback&);

int bnet_ResumeFlow_LogResume(RequestContext* context, Services* services)
{
    if (!services->bnet_GlobalInfo_GetProduct().flag && services->bnet_GlobalInfo_GetProduct().handle)
        return 0;
    bnet_EventLog_LogDelayedGameStopEvent(2, services->bnet_GlobalInfo_GetSuspendTimePoint().value, bnet_MakeCallback(RequestCapture(context)));
    bnet_EventLog_LogGameStartEvent(2, bnet_MakeCallback_2(RequestCapture(context)));
    return 2;
}
}   // namespace f4m_142600110

// @f4 0x142600380
// ?PushResumeSteps@ResumeFlow@bnet@@AEAAXAEBVGlobalInfo@2@@Z
namespace f4m_142600390 {
namespace bnet {
struct FixedString512 {
    size_t capacity, length;
    char text[512];
    FixedString512() : length(0) { text[0] = 0; }
    void clear() {
        length = 0;
        text[0] = 0;
    }
    void appendAndClear(FixedString512 &, size_t);
};
class HttpResponseInfo {
public:
    __int64 status;
    FixedString512 headers, message;
    HttpResponseInfo() : status(-1) {}
    void moveFrom(HttpResponseInfo &other) {
        size_t headerLength = other.headers.length;
        status = other.status;
        headers.clear();
        headers.appendAndClear(other.headers, headerLength);
        message.clear();
        message.appendAndClear(other.message, other.message.length);
    }
};
class SessionAuthResult {
public:
    void* handle;
    char storage[0xa20];
};
extern void bnet_SessionAuthResult_dtor(SessionAuthResult*);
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

struct Flow;
struct Session;
struct Account {
    std::shared_ptr<Session> bnet_UserProcessor_GetUser();
};
struct AuthCapture {
    Flow* flow;
    Account* account;
    Session* session;
};
struct BoundCallback : AuthCallback {
    AuthCapture capture;
};
extern BoundCallback bnet_MakeCallback_3(const AuthCapture&);
struct OperationObserver {
    char state[32];
    ~OperationObserver();
};
extern void impl_Observer_Release(OperationObserver*);
inline OperationObserver::~OperationObserver() { impl_Observer_Release(this); }
extern OperationObserver bnet_Session_Resume(Session*, const AuthCallback&);
typedef std::shared_ptr<Account> AccountPtr;
struct AccountList {
    AccountPtr* first;
    AccountPtr* limit;
    size_t capacity, count;
    AccountPtr local[1];
    AccountPtr* begin() { return first != limit ? first : local; }
    AccountPtr* end() { return first != limit ? first + count : local + count; }
};
struct AccountCollection {
    char header[32];
    AccountList accounts;
};
struct RequestContext;
extern AccountCollection* bnet_GlobalInfo_GetUserQueue(RequestContext*);
struct Service {
    char serviceState[0x1a5cc];
    volatile long authState;
    char authData[0x1c7c0 - 0x1a5d0];
    volatile long progress;
};
extern Service* bnet_g_bnet;
extern const float DAT_142c48d60;
struct ResultCallback {
    char state[0x18];
    unsigned __int64 error;
    HttpResponseInfo info;
};
struct Flow {
    char flowData[0x148];
    ResultCallback* callback;
    char progressData[0x10];
    int completed;
    float progressPerJob;
    long pending;
    int bnet_ResumeFlow_LogResume();
    void bnet_ResumeFlow_PushResumeSteps(RequestContext*);
};
extern void detail_FixedString_Append(FixedString512*, const char*, size_t);
inline void FixedString512::appendAndClear(FixedString512& source, size_t count) {
    detail_FixedString_Append(this, source.text, count);
    source.clear();
}
// src: authentication session callbacks and per-job progress
void Flow::bnet_ResumeFlow_PushResumeSteps(RequestContext* context) {
    completed = 0;
    int jobCount = bnet_ResumeFlow_LogResume();
    _InterlockedExchange(&bnet_g_bnet->progress, 0);
    AccountList& accounts = bnet_GlobalInfo_GetUserQueue(context)->accounts;
    for (AccountPtr* current = accounts.begin(), *end = accounts.end(); current != end; ++current) {
        Account* account = current->get();
        std::shared_ptr<Session> session = account->bnet_UserProcessor_GetUser();
        if (session && !_InterlockedOr(&bnet_g_bnet->authState, 0)) {
            Session* activeSession = session.get();
            AuthCapture capture = {this, account, activeSession};
            bnet_Session_Resume(activeSession, bnet_MakeCallback_3(capture));
        }
        ++jobCount;
    }
    if (jobCount == 0) {
        callback->error = 0;
        HttpResponseInfo info;
        callback->info.moveFrom(info);
    } else {
        progressPerJob = DAT_142c48d60 / jobCount;
    }
    _InterlockedExchange(&pending, jobCount);
}
}
}   // namespace f4m_142600390
