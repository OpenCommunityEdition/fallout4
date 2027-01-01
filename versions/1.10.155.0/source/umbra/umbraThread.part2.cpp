#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include <new>
#include <process.h>

// @f4 0x14291bde0
// ??$callDestructor@VImpCriticalSection@Umbra@@@Umbra@@YAXPEAVImpCriticalSection@0@@Z
namespace f4m_14291bdf0 {
extern void (*imp_DeleteCriticalSection)(void);

void Umbra_callDestructor(void)
{
    imp_DeleteCriticalSection();
    return;
}
}   // namespace f4m_14291bdf0

// @f4 0x14291bdf0
// ??$callDestructor@VImpMutex@Umbra@@@Umbra@@YAXPEAVImpMutex@0@@Z
namespace f4m_14291be00 {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* apHandle);

int Umbra_callDestructor_2(void** apThis)
{
	return CloseHandle(*apThis);
}
}   // namespace f4m_14291be00

// @f4 0x14291be00
// ??$callDestructor@VImpThread@Umbra@@@Umbra@@YAXPEAVImpThread@0@@Z
namespace f4m_14291be10 {
class Allocator_14291be10 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Free(void* block);  // slot 2
};
struct Object_14291be10 {
    char pad00[0x28];
    Allocator_14291be10* allocator;  // 28
    CRITICAL_SECTION* lock;          // 30
};
void Umbra_ImpThread_waitToFinish(Object_14291be10* object, int32_t timeout);

// Waits for the object (Umbra_ImpThread_waitToFinish, no timeout), then destroys and frees its lock.
void Umbra_callDestructor_3(Object_14291be10* object)
{
    Umbra_ImpThread_waitToFinish(object, -1);
    if (object->lock) {
        DeleteCriticalSection(object->lock);
        object->allocator->Free(object->lock);
    }
}
}   // namespace f4m_14291be10

// @f4 0x14291be40
// ??$callDestructor@VThread@Umbra@@@Umbra@@YAXPEAVThread@0@@Z
namespace f4m_14291be50 {
extern "C" void Umbra_ImpThread_waitToFinish(void* self, uint32_t flags);
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void* cs);
extern "C" void* imp_DeleteCriticalSection;

struct Cls_14291be50 {
    void* unk00;
    void* unk08;
};

struct Node_14291be50 {
    uint8_t unk00[0x28];
    void* unk28;
    void* unk30;
};

extern "C" void Umbra_callDestructor_4(Cls_14291be50* self)
{
    Node_14291be50* node = static_cast<Node_14291be50*>(self->unk08);
    if (node != nullptr) {
        Umbra_ImpThread_waitToFinish(node, 0xFFFFFFFF);
        void* cs = node->unk30;
        if (cs != nullptr) {
            DeleteCriticalSection(cs);
            void* a = node->unk28;
            void* b = node->unk30;
            void** vt = *reinterpret_cast<void***>(a);
            reinterpret_cast<void(*)(void*, void*)>(vt[2])(a, b);
        }
        void* p = self->unk00;
        void* q = self->unk08;
        void** vt = *reinterpret_cast<void***>(p);
        reinterpret_cast<void(*)(void*, void*)>(vt[2])(p, q);
    }
}
}   // namespace f4m_14291be50

// @f4 0x14291bea0
// ??0CriticalSection@Umbra@@QEAA@PEAVAllocator@1@@Z
namespace f4m_14291beb0 {
namespace Umbra
{
class OutOfMemoryException
{
};

class Allocator
{
 public:
    virtual ~Allocator();
    virtual void* allocate(size_t size, const char* info);
    virtual void deallocate(void* memory);
};

Allocator* Umbra_getAllocator();

class CriticalSection
{
 public:
    CriticalSection(Allocator* allocator);

 private:
    struct Imp
    {
        CRITICAL_SECTION m_cs;
        int m_lockCount;
    };

    Allocator* m_allocator;
    Imp* m_imp;
};

// src: reasoned name (Umbra mutex-style wrapper: InitializeCriticalSection on memory from the Umbra allocator)
CriticalSection::CriticalSection(Allocator* allocator) : m_allocator(allocator)
{
    if (!m_allocator)
        m_allocator = Umbra_getAllocator();
    Imp* imp = (Imp*)m_allocator->allocate(sizeof(Imp), 0);
    if (!imp)
        throw OutOfMemoryException();
    InitializeCriticalSection(&imp->m_cs);
    imp->m_lockCount = 0;
    m_imp = imp;
}
}
}   // namespace f4m_14291beb0

// @f4 0x14291bf10
// ??0ImpCriticalSection@Umbra@@QEAA@XZ
namespace f4m_14291bf20 {
struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;  // 00
    long LockCount;  // 08
    long RecursionCount;  // 0C
    void* OwningThread;  // 10
    void* LockSemaphore;  // 18
    unsigned __int64 SpinCount;  // 20
};

extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(_RTL_CRITICAL_SECTION* section);

// A critical section with a nesting counter.
struct CriticalSectionLock
{
    _RTL_CRITICAL_SECTION section;  // 00
    uint32_t lockCount;  // 28

    CriticalSectionLock* Umbra_ImpCriticalSection_ctor();
};

// Constructs the lock: initialises the critical section and clears the counter.
CriticalSectionLock* CriticalSectionLock::Umbra_ImpCriticalSection_ctor()
{
    InitializeCriticalSection(&section);
    lockCount = 0;
    return this;
}
}   // namespace f4m_14291bf20

// @f4 0x14291bf30
// ??0ImpMutex@Umbra@@QEAA@XZ
namespace f4m_14291bf40 {
extern "C" {
    __declspec(dllimport) void* __stdcall CreateMutexA(void* lpThreadSecurityAttributes, int bInitialOwner, const char* lpName);
}

struct MutexContainer {
    void* mutexHandle;
};

MutexContainer* Umbra_ImpMutex_ctor(MutexContainer* self) {
    self->mutexHandle = CreateMutexA(nullptr, 0, nullptr);
    return self;
}
}   // namespace f4m_14291bf40

// @f4 0x14291bf60
// ??0ImpSemaphore@Umbra@@QEAA@AEBVString@1@HH@Z
namespace f4m_14291bf70 {
extern "C" __declspec(dllimport) void* __stdcall CreateSemaphoreA(void* attributes, int32_t initialCount, int32_t maximumCount, const char* name);

struct SemaphoreName_14291bf70 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void** Umbra_ImpSemaphore_ctor(void** out, SemaphoreName_14291bf70* name, int32_t initialCount, int32_t maximumCount)
{
    const char* namePtr = nullptr;
    if (name->unk10 != reinterpret_cast<uint64_t>(&name->unk08)) {
        namePtr = reinterpret_cast<const char*>(name->unk10);
    }
    *out = CreateSemaphoreA(nullptr, initialCount, maximumCount, namePtr);
    return out;
}
}   // namespace f4m_14291bf70

// @f4 0x14291bfb0
// ??0ImpSemaphore@Umbra@@QEAA@HH@Z
namespace f4m_14291bfc0 {
// Creates the semaphore with the given counts.
HANDLE* Umbra_ImpSemaphore_ctor_2(HANDLE* semaphore, LONG initial, LONG maximum)
{
    *semaphore = CreateSemaphoreA(0, initial, maximum, 0);
    return semaphore;
}
}   // namespace f4m_14291bfc0

// @f4 0x14291bfd0
// ??0ImpThread@Umbra@@QEAA@PEAVAllocator@1@@Z
namespace f4m_14291bfe0 {
struct Member28
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	unsigned int u8;
	char pad0c[0x4];
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned int u20;
	unsigned int u24;
	Member28 k28;
};
void Umbra_CriticalSection_ctor(void* apThis);

Object* Umbra_ImpThread_ctor(Object* apThis)
{
	Umbra_CriticalSection_ctor(&apThis->k28);
	apThis->u20 = 0xffffffff;
	apThis->u8 = 0;
	apThis->u18 = 0;
	apThis->u10 = 0;
	apThis->u0 = 0;
	apThis->u24 = 0;
	return apThis;
}
}   // namespace f4m_14291bfe0

// @f4 0x14291c010
// ??0Mutex@Umbra@@QEAA@PEAVAllocator@1@@Z
namespace f4m_14291c020 {
namespace Umbra
{
class OutOfMemoryException
{
};

class Allocator
{
 public:
    virtual ~Allocator();
    virtual void* allocate(size_t size, const char* info);
    virtual void deallocate(void* memory);
};

Allocator* Umbra_getAllocator();

class Mutex
{
 public:
    Mutex(Allocator* allocator);

 private:
    Allocator* m_allocator;
    HANDLE* m_imp;
};

// src: PDB 1.10.155 0x14291c020 (Umbra::Mutex::Mutex)
Mutex::Mutex(Allocator* allocator) : m_allocator(allocator)
{
    if (!m_allocator)
        m_allocator = Umbra_getAllocator();
    HANDLE* imp = (HANDLE*)m_allocator->allocate(sizeof(HANDLE), 0);
    if (!imp)
        throw OutOfMemoryException();
    *imp = CreateMutexA(0, FALSE, 0);
    m_imp = imp;
}
}
}   // namespace f4m_14291c020

// @f4 0x14291c090
// ??0Semaphore@Umbra@@QEAA@AEBVString@1@HH@Z
namespace f4m_14291c0a0 {
void* AllocateDefaultAlignedBytes(size_t size);

namespace Umbra
{
class String
{
 public:
    const char* toCharPtr() const
    {
        return m_data != m_inline ? m_data : 0;
    }

    void* m_allocator;
    char m_inline[8];
    const char* m_data;
};

class SemaphoreImp
{
 public:
    SemaphoreImp(const String& name, int initialCount, int maxCount)
    {
        m_handle = CreateSemaphoreA(0, initialCount, maxCount, name.toCharPtr());
    }

    static void* operator new(size_t size)
    {
        return AllocateDefaultAlignedBytes(size);
    }

    HANDLE m_handle;
};

class Semaphore
{
 public:
    Semaphore(const String& name, int initialCount, int maxCount);

 private:
    SemaphoreImp* m_imp;
};

// src: PDB 1.10.155 0x14291c0a0 (Umbra::Semaphore::Semaphore)
Semaphore::Semaphore(const String& name, int initialCount, int maxCount)
{
    m_imp = new SemaphoreImp(name, initialCount, maxCount);
}
}
}   // namespace f4m_14291c0a0

// @f4 0x14291c120
// ??0Semaphore@Umbra@@QEAA@HH@Z
namespace f4m_14291c130 {
extern "C" void* op_new(uint64_t size);
extern "C" __declspec(dllimport) void* __stdcall CreateSemaphoreA(void* attrs, long initial, long max, const char* name);
extern "C" void* DAT_142c17268;

struct SemaphoreHolder_14291c130 {
    void* handle;
};

extern "C" SemaphoreHolder_14291c130** Umbra_Semaphore_ctor(SemaphoreHolder_14291c130** out, long initial, long max)
{
    SemaphoreHolder_14291c130* mem = static_cast<SemaphoreHolder_14291c130*>(op_new(8));
    if (mem != nullptr) {
        mem->handle = CreateSemaphoreA(nullptr, initial, max, nullptr);
        *out = mem;
    } else {
        *out = nullptr;
    }
    return out;
}
}   // namespace f4m_14291c130

// @f4 0x14291c190
// ??0Thread@Umbra@@QEAA@PEAVAllocator@1@@Z
namespace f4m_14291c1a0 {
namespace Umbra
{
class OutOfMemoryException
{
};

class Allocator
{
 public:
    virtual ~Allocator();
    virtual void* allocate(size_t size, const char* info);
    virtual void deallocate(void* memory);
};

Allocator* Umbra_getAllocator();

class CriticalSection
{
 public:
    CriticalSection(Allocator* allocator)
    {
        Umbra_CriticalSection_ctor(allocator);
    }

    void Umbra_CriticalSection_ctor(Allocator* allocator);

 private:
    Allocator* m_allocator;
    void* m_imp;
};

class ThreadImp
{
 public:
    ThreadImp(Allocator* allocator) : m_lock(allocator)
    {
        m_id = 0;
        m_param = 0;
        m_priority = -1;
        m_func = 0;
        m_handle = 0;
        m_running = 0;
    }

    void* m_handle;
    int m_id;
    void* m_func;
    void* m_param;
    int m_priority;
    int m_running;
    CriticalSection m_lock;
};

}

namespace Umbra
{
inline void* allocateOrThrow(Allocator* allocator, size_t size)
{
    void* p = allocator->allocate(size, 0);
    if (!p)
        throw OutOfMemoryException();
    return p;
}

class Thread
{
 public:
    Thread(Allocator* allocator);

 private:
    Allocator* m_allocator;
    ThreadImp* m_imp;
};

// src: PDB 1.10.155 0x14291c1a0 (Umbra::Thread::Thread)
Thread::Thread(Allocator* allocator) : m_allocator(allocator)
{
    if (!m_allocator)
        m_allocator = Umbra_getAllocator();
    m_imp = new (allocateOrThrow(m_allocator, sizeof(ThreadImp))) ThreadImp(m_allocator);
}
}
}   // namespace f4m_14291c1a0

// @f4 0x14291c230
// ??1CriticalSection@Umbra@@QEAA@XZ
namespace f4m_14291c240 {
class Allocator_14291c240 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Free(void* block);  // slot 2
};
struct Object_14291c240 {
    Allocator_14291c240* allocator;  // 00
    CRITICAL_SECTION* lock;          // 08
};

// Destroys the lock (when there is one) and frees it through the allocator.
void Umbra_CriticalSection_dtor(Object_14291c240* object)
{
    if (object->lock) {
        DeleteCriticalSection(object->lock);
        object->allocator->Free(object->lock);
    }
}
}   // namespace f4m_14291c240

// @f4 0x14291c290
// ??1ImpSemaphore@Umbra@@QEAA@XZ
namespace f4m_14291c2a0 {
// Closes the handle and clears it.
void Umbra_ImpSemaphore_dtor(HANDLE* handle)
{
    CloseHandle(*handle);
    *handle = 0;
}
}   // namespace f4m_14291c2a0

// @f4 0x14291c2b0
// ??1ImpThread@Umbra@@QEAA@XZ
namespace f4m_14291c2c0 {
extern "C" void Umbra_ImpThread_waitToFinish(void* self, int flags);
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void* section);
extern "C" void* imp_DeleteCriticalSection;

struct FUN_14291be10_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
    void* unk30;
};

extern "C" void Umbra_ImpThread_dtor(FUN_14291be10_Struct* self)
{
    Umbra_ImpThread_waitToFinish(self, -1);
    void* section = self->unk30;
    if (section != nullptr) {
        DeleteCriticalSection(section);
        void* allocator = self->unk28;
        void* block = self->unk30;
        void** vtable = *reinterpret_cast<void***>(allocator);
        typedef void (*FreeFunc)(void*, void*);
        FreeFunc func = reinterpret_cast<FreeFunc>(vtable[2]);
        func(allocator, block);
    }
}
}   // namespace f4m_14291c2c0

// @f4 0x14291c2f0
// ??1Mutex@Umbra@@QEAA@XZ
namespace f4m_14291c300 {
class Allocator_14291c300 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Free(void* block);  // slot 2
};
struct Object_14291c300 {
    Allocator_14291c300* allocator;  // 00
    HANDLE* handle;                  // 08
};

// Closes the handle (when there is one) and frees its block through the allocator.
void Umbra_Mutex_dtor(Object_14291c300* object)
{
    if (object->handle) {
        CloseHandle(*object->handle);
        object->allocator->Free(object->handle);
    }
}
}   // namespace f4m_14291c300

// @f4 0x14291c340
// ??1Semaphore@Umbra@@QEAA@XZ
namespace f4m_14291c350 {
void op_delete(void* memory);

// Closes and frees the held handle block, then clears the holder.
void Umbra_Semaphore_dtor(HANDLE** holder)
{
    HANDLE* handle = *holder;
    if (handle) {
        CloseHandle(*handle);
        *handle = 0;
        op_delete(handle);
    }
    *holder = 0;
}
}   // namespace f4m_14291c350

// @f4 0x14291c3a0
// ??1Thread@Umbra@@QEAA@XZ
namespace f4m_14291c3b0 {
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void* section);

class Allocator_14291c3b0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Free(void* block);
};

struct Owned_14291c3b0
{
    char pad00[0x28];
    Allocator_14291c3b0* allocator;     // 0x28
    void* section;                      // 0x30
};

void Umbra_ImpThread_waitToFinish(Owned_14291c3b0* owned, int mode);

class Holder_14291c3b0
{
public:
    void Umbra_Thread_dtor();

    Allocator_14291c3b0* allocator;     // 0x00
    Owned_14291c3b0* owned;             // 0x08
};

void Holder_14291c3b0::Umbra_Thread_dtor()
{
    Owned_14291c3b0* object = owned;
    if (object)
    {
        Umbra_ImpThread_waitToFinish(object, -1);
        if (object->section)
        {
            DeleteCriticalSection(object->section);
            object->allocator->Free(object->section);
        }
        allocator->Free(owned);
    }
}
}   // namespace f4m_14291c3b0

// @f4 0x14291c400
// ??_GImpCriticalSection@Umbra@@QEAAPEAXI@Z
namespace f4m_14291c410 {
void op_delete(void* memory);

// Destroys the critical section, freeing it when flags bit 0 is set.
CRITICAL_SECTION* FUN_14291c400(CRITICAL_SECTION* section, uint32_t flags)
{
    DeleteCriticalSection(section);
    if (flags & 1) {
        op_delete(section);
    }
    return section;
}
}   // namespace f4m_14291c410

// @f4 0x14291c430
// ??_GImpMutex@Umbra@@QEAAPEAXI@Z
namespace f4m_14291c440 {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);

void FreeDefaultAlignedAllocation(void* p);

class HandleOwner_14291c440
{
public:
    ~HandleOwner_14291c440() throw() { CloseHandle(handle); }

    static void operator delete(void* memory) { FreeDefaultAlignedAllocation(memory); }

    void* FUN_14291c430(uint32_t flags);

    void* handle;       // 0x00
};

void* HandleOwner_14291c440::FUN_14291c430(uint32_t flags)
{
    this->HandleOwner_14291c440::~HandleOwner_14291c440();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_14291c440

// @f4 0x14291c470
// ??_GImpSemaphore@Umbra@@QEAAPEAXI@Z
namespace f4m_14291c480 {
struct Object_14291c480 {
    HANDLE handle;
};
void op_delete(void* memory);

// Closes the handle, freeing the object when flags bit 0 is set.
Object_14291c480* FUN_14291c470(Object_14291c480* object, uint32_t flags)
{
    CloseHandle(object->handle);
    object->handle = 0;
    if (flags & 1) {
        op_delete(object);
    }
    return object;
}
}   // namespace f4m_14291c480

// @f4 0x14291c4b0
// ??_GImpThread@Umbra@@QEAAPEAXI@Z
namespace f4m_14291c4c0 {
extern "C" void Umbra_ImpThread_waitToFinish(void* self, int32_t flags);
extern "C" void* imp_DeleteCriticalSection;
extern "C" void op_delete(void* ptr);

struct Cls_14291c4c0 {
    uint8_t unk00[0x28];
    void* allocator;
    void* criticalSection;
};

extern "C" Cls_14291c4c0* FUN_14291c4b0(Cls_14291c4c0* self, uint32_t flags)
{
    Umbra_ImpThread_waitToFinish(self, -1);
    if (self->criticalSection != nullptr) {
        typedef void(__stdcall* DeleteCriticalSectionFn)(void*);
        reinterpret_cast<DeleteCriticalSectionFn>(imp_DeleteCriticalSection)(self->criticalSection);
        void** vtable = *reinterpret_cast<void***>(self->allocator);
        typedef void(__fastcall* FreeFn)(void*, void*);
        reinterpret_cast<FreeFn>(vtable[2])(self->allocator, self->criticalSection);
    }
    if (flags & 1) {
        op_delete(self);
    }
    return self;
}
}   // namespace f4m_14291c4c0

// @f4 0x14291c500
// ??_GRunnable@Umbra@@UEAAPEAXI@Z
namespace f4m_14291c510 {
void op_delete(void *object);

extern void *DAT_1430a1610;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *FUN_14291c500(UnkObject *object, unsigned char flags)
{
    object->vftable = &DAT_1430a1610;
    if (flags & 1)
        op_delete(object);
    return object;
}
}   // namespace f4m_14291c510

// @f4 0x14291c530
// ??_GThread@Umbra@@QEAAPEAXI@Z
namespace f4m_14291c540 {
uint64_t op_delete(uint64_t);
uint64_t Umbra_ImpThread_waitToFinish(uint64_t, uint32_t);
class DispatchInterface14291c540_4f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface14291c540_42 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint64_t FUN_14291c530(uint64_t arg1, uint32_t arg2)
{
    const uint64_t value151 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value151 == 0)) {
        Umbra_ImpThread_waitToFinish(value151, (arg2 | 0xffffffffu));
        const uint64_t value401 = *reinterpret_cast<const uint64_t*>(value151 + 0x30);
        if (!(value401 == 0)) {
            DeleteCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(value401));
            const uint64_t value551 = *reinterpret_cast<const uint64_t*>(value151 + 0x28);
            const uint64_t value591 = *reinterpret_cast<const uint64_t*>(value151 + 0x30);
            const uint64_t value631 = *reinterpret_cast<const uint64_t*>(value551);
            reinterpret_cast<DispatchInterface14291c540_42*>(value551)->Invoke(value591);
        }
        const uint64_t value691 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint64_t value721 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        const uint64_t value761 = *reinterpret_cast<const uint64_t*>(value691);
        reinterpret_cast<DispatchInterface14291c540_4f*>(value691)->Invoke(value721);
    }
    if (!((static_cast<uint8_t>(arg2) & 1) == 0)) {
        op_delete(arg1);
    }
    return arg1;
}
}   // namespace f4m_14291c540

// @f4 0x14291c620
// ?checkDown@ImpSemaphore@Umbra@@QEAA_NXZ
namespace f4m_14291c630 {
extern "C" {
    typedef uint32_t (__stdcall *PFN_WaitForSingleObject)(void* hHandle, uint32_t dwMilliseconds);
    extern PFN_WaitForSingleObject imp_WaitForSingleObject;
}

bool Umbra_ImpSemaphore_checkDown(void* param_rcx)
{
    void* handle = *reinterpret_cast<void**>(param_rcx);
    uint32_t result = imp_WaitForSingleObject(handle, 0);

    return (result == 0);
}
}   // namespace f4m_14291c630

// @f4 0x14291c640
// ?checkDown@Semaphore@Umbra@@QEAA_NXZ
namespace f4m_14291c650 {
// True when the event behind the holder is already signalled (does not wait).
bool Umbra_Semaphore_checkDown(HANDLE** holder)
{
    return WaitForSingleObject(**holder, 0) == WAIT_OBJECT_0;
}
}   // namespace f4m_14291c650

// @f4 0x14291c6b0
// ?get@ThreadPool@Umbra@@SAPEAVThread@2@XZ
namespace f4m_14291c6c0 {
namespace Umbra
{
    class OutOfMemoryException
    {
    };

    class Allocator
    {
    public:
        virtual ~Allocator();
        virtual void* allocate(size_t size, const char* info);
        virtual void deallocate(void* ptr);
    };
}

// The default allocator.
Umbra::Allocator* Umbra_getAllocator();

inline void* AllocateOrThrow(Umbra::Allocator* allocator, size_t size)
{
    void* memory = allocator->allocate(size, 0);
    if (!memory)
        throw Umbra::OutOfMemoryException();
    return memory;
}

struct NodeArray
{
    NodeArray(Umbra::Allocator* allocator)
    {
        Umbra_CriticalSection_ctor(allocator);
    }

    void Umbra_CriticalSection_ctor(Umbra::Allocator* allocator);

    void* data;
    uint32_t size;
    uint32_t capacity;
};

struct State
{
    State(Umbra::Allocator* allocator) : nodes(allocator)
    {
        unk08 = 0;
        unk18 = 0;
        unk20 = -1;
        unk10 = 0;
        unk00 = 0;
        unk24 = 0;
    }

    void* unk00;
    uint32_t unk08;
    void* unk10;
    void* unk18;
    int32_t unk20;
    uint32_t unk24;
    NodeArray nodes;
};

struct Context
{
    Context(Umbra::Allocator* a = 0) : allocator(a)
    {
        if (!allocator)
            allocator = Umbra_getAllocator();
        state = new (AllocateOrThrow(allocator, sizeof(State))) State(allocator);
    }

    Umbra::Allocator* allocator;
    State* state;
};

Context* Umbra_ThreadPool_get()
{
    return new (AllocateOrThrow(Umbra_getAllocator(), sizeof(Context))) Context();
}
}   // namespace f4m_14291c6c0

// @f4 0x14291c7b0
// ?getNumProcessors@Thread@Umbra@@SAHXZ
namespace f4m_14291c7c0 {
// The number of processors the system reports.
DWORD Umbra_Thread_getNumProcessors()
{
    SYSTEM_INFO info;
    GetSystemInfo(&info);
    return info.dwNumberOfProcessors;
}
}   // namespace f4m_14291c7c0

// @f4 0x14291c7d0
// ?getState@ImpThread@Umbra@@AEBA?AW4State@12@XZ
namespace f4m_14291c7e0 {
struct Object_14291c7e0 {
    char pad00[0x20];
    uint32_t value;          // 20
    char pad24[0xc];
    CRITICAL_SECTION* lock;  // 30
};

// The value at +0x20, read under the object's lock.
uint32_t Umbra_ImpThread_getState(Object_14291c7e0* object)
{
    EnterCriticalSection(object->lock);
    uint32_t value = object->value;
    LeaveCriticalSection(object->lock);
    return value;
}
}   // namespace f4m_14291c7e0

// @f4 0x14291c820
// ?isFinished@ImpThread@Umbra@@QEBA_NXZ
namespace f4m_14291c830 {
struct Object_14291c830 {
    char pad00[0x20];
    uint32_t state;          // 20
    char pad24[0xc];
    CRITICAL_SECTION* lock;  // 30
};

// True when the state at +0x20, read under the object's lock, is 2.
bool Umbra_ImpThread_isFinished(Object_14291c830* object)
{
    EnterCriticalSection(object->lock);
    uint32_t state = object->state;
    LeaveCriticalSection(object->lock);
    return state == 2;
}
}   // namespace f4m_14291c830

// @f4 0x14291c860
// ?isFinished@Thread@Umbra@@QEBA_NXZ
namespace f4m_14291c870 {
struct Object_14291c830 {
    char pad00[0x20];
    uint32_t state;          // 20
    char pad24[0xc];
    CRITICAL_SECTION* lock;  // 30
};
struct Holder_14291c870 {
    char pad00[8];
    Object_14291c830* object;  // 08
};

// True when the held object's state, read under its lock, is 2.
bool Umbra_Thread_isFinished(Holder_14291c870* holder)
{
    Object_14291c830* object = holder->object;
    EnterCriticalSection(object->lock);
    uint32_t state = object->state;
    LeaveCriticalSection(object->lock);
    return state == 2;
}
}   // namespace f4m_14291c870

// @f4 0x14291c990
// ?run@ImpThread@Umbra@@QEAA_NPEAX@Z
namespace f4m_14291c9a0 {
extern "C" __declspec(dllimport) uintptr_t __cdecl _beginthreadex(void* security, uint32_t stackSize, uint32_t(__stdcall* startAddress)(void*), void* argList, uint32_t initFlag, uint32_t* thrdAddr);
extern "C" __declspec(dllimport) int __stdcall SetThreadPriority(void* handle, int priority);
extern "C" uint32_t __stdcall FUN_14291cb70(void* arg);

struct Cls_14291c9a0 {
    void* thread;
    uint8_t unk08[0x10];
    void* unk18;
    uint32_t unk20;
    int unk24;
};

extern "C" bool Umbra_ImpThread_run(Cls_14291c9a0* self, void* arg)
{
    self->unk18 = arg;
    self->unk20 = 0;
    uintptr_t handle = _beginthreadex(nullptr, 0, FUN_14291cb70, self, 0, nullptr);
    self->thread = reinterpret_cast<void*>(handle);
    if (handle == 0) {
        self->unk20 = 2;
        return false;
    }
    if (self->unk24 != 0) {
        SetThreadPriority(self->thread, self->unk24);
    }
    return true;
}
}   // namespace f4m_14291c9a0

// @f4 0x14291c9f0
// ?run@Thread@Umbra@@QEAA_NPEAX@Z
namespace f4m_14291ca00 {
struct ThreadInfo
{
    uintptr_t handle;
    uint8_t unknown008[0x10];
    void* unknown018;
    uint32_t status;
    int priority;
};

struct ThreadManager
{
    uint8_t unknown000[8];
    ThreadInfo* thread;
};

unsigned __stdcall FUN_14291cb70(void* context);

bool Umbra_Thread_run(ThreadManager* manager, void* context)
{
    ThreadInfo* thread = manager->thread;
    thread->unknown018 = context;
    thread->status = 0;
    uintptr_t handle = _beginthreadex(NULL, 0, FUN_14291cb70, thread, 0, NULL);
    thread->handle = handle;
    if (handle == 0)
    {
        thread->status = 2;
        return false;
    }
    if (thread->priority != 0)
        SetThreadPriority((HANDLE)handle, thread->priority);
    return true;
}
}   // namespace f4m_14291ca00

// @f4 0x14291cab0
// ?setState@ImpThread@Umbra@@AEAAXW4State@12@@Z
namespace f4m_14291cac0 {
struct Object_14291cac0 {
    char pad00[0x20];
    uint32_t value;               // 20
    char pad24[0xc];
    CRITICAL_SECTION* lock;       // 30
};

// Sets the value at +0x20 under the object's lock.
void Umbra_ImpThread_setState(Object_14291cac0* object, uint32_t value)
{
    EnterCriticalSection(object->lock);
    object->value = value;
    LeaveCriticalSection(object->lock);
}
}   // namespace f4m_14291cac0

// @f4 0x14291cbd0
// ?threadMain@ImpThread@Umbra@@QEAAXPEAX@Z
namespace f4m_14291cbe0 {
class Task_14291cbe0 {
public:
    virtual void Unk00();
    virtual int Run(void* argument);  // slot 1
};
struct Job_14291cbe0 {
    char pad00[8];
    int32_t result;          // 08
    char pad0c[4];
    Task_14291cbe0* task;    // 10
    void* argument;          // 18
    int32_t state;           // 20
    char pad24[0xc];
    CRITICAL_SECTION* lock;  // 30
};

// Runs the job's task (slot 1) with its argument, marking it running (1) and then done (2) under its lock.
void Umbra_ImpThread_threadMain(Job_14291cbe0* job)
{
    EnterCriticalSection(job->lock);
    job->state = 1;
    LeaveCriticalSection(job->lock);
    job->result = job->task->Run(job->argument);
    EnterCriticalSection(job->lock);
    job->state = 2;
    LeaveCriticalSection(job->lock);
}
}   // namespace f4m_14291cbe0

// @f4 0x14291cc50
// ?tryDown@ImpSemaphore@Umbra@@QEAA_NH@Z
namespace f4m_14291cc60 {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long milliseconds);

struct Event_14291cc60
{
    void* handle;

    bool Umbra_ImpSemaphore_tryDown(unsigned long milliseconds);
};

bool Event_14291cc60::Umbra_ImpSemaphore_tryDown(unsigned long milliseconds)
{
    return WaitForSingleObject(handle, milliseconds) == 0;
}
}   // namespace f4m_14291cc60

// @f4 0x14291cc70
// ?tryDown@Semaphore@Umbra@@QEAA_NH@Z
namespace f4m_14291cc80 {
// True when the event behind the holder is signalled (waits for it).
bool Umbra_Semaphore_tryDown(HANDLE** holder, DWORD timeout)
{
    return WaitForSingleObject(**holder, timeout) == WAIT_OBJECT_0;
}
}   // namespace f4m_14291cc80

// @f4 0x14291cc90
// ?tryLock@ImpMutex@Umbra@@QEAA_NH@Z
namespace f4m_14291cca0 {
// True when the event the holder points to is signalled (waits for it).
bool Umbra_ImpMutex_tryLock(HANDLE* handle, DWORD timeout)
{
    return WaitForSingleObject(*handle, timeout) == WAIT_OBJECT_0;
}
}   // namespace f4m_14291cca0

// @f4 0x14291ccb0
// ?tryLock@Mutex@Umbra@@QEAA_NH@Z
namespace f4m_14291ccc0 {
struct Object_14291ccc0 {
    char pad00[8];
    HANDLE* event;  // 08
};

// True when the object's event is signalled (waits for it).
bool Umbra_Mutex_tryLock(Object_14291ccc0* object, DWORD timeout)
{
    return WaitForSingleObject(*object->event, timeout) == WAIT_OBJECT_0;
}
}   // namespace f4m_14291ccc0

// @f4 0x14291cd10
// ?waitToFinish@ImpThread@Umbra@@QEAA_NI@Z
namespace f4m_14291cd20 {
struct Object;

struct Object
{
	unsigned __int64 u0;
	char pad08[0x18];
	unsigned int u20;
	char pad24[0xc];
	unsigned __int64 u30;
};

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void*, unsigned long);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void*);

unsigned char Umbra_ImpThread_waitToFinish(Object* apThis, unsigned int auiArg1)
{
	EnterCriticalSection((void*)apThis->u30);
	unsigned int v0 = apThis->u20;
	LeaveCriticalSection((void*)apThis->u30);
	if (v0 != 0xffffffff)
	{
	unsigned int r2 = (unsigned int)WaitForSingleObject((void*)apThis->u0, (unsigned int)auiArg1);
	if ((unsigned int)r2 == 0x102)
	{
	return 0;
	}
	CloseHandle((void*)apThis->u0);
	apThis->u0 = 0;
	}
	return 1;
}
}   // namespace f4m_14291cd20
