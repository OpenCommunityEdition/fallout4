#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <atomic>

// @f4 0x14264df00
// ??0ListLegalDocumentsFlow@bnet@@QEAA@AEBVGlobalInfo@1@W4Country@1@_NAEBVOnOperationCompleted@1@AEBV?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet
namespace f4m_14264df10 {
extern void *(*impl_Memory_s_allocator)(size_t);
extern void (*DAT_1465a34c0)(void *);
struct CbBase_1426bb620 {
  virtual ~CbBase_1426bb620() {}
};
namespace bnet {
struct Job {
  virtual ~Job();
  char state[16];
};
struct IJobCollection {
  virtual ~IJobCollection();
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
  typedef void (Flow::*Method)();
  Flow *flow;
  Method method;
  CallbackBind(Flow *owner, Method target) : flow(owner), method(target) {}
  virtual ~CallbackBind() {}
};
struct OwnedRequest {
  void *job;
  void (*destroy)(void *);
  ~OwnedRequest() {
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
  void *job;
  void (*destroy)(void *);
};
class LegalDocumentsRequest_FUN_1426bb720 {
public:
  LegalDocumentsRequest_FUN_1426bb720(void *, int, unsigned,
                                      const CbBase_1426bb620 &);
  char requestStorage[0x22668];
  static void *operator new(size_t, void *storage) { return storage; }
};
extern OwnedRequest impl_UniquePtrFactory_Create(LegalDocumentsRequest_FUN_1426bb720 *);
extern OwnedJob bnet_TransportFactory_Create(OwnedRequest &&, JobOptions);
extern void detail_Composite_Push(IJobCollection *, const JobHandle_FUN_1425eede0 &);
extern unsigned bnet_GetCurrentPlatform();
struct Result {
  void *methods;
  void *observer;
};
struct ResultHolder;
struct Completion {
  virtual ~Completion();
  virtual void Start();
  virtual void Finish();
  virtual void Cancel();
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
class ListLegalDocumentsFlow
    : public Sequence<ta::NonThreadSafe, ta::ErrorPropagation>,
      public _impl::Observable<_impl::AsyncOperation, BNetError> {
public:
  ListLegalDocumentsFlow(void *, int, bool, const void *const &,
                         const Completion &);
  virtual ~ListLegalDocumentsFlow();
  void bnet_ListLegalDocumentsFlow_OnLegalDocumentsListed();
  const void *context;
  ResultHolder output;
  bool active, cancelled;
  int status;
  bool required;
  void *handle;
};
typedef _impl::FixedVector<LegalDocument, 5, true,
                           _impl::StdAllocator<LegalDocument>>
    Documents;
typedef CallbackBind<Callback<UniquePtr<Documents>, HttpResponseInfo>,
                     ListLegalDocumentsFlow>
    CompletionCallback;

static inline LegalDocumentsRequest_FUN_1426bb720 *
MakeRequest(void *session, int application, unsigned language,
            CompletionCallback const &callback) {
  return new (impl_Memory_s_allocator(sizeof(LegalDocumentsRequest_FUN_1426bb720)))
      LegalDocumentsRequest_FUN_1426bb720(session, application, language,
                                          callback);
}

// src: RTTI bnet::ListLegalDocumentsFlow
ListLegalDocumentsFlow::ListLegalDocumentsFlow(void *session, int application,
                                               bool requiredOnly,
                                               const void *const &owner,
                                               const Completion &completion)
    : context(owner), output(completion), cancelled(false), status(0),
      required(requiredOnly) {
  _InterlockedExchangePointer(&handle, 0);
  output->observer = GetObserver();
  CompletionCallback::Method method = &ListLegalDocumentsFlow::bnet_ListLegalDocumentsFlow_OnLegalDocumentsListed;
  unsigned language = bnet_GetCurrentPlatform();
  detail_Composite_Push(
      this, JobHandle_FUN_1425eede0(bnet_TransportFactory_Create(
                impl_UniquePtrFactory_Create(MakeRequest(session, application, language,
                                          CompletionCallback(this, method))),
                JobOptions())));
}
} // namespace bnet
}   // namespace f4m_14264df10

// @f4 0x14264e150
// ??0ListLegalDocumentsFlow@bnet@@QEAA@AEBVGlobalInfo@1@W4Language@1@AEBVDocumentFormat@Legal@1@W4Country@1@_NAEBVOnOperationCompleted@1@AEBV?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$
namespace f4m_14264e160 {
extern void *(*impl_Memory_s_allocator)(size_t);
extern void (*DAT_1465a34c0)(void *);
struct CbBase_1426bb620 {
  virtual ~CbBase_1426bb620() {}
};
namespace bnet {
struct Job {
  virtual ~Job();
  char state[16];
};
struct IJobCollection {
  virtual ~IJobCollection();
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
  typedef void (Flow::*Method)();
  Flow *flow;
  Method method;
  CallbackBind(Flow *owner, Method target) : flow(owner), method(target) {}
  virtual ~CallbackBind() {}
};
struct OwnedRequest {
  void *job;
  void (*destroy)(void *);
  ~OwnedRequest() {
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
  void *job;
  void (*destroy)(void *);
};
class ListRequiredLegalDocumentsRequest {
public:
  ListRequiredLegalDocumentsRequest(const void *, unsigned, const char *, unsigned, unsigned,
                                      const CbBase_1426bb620 &);
  char requestStorage[0x22668];
  static void *operator new(size_t, void *storage) { return storage; }
};
extern OwnedRequest impl_UniquePtrFactory_Create(ListRequiredLegalDocumentsRequest *);
extern OwnedJob bnet_TransportFactory_Create(OwnedRequest &&, JobOptions);
extern void detail_Composite_Push(IJobCollection *, const JobHandle_FUN_1425eede0 &);
extern unsigned bnet_GetCurrentPlatform();
struct Result {
  void *methods;
  void *observer;
};
struct ResultHolder;
struct Completion {
  virtual ~Completion();
  virtual void Start();
  virtual void Finish();
  virtual void Cancel();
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
class ListLegalDocumentsFlow
    : public Sequence<ta::NonThreadSafe, ta::ErrorPropagation>,
      public _impl::Observable<_impl::AsyncOperation, BNetError> {
public:
  ListLegalDocumentsFlow(const void *, unsigned, const char *, unsigned, bool, const void *const &,
                         const Completion &);
  virtual ~ListLegalDocumentsFlow();
  void bnet_ListLegalDocumentsFlow_OnLegalDocumentsListed();
  const void *context;
  ResultHolder output;
  bool active, cancelled;
  int status;
  bool required;
  void *handle;
};
typedef _impl::FixedVector<LegalDocument, 5, true,
                           _impl::StdAllocator<LegalDocument>>
    Documents;
typedef CallbackBind<Callback<UniquePtr<Documents>, HttpResponseInfo>,
                     ListLegalDocumentsFlow>
    CompletionCallback;

static __forceinline ListRequiredLegalDocumentsRequest *
MakeRequest(const void *session, unsigned application, const char *product, const unsigned &version, unsigned language,
            const CompletionCallback &callback) {
    return new (impl_Memory_s_allocator(sizeof(ListRequiredLegalDocumentsRequest)))
        ListRequiredLegalDocumentsRequest(session, application, product, version, language, callback);
}

// src: RTTI bnet::ListLegalDocumentsFlow
ListLegalDocumentsFlow::ListLegalDocumentsFlow(const void *session, unsigned application, const char *product, unsigned version,
                                               bool requiredOnly,
                                               const void *const &owner,
                                               const Completion &completion)
    : context(owner), output(completion), cancelled(false), status(0),
      required(requiredOnly) {
  _InterlockedExchangePointer(&handle, 0);
  output->observer = GetObserver();
  CompletionCallback::Method method = &ListLegalDocumentsFlow::bnet_ListLegalDocumentsFlow_OnLegalDocumentsListed;
  unsigned language = bnet_GetCurrentPlatform();
  detail_Composite_Push(
      this, JobHandle_FUN_1425eede0(bnet_TransportFactory_Create(
                impl_UniquePtrFactory_Create(MakeRequest(session, application, product, version, language, CompletionCallback(this, method))),
                JobOptions())));
}
} // namespace bnet
}   // namespace f4m_14264e160

// @f4 0x14264e3a0
// ??0ListLegalDocumentsFlow@bnet@@QEAA@AEBVGlobalInfo@1@W4Language@1@W4Country@1@_NAEBVOnOperationCompleted@1@AEBV?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegal
namespace f4m_14264e3b0 {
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
  typedef void (Flow::*Method)();
  Flow *flow;
  Method method;
  CallbackBind(Flow *owner, Method target) : flow(owner), method(target) {}
  virtual ~CallbackBind() {}
};
struct OwnedRequest {
  void *job;
  void (*destroy)(void *);
  ~OwnedRequest() {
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
class ListRequiredLegalDocumentsRequest {
public:
  ListRequiredLegalDocumentsRequest(const void *, unsigned, unsigned, unsigned,
                                    const CbBase_1426bb620 &);
  char requestStorage[0x22668];
  static void *operator new(size_t, void *storage) { return storage; }
};
extern OwnedRequest impl_UniquePtrFactory_Create(ListRequiredLegalDocumentsRequest *);
extern OwnedJob bnet_TransportFactory_Create(OwnedRequest &&, JobOptions);

extern unsigned bnet_GetCurrentPlatform();
struct Result {
  void *methods;
  void *observer;
};
struct ResultHolder;
struct Completion {
  virtual ~Completion();
  virtual void Start();
  virtual void Finish();
  virtual void Cancel();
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
class ListLegalDocumentsFlow
    : public Sequence<ta::NonThreadSafe, ta::ErrorPropagation>,
      public _impl::Observable<_impl::AsyncOperation, BNetError> {
public:
  ListLegalDocumentsFlow(const void *, unsigned, unsigned, bool,
                         const void *const &, const Completion &);
  virtual ~ListLegalDocumentsFlow();
  void bnet_ListLegalDocumentsFlow_OnLegalDocumentsListed();
  const void *context;
  ResultHolder output;
  bool active, cancelled;
  int status;
  bool required;
  void *handle;
};
typedef _impl::FixedVector<LegalDocument, 5, true,
                           _impl::StdAllocator<LegalDocument>>
    Documents;
typedef CallbackBind<Callback<UniquePtr<Documents>, HttpResponseInfo>,
                     ListLegalDocumentsFlow>
    CompletionCallback;

static inline ListRequiredLegalDocumentsRequest *
MakeRequest(const void *session, unsigned application, unsigned platform,
            unsigned language, const CompletionCallback &callback) {
  return new (impl_Memory_s_allocator(sizeof(ListRequiredLegalDocumentsRequest)))
      ListRequiredLegalDocumentsRequest(session, application, platform,
                                        language, callback);
}

// src: RTTI bnet::ListLegalDocumentsFlow
ListLegalDocumentsFlow::ListLegalDocumentsFlow(
    const void *session, unsigned application, unsigned platform,
    bool requiredOnly, const void *const &owner, const Completion &completion)
    : context(owner), output(completion), cancelled(false), status(0),
      required(requiredOnly) {
  _InterlockedExchangePointer(&handle, 0);
  output->observer = GetObserver();
  CompletionCallback::Method method = &ListLegalDocumentsFlow::bnet_ListLegalDocumentsFlow_OnLegalDocumentsListed;
  unsigned language = bnet_GetCurrentPlatform();
  detail_Composite_Push(bnet_TransportFactory_Create(
      impl_UniquePtrFactory_Create(MakeRequest(session, application, platform, language,
                                CompletionCallback(this, method))),
      JobOptions()));
}
} // namespace bnet
}   // namespace f4m_14264e3b0

// @f4 0x14264e5e0
// ??0ListLegalDocumentsFlow@bnet@@QEAA@AEBVUser@1@AEBVGlobalInfo@1@W4Country@1@_NAEBVOnOperationCompleted@1@AEBV?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDo
namespace f4m_14264e5f0 {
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
  typedef void (Flow::*Method)();
  Flow *flow;
  Method method;
  CallbackBind(Flow *owner, Method target) : flow(owner), method(target) {}
  virtual ~CallbackBind() {}
};
struct OwnedRequest {
  void *job;
  void (*destroy)(void *);
  ~OwnedRequest() {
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
class ListRequiredLegalDocumentsRequest {
public:
  ListRequiredLegalDocumentsRequest(const void *, const void *, unsigned,
                                    unsigned, const CbBase_1426bb620 &);
  char requestStorage[0x22668];
  static void *operator new(size_t, void *storage) { return storage; }
};
extern OwnedRequest impl_UniquePtrFactory_Create(ListRequiredLegalDocumentsRequest *);
extern OwnedJob bnet_TransportFactory_Create(OwnedRequest &&, JobOptions);

extern unsigned bnet_GetCurrentPlatform();
struct Result {
  void *methods;
  void *observer;
};
struct ResultHolder;
struct Completion {
  virtual ~Completion();
  virtual void Start();
  virtual void Finish();
  virtual void Cancel();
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
class ListLegalDocumentsFlow
    : public Sequence<ta::NonThreadSafe, ta::ErrorPropagation>,
      public _impl::Observable<_impl::AsyncOperation, BNetError> {
public:
  ListLegalDocumentsFlow(const void *, const void *, unsigned, bool,
                         const void *const &, const Completion &);
  virtual ~ListLegalDocumentsFlow();
  void bnet_ListLegalDocumentsFlow_OnLegalDocumentsListed();
  const void *context;
  ResultHolder output;
  bool active, cancelled;
  int status;
  bool required;
  void *handle;
};
typedef _impl::FixedVector<LegalDocument, 5, true,
                           _impl::StdAllocator<LegalDocument>>
    Documents;
typedef CallbackBind<Callback<UniquePtr<Documents>, HttpResponseInfo>,
                     ListLegalDocumentsFlow>
    CompletionCallback;

static inline ListRequiredLegalDocumentsRequest *
MakeRequest(const void *const &session, const void *const &application,
            const unsigned &platform, const unsigned &language,
            const CompletionCallback &callback) {
  return new (impl_Memory_s_allocator(sizeof(ListRequiredLegalDocumentsRequest)))
      ListRequiredLegalDocumentsRequest(session, application, platform,
                                        language, callback);
}

// src: RTTI bnet::ListLegalDocumentsFlow
ListLegalDocumentsFlow::ListLegalDocumentsFlow(
    const void *session, const void *application, unsigned platform,
    bool requiredOnly, const void *const &owner, const Completion &completion)
    : context(owner), output(completion), cancelled(false), status(0),
      required(requiredOnly) {
  _InterlockedExchangePointer(&handle, 0);
  output->observer = GetObserver();
  CompletionCallback::Method method = &ListLegalDocumentsFlow::bnet_ListLegalDocumentsFlow_OnLegalDocumentsListed;
  unsigned language = bnet_GetCurrentPlatform();
  detail_Composite_Push(bnet_TransportFactory_Create(
      impl_UniquePtrFactory_Create(MakeRequest(session, application, platform, language,
                                CompletionCallback(this, method))),
      JobOptions()));
}
} // namespace bnet
}   // namespace f4m_14264e5f0

// @f4 0x14264e820
// ??0ListLegalDocumentsFlow@bnet@@QEAA@AEBVUser@1@AEBVGlobalInfo@1@W4Language@1@AEBVDocumentFormat@Legal@1@W4Country@1@_NAEBVOnOperationCompleted@1@AEBV?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocum
namespace f4m_14264e830 {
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
  typedef void (Flow::*Method)();
  Flow *flow;
  Method method;
  CallbackBind(Flow *owner, Method target) : flow(owner), method(target) {}
  virtual ~CallbackBind() {}
};
struct OwnedRequest {
  void *job;
  void (*destroy)(void *);
  ~OwnedRequest() {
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
class ListRequiredLegalDocumentsRequest {
public:
  ListRequiredLegalDocumentsRequest(const void *, const void *, unsigned, const char *, unsigned, unsigned, const CbBase_1426bb620 &);
  char requestStorage[0x22668];
  static void *operator new(size_t, void *storage) { return storage; }
};
extern OwnedRequest impl_UniquePtrFactory_Create(ListRequiredLegalDocumentsRequest *);
extern OwnedJob bnet_TransportFactory_Create(OwnedRequest &&, JobOptions);

extern unsigned bnet_GetCurrentPlatform();
struct Result {
  void *methods;
  void *observer;
};
struct ResultHolder;
struct Completion {
  virtual ~Completion();
  virtual void Start();
  virtual void Finish();
  virtual void Cancel();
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
class ListLegalDocumentsFlow
    : public Sequence<ta::NonThreadSafe, ta::ErrorPropagation>,
      public _impl::Observable<_impl::AsyncOperation, BNetError> {
public:
  ListLegalDocumentsFlow(const void *, const void *, unsigned, const char *, unsigned, bool,
                         const void *const &, const Completion &);
  virtual ~ListLegalDocumentsFlow();
  void bnet_ListLegalDocumentsFlow_OnLegalDocumentsListed();
  const void *context;
  ResultHolder output;
  bool active, cancelled;
  int status;
  bool required;
  void *handle;
};
typedef _impl::FixedVector<LegalDocument, 5, true,
                           _impl::StdAllocator<LegalDocument>>
    Documents;
typedef CallbackBind<Callback<UniquePtr<Documents>, HttpResponseInfo>,
                     ListLegalDocumentsFlow>
    CompletionCallback;

static inline ListRequiredLegalDocumentsRequest *
MakeRequest(const void *const &session, const void *const &user, const unsigned &application,
            const char *const &document, const unsigned &platform, const unsigned &language,
            const CompletionCallback &callback) {
  return new (impl_Memory_s_allocator(sizeof(ListRequiredLegalDocumentsRequest)))
      ListRequiredLegalDocumentsRequest(session, user, application, document, platform, language, callback);
}

// src: RTTI bnet::ListLegalDocumentsFlow
ListLegalDocumentsFlow::ListLegalDocumentsFlow(
    const void *session, const void *user, unsigned application, const char *document, unsigned platform,
    bool requiredOnly, const void *const &owner, const Completion &completion)
    : context(owner), output(completion), cancelled(false), status(0),
      required(requiredOnly) {
  _InterlockedExchangePointer(&handle, 0);
  output->observer = GetObserver();
  CompletionCallback::Method method = &ListLegalDocumentsFlow::bnet_ListLegalDocumentsFlow_OnLegalDocumentsListed;
  unsigned language = bnet_GetCurrentPlatform();
  detail_Composite_Push(bnet_TransportFactory_Create(
      impl_UniquePtrFactory_Create(MakeRequest(session, user, application, document, platform, language,
                                CompletionCallback(this, method))),
      JobOptions()));
}
} // namespace bnet
}   // namespace f4m_14264e830

// @f4 0x14264ea80
// ??0ListLegalDocumentsFlow@bnet@@QEAA@AEBVUser@1@AEBVGlobalInfo@1@W4Language@1@W4Country@1@_NAEBVOnOperationCompleted@1@AEBV?$Callback@V?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAlloc
namespace f4m_14264ea90 {
extern void *(*impl_Memory_s_allocator)(size_t);
extern void (*DAT_1465a34c0)(void *);
struct CbBase_1426bb620 {
  virtual ~CbBase_1426bb620() {}
};
namespace bnet {
struct Job {
  virtual ~Job();
  char state[16];
};
struct IJobCollection {
  virtual ~IJobCollection();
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
  typedef void (Flow::*Method)();
  Flow *flow;
  Method method;
  CallbackBind(Flow *owner, Method target) : flow(owner), method(target) {}
  virtual ~CallbackBind() {}
};
struct OwnedRequest {
  void *job;
  void (*destroy)(void *);
  ~OwnedRequest() {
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
  void *job;
  void (*destroy)(void *);
};
class ListRequiredLegalDocumentsRequest {
public:
  ListRequiredLegalDocumentsRequest(const void *, const void *, unsigned,
                                    unsigned, unsigned,
                                    const CbBase_1426bb620 &);
  char requestStorage[0x22668];
  static void *operator new(size_t, void *storage) { return storage; }
};
extern OwnedRequest impl_UniquePtrFactory_Create(ListRequiredLegalDocumentsRequest *);
extern OwnedJob bnet_TransportFactory_Create(OwnedRequest &&, JobOptions);
extern void detail_Composite_Push(IJobCollection *, const JobHandle_FUN_1425eede0 &);
extern unsigned bnet_GetCurrentPlatform();
struct Result {
  void *methods;
  void *observer;
};
struct ResultHolder;
struct Completion {
  virtual ~Completion();
  virtual void Start();
  virtual void Finish();
  virtual void Cancel();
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
class ListLegalDocumentsFlow
    : public Sequence<ta::NonThreadSafe, ta::ErrorPropagation>,
      public _impl::Observable<_impl::AsyncOperation, BNetError> {
public:
  ListLegalDocumentsFlow(const void *, const void *, unsigned, unsigned, bool,
                         const void *const &, const Completion &);
  virtual ~ListLegalDocumentsFlow();
  void bnet_ListLegalDocumentsFlow_OnLegalDocumentsListed();
  const void *context;
  ResultHolder output;
  bool active, cancelled;
  int status;
  bool required;
  void *handle;
};
typedef _impl::FixedVector<LegalDocument, 5, true,
                           _impl::StdAllocator<LegalDocument>>
    Documents;
typedef CallbackBind<Callback<UniquePtr<Documents>, HttpResponseInfo>,
                     ListLegalDocumentsFlow>
    CompletionCallback;

static __forceinline ListRequiredLegalDocumentsRequest *
MakeRequest(const void *session, const void *user, unsigned application,
            const unsigned &platform, unsigned language,
            const CompletionCallback &callback) {
  return new (impl_Memory_s_allocator(sizeof(ListRequiredLegalDocumentsRequest)))
      ListRequiredLegalDocumentsRequest(session, user, application, platform,
                                        language, callback);
}

// src: RTTI bnet::ListLegalDocumentsFlow
ListLegalDocumentsFlow::ListLegalDocumentsFlow(
    const void *session, const void *user, unsigned application,
    unsigned platform, bool requiredOnly, const void *const &owner,
    const Completion &completion)
    : context(owner), output(completion), cancelled(false), status(0),
      required(requiredOnly) {
  _InterlockedExchangePointer(&handle, 0);
  output->observer = GetObserver();
  CompletionCallback::Method method = &ListLegalDocumentsFlow::bnet_ListLegalDocumentsFlow_OnLegalDocumentsListed;
  unsigned language = bnet_GetCurrentPlatform();
  detail_Composite_Push(this, JobHandle_FUN_1425eede0(bnet_TransportFactory_Create(
                          impl_UniquePtrFactory_Create(MakeRequest(
                              session, user, application, platform, language,
                              CompletionCallback(this, method))),
                          JobOptions())));
}
} // namespace bnet
}   // namespace f4m_14264ea90

// @f4 0x14264f550
// ?OnLegalDocumentsListed@ListLegalDocumentsFlow@bnet@@AEAAX_K$$QEAV?$UniquePtr@V?$FixedVector@VLegalDocument@bnet@@$04$00V?$StdAllocator@VLegalDocument@bnet@@@_impl@2@@_impl@bnet@@@2@W4BNetError@2@AEBV
namespace f4m_14264f560 {
struct CallbackBase {
  virtual ~CallbackBase() {}
};
namespace bnet_std { struct void_t {}; }
namespace bnet {
template<class T> class UniquePtr;
struct Job {
  virtual ~Job();
  char state[16];
};
struct IJobCollection {
  virtual void Submit(UniquePtr<Job>);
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
enum BNetError : unsigned long long { success };
namespace _impl {
class AsyncOperation;
template <class Operation, class Error> class Observable {
public:
  Observable();
  virtual ~Observable();
  void *observer;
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
  UniquePtr(UniquePtr&& other) : ptr(other.ptr), destroy(other.destroy) { other.ptr = 0; other.destroy = 0; }
private:
  UniquePtr(const UniquePtr&);
public:
  T* operator->() const { return ptr; }
  T& operator*() const { return *ptr; }
  ~UniquePtr() {
    if (destroy)
      destroy(ptr);
    ptr = 0;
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

template <class Result, class Info> class Callback : public CallbackBase {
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
  typedef void (Flow::*Method)(unsigned long long, bnet_std::void_t&&, BNetError, const HttpResponseInfo&);
  Flow *flow;
  Method method;
  CallbackBind(Flow *owner, Method target) : flow(owner), method(target) {}
  virtual ~CallbackBind() {}
};
class FileDownloader;
extern UniquePtr<FileDownloader> impl_UniquePtrFactory_Create_2(FileDownloader*);
extern UniquePtr<Job> impl_UniquePtrFactory_StaticCast(UniquePtr<FileDownloader>&&);
class LegalDocument {
public:
  char documentData[0x128];
};
typedef Callback<bnet_std::void_t, HttpResponseInfo> DownloadCallback;
extern FileDownloader* bnet_LegalDocument_CreateDownloader(LegalDocument*, const DownloadCallback&);

namespace _impl {
template<class T, int N, bool Fixed, class Alloc> class FixedVector {
public:
  T *data, *inlineMarker;
  size_t capacity, size;
  T local[N];
  T* begin() { return data == inlineMarker ? local : data; }
  T* end() { return data != inlineMarker ? data + size : local + size; }
};
}
typedef _impl::FixedVector<LegalDocument,5,true,_impl::StdAllocator<LegalDocument> > Documents;
struct DocumentResult {
  void *methods, *observer;
  bool received;
  UniquePtr<Documents> documents;
  BNetError error;
  void set(UniquePtr<Documents>& value) {
    received = true;
    void (*priorDestroy)(Documents*) = documents.destroy;
    documents.destroy = value.destroy;
    value.destroy = priorDestroy;
    Documents* prior = documents.ptr;
    documents.ptr = value.ptr;
    value.ptr = prior;
    if (value.destroy) value.destroy(value.ptr);
    value.ptr = 0;
  }
};
extern void bnet_Callback_SetStatus(DocumentResult*, const HttpResponseInfo&);
class ListLegalDocumentsFlow
    : public Sequence<ta::NonThreadSafe, ta::ErrorPropagation>,
      public _impl::Observable<_impl::AsyncOperation, BNetError> {
public:
  virtual ~ListLegalDocumentsFlow();
  void bnet_ListLegalDocumentsFlow_OnLegalDocumentsDownloaded(unsigned long long, bnet_std::void_t&&, BNetError, const HttpResponseInfo&);
private:
  void OnLegalDocumentsListed(unsigned long long, UniquePtr<Documents>&&, BNetError, const HttpResponseInfo&);
public:
  const void *context;
  UniquePtr<DocumentResult> output;
  bool active, cancelled;
  float progress;
  bool required;
  std::atomic<size_t> outstanding;
};
extern void bnet_ListLegalDocumentsFlow_OnCompletion(ListLegalDocumentsFlow*);
typedef CallbackBind<DownloadCallback, ListLegalDocumentsFlow> Bound;
}
using namespace bnet;
// src: PDB 1.10.155 0x14264f560
void ListLegalDocumentsFlow::OnLegalDocumentsListed(unsigned long long, UniquePtr<Documents>&& documents,
                   BNetError error, const HttpResponseInfo &info) {
  if (error == success) {
    if (required && documents->size > 0) {
      outstanding = documents->size;
      for (LegalDocument *it = documents->begin(), *end = documents->end(); it != end; ++it) {
        Bound::Method method = &ListLegalDocumentsFlow::bnet_ListLegalDocumentsFlow_OnLegalDocumentsDownloaded;
        Submit(impl_UniquePtrFactory_StaticCast(impl_UniquePtrFactory_Create_2(bnet_LegalDocument_CreateDownloader(it, Bound(this, method)))));
      }
      progress = 0.5f;
      output->set(documents);
    } else {
      progress = 1.0f;
      output->set(documents);
      bnet_Callback_SetStatus(output.ptr, info);
      bnet_ListLegalDocumentsFlow_OnCompletion(this);
    }
  } else {
    output->error = error;
    bnet_Callback_SetStatus(output.ptr, info);
    bnet_ListLegalDocumentsFlow_OnCompletion(this);
  }
}
}   // namespace f4m_14264f560
