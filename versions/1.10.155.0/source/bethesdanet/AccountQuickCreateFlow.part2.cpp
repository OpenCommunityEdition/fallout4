#include "f4_common.h"
#include <new>

// @f4 0x1426523c0
// ??0AccountQuickCreateFlow@bnet@@QEAA@AEBVGlobalInfo@1@PEBVIHttpConnectionProvider@1@AEBVAccountQuickCreationInfo@1@W4Platform@1@AEAVIJobCollection@1@AEBVOnOperationCompleted@1@AEBV?$Callback@V?$Unique
namespace f4m_1426523d0 {
extern void *(*impl_Memory_s_allocator)(size_t);
extern void (*DAT_1465a34c0)(void *);
struct CbBase_1426c1a50 {
    virtual ~CbBase_1426c1a50() {}
};
extern size_t impl_StringUtil_CodePointLength(const char *);
extern void detail_FixedString_Append(void *dst, const char *text, size_t length);

namespace bnet {
struct JobHandle_FUN_1425eede0;
// Slot 4 of the primary vtable is called through "this" at the failure path: its first argument is the error
// code.
struct Job {
    virtual ~Job();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Fail(unsigned long long error);
    // A base-class member keeps the call virtual when it is expanded inside a derived constructor.
    void Abort(unsigned long long error) { Fail(error); }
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
template <class Threading, class Errors> class Sequence : public Composite_FUN_1425fbc10 {
  public:
    virtual ~Sequence() {}
};
enum BNetError { success };
enum Platform { PlatformNone };
namespace _impl {
class AsyncOperation;
template <class Operation, class Error> class Observable {
  public:
    Observable();
    virtual ~Observable();
    void *observer;
    char state[0x18];
};
} // namespace _impl
class BeamUserData;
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
struct FixedString {
    size_t capacity;
    size_t length;
    char text[512];
    FixedString() : length(0) { text[0] = 0; }
    FixedString(const char *s) : length(0) {
        text[0] = 0;
        detail_FixedString_Append(this, s, impl_StringUtil_CodePointLength(s));
    }
};
class HttpResponseInfo {
  public:
    int status, code;
    FixedString headers;
    FixedString message;
    HttpResponseInfo() : status(-1), code(-1) {}
    HttpResponseInfo(const char *h, const char *m) : status(0), code(0), headers(h), message(m) {}
};

template <class Result, class Info> class Callback : public CbBase_1426c1a50 {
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
    typedef void (Flow::*Method)(void *, void *, unsigned long long);
    Flow *flow;
    Method method;
    CallbackBind(Flow *owner, Method target) : flow(owner), method(target) {}
    virtual ~CallbackBind() {}
};
struct OwnedJob {
    void *job;
    void (*destroy)(void *);
    OwnedJob() : job(0), destroy(0) {}
    ~OwnedJob() {
        if (destroy)
            destroy(job);
        job = 0;
    }
};

// What the steps of the flow share.
struct StateBuffer {
    void *job;
    void (*destroy)(void *);
    StateBuffer() : job(0), destroy(0) {}
    ~StateBuffer() {
        if (destroy)
            destroy(job);
        job = 0;
    }
};

// A job once the flow has taken it in.
struct FlowJob {
    void *job;
    void (*destroy)(void *);
    FlowJob() : job(0), destroy(0) {}
    ~FlowJob() {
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
    JobHandle_FUN_1425eede0(FlowJob &&);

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
struct GlobalInfo;
class AccountQuickCreationInfo {
  public:
    char pad[0x80];
    unsigned optionsLo; // +0x80
    unsigned optionsHi; // +0x84
};
class BeamQuickCreationRequest {
  public:
    BeamQuickCreationRequest(GlobalInfo &, const AccountQuickCreationInfo &, Platform,
                             const CbBase_1426c1a50 &);
    char requestStorage[0x22668];
    static void *operator new(size_t, void *storage) { return storage; }
};
extern OwnedJob impl_UniquePtrFactory_Create(BeamQuickCreationRequest *);
extern FlowJob bnet_TransportFactory_Create(OwnedJob &&, JobOptions);
extern Platform bnet_GetCurrentPlatform();

struct BeamHost {
    virtual bool Has(unsigned what);
};
struct Connection {
    char pad[0x30];
    char notifier[8];
};
extern void bnet_AuthenticationFlow_AssignSystem(char *notifier, unsigned long long error, const HttpResponseInfo &info);

// The base constructor installs the AuthenticationFlow virtual tables.
class AuthenticationFlow_FUN_1426be9a0 : public Sequence<ta::NonThreadSafe, ta::ErrorPropagation>,
                                         public _impl::Observable<_impl::AsyncOperation, BNetError> {
  public:
    AuthenticationFlow_FUN_1426be9a0(GlobalInfo &, BeamHost *, unsigned, void *, void *, void *);
    Connection *connection;
    char baseState[0x30];
};
class AccountQuickCreateFlow : public AuthenticationFlow_FUN_1426be9a0 {
  public:
    AccountQuickCreateFlow(GlobalInfo &global, BeamHost *host, const AccountQuickCreationInfo &info,
                           unsigned provider, void *observer, void *context, void *completion);
    virtual ~AccountQuickCreateFlow();
    void bnet_AccountQuickCreateFlow_OnUserCreated(void *, void *, unsigned long long);
    unsigned state;
    float progress;
    unsigned flags;
    unsigned options;
    StateBuffer stateBuffer;
    HttpResponseInfo response;
};
typedef CallbackBind<Callback<UniquePtr<BeamUserData>, HttpResponseInfo>, AccountQuickCreateFlow>
    QuickCreateCallback;

static inline BeamQuickCreationRequest *MakeRequest(GlobalInfo &global, const AccountQuickCreationInfo &info,
                                                    const Platform &platform,
                                                    const QuickCreateCallback &callback) {
    return new (impl_Memory_s_allocator(sizeof(BeamQuickCreationRequest)))
        BeamQuickCreationRequest(global, info, platform, callback);
}

// src: RTTI bnet::AccountQuickCreateFlow
AccountQuickCreateFlow::AccountQuickCreateFlow(GlobalInfo &global, BeamHost *host,
                                               const AccountQuickCreationInfo &info, unsigned provider,
                                               void *observer, void *context, void *completion)
    : AuthenticationFlow_FUN_1426be9a0(global, host, provider, observer, context, completion), progress(0),
      flags(info.optionsHi), options(info.optionsLo) {
    if (host->Has(1)) {
        QuickCreateCallback::Method method = &AccountQuickCreateFlow::bnet_AccountQuickCreateFlow_OnUserCreated;
        detail_Composite_Push(bnet_TransportFactory_Create(
            impl_UniquePtrFactory_Create(MakeRequest(global, info, bnet_GetCurrentPlatform(), QuickCreateCallback(this, method))),
            JobOptions()));
    } else {
        const unsigned long long beamRequired = 0x1000000000001ULL;
        Abort(beamRequired);
        HttpResponseInfo failure("", "Beam required");
        bnet_AuthenticationFlow_AssignSystem(connection->notifier, beamRequired, failure);
    }
}
} // namespace bnet
}   // namespace f4m_1426523d0

// @f4 0x1426534e0
// ?OnUserCreated@AccountQuickCreateFlow@bnet@@AEAAX_K$$QEAV?$UniquePtr@VBeamUserData@bnet@@@2@W4BNetError@2@AEBVHttpResponseInfo@2@@Z
namespace f4m_1426534f0 {
extern void *(*impl_Memory_s_allocator)(size_t);
extern void (*DAT_1465a34c0)(void *);
struct CbBase_1426bb620 {
  virtual ~CbBase_1426bb620() {}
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
template <class T> class StdAllocator;
template <class T, int N, bool Fixed, class Alloc> class FixedVector;
} // namespace _impl
class LegalDocument;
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
} // namespace bnet

extern void detail_FixedString_Append(void *dst, const char *text, size_t length);

namespace bnet {
struct FixedString {
  size_t capacity;
  size_t length;
  char text[512];
  FixedString() : length(0) { text[0] = 0; }
  void CopyFrom(const FixedString &other) {
    length = 0;
    text[0] = 0;
    detail_FixedString_Append(this, other.text, other.length);
  }
};
class HttpResponseInfo {
public:
  int status, code;
  FixedString headers;
  FixedString message;
  HttpResponseInfo() : status(-1), code(-1) {}
  void CopyFrom(const HttpResponseInfo &other) {
    status = other.status;
    code = other.code;
    headers.CopyFrom(other.headers);
    message.CopyFrom(other.message);
  }
};

template <class Result, class Info> class Callback : public CbBase_1426bb620 {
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
  typedef void (Flow::*Method)(void *, void *, unsigned long long);
  Flow *flow;
  Method method;
  CallbackBind(Flow *owner, Method target) : flow(owner), method(target) {}
  virtual ~CallbackBind() {}
};
struct OwnedJob {
  void *job;
  void (*destroy)(void *);
  ~OwnedJob() {
    if (destroy)
      destroy(job);
    job = 0;
  }
  void Swap(OwnedJob &other) {
    void (*d)(void *) = destroy;
    destroy = other.destroy;
    other.destroy = d;
    void *j = job;
    job = other.job;
    other.job = j;
  }
};

// The job that carries the state to the next step.
struct StateJob {
  void *job;
  void (*destroy)(void *);
  ~StateJob() {
    if (destroy)
      destroy(job);
    job = 0;
  }
  void Swap(StateJob &other) {
    void (*d)(void *) = destroy;
    destroy = other.destroy;
    other.destroy = d;
    void *j = job;
    job = other.job;
    other.job = j;
  }
};

// A job once the flow has taken it in.
struct FlowJob {
  void *job;
  void (*destroy)(void *);
  ~FlowJob() {
    if (destroy)
      destroy(job);
    job = 0;
  }
  void Swap(FlowJob &other) {
    void (*d)(void *) = destroy;
    destroy = other.destroy;
    other.destroy = d;
    void *j = job;
    job = other.job;
    other.job = j;
  }
};
struct JobOptions {
  void *context;
  JobOptions() : context(0) {}
};
struct JobHandle_FUN_1425eede0 {
  JobHandle_FUN_1425eede0(FlowJob &&);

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
class ListRequiredLegalDocumentsRequest {
public:
  ListRequiredLegalDocumentsRequest(const char *, const void *, unsigned, unsigned, unsigned,
                                    const CbBase_1426bb620 &);
  char requestStorage[0x22668];
  static void *operator new(size_t, void *storage) { return storage; }
};
extern OwnedJob impl_UniquePtrFactory_Create(ListRequiredLegalDocumentsRequest *);
extern FlowJob bnet_TransportFactory_Create(OwnedJob &&, JobOptions);
extern unsigned bnet_GetCurrentPlatform();
} // namespace bnet

// A small vector whose data pointer is the heap block, or the inline room when none is held.
struct StringBuffer {
  char *first, *last, *end;
  size_t count;
  char inl[0x5c8];
  StringBuffer() : first(0), last(0), end(0), count(0) {}
  size_t Capacity() const { return end - first; }
  const char *Data() const { return Capacity() ? first : inl; }
  static void *operator new(size_t, void *storage) { return storage; }
};

struct Handle_1426526b0 {
  void *ptr;
  void (*destroy)(void *);
  Handle_1426526b0(void *object, void (*deleter)(void *)) : ptr(object), destroy(deleter) {}
  Handle_1426526b0(bnet::OwnedJob &other) : ptr(other.job), destroy(other.destroy) {
    other.job = 0;
    other.destroy = 0;
  }
  Handle_1426526b0(Handle_1426526b0 &other) : ptr(other.ptr), destroy(other.destroy) {
    other.ptr = 0;
    other.destroy = 0;
  }
  ~Handle_1426526b0() {
    if (destroy)
      destroy(ptr);
  }
};
class HandlePair_1426526b0 {
public:
  HandlePair_1426526b0(Handle_1426526b0, Handle_1426526b0);
  char pairStorage[0x20];
  static void *operator new(size_t, void *storage) { return storage; }
};
extern void impl_Memory_Deleter(void *);
// @f4-second-body 0x1426513c0
Handle_1426526b0 impl_UniquePtrFactory_Create_2(StringBuffer *buffer) {
  return Handle_1426526b0(buffer, impl_Memory_Deleter);
}

extern bnet::StateJob impl_UniquePtrFactory_Create_3(HandlePair_1426526b0 *);

class AuthFlowState : public bnet::Sequence<bnet::ta::NonThreadSafe, bnet::ta::ErrorPropagation>,
                      public bnet::_impl::Observable<bnet::_impl::AsyncOperation, bnet::BNetError> {
public:
  void StartAuthStep(void *, void *, unsigned long long);
  char authState[0x38];
  unsigned context;
  float progress;
  unsigned flags;
  unsigned options;
  bnet::OwnedJob stateBuffer;
  bnet::HttpResponseInfo info;
};
namespace bnet {
class AccountQuickCreateFlow : public AuthFlowState {};
typedef CallbackBind<Callback<UniquePtr<_impl::FixedVector<LegalDocument, 5, true, _impl::StdAllocator<LegalDocument> > >,
                              HttpResponseInfo>,
                     AccountQuickCreateFlow>
    LegalCallback;
extern void bnet_AuthenticationFlow_OnBeamAuthenticated(AccountQuickCreateFlow *self, void *observer, StateJob &job, unsigned long long mode,
                          const HttpResponseInfo *info);

static inline ListRequiredLegalDocumentsRequest *
MakeRequest(const char *const &name, const unsigned &context, const unsigned &flags, const unsigned &options,
            const unsigned &language, const LegalCallback &callback) {
  return new (impl_Memory_s_allocator(sizeof(ListRequiredLegalDocumentsRequest)))
      ListRequiredLegalDocumentsRequest(name, &context, flags, options, language, callback);
}
} // namespace bnet

using namespace bnet;
// src: RTTI bnet::AccountQuickCreateFlow
void bnet_AccountQuickCreateFlow_OnUserCreated(AccountQuickCreateFlow *self, void *, OwnedJob &stateIn, unsigned long long mode,
                   const HttpResponseInfo &response) {
  self->info.CopyFrom(response);
  if (mode == 0x4000000000001ULL) {
    self->progress = 0.33f;
    self->stateBuffer.Swap(stateIn);
    if (stateIn.destroy)
      stateIn.destroy(stateIn.job);
    stateIn.job = 0;
    self->detail_Composite_Push(bnet_TransportFactory_Create(
        impl_UniquePtrFactory_Create(MakeRequest(static_cast<const StringBuffer *>(self->stateBuffer.job)->Data(),
                                  self->context, self->flags, self->options, bnet_GetCurrentPlatform(),
                                  LegalCallback(self, &AccountQuickCreateFlow::StartAuthStep))),
        JobOptions()));
  } else {
    StringBuffer *buffer = new (impl_Memory_s_allocator(sizeof(StringBuffer))) StringBuffer;
    Handle_1426526b0 created = impl_UniquePtrFactory_Create_2(buffer);
    HandlePair_1426526b0 *pair = new (impl_Memory_s_allocator(sizeof(HandlePair_1426526b0)))
        HandlePair_1426526b0(stateIn, created);
    StateJob job = impl_UniquePtrFactory_Create_3(pair);
    if (mode) {
      self->progress = 1.0f;
      bnet_AuthenticationFlow_OnBeamAuthenticated(self, self->GetObserver(), job, mode, &self->info);
    } else {
      self->progress = 0.5f;
      bnet_AuthenticationFlow_OnBeamAuthenticated(self, self->GetObserver(), job, 0, &self->info);
    }
  }
}
}   // namespace f4m_1426534f0
