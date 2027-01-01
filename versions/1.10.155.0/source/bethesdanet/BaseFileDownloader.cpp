#include "f4_common.h"
#include <new>
#include <vector>
#include <intrin.h>

// @f4 0x14269e290
// ??0?$FixedString@$0BAA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@PEBD_K@Z
namespace f4m_14269e2a0 {
// src: PC_PDB_2019 0x14269e2a0
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2_14269e2a0 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_14269e2a0();
};

void detail_FixedString_Append(void* apThis);

FixedVectorImpl2_14269e2a0::FixedVectorImpl2_14269e2a0()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	detail_FixedString_Append(this);
}
}   // namespace f4m_14269e2a0

// @f4 0x14269e2d0
// ??0?$FixedString@D$0BAA@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@PEBD_K@Z
namespace f4m_14269e2e0 {
// src: PC_PDB_2019 0x14269e2e0
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2_14269e2e0 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_14269e2e0();
};

void detail_FixedString_Append(void* apThis);

FixedVectorImpl2_14269e2e0::FixedVectorImpl2_14269e2e0()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	detail_FixedString_Append(this);
}
}   // namespace f4m_14269e2e0

// @f4 0x14269e330
// ??0?$FixedWString@$0BAA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_impl@bnet@@QEAA@PEBD@Z
namespace f4m_14269e340 {
// bnet wide string constructed from text: clears, then appends the text including its terminator.
unsigned __int64 impl_StringUtil_CodePointLength(const wchar_t* text); // string length

// Owns the text; its constructor leaves an empty string behind.
class WideStringBase_14269e340
{
public:
    struct Range
    {
        wchar_t* m_begin;
        wchar_t* m_end;
        wchar_t* m_capacity;
        Range() : m_begin(0), m_end(0), m_capacity(0) {}
        void clear() { m_end = m_begin; }
    };
    WideStringBase_14269e340() : m_length(0)
    {
        m_buffer[0] = 0;
        m_range.clear();
    }
    ~WideStringBase_14269e340();
    Range m_range;
    unsigned __int64 m_length;
    wchar_t m_buffer[16];
};

class WideString_14269e340 : public WideStringBase_14269e340
{
public:
    WideString_14269e340(const wchar_t* text);
    void impl_FixedWString_Set(const wchar_t* text, unsigned __int64 count); // append
};

WideString_14269e340::WideString_14269e340(const wchar_t* text)
{
    impl_FixedWString_Set(text, impl_StringUtil_CodePointLength(text) + 1);
}
}   // namespace f4m_14269e340

// @f4 0x14269e390
// ??0?$NetString@$0BAA@$00$00@bnet@@QEAA@PEBD@Z
namespace f4m_14269e3a0 {
// bnet wide string constructed from text: clears, then appends the text including its terminator.
unsigned __int64 impl_StringUtil_CodePointLength(const wchar_t* text); // string length

// Owns the text; its constructor leaves an empty string behind.
class WideStringBase_14269e3a0
{
public:
    struct Range
    {
        wchar_t* m_begin;
        wchar_t* m_end;
        wchar_t* m_capacity;
        Range() : m_begin(0), m_end(0), m_capacity(0) {}
        void clear() { m_end = m_begin; }
    };
    WideStringBase_14269e3a0() : m_length(0)
    {
        m_buffer[0] = 0;
        m_range.clear();
    }
    ~WideStringBase_14269e3a0();
    Range m_range;
    unsigned __int64 m_length;
    wchar_t m_buffer[16];
};

class WideString_14269e3a0 : public WideStringBase_14269e3a0
{
public:
    WideString_14269e3a0(const wchar_t* text);
    void impl_FixedWString_Set(const wchar_t* text, unsigned __int64 count); // append
};

WideString_14269e3a0::WideString_14269e3a0(const wchar_t* text)
{
    impl_FixedWString_Set(text, impl_StringUtil_CodePointLength(text) + 1);
}
}   // namespace f4m_14269e3a0

// @f4 0x14269e3f0
// ??0?$Parallel@UNonThreadSafe@ta@bnet@@UErrorPropagation@23@@bnet@@QEAA@XZ
namespace f4m_14269e400 {
extern "C" void bnet_Composite_ctor(void* self);

// The primary and secondary virtual tables of the parallel job collection.  src: RTTI (class key)
extern "C" uint8_t DAT_14306bdd8[];
extern "C" uint8_t DAT_14306be28[];

// The parallel job collection: its own state first, the second base's vtable at 0x18.  src: RTTI (class key)
struct ParallelJobCollection {
    void* vtable;         // 0x00
    char pad08[0x10];
    void* secondaryVtable;  // 0x18
};

// Initializes the base class and installs both virtual tables.  src: reasoned name
ParallelJobCollection* ParallelJobCollection_Init(ParallelJobCollection* self)
{
    bnet_Composite_ctor(self);
    self->vtable = DAT_14306bdd8;
    self->secondaryVtable = DAT_14306be28;
    return self;
}
}   // namespace f4m_14269e400

// @f4 0x14269e420
// ??0BaseFileDownloader@bnet@@QEAA@PEBDPEAE_K2AEBV?$Callback@V?$UniquePtr@VFileChunk@bnet@@@bnet@@VHttpResponseInfo@2@@1@AEBVOnOperationCompleted@1@@Z
namespace f4m_14269e430 {
// bnet::BaseFileDownloader constructor (named by its RTTI vtables; no PDB entry). Job, collection,
// observable and completion shapes follow the matched bnet flow constructors (submitted 0x14265b980, 0x14264e5f0) and
// the SharedMutex of tried 0x14261b160; field roles past the IDownloader base are read from the listing.
extern void *(*impl_Memory_s_allocator)(size_t);
extern void (*DAT_1465a34c0)(void *);
extern size_t impl_StringUtil_CodePointLength(const char *);
extern void impl_Mutex_ctor(void *);

// The heap part of the fixed string owns the buffer; the string adds the inline storage after it.
struct WStringStorage {
  wchar_t *first, *last, *limit;
  size_t length;
  WStringStorage() : first(0), last(0), limit(0), length(0) {}
  ~WStringStorage() {
    if (first)
      DAT_1465a34c0(first);
  }
};
struct FixedWString_14269ea90 {
  WStringStorage storage;
  wchar_t buffer[256];
  FixedWString_14269ea90(const char *text) {
    buffer[0] = 0;
    storage.last = storage.first;
    AssignChar_14269ea90(text, impl_StringUtil_CodePointLength(text) + 1);
  }
  void AssignChar_14269ea90(const char *text, size_t count);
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
template <class Threading, class Errors> class Parallel : public Composite_FUN_1425fbc10 {
public:
  virtual ~Parallel() {}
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
template <class T> class Atomic {
public:
  Atomic() { _InterlockedExchange(&value, 0); }
  void Store(T v) { _InterlockedExchange(&value, v); }
  T value;
};
class RefCount {
public:
  RefCount() { refs.Store(1); }
  virtual ~RefCount() {}
  Atomic<long> refs;
};
class SharedMutex : public RefCount {
public:
  SharedMutex() { impl_Mutex_ctor(lockState); }
  virtual ~SharedMutex() {}
  char lockState[0x28];
  static void *operator new(size_t, void *storage) { return storage; }
};
} // namespace _impl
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
class IDownloader {
public:
  virtual ~IDownloader() {}
};
struct DownloadOptions {
  void *value;
};

class BaseFileDownloader : public Parallel<ta::NonThreadSafe, ta::ErrorPropagation>,
                           public _impl::Observable<_impl::AsyncOperation, BNetError>,
                           public IDownloader {
public:
  BaseFileDownloader(const char *url, void *storage, void *context, unsigned __int64 size,
                     const Completion &completion, const DownloadOptions &options);
  virtual ~BaseFileDownloader();
  void *m_request;
  _impl::SharedMutex *m_mutex;
  _impl::Atomic<long> m_state;
  FixedWString_14269ea90 m_url;
  void *m_storage;
  void *m_context;
  unsigned __int64 m_size;
  unsigned __int64 m_remaining;
  ResultHolder m_output;
  DownloadOptions m_options;
};

// src: RTTI bnet::BaseFileDownloader
BaseFileDownloader::BaseFileDownloader(const char *url, void *storage, void *context, unsigned __int64 size,
                                       const Completion &completion, const DownloadOptions &options)
    : m_request(0), m_mutex(new (impl_Memory_s_allocator(sizeof(_impl::SharedMutex))) _impl::SharedMutex), m_url(url),
      m_storage(storage), m_context(context), m_size(size), m_remaining(size), m_output(completion),
      m_options(options) {
  m_output->observer = GetObserver();
}
} // namespace bnet
}   // namespace f4m_14269e430

// @f4 0x14269e5c0
// ??1?$NetString@$0BAA@$00$00@bnet@@QEAA@XZ
namespace f4m_14269e5d0 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void bnet_NetString_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_14269e5d0

// @f4 0x14269e5f0
// ??1?$Parallel@UNonThreadSafe@ta@bnet@@UErrorPropagation@23@@bnet@@UEAA@XZ
namespace f4m_14269e600 {
namespace bnet {

class Job {
};

template <typename T>
class UniquePtr {
};

template <typename T>
class IProducerConsumerQueue {
public:
    virtual ~IProducerConsumerQueue() {}
};

} // namespace bnet

struct Base_14269e600 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    ~Base_14269e600();
};

extern void detail_Composite_dtor(Base_14269e600* self);
inline Base_14269e600::~Base_14269e600()
{
    detail_Composite_dtor(this);
}

struct QueueElem_FUN_1425fc150 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    ~QueueElem_FUN_1425fc150();
};

class Queue_14269e600 : public bnet::IProducerConsumerQueue<bnet::UniquePtr<bnet::Job> > {
public:
    uint64_t unk08;
    QueueElem_FUN_1425fc150 elems[2];
};

// Destroys the job queue member and delegates to base class destructor detail_Composite_dtor.
class bnet_Parallel_dtor : public Base_14269e600 {
public:
    Queue_14269e600 queue;
    ~bnet_Parallel_dtor();
};

bnet_Parallel_dtor::~bnet_Parallel_dtor()
{
}
}   // namespace f4m_14269e600

// @f4 0x14269e650
// ??1BaseFileDownloader@bnet@@UEAA@XZ
namespace f4m_14269e660 {
// bnet::BaseFileDownloader destructor (named by its RTTI vtables; no PDB entry). Layouts follow the matched
// bnet::ChunkedUploadFlow destructor (submitted/0x142616c70) and the matched bnet::BaseFileDownloader constructor
// (submitted/0x14269e430); only the members this destructor touches are named.
extern void (*DAT_1465a34c0)(void *);
namespace bnet {
class Job {
public:
  virtual ~Job();
  long long jobId;
  void *parent;
};
class IJobCollection {
public:
  virtual ~IJobCollection();
};
namespace _detail {
class Composite : public Job, public IJobCollection {
public:
  char compositeState[0xe0 - 0x20];
  virtual ~Composite();
};
} // namespace _detail
template <class T> class UniquePtr {
public:
  T *ptr;
  void (*release)(T *);
  ~UniquePtr() {
    if (release)
      release(ptr);
    ptr = 0;
  }
};
template <class T> class IProducerConsumerQueue {
public:
  virtual ~IProducerConsumerQueue() {}
};
// Queue element with an out-of-line destructor at 0x1425fc150 (destroyed through the eh vector destructor iterator).
class QueueBuffer_FUN_1425fc150 {
  char elements[0x18];

public:
  ~QueueBuffer_FUN_1425fc150();
};
class JobQueue : public IProducerConsumerQueue<UniquePtr<Job> > {
  size_t cursor;
  QueueBuffer_FUN_1425fc150 buffers[2];
};
enum BNetError { success };
namespace _impl {
class AsyncOperation {
public:
  virtual ~AsyncOperation() {}
  char operationState[0x18];
  long long operationId;
};
template <class T, class E> class Observable : public T {
public:
  void notify() { impl_Observable_Destroy(); }
  void impl_Observable_Destroy();
  virtual ~Observable() { notify(); }
};
} // namespace _impl
class IDownloader {
public:
  virtual ~IDownloader() {}
};
struct OwnerLock {
  virtual ~OwnerLock();
  long refs;
  char lockState[4];
  char mutex[8];
};
extern void impl_Mutex_lock(void *);
extern void impl_Mutex_unlock(void *);
// The wide fixed string's heap part; the inline buffer follows it.
struct WStringStorage {
  wchar_t *first, *last, *limit;
  ~WStringStorage() {
    if (first) {
      DAT_1465a34c0(first);
      first = 0;
      last = 0;
      limit = 0;
    }
  }
};
struct FixedWString {
  WStringStorage storage;
  size_t length;
  wchar_t buffer[256];
};
class QueuedComposite : public _detail::Composite {
  JobQueue queue;
};
class BaseFileDownloader : public QueuedComposite,
                           public _impl::Observable<_impl::AsyncOperation, BNetError>,
                           public IDownloader {
public:
  virtual ~BaseFileDownloader();
  void **m_request;             // +0x150
  OwnerLock *m_mutex;           // +0x158
  long m_state;                 // +0x160
  FixedWString m_url;           // +0x168
  void *m_storage;              // +0x388
  void *m_context;              // +0x390
  unsigned __int64 m_size;      // +0x398
  unsigned __int64 m_remaining; // +0x3a0
  UniquePtr<void> m_output;     // +0x3a8
  void *m_options;              // +0x3b8
};
// src: RTTI bnet::BaseFileDownloader
BaseFileDownloader::~BaseFileDownloader() {
  OwnerLock *lock = m_mutex;
  if (lock)
    impl_Mutex_lock(lock->mutex);
  if (m_request)
    *m_request = 0;
  if (lock)
    impl_Mutex_unlock(lock->mutex);
  lock = m_mutex;
  if (_InterlockedDecrement(&lock->refs) <= 0 && lock) {
    lock->~OwnerLock();
    DAT_1465a34c0(lock);
  }
}
} // namespace bnet
}   // namespace f4m_14269e660

// @f4 0x14269e7c0
// ??4?$FixedWString@$0BAA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_impl@bnet@@QEAAAEAV012@PEBD@Z
namespace f4m_14269e7d0 {
__int64 impl_StringUtil_CodePointLength(const void* apString);
void impl_FixedWString_Set(void* apThis, const void* apString, __int64 aiLength);

void* impl_FixedWString_op_assign(void* apThis, const void* apString)
{
	impl_FixedWString_Set(apThis, apString, impl_StringUtil_CodePointLength(apString) + 1);
	return apThis;
}
}   // namespace f4m_14269e7d0

// @f4 0x14269e810
// ??_G?$Parallel@UNonThreadSafe@ta@bnet@@UErrorPropagation@23@@bnet@@UEAAPEAXI@Z
namespace f4m_14269e820 {
namespace bnet {
class Job;
template<class T> class UniquePtr;
template<class T> class IProducerConsumerQueue {
public:
    virtual ~IProducerConsumerQueue() {}
};
}
namespace ProducerConsumerQueue_QueueInternal_dtor {
struct QueueBuffer { char storage[24]; ~QueueBuffer(); };
}
struct JobQueue : bnet::IProducerConsumerQueue<bnet::UniquePtr<bnet::Job> > {
    uintptr_t activeBuffer;
    ProducerConsumerQueue_QueueInternal_dtor::QueueBuffer buffers[2];
};
namespace detail_Composite_dtor {
class WorkerBase {
    char threadState[0xe0];
public:
    ~WorkerBase();
};
}
void FreeDefaultAlignedAllocation(void*);
// the worker with nothing of its own to destroy
struct WorkerThread : detail_Composite_dtor::WorkerBase {
    ~WorkerThread() {}
};

struct JobWorker : WorkerThread {
    JobQueue queue;
    JobWorker* FUN_14269e810(unsigned flags);
};
JobWorker* JobWorker::FUN_14269e810(unsigned flags) {
    this->~JobWorker();
    if (flags & 1)
        FreeDefaultAlignedAllocation(this);
    return this;
}
}   // namespace f4m_14269e820

// @f4 0x14269e890
// ??_GBaseFileDownloader@bnet@@UEAAPEAXI@Z
namespace f4m_14269e8a0 {
void bnet_BaseFileDownloader_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_14269e890(void* apArg1, int apArg2)
{
    bnet_BaseFileDownloader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14269e8a0

// @f4 0x14269e8c0
// ?GetNextChunk@BaseFileDownloader@bnet@@UEAA?AW4BNetError@2@PEAE_K@Z
namespace f4m_14269e8d0 {
extern "C" void impl_Mutex_lock(void* self);
extern "C" void impl_Mutex_unlock(void* self);

extern "C" uint64_t bnet_BaseFileDownloader_GetNextChunk(void* self, void* a, void* b)
{
    void* rbx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x10);
    void* rsi = b;
    void* rbp = a;

    if (rbx != nullptr) {
        impl_Mutex_lock(reinterpret_cast<uint8_t*>(rbx) + 0x10);
    }

    void* unk08 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x8);
    if (unk08 != nullptr) {
        *reinterpret_cast<void**>(unk08) = nullptr;
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x8) = nullptr;
    }

    if (rbx != nullptr) {
        impl_Mutex_unlock(reinterpret_cast<uint8_t*>(rbx) + 0x10);
    }

    uint8_t* base = reinterpret_cast<uint8_t*>(self) - 0x148;
    void** vtbl = *reinterpret_cast<void***>(base);
    int eax = reinterpret_cast<int(*)(uint8_t*)>(vtbl[0x0a])(base);

    if (eax != 0) {
        void** vtbl2 = *reinterpret_cast<void***>(base);
        uint64_t constant = 0x17000000000002ULL;
        reinterpret_cast<void(*)(uint8_t*, uint64_t)>(vtbl2[4])(base, constant);
        return constant;
    }

    void** vtbl3 = *reinterpret_cast<void***>(base);
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x240) = rbp;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x248) = rsi;
    return reinterpret_cast<uint64_t(*)(uint8_t*)>(vtbl3[9])(base);
}
}   // namespace f4m_14269e8d0

// @f4 0x14269e970
// ?GetProgress@BaseFileDownloader@bnet@@UEBAMXZ
namespace f4m_14269e980 {
// bnet::FileDownloader, virtual function slot 1: fraction of the download still outstanding.
// src: RTTI
float bnet_BaseFileDownloader_GetProgress(void* object)
{
    uint64_t* fields = (uint64_t*)object;
    uint64_t received = fields[0x280 / 8];   // bytes received

    if (received == ~0ull && fields[0x278 / 8] != 0)
        return 0.0f;

    uint64_t totalBytes = fields[0x278 / 8];
    if (totalBytes == 0)
        return 1.0f;

    float totalRate = (float)totalBytes;
    float receivedRate = (float)received;
    return 1.0f - totalRate / receivedRate;
}
}   // namespace f4m_14269e980

// @f4 0x14269e9e0
// ?IsOverflowEnabled@?$FixedString@_W$0BAA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_detail@_impl@bnet@@CA_NXZ
namespace f4m_14269e9f0 {
// Always true (a trivial override).
bool detail_FixedString_IsOverflowEnabled()
{
    return true;
}
}   // namespace f4m_14269e9f0

// @f4 0x14269e9f0
// ?OnChunkDestruction@BaseFileDownloader@bnet@@UEAAXPEBVFileChunk@2@@Z
namespace f4m_14269ea00 {
class Owner_14269ea00 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual int Busy();  // slot 10
};
struct Part_14269ea00 {
    char pad00[8];
    void* current;  // 08
};
void bnet_Job_Abort(Owner_14269ea00* owner);

// When item is the current one: clears it and, unless the owner (0x148 before this part) is busy, runs bnet_Job_Abort.
void bnet_BaseFileDownloader_OnChunkDestruction(Part_14269ea00* part, void* item)
{
    if (item == part->current) {
        part->current = 0;
        Owner_14269ea00* owner = reinterpret_cast<Owner_14269ea00*>(reinterpret_cast<char*>(part) - 0x148);
        if (!owner->Busy()) {
            bnet_Job_Abort(owner);
        }
    }
}
}   // namespace f4m_14269ea00

// @f4 0x14269ea40
// ?Set@?$FixedWString@$0BAA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_impl@bnet@@QEAAXPEBD@Z
namespace f4m_14269ea50 {
uint64_t impl_StringUtil_CodePointLength(void* source);
uint64_t impl_FixedWString_Set(void* object, void* source, uint64_t count);

uint64_t impl_FixedWString_Set_2(void* object, void* source)
{
    uint64_t count = impl_StringUtil_CodePointLength(source);
    return impl_FixedWString_Set(object, source, count + 1);
}
}   // namespace f4m_14269ea50

// @f4 0x14269ec20
// ?UnsetFromChunk@BaseFileDownloader@bnet@@IEAAXXZ
namespace f4m_14269ec30 {
struct Lock_14269ec30 {
    char pad00[0x10];
    char mutex[8];  // 10
};
struct Object_14269ec30 {
    char pad00[0x150];
    void** target;          // 150
    Lock_14269ec30* lock;   // 158
};
void impl_Mutex_lock(void* mutex);
void impl_Mutex_unlock(void* mutex);

// Clears the target pointer under the object's lock (when it has one).
void bnet_BaseFileDownloader_UnsetFromChunk(Object_14269ec30* object)
{
    Lock_14269ec30* lock = object->lock;
    if (lock) {
        impl_Mutex_lock(lock->mutex);
    }
    if (object->target) {
        *object->target = 0;
    }
    if (lock) {
        impl_Mutex_unlock(lock->mutex);
    }
}
}   // namespace f4m_14269ec30

// @f4 0x14269ec90
// ?resize@?$FixedString@_W$0BAA@$00$00V?$StdAllocator@_W@_impl@bnet@@@_detail@_impl@bnet@@QEAAX_K@Z
namespace f4m_14269eca0 {
// A wide string kept in a fixed inline buffer until it outgrows it, then in a heap vector.  src: reasoned name
class DynFixedWString_14269eca0 {
public:
    enum { kInlineCapacity = 256 };

    void Resize(size_t length);

    std::vector<wchar_t> heap;
    size_t currentLength;
    wchar_t inlineBuffer[kInlineCapacity];
};

// Resizes the heap buffer (std::vector<wchar_t>::resize).
void std_vector_resize(std::vector<wchar_t>* buffer, size_t count);

// Sets the length, moving the text to the heap once it no longer fits inline.  src: reasoned name
void DynFixedWString_14269eca0::Resize(size_t length)
{
    if (heap.capacity() > 0) {
        std_vector_resize(&heap, length + 1);
    } else if (length > kInlineCapacity - 1) {
        std_vector_resize(&heap, length + 1);
        memcpy(&heap[0], inlineBuffer, currentLength + 1);
    } else if (length > currentLength) {
        memset(&inlineBuffer[currentLength], 0, length - currentLength + 1);
    } else {
        inlineBuffer[length] = 0;
    }
    currentLength = length;
}
}   // namespace f4m_14269eca0
