#include "f4_common.h"
#include <atomic>
#include <new>
#include <cstring>
#include <algorithm>
#include <vector>
#include <type_traits>
#include <memory>
#include <intrin.h>
#include <string.h>
#include <utility>

// @f4 0x142616650
// ??0ChunkedUploadFlow@bnet@@QEAA@AEBVGlobalInfo@1@AEBVUser@1@PEBDV?$Optional@W4Platform@bnet@@$00@1@2_KPEBE44AEBVOnOperationCompleted@1@AEBV?$Callback@V?$UniquePtr@VUgcChunkUploadResult@bnet@@@bnet@@VH
namespace f4m_142616660 {
extern void *(*impl_Memory_s_allocator)(size_t);
extern void (*DAT_1465a34c0)(void *);
extern void bnet_UserProvider_ctor(void *, const void *);



struct CbBase_142697a10 { virtual ~CbBase_142697a10() {} };
namespace bnet {
namespace ta {
struct ThreadSafe {};
struct ErrorPropagation {};
}
class CallbackBase : public CbBase_142697a10 {
public:
  virtual ~CallbackBase() {}
};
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
  typedef void (Flow::*Method)(void *);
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
class Job {
public:
  virtual ~Job() {}
  char jobState[16];
};
class IJobCollection {
public:
  virtual ~IJobCollection() {}
  void detail_Composite_Push(JobHandle_FUN_1425eede0);
};
template <class Thread> class Composite : public Job, public IJobCollection {
public:
  Composite();
  char compositeState[0x178 - 0x20];
};
template <class Thread, class Error> class Sequence : public Composite<Thread> {
public:
  virtual ~Sequence() {}
};
enum BNetError { success };
namespace _impl {
class AsyncOperation {
public:
  virtual ~AsyncOperation() {}
  long long operationId;
  char operationState[0x18];
};
template <class T, class E> class Observable : public T {
public:
  Observable();
  virtual ~Observable() {}
};
class RefCount {
public:
    explicit RefCount(long initial) : refs(0) { refs = initial; }
    virtual ~RefCount() {}
private:
    std::atomic<long> refs;
};
class CriticalSection_FUN_1425ddfa0 {
public:
  CriticalSection_FUN_1425ddfa0();
  ~CriticalSection_FUN_1425ddfa0();
private:
  char nativeSection[0x28];
};
class SharedMutex : public RefCount {
public:
  SharedMutex() : RefCount(1) {}
  virtual ~SharedMutex() {}
  CriticalSection_FUN_1425ddfa0 lock;
  static void *operator new(size_t, void* p) { return p; }
};
}
class IUgcUploader {
public:
    virtual ~IUgcUploader() {}
};
struct Session;
struct SessionRef { Session* session; void* control; };
struct WeakSession {
    void* session;
    void* control;
    WeakSession(const SessionRef& connection) { bnet_UserProvider_ctor(this, &connection); }
    ~WeakSession();
};
extern void detail_FixedString_Append(void*, const char*);
extern void detail_FixedString_Append_2(void*, const char*);
template<class T> struct UploadAllocator : std::allocator<T> {
    template<class U> struct rebind { typedef UploadAllocator<U> other; };
    UploadAllocator() {}
    template<class U> UploadAllocator(const UploadAllocator<U>&) {}
    T* allocate(size_t n) { return static_cast<T*>(impl_Memory_s_allocator(n * sizeof(T))); }
    void deallocate(T* memory, size_t) { DAT_1465a34c0(memory); }
};
template<unsigned N> struct UploadString {
    std::vector<char, UploadAllocator<char> > heap;
    size_t length;
    char text[N];
    UploadString(const char* source) : length(0) {
        text[0] = 0;
        heap.clear();
        if (N == 10) detail_FixedString_Append(this, source);
        else detail_FixedString_Append_2(this, source);
    }
    const char* data() const { return heap.capacity() ? heap.data() : text; }
};
struct OptionalPlatform {
    int platform;
    bool present;
    OptionalPlatform(const OptionalPlatform& other) : present(other.present) {
        if (other.present) platform = other.platform;
    }
    ~OptionalPlatform() { if (present) present = false; }
};
struct UploadHandle {
    void* state[4];
    UploadHandle();
    ~UploadHandle();
};
extern void bnet_AsyncOperationProxy_ctor(UploadHandle*);
inline UploadHandle::UploadHandle() { bnet_AsyncOperationProxy_ctor(this); }
struct DigestState {
    unsigned digest[8];
    size_t bytes;
    unsigned char block[64];
    DigestState() { memset(this, 0, sizeof(*this)); }
};
extern void Sha256_Init(DigestState*);
class UgcChunkedUploadInitiationRequest {
public:
    UgcChunkedUploadInitiationRequest(const void*, const void*, const char*, OptionalPlatform,
                                     const char*, size_t, const CbBase_142697a10&);
    static void* operator new(size_t, void* p) { return p; }
private:
    char requestState[0x22668];
};
extern OwnedRequest impl_UniquePtrFactory_Create(UgcChunkedUploadInitiationRequest*);
extern OwnedJob bnet_TransportFactory_Create(OwnedRequest&&, JobOptions);
struct UploadCallback {
    void* vtable;
    long long operationId;
};
struct CallbackFactory {
    virtual ~CallbackFactory();
    virtual void release();
    virtual void cancel();
    virtual void notify();
    virtual UniquePtr<UploadCallback> create();
};
class ChunkedUploadFlow : public Sequence<ta::ThreadSafe,ta::ErrorPropagation>,
                          public _impl::Observable<_impl::AsyncOperation,BNetError>, public IUgcUploader {
public:
    const void* destination;
    WeakSession session;
    UploadString<10> name;
    OptionalPlatform platform;
    UploadString<96> contentType;
    size_t chunkLimit, chunkIndex, chunkSize;
    const unsigned char* chunkData;
    size_t chunkBytes;
    UploadHandle handle;
    size_t totalBytes, sentBytes;
    void* dispatcher;
    std::aligned_storage<sizeof(DigestState), std::alignment_of<DigestState>::value>::type hashStorage;
    UniquePtr<UploadCallback> callback;
    void* token;
    _impl::SharedMutex* owner;
    bool finished, cancelled;
    void* activeRequest;
    void bnet_ChunkedUploadFlow_OnUploadInitiated(void*);
    void bnet_ChunkedUploadFlow_CompleteWithError(unsigned long long, const HttpResponseInfo&);
    ChunkedUploadFlow(const void*, const SessionRef&, const char*, OptionalPlatform, const char*,
                      size_t, const unsigned char*, size_t, size_t, void* const&, CallbackFactory&);
};
typedef CallbackBind<Callback<unsigned long long,HttpResponseInfo>,ChunkedUploadFlow> InitiationCallback;

// The constructor leaves the second argument unused and reads the session from the third.
// src: RTTI bnet::ChunkedUploadFlow
ChunkedUploadFlow::ChunkedUploadFlow(const void*, const SessionRef& connection,
    const char* uploadName, OptionalPlatform targetPlatform, const char* uploadType,
    size_t limit, const unsigned char* data, size_t maxChunk, size_t size, void* const& executor, CallbackFactory& factory)
    : session(connection), name(uploadName), platform(targetPlatform), contentType(uploadType),
      chunkLimit(limit), chunkIndex(0), chunkSize(0), chunkData(data), chunkBytes(0),
      totalBytes(size), sentBytes(0), dispatcher(executor), callback(factory.create()),
      token(0), owner(new (impl_Memory_s_allocator(sizeof(_impl::SharedMutex))) _impl::SharedMutex), finished(false), cancelled(false), activeRequest(0) {
    new (&hashStorage) DigestState();
    const size_t requestedBytes = maxChunk;
    chunkBytes = (std::min)(requestedBytes, totalBytes - sentBytes);
    Sha256_Init(reinterpret_cast<DigestState*>(&hashStorage));
    const long long id = operationId;
    callback.ptr->operationId = id;
    if (chunkBytes > 0) {
        InitiationCallback::Method method = &ChunkedUploadFlow::bnet_ChunkedUploadFlow_OnUploadInitiated;
        const char* type = contentType.data();
        const char* filename = name.data();
        InitiationCallback bound(this, method);
        Session* activeSession = connection.session;
        UgcChunkedUploadInitiationRequest* request = new (impl_Memory_s_allocator(sizeof(UgcChunkedUploadInitiationRequest))) UgcChunkedUploadInitiationRequest(
            activeSession, &destination, filename, platform, type, chunkLimit, bound);
        detail_Composite_Push(bnet_TransportFactory_Create(impl_UniquePtrFactory_Create(request), JobOptions()));
    } else {
        bnet_ChunkedUploadFlow_CompleteWithError(0x17000000000007ULL, HttpResponseInfo());
    }
}
}
}   // namespace f4m_142616660

// @f4 0x142617170
// ?Cancel@ChunkedUploadFlow@bnet@@UEAAXXZ
namespace f4m_142617180 {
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

struct ConvertTag
{
    void* m_unused;
    ConvertTag() : m_unused(0) {}
};

class UploadChunkRequest;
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
    explicit RequestOwner(UploadChunkRequest* ptr);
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

struct Range
{
    Range() : m_first(-1), m_last(-1) {}
    int m_first;
    int m_last;
};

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

class HttpResponseInfo
{
public:
    __int64 m_code;
};

template <class R, class I>
class Callback : public CbBase_142625850
{
public:
    typedef R Result;
    Callback() : m_unk08(-1), m_unk10(false), m_unk18(0) {}
    virtual ~Callback() {}
    virtual void Invoke(R& result, I info) = 0;

    __int64 m_unk08;
    bool m_unk10;
    R m_result;
    __int64 m_unk18;
    Range m_unk20;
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

struct UploadInfo;
struct ChunkInfo;

struct Uploader
{
    UploadChunkRequest* impl_Memory_New(UploadInfo* upload, ChunkInfo* chunk, const CbBase_142625850& callback);
};

struct UploaderRef
{
    std::shared_ptr<Uploader> bnet_UserProvider_GetUser();
};

class ChunkedUploadBase : public Job, public IJobCollection
{
public:
    char m_unk20[0x158];
};

class IChunkSink
{
public:
    virtual void bnet_ChunkedUploadFlow_Cancel();
    char m_unk08[0x28];
    char m_upload[8];          // 30
    UploaderRef m_uploader;    // 38
    char m_unk39[0xd7];
    char m_chunk[0xd8];        // 110
    bool m_sending;            // 1e8
};

class ChunkedUploadFlow : public ChunkedUploadBase, public IChunkSink
{
public:
    virtual void bnet_ChunkedUploadFlow_Cancel();
    void bnet_ChunkedUploadFlow_OnCurrentUploadCancelled(bnet_std::void_t& result, HttpResponseInfo info);
};

typedef CallbackBind<Callback<bnet_std::void_t, HttpResponseInfo>, ChunkedUploadFlow> ChunkCallback;
}

// src: RTTI (class name from the CallbackBind vtable this method installs)
void bnet::ChunkedUploadFlow::bnet_ChunkedUploadFlow_Cancel()
{
    m_sending = true;
    std::shared_ptr<Uploader> uploader = m_uploader.bnet_UserProvider_GetUser();
    if (uploader)
    {
        Add(HttpOwner(RequestOwner(uploader->impl_Memory_New(
            reinterpret_cast<UploadInfo*>(m_upload), reinterpret_cast<ChunkInfo*>(m_chunk),
            ChunkCallback(this, &ChunkedUploadFlow::bnet_ChunkedUploadFlow_OnCurrentUploadCancelled)))));
    }
}
}   // namespace f4m_142617180

// @f4 0x142617790
// ?InternalUploadNextChunk@ChunkedUploadFlow@bnet@@AEAA?AW4BNetError@2@XZ
namespace f4m_1426177a0 {
struct CbBase_142697a10 {
    virtual ~CbBase_142697a10() {}
};
struct Sha256Context;
void Sha256Update(Sha256Context *, const unsigned char *, unsigned __int64);

namespace bnet {
enum BNetError { BNetErrorNone };
namespace _impl {
class AsyncOperation;
template <class Result, class Error> class Observable;
template <class Subject> class Observer {
public:
    void Release();
};
} // namespace _impl
} // namespace bnet

struct Source {
    char sourceState[0x18];
};
struct JobBase {
    virtual ~JobBase();
    char jobBaseState[0x10];
};
// The job object the request makes: its job base first, the observable source after it (+0x18).
struct UploadJob : JobBase, Source {};
class Handle : public bnet::_impl::Observer<bnet::_impl::Observable<bnet::_impl::AsyncOperation, bnet::BNetError> > {
public:
    Handle(Source *);
    ~Handle() { Release(); }
    char handleState[0x20];
    void bnet_AsyncOperationProxy_op_assign(const Handle &);
};

namespace bnet {
struct FixedBuffer {
    size_t length;
    char text[512];
    FixedBuffer() : length(0) { text[0] = 0; }
};
class HttpResponseInfo {
public:
    int status;
    int serverCode;
    size_t headerCapacity;
    FixedBuffer headers;
    size_t messageCapacity;
    FixedBuffer message;
    HttpResponseInfo() : status(-1), serverCode(-1) {}
};

struct CountedResource {
    virtual void Dispose() = 0;
    virtual void Release() = 0;
    long owners;
    long weakOwners;
};
struct UploadSession;
struct SessionRef {
    UploadSession *session;
    CountedResource *control;
    ~SessionRef() {
        CountedResource *owner = control;
        if (owner && _InterlockedDecrement(&owner->owners) == 0) {
            owner->Dispose();
            if (_InterlockedDecrement(&owner->weakOwners) == 0)
                owner->Release();
        }
    }
};
struct WeakSession {
    char weakState[0x10];
    SessionRef bnet_UserProvider_GetUser();
};
class ChunkedUploadFlow;

template <class Result, class Info> class Callback : public CbBase_142697a10 {
public:
    virtual ~Callback() {}
    long long id;
    bool enabled;
    Result value;
    void *pending;
    Info info;
    Callback() : id(-1), enabled(false), pending(0) {}
};
template <class Base, class Flow> class CallbackBind : public Base {
public:
    Flow *flow;
    typedef void (Flow::*Method)(size_t, const size_t &, size_t, const HttpResponseInfo &);
    Method method;
    CallbackBind(Flow *owner, Method target) : flow(owner), method(target) {}
};
typedef CallbackBind<Callback<unsigned long long, HttpResponseInfo>, ChunkedUploadFlow> Completion;

struct OwnedRequest {
    UploadJob *job;
    void (*destroy)(void *);
    UploadJob *Release() {
        UploadJob *p = job;
        job = 0;
        return p;
    }
    OwnedRequest() : job(0), destroy(0) {}
    void Reset() {
        if (destroy)
            destroy(job);
        job = 0;
        destroy = 0;
    }
    // Release the previous request before taking ownership of the new one.
    OwnedRequest &operator=(OwnedRequest &&other) {
        Reset();
        destroy = other.destroy;
        other.destroy = 0;
        job = other.job;
        other.job = 0;
        return *this;
    }
    ~OwnedRequest() {
        if (destroy)
            destroy(job);
        job = 0;
    }
};

struct OwnedJob {
    UploadJob *job;
    void (*destroy)(void *);
    UploadJob *Release() {
        UploadJob *p = job;
        job = 0;
        return p;
    }
    OwnedJob() : job(0), destroy(0) {}
    void Reset() {
        if (destroy)
            destroy(job);
        job = 0;
        destroy = 0;
    }
    // Release the previous request before taking ownership of the new one.
    OwnedJob &operator=(OwnedJob &&other) {
        Reset();
        destroy = other.destroy;
        other.destroy = 0;
        job = other.job;
        other.job = 0;
        return *this;
    }
    ~OwnedJob() {
        if (destroy)
            destroy(job);
        job = 0;
    }
};

typedef void (*JobDeleter)(void *);
extern void impl_Memory_Deleter(void *);

struct JobOwner {
    UploadJob *job;
    explicit JobOwner(UploadJob *p) : job(p) {}
    UploadJob *Release() {
        UploadJob *p = job;
        job = 0;
        return p;
    }
    ~JobOwner() {
        if (job)
            delete job;
    }

private:
    JobOwner(const JobOwner &);
    JobOwner &operator=(const JobOwner &);
};

struct JobHandle {
    UploadJob *job;
    JobDeleter destroy;
    JobHandle(JobOwner &&source, JobDeleter deleter) : job(source.Release()), destroy(deleter) {}
    ~JobHandle() {
        if (destroy)
            destroy(job);
        job = 0;
    }
    JobHandle(const JobHandle &);
};

// The returned handle takes the job pointer and the supplied cleanup callback.
// @f4-second-body 0x1425eedb0
JobHandle bnet_UniquePtr_StaticCast(OwnedJob &&source, JobDeleter deleter) {
    JobOwner owner(source.Release());
    return JobHandle(static_cast<JobOwner &&>(owner), deleter);
}

// The factory passes its return buffer directly to the handle builder.
// @f4-second-body 0x1425eede0
JobHandle impl_UniquePtrFactory_StaticCast(OwnedJob &&source) {
    return bnet_UniquePtr_StaticCast(static_cast<OwnedJob &&>(source), impl_Memory_Deleter);
}

struct JobCollection {
    virtual void Add(JobHandle);
};
struct JobOptions {
    void *context;
    JobOptions() : context(0) {}
};
struct UploadDestination {
    char destinationState[8];
};
template <size_t N> struct UploadString {
    std::vector<char> heap;
    size_t size;
    char local[N];
    const char *data() const {
        return heap.capacity() ? heap.data() : local;
    }
};
struct UploadRequest;
struct Lock {
    char lockState[0x10];
};
struct LockedOwner {
    char ownerState[0x10];
    Lock lock;
};
struct Link {
    void *back;
};

extern void impl_Mutex_lock(Lock *);
extern void impl_Mutex_unlock(Lock *);
extern OwnedRequest impl_UniquePtrFactory_Create(UploadRequest *);
extern OwnedJob bnet_TransportFactory_Create(OwnedRequest &&, JobOptions);
extern UploadRequest *impl_Memory_New_2(UploadSession *, const UploadDestination &, const char *const &, const unsigned long long &,
                                    const unsigned long long &, const unsigned char *const &, const unsigned long long &,
                                    const CbBase_142697a10 &);

struct Guard {
    LockedOwner *held;
    Guard(LockedOwner *o) : held(o) {
        if (held)
            impl_Mutex_lock(&held->lock);
    }
    ~Guard() {
        if (held)
            impl_Mutex_unlock(&held->lock);
    }
};
struct FlowJob { virtual ~FlowJob(); char data[16]; };
class ChunkedUploadFlow : public FlowJob, public JobCollection {
public:
    void bnet_ChunkedUploadFlow_OnChunkUploaded(size_t, const size_t &, size_t, const HttpResponseInfo &);

    char collectionState[0x1a8 - 0x18 - sizeof(JobCollection)];
    UploadDestination destination;      // +0x1a8
    WeakSession session;                // +0x1b0
    UploadString<10> name;              // +0x1c0
    int platform;
    bool hasPlatform;
    UploadString<96> contentType;
    unsigned long long chunkLimit;      // +0x278
    unsigned long long chunkIndex;      // +0x280
    unsigned long long chunkSize;       // +0x288
    const unsigned char *chunkData;     // +0x290
    unsigned long long chunkBytes;      // +0x298
    Handle uploadHandle;                // +0x2a0
    size_t totalBytes, sentBytes;
    void *dispatcher;
    char hash[0x350 - 0x2d8];           // +0x2d8
    Link *link;                         // +0x350
    LockedOwner *owner;                 // +0x358
    bool finished;                     // +0x360
    unsigned long long bnet_ChunkedUploadFlow_InternalUploadNextChunk();
    void bnet_ChunkedUploadFlow_CompleteWithError(unsigned long long, const HttpResponseInfo &);
};

// src: RTTI bnet::ChunkedUploadFlow
unsigned long long ChunkedUploadFlow::bnet_ChunkedUploadFlow_InternalUploadNextChunk() {
    {
        Guard guard(owner);
        if (link) {
            link->back = 0;
            link = 0;
        }
    }
    Sha256Update(reinterpret_cast<Sha256Context *>(hash), chunkData, chunkBytes);
    if (finished)
        return 0x3000000000008ULL;
    if (chunkIndex < chunkLimit) {
        ++chunkIndex;
        OwnedJob job;
        {
            SessionRef active = session.bnet_UserProvider_GetUser();
            UploadSession *current = active.session;
            if (current) {
                Completion::Method target = &ChunkedUploadFlow::bnet_ChunkedUploadFlow_OnChunkUploaded;
                const char *filename = name.data();
                Completion completion(this, target);
                job = bnet_TransportFactory_Create(
                    impl_UniquePtrFactory_Create(impl_Memory_New_2(current, destination, filename, chunkSize, chunkIndex, chunkData, chunkBytes, completion)),
                    JobOptions());
            } else {
                bnet_ChunkedUploadFlow_CompleteWithError(0x2000000000003ULL, HttpResponseInfo());
                return 0x2000000000003ULL;
            }
        }
        uploadHandle.bnet_AsyncOperationProxy_op_assign(Handle(static_cast<Source *>(job.job)));
        Add(impl_UniquePtrFactory_StaticCast(static_cast<OwnedJob &&>(job)));
        return 0;
    }
    return 0x17000000000002ULL;
}
}
}   // namespace f4m_1426177a0

// @f4 0x142617bd0
// ?OnChunkUploaded@ChunkedUploadFlow@bnet@@AEAAX_K0W4BNetError@2@AEBVHttpResponseInfo@2@@Z
namespace f4m_142617be0 {
extern const char DAT_143051780[];
extern void *(*impl_Memory_s_allocator)(size_t);
extern void (*DAT_1465a34c0)(void *);
namespace bnet_std {
struct void_t {};
} // namespace bnet_std
namespace bnet {
template <class T> struct HeapAllocator : std::allocator<T> {
  template <class U> struct rebind {
    typedef HeapAllocator<U> other;
  };
  HeapAllocator() {}
  template <class U> HeapAllocator(const HeapAllocator<U> &) {}
  T *allocate(size_t);
  void deallocate(T *memory, size_t) { DAT_1465a34c0(memory); }
};
struct DigestText {
  std::vector<char, HeapAllocator<char>> heap;
  size_t length;
  char local[65];
  DigestText() : length(0) {
    local[0] = 0;
    heap.clear();
  }
  char *data() { return heap.capacity() ? heap.data() : local; }
};
struct DigestState {
  unsigned digest[8];
  unsigned __int64 bytes;
  unsigned char block[64];
};
extern void Sha256_Final(DigestState *, unsigned *);
extern void detail_FixedString_format(DigestText *, const char *, ...);
struct FixedText {
  size_t length;
  char text[512];
  FixedText() : length(0) { text[0] = 0; }
};
class HttpResponseInfo {
public:
  int status, serverCode;
  size_t headerCapacity;
  FixedText headers;
  size_t messageCapacity;
  FixedText message;
  HttpResponseInfo() : status(-1), serverCode(-1) {}
};
class CallbackBase {
public:
  virtual ~CallbackBase() {}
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
  typedef void (Flow::*Method)();
  Flow *flow;
  Method method;
  CallbackBind(Flow *owner, Method target) : flow(owner), method(target) {}
  virtual ~CallbackBind() {}
};
template <class T> struct Owned {
  T *p;
  void (*destroy)(void *);
  void Reset() {
    if (destroy)
      destroy(p);
    p = 0;
  }
  Owned &operator=(Owned &&other) {
    void (*d)(void *) = destroy;
    destroy = other.destroy;
    other.destroy = d;
    T *old = p;
    p = other.p;
    other.p = old;
    other.Reset();
    return *this;
  }
  ~Owned() { Reset(); }
};
struct Job;
struct NewJob;
struct FlowJob;
struct UploadCallback {
  virtual ~UploadCallback();
  long long id;
  bool started;
  Owned<Job> job;
  void Start(Owned<Job> &&pending) {
    started = true;
    job = static_cast<Owned<Job> &&>(pending);
  }
};
struct CallbackFactory {
  virtual void slot0();
  virtual void slot1();
  virtual void slot2();
  virtual void slot3();
  virtual Owned<UploadCallback> Create();
};
struct Runnable {
  virtual ~Runnable();
  virtual void Run();
};
struct Dispatcher {
  virtual void slot0();
  virtual void slot1();
  virtual void slot2();
  virtual void Post(const Owned<Runnable> &);
};
struct JobHandle_FUN_1425eede0 {
  JobHandle_FUN_1425eede0(Owned<FlowJob> &&);
  void *ptr;
  void (*release)(void *);
};
typedef JobHandle_FUN_1425eede0 JobHandle;
struct JobCollection {
  virtual void Add(const JobHandle &);
  void Append(const JobHandle &job) { Add(job); }
};
struct JobBase {
  virtual ~JobBase();
  char jobState[16];
};
struct OwnerLock {
  void *vtable;
  long refs, weak;
  char mutex[8];
};
extern void impl_Mutex_lock(void *);
extern void impl_Mutex_unlock(void *);
struct Guard {
  OwnerLock *owner;
  explicit Guard(OwnerLock *o) : owner(o) {
    if (owner)
      impl_Mutex_lock(owner->mutex);
  }
  ~Guard() {
    if (owner)
      impl_Mutex_unlock(owner->mutex);
  }
};
struct Session;
struct RefControl {
  virtual void Dispose() = 0;
  virtual void Release() = 0;
  long owners, weakOwners;
};
struct SessionRef {
  Session *session;
  RefControl *control;
  ~SessionRef() {
    RefControl *owner = control;
    if (owner && !_InterlockedDecrement(&owner->owners)) {
      owner->Dispose();
      if (!_InterlockedDecrement(&owner->weakOwners))
        owner->Release();
    }
  }
};
struct WeakSession {
  Session *session;
  RefControl *control;
  SessionRef bnet_UserProvider_GetUser();
};
class IUgcUploader;
struct ChunkToken {
  IUgcUploader *uploader;
  int kind;
  size_t index, chunkSize;
  OwnerLock *owner;
  ChunkToken(IUgcUploader *flow, size_t chunk, size_t size, OwnerLock *link)
      : uploader(flow), kind(1), index(chunk), chunkSize(size), owner(link) {
    _InterlockedExchangeAdd(&link->refs, 1);
  }
};
struct Destination {
  size_t id;
};
class UgcChunkedUploadCompletionRequest_FUN_142697730 {
public:
  char state[0x22668];
  // The constructor consumes a session, a destination, a chunk value, digest
  // text and a bound callback.
  UgcChunkedUploadCompletionRequest_FUN_142697730(Session *,
                                                  const Destination &, size_t,
                                                  const char *,
                                                  const CallbackBase &);
  static void *operator new(size_t, void *storage) { return storage; }
};
typedef UgcChunkedUploadCompletionRequest_FUN_142697730
    UgcChunkedUploadCompletionRequest;
extern void bnet_Callback_SetStatus(UploadCallback *, const HttpResponseInfo &);
extern Owned<Job> impl_UniquePtrFactory_Create_2(ChunkToken *);
extern Owned<Runnable> impl_UniquePtrFactory_StaticCast_2(const Owned<UploadCallback> &);
extern Owned<NewJob> impl_UniquePtrFactory_Create(UgcChunkedUploadCompletionRequest *);
struct JobOptions {
  void *context;
  JobOptions() : context(0) {}
};
extern Owned<FlowJob> bnet_TransportFactory_Create(Owned<NewJob> &&, JobOptions);

class QueuedComposite : public JobBase, public JobCollection {
  char compositeState[0x180];
};
class IUgcUploader {
public:
  virtual ~IUgcUploader();
};
class ChunkedUploadFlow : public QueuedComposite, public IUgcUploader {
public:
  Destination destination;
  WeakSession session;
  char configuration[0xb8];
  size_t chunkLimit, chunkIndex, chunkSize;
  const unsigned char *chunkData;
  size_t chunkBytes;
  char uploadHandle[0x28];
  size_t sentBytes;
  Dispatcher *dispatcher;
  DigestState hash;
  CallbackFactory *factory;
  void (*factoryDeleter)(void *);
  ChunkToken *token;
  OwnerLock *owner;
  void bnet_ChunkedUploadFlow_CompleteWithError(unsigned __int64, const HttpResponseInfo &);
  void bnet_ChunkedUploadFlow_DetachResult();
  void bnet_ChunkedUploadFlow_OnFileCompleted();
  void bnet_ChunkedUploadFlow_OnChunkUploaded(unsigned __int64, const unsigned __int64 &,
                     unsigned __int64, const HttpResponseInfo &);
  void Dispatch(const Owned<Runnable> &task) {
    if (dispatcher)
      dispatcher->Post(task);
    else
      task.p->Run();
  }
};
typedef CallbackBind<Callback<bnet_std::void_t, HttpResponseInfo>,
                     ChunkedUploadFlow>
    Completion;
static __forceinline void QueueCompletion(ChunkedUploadFlow *flow,
                                          Session *session, char *digest,
                                          Completion &callback) {
  flow->Append(JobHandle(bnet_TransportFactory_Create(
      impl_UniquePtrFactory_Create(
          new (impl_Memory_s_allocator(sizeof(UgcChunkedUploadCompletionRequest)))
              UgcChunkedUploadCompletionRequest(session, flow->destination,
                                                flow->chunkSize, digest,
                                                callback)),
      JobOptions())));
}
// src: RTTI bnet::ChunkedUploadFlow
void ChunkedUploadFlow::bnet_ChunkedUploadFlow_OnChunkUploaded(unsigned __int64,
                                      const unsigned __int64 &,
                                      unsigned __int64 error,
                                      const HttpResponseInfo &info) {
  {
    Guard guard(owner);
    if (token) {
      token->uploader = 0;
      token = 0;
    }
  }
  if (error) {
    bnet_ChunkedUploadFlow_CompleteWithError(error, info);
    return;
  }
  sentBytes += chunkBytes;
  if (chunkIndex < chunkLimit) {
    Owned<UploadCallback> callback = factory->Create();
    bnet_Callback_SetStatus(callback.p, info);
    bnet_ChunkedUploadFlow_DetachResult();
    token = new (impl_Memory_s_allocator(sizeof(ChunkToken)))
        ChunkToken(this, chunkIndex, chunkSize, owner);
    callback.p->Start(impl_UniquePtrFactory_Create_2(token));
    Dispatch(impl_UniquePtrFactory_StaticCast_2(callback));
    return;
  }
  unsigned words[8];
  Sha256_Final(&hash, words);
  DigestText digest;
  detail_FixedString_format(&digest, DAT_143051780, words[7], words[6], words[5], words[4],
                words[3], words[2], words[1], words[0]);
  char *hex = digest.data();
  size_t count = digest.length / 2;
  for (size_t i = 0; i < count / 2; ++i) {
    unsigned short low;
    memcpy(&low, hex + 2 * i, 2);
    size_t back = count - i - 1;
    memcpy(hex + 2 * i, hex + 2 * back, 2);
    memcpy(hex + 2 * back, &low, 2);
  }
  SessionRef active = session.bnet_UserProvider_GetUser();
  if (active.session) {
    Completion::Method method = &ChunkedUploadFlow::bnet_ChunkedUploadFlow_OnFileCompleted;
    char *text = digest.data();
    Completion completion(this, method);
    QueueCompletion(this, active.session, text, completion);
  } else
    bnet_ChunkedUploadFlow_CompleteWithError(0x2000000000003ULL, info);
}
} // namespace bnet
}   // namespace f4m_142617be0

// @f4 0x142618480
// ?OnUploadCancelledAndReinitiated@ChunkedUploadFlow@bnet@@AEAAX_K0W4BNetError@2@AEBVHttpResponseInfo@2@@Z
namespace f4m_142618490 {
struct K2Local
{
    unsigned __int64 f0;
    unsigned __int64 f8;
    unsigned __int64 f10;
    unsigned char f18;
    unsigned char pad1[0x207];
    unsigned __int64 f220;
    unsigned char f228;
    unsigned char rest[0x207];
};

extern "C" void bnet_ChunkedUploadFlow_CompleteWithError(void* self, void* p, K2Local* data);
extern "C" void* bnet_ChunkedUploadFlow_InternalUploadNextChunk();

void bnet_ChunkedUploadFlow_OnUploadCancelledAndReinitiated(void* self, unsigned __int64 a2, unsigned __int64 a3, void* a4, K2Local* a5)
{
    *(unsigned __int64*)((char*)self + 0x288) = a3;
    if (a4)
    {
        bnet_ChunkedUploadFlow_CompleteWithError(self, a4, a5);
        return;
    }

    void* p = bnet_ChunkedUploadFlow_InternalUploadNextChunk();
    if (p)
    {
        K2Local local;
        local.f0 = (unsigned __int64)-1;
        local.f10 = 0;
        local.f18 = 0;
        local.f220 = 0;
        local.f228 = 0;
        bnet_ChunkedUploadFlow_CompleteWithError(self, p, &local);
    }
}
}   // namespace f4m_142618490

// @f4 0x142618510
// ?OnUploadExistingUploadCancelled@ChunkedUploadFlow@bnet@@AEAAX_K$$QEAUvoid_t@bnet_std@@W4BNetError@2@AEBVHttpResponseInfo@2@@Z
namespace f4m_142618520 {
struct CbBase_142697a10
{
    virtual ~CbBase_142697a10() {}
};

extern void* (*impl_Memory_s_allocator)(unsigned int size);   // SDK alloc

namespace bnet_std
{
struct void_t {};
}

namespace bnet
{
typedef void (*Deleter)(void*);

struct ConvertTag
{
    void* m_unused;
    ConvertTag() : m_unused(0) {}
};

struct OptionalPlatform
{
    OptionalPlatform(const OptionalPlatform& other)
    {
        m_set = other.m_set;
        if (m_set)
            m_value = other.m_value;
    }
    int m_value;
    bool m_set;
};

class UgcChunkedUploadInitiationRequest
{
public:
    UgcChunkedUploadInitiationRequest(const void* uploader, const void* upload, const char* name, OptionalPlatform platform,
                                      const char* type, unsigned __int64 size, const CbBase_142697a10& callback);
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
    explicit RequestOwner(UgcChunkedUploadInitiationRequest* ptr);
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

struct Range
{
    Range() : m_first(-1), m_last(-1) {}
    int m_first;
    int m_last;
};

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

class HttpResponseInfo
{
public:
    __int64 m_code;
};

template <class R, class I>
class Callback : public CbBase_142697a10
{
public:
    typedef R Result;
    Callback() : m_unk08(-1), m_unk10(false), m_unk18(0) {}
    virtual ~Callback() {}
    virtual void Invoke(R& result, I info) = 0;

    __int64 m_unk08;
    bool m_unk10;
    R m_result;
    __int64 m_unk18;
    Range m_unk20;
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

struct Uploader;

struct UploaderRef
{
    std::shared_ptr<Uploader> bnet_UserProvider_GetUser();
};

class Text
{
public:
    char* Get()
    {
        char* text = m_begin;
        if (m_end == text)
            text = m_inline;
        return text;
    }
    char* m_begin;
    char* m_unk08;
    char* m_end;
    char* m_unk18;
    char m_inline[0x10];
};

class ChunkedUploadFlow : public Job, public IJobCollection
{
public:
    void bnet_ChunkedUploadFlow_OnUploadExistingUploadCancelled(void* sender, void* result, unsigned __int64 error, void* info);
    void bnet_ChunkedUploadFlow_CompleteWithError(unsigned __int64 error, void* info);
    void bnet_ChunkedUploadFlow_OnUploadCancelledAndReinitiated(unsigned __int64& result, HttpResponseInfo info);

    char m_unk20[0x188];
    char m_upload[8];               // 1a8
    UploaderRef m_uploader;         // 1b0
    char m_unk1b1[0xf];
    Text m_name;                    // 1c0
    OptionalPlatform m_platform;    // 1f0
    Text m_type;                    // 1f8
    char m_unk228[0x50];
    unsigned __int64 m_size;        // 278
};

typedef CallbackBind<Callback<unsigned __int64, HttpResponseInfo>, ChunkedUploadFlow> ChunkCallback;

template <class T, unsigned int Size, class A1, class A2, class A3, class A4, class A5, class A6, class A7>
__forceinline T* New(const A1& a1, const A2& a2, const A3& a3, const A4& a4, const A5& a5, const A6& a6, const A7& a7)
{
    return new (impl_Memory_s_allocator(Size)) T(a1, a2, a3, a4, a5, a6, a7);
}
}

// src: RTTI (class name from the CallbackBind vtable this method installs)
void bnet::ChunkedUploadFlow::bnet_ChunkedUploadFlow_OnUploadExistingUploadCancelled(void* sender, void* result, unsigned __int64 error, void* info)
{
    std::shared_ptr<Uploader> uploader = m_uploader.bnet_UserProvider_GetUser();
    if (uploader)
    {
        Add(HttpOwner(RequestOwner(New<UgcChunkedUploadInitiationRequest, 0x22668>(
            uploader.get(), m_upload, m_name.Get(), m_platform, m_type.Get(), m_size,
            ChunkCallback(this, &ChunkedUploadFlow::bnet_ChunkedUploadFlow_OnUploadCancelledAndReinitiated)))));
    }
    else
    {
        bnet_ChunkedUploadFlow_CompleteWithError(0x2000000000003, info);
    }
}
}   // namespace f4m_142618520

// @f4 0x142618740
// ?OnUploadInitiated@ChunkedUploadFlow@bnet@@AEAAX_K0W4BNetError@2@AEBVHttpResponseInfo@2@@Z
namespace f4m_142618750 {
namespace bnet_std {
// src: PDB 1.10.155 bnet_std::void_t
struct void_t {
};
}

namespace bnet {

// src: PDB 1.10.155 bnet::BNetError
enum BNetError : __int64 {
};

class GlobalInfo {
};

class HttpResponseInfo {
public:
    // src: PDB 1.10.155 bnet::_impl::_detail::FixedString<char,512,0,0,bnet::_impl::StdAllocator<char> >
    struct FixedString512 {
        struct FakeVector {
        };
        FakeVector m_dynamicBuffer;
        unsigned __int64 m_length;
        char m_buffer[512];
        FixedString512() : m_length(0) { m_buffer[0] = 0; }
    };

    int m_status;
    int m_code;
    FixedString512 m_serverMessage;
    FixedString512 m_additionalInformation;

    HttpResponseInfo() : m_status(-1), m_code(-1) {}
};

class BaseCallback {
public:
    virtual ~BaseCallback() {}
};

template <class Result, class Info>
class Callback : public BaseCallback {
public:
    virtual ~Callback() {}
    virtual void Invoke(Result aResult, Info& arInfo);
    Callback() : m_operationId(-1), m_dataSet(false), m_error((BNetError)0) {}

    unsigned __int64 m_operationId;
    bool m_dataSet;
    Result m_data;
    BNetError m_error;
    Info m_status;
};

class ChunkedUploadFlow;

template <class Cb, class Owner>
struct CallbackBind : public Cb {
    typedef void (Owner::*Method)(unsigned __int64, unsigned __int64, BNetError, HttpResponseInfo&);
    CallbackBind(Owner* apOwner, Method apMethod) : pOwner(apOwner), pMethod(apMethod) {}
    virtual void Invoke(bnet_std::void_t aResult, HttpResponseInfo& arInfo);
    Owner* pOwner;
    Method pMethod;
};

typedef CallbackBind<Callback<bnet_std::void_t, HttpResponseInfo>, ChunkedUploadFlow> RetryCallback;

struct SharedCount {
    virtual void Dispose();
    virtual void Destroy();
    volatile long iUses;
    volatile long iWeaks;
};

struct SharedUser {
    void* pData;
    SharedCount* pCount;
    ~SharedUser()
    {
        SharedCount* pShared = pCount;
        if (pShared) {
            if (_InterlockedDecrement(&pShared->iUses) == 0) {
                pShared->Dispose();
                if (_InterlockedDecrement(&pShared->iWeaks) == 0)
                    pShared->Destroy();
            }
        }
    }
};

struct UserProvider {
    SharedUser bnet_UserProvider_GetUser();
    SharedUser m_user;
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

void* impl_Memory_New(void* apUser, GlobalInfo* apGlobalInfo, unsigned __int64* apUploadId, const RetryCallback& arCallback);
extern OwnedRequest impl_UniquePtrFactory_Create(void* apRequest);
extern OwnedJob bnet_TransportFactory_Create(OwnedRequest&& arJob, JobOptions aOptions);

struct JobBase {
    virtual ~JobBase();
    char jobState[16];
};

struct JobCollection {
    virtual void SubmitJob(const JobHandle_FUN_1425eede0& arHandle);
    char collectionStorage[0x188];
};

// src: PDB 1.10.155 bnet::ChunkedUploadFlow
class ChunkedUploadFlow : public JobBase, public JobCollection {
public:
    void OnUploadInitiated(unsigned __int64 uiFirst, unsigned __int64 uiSecond, BNetError error, HttpResponseInfo& arInfo);
    void bnet_ChunkedUploadFlow_OnUploadExistingUploadCancelled(unsigned __int64 uiFirst, unsigned __int64 uiSecond, BNetError error, HttpResponseInfo& arInfo);
    BNetError bnet_ChunkedUploadFlow_InternalUploadNextChunk();
    void bnet_ChunkedUploadFlow_CompleteWithError(BNetError error, HttpResponseInfo& arInfo);

    GlobalInfo m_globalInfo;
    UserProvider m_userProvider;
    char reserved1[0xc8];
    unsigned __int64 m_uiUploadId;
};

// src: PDB 1.10.155 bnet::ChunkedUploadFlow::OnUploadInitiated
void ChunkedUploadFlow::OnUploadInitiated(unsigned __int64 uiFirst, unsigned __int64 uiSecond, BNetError error, HttpResponseInfo& arInfo)
{
    (void)uiFirst;
    m_uiUploadId = uiSecond;
    if (error != (BNetError)0) {
        if (arInfo.m_code == 5051) {
            SharedUser user = m_userProvider.bnet_UserProvider_GetUser();
            if (user.pData != 0) {
                SubmitJob(std::move(JobHandle_FUN_1425eede0(bnet_TransportFactory_Create(
                    impl_UniquePtrFactory_Create(impl_Memory_New(user.pData, &m_globalInfo, &m_uiUploadId,
                        RetryCallback(this, &ChunkedUploadFlow::bnet_ChunkedUploadFlow_OnUploadExistingUploadCancelled))),
                    JobOptions()))));
            } else {
                bnet_ChunkedUploadFlow_CompleteWithError((BNetError)0x2000000000003ULL, arInfo);
            }
        } else {
            bnet_ChunkedUploadFlow_CompleteWithError(error, arInfo);
        }
    } else {
        BNetError nextError = bnet_ChunkedUploadFlow_InternalUploadNextChunk();
        if (nextError != (BNetError)0) {
            HttpResponseInfo responseInfo;
            bnet_ChunkedUploadFlow_CompleteWithError(nextError, responseInfo);
        }
    }
}

} // namespace bnet
}   // namespace f4m_142618750
