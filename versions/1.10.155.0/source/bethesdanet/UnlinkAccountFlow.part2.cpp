#include "f4_common.h"
#include <new>
#include <emmintrin.h>

// @f4 0x14265b970
// ??0UnlinkAccountFlow@bnet@@QEAA@AEBVGlobalInfo@1@AEBVUser@1@AEBW4AuthScheme@1@PEBDAEBVOnOperationCompleted@1@AEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@1@@Z
namespace f4m_14265b980 {
extern const char DAT_142c4bb83[];
extern void *(*impl_Memory_s_allocator)(size_t);
extern void (*DAT_1465a34c0)(void *);
struct CbBase_1426c3df0 {
  virtual ~CbBase_1426c3df0() {}
};
namespace bnet {
extern const char* bnet_User_GetUsername(const void*);
struct JobHandle_FUN_1425eede0;
struct Job {
  virtual ~Job();
  char state[16];
};
struct IJobCollection {
  virtual void detail_Composite_Push(JobHandle_FUN_1425eede0);
  char collectionState[0x100];
};
namespace ta {
struct NonThreadSafe;
struct ErrorPropagation;
} // namespace ta
struct Composite_FUN_1425fbc10 : Job, IJobCollection {
  Composite_FUN_1425fbc10();
  virtual ~Composite_FUN_1425fbc10();
};
template <class Threading, class Errors>
class Sequence : public Composite_FUN_1425fbc10 {
public:
  virtual ~Sequence() {}
};
enum BNetError { success };
namespace _impl {
class AsyncOperation;
template <class Operation, class Error> class Observable {
public:
  Observable();
  virtual ~Observable();
  void *observer;
  void *GetObserver() const { return observer; }
  char state[0x18];
};
} // namespace _impl
class UpgradeTokenResult;
template <class T> class UniquePtr {
public:
  T *ptr;
  void (*destroy)(T *);
  UniquePtr() : ptr(0), destroy(0) {}
  ~UniquePtr() {
    if (destroy)
      destroy(ptr);
  }
};
struct FixedText {
  size_t length;
  char text[512];
  FixedText() : length(0) { text[0] = 0; }
};
class HttpResponseInfo {
public:
  int status, code;
  size_t headerCapacity;
  FixedText headers;
  size_t messageCapacity;
  FixedText message;
  HttpResponseInfo() : status(-1), code(-1) {}
};

template <class Result, class Info> class Callback : public CbBase_1426c3df0 {
public:
  long long id;
  bool enabled;
  Result result;
  void *pending;
  Info info;
  Callback() : id(-1), enabled(false), pending(0) {}
  virtual ~Callback() {}
};
template <class Base, class Flow> class CallbackBind : public Base {
public:
  typedef void (Flow::*Method)();
  Flow *flow;
  Method method;
  CallbackBind(Flow *owner, Method target) : flow(owner), method(target) {}
  virtual ~CallbackBind() {}
};
class TokenUpgradeRequest;
struct OwnedRequest_FUN_1425e0700 {
  explicit OwnedRequest_FUN_1425e0700(TokenUpgradeRequest*);
  void *job;
  void (*destroy)(void *);
  ~OwnedRequest_FUN_1425e0700() {
    if (destroy)
      destroy(job);
    job = 0;
  }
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
struct JobOptions {
  void *context;
  JobOptions() : context(0) {}
};
struct JobHandle_FUN_1425eede0 {
  JobHandle_FUN_1425eede0(OwnedJob &&);

private:
  JobHandle_FUN_1425eede0(const JobHandle_FUN_1425eede0 &);

public:
  ~JobHandle_FUN_1425eede0() {
    if (destroy)
      destroy(job);
    job = 0;
  }
  void *job;
  void (*destroy)(void *);
};
struct UpgradeDetails {
    UpgradeDetails(unsigned kind, const char* user, const char* credential, unsigned challenge, const char* response)
        : desiredTokenType(kind), username(user), password(credential), question(challenge), answer(response) {}
    unsigned desiredTokenType;
    const char* username;
    const char* password;
    unsigned question;
    const char* answer;
};
class TokenUpgradeRequest {
public:
  TokenUpgradeRequest(const void *, const void *, const UpgradeDetails &, int, const CbBase_1426c3df0 &);
  char requestStorage[0x22670];
  static void *operator new(size_t, void *storage) { return storage; }
};

extern OwnedJob bnet_TransportFactory_Create(OwnedRequest_FUN_1425e0700 &&, JobOptions);

extern unsigned bnet_GetCurrentPlatform();
struct Result {
  void *methods;
  void *observer;
};
struct ResultHolder;
struct Completion {
  virtual ~Completion();
  virtual void UnresolvedSlot1();
  virtual void UnresolvedSlot2();
  virtual void UnresolvedSlot3();
  virtual void CloneInto(ResultHolder &) const;
};
struct ResultHolder {
  Result *result;
  void (*destroy)(void *);
  ResultHolder(const Completion &c) { c.CloneInto(*this); }
  ~ResultHolder() {
    if (destroy)
      destroy(result);
  }
  Result *operator->() const { return result; }
};
struct SessionContext { SessionContext(const SessionContext&) {} };
class UnlinkAccountFlow
    : public Sequence<ta::NonThreadSafe, ta::ErrorPropagation>,
      public _impl::Observable<_impl::AsyncOperation, BNetError> {
public:
  UnlinkAccountFlow(const SessionContext& session, const void*, const unsigned&, const char*, const void* const&, const Completion&);
  virtual ~UnlinkAccountFlow();
  void bnet_UnlinkAccountFlow_OnTokenUpgraded();
  const void *context;
  ResultHolder output;
  bool active, cancelled;
  int status;
  unsigned provider;
};
typedef CallbackBind<Callback<UniquePtr<UpgradeTokenResult>, HttpResponseInfo>, UnlinkAccountFlow> CompletionCallback;

inline TokenUpgradeRequest* MakeRequest(SessionContext session, const void* const& token, const UpgradeDetails& details,
                                        const int& language, const CompletionCallback& callback) {
    return new (impl_Memory_s_allocator(sizeof(TokenUpgradeRequest))) TokenUpgradeRequest(&session, token, details, language, callback);
}

// src: RTTI bnet::UnlinkAccountFlow
UnlinkAccountFlow::UnlinkAccountFlow(const SessionContext& session, const void* token, const unsigned& platform,
                                     const char* password, const void* const& owner,
                                     const Completion& completion)
    : context(owner), output(completion), cancelled(false), status(0), provider(platform) {
    output->observer = GetObserver();
    const char* username = bnet_User_GetUsername(token);
    UpgradeDetails details(1, username, password, 0, DAT_142c4bb83);


    detail_Composite_Push(bnet_TransportFactory_Create(
        OwnedRequest_FUN_1425e0700(MakeRequest(session, token, details, bnet_GetCurrentPlatform(),
            CompletionCallback(this, &UnlinkAccountFlow::bnet_UnlinkAccountFlow_OnTokenUpgraded))),
        JobOptions()));
}
}
}   // namespace f4m_14265b980

// @f4 0x14265bbe0
// ??0UnlinkAccountFlow@bnet@@QEAA@AEBVGlobalInfo@1@AEBVUser@1@AEBW4AuthScheme@1@W4SecretQuestion@1@PEBDAEBVOnOperationCompleted@1@AEBV?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@1@@Z
namespace f4m_14265bbf0 {
extern const char DAT_142c4bb83[];
extern void *(*impl_Memory_s_allocator)(size_t);
extern void (*DAT_1465a34c0)(void *);
struct CbBase_1426c3df0 {
  virtual ~CbBase_1426c3df0() {}
};
namespace bnet {
struct JobHandle_FUN_1425eede0;
struct Job {
  virtual ~Job();
  char state[16];
};
struct IJobCollection {
  virtual void detail_Composite_Push(JobHandle_FUN_1425eede0);
  char collectionState[0x100];
};
namespace ta {
struct NonThreadSafe;
struct ErrorPropagation;
} // namespace ta
struct Composite_FUN_1425fbc10 : Job, IJobCollection {
  Composite_FUN_1425fbc10();
  virtual ~Composite_FUN_1425fbc10();
};
template <class Threading, class Errors>
class Sequence : public Composite_FUN_1425fbc10 {
public:
  virtual ~Sequence() {}
};
enum BNetError { success };
namespace _impl {
class AsyncOperation;
template <class Operation, class Error> class Observable {
public:
  Observable();
  virtual ~Observable();
  void *observer;
  void *GetObserver() const { return observer; }
  char state[0x18];
};
} // namespace _impl
class UpgradeTokenResult;
template <class T> class UniquePtr {
public:
  T *ptr;
  void (*destroy)(T *);
  UniquePtr() : ptr(0), destroy(0) {}
  ~UniquePtr() {
    if (destroy)
      destroy(ptr);
  }
};
struct FixedText {
  size_t length;
  char text[512];
  FixedText() : length(0) { text[0] = 0; }
};
class HttpResponseInfo {
public:
  int status, code;
  size_t headerCapacity;
  FixedText headers;
  size_t messageCapacity;
  FixedText message;
  HttpResponseInfo() : status(-1), code(-1) {}
};

template <class Result, class Info> class Callback : public CbBase_1426c3df0 {
public:
  long long id;
  bool enabled;
  Result result;
  void *pending;
  Info info;
  Callback() : id(-1), enabled(false), pending(0) {}
  virtual ~Callback() {}
};
template <class Base, class Flow> class CallbackBind : public Base {
public:
  typedef void (Flow::*Method)();
  Flow *flow;
  Method method;
  CallbackBind(Flow *owner, Method target) : flow(owner), method(target) {}
  virtual ~CallbackBind() {}
};
class TokenUpgradeRequest;
struct OwnedRequest_FUN_1425e0700 {
  explicit OwnedRequest_FUN_1425e0700(TokenUpgradeRequest*);
  void *job;
  void (*destroy)(void *);
  ~OwnedRequest_FUN_1425e0700() {
    if (destroy)
      destroy(job);
    job = 0;
  }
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
struct JobOptions {
  void *context;
  JobOptions() : context(0) {}
};
struct JobHandle_FUN_1425eede0 {
  JobHandle_FUN_1425eede0(OwnedJob &&);

private:
  JobHandle_FUN_1425eede0(const JobHandle_FUN_1425eede0 &);

public:
  ~JobHandle_FUN_1425eede0() {
    if (destroy)
      destroy(job);
    job = 0;
  }
  void *job;
  void (*destroy)(void *);
};
struct UpgradeDetails {
    UpgradeDetails(unsigned kind, const char* user, const char* credential, unsigned challenge, const char* response)
        : desiredTokenType(kind), username(user), password(credential), question(challenge), answer(response) {}
    unsigned desiredTokenType;
    const char* username;
    const char* password;
    unsigned question;
    const char* answer;
};
class TokenUpgradeRequest {
public:
  TokenUpgradeRequest(const void *, const void *, const UpgradeDetails &, int, const CbBase_1426c3df0 &);
  char requestStorage[0x22670];
  static void *operator new(size_t, void *storage) { return storage; }
};

extern OwnedJob bnet_TransportFactory_Create(OwnedRequest_FUN_1425e0700 &&, JobOptions);

extern unsigned bnet_GetCurrentPlatform();
struct Result {
  void *methods;
  void *observer;
};
struct ResultHolder;
struct Completion {
  virtual ~Completion();
  virtual void UnresolvedSlot1();
  virtual void UnresolvedSlot2();
  virtual void UnresolvedSlot3();
  virtual void CloneInto(ResultHolder &) const;
};
struct ResultHolder {
  Result *result;
  void (*destroy)(void *);
  ResultHolder(const Completion &c) { c.CloneInto(*this); }
  ~ResultHolder() {
    if (destroy)
      destroy(result);
  }
  Result *operator->() const { return result; }
};
struct SessionContext { SessionContext(const SessionContext&) {} };
class UnlinkAccountFlow
    : public Sequence<ta::NonThreadSafe, ta::ErrorPropagation>,
      public _impl::Observable<_impl::AsyncOperation, BNetError> {
public:
  UnlinkAccountFlow(const SessionContext& session, const void*, const unsigned&, unsigned, const char*, const void* const&, const Completion&);
  virtual ~UnlinkAccountFlow();
  void bnet_UnlinkAccountFlow_OnTokenUpgraded();
  const void *context;
  ResultHolder output;
  bool active, cancelled;
  int status;
  unsigned provider;
};
typedef CallbackBind<Callback<UniquePtr<UpgradeTokenResult>, HttpResponseInfo>, UnlinkAccountFlow> CompletionCallback;

inline TokenUpgradeRequest* MakeRequest(SessionContext session, const void* const& token, const UpgradeDetails& details,
                                        const int& language, const CompletionCallback& callback) {
    return new (impl_Memory_s_allocator(sizeof(TokenUpgradeRequest))) TokenUpgradeRequest(&session, token, details, language, callback);
}

// src: RTTI bnet::UnlinkAccountFlow
UnlinkAccountFlow::UnlinkAccountFlow(const SessionContext& session, const void* token, const unsigned& platform,
                                     unsigned question, const char* answer, const void* const& owner,
                                     const Completion& completion)
    : context(owner), output(completion), cancelled(false), status(0), provider(platform) {
    output->observer = GetObserver();
    UpgradeDetails details(2, DAT_142c4bb83, DAT_142c4bb83, question, answer);


    detail_Composite_Push(bnet_TransportFactory_Create(
        OwnedRequest_FUN_1425e0700(MakeRequest(session, token, details, bnet_GetCurrentPlatform(),
            CompletionCallback(this, &UnlinkAccountFlow::bnet_UnlinkAccountFlow_OnTokenUpgraded))),
        JobOptions()));
}
}
}   // namespace f4m_14265bbf0

// @f4 0x14265c820
// ?OnTokenUpgraded@UnlinkAccountFlow@bnet@@IEAAX_K$$QEAV?$UniquePtr@VUpgradeTokenResult@bnet@@@2@W4BNetError@2@AEBVHttpResponseInfo@2@@Z
namespace f4m_14265c830 {
extern void* (*impl_Memory_s_allocator)(unsigned int size);   // SDK alloc

struct GlobalInfo
{
};
enum AuthScheme { kAuthSchemeNone };
enum Platform { kPlatformNone };
struct CbBase_142625850
{
    virtual ~CbBase_142625850() {}
};

namespace bnet_std
{
struct void_t {};
}

namespace bnet
{
typedef void (*Deleter)(void*);
class HttpResponseInfo
{
public:
    __int64 m_code;
};
enum BNetError : unsigned __int64 { kBNetErrorNone, kBNetErrorCancelled = 0x3000000000008 };

struct ConvertTag
{
    void* m_unused;
    ConvertTag() : m_unused(0) {}
};

class AccountUnlinkingRequest
{
public:
    AccountUnlinkingRequest(GlobalInfo& info, char* token, AuthScheme scheme, Platform platform, const CbBase_142625850& callback);
};
}

namespace bnet
{
namespace impl_UniquePtrFactory_Create
{
class RequestOwner
{
public:
    void* m_ptr;
    Deleter m_deleter;
    explicit RequestOwner(AccountUnlinkingRequest* ptr);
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

struct ShortText
{
    ShortText() : m_length(0) { m_text[0] = 0; }
    __int64 m_length;
    char m_text[0x208];
};

struct LongText
{
    LongText() : m_length(0) { m_text[0] = 0; }
    __int64 m_length;
    char m_text[0x200];
};


template <class R, class I>
class Callback : public CbBase_142625850
{
public:
    typedef R Result;
    Callback() : m_unk08(-1), m_unk10(false), m_unk18(0), m_unk20(-1) {}
    virtual ~Callback() {}
    virtual void Invoke(R& result, I info) = 0;

    __int64 m_unk08;
    bool m_unk10;
    R m_result;
    __int64 m_unk18;
    __int64 m_unk20;
    __int64 m_unk28;
    ShortText m_text30;
    LongText m_text240;
};

template <class C, class O>
class CallbackBind : public C
{
public:
    typedef typename C::Result R;
    typedef void (O::*Method)(R& result, HttpResponseInfo info);

    CallbackBind(O* obj, Method method) : m_obj(obj), m_method(method) {}
    virtual void Invoke(R& result, HttpResponseInfo info) {}

    O* m_obj;
    Method m_method;
};

class SessionToken
{
public:
    char* Token()
    {
        return Size() == 0 ? m_inline : m_begin;
    }
    unsigned __int64 Size() const { return m_end - m_begin; }
    char* m_begin;
    char* m_unk08;
    char* m_end;
    char* m_unk18;
    char m_inline[0x200];
};

class UpgradeTokenResult
{
public:
    SessionToken m_token;
};

template <class T>
class UniquePtr
{
public:
    T* operator->() const { return m_ptr; }
    T* m_ptr;
    Deleter m_deleter;
};

struct Operation
{
    // The fields before the error code are not mapped yet: reached by offset.
    BNetError& Error() { return *reinterpret_cast<BNetError*>(reinterpret_cast<char*>(this) + 0x18); }
    void bnet_Callback_SetStatus(const HttpResponseInfo& info);
};

class IOperationSink
{
public:
    virtual void V0();
    virtual void V1();
};

struct SinkRef
{
    IOperationSink* m_sink;
};

struct SinkPtr
{
    IOperationSink* m_ptr;
    Deleter m_deleter;
    ~SinkPtr() { if (m_deleter) m_deleter(m_ptr); }
};

SinkPtr impl_UniquePtrFactory_StaticCast_2(Operation*& operation);

class IListener
{
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void Complete(const SinkPtr& sink);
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

class UnlinkAccountFlow : public Job, public IJobCollection
{
public:
    void OnTokenUpgraded(unsigned __int64 tokenId, UniquePtr<UpgradeTokenResult>&& result, BNetError error, const HttpResponseInfo& info);
    void bnet_UnlinkAccountFlow_OnAccountUnlinked(bnet_std::void_t& result, HttpResponseInfo info);

    // The fields past the two bases are not mapped yet: reached by offset.
    IListener*& Listener() { return *reinterpret_cast<IListener**>(reinterpret_cast<char*>(this) + 0x148); }
    Operation*& CurrentOperation() { return *reinterpret_cast<Operation**>(reinterpret_cast<char*>(this) + 0x150); }
    bool& Cancelled() { return *reinterpret_cast<bool*>(reinterpret_cast<char*>(this) + 0x161); }
    float& Progress() { return *reinterpret_cast<float*>(reinterpret_cast<char*>(this) + 0x164); }
    AuthScheme& Scheme() { return *reinterpret_cast<AuthScheme*>(reinterpret_cast<char*>(this) + 0x168); }

    __forceinline void Notify(const SinkPtr& sink)
    {
        if (Listener())
            Listener()->Complete(sink);
        else
            sink.m_ptr->V1();
    }
};

typedef CallbackBind<Callback<bnet_std::void_t, HttpResponseInfo>, UnlinkAccountFlow> UnlinkCallback;

template <class T, unsigned int Size, class A2, class A3, class A4, class A5>
__forceinline T* New(const A2& a2, const A3& a3, const A4& a4, const A5& a5)
{
    GlobalInfo info;
    return new (impl_Memory_s_allocator(Size)) T(info, a2, a3, a4, const_cast<A5&>(a5));
}
}

Platform bnet_GetCurrentPlatform();

// src: PDB 1.10.155
void bnet::UnlinkAccountFlow::OnTokenUpgraded(unsigned __int64 tokenId, UniquePtr<UpgradeTokenResult>&& result, BNetError error, const HttpResponseInfo& info)
{
    (void)tokenId;
    if (!error)
    {
        Progress() = 0.5f;
        Add(HttpOwner(RequestOwner(New<AccountUnlinkingRequest, 0x22668>(
            result->m_token.Token(), Scheme(), bnet_GetCurrentPlatform(), UnlinkCallback(this, &UnlinkAccountFlow::bnet_UnlinkAccountFlow_OnAccountUnlinked)))));
    }
    else
    {
        CurrentOperation()->Error() = error;
        CurrentOperation()->bnet_Callback_SetStatus(info);
        if (Cancelled())
            CurrentOperation()->Error() = kBNetErrorCancelled;
        Notify(impl_UniquePtrFactory_StaticCast_2(CurrentOperation()));
    }
}
}   // namespace f4m_14265c830
