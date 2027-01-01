#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include "BSFixedString.h"
#include <string.h>
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"

// @f4 0x141b88670
// BSResource::ICacheDriveOp::~ICacheDriveOp   bsresourcecachedrive.cpp:37
namespace f4m_141b88680 {
// The destructor of BSResource::ICacheDriveOp: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

namespace BSResource {
// src: RTTI
class ICacheDriveOp {
public:
    virtual ~ICacheDriveOp();
};
}

BSResource::ICacheDriveOp::~ICacheDriveOp()
{
}
}   // namespace f4m_141b88680

// @f4 0x141b88690
// BSResource::QCacheEventSource   bsresourcecachedrive.cpp:33
namespace f4m_141b886a0 {
extern char BSResource_CacheEventSource;

class BGSProcedureRangeExecState
{
public:
    const void* BSResource_QCacheEventSource() const;
};

const void* BGSProcedureRangeExecState::BSResource_QCacheEventSource() const
{
    return &BSResource_CacheEventSource;
}
}   // namespace f4m_141b886a0

// @f4 0x141b886a0
// BSResource::CacheDrive::Message   bsresourcecachedrive.cpp:973
namespace f4m_141b886b0 {
// Does nothing (an empty override or callback).
void BSResource_CacheDrive_Message()
{
}
}   // namespace f4m_141b886b0

// @f4 0x141b886b0
// BSResource::CacheDrive::VMessage   bsresourcecachedrive.cpp:986
namespace f4m_141b886c0 {
void BSResource_CacheDrive_VMessage(const char* apFormat, ...)
{
}
}   // namespace f4m_141b886c0

// @f4 0x141b886d0
// BSResource::CacheDrive::CacheDrive   bsresourcecachedrive.cpp:662
namespace f4m_141b886e0 {
bool BSResource_CacheDrive_SetupDrive(uint8_t driveIndex);

namespace BSResource
{
// src: RTTI
class CacheDrive
{
public:
    explicit CacheDrive(uint8_t driveIndex);
    virtual ~CacheDrive();

private:
    class Impl; // src: RTTI

    struct ImplHandle // src: reasoned name, handle for the cache implementation
    {
        Impl* impl;

        ImplHandle() : impl(nullptr) {}
    };

    bool mounted; // src: reasoned name, initially clear location state
    ImplHandle impl;
    uint32_t blockSize; // src: reasoned name, default cache block size
    uint64_t cacheSize; // src: reasoned name, initially empty cache
    uint32_t entryCount; // src: reasoned name, initially empty cache
    bool active; // src: reasoned name, initially clear cache state
    bool available; // src: reasoned name, state queried for the drive
};

// src: RTTI class name and constructor initialization
CacheDrive::CacheDrive(uint8_t driveIndex)
    : mounted(false), blockSize(64 * 1024), cacheSize(0), entryCount(0), active(false),
      available(BSResource_CacheDrive_SetupDrive(driveIndex))
{
}
}
}   // namespace f4m_141b886e0

// @f4 0x141b88720
// BSResource::CacheDrive::CacheDrive   bsresourcecachedrive.cpp:672
namespace f4m_141b88730 {
bool BSResource_CacheDrive_SetupDrive(bool enable);

namespace BSResource
{
    class Location
    {
    public:
        Location() : unk08(false) {}

        virtual void* DeleteThis(uint32_t flags);

        bool unk08;  // 08
    };

    class CacheDrive : public Location
    {
    public:
        CacheDrive(uint32_t maxSize, bool readOnly, bool enable);

        virtual void* DeleteThis(uint32_t flags);

        struct Pointer
        {
            Pointer() : object(0) {}

            void* object;
        };

        Pointer unk10;    // 10
        uint32_t unk18;   // 18

        void* unk20;      // 20
        uint32_t unk28;   // 28

        bool unk2C;       // 2C
        bool unk2D;       // 2D
    };

    CacheDrive::CacheDrive(uint32_t maxSize, bool readOnly, bool enable)  // src: RTTI
        : unk18(maxSize), unk20(0), unk28(0), unk2C(readOnly), unk2D(BSResource_CacheDrive_SetupDrive(enable))
    {
    }
}
}   // namespace f4m_141b88730

// @f4 0x141b88770
// BSResource::CacheDrive::~CacheDrive   bsresourcecachedrive.cpp:675
namespace f4m_141b88780 {
extern "C" void* DAT_142e13d48;
extern "C" void* DAT_142c5bb68;
extern "C" void* DAT_142c5bb78;

struct RefCounted_141b88780 {
    void* vtable;
    uint8_t unk08[0x48];
    volatile long refCount;
};

struct Cls_141b88780 {
    void* vtable;
    uint8_t unk08;
    uint8_t unk09[7];
    RefCounted_141b88780* unk10;
};

extern "C" void BSResource_CacheDrive_dtor(Cls_141b88780* self)
{
    self->vtable = &DAT_142e13d48;
    RefCounted_141b88780* p = self->unk10;
    if (p != nullptr) {
        if (_InterlockedDecrement(&p->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(p);
            reinterpret_cast<void(__fastcall*)(void*, int)>(vt[0])(p, 1);
        }
    }
    bool flag = self->unk08 != 0;
    self->vtable = &DAT_142c5bb68;
    if (flag) {
        reinterpret_cast<void(__fastcall*)(void*)>(DAT_142c5bb78)(self);
    }
}
}   // namespace f4m_141b88780

// @f4 0x141b888d0
// BSResource::CacheDrive::Pause   bsresourcecachedrive.cpp:704
namespace f4m_141b888e0 {
// src: PC_PDB_2019 0x141b888e0
namespace BSResource {
class CacheDrive {
    struct Impl {
        virtual ~Impl();
        char cacheState[0x48];
        volatile long refCount;
        char workerState[0x1c];
        volatile unsigned status;
        void Pause(bool blocking);
        void Release() { if (!_InterlockedDecrement(&refCount)) delete this; }
    };
    char locationBase[16];
    Impl* spImpl;
public:
    void Pause(bool blocking);
};
void CacheDrive::Pause(bool blocking) {
    if (spImpl) {
        if (spImpl->status == 4) {
            Impl* old = spImpl;
            if (old) {
                spImpl = 0;
                old->Release();
            }
        } else
            spImpl->Pause(blocking);
    }
}
}
}   // namespace f4m_141b888e0

// @f4 0x141b88920
// BSResource::CacheDrive::Resume   bsresourcecachedrive.cpp:720
namespace f4m_141b88930 {
class Job {
public:
    virtual ~Job();

    void CacheDrive_Impl_Resume();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    long refCount;
    uint32_t unk54;
    void* unk58;
    void* unk60;
    void* unk68;
    volatile uint32_t state;  // updated atomically by the job threads
};

// Counted pointer to a job.
struct JobPointer {
    void Clear()
    {
        Job* old = object;
        if (old) {
            object = 0;
            if (_InterlockedDecrement(&old->refCount) == 0)
                delete old;
        }
    }

    Job* object;
};

struct JobHandle {
    void* unk00;
    void* unk08;
    JobPointer job;

    void BSResource_CacheDrive_Resume();
};

// Drops the job once it has finished (state 4); otherwise signals it.
void JobHandle::BSResource_CacheDrive_Resume()
{
    if (job.object) {
        if (job.object->state == 4)
            job.Clear();
        else
            job.object->CacheDrive_Impl_Resume();
    }
}
}   // namespace f4m_141b88930

// @f4 0x141b88970
// BSResource::CacheDrive::Exit   bsresourcecachedrive.cpp:736
namespace f4m_141b88980 {
typedef void* HANDLE;
typedef unsigned long DWORD;
extern "C" __declspec(dllimport) DWORD __stdcall WaitForSingleObject(HANDLE, DWORD);
// Object whose flag is raised when the thread is asked to quit.  src: reasoned name
struct Waiter {
    char    pad00[0x38];
    uint8_t flag;       // +0x38
};
struct Thread;
// Virtual table of the thread object (first slot releases it).  src: reasoned name
struct ThreadVtbl {
    void (*destroy)(Thread*, int);
};
// Worker thread.  src: reasoned name
struct Thread {
    ThreadVtbl*      vtbl;        // +0x00
    char             pad08[0x48];
    volatile long    refcount;    // +0x50
    char             pad54[0x0c];
    HANDLE           waitHandle;  // +0x60
    Waiter*          waiter;      // +0x68
    volatile uint32_t state;      // +0x70
};
// Owner of a thread reference.  src: reasoned name
struct Holder {
    char    pad00[0x10];
    Thread* thread;     // +0x10
};
void CacheDrive_Impl_Resume(Thread*);
void BSThread_Close(Thread*);
// Drops one reference to the thread and clears the owner slot.
static __forceinline void ReleaseThread(Thread* t, Holder* h)
{
    if (!t)
        return;
    h->thread = NULL;
    if (_InterlockedDecrement(&t->refcount) == 0)
        return t->vtbl->destroy(t, 1);
    return;
}
// Releases the thread held by the owner, shutting it down when it is
// still running.  src: reasoned name
void BSResource_CacheDrive_Exit(Holder* self)
{
    if (!self->thread)
        return;
    if (self->thread->state == 4) {
        ReleaseThread(self->thread, self);
        return;
    }
    // Live thread: signal it, wait for it and shut it down.
    Thread* t = self->thread;
    CacheDrive_Impl_Resume(t);
    if (t->waiter)
        t->waiter->flag = 1;
    WaitForSingleObject(t->waitHandle, 0xffffffff);
    return BSThread_Close(t);
}
}   // namespace f4m_141b88980

// @f4 0x141b88aa0
// BSResource::CacheDrive::Op::Op   bsresourcecachedrive.cpp:1160
namespace f4m_141b88ab0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    void* m20; // +0x20
    void* m28; // +0x28
    void* m30; // +0x30
    void* m38; // +0x38
    unsigned int m40; // +0x40
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void* vf3(void*, void*, void*, unsigned char, __int64);
    virtual int vf4(void*, void*, void*, unsigned char, __int64);
};

extern unsigned char DAT_142d39f98[];
void* BSFixedString_ctor(void*, void*, void*);
void* BSFixedString_QString(void*);

void* CacheDrive_Op_ctor(Object* apArg1, void* apArg2, Object2* apArg3)
{
    void* tmp;
    apArg1->m8 = 0;
    (&apArg1->m0)[0] = DAT_142d39f98;
    apArg1->m10 = 0;
    BSFixedString_ctor(&apArg1->m18, apArg2, apArg3);
    apArg1->m20 = 0;
    (&apArg1->m28)[0] = 0;
    apArg1->m30 = apArg3;
    apArg1->m38 = 0;
    apArg1->m40 = 0xffffffff;
    void* result2 = BSFixedString_QString(apArg2);
    tmp = 0;
    if (result2 != 0)
    {
        int result3 = apArg3->vf4(result2, &apArg1->m20, &tmp, 0, 0);
        if (result3 == 0)
        {
            return apArg1;
        }
    }
    void* result4 = BSFixedString_QString(apArg2);
    tmp = 0;
    if (result4 != 0)
    {
        apArg3->vf3(result4, &apArg1->m28, &tmp, 0, 0);
    }
    return apArg1;
}
}   // namespace f4m_141b88ab0

// @f4 0x141b88b80
// BSResource::CacheDrive::Task::Task   bsresourcecachedrive.cpp:1182
namespace f4m_141b88b90 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
void BSTArrayBase_ctor(BSTArrayBase*);

struct BSIntrusiveRefCounted {
    unsigned int uiRefCount;

    BSIntrusiveRefCounted() : uiRefCount(0) {}
};

template <class T, class RefCountPolicy = void>
class BSTSmartPointer {
public:
    T* m_ptr;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
struct BSTArray {
    Allocator allocator;
    BSTArrayBase base;

    BSTArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};

namespace BSResource {
    namespace CacheDrive {
        class Op;

        class Task : public BSIntrusiveRefCounted {
        public:
            virtual ~Task();
            Task(char const* apCleanFilesList);

            BSTArray<BSTSmartPointer<Op, void>, BSTArrayHeapAllocator> Ops;
            const char* pCleanFilesList;
            unsigned int uiMaximumPacketAlign;
            unsigned int uiMaximumBufferSize;
            bool bCancel;
            bool bInitialCachingCompleted;
        };

        // src: PC_PDB_2019 0x141b88b90
        Task::Task(char const* apCleanFilesList)
            : BSIntrusiveRefCounted()
            , Ops()
            , pCleanFilesList(apCleanFilesList)
            , uiMaximumPacketAlign(0)
            , uiMaximumBufferSize(0)
            , bCancel(false)
            , bInitialCachingCompleted(false)
        {
        }
    }
}
}   // namespace f4m_141b88b90

// @f4 0x141b88bf0
// BSResource::CacheDrive::Task::AccumulateTotals   bsresourcecachedrive.cpp:1440
namespace f4m_141b88c00 {
struct BSIntrusiveRefCounted {
    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    long DecRef() { return _InterlockedDecrement(&uiRefCount); }
    volatile long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* p) {
        if (p) {
            p->IncRef();
        }
    }
    template <class T>
    static void Release(T* p) {
        if (p) {
            if (p->DecRef() == 0) {
                delete p;
            }
        }
    }
};

template <class T, class R = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(0) {}
    BSTSmartPointer(const BSTSmartPointer& rhs) : ptr(rhs.ptr) { R::Acquire(ptr); }
    ~BSTSmartPointer() throw() { R::Release(ptr); }
    T* get() const { return ptr; }
    T* operator->() const { return ptr; }
    operator bool() const { return ptr != 0; }
    T* ptr;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef T* iterator;
    iterator begin() const { if (!size) return 0; return (T*)data; }
    iterator end() const { if (!size) return 0; return (T*)data + size; }
};

namespace BSResource {

enum ErrorCode {
    kNone = 0
};

struct Info {
    Info() : uiSize(0) {
        memset(&modifyTime, 0, sizeof(modifyTime) + sizeof(createTime));
    }
    uint64_t modifyTime;
    uint64_t createTime;
    uint64_t uiSize;
};

class StreamBase {
public:
    virtual ~StreamBase() throw();
    virtual ErrorCode DoOpen() throw();
    virtual void DoClose() throw();
    virtual uint64_t DoGetKey() const throw();
    virtual ErrorCode DoGetInfo(Info& arInfo) throw();
};

class AsyncStream : public StreamBase {};
class Stream : public StreamBase {};

namespace CacheDrive {

class Op : public BSIntrusiveRefCounted {
public:
    virtual ~Op() throw();
    uint64_t uiSize;
    uint64_t name;
    BSTSmartPointer<AsyncStream> spAsync;
    BSTSmartPointer<Stream> spStream;
};

class Task : public BSIntrusiveRefCounted {
public:
    virtual ~Task() throw();
    virtual void VSlot1() throw();
    virtual void VSlot2() throw();
    void AccumulateTotals(unsigned __int64& arRunningTotal) throw();
private:
    void SortOps() throw();
public:
    BSTArray<BSTSmartPointer<Op, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> Ops;
    const char* pCleanFilesList;
    unsigned int uiMaximumPacketAlign;
    unsigned int uiMaximumBufferSize;
    bool bCancel;
    bool bInitialCachingCompleted;
};

// src: PC_PDB_2019 0x141b88c00
void Task::AccumulateTotals(unsigned __int64& arRunningTotal) throw()
{
    SortOps();
    arRunningTotal = 0;
    Info sourceInfo;
    struct { BSTSmartPointer<Op>* p; } it = { Ops.begin() }, *pit = &it;
    BSTSmartPointer<Op>* itEnd = Ops.end();
    for (; pit->p != itEnd; ++pit->p) {
        BSTSmartPointer<Op> op(*pit->p);
        StreamBase* stream = op->spAsync.get();
        if (!stream) {
            stream = op->spStream.get();
        }
        if (stream && stream->DoGetInfo(sourceInfo) == kNone) {
            op->uiSize = sourceInfo.uiSize;
            arRunningTotal += sourceInfo.uiSize;
        }
    }
    VSlot2();
}

}
}
}   // namespace f4m_141b88c00

// @f4 0x141b88ce0
// BSResource::CacheDrive::Task::CleanFilesFromDrive   bsresourcecachedrive.cpp:1480
namespace f4m_141b88cf0 {
uint64_t BSResource_TraverseNameTextList(uint64_t, uint64_t);

void CacheDrive_Task_CleanFilesFromDrive(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    if (value1 == 0) {
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2 + 0x20);
    outputValue1 = value2;
    BSResource_TraverseNameTextList(value1, reinterpret_cast<uintptr_t>(&outputValue1));
    return;
}
}   // namespace f4m_141b88cf0

// @f4 0x141b890d0
// BSResource::CacheDrive::Task::ValidateSpace   bsresourcecachedrive.cpp:1586
namespace f4m_141b890e0 {
typedef unsigned __int64 ByteCount;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
  T *p;

public:
  T *operator->() const { return p; }
};
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
  T *at(uint32_t i) {
    if (!size)
      return 0;
    return static_cast<T *>(this->data) + i;
  }
  T *begin() { return at(0); }
  T *end() { return at(size); }
  void Remove(uint32_t aiIndex, uint32_t aiHowMany);
};
class BSFixedString {
  const char *data;

public:
  const char *QString() const;
};
namespace BSResource {
class Location {
public:
  virtual ~Location();
  virtual int DoMount();
  virtual void DoUnmount();
  virtual int DoCreateStream();
  virtual int DoCreateAsyncStream();
  virtual int DoTraversePrefix();
  virtual int DoGetInfo1();
  virtual int DoGetInfo2();
  virtual int DoDelete();
  virtual const char *DoGetName() const;
  virtual uint32_t DoQBufferHint() const;
  virtual uint32_t DoGetMinimumAsyncPacketSize() const;
  uint32_t QBufferHint() const { return DoQBufferHint(); }
  uint32_t GetMinimumAsyncPacketSize() const { return DoGetMinimumAsyncPacketSize(); }
};
class LooseFileLocation;
class CacheDrive {
public:
  static void VMessage(const char *apLogMessage, ...);
  class Op {
  public:
    void *vfptr;
    uint32_t refCount;
    ByteCount uiFileSize;
    BSFixedString Path;
    void *spAsyncSource;
    void *spSource;
    Location *pSourceLocation;
    LooseFileLocation *pDestLocation;
    uint32_t uiPriority;
  };
  class Task {
  public:
    struct ValidateContext {
      ByteCount uiFreeSpace[2];
      LooseFileLocation *pLocation[2];
      ByteCount uiUnknown20;
      ByteCount uiTotalSize;
      ByteCount uiUnknown30;
      uint32_t uiUnknown38;
      uint32_t uiNumDrives;
    };
    virtual ~Task();
    virtual void Run();
    virtual void Unk2();
    virtual void Unk3();
    virtual void Sort();
    uint32_t refCount;
    BSTArray<BSTSmartPointer<Op, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> Ops;
    const char *pCleanFilesList;
    uint32_t uiMaximumPacketAlign;
    uint32_t uiMaximumBufferSize;
    bool bCancel;
    bool bInitialCachingCompleted;
    bool ValidateSpace(ValidateContext &arCtx);
  };
};

} // namespace BSResource
using namespace BSResource;
typedef BSTSmartPointer<CacheDrive::Op, BSTSmartPointerIntrusiveRefCount> OpPtr;

// src: PC_PDB_2019 0x141b890e0
bool CacheDrive::Task::ValidateSpace(ValidateContext &arCtx) {
  OpPtr *it = Ops.begin();
  while (it != Ops.end()) {
    ByteCount uiSize = (*it)->uiFileSize;
    ByteCount uiBestFree = (ByteCount)-1;
    unsigned __int64 iBest = (unsigned __int64)-1;
    for (uint32_t i = 0; i < arCtx.uiNumDrives; ++i) {
      if (arCtx.uiFreeSpace[i] >= uiSize && arCtx.uiFreeSpace[i] < uiBestFree) {
        uiBestFree = arCtx.uiFreeSpace[i];
        iBest = i;
      }
    }
    if (iBest != (unsigned __int64)-1) {
      LooseFileLocation *pDest = arCtx.pLocation[iBest];
      arCtx.uiFreeSpace[iBest] -= uiSize;
      if (pDest) {
        VMessage(">>>>>>>- VALIDATE: ReadyToCache: '%s'\r\n", (*it)->Path.QString());
        Location *pSource = (*it)->pSourceLocation;
        if (pSource->GetMinimumAsyncPacketSize() > uiMaximumPacketAlign)
          uiMaximumPacketAlign = pSource->GetMinimumAsyncPacketSize();
        if (pSource->QBufferHint() > uiMaximumBufferSize)
          uiMaximumBufferSize = pSource->QBufferHint();
        (*it)->pDestLocation = pDest;
        ++it;
        continue;
      }
    }
    VMessage(">>>>>>>- VALIDATE: NoFreeSpace:  '%s'\r\n", (*it)->Path.QString());
    arCtx.uiTotalSize -= (*it)->uiFileSize;
    uint32_t uiIndex = (uint32_t)(it - static_cast<OpPtr *>(Ops.data));
    Ops.Remove(uiIndex, 1);
    it = Ops.at(uiIndex);
  }
  Sort();
  return Ops.size != 0;
}
}   // namespace f4m_141b890e0

// @f4 0x141b89a20
// BSResource::CacheDrive::Task::AddOp   bsresourcecachedrive.cpp:1187
namespace f4m_141b89a30 {
// A reference-counted pointer; the count lives at offset 8 of the object.
template <class T>
struct RefPointer
{
    RefPointer(const RefPointer& other) : object(other.object)
    {
        if (other.object)
            _InterlockedIncrement(&other.object->refCount);
    }

    T* operator->() const { return object; }

    T* object;
};

// The engine's dynamic array, built on the shared allocator and base types.
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void push_back(const T& item)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF)
            new (&static_cast<T*>(data)[index]) T(item);
    }
};

struct OpName;

struct QueuedOp
{
    void*         vtable;
    volatile long refCount; // 0x08
    uint64_t      unk10;
    OpName*       name;     // 0x18, passed by address to the string accessor
    uint64_t      unk20[4];
    uint32_t      order;    // 0x40
};

const char* BSFixedString_QString(OpName** name);
void        BSResource_CacheDrive_VMessage(const char* format, ...);

struct OpQueue
{
    void CacheDrive_Task_AddOp(RefPointer<QueuedOp>& op, uint32_t order);

    uint64_t                        unk00[2];
    BSTArray<RefPointer<QueuedOp> > ops; // 0x10
};

// Stamps the operation with its order, logs it and appends it to the queue.
void OpQueue::CacheDrive_Task_AddOp(RefPointer<QueuedOp>& op, uint32_t order)
{
    op->order = order;
    BSResource_CacheDrive_VMessage(">>>>>>>- AddOp: '%s'\r\n", BSFixedString_QString(&op->name));
    ops.push_back(op);
}
}   // namespace f4m_141b89a30

// @f4 0x141b89ac0
// BSResource::CacheDrive::Task::OnBeginInitial   bsresourcecachedrive.cpp:1792
namespace f4m_141b89ad0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct Thread_141b89ad0 {
    char unk00[0x39];
    volatile bool started;  // 39
};

// src: Windows import (Sleep); waits in 20 ms steps until the thread reports it started. Name unknown.
void CacheDrive_Task_OnBeginInitial(Thread_141b89ad0* thread)
{
    while (!thread->started) {
        Sleep(20);
    }
}
}   // namespace f4m_141b89ad0

// @f4 0x141b89af0
// BSResource::CacheDrive::Task::InitialCachingComplete   bsresourcecachedrive.cpp:1826
namespace f4m_141b89b00 {
class Object_141b89b00 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    char unk08[0x31];
    bool started;  // 39
};

// src: reasoned; runs vtable slot 7 once and marks the object started. Name unknown.
void CacheDrive_Task_InitialCachingComplete(Object_141b89b00* object)
{
    if (!object->started) {
        object->Slot07();
        object->started = true;
    }
}
}   // namespace f4m_141b89b00

// @f4 0x141b89b60
// BSResource::CacheDrive::Task::OnAccumulateTotalsComplete   bsresourcecachedrive.cpp:1802
namespace f4m_141b89b70 {
// Does nothing (an empty override or callback).
void CacheDrive_Task_OnAccumulateTotalsComplete()
{
}
}   // namespace f4m_141b89b70

// @f4 0x141b89b70
// BSResource::CacheDrive::Task::OnValidateFilesComplete   bsresourcecachedrive.cpp:1806
namespace f4m_141b89b80 {
// Does nothing (an empty override or callback).
void CacheDrive_Task_OnValidateFilesComplete()
{
}
}   // namespace f4m_141b89b80

// @f4 0x141b89b80
// BSResource::CacheDrive::Task::OnValidateSpaceComplete   bsresourcecachedrive.cpp:1810
namespace f4m_141b89b90 {
// Does nothing (an empty override or callback).
void CacheDrive_Task_OnValidateSpaceComplete()
{
}
}   // namespace f4m_141b89b90

// @f4 0x141b89b90
// BSResource::CacheDrive::Task::OnUpdateTotalProcessed   bsresourcecachedrive.cpp:1814
namespace f4m_141b89ba0 {
// Does nothing (an empty override or callback).
void CacheDrive_Task_OnUpdateTotalProcessed()
{
}
}   // namespace f4m_141b89ba0

// @f4 0x141b89ba0
// BSResource::CacheDrive::Task::OnBeginCaching   bsresourcecachedrive.cpp:1818
namespace f4m_141b89bb0 {
// Does nothing (an empty override or callback).
void CacheDrive_Task_OnBeginCaching()
{
}
}   // namespace f4m_141b89bb0

// @f4 0x141b89bb0
// BSResource::CacheDrive::Task::OnInitialCachingComplete   bsresourcecachedrive.cpp:1822
namespace f4m_141b89bc0 {
// Does nothing (an empty override or callback).
void CacheDrive_Task_OnInitialCachingComplete()
{
}
}   // namespace f4m_141b89bc0

// @f4 0x141b89bc0
// BSResource::CacheDrive::Task::OnValid   bsresourcecachedrive.cpp:1200
namespace f4m_141b89bd0 {
struct RefCounted;

// Entry of the candidate table: 0x20 bytes, laid out by value in the table.
struct Candidate
{
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    // Checks the entry against the caller's data; returns 0 when it matches and fills both outputs.
    virtual int32_t Unk018(void* data, RefCounted** first, RefCounted** second, bool flag, void* context);

    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

// Shared state the owning object keeps at 0x18 and hands to the archive helpers.
struct OwnerState
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

// The object the entry point works through, reached from its first argument.
struct Owner
{
    virtual void Unk000();
    virtual void Unk008(struct CandidateList* source);
    virtual void Unk010();
    virtual void Unk018(void* data, RefCounted** first, RefCounted** second, bool flag, void* context);

    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    OwnerState state;    // 18
    Candidate* found;    // 38
};

// First argument: holds the owner.
struct Holder
{
    Owner* owner;
};

// Second argument: the table of candidates to search.
struct CandidateList
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    Candidate* entries;  // 20
    uint32_t count;      // 28
};

// Argument block for the job submitted at the end.
struct JobArgs
{
    uint32_t unk00;
    uint32_t unk04;
    OwnerState* state;   // 08
    float unk10;
    void* unk18;
};

// Object whose word at 0x0C counts references in its upper 20 bits.
struct RefCounted
{
    virtual ~RefCounted();

    // Drops one reference and deletes the object when none are left.
    void DecRef()
    {
        long current = refCountAndFlags;
        long expected;
        long released;
        do {
            expected = current;
            released = expected - 0x1000;
            current = _InterlockedCompareExchange(&refCountAndFlags, released, expected);
        } while (current != expected);
        if ((released & 0xFFFFF000) == 0) {
            delete this;
        }
    }

    uint32_t unk08;
    volatile long refCountAndFlags;  // 0C
};

extern char DAT_142e13e28;
extern char DAT_142c4bb83;
extern char QEmptyString_2_destroy_empty;
extern char DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern char BSResource_CacheEventSource;
extern float DAT_142c4b7a8;

void* BSFixedString_QString(OwnerState* state);
void BSFixedString_ctor_2(void* storage, void* param);
void BSResource_RegisterStreamAt(void* data, Candidate* found);
void BSResource_CacheDrive_VMessage(void* manager, void* data);
void atexit_f(void* param);
void BSTEventSource_Notify(void* system, JobArgs* args);

// Checks one candidate against the owner's data; 2 when there is no data.
inline int32_t TestCandidate(Candidate* candidate, void* data, RefCounted** first)
{
    RefCounted* second = 0;
    if (!data)
        return 2;
    return candidate->Unk018(data, first, &second, false, 0);
}

// Tries each candidate in turn until one matches the owner's data, and remembers the match.
inline int32_t FindCandidate(Owner* owner, CandidateList* source, RefCounted** first)
{
    void* data = BSFixedString_QString(&owner->state);
    uint32_t remaining = source->count;
    Candidate* entry = source->entries;
    RefCounted* spare;
    int32_t result = 1;
    if (remaining != 0) {
        do {
            --remaining;
            if (result == 0)
                break;
            if (data != 0) {
                result = entry->Unk018(data, first, &spare, false, 0);
                if (result == 0)
                    owner->found = entry;
            } else {
                result = 2;
            }
            ++entry;
        } while (remaining != 0);
    }
    return result;
}

// Picks the candidate that matches the caller's data, then submits the follow-up job for it.
void CacheDrive_Task_OnValid(Holder* holder, CandidateList* source)
{
    Owner* owner = holder->owner;
    RefCounted* first = 0;
    int32_t result;

    if (owner->found != 0) {
        void* data = BSFixedString_QString(&owner->state);
        result = TestCandidate(holder->owner->found, data, &first);
    } else {
        result = FindCandidate(owner, source, &first);
    }

    if (result == 0) {
        BSResource_RegisterStreamAt(BSFixedString_QString(&holder->owner->state), holder->owner->found);
    }

    BSResource_CacheDrive_VMessage(&DAT_142e13e28, BSFixedString_QString(&holder->owner->state));
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_2(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(&QEmptyString_2_destroy_empty);
    }
    JobArgs args;
    args.unk00 = 1;
    args.unk10 = DAT_142c4b7a8;
    args.state = &holder->owner->state;
    args.unk18 = &DAT_1458d4170;
    BSTEventSource_Notify(&BSResource_CacheEventSource, &args);
    holder->owner->Unk008(source);
    if (first != 0)
        first->DecRef();
}
}   // namespace f4m_141b89bd0

// @f4 0x141b89dd0
// BSResource::CacheDrive::Task::CopyStreamASync   bsresourcecachedrive.cpp:1296
namespace f4m_141b89de0 {

// src: PC_PDB_2019 0x141b89de0 (BSResource::CacheDrive::Task::CopyStreamASync, BSResource/BSResourceCacheDrive.cpp)

extern char DAT_142e13e48[];   // read failed
extern char DAT_142e13e80[];   // wait failed
extern char DAT_142e13ec8[];   // write failed
extern char DAT_142e13ef8[];   // copy failed
extern char DAT_142e13f18[];   // truncate failed
extern char DAT_142e13f48[];   // copy done

// src: reasoned (BSResource::AsyncStream: refcount at 8, state flags at 0xc)
class AsyncStream_141b89de0 {
public:
    virtual ~AsyncStream_141b89de0();
    virtual int GetStatus();                                                     // +0x08
    virtual void NotifyUnlocked();                                               // +0x10
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual int DoStartRead(void* apBuffer, uint64_t auiSize, uint64_t auiOffset);        // +0x30
    virtual void v38();
    virtual int DoStartWrite(const void* apBuffer, uint64_t auiSize, uint64_t auiOffset); // +0x40
    virtual int DoTruncate(uint64_t auiSize);                                    // +0x48
    virtual void v50();
    virtual int DoWait(uint64_t& auiBytes, bool abBlock);                        // +0x58

    int StartRead(void* apBuffer, uint64_t auiSize, uint64_t auiOffset)
    {
        int eresult;
        if (uiFlags & 1)
            eresult = 8;
        else
            eresult = DoStartRead(apBuffer, auiSize, auiOffset);
        return eresult;
    }
    int StartWrite(const void* apBuffer, uint64_t auiSize, uint64_t auiOffset)
    {
        int eresult;
        if (uiFlags & 1)
            eresult = DoStartWrite(apBuffer, auiSize, auiOffset);
        else
            eresult = 8;
        return eresult;
    }
    void Lock()
    {
        for (;;) {
            const long old = uiFlags;
            if (_InterlockedCompareExchange(&uiFlags, old | 8, old) == old)
                break;
        }
    }
    void Unlock()
    {
        for (;;) {
            const long old = uiFlags;
            if (_InterlockedCompareExchange(&uiFlags, old & 0xfffffff1, old) == old)
                break;
        }
        NotifyUnlocked();
    }

    uint32_t uiRefCount;           // 0x08
    long uiFlags;                  // 0x0c
};

// src: reasoned (BSTSmartPointer<AsyncStream>)
struct AsyncStreamPtr_141b89de0 {
    AsyncStream_141b89de0* operator->() const { return pObject; }
    AsyncStream_141b89de0* pObject;
};

// src: reasoned (BSResource::AsyncFunctor: the source stream, the bytes left and the read offset)
struct AsyncFunctor_141b89de0 {
    int WaitRead(uint64_t& aruiBytes) const
    {
        const int eresult = spStream->DoWait(aruiBytes, true);
        if (eresult == 0)
            uiOffset += aruiBytes;
        else
            aruiBytes = 0;
        return eresult;
    }

    AsyncStreamPtr_141b89de0 spStream;
    uint64_t uiSize;               // 0x08
    mutable uint64_t uiOffset;     // 0x10
};

class CacheDrive_141b89de0;

// src: reasoned (BSResource::CacheDrive::Op)
class Op_141b89de0 {
public:
    virtual ~Op_141b89de0();
    virtual void v08();
    virtual void Begin(CacheDrive_141b89de0* apDrive);                           // +0x10
    virtual void Progress(CacheDrive_141b89de0* apDrive, uint64_t auiBytes);     // +0x18
    virtual void Finish(CacheDrive_141b89de0* apDrive);                          // +0x20

    uint64_t pad08;
    uint64_t pad10;
    BSFixedString kName;           // 0x18
};

struct OpPtr_141b89de0 {
    Op_141b89de0* operator->() const { return pObject; }
    Op_141b89de0* pObject;
};

const char* BSFixedString_QString(const BSFixedString* apString);   // BSFixedString::QString
void BSResource_CacheDrive_VMessage(const char* apFormat, ...);          // BSResource::CacheDrive::VMessage
void BSResource_CacheDrive_FlushCache(CacheDrive_141b89de0* apDrive);       // BSResource::CacheDrive::FlushCache

// src: reasoned (BSResource::CacheDrive::CacheContext)
struct CacheContext_141b89de0 {
    void CacheDrive_CacheContext_TestProgress();                                // TestProgress
    CacheDrive_141b89de0* pDrive;  // 0x00
    uint64_t pad08;
    char* pBuffer;                 // 0x10
    uint32_t uiBufferSize;         // 0x18
};

// src: reasoned (BSResource::CacheDrive::Task)
class Task_141b89de0 {
public:
    virtual ~Task_141b89de0();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void ReportProgress(uint64_t auiBytes);      // +0x28

    int CopyStreamASync(CacheContext_141b89de0& arCtx, const AsyncStreamPtr_141b89de0& arspDest,
                        const AsyncFunctor_141b89de0& arFunctor, const OpPtr_141b89de0& arspOp);

    uint8_t pad08[0x30];
    bool bCancel;                  // 0x38
    bool bNoProgress;              // 0x39
};

// src: PC_PDB_2019 0x141b89de0
int Task_141b89de0::CopyStreamASync(CacheContext_141b89de0& arCtx, const AsyncStreamPtr_141b89de0& arspDest,
                                    const AsyncFunctor_141b89de0& arFunctor, const OpPtr_141b89de0& arspOp)
{
    AsyncStream_141b89de0* psource = arFunctor.spStream.pObject;
    psource->Lock();
    int result = psource->GetStatus();
    if (result != 0)
        return result;

    char* pbuffers[2];
    uint64_t remaining = arFunctor.uiSize;
    uint64_t uiwritten = 0;
    uint64_t uibytesWritten = 0;
    uint32_t current = 0;
    bool bwriting = false;
    uint64_t uireadSize[2] = { 0, 0 };
    const uint64_t uihalfSize = arCtx.uiBufferSize >> 1;
    pbuffers[0] = arCtx.pBuffer;
    pbuffers[1] = arCtx.pBuffer + uihalfSize;

    arspOp->Begin(arCtx.pDrive);
    result = arFunctor.spStream->StartRead(pbuffers[0], uihalfSize, arFunctor.uiOffset);
    if (result == 0) {
        while (remaining) {
            if (result != 0 || bCancel)
                break;
            arCtx.CacheDrive_CacheContext_TestProgress();
            result = arFunctor.WaitRead(uireadSize[current]);
            remaining -= uireadSize[current];
            if (bwriting) {
                arCtx.CacheDrive_CacheContext_TestProgress();
                result = arspDest->DoWait(uiwritten, true);
                uibytesWritten += uireadSize[1 - current];
                if (!bNoProgress)
                    ReportProgress(uiwritten);
                arspOp->Progress(arCtx.pDrive, uiwritten);
            }
            if (result == 0) {
                if (remaining) {
                    result = arFunctor.spStream->StartRead(pbuffers[1 - current], uihalfSize, arFunctor.uiOffset);
                    if (result != 0)
                        BSResource_CacheDrive_VMessage(DAT_142e13e48, BSFixedString_QString(&arspOp->kName));
                }
                if (result == 0 && uireadSize[current] > 0) {
                    arCtx.CacheDrive_CacheContext_TestProgress();
                    result = arspDest->StartWrite(pbuffers[current], (uireadSize[current] + 0x1ff) & ~(uint64_t)0x1ff, uibytesWritten);
                    bwriting = true;
                    if (result == 0)
                        current = 1 - current;
                    else
                        BSResource_CacheDrive_VMessage(DAT_142e13ec8, BSFixedString_QString(&arspOp->kName));
                }
                if (result != 0) {
                    BSResource_CacheDrive_VMessage(DAT_142e13ef8, BSFixedString_QString(&arspOp->kName));
                    result = 3;
                }
            } else {
                if (remaining)
                    BSResource_CacheDrive_VMessage(DAT_142e13e80, BSFixedString_QString(&arspOp->kName));
                BSResource_CacheDrive_VMessage(DAT_142e13ef8, BSFixedString_QString(&arspOp->kName));
                result = 3;
            }
        }
        if (!bCancel) {
            arspDest->DoWait(uiwritten, true);
            if (uiwritten)
                arspOp->Progress(arCtx.pDrive, uiwritten);
            const uint64_t uiextra = uiwritten - uireadSize[1 - current];
            if (uiextra)
                result = arspDest->DoTruncate(uiextra);
            if (result != 0)
                BSResource_CacheDrive_VMessage(DAT_142e13f18, BSFixedString_QString(&arspOp->kName));
        }
        if (result == 0 && !bCancel) {
            BSResource_CacheDrive_VMessage(DAT_142e13f48, BSFixedString_QString(&arspOp->kName));
            BSResource_CacheDrive_FlushCache(arCtx.pDrive);
            arspOp->Finish(arCtx.pDrive);
        }
    }
    arspDest->Unlock();
    arFunctor.spStream->Unlock();
    return result;
}
}   // namespace f4m_141b89de0

// @f4 0x141b8a200
// BSResource::CacheDrive::Task::SortOps   bsresourcecachedrive.cpp:1645
namespace f4m_141b8a210 {
struct SubContainer_141b8a210 {
    uint64_t unk00;                      
    uint64_t unk08;                      
    uint32_t count;                      
};

struct ItemList_141b8a210 {
    uint64_t unk00;                      
    uint64_t unk08;                      
    SubContainer_141b8a210 items;        
};

uint32_t ArrayPartitionRecursive_f(SubContainer_141b8a210* items, bool* changed, uint32_t start, uint32_t count);
void ArrayQuickSortRecursive_f(SubContainer_141b8a210* items, bool* changed, uint32_t index, uint32_t count);

void CacheDrive_Task_SortOps(ItemList_141b8a210* list)
{
    uint32_t count = list->items.count;
    struct Flag_141b8a210 { bool v; };
    Flag_141b8a210 flag = Flag_141b8a210();
    bool& changed = flag.v;
    SubContainer_141b8a210* items = &list->items;
    if (count <= 1)
        return;
    uint32_t last = count - 1;
    if (last == 0)
        return;
    uint32_t index = ArrayPartitionRecursive_f(items, &changed, 0, last);
    if (index != 0)
        ArrayQuickSortRecursive_f(items, &changed, 0, index - 1);
    uint32_t itemCount = items->count;
    if (index >= itemCount - 1)
        return;
    ArrayQuickSortRecursive_f(items, &changed, index + 1, last);
}
}   // namespace f4m_141b8a210

// @f4 0x141b8a290
// BSResource::CacheDrive::Task::SetDestStreamSize   bsresourcecachedrive.cpp:1763
namespace f4m_141b8a2a0 {
struct Out_141b8a2a0 { uint64_t value; };

class Stream_141b8a2a0
{
public:
    virtual void v0();
    virtual int Open();                                                     // 0x08
    virtual void Close();                                                   // 0x10
    virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8();
    virtual int Prepare(const char* name, uint32_t flags, Out_141b8a2a0* out);  // 0x48
    virtual int Finish();                                                   // 0x50

    char pad08[4];
    volatile long state;        // 0x0c
};

struct Holder_141b8a2a0
{
    int CacheDrive_Task_SetDestStreamSize(const char* name);

    Stream_141b8a2a0* stream;   // 0x00
};

int Holder_141b8a2a0::CacheDrive_Task_SetDestStreamSize(const char* name)
{
    Out_141b8a2a0 out;
    out.value = 0;
    Stream_141b8a2a0* s = stream;
    long old, desired;
    do {
        old = s->state;
        desired = old | 8;
    } while (_InterlockedCompareExchange(&s->state, desired, old) != old);
    int result = s->Open();
    if (result == 0) {
    result = stream->Prepare(name, 0, &out);
    if (result == 0) {
        result = stream->Finish();
        if (result == 0)
            result = stream->Prepare(0, 0, &out);
    }
    if (result != 0) {
        s = stream;
        do {
            old = s->state;
            desired = old & 0xfffffff1;
        } while (_InterlockedCompareExchange(&s->state, desired, old) != old);
        s->Close();
    }
    }
    return result;
}
}   // namespace f4m_141b8a2a0

// @f4 0x141b8a350
// BSResource::CacheDrive::DoCreateStream   bsresourcecachedrive.cpp:827
namespace f4m_141b8a360 {
// src: reasoned name unknown; kept as the placeholder (BSResource::CacheDrive::DoCreateStream).
// Asks each cached location in turn to create the stream until one succeeds (0); 2 without a path, 1 with no
// locations.

class Stream141b8a360;
class LocationTraverser141b8a360;

class Location141b8a360
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual uint32_t DoCreateStream(const char* apPath, Stream141b8a360*& arspResult, Location141b8a360*& arpLocation,
                                    bool abWritable, LocationTraverser141b8a360* apTraverser);

    uint8_t unk08[0x20 - 0x08];
};

class CacheDrive141b8a360
{
public:
    virtual uint32_t BSResource_CacheDrive_DoCreateStream(const char* apPath, Stream141b8a360*& arspResult, Location141b8a360*& arpLocation,
                                   bool abWritable, LocationTraverser141b8a360* apTraverser);

    uint8_t unk08[0x20 - 0x08];
    Location141b8a360* pLocations;
    uint32_t uiLocations;
};

uint32_t CacheDrive141b8a360::BSResource_CacheDrive_DoCreateStream(const char* apPath, Stream141b8a360*& arspResult,
                                            Location141b8a360*& arpLocation, bool abWritable,
                                            LocationTraverser141b8a360* apTraverser)
{
    uint32_t remaining = uiLocations;
    Location141b8a360* location = pLocations;
    uint32_t result = 1;
    while (remaining)
    {
        --remaining;
        if (result == 0)
            break;
        if (apPath)
            result = location->DoCreateStream(apPath, arspResult, arpLocation, abWritable, apTraverser);
        else
            result = 2;
        ++location;
    }
    return result;
}
}   // namespace f4m_141b8a360

// @f4 0x141b8a3f0
// BSResource::CacheDrive::DoCreateAsyncStream   bsresourcecachedrive.cpp:855
namespace f4m_141b8a400 {
class BatchedHandler
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual uint32_t Process(void* target, void* arg2, void* arg3, bool flag, void* arg5);

    char pad08[0x18];
};

struct BatchedHandlerList {
    char pad00[0x20];
    BatchedHandler* handlers;
    uint32_t count;

    uint32_t ProcessAll(void* target, void* arg2, void* arg3, bool flag, void* arg5);
};

// src: reasoned name (runs each handler in turn until one returns 0; 2 when there is no target)
uint32_t BatchedHandlerList::ProcessAll(void* target, void* arg2, void* arg3, bool flag, void* arg5)
{
    uint32_t remaining = count;
    BatchedHandler* handler = handlers;
    uint32_t result = 1;
    while (remaining) {
        --remaining;
        if (!result) {
            break;
        }
        if (target) {
            result = handler->Process(target, arg2, arg3, flag, arg5);
        } else {
            result = 2;
        }
        ++handler;
    }
    return result;
}
}   // namespace f4m_141b8a400

// @f4 0x141b8a490
// BSResource::CacheDrive::DoTraversePrefix   bsresourcecachedrive.cpp:873
namespace f4m_141b8a4a0 {
struct Cls_141b8a4a0 {
    uint8_t unk00[0x20];
    void* items;
    uint32_t count;
};

extern "C" uint32_t BSResource_CacheDrive_DoTraversePrefix(Cls_141b8a4a0* self, void* a, void* b)
{
    uint32_t count = self->count;
    uint8_t* item = static_cast<uint8_t*>(self->items);
    if (count != 0) {
        do {
            void** vtable = *reinterpret_cast<void***>(item);
            typedef void (*Fn)(void*, void*, void*);
            Fn fn = reinterpret_cast<Fn>(vtable[5]);
            fn(item, a, b);
            item += 0x20;
            --count;
        } while (count != 0);
    }
    return 0;
}
}   // namespace f4m_141b8a4a0

// @f4 0x141b8a500
// BSResource::CacheDrive::DoGetInfo   bsresourcecachedrive.cpp:896
namespace f4m_141b8a510 {
// Element of the queue: a vtable pointer and 0x18 bytes of payload.  src: reasoned name
struct Element {
    void** vtable;      // +0
    char pad008[0x18];
};

// Virtual table of an element; the process slot is at +0x38.  src: reasoned name
struct ElementVtbl {
    void* pad000[7];
    int (*process)(Element* self, void* arg2, void* arg3, void* arg4);   // +0x38
};

// Queue of elements processed in order.  src: reasoned name
struct Queue {
    char pad000[0x20];
    Element* data;      // +0x20
    uint32_t count;     // +0x28
};

// Processes the elements until the callback returns false.  src: reasoned name
int BSResource_CacheDrive_DoGetInfo(Queue* self, void* arg2, void* arg3, void* arg4)
{
    uint32_t remaining = self->count;
    Element* element = self->data;
    int keepGoing = 1;

    if (remaining != 0) {
        do {
            --remaining;
            if (keepGoing == 0)
                break;
            keepGoing = ((ElementVtbl*)element->vtable)->process(element, arg2, arg3, arg4);
            element = (Element*)((char*)element + 0x20);
        } while (remaining != 0);
    }
    return keepGoing;
}
}   // namespace f4m_141b8a510

// @f4 0x141b8a580
// BSResource::CacheDrive::DoGetInfo   bsresourcecachedrive.cpp:919
namespace f4m_141b8a590 {
// BSResource::CacheDrive, virtual function slot 6.  src: RTTI (owner description).
// Walks the drive's record array and invokes the per-record virtual predicate
// (vtable +0x38).  The first record that rejects the query is written to *out,
// and the walk stops; the return value reports whether every record accepted.

struct CacheRecord;

struct CacheRecordVTable {
    void* fn00;
    void* fn08;
    void* fn10;
    void* fn18;
    void* fn20;
    void* fn28;
    void* fn30;
    int (*accepts)(CacheRecord* self, void* query, void* context, uint32_t zero);
};

struct CacheRecord {
    CacheRecordVTable* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct CacheDrive {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    CacheRecord* records;
    uint32_t count;
};

int BSResource_CacheDrive_DoGetInfo_2(CacheDrive* drive, void* query, void* context, CacheRecord** out)
{
    int allAccepted = 1;
    uint32_t remaining = drive->count;
    CacheRecord* record = drive->records;

    if (remaining != 0) {
        do {
            --remaining;
            if (!allAccepted)
                break;
            allAccepted = record->vtable->accepts(record, query, context, 0);
            if (!allAccepted)
                *out = record;
            ++record;
        } while (remaining != 0);
    }

    return allAccepted;
}
}   // namespace f4m_141b8a590

// @f4 0x141b8a600
// BSResource::CacheDrive::DoDelete   bsresourcecachedrive.cpp:942
namespace f4m_141b8a610 {
class Element
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual int unknown040(Element* element);
    uint8_t unknown008Data[0x18];
};

struct Container
{
    uint8_t unknown000[0x20];
    Element* element;
    uint32_t count;
};

void BSResource_CacheDrive_DoDelete(Container* object, Element* element)
{
    uint32_t count = object->count;
    Element* current = object->element;
    int keepGoing = 1;
    while (count != 0)
    {
        --count;
        if (keepGoing == 0)
            break;
        keepGoing = current->unknown040(element);
        ++current;
    }
}
}   // namespace f4m_141b8a610

// @f4 0x141b8a660
// BSResource::CacheDrive::DoGetMinimumAsyncPacketSize   bsresourcecachedrive.cpp:955
namespace f4m_141b8a670 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
};
int BSResource_CacheDrive_DoGetMinimumAsyncPacketSize(const UnknownRecord* record)
{
    return record->unk18;
}
}   // namespace f4m_141b8a670

// @f4 0x141b8a670
// BSResource::CacheDrive::CreateStreamInternal   bsresourcecachedrive.cpp:794
namespace f4m_141b8a680 {
struct Entry {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual int Visit(void* key, void* context, void** scratch, bool flag, void* extra);
    void* field_08;
    void* field_10;
    void* field_18;
};

struct EntryList {
    char field_00[0x20];
    Entry* entries;
    unsigned int count;
};

int BSResource_CacheDrive_CreateStreamInternal(EntryList* list, void* key, void* context, Entry** found) {
    Entry* entry = list->entries;
    unsigned int remaining = list->count;
    int result = 1;
    if (remaining != 0) {
        do {
            --remaining;
            if (result == 0)
                break;
            if (key) {
                void* scratch;
                result = entry->Visit(key, context, &scratch, false, 0);
                if (result == 0)
                    *found = entry;
            } else {
                result = 2;
            }
            ++entry;
        } while (remaining != 0);
    }
    return result;
}
}   // namespace f4m_141b8a680

// @f4 0x141b8a730
// BSResource::`anonymous namespace'::MakeDirectoryTree   bsresourcecachedrive.cpp:1068
namespace f4m_141b8a740 {
namespace BSSystemFile {
    enum ErrorCode {};
}

class BSSystemDir {
public:
    static BSSystemFile::ErrorCode MakeDir(const char* apPath);
};

namespace BSResource {
    unsigned int QPathSeparator();
}

struct WriteCursor {
    char* p;
};

void BSResource_MakeDirectoryTree(const BSFixedString& arPrefix, BSFixedString& arPath) {
    char buffer[260];
    WriteCursor cursor = { buffer + arPrefix.QLength() };
    const char* pRead = arPath.QString();
    unsigned int uiSep = BSResource::QPathSeparator();
    strcpy_s(buffer, arPrefix.QString());
    int c = *pRead;
    while (c != 0) {
        ++pRead;
        if (c == '/' || c == '\\') {
            *cursor.p = '\0';
            BSSystemDir::MakeDir(buffer);
            *cursor.p = static_cast<char>(uiSep);
        } else {
            *cursor.p = static_cast<char>(c);
        }
        c = *pRead;
        ++cursor.p;
    }
}
}   // namespace f4m_141b8a740

// @f4 0x141b8a800
// ArrayPartitionRecursive<BSTSmartPointer<BSResource::CacheDrive::Op,BSTSmartPointerIntrusiveRefCount>,BSResource::CacheDrive::Task::OpSortFunctor,BSTArrayHeapAllocator>   bstarrayalg.inl:49
namespace f4m_141b8a810 {
struct BSTSmartPointerIntrusiveRefCount;

template<class T, class Policy>
class BSTSmartPointer {
public:
    T* ptr;

    void swap(BSTSmartPointer& other) {
        T* saved = ptr;
        ptr = other.ptr;
        other.ptr = saved;
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned index) { return static_cast<T*>(this->data)[index]; }
};
namespace BSResource {
class AsyncStream;
class Stream;
class Location;
class LooseFileLocation;
class ICacheDriveOp {
public:
    virtual ~ICacheDriveOp();
    unsigned refCount;
};
class CacheDrive {
public:
    class Op : public ICacheDriveOp {
    public:
        unsigned __int64 uiFileSize;
        BSFixedString Path;
        BSTSmartPointer<AsyncStream, BSTSmartPointerIntrusiveRefCount> spAsyncSource;
        BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount> spSource;
        Location* pSourceLocation;
        LooseFileLocation* pDestLocation;
        unsigned uiPriority;
    };
    class Task {
    public:
        struct OpSortFunctor {
            typedef BSTSmartPointer<Op, BSTSmartPointerIntrusiveRefCount> OpPtr;
            bool operator()(const OpPtr& value, const OpPtr& pivot) const {
                return value.ptr->uiPriority > pivot.ptr->uiPriority;
            }
        };
    };
};
}
typedef BSResource::CacheDrive::Task::OpSortFunctor OpOrder;
typedef OpOrder::OpPtr OpPtr;
typedef BSTArray<OpPtr, BSTArrayHeapAllocator> OpArray;

template<class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T, A>&, const F&, unsigned, unsigned);

template<>
// src: PC_PDB_2019 0x141b8a810
unsigned ArrayPartitionRecursive(OpArray& arArray, const OpOrder& arFunctor,
                                 unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const OpPtr& pivot = arArray[aiLowIndex];
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && arFunctor(arArray[last], pivot))
            --last;
        while (left < last && !arFunctor(arArray[left], pivot))
            ++left;
        if (left < last)
            arArray[left].swap(arArray[last]);
    }
    OpPtr& first = arArray[aiLowIndex];
    OpPtr& end = arArray[last];
    first.swap(end);
    return last;
}
}   // namespace f4m_141b8a810

// @f4 0x141b8a8c0
// ArrayQuickSortRecursive<BSTSmartPointer<BSResource::CacheDrive::Op,BSTSmartPointerIntrusiveRefCount>,BSResource::CacheDrive::Task::OpSortFunctor,BSTArrayHeapAllocator>   bstarrayalg.inl:75
namespace f4m_141b8a8d0 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int ArrayPartitionRecursive_f(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_f(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = ArrayPartitionRecursive_f(range, items, low, high);
        if (split != 0) {
            ArrayQuickSortRecursive_f(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_141b8a8d0

// @f4 0x141b8a990
// BSResource::CacheDrive::Task::CopyStream<BSResource::AsyncFunctor>   bsresourcecachedrive.cpp:1236
namespace f4m_141b8a9a0 {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* apHandle, unsigned long auiMilliseconds);
extern "C" __declspec(dllimport) int __stdcall ReleaseMutex(void* apHandle);

// a .rdata format string with no name in the shared map: the copy-error message of CopyStream
extern const char DAT_142e13ef8[];
// a .rdata format string with no name in the shared map: the completion message of CopyStream
extern const char DAT_142e13f48[];

// src: PDB 1.10.155 (enumeration, the enumerators)
namespace BSResource
{
    enum ErrorCode
    {
        EC_NONE = 0,
        EC_NOT_EXIST = 1,
        EC_INVALID_PATH = 2,
        EC_FILE_ERROR = 3,
        EC_INVALID_TYPE = 4,
        EC_MEMORY_ERROR = 5,
        EC_BUSY = 6,
        EC_INVALID_PARAM = 7,
        EC_UNSUPPORTED = 8
    };
}

class ScrapHeap;

namespace BSStringPool
{
    class Entry;
}

// src: PDB 1.10.155 (the reference-count policy of the smart pointer)
template <class T> struct BSTSmartPointerIntrusiveRefCount;

// src: PDB 1.10.155 (class template, member, the dereference and the pointer read; template parameter names are ours)
template <class T, template <class> class TRefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer();
    BSTSmartPointer(T*);
    BSTSmartPointer(const BSTSmartPointer&);
    ~BSTSmartPointer();
    const BSTSmartPointer& operator=(const BSTSmartPointer&);
    const BSTSmartPointer& operator=(T*);
    T& operator*() const;
    T* operator->() const { return pPtr; }
    T* GetPtr() const { return pPtr; }
    void SetPtr(T*);

    T* pPtr;
};

// src: PDB 1.10.155 (the size, 0x4)
struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted();
    BSIntrusiveRefCounted(const BSIntrusiveRefCounted&);
    ~BSIntrusiveRefCounted();
    BSIntrusiveRefCounted& operator=(const BSIntrusiveRefCounted&);
    unsigned int IncRef();
    unsigned int DecRef();
    unsigned int QRefCount() const;

    unsigned int uiRefCount;
};

namespace BSResource
{
    struct Info;
    class LocationTraverser;
    class LooseFileLocation;

    // src: PDB 1.10.155 (class, QFlags, QWritable, OrUserFlags and AndUserFlags with their CAS loops, Open and Close
    // with their bodies, the virtual slots, members at their offsets, the size, 0x10)
    class StreamBase
    {
    public:
        StreamBase();
        StreamBase(const StreamBase&);
        StreamBase(unsigned int auiTotalSize, bool abWritable);
        const StreamBase& operator=(const StreamBase&);

        unsigned int QTotalSize() const { return uiTotalSize; }
        unsigned int IncRef();
        unsigned int DecRef();
        unsigned int QFlags() const { return uiFlags; }
        unsigned int QWritable() const { return uiFlags & 1; }

        void OrUserFlags(unsigned int auiFlags)
        {
            unsigned int uiOldFlags;
            do
            {
                uiOldFlags = uiFlags;
            }
            while (_InterlockedCompareExchange((long*)&uiFlags, static_cast<long>(uiOldFlags | auiFlags), static_cast<long>(uiOldFlags)) != static_cast<long>(uiOldFlags));
        }

        void AndUserFlags(unsigned int auiFlags)
        {
            unsigned int uiOldFlags;
            do
            {
                uiOldFlags = uiFlags;
            }
            while (_InterlockedCompareExchange((long*)&uiFlags, static_cast<long>(uiOldFlags & ~auiFlags), static_cast<long>(uiOldFlags)) != static_cast<long>(uiOldFlags));
        }

        ErrorCode Open(bool abBuffered, bool abFullReadHint);
        void Close();
        ErrorCode GetInfo(Info&);
        unsigned __int64 GetKey() const;
        void SetTotalSize(unsigned int);

        virtual ~StreamBase();
        virtual ErrorCode DoOpen() = 0;
        virtual void DoClose() = 0;
        virtual unsigned __int64 DoGetKey() const;
        virtual ErrorCode DoGetInfo(Info&);

        unsigned int uiTotalSize;
        unsigned int uiFlags;
    };

    inline ErrorCode StreamBase::Open(bool abBuffered, bool abFullReadHint)
    {
        unsigned int uiOpenFlags = abBuffered ? 0xa : 8;
        if (abFullReadHint) uiOpenFlags |= 6;
        OrUserFlags(uiOpenFlags);
        return DoOpen();
    }

    inline void StreamBase::Close()
    {
        AndUserFlags(0xe);
        DoClose();
    }

    class Stream;
    class AsyncStream;

    // src: PDB 1.10.155 (class, the virtual slots, members; the size, 0x10)
    class Location
    {
    public:
        Location();
        Location(const Location&);
        Location& operator=(const Location&);
        void SetMounted(bool);

        virtual ~Location();
        virtual ErrorCode DoMount();
        virtual void DoUnmount();
        virtual ErrorCode DoCreateStream(const char*, BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount>&, Location*&, bool, LocationTraverser*) = 0;
        virtual ErrorCode DoCreateAsyncStream(const char*, BSTSmartPointer<AsyncStream, BSTSmartPointerIntrusiveRefCount>&, Location*&, bool, LocationTraverser*);
        virtual ErrorCode DoTraversePrefix(const char*, LocationTraverser&) = 0;
        virtual ErrorCode DoGetInfo(const char*, Info&, LocationTraverser*);
        virtual ErrorCode DoGetInfo(const char*, Info&, Location*&);
        virtual ErrorCode DoDelete(const char*);
        virtual const char* DoGetName() const;
        virtual unsigned int DoQBufferHint() const;
        virtual unsigned int DoGetMinimumAsyncPacketSize() const;

        ErrorCode Mount();
        void Unmount();
        unsigned int QBufferHint() const;
        unsigned int GetMinimumAsyncPacketSize() const;

        static const unsigned int uiDefaultBufferHint;

        bool bMounted;
    };

    // src: PDB 1.10.155 (class CacheDrive with its nested types, the virtual slots, members at their offsets, the static
    // members and VMessage; the size, 0x30)
    class CacheDrive : public Location
    {
    public:
        class Impl;
        class Op;
        class Task;
        struct CacheContext;

        CacheDrive(const CacheDrive&);
        CacheDrive(unsigned int, bool, bool);
        CacheDrive(bool);
        CacheDrive& operator=(const CacheDrive&);

        virtual ~CacheDrive();
        virtual ErrorCode DoCreateStream(const char*, BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount>&, Location*&, bool, LocationTraverser*);
        virtual ErrorCode DoCreateAsyncStream(const char*, BSTSmartPointer<AsyncStream, BSTSmartPointerIntrusiveRefCount>&, Location*&, bool, LocationTraverser*);
        virtual ErrorCode DoTraversePrefix(const char*, LocationTraverser&);
        virtual ErrorCode DoGetInfo(const char*, Info&, LocationTraverser*);
        virtual ErrorCode DoGetInfo(const char*, Info&, Location*&);
        virtual ErrorCode DoDelete(const char*);
        virtual unsigned int DoGetMinimumAsyncPacketSize() const;

        static void Message(const char*);
        static void VMessage(const char* apLogMessage, ...);
        bool RegisterTask(const BSTSmartPointer<CacheDrive::Task, BSTSmartPointerIntrusiveRefCount>&, unsigned int);
        void Pause(bool);
        void Resume();
        void Exit();
        void FlushCache();
        bool QAvailable() const;
        unsigned int GetPartitionInfo(LooseFileLocation**, unsigned int);
        unsigned int QNumPartitions() const;
        LooseFileLocation* QPartition(unsigned int) const;
        bool GetIsLocationCacheDrivePartition(const Location*) const;
        ErrorCode CreateStreamInternal(const char*, BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount>&, LooseFileLocation*&);
        static bool SetupDrive(bool);
        bool GetShouldValidate(unsigned __int64);
        void PostValidate(unsigned __int64);

        static const unsigned int PRIORITY_LOWEST;

        BSTSmartPointer<CacheDrive::Impl, BSTSmartPointerIntrusiveRefCount> spImpl;
        unsigned int uiMinimumAsyncPacketSize;
        LooseFileLocation* pPartitions;
        unsigned int uiNumPartitions;
        bool bAsyncSupported;
        bool bAvailable;
    };

    // src: PDB 1.10.155 (class CachePauseEvent, member, Wait with its body)
    class CachePauseEvent
    {
    public:
        CachePauseEvent();
        ~CachePauseEvent();
        void Signal() const;
        void Wait() const { WaitForSingleObject(MyEvent, 0xffffffff); }

        void* MyEvent;
    };

    // src: PDB 1.10.155 (class PauseBlockMutex, member, Release and Wait with their bodies)
    class PauseBlockMutex
    {
    public:
        PauseBlockMutex();
        ~PauseBlockMutex();
        void Release() { ReleaseMutex(MyMutex); }
        void Wait() { WaitForSingleObject(MyMutex, 0xffffffff); }

        void* MyMutex;
    };

    // src: PDB 1.10.155 (class CacheContext with its members at their offsets, TestProgress with its body; the size, 0x50)
    struct CacheDrive::CacheContext
    {
        CacheContext();
        CacheContext(const CacheContext&);
        CacheContext(CacheDrive&, volatile unsigned int&, const BSTSmartPointer<CacheDrive::Task, BSTSmartPointerIntrusiveRefCount>&, unsigned int, unsigned int&);
        ~CacheContext();
        const CacheContext& operator=(const CacheContext&);
        void SetCurrentPriority(unsigned int);
        void TestProgress()
        {
            if (ruiPauseFlags & 1)
            {
                {
                    long* pPauseFlags = (long*)&ruiPauseFlags;
                    long lOldFlags;
                    do
                    {
                        lOldFlags = *pPauseFlags;
                    }
                    while (_InterlockedCompareExchange(pPauseFlags, lOldFlags | 2, lOldFlags) != lOldFlags);
                }
                BlockingMutex.Release();
                do { PauseEvent.Wait(); } while (ruiPauseFlags & 1);
                BlockingMutex.Wait();
                {
                    long* pPauseFlags = (long*)&ruiPauseFlags;
                    long lOldFlags;
                    do
                    {
                        lOldFlags = *pPauseFlags;
                    }
                    while (_InterlockedCompareExchange(pPauseFlags, lOldFlags & ~2, lOldFlags) != lOldFlags);
                }
            }
        }

        CacheDrive& rCacheDrive;
        ScrapHeap* pScrapHeap;
        void* pBuffer;
        unsigned int uiBufferSize;
        BSTSmartPointer<CacheDrive::Task, BSTSmartPointerIntrusiveRefCount> spTask;
        unsigned int uiInitialTargetPriority;
        unsigned int& ruiCurrentPriority;
        CachePauseEvent PauseEvent;
        PauseBlockMutex BlockingMutex;
        volatile unsigned int& ruiPauseFlags;
    };

    // src: PDB 1.10.155 (class ICacheDriveOp, the virtual slots)
    class ICacheDriveOp : public BSIntrusiveRefCounted
    {
    public:
        virtual ~ICacheDriveOp();
        virtual void OnValid(CacheDrive&) = 0;
        virtual void OnInit(CacheDrive&) = 0;
        virtual void OnPacketWrite(CacheDrive&, unsigned __int64) = 0;
        virtual void OnComplete(CacheDrive&) = 0;
        virtual void OnError(CacheDrive&) = 0;
    };

    // src: PDB 1.10.155 (class Op with its members at their offsets and the virtual slots; the size, 0x48)
    class CacheDrive::Op : public ICacheDriveOp
    {
    public:
        Op();
        Op(const Op&);
        virtual ~Op();
        const Op& operator=(const Op&);
        const BSFixedString& QPath() const;
        LooseFileLocation* QDestination() const;

        virtual void OnValid(CacheDrive&);
        virtual void OnInit(CacheDrive&);
        virtual void OnPacketWrite(CacheDrive&, unsigned __int64);
        virtual void OnComplete(CacheDrive&);
        virtual void OnError(CacheDrive&);

        unsigned __int64 uiFileSize;
        BSFixedString Path;
        BSTSmartPointer<AsyncStream, BSTSmartPointerIntrusiveRefCount> spAsyncSource;
        BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount> spSource;
        Location* pSourceLocation;
        LooseFileLocation* pDestLocation;
        unsigned int uiPriority;
    };

    class AsyncFunctor;

    // src: PDB 1.10.155 (class Task with its members at their offsets and the virtual slots, the member template
    // CopyStream; the size, 0x40)
    class CacheDrive::Task : public BSIntrusiveRefCounted
    {
    public:
        Task(const char* apCleanFilesList);
        virtual ~Task();
        virtual void OnBeginInitial(unsigned int, volatile unsigned int*);
        virtual void OnAccumulateTotalsComplete();
        virtual void OnValidateFilesComplete(unsigned __int64);
        virtual void OnValidateSpaceComplete();
        virtual void OnUpdateTotalProcessed(unsigned __int64);
        virtual void OnBeginCaching();
        virtual void OnInitialCachingComplete();

        template <class TFunctor>
        ErrorCode CopyStream(CacheContext& arCtx, const BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount>& arspDest,
            const TFunctor& arFunctor, const BSTSmartPointer<CacheDrive::Op, BSTSmartPointerIntrusiveRefCount>& arspOp);

        BSTArray<BSTSmartPointer<CacheDrive::Op, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> Ops;
        const char* pCleanFilesList;
        unsigned int uiMaximumPacketAlign;
        unsigned int uiMaximumBufferSize;
        bool bCancel;
        bool bInitialCachingCompleted;
    };
}

namespace BSResource
{
    // src: PDB 1.10.155 (class StreamBase's derived stream: the virtual slots, Write with its body, the other wrappers
    // declared only; the size, 0x10)
    class Stream : public StreamBase
    {
    public:
        Stream();
        Stream(const Stream&);
        Stream(unsigned int, bool);
        const Stream& operator=(const Stream&);

        virtual ~Stream();
        virtual void DoClone(BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount>&) const = 0;
        virtual ErrorCode DoRead(void*, unsigned __int64, unsigned __int64&) const = 0;
        virtual ErrorCode DoReadAt(void*, unsigned __int64, unsigned __int64, unsigned __int64&) const;
        virtual ErrorCode DoWrite(const void*, unsigned __int64, unsigned __int64&) const = 0;
        virtual ErrorCode DoSeek(__int64, unsigned int, unsigned __int64&) const = 0;
        virtual ErrorCode DoSetEndOfStream();
        virtual ErrorCode DoPrefetchAt(unsigned __int64, unsigned __int64, unsigned int) const;
        virtual ErrorCode DoStartTaggedPrioritizedRead(void*, unsigned __int64, unsigned __int64, unsigned int, volatile unsigned int*, unsigned int&, void*) const;
        virtual ErrorCode DoWaitTags(volatile unsigned int*, unsigned int, void*) const;
        virtual ErrorCode DoPrefetchAll(unsigned int) const;
        virtual bool DoGetName(BSFixedString&) const;
        virtual ErrorCode DoCreateAsync(BSTSmartPointer<AsyncStream, BSTSmartPointerIntrusiveRefCount>&) const;
        virtual bool DoQTaggedPrioritizedReadSupported(void) const;
        virtual ErrorCode DoCreateOp(BSTSmartPointer<ICacheDriveOp, BSTSmartPointerIntrusiveRefCount>&, const char*) const;
        virtual bool DoGetIsFromArchive(void) const;

        unsigned int QBuffered() const;
        unsigned int QFullReadHint() const;
        void Clone(BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount>&) const;
        ErrorCode CreateAsync(BSTSmartPointer<AsyncStream, BSTSmartPointerIntrusiveRefCount>&) const;
        ErrorCode Read(void*, unsigned __int64, unsigned __int64&) const;
        ErrorCode ReadAt(void*, unsigned __int64, unsigned __int64, unsigned __int64&) const;
        ErrorCode Seek(__int64, unsigned int, unsigned __int64&) const;
        ErrorCode SetEndOfStream();
        ErrorCode Write(const void* apBuffer, unsigned __int64 auiBytes, unsigned __int64& auiWrite) const
        {
            if (QWritable()) return DoWrite(apBuffer, auiBytes, auiWrite);
            return EC_UNSUPPORTED;
        }
        ErrorCode PrefetchAt(unsigned __int64, unsigned __int64, unsigned int) const;
        ErrorCode PrefetchAll(unsigned int) const;
        ErrorCode StartTaggedPrioritizedRead(void*, unsigned __int64, unsigned __int64, unsigned int, volatile unsigned int*, unsigned int&, void*) const;
        ErrorCode WaitTags(volatile unsigned int*, unsigned int, void*) const;
        bool GetName(BSFixedString&) const;
        bool QTaggedPrioritizedReadSupported() const;
        ErrorCode CreateOp(BSTSmartPointer<ICacheDriveOp, BSTSmartPointerIntrusiveRefCount>&, const char*) const;
        bool GetIsFromArchive() const;
    };

    // src: PDB 1.10.155 (class AsyncStream: the virtual slots, Open, StartRead and Wait with their bodies, the other
    // wrappers declared only, member at its offset; the size, 0x18)
    class AsyncStream : public StreamBase
    {
    public:
        class PacketAlignedBuffer;

        AsyncStream();
        AsyncStream(const AsyncStream&);
        AsyncStream(unsigned int, bool, unsigned int);
        AsyncStream(unsigned int, bool, Location*);
        AsyncStream(Location*);
        const AsyncStream& operator=(const AsyncStream&);

        virtual ~AsyncStream();
        virtual void DoClone(BSTSmartPointer<AsyncStream, BSTSmartPointerIntrusiveRefCount>&) const = 0;
        virtual ErrorCode DoStartRead(void* apBuffer, unsigned __int64 auiBytes, unsigned __int64 auiOffset) const = 0;
        virtual ErrorCode DoStartPacketAlignedBufferedRead(PacketAlignedBuffer*, unsigned __int64, unsigned __int64) const = 0;
        virtual ErrorCode DoStartWrite(const void*, unsigned __int64, unsigned __int64) const = 0;
        virtual ErrorCode DoTruncate(unsigned __int64) const = 0;
        virtual ErrorCode DoPrefetchAt(unsigned __int64, unsigned __int64, unsigned int) const;
        virtual ErrorCode DoWait(unsigned __int64&, bool) = 0;

        void Clone(BSTSmartPointer<AsyncStream, BSTSmartPointerIntrusiveRefCount>&) const;
        ErrorCode Open() { return StreamBase::Open(false, false); }
        ErrorCode StartRead(void* apBuffer, unsigned __int64 auiBytes, unsigned __int64 auiOffset) const
        {
            if (QWritable()) return EC_UNSUPPORTED;
            return DoStartRead(apBuffer, auiBytes, auiOffset);
        }
        ErrorCode StartPacketAlignedBufferedRead(PacketAlignedBuffer*, unsigned __int64, unsigned __int64) const;
        ErrorCode StartWrite(const void*, unsigned __int64, unsigned __int64) const;
        ErrorCode PrefetchAt(unsigned __int64, unsigned __int64, unsigned int) const;
        ErrorCode Truncate(unsigned __int64) const;
        ErrorCode Wait(unsigned __int64& auiTransferred, bool abBlock) { return DoWait(auiTransferred, abBlock); }
        unsigned int QMinPacketSize() const;

        unsigned int uiMinPacketSize;
    };

    // src: PDB 1.10.155 (the anonymous-namespace class template FunctorBase: members, QSize, Open and Close with their
    // bodies, QSource declared only)
    namespace
    {
        template <class TSmartPointer>
        class FunctorBase
        {
        public:
            FunctorBase(const FunctorBase&);
            FunctorBase(const TSmartPointer&, unsigned __int64);
            ~FunctorBase();
            const FunctorBase& operator=(const FunctorBase&);

            unsigned __int64 QSize() const { return uiStreamSize; }
            ErrorCode Open() const { return spSource->Open(); }
            void Close() const { spSource->Close(); }
            const TSmartPointer& QSource() const;

            TSmartPointer spSource;
            unsigned __int64 uiStreamSize;
        };
    }

    // src: PDB 1.10.155 (class AsyncFunctor with its base, member, StartRead, Wait and Read with their bodies; the size, 0x18)
    class AsyncFunctor : public FunctorBase<BSTSmartPointer<AsyncStream, BSTSmartPointerIntrusiveRefCount> >
    {
    public:
        AsyncFunctor(const AsyncFunctor&);
        AsyncFunctor(const BSTSmartPointer<AsyncStream, BSTSmartPointerIntrusiveRefCount>&, unsigned __int64);
        ~AsyncFunctor();
        const AsyncFunctor& operator=(const AsyncFunctor&);

        ErrorCode StartRead(void* apBuffer, unsigned __int64 auiBytes) const
        {
            return spSource->StartRead(apBuffer, auiBytes, uiStreamPos);
        }

        ErrorCode Wait(unsigned __int64& auiRead, bool abBlocking) const
        {
            ErrorCode eResult = spSource->Wait(auiRead, abBlocking);
            if (eResult == EC_NONE)
                uiStreamPos += auiRead;
            else
                auiRead = 0;
            return eResult;
        }

        ErrorCode Read(void* apBuffer, unsigned __int64 auiBytes, unsigned __int64& auiRead) const
        {
            ErrorCode eResult = StartRead(apBuffer, auiBytes);
            auiRead = 0;
            if (eResult == EC_NONE)
            {
                eResult = Wait(auiRead, true);
            }
            return eResult;
        }

        mutable unsigned __int64 uiStreamPos;
    };
}

// src: PC_PDB_2019 0x141b8a9a0
template <>
BSResource::ErrorCode BSResource::CacheDrive::Task::CopyStream<BSResource::AsyncFunctor>(
    BSResource::CacheDrive::CacheContext& arCtx,
    const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arspDest,
    const BSResource::AsyncFunctor& arFunctor,
    const BSTSmartPointer<BSResource::CacheDrive::Op, BSTSmartPointerIntrusiveRefCount>& arspOp)
{
    BSResource::ErrorCode eResult = arFunctor.Open(); // holds the copy result across the loop (the PDB lists no such local)
    if (eResult == BSResource::EC_NONE)
    {
        unsigned __int64 uiRemaining = arFunctor.QSize(); // bytes still to copy, decremented per packet (the PDB lists no such local)
        unsigned int uiBufferSize = arCtx.uiBufferSize; // Q14: the buffer size read once before the loop, kept for the bytes (644 B with it, 644 B without but 32 instruction rows differ; the PDB lists no such local)
        unsigned __int64 uiread = 0;
        unsigned __int64 uiwrite = 0;
        arspOp->OnInit(arCtx.rCacheDrive);
        while (uiRemaining != 0 && eResult == BSResource::EC_NONE && !bCancel)
        {
            if (arFunctor.Read(arCtx.pBuffer, uiBufferSize, uiread) == BSResource::EC_NONE
                && arspDest->Write(arCtx.pBuffer, uiread, uiwrite) == BSResource::EC_NONE && uiwrite == uiread)
            {
                arspOp->OnPacketWrite(arCtx.rCacheDrive, uiread);
                uiRemaining -= uiread;
                if (!bInitialCachingCompleted) OnUpdateTotalProcessed(uiread);
            }
            else
            {
                BSResource::CacheDrive::VMessage(DAT_142e13ef8, arspOp->Path.QString());
                arspOp->OnError(arCtx.rCacheDrive);
                eResult = BSResource::EC_FILE_ERROR;
                if (!bInitialCachingCompleted) OnUpdateTotalProcessed(uiRemaining);
            }
            arCtx.TestProgress();
        }
        if (eResult == BSResource::EC_NONE && !bCancel)
        {
            BSResource::CacheDrive::VMessage(DAT_142e13f48, arspOp->Path.QString());
            arCtx.rCacheDrive.FlushCache();
            arspOp->OnComplete(arCtx.rCacheDrive);
        }
        arspDest->Close();
        arFunctor.Close();
    }
    return eResult;
}
}   // namespace f4m_141b8a9a0

// @f4 0x141b8ac20
// BSResource::CacheDrive::Task::CopyStream<BSResource::`anonymous namespace'::StandardFunctor>   bsresourcecachedrive.cpp:1236
namespace f4m_141b8ac30 {
typedef unsigned __int64 ByteCount;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
  T *p;

public:
  T *operator->() const { return p; }
};

extern const char DAT_142e13ef8[], DAT_142e13f48[];
extern const char *BSFixedString_QString(const BSFixedString *);
extern "C" __declspec(dllimport) int __stdcall ReleaseMutex(void *);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void *, unsigned long);
namespace BSResource {
enum ErrorCode { Success, CopyFailed = 3, Unsupported = 8 };
class Stream {
public:
  virtual ~Stream();
  virtual ErrorCode DoOpen() = 0;
  virtual void DoClose() = 0;
  virtual ByteCount DoGetKey() const = 0;
  virtual ErrorCode DoGetInfo(void *) = 0;
  virtual void DoClone(BSTSmartPointer<Stream> &) const = 0;
  virtual ErrorCode DoRead(void *, ByteCount, ByteCount &) = 0;
  virtual ErrorCode DoReadAt(void *, ByteCount, ByteCount, ByteCount &) = 0;
  virtual ErrorCode DoWrite(const void *, ByteCount, ByteCount &) = 0;
  unsigned totalSize;
  long flags;
  ErrorCode Open() {
    long prior;
    do {
      prior = flags;
    } while (_InterlockedCompareExchange(&flags, prior | 8, prior) != prior);
    return DoOpen();
  }
  void Close() {
    long prior;
    do {
      prior = flags;
    } while (_InterlockedCompareExchange(&flags, prior & ~14L, prior) != prior);
    DoClose();
  }
};
namespace {
class StandardFunctor {
public:
  BSTSmartPointer<Stream> spStream;
  ByteCount uiFileSize;
};
}
class CacheDrive {
public:
  void FlushCache();
  static void VMessage(const char *, ...);
  struct CacheContext {
    CacheDrive &rCacheDrive;
    void *pScrapHeap;
    char *pBuffer;
    unsigned uiBufferSize;
    void *spTask;
    unsigned uiInitialTargetPriority;
    unsigned &ruiCurrentPriority;
    void *PauseEvent, *BlockingMutex;
    volatile long &ruiPauseFlags;
    __forceinline void TestProgress() {
      if (ruiPauseFlags & 1) {
        {
          auto &flags = ruiPauseFlags;
          long prior;
          do {
            prior = flags;
          } while (_InterlockedCompareExchange(&flags, prior | 2, prior) != prior);
        }
        ReleaseMutex(BlockingMutex);
        do { WaitForSingleObject(PauseEvent, ~0u); } while (ruiPauseFlags & 1);
        WaitForSingleObject(BlockingMutex, ~0u);
        {
          auto &flags = ruiPauseFlags;
          long prior;
          do {
            prior = flags;
          } while (_InterlockedCompareExchange(&flags, prior & ~2L, prior) != prior);
        }
      }
    }
  };
  class Op {
  public:
    virtual ~Op();
    virtual void Cancel() = 0;
    virtual void OnStart(CacheDrive &) = 0;
    virtual void OnProgress(CacheDrive &, ByteCount) = 0;
    virtual void OnComplete(CacheDrive &) = 0;
    virtual void OnError(CacheDrive &) = 0;
    unsigned refCount;
    ByteCount uiFileSize;
    BSFixedString Path;
  };
  class Task {
    virtual ~Task();
    virtual void Start() = 0;
    virtual void Cancel() = 0;
    virtual void Pause() = 0;
    virtual void Resume() = 0;
    virtual void ReportProgress(ByteCount) = 0;
    unsigned refCount;
    struct OpArray : BSTArrayHeapAllocator, BSTArrayBase {
    } Ops;
    const char *pCleanFilesList;
    unsigned uiMaximumPacketAlign, uiMaximumBufferSize;
    bool bCancel, bInitialCachingCompleted;
    template<class Functor> ErrorCode CopyStream(CacheContext &, const BSTSmartPointer<Stream> &, const Functor &, const BSTSmartPointer<Op> &);
  };
};

// src: PC_PDB_2019 0x141b8ac30
template<> ErrorCode CacheDrive::Task::CopyStream<StandardFunctor>(CacheContext &arCtx, const BSTSmartPointer<Stream> &arspDest,
    const StandardFunctor &arFunctor, const BSTSmartPointer<Op> &arspOp) {
  ErrorCode result = arFunctor.spStream->Open();
  if (result == Success) {
    ByteCount remaining = arFunctor.uiFileSize;
    ByteCount bufferSize = arCtx.uiBufferSize;
    ByteCount uiread = 0, uiwrite = 0;
    arspOp->OnStart(arCtx.rCacheDrive);
    while (remaining && result == Success && !bCancel) {
      if (!(arFunctor.spStream->flags & 1) &&
          arFunctor.spStream->DoRead(arCtx.pBuffer, bufferSize, uiread) == Success &&
          (arspDest->flags & 1) &&
          arspDest->DoWrite(arCtx.pBuffer, uiread, uiwrite) == Success && uiwrite == uiread) {
        arspOp->OnProgress(arCtx.rCacheDrive, uiread);
        remaining -= uiread;
        if (!bInitialCachingCompleted) ReportProgress(uiread);
      } else {
        VMessage(DAT_142e13ef8, BSFixedString_QString(&arspOp->Path));
        arspOp->OnError(arCtx.rCacheDrive);
        result = CopyFailed;
        if (!bInitialCachingCompleted) ReportProgress(remaining);
      }
      arCtx.TestProgress();
    }
    if (result == Success && !bCancel) {
      VMessage(DAT_142e13f48, BSFixedString_QString(&arspOp->Path));
      arCtx.rCacheDrive.FlushCache();
      arspOp->OnComplete(arCtx.rCacheDrive);
    }
    arspDest->Close();
    arFunctor.spStream->Close();
  }
  return result;
}
}
}   // namespace f4m_141b8ac30

// @f4 0x141b8ae80
// QuickSort<BSTSmartPointer<BSResource::CacheDrive::Op,BSTSmartPointerIntrusiveRefCount>,BSResource::CacheDrive::Task::OpSortFunctor,BSTArrayHeapAllocator>   bstarrayalg.inl:99
namespace f4m_141b8ae90 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_f(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_f(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_f(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_f(list, key, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_f(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                ArrayQuickSortRecursive_f(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_141b8ae90

// @f4 0x141b8af00
// BSResource::TraverseNameTextList<BSResource::CleanFilesFunctor>   bsresourceutil.h:156
namespace f4m_141b8af10 {
namespace BSResource {
    enum ErrorCode {
        kErrorCode_None = 0
    };

    class Location {
    public:
        virtual ~Location();
        virtual ErrorCode DoMount();
        virtual void DoUnmount();
        virtual ErrorCode DoCreateStream();
        virtual ErrorCode DoCreateAsyncStream();
        virtual ErrorCode DoTraversePrefix();
        virtual ErrorCode DoGetInfo1();
        virtual ErrorCode DoGetInfo2();
        virtual ErrorCode DoDelete(const char* apName);

        bool bMounted;
        uint8_t pad_0009[0x7];
    };

    class LooseFileLocation : public Location {
    public:
        uint8_t pad_0010[0x10];
    };

    class CacheDrive : public Location {
    public:
        class Impl;

        Impl* spImpl;
        unsigned int uiMinimumAsyncPacketSize;
        uint8_t pad_001c[0x4];
        LooseFileLocation* pPartitions;
        unsigned int uiNumPartitions;
        bool bAsyncSupported;
        bool bAvailable;
        uint8_t pad_002e[0x2];
    };

    struct CleanFilesFunctor {
        CacheDrive& rCacheDrive;

    private:
        CleanFilesFunctor& operator=(const CleanFilesFunctor&);
    };
}

enum NameListState {
    kNameListState_SkipBlanks,
    kNameListState_CopyName,
    kNameListState_Finished
};

// src: PC_PDB_2019 0x141b8af10
void BSResource_TraverseNameTextList(const char* apNameTextList, const BSResource::CleanFilesFunctor& arFunctor)
{
    char name[260];
    char* pCurr = 0;
    int c = 0;
    int state = kNameListState_SkipBlanks;

    while (state != kNameListState_Finished) {
        switch (state) {
        case kNameListState_SkipBlanks:
            c = *apNameTextList++;
            if (c == 0) {
                state = kNameListState_Finished;
                break;
            }
            if (c == '\t' || c == ' ')
                break;
            state = kNameListState_CopyName;
            pCurr = name;
            break;
        case kNameListState_CopyName:
            if (c == 0) {
                *pCurr = 0;
                unsigned int uiCount = arFunctor.rCacheDrive.uiNumPartitions;
                for (unsigned int i = 0; i < uiCount; ++i) {
                    BSResource::Location* pPartition =
                        (i < arFunctor.rCacheDrive.uiNumPartitions)
                            ? &arFunctor.rCacheDrive.pPartitions[i]
                            : 0;
                    pPartition->DoDelete(name);
                }
                state = kNameListState_Finished;
                break;
            }
            if (c != ',') {
                *pCurr++ = static_cast<char>(c);
                c = *apNameTextList++;
                break;
            }
            {
                *pCurr = 0;
                unsigned int uiCount = arFunctor.rCacheDrive.uiNumPartitions;
                for (unsigned int i = 0; i < uiCount; ++i) {
                    BSResource::Location* pPartition =
                        (i < arFunctor.rCacheDrive.uiNumPartitions)
                            ? &arFunctor.rCacheDrive.pPartitions[i]
                            : 0;
                    pPartition->DoDelete(name);
                }
                state = kNameListState_SkipBlanks;
            }
            break;
        }
    }
}
}   // namespace f4m_141b8af10

// @f4 0x141b8b020
// BSTArray<BSTEventSink<BSResource::CacheEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<BSResource::CacheEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_141b8b030 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace f4m_141b8b030

// @f4 0x141b8b040
// BSTArray<BSTSmartPointer<BSResource::CacheDrive::Op,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::BSTArray<BSTSmartPointer<BSResource::CacheDrive::Op,BSTSmartPointerIntrusiveRefCount>,BSTA   bstarray.inl:43
namespace f4m_141b8b050 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_2: construct the array allocator and base, then return it.
void* BSTArray_ctor_2(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141b8b050

// @f4 0x141b8b0c0
// BSTEventSource<BSResource::CacheEvent>::BSTEventSource<BSResource::CacheEvent>   bstevent.h:126
namespace f4m_141b8b0d0 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists141B8B0D0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists141B8B0D0();
};

// Starts unlocked with empty lists.
LockedLists141B8B0D0::LockedLists141B8B0D0() : flag(false)
{
}
}   // namespace f4m_141b8b0d0

// @f4 0x141b8b270
// BSResource::CacheDrive::CacheContext::CacheContext   bsresourcecachedrive.cpp:429
namespace f4m_141b8b280 {
namespace BSResource {
namespace CacheDrive {
struct CacheContext;
class Task;
}
}
uint8_t * CacheDrive_CacheContext_ctor(uint8_t *self,uint8_t *a1,uint32_t *a2, uint8_t *a3, uint32_t a4,uint32_t *a5);
namespace BSResource {
namespace CacheDrive {
class Task {
public:
    void Cache(BSResource::CacheDrive::CacheContext &);
};
}
}

extern int BSResource_CachePauseEvent_uiCount;
extern int BSResource_PauseBlockMutex_uiCount;
extern uint8_t AllocNameC_f;

extern "C" __declspec(dllimport) uint8_t * __stdcall CreateEventA(uint8_t *, int, int, char *);
extern "C" __declspec(dllimport) uint8_t * __stdcall CreateMutexA(uint8_t *, int, char *);
extern "C" __declspec(dllimport) uint8_t * __stdcall OpenEventA(uint32_t, int, char *);
extern "C" __declspec(dllimport) uint8_t * __stdcall OpenMutexA(uint32_t, int, char *);
extern "C" __declspec(dllimport) uint8_t * __stdcall VirtualAlloc(uint8_t *, uint64_t, uint32_t, uint32_t);
extern "C" __declspec(dllimport) uint32_t __stdcall WaitForSingleObject(uint8_t *, uint32_t);

uint8_t * CacheDrive_CacheContext_ctor(uint8_t *self,uint8_t *a1,uint32_t *a2, uint8_t *a3, uint32_t a4,uint32_t *a5)
{
    int *v1;
    uint32_t v2;
    uint8_t * v3;
    uint8_t * v4;

    *(uint8_t **)self = a1;
    *(uint64_t *)(self + 0x10) = 0;
    v2 = 0x40000;
    *(uint32_t *)(self + 0x18) = (0x40000 < *(uint32_t *)(*(int64_t *)a3 + 0x34) ? *(uint32_t *)(*(int64_t *)a3 + 0x34) : v2);
    *(uint64_t *)(self + 0x20) = *(uint64_t *)a3;
    if (*(int64_t *)a3 != 0) {
        v1 = (int *)(*(int64_t *)a3 + 8);
        _InterlockedIncrement((long *)&*v1);
    }
    *(uint32_t *)(self + 0x28) = a4;
    *(uint32_t **)(self + 0x30) = a5;
    if (BSResource_CachePauseEvent_uiCount == 0) {
        v3 = CreateEventA((uint8_t *)0x0,0,0,"CachePause");
    }
    else {
        v3 = OpenEventA(0,0,"CachePause");
    }
    *(uint8_t * *)(self + 0x38) = v3;
    BSResource_CachePauseEvent_uiCount = BSResource_CachePauseEvent_uiCount + 1;
    if (BSResource_PauseBlockMutex_uiCount == 0) {
        v3 = CreateMutexA((uint8_t *)0x0,0,"CacheBlock");
    }
    else {
        v3 = OpenMutexA(0,0,"CacheBlock");
    }
    *(uint8_t * *)(self + 0x40) = v3;
    BSResource_PauseBlockMutex_uiCount = BSResource_PauseBlockMutex_uiCount + 1;
    *(uint32_t **)(self + 0x48) = a2;
    WaitForSingleObject(*(uint8_t * *)(self + 0x40),0xffffffff);
    ((BSFixedString *)((uint8_t *)&AllocNameC_f))->QString();
    v4 = VirtualAlloc((uint8_t *)0x0,(uint64_t)*(uint32_t *)(self + 0x18),0x2000,4);
    *(uint8_t * *)(self + 0x10) = v4;
    if (v4 != (uint8_t *)0x0) {
        ((BSFixedString *)((uint8_t *)&AllocNameC_f))->QString();
        v4 = VirtualAlloc(*(uint8_t * *)(self + 0x10),(uint64_t)*(uint32_t *)(self + 0x18),0x1000,4);
        if (v4 != (uint8_t *)0x0) {
            ((BSResource::CacheDrive::Task *)(*(uint8_t **)(self + 0x20)))->Cache(*(BSResource::CacheDrive::CacheContext *)(self));
        }
    }
    return self;
}
}   // namespace f4m_141b8b280

// @f4 0x141b8b3d0
// BSResource::CachePauseEvent::CachePauseEvent   bsresourcecachedrive.cpp:176
namespace f4m_141b8b3e0 {
// The named Win32 event that pauses the background cache.  src: reasoned name
// (the event name is the string "CachePause")
struct CachePauseEvent {
    void* handle;  // 0x00
};

// Number of live handles; the first one creates the event, the rest open it.
// src: reasoned name (the counter guarding CreateEventA/OpenEventA)
extern "C" int BSResource_CachePauseEvent_uiCount;

extern "C" __declspec(dllimport) void* __stdcall CreateEventA(void* attributes, int manualReset,
                                                               int initialState, const char* name);
extern "C" __declspec(dllimport) void* __stdcall OpenEventA(unsigned long desiredAccess, int inheritHandle,
                                                             const char* name);

// Creates the shared pause event on first use and opens it afterwards, then
// counts the handle.  src: reasoned name (string "CachePause")
CachePauseEvent* CachePauseEvent_Construct(CachePauseEvent* self)
{
    if (BSResource_CachePauseEvent_uiCount == 0)
        self->handle = CreateEventA(0, 0, 0, "CachePause");
    else
        self->handle = OpenEventA(0, 0, "CachePause");

    ++BSResource_CachePauseEvent_uiCount;
    return self;
}
}   // namespace f4m_141b8b3e0

// @f4 0x141b8b460
// BSResource::CacheDrive::Impl::Impl   bsresourcecachedrive.cpp:534
namespace f4m_141b8b470 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0;
    uint8_t pad8[0x48];
    int m50;
    uint8_t pad54[0x4];
    void* m58;
    void* m60;
    void* m68;
    int m70;
    int m74;
    int m78;
    uint8_t pad7c[0x4];
    void* m80;
    void* m88;
    int m90;
    unsigned char m94;
};

struct Object2
{
    Object3* m0;
};

struct Object3
{
    uint8_t pad0[0x8];
    int m8;
};

extern int BSResource_CachePauseEvent_uiCount;
extern int BSResource_PauseBlockMutex_uiCount;
extern unsigned char DAT_142e13de0[];
extern void* BSThread_ctor(Object*, void*, void*, int);
extern "C" __declspec(dllimport) void* __stdcall CreateSemaphoreA(void*, int, int, void*);
extern "C" __declspec(dllimport) void* __stdcall CreateEventA(void*, int, int, void*);
extern "C" __declspec(dllimport) void* __stdcall OpenEventA(int, int, void*);
extern "C" __declspec(dllimport) void* __stdcall CreateMutexA(void*, int, void*);
extern "C" __declspec(dllimport) void* __stdcall OpenMutexA(int, int, void*);

void* CacheDrive_Impl_ctor(Object* apArg1, void* apArg2, Object2* apArg3, int apArg4)
{
    apArg1->m50 = 0;
    BSThread_ctor(apArg1, apArg2, apArg3, apArg4);
    apArg1->m0 = DAT_142e13de0;
    apArg1->m58 = apArg2;
    apArg1->m60 = CreateSemaphoreA(0, 0, 0 + 1, 0);
    apArg1->m68 = apArg3->m0;
    if (apArg3->m0 != 0)
    {
        _InterlockedIncrement((long*)&apArg3->m0->m8);
    }
    apArg1->m70 = 0;
    apArg1->m74 = apArg4;
    apArg1->m78 = 0;
    void* value6;
    if (BSResource_CachePauseEvent_uiCount == 0)
    {
        value6 = CreateEventA(0, 0, 0, "CachePause");
    }
    else
    {
        value6 = OpenEventA(0, 0, "CachePause");
    }
    apArg1->m80 = value6;
    ++BSResource_CachePauseEvent_uiCount;
    void* value9;
    if (BSResource_PauseBlockMutex_uiCount == 0)
    {
        value9 = CreateMutexA(0, 0, "CacheBlock");
    }
    else
    {
        value9 = OpenMutexA(0, 0, "CacheBlock");
    }
    apArg1->m88 = value9;
    ++BSResource_PauseBlockMutex_uiCount;
    apArg1->m90 = 0;
    apArg1->m94 = 0;
    return apArg1;
}
}   // namespace f4m_141b8b470

// @f4 0x141b8b570
// BSResource::PauseBlockMutex::PauseBlockMutex   bsresourcecachedrive.cpp:301
namespace f4m_141b8b580 {
extern "C" __declspec(dllimport) void* __stdcall CreateMutexA(void* lpMutexAttributes, int bInitialOwner, const char* lpName);
extern "C" __declspec(dllimport) void* __stdcall OpenMutexA(uint32_t dwDesiredAccess, int bInheritHandle, const char* lpName);
extern "C" int BSResource_PauseBlockMutex_uiCount;

struct Cls_141b8b580 {
    void* handle;
};

extern "C" Cls_141b8b580* BSResource_PauseBlockMutex_ctor(Cls_141b8b580* self)
{
    if (BSResource_PauseBlockMutex_uiCount == 0) {
        self->handle = CreateMutexA(nullptr, 0, "CacheBlock");
    } else {
        self->handle = OpenMutexA(0, 0, "CacheBlock");
    }
    ++BSResource_PauseBlockMutex_uiCount;
    return self;
}
}   // namespace f4m_141b8b580

// @f4 0x141b8b610
// BSResource::CacheDrive::ValidateContext::ValidateContext   bsresourcecachedrive.cpp:49
namespace f4m_141b8b620 {
uint64_t CacheDrive_Task_AccumulateTotals(uint64_t, uint64_t);

uint64_t CacheDrive_ValidateContext_ctor(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = arg2;
    *reinterpret_cast<uint64_t*>(arg1 + 0x28) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = static_cast<uint64_t>(static_cast<uint32_t>(arg4));
    *reinterpret_cast<uint8_t*>(arg1 + 0x38) = static_cast<uint8_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x3c) = 0;
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg3);
    CacheDrive_Task_AccumulateTotals(value6, arg1 + 0x28);
    return arg1;
}
}   // namespace f4m_141b8b620

// @f4 0x141b8b650
// BSTArray<BSTEventSink<BSResource::CacheEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<BSResource::CacheEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141b8b660 {
struct BSTEventSinkBSResource_CacheEvent;  // BSTEventSink<BSResource::CacheEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSResource::CacheEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_CacheEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSResource_CacheEventPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_141b8b660

// @f4 0x141b8b690
// BSTArray<BSTSmartPointer<BSResource::CacheDrive::Op,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::~BSTArray<BSTSmartPointer<BSResource::CacheDrive::Op,BSTSmartPointerIntrusiveRefCount>,BST   bstarray.inl:155
namespace f4m_141b8b6a0 {
// A counted reference whose first virtual slot destroys it.  src: RTTI (vtable)
struct RefObj {
    virtual void Release(int freeMemory) = 0;
    volatile long refCount;                       // +0x08
};

// Holder of an array of counted references, beginning with its heap allocator.  src: RTTI
struct Target : BSTArrayHeapAllocator {
    uint32_t size;                                // +0x10
    uint32_t reserved;                            // +0x14
};

void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_dtor(void*);

// Destroys the held references and frees the backing block.  src: RTTI
void BSTArray_dtor_2(Target* self) {
    RefObj** items = (RefObj**)self->data;
    if (items) {
        uint32_t n = self->size;
        if (n) {
            RefObj** p = items;
            for (size_t i = 0; i < n; ++i) {
                RefObj* obj = *p;
                if (obj && _InterlockedDecrement(&obj->refCount) == 0)
                    obj->Release(1);
                ++p;
            }
        }
        self->Deallocate();
        self->size = 0;
    }
    BSTArrayBase_dtor(&self->size);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_141b8b6a0

// @f4 0x141b8b750
// BSTEventSource<BSResource::CacheEvent>::~BSTEventSource<BSResource::CacheEvent>
namespace f4m_141b8b760 {
void BSTArrayBase_dtor(BSTArrayBase* base) throw();
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator) throw();

// A BSTArray<T, BSTArrayHeapAllocator> as its destructor sees it.  src: reasoned name (BSTArray layout from BSTArray.h)
struct HeapArray {
    ~HeapArray() throw()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A static object holding three heap arrays; its exit-time destructor calls this.  src: reasoned name
struct HeapArrayTriple {
    ~HeapArrayTriple();

    void* owner;
    HeapArray first;
    HeapArray second;
    HeapArray third;
};

// src: reasoned name (destroys the three arrays in reverse order)
HeapArrayTriple::~HeapArrayTriple()
{
}
}   // namespace f4m_141b8b760

// @f4 0x141b8b8d0
// BSResource::CacheDrive::CacheContext::~CacheContext   bsresourcecachedrive.cpp:446
namespace f4m_141b8b8e0 {
// Windows imports from kernel32; the unpacked SDK has no Windows.h.
extern "C" __declspec(dllimport) int __stdcall VirtualFree(void* address, size_t size, unsigned long freeType);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);

// Live-object counters.  src: reasoned
extern volatile long BSResource_PauseBlockMutex_uiCount;
extern volatile long BSResource_CachePauseEvent_uiCount;

// Pointee with its vtable pointer at +0 and an atomic reference count at +8.
// src: reasoned
class RefObject {
public:
    virtual ~RefObject();
    volatile long refCount;   // +0x08
};

// Stand-in for the resource being torn down.  src: reasoned
class Resource {
public:
    uint64_t    unk00;     // +0x00
    uint64_t    unk08;     // +0x08
    void*       mapped;    // +0x10
    uint64_t    unk18;     // +0x18
    RefObject*  object;    // +0x20
    uint64_t    unk28;     // +0x28
    uint64_t    unk30;     // +0x30
    void*       handle38;  // +0x38
    void*       handle40;  // +0x40
};

void CacheDrive_CacheContext_dtor(Resource* self)
{
    if (self->mapped != nullptr) {
        VirtualFree(self->mapped, 0, 0x8000);
    }
    --BSResource_PauseBlockMutex_uiCount;
    CloseHandle(self->handle40);
    --BSResource_CachePauseEvent_uiCount;
    CloseHandle(self->handle38);
    RefObject* obj = self->object;
    if (obj != nullptr && _InterlockedDecrement(&obj->refCount) == 0) {
        delete obj;
    }
}
}   // namespace f4m_141b8b8e0

// @f4 0x141b8b960
// BSResource::CacheDrive::Impl::~Impl   bsresourcecachedrive.cpp:538
namespace f4m_141b8b970 {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);

struct CacheDriveDispatch;
extern const CacheDriveDispatch DAT_142e13de0;
extern uint32_t BSResource_CachePauseEvent_uiCount;
extern uint32_t BSResource_PauseBlockMutex_uiCount;

struct CacheResource
{
    virtual ~CacheResource();
    volatile long references;
};

struct CacheDrive
{
    const CacheDriveDispatch* dispatch;
    uint8_t threadState[0x58];
    void* threadHandle;
    CacheResource* resource;
    uintptr_t queueState;
    uintptr_t ioState;
    void* readyEvent;
    void* completionEvent;
};

void BSThread_dtor(CacheDrive* drive);

void CacheDrive_Impl_dtor(CacheDrive* drive)
{
    drive->dispatch = &DAT_142e13de0;
    --BSResource_PauseBlockMutex_uiCount;
    CloseHandle(drive->completionEvent);
    --BSResource_CachePauseEvent_uiCount;
    CloseHandle(drive->readyEvent);

    CacheResource* resource = drive->resource;
    if (resource && !_InterlockedDecrement(&resource->references))
        delete resource;

    CloseHandle(drive->threadHandle);
    BSThread_dtor(drive);
}
}   // namespace f4m_141b8b970

// @f4 0x141b8ba50
// BSTSmartPointer<BSResource::CacheDrive::Impl,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_141b8ba60 {
// A reference-counted object with a virtual destructor; the count lives at +0x50.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    char unknown008[0x48];
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* BSTSmartPointer_op_assign(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_op_assign(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace f4m_141b8ba60

// @f4 0x141b8ba90
// BSTSmartPointer<BSResource::CacheDrive::Op,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_141b8baa0 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* BSTSmartPointer_op_assign_2(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_op_assign_2(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace f4m_141b8baa0

// @f4 0x141b8bb90
// BSResource::CleanFilesFunctor::operator()   bsresourcecachedrive.cpp:1465
namespace f4m_141b8bba0 {
// One element of the container.
struct Element
{
    void* vtable;             // 0x00
    unsigned char pad08[0x18];
};

// The container of elements.
struct Container
{
    unsigned char pad20[0x20];
    Element* data;            // 0x20
    uint32_t count;           // 0x28
};

// The object that holds the container pointer.
struct Holder
{
    Container* container;     // 0x00
};

// Calls the element method for each element.
extern "C" void BSResource_CleanFilesFunctor_op_call(Holder* holder, void* argument)
{
    uint32_t count = holder->container->count;
    for (uint32_t i = 0; i < count; ++i)
    {
        Container* container = holder->container;
        Element* element = (i < container->count) ? &container->data[i] : 0;
        void** vtable = *(void***)element;
        reinterpret_cast<void(__fastcall*)(Element*, void*)>(vtable[8])(element, argument);
    }
}
}   // namespace f4m_141b8bba0

// @f4 0x141b8bc20
// BSTSmartPointer<BSResource::CacheDrive::Op,BSTSmartPointerIntrusiveRefCount>::`scalar deleting destructor'
namespace f4m_141b8bc30 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTSmartPointer_scalar_deleting_destructor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*, uint32_t);
        reinterpret_cast<ReleaseFn*>(ref[0])[0](ref, 1);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141b8bc30

// @f4 0x141b8bc90
// BSResource::CacheDrive::`scalar deleting destructor'
namespace f4m_141b8bca0 {
struct CacheDriveState_141b8bca0;

extern "C" {
extern const void* const DAT_142e13d48[];
extern const void* const DAT_142c5bb68[];
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;
extern void (*DAT_142c5bb78)(CacheDriveState_141b8bca0* object);
void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, CacheDriveState_141b8bca0* object, int mode);
}

struct DeletingHandle_141b8bca0
{
    virtual ~DeletingHandle_141b8bca0();

    uint64_t unk08;             
    uint64_t unk10;             
    uint64_t unk18;             
    uint64_t unk20;             
    uint64_t unk28;             
    uint64_t unk30;             
    uint64_t unk38;             
    uint64_t unk40;             
    uint64_t unk48;             
    long refCount;              
};

struct CacheDriveState_141b8bca0
{
    const void* const* vtable;                   
    bool flag;                                   
    DeletingHandle_141b8bca0* handle;            
};

void* BSResource_CacheDrive_scalar_deleting_destructor(CacheDriveState_141b8bca0* object, uint32_t flags)
{
    object->vtable = DAT_142e13d48;

    DeletingHandle_141b8bca0* handle = object->handle;
    if (handle && _InterlockedDecrement(&handle->refCount) == 0)
        delete handle;

    bool flag = object->flag;
    object->vtable = DAT_142c5bb68;
    if (flag)
        DAT_142c5bb78(object);

    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_141b8bca0

// @f4 0x141b8bd20
// BSResource::ICacheDriveOp::`scalar deleting destructor'
namespace f4m_141b8bd30 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AVICacheDriveOp@BSResource@@)
namespace BSResource {
    class ICacheDriveOp : public BSIntrusiveRefCounted {
    public:
        virtual ~ICacheDriveOp() {}
    };
}

// src: RTTI (slot 0 of BSResource::ICacheDriveOp's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSResource::ICacheDriveOp* object, unsigned int flags)
{
    object->BSResource::ICacheDriveOp::~ICacheDriveOp();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141b8bd30

// @f4 0x141b8bd70
// BSResource::CacheDrive::Impl::`scalar deleting destructor'
namespace f4m_141b8bd80 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void CacheDrive_Impl_dtor(void*, int);

void* CacheDrive_Impl_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    CacheDrive_Impl_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141b8bd80

// @f4 0x141b8bdd0
// BSResource::CacheDrive::Task::`scalar deleting destructor'
namespace f4m_141b8bde0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142e13cf8[];
void BSTArray_dtor_2(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* CacheDrive_Task_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[0] = DAT_142e13cf8;
    BSTArray_dtor_2(reinterpret_cast<uint8_t*>(self) + 16);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141b8bde0

// @f4 0x141b8be50
// BSTArray<BSTSmartPointer<BSResource::CacheDrive::Op,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_141b8be60 {
struct Counted {
    uint64_t field_00;
    uint32_t refCount;
};

struct CountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t BSTArray_Add(CountedArray* array, Counted** value) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        Counted** slot = &static_cast<Counted**>(array->allocator.data)[index];
        if (slot) {
            *slot = *value;
            if (*value) {
                _InterlockedIncrement(reinterpret_cast<long*>(&(*value)->refCount));
            }
        }
    }
    return index;
}
}   // namespace f4m_141b8be60

// @f4 0x141b8bec0
// BSTArray<BSTSmartPointer<BSResource::CacheDrive::Op,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141b8bed0 {
struct BSTSmartPointerBSResource_CacheDrive_OpBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<BSResource::CacheDrive::Op,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<BSResource::CacheDrive::Op,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerBSResource_CacheDrive_OpBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerBSResource_CacheDrive_OpBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<BSResource::CacheDrive::Op,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_141b8bed0

// @f4 0x141b8bf00
// BSResource::CacheDrive::ValidateContext::AllocatePartition   bsresourcecachedrive.cpp:62
namespace f4m_141b8bf10 {
namespace BSResource {
	class LooseFileLocation;
	class CacheDrive;

	class CacheDrive {
	public:
		struct ValidateContext {
			unsigned __int64 uiPartitionFreeSpace[2];
			LooseFileLocation* pPartitionsA[2];
			CacheDrive& rCacheDrive;
			unsigned __int64 uiTotalSize;
			unsigned __int64 uiInitialTargetPriority;
			bool bFullyCached;
			unsigned int uiNumPartitions;

			LooseFileLocation* AllocatePartition(unsigned __int64 auiSize);
		};
	};

	// src: PC_PDB_2019 0x141b8bf10
	LooseFileLocation* CacheDrive::ValidateContext::AllocatePartition(unsigned __int64 auiSize)
	{
		unsigned __int64 uiBestSize = (unsigned __int64)-1;
		unsigned __int64 uiBestIndex = (unsigned __int64)-1;
		LooseFileLocation* pResult = 0;
		for (unsigned int i = 0; i < uiNumPartitions; ++i) {
			if (uiPartitionFreeSpace[i] >= auiSize && uiPartitionFreeSpace[i] < uiBestSize) {
				uiBestSize = uiPartitionFreeSpace[i];
				uiBestIndex = i;
			}
		}
		if (uiBestIndex != (unsigned __int64)-1) {
			uiPartitionFreeSpace[uiBestIndex] -= auiSize;
			pResult = pPartitionsA[uiBestIndex];
		}
		return pResult;
	}
}
}   // namespace f4m_141b8bf10

// @f4 0x141b8bfe0
// BSResource::CacheDrive::Impl::Begin   bsresourcecachedrive.cpp:542
namespace f4m_141b8bff0 {
extern "C" void BSThread_Initialize(void* self, uint32_t size, const char* name);

struct FUN_141b8bff0_Struct {
    uint64_t unk00[13];
    void* unk68;
    uint32_t unk70;
    uint32_t unk74;
    uint64_t unk78;
};

extern "C" void CacheDrive_Impl_Begin(FUN_141b8bff0_Struct* self)
{
    BSThread_Initialize(self, 0x4000, "BSResource::CacheDrive thread");
    uint32_t id = self->unk74;
    if (id != 0xFFFFFFFF) {
        void* obj = self->unk68;
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef void (*Func)(void*, uint32_t, void*);
        Func fn = reinterpret_cast<Func>(vtable[1]);
        fn(obj, id, &self->unk78);
    }
}
}   // namespace f4m_141b8bff0

// @f4 0x141b8c030
// BSTArray<BSTEventSink<BSResource::CacheEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141b8c040 {
struct BSTEventSinkBSResource_CacheEvent;  // BSTEventSink<BSResource::CacheEvent>

// BSTArray<BSTEventSink<BSResource::CacheEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSResource_CacheEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSResource_CacheEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141b8c040

// @f4 0x141b8c060
// BSTArray<BSTSmartPointer<BSResource::CacheDrive::Op,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141b8c070 {
struct RefCountedObject {
    virtual void DeleteThis(uint32_t flags);
    uint32_t refCount;
};

struct RefCountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_Clear(RefCountedArray* array, bool freeMemory)
{
    if (array->allocator.data) {
        uint32_t count = array->base.size;
        if (count != 0) {
            size_t remaining = count;
            RefCountedObject** entry = static_cast<RefCountedObject**>(array->allocator.data);
            do {
                RefCountedObject* object = *entry;
                if (object && _InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0) {
                    object->DeleteThis(1);
                }
                ++entry;
            } while (--remaining != 0);
        }
        if (freeMemory) {
            array->allocator.Deallocate();
        }
        array->base.size = 0;
    }
}
}   // namespace f4m_141b8c070

// @f4 0x141b8c160
// BSTArray<BSTSmartPointer<BSResource::CacheDrive::Op,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_141b8c170 {
class NiRefObject
{
public:
    virtual ~NiRefObject();

    volatile long refCount;  // 08

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }
};

struct RefObjectPtrArray_141b8c170
{
    NiRefObject** data;  // 00
};

void BSTArray_DestructItems(RefObjectPtrArray_141b8c170* a_array, uint32_t a_start, uint32_t a_count)
{
    NiRefObject** iter = a_array->data + a_start;
    for (uint32_t i = 0; i < a_count; ++i) {
        NiRefObject* object = iter[i];
        if (object) {
            object->DecRefCount();
        }
    }
}
}   // namespace f4m_141b8c170

// @f4 0x141b8c1b0
// BSResource::CacheDrive::Impl::Exit   bsresourcecachedrive.cpp:599
namespace f4m_141b8c1c0 {
extern "C" void CacheDrive_Impl_Resume(void* self);
extern "C" void BSThread_Close(void* self);
extern "C" void* imp_WaitForSingleObject;

struct Cls_141b8c1c0 {
    uint8_t unk00[0x60];
    void* handle;
    uint8_t* unk68;
};

extern "C" void CacheDrive_Impl_Exit(Cls_141b8c1c0* self)
{
    CacheDrive_Impl_Resume(self);
    if (self->unk68 != nullptr) {
        self->unk68[0x38] = 1;
    }
    reinterpret_cast<void(__stdcall*)(void*, uint32_t)>(imp_WaitForSingleObject)(self->handle, 0xFFFFFFFFU);
    BSThread_Close(self);
}
}   // namespace f4m_141b8c1c0

// @f4 0x141b8c210
// BSResource::CacheDrive::ValidateContext::InitPartitionInfo   bsresourcecachedrive.cpp:109
namespace f4m_141b8c220 {
namespace BSResource
{

// src: RTTI. The leading fields of the resource locations are inferred.
class Location
{
public:
    virtual ~Location();

protected:
    Location* nextLocation;
};

// src: RTTI.
class LooseFileLocation : public Location
{
public:
    bool GetLocationFreeSpace(uint64_t& uiout) const; // src: PC_PDB_2019 0x141b8f500

private:
    const char* rootPath;   // src: reasoned name for the filesystem root
    const char* pathPrefix; // src: reasoned name for the location prefix
};

// src: RTTI.
class CacheDrive : public Location
{
public:
    void FlushCache(); // src: PC_PDB_2019 0x141b8f5f0

    // src: PC_PDB_2019 0x141b8c220
    struct ValidateContext
    {
        uint64_t uiPartitionFreeSpace[2];
        LooseFileLocation* pPartitionsA[2];
        CacheDrive& rCacheDrive;
        uint64_t uiTotalSize;
        uint64_t uiInitialTargetPriority;
        bool bFullyCached;
        unsigned int uiNumPartitions;

    private:
        void InitPartitionInfo();
    };

private:
    class Impl; // src: RTTI.
    class Task; // src: RTTI.
    Impl* cacheImpl; // src: reasoned name for the cache implementation
    Task* activeTask; // src: reasoned name for the current cache task
    LooseFileLocation* partitions; // src: reasoned name for the contiguous partition locations
    unsigned int partitionCount; // src: reasoned name for the number of partition locations
};

// src: PC_PDB_2019 0x141b8c220
void CacheDrive::ValidateContext::InitPartitionInfo()
{
    rCacheDrive.FlushCache();

    const unsigned int capacity = sizeof(pPartitionsA) / sizeof(pPartitionsA[0]);
    CacheDrive& drive = rCacheDrive;
    unsigned int count = drive.partitionCount;
    count = count > capacity ? capacity : count;

    if (count != 0)
    {
        LooseFileLocation* partition = drive.partitions;
        LooseFileLocation** destination = pPartitionsA;
        unsigned int remaining = count;
        do
        {
            *destination = partition;
            ++partition;
            ++destination;
        } while (--remaining != 0);
    }

    uiNumPartitions = count;

    LooseFileLocation* const* partitions = pPartitionsA;
    uint64_t* freeSpace = uiPartitionFreeSpace;
    int index = 0;
    while (count-- != 0)
    {
        uint64_t uiout = 0;
        partitions[index]->GetLocationFreeSpace(uiout);
        *freeSpace++ = uiout;
        ++index;
    }
}

} // namespace BSResource
}   // namespace f4m_141b8c220

// @f4 0x141b8c2b0
// BSTArray<BSTSmartPointer<BSResource::CacheDrive::Op,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_141b8c2c0 {
struct BSTSmartPointerBSResource_CacheDrive_OpBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<BSResource::CacheDrive::Op,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<BSResource::CacheDrive::Op,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerBSResource_CacheDrive_OpBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTSmartPointerBSResource_CacheDrive_OpBSTSmartPointerIntrusiveRefCountArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(BSTSmartPointer<BSResource::CacheDrive::Op,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_141b8c2c0

// @f4 0x141b8c2e0
// BSTEventSource<BSResource::CacheEvent>::Notify   bstevent.h:207
namespace f4m_141b8c2f0 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141b8c2f0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown141b8c2f0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent141b8c2f0;
class Unknown141b8c2f0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink141b8c2f0 {
public:
    virtual ~UnknownSink141b8c2f0();
    virtual int ProcessEvent(const UnknownEvent141b8c2f0* event, Unknown141b8c2f0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown141b8c2f0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink141b8c2f0*> sinks;
    BSTArray<UnknownSink141b8c2f0*> pendingRegisters;
    BSTArray<UnknownSink141b8c2f0*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent141b8c2f0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown141b8c2f0::BSTEventSource_Notify(const UnknownEvent141b8c2f0* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_141b8c2f0

// @f4 0x141b8c640
// BSResource::CacheDrive::Impl::Pause   bsresourcecachedrive.cpp:558
namespace f4m_141b8c650 {
// src: PC_PDB_2019 0x141b8c650

// Win32 entry points the engine calls directly.
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* hHandle, unsigned long dwMilliseconds);

// The engine's thread base class. Pause only reads the owning thread's id at +0x40.
class BSThread
{
public:
    virtual unsigned int ThreadProc();
    virtual ~BSThread();

    void* pThread;                     // 0x08
    char threadState[0x30];            // 0x10
    unsigned int uiThreadId;           // 0x40
    unsigned int uiThreadState;        // 0x44
    void* pThreadParam;                // 0x48
};

// The engine's intrusive reference count, a base of Impl at +0x50.
class BSIntrusiveRefCounted
{
public:
    volatile unsigned int uiRefCount;  // 0x00
};

namespace BSResource
{
    class CacheDrive
    {
    public:
        class Impl;
    };

    // A semaphore the thread waits on to leave.
    class BSSemaphore
    {
    public:
        void* hSemaphore;              // 0x00
    };

    // The event that announces a pause.
    class CachePauseEvent
    {
    public:
        void* hEvent;                  // 0x00
    };

    // The mutex a blocking pause waits on.
    class PauseBlockMutex
    {
    public:
        void Wait() { WaitForSingleObject(hMutex, 0xFFFFFFFF); }

        void* hMutex;                  // 0x00
    };

    class CacheDrive::Impl : public BSThread, public BSIntrusiveRefCounted
    {
    public:
        void Pause(bool abBlocking);

        BSResource::CacheDrive& rOwner;        // 0x58
        BSSemaphore ExitSema;                  // 0x60
        void* spTask;                          // 0x68  BSTSmartPointer<CacheDrive::Task, ...>
        volatile unsigned int uiState;         // 0x70
        unsigned int uiInitialTargetPriority;  // 0x74
        unsigned int uiCurrentPriority;        // 0x78
        CachePauseEvent PauseEvent;            // 0x80
        PauseBlockMutex BlockingMutex;         // 0x88
        volatile long uiPauseFlags;            // 0x90
        bool bBlocked;                         // 0x94
    };

    void CacheDrive::Impl::Pause(bool abBlocking)
    {
        if (GetCurrentThreadId() == uiThreadId)
            return;

        // Request a pause: set the pause bit in the flag word.
        for (;;)
        {
            const long oldFlags = uiPauseFlags;
            if (_InterlockedCompareExchange(&uiPauseFlags, oldFlags | 1, oldFlags) == oldFlags)
                break;
        }

        if (abBlocking && !bBlocked)
        {
            bBlocked = true;
            BlockingMutex.Wait();
        }
    }
}
}   // namespace f4m_141b8c650

// @f4 0x141b8c730
// BSResource::AsyncFunctor::Read   bsresourcecachedrive.cpp:1129
namespace f4m_141b8c740 {
class File {
public:
    virtual void s0() {}
    virtual void s1() {}
    virtual void s2() {}
    virtual void s3() {}
    virtual void s4() {}
    virtual void s5() {}
    virtual int32_t ReadAt(void* buffer, uint64_t size, uint64_t position) { return 0; }
    virtual void s7() {}
    virtual void s8() {}
    virtual void s9() {}
    virtual void s10() {}
    virtual int32_t Finish(uint64_t* read, bool wait) { return 0; }
    uint32_t unk08;
    uint32_t flags;
};
struct Stream {
    int32_t BSResource_AsyncFunctor_Read(void* buffer, uint64_t size, uint64_t* read);
    File* file;
    uint64_t unk08;
    uint64_t position;
};

// src: PC_PDB_2019 0x141b8c740
int32_t Stream::BSResource_AsyncFunctor_Read(void* buffer, uint64_t size, uint64_t* read) {
    int32_t result;
    if (file->flags & 1) {
        result = 8;
    } else {
        result = file->ReadAt(buffer, size, position);
    }
    *read = 0;
    if (result == 0) {
        int32_t fin = file->Finish(read, true);
        if (fin == 0) {
            position += *read;
        } else {
            *read = 0;
        }
        result = fin;
    }
    return result;
}
}   // namespace f4m_141b8c740

// @f4 0x141b8c800
// BSTArray<BSTSmartPointer<BSResource::CacheDrive::Op,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::Remove   bstarray.inl:1040
namespace f4m_141b8c810 {
struct RefCounted {
    virtual void* Destroy(uint32_t flags) = 0;
    uint32_t refCount;
};

struct RefArray {
    RefCounted** data;
    uint32_t capacity;
    uint32_t pad_0c;
    BSTArrayBase base;
};

static inline void Release(RefCounted* object)
{
    if (object && _InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0)
        object->Destroy(1);
}

// Removes a run of reference-counted elements from an array, releasing them.
void BSTArray_Remove(RefArray* array, uint32_t index, uint32_t count)
{
    if (count == array->base.size) {
        RefCounted** item = array->data;
        if (item) {
            if (array->base.size != 0) {
                for (uint64_t remaining = array->base.size; remaining != 0; ++item, --remaining)
                    Release(*item);
            }
            array->base.size = 0;
        }
    } else {
        RefCounted** item = array->data + index;
        if (count != 0) {
            for (uint64_t remaining = count; remaining != 0; ++item, --remaining)
                Release(*item);
        }
        array->base.MoveItems(array->data, index, index + count, array->base.size - index - count, 8);
        array->base.size -= count;
    }
}
}   // namespace f4m_141b8c810

// @f4 0x141b8c8f0
// BSTArray<BSTSmartPointer<BSResource::CacheDrive::Op,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::RemoveAt   bstarray.inl:1076
namespace f4m_141b8c900 {
namespace BSResource {
namespace CacheDrive {
class Op;
}
}

struct BSTSmartPointerIntrusiveRefCount;

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* object;
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019
    void Remove(uint32_t index, uint32_t count);

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x141b8c900
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<BSTSmartPointer<BSResource::CacheDrive::Op, BSTSmartPointerIntrusiveRefCount> > BSTArray<BSTSmartPointer<BSResource::CacheDrive::Op, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BSTSmartPointer<BSResource::CacheDrive::Op, BSTSmartPointerIntrusiveRefCount> >);
}   // namespace f4m_141b8c900

// @f4 0x141b8c960
// BSResource::CacheDrive::Impl::Resume   bsresourcecachedrive.cpp:579
namespace f4m_141b8c970 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* handle);
extern "C" __declspec(dllimport) int __stdcall ReleaseMutex(void* handle);

struct Cls_141b8c970 {
    uint8_t unk00[0x40];
    uint32_t unk40;
    uint8_t unk44[0x3c];
    void* unk80;
    void* unk88;
    volatile long unk90;
    uint8_t unk94;
};

extern "C" void CacheDrive_Impl_Resume(Cls_141b8c970* self)
{
    if (GetCurrentThreadId() == self->unk40) {
        return;
    }
    long eax;
    long ecx;
    do {
        eax = self->unk90;
        ecx = eax & 0xfffffffeL;
    } while (_InterlockedCompareExchange(&self->unk90, ecx, eax) != eax);
    SetEvent(self->unk80);
    if (self->unk94 != 0) {
        ReleaseMutex(self->unk88);
        self->unk94 = 0;
    }
}
}   // namespace f4m_141b8c970

// @f4 0x141b8ca70
// BSResource::CacheDrive::CacheContext::TestProgress   bsresourcecachedrive.cpp:458
namespace f4m_141b8ca80 {
extern "C" __declspec(dllimport) int __stdcall ReleaseMutex(void* mutex);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long milliseconds);

struct AtomicFlags
{
    volatile long value;

    void SetBits(long bits)
    {
        long oldValue;
        do
        {
            oldValue = value;
        } while (_InterlockedCompareExchange(&value, oldValue | bits, oldValue) != oldValue);
    }

    void ClearBits(long bits)
    {
        long oldValue;
        do
        {
            oldValue = value;
        } while (_InterlockedCompareExchange(&value, oldValue & ~bits, oldValue) != oldValue);
    }
};

struct SharedWaitState
{
    uint8_t unk00[0x38];
    void* wakeEvent;
    void* mutex;
    AtomicFlags* flags;

    void CacheDrive_CacheContext_TestProgress();
};

void SharedWaitState::CacheDrive_CacheContext_TestProgress()
{
    if (flags->value & 1)
    {
        flags->SetBits(2);
        ReleaseMutex(mutex);
        do
        {
            WaitForSingleObject(wakeEvent, 0xFFFFFFFF);
        } while (flags->value & 1);
        WaitForSingleObject(mutex, 0xFFFFFFFF);
        flags->ClearBits(2);
    }
}
}   // namespace f4m_141b8ca80

// @f4 0x141b8cb00
// BSResource::CacheDrive::Impl::ThreadProc   bsresourcecachedrive.cpp:610
namespace f4m_141b8cb10 {
extern "C" __declspec(dllimport) int __stdcall VirtualFree(void* lpAddress, unsigned __int64 dwSize, unsigned long dwFreeType);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* hSemaphore, long lReleaseCount, long* lpPreviousCount);

extern int BSResource_CachePauseEvent_uiCount;
extern int BSResource_PauseBlockMutex_uiCount;

class ScrapHeap {
public:
    static void SetMaxMemory(unsigned int auiMaxMemory);
};

class BSEventFlag {
public:
    ~BSEventFlag() {
        --BSResource_CachePauseEvent_uiCount;
        CloseHandle(hEvent);
    }
    void* hEvent;
};

class BSSemaphore {
public:
    ~BSSemaphore() {
        --BSResource_PauseBlockMutex_uiCount;
        CloseHandle(hSemaphore);
    }
    void Signal() { ReleaseSemaphore(hSemaphore, 1, 0); }
    void* hSemaphore;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Release(T& arObject) {
        if (_InterlockedDecrement(&arObject.uiRefCount) == 0)
            arObject.DeleteThis(1);
    }
};
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    ~BSTSmartPointer() {
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            pObject->DeleteThis(1);
    }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }
    T* pObject;
};

class BSThread {
public:
    virtual ~BSThread();
    virtual unsigned int ThreadProc();
    char pad08[0x48];
};

class BSIntrusiveRefCounted {
public:
    volatile unsigned int uiRefCount;
};

namespace BSResource {

class Location {
public:
    virtual ~Location();
};

void RegisterLocation(Location* apLocation, unsigned int auiPriority);

template <class F> void TraverseNameTextList(const char* apNameTextList, const F& arFunctor);

class CachePauseEvent {
public:
    void* pEvent;
};
class PauseBlockMutex {
public:
    void* pMutex;
};

class CacheDrive;

struct CleanFilesFunctor {
    CleanFilesFunctor(CacheDrive& arDrive) : rDrive(arDrive) {}
    CacheDrive& rDrive;
};

class CacheDrive : public Location {
public:
    struct ValidateContext;
    class Impl;

    class Task {
    public:
        virtual void DeleteThis(unsigned int auiFlags);
        virtual void Unk01();
        virtual void Unk02();
        virtual void Unk03();
        virtual void Unk04();
        virtual void Unk05();
        virtual void Unk06();
        virtual void Finish();

        void AccumulateTotals(unsigned __int64& arRunningTotal);
        bool ValidateFiles(ValidateContext& arCtx);
        bool ValidateSpace(ValidateContext& arCtx);
        void Complete() {
            if (!bFinished) {
                Finish();
                bFinished = true;
            }
        }

        volatile long uiRefCount;
        char pad0C[0x28 - 0x0c];
        const char* pNameTextList;
        char pad30[0x39 - 0x30];
        bool bFinished;
    };

    struct ValidateContext {
        ValidateContext(CacheDrive& arDrive, unsigned int auiTargetPriority)
            : rDrive(arDrive), uiTotalSize(0), uiTargetPriority(auiTargetPriority), bRegister(false), uiFiles(0) {}
        char PartitionInfo[0x20];
        CacheDrive& rDrive;
        unsigned __int64 uiTotalSize;
        unsigned __int64 uiTargetPriority;
        bool bRegister;
        unsigned int uiFiles;
    private:
        void InitPartitionInfo();
        friend class Impl;
    };

    class CacheContext {
    public:
        CacheContext(CacheDrive& arDrive, volatile unsigned int& aruiPauseFlags, const BSTSmartPointer<Task, BSTSmartPointerIntrusiveRefCount>& arspTask, unsigned int auiInitialTargetPriority, unsigned int& aruiCurrentPriority);
        ~CacheContext() {
            if (pBuffer)
                VirtualFree(pBuffer, 0, 0x8000);
        }
        char pad00[0x10];
        void* pBuffer;
        char pad18[0x08];
        BSTSmartPointer<Task, BSTSmartPointerIntrusiveRefCount> spTask;
        char pad28[0x10];
        BSEventFlag WorkEvent;
        BSSemaphore WorkSema;
    };

    class Impl : public BSThread, public BSIntrusiveRefCounted {
    public:
        virtual unsigned int ThreadProc();

        CacheDrive& rOwner;
        BSSemaphore ExitSema;
        BSTSmartPointer<Task, BSTSmartPointerIntrusiveRefCount> spTask;
        volatile unsigned int uiState;
        unsigned int uiInitialTargetPriority;
        unsigned int uiCurrentPriority;
        CachePauseEvent PauseEvent;
        PauseBlockMutex BlockingMutex;
        volatile unsigned int uiPauseFlags;
        bool bBlocked;
    };

private:
    bool GetShouldValidate(unsigned __int64);
    friend class Impl;
};

}

extern void BSResource_CacheDrive_PostValidate(BSResource::CacheDrive* self, unsigned __int64 auiTotal);

namespace BSResource {

// src: PC_PDB_2019 0x141b8cb10
unsigned int CacheDrive::Impl::ThreadProc()
{
    ScrapHeap::SetMaxMemory(0x200000);
    if (spTask) {
        ValidateContext ctx(rOwner, uiInitialTargetPriority);
        spTask->AccumulateTotals(ctx.uiTotalSize);
        CacheDrive& rdrive = ctx.rDrive;
        if (rdrive.GetShouldValidate(ctx.uiTotalSize)) {
            if (spTask->pNameTextList)
                TraverseNameTextList(spTask->pNameTextList, CleanFilesFunctor(rdrive));
            bool bvalid = spTask->ValidateFiles(ctx);
            if (bvalid) {
                ctx.InitPartitionInfo();
                bvalid = spTask->ValidateSpace(ctx);
            }
            BSResource_CacheDrive_PostValidate(&ctx.rDrive, ctx.uiTotalSize);
            if (bvalid || ctx.bRegister) {
                if (bvalid) {
                    CacheContext ctx2(rOwner, uiPauseFlags, spTask, uiInitialTargetPriority, uiCurrentPriority);
                }
                RegisterLocation(&rOwner, 0);
            }
        }
        spTask->Complete();
    }
    uiState = 4;
    ExitSema.Signal();
    return 0;
}

}
}   // namespace f4m_141b8cb10

// @f4 0x141b8cce0
// BSResource::CacheDrive::ValidateContext::ValidateTask   bsresourcecachedrive.cpp:93
namespace f4m_141b8ccf0 {
// Detaches this node from the given owner: forwards the node's handle to the owner's helper when it has one, and when
// the owner accepts the removal, clears the node's state and unlinks it.

struct NodeHelper
{
	void BSResource_TraverseNameTextList(const uint64_t& a_handle);
};

struct NodeOwner;

struct Node
{
	void CacheDrive_ValidateContext_InitPartitionInfo();
	void CacheDrive_ValidateContext_ValidateTask(NodeOwner** a_owner);

	uint64_t unk00;   // 00
	uint64_t unk08;   // 08
	uint64_t unk10;   // 10
	uint64_t unk18;   // 18
	uint64_t handle;  // 20
};

struct NodeOwner
{
	bool CacheDrive_Task_ValidateFiles(Node* a_node);
	void CacheDrive_Task_ValidateSpace(Node* a_node);

	uint64_t unk00;        // 00
	uint64_t unk08;        // 08
	uint64_t unk10;        // 10
	uint64_t unk18;        // 18
	uint64_t unk20;        // 20
	NodeHelper* helper;    // 28
};

void Node::CacheDrive_ValidateContext_ValidateTask(NodeOwner** a_owner)
{
	NodeHelper* helper = (*a_owner)->helper;
	if (helper) {
		uint64_t copy = handle;
		helper->BSResource_TraverseNameTextList(copy);
	}
	if ((*a_owner)->CacheDrive_Task_ValidateFiles(this)) {
		CacheDrive_ValidateContext_InitPartitionInfo();
		(*a_owner)->CacheDrive_Task_ValidateSpace(this);
	}
}
}   // namespace f4m_141b8ccf0

// @f4 0x141b8cd40
// BSResource::AsyncFunctor::Wait   bsresourcecachedrive.cpp:1114
namespace f4m_141b8cd50 {
class StreamSource
{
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
    virtual void Unk0A();
    virtual int Read(uint64_t* size);
};

struct StreamCursor
{
    StreamSource* source;
    uint64_t unk08;
    uint64_t position;

    int Read(uint64_t* size);
};

// src: reasoned name (advances the cursor by the amount read, or reports zero on failure)
int StreamCursor::Read(uint64_t* size)
{
    int result = source->Read(size);
    if (result == 0)
        position += *size;
    else
        *size = 0;
    return result;
}
}   // namespace f4m_141b8cd50

// @f4 0x142aee5a0
// BSResource::`dynamic initializer for 'AllocNameC''   bsresourcecachedrive.cpp:29
namespace f4m_142aee5b0 {
class BSFixedString;

extern BSFixedString AllocNameC_f;
extern BSFixedString* BSFixedString_ctor_2(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void BSResource_destroy_AllocNameC();

// src: The initializer's string literal supplies the name.
void InitializeCacheBufferFixedString()
{
    BSFixedString_ctor_2(&AllocNameC_f, "CacheBuffer");
    atexit_f(BSResource_destroy_AllocNameC);
}
}   // namespace f4m_142aee5b0

// @f4 0x142aee5d0
// BSResource::`dynamic initializer for 'CacheEventSource''   bsresourcecachedrive.cpp:31
namespace f4m_142aee5e0 {
class BSTArrayHeapAllocator_FUN_141b10fd0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_FUN_141b10fd0() throw();
};

struct BSTArrayBase_FUN_141b10d00 : public BSTArrayBase
{
    BSTArrayBase_FUN_141b10d00() throw();
};

struct ArrayPair_142aee5e0
{
    BSTArrayHeapAllocator_FUN_141b10fd0 allocator;
    BSTArrayBase_FUN_141b10d00 base;
};

struct Container_142aee5e0
{
    union {
        volatile uint64_t word;
        BSSpinLock lock;        // 0x00
    };
    ArrayPair_142aee5e0 a;      // 0x08
    ArrayPair_142aee5e0 b;      // 0x20
    ArrayPair_142aee5e0 c;      // 0x38
    bool flag;                  // 0x50
};

extern Container_142aee5e0 BSResource_CacheEventSource;
void BSResource_destroy_CacheEventSource();
int atexit_f(void (*function)());

void BSResource_init_CacheEventSource()
{
    Container_142aee5e0* p = &BSResource_CacheEventSource;
    p->lock.lockCount = 0;
    (void)p->word;
    new (&p->a) ArrayPair_142aee5e0();
    new (&p->b) ArrayPair_142aee5e0();
    new (&p->c) ArrayPair_142aee5e0();
    p->flag = false;
    atexit_f(BSResource_destroy_CacheEventSource);
}
}   // namespace f4m_142aee5e0

// @f4 0x142bfdf50
// BSResource::`dynamic atexit destructor for 'AllocNameC''
namespace f4m_142bfdf60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AllocNameC_f;
void BSFixedString_dtor(void *object);

void BSResource_destroy_AllocNameC() { BSFixedString_dtor(&AllocNameC_f); }
}   // namespace f4m_142bfdf60

// @f4 0x142bfdf60
// BSResource::`dynamic atexit destructor for 'CacheEventSource''
namespace f4m_142bfdf70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSResource_CacheEventSource;
void BSTEventSource_dtor(void *object);

void BSResource_destroy_CacheEventSource() { BSTEventSource_dtor(&BSResource_CacheEventSource); }
}   // namespace f4m_142bfdf70
