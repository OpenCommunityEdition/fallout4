#include "f4_common.h"
#include <new>
#include <cstdint>
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <windows.h>
#include "hkPlanarPrelude.h"

// @f4 0x14175afc0
// hkMultiThreadCheck::disableChecks   hkmultithreadcheck.cpp:317
namespace f4m_14175afd0 {
struct FlagsObject_14175afd0
{
    uint64_t unk00;
    uint16_t flags;   
};

void hkMultiThreadCheck_disableChecks(FlagsObject_14175afd0* object)
{
    object->flags |= 0x8000;
}
}   // namespace f4m_14175afd0

// @f4 0x14175afd0
// hkMultiThreadCheck::enableChecks   hkmultithreadcheck.cpp:322
namespace f4m_14175afe0 {
extern uint64_t hkMultiThreadCheck_m_criticalSection;

void hkMultiThreadCheck_enableChecks(uint32_t *argument1)
{
  if (((*(uint16_t *)(argument1 + 2) & 0x8000) != 0) || (hkMultiThreadCheck_m_criticalSection == 0)) {
    *argument1 = 0xfffffff1;
    *(uint16_t *)(argument1 + 2) = 0;
  }
  return;
}
}   // namespace f4m_14175afe0

// @f4 0x14175b000
// hkMultiThreadCheck::reenableChecks   hkmultithreadcheck.cpp:332
namespace f4m_14175b010 {
struct UnkObject_14175b010 {
    uint32_t unk00;
    uint32_t unk04;
    uint16_t flags;   
};

void hkMultiThreadCheck_reenableChecks(UnkObject_14175b010* obj)
{
    obj->flags &= 0x7fff;
}
}   // namespace f4m_14175b010

// @f4 0x14175b010
// hkMultiThreadCheck::accessCheck   hkmultithreadcheck.cpp:235
namespace f4m_14175b020 {
// src: PC_PDB_2019 0x14175b020
class hkMultiThreadCheck {
public:
    enum AccessType {
        ACCESS_TYPE_READ,
        ACCESS_TYPE_WRITE
    };

    static void accessCheckWithParent(hkMultiThreadCheck const* parentLock, AccessType parentType,
                                      hkMultiThreadCheck const& lock, AccessType type);
};

void hkMultiThreadCheck::accessCheckWithParent(hkMultiThreadCheck const* parentLock, AccessType parentType,
                                               hkMultiThreadCheck const& lock, AccessType type) {
}
}   // namespace f4m_14175b020

// @f4 0x14175b020
// hkMultiThreadCheck::accessCheckWithParent   hkmultithreadcheck.cpp:258
namespace f4m_14175b030 {
// src: PC_PDB_2019 0x14175b030
class hkMtcTarget {
public:
    virtual void mtcVirtual();
};

void hkMtcTarget::mtcVirtual() {}
}   // namespace f4m_14175b030

// @f4 0x14175b030
// hkMultiThreadCheck::staticInit   hkmultithreadcheck.cpp:21
namespace f4m_14175b040 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x58];
    Object2* m58; // +0x58
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1(int);
};

extern __int64 DAT_145b06b98;
extern int hkMemoryRouter_s_memoryRouter;
extern int DAT_145b06b88;
extern unsigned int DAT_145b06b8c;
extern void* hkMultiThreadCheck_s_stackTree;
extern void* hkMultiThreadCheck_m_criticalSection;
extern void* s_stackTreeMemory;
extern void* DAT_145b06b90;
void* hkCriticalSection_ctor(void*, int);
extern "C" __declspec(dllimport) Object* __stdcall TlsGetValue(int);

void* hkMultiThreadCheck_staticInit(void* apArg1)
{
    Object* result = (Object*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* result2 = result->m58->vf1(0x28);
    if (result2 != 0)
    {
        void* result3 = hkCriticalSection_ctor(result2, 0x3e8);
        hkMultiThreadCheck_m_criticalSection = result3;
    }
    else
    {
        hkMultiThreadCheck_m_criticalSection = 0;
    }
    s_stackTreeMemory = 0;
    DAT_145b06b88 = 0;
    DAT_145b06b8c = 0x80000000;
    DAT_145b06b98 = -1;
    DAT_145b06b90 = apArg1;
    hkMultiThreadCheck_s_stackTree = &s_stackTreeMemory;
    return &s_stackTreeMemory;
}
}   // namespace f4m_14175b040

// @f4 0x14175b0d0
// hkMultiThreadCheck::staticQuit   hkmultithreadcheck.cpp:31
namespace f4m_14175b0e0 {
extern void* hkMultiThreadCheck_s_stackTree;
extern void* hkMultiThreadCheck_m_criticalSection;
extern int hkMemoryRouter_s_memoryRouter;

void hkStackTracer_CallTree_quit(void* p);
void hkStackTracer_CallTree_dtor(void* p);

struct TlsHeap_14175b0e0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* p, uint32_t size);
};

struct TlsData_14175b0e0 {
    uint8_t unk00[0x58];
    TlsHeap_14175b0e0* heap;
};

void hkMultiThreadCheck_staticQuit()
{
    if (hkMultiThreadCheck_s_stackTree != 0) {
        hkStackTracer_CallTree_quit(hkMultiThreadCheck_s_stackTree);
        hkStackTracer_CallTree_dtor(hkMultiThreadCheck_s_stackTree);
    }

    void* section = hkMultiThreadCheck_m_criticalSection;
    if (section != 0) {
        DeleteCriticalSection((CRITICAL_SECTION*)section);
        TlsData_14175b0e0* tls = (TlsData_14175b0e0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        tls->heap->unk10(section, 0x28);
        hkMultiThreadCheck_m_criticalSection = 0;
    }
}
}   // namespace f4m_14175b0e0

// @f4 0x14175b140
// hkMultiThreadCheck::markForReadImpl   hkmultithreadcheck.cpp:62
namespace f4m_14175b150 {
// Windows critical section (the kit has no windows.h)
struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned __int64 SpinCount;
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* section);

// Havok 2014.1 hkCriticalSection.h, hkWin32CriticalSection.inl
class hkCriticalSection
{
public:
    inline void enter()
    {
        EnterCriticalSection(&m_section);
    }
    inline void leave()
    {
        LeaveCriticalSection(&m_section);
    }

protected:
    _RTL_CRITICAL_SECTION m_section;
};

// Havok 2014.1 hkCriticalSection.h
class hkCriticalSectionLock
{
public:
    inline hkCriticalSectionLock(hkCriticalSection* section)
    {
        m_section = section;
        section->enter();
    }
    inline ~hkCriticalSectionLock()
    {
        m_section->leave();
    }

protected:
    hkCriticalSection* m_section;
};

// hkMultiThreadCheck::m_criticalSection (not bound in the shared map)
extern "C" hkCriticalSection* hkMultiThreadCheck_m_criticalSection;

// Havok 2014.1 hkMultiThreadCheck.h
class hkMultiThreadCheck
{
public:
    enum ReadMode
    {
        THIS_OBJECT_ONLY,
        RECURSIVE
    };

    inline bool isCheckingEnabled() const
    {
        return ((0x8000 & m_markCount) == 0 && hkMultiThreadCheck_m_criticalSection);
    }

protected:
    void markForReadImpl(ReadMode mode);

public:
    enum
    {
        MARKED_RO = 0xffffffe1,
        MARKED_RO_SELF_ONLY = 0xffffffc1,
        UNMARKED = 0xfffffff1
    };

    hkUint32 m_threadId;
    int m_stackTraceId;
    hkUint16 m_markCount;

protected:
    hkUint16 m_markBitStack;

};


// src: PC_PDB_2019 0x14175b150
void hkMultiThreadCheck::markForReadImpl(ReadMode mode)
{
    if (!isCheckingEnabled())
    {
        return;
    }
    hkCriticalSectionLock lock(hkMultiThreadCheck_m_criticalSection);

    hkUint32 threadId = m_threadId;
    if (threadId == hkUint32(UNMARKED) || threadId == hkUint32(MARKED_RO) || threadId == hkUint32(MARKED_RO_SELF_ONLY))
    {
        m_threadId = (mode == RECURSIVE) ? hkUint32(MARKED_RO) : hkUint32(MARKED_RO_SELF_ONLY);
    }

    // a read mark pushes a zero bit
    m_markBitStack = hkUint16(m_markBitStack << 1);
    m_markCount++;
}
}   // namespace f4m_14175b150

// @f4 0x14175b2a0
// hkMultiThreadCheck::unmarkForReadImpl   hkmultithreadcheck.cpp:184
namespace f4m_14175b2b0 {
// Windows critical section (the kit has no windows.h)
struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned __int64 SpinCount;
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* section);

// Havok 2014.1 hkCriticalSection.h, hkWin32CriticalSection.inl
class hkCriticalSection
{
public:
    inline void enter()
    {
        EnterCriticalSection(&m_section);
    }
    inline void leave()
    {
        LeaveCriticalSection(&m_section);
    }

protected:
    _RTL_CRITICAL_SECTION m_section;
};

// Havok 2014.1 hkCriticalSection.h
class hkCriticalSectionLock
{
public:
    inline hkCriticalSectionLock(hkCriticalSection* section)
    {
        m_section = section;
        section->enter();
    }
    inline ~hkCriticalSectionLock()
    {
        m_section->leave();
    }

protected:
    hkCriticalSection* m_section;
};

// hkMultiThreadCheck::m_criticalSection (not bound in the shared map)
extern "C" hkCriticalSection* hkMultiThreadCheck_m_criticalSection;

// Havok 2014.1 hkMultiThreadCheck.h
class hkMultiThreadCheck
{
public:
    enum ReadMode
    {
        THIS_OBJECT_ONLY,
        RECURSIVE
    };

    inline bool isCheckingEnabled() const
    {
        return ((0x8000 & m_markCount) == 0 && hkMultiThreadCheck_m_criticalSection);
    }

protected:
    void unmarkForReadImpl();

public:
    enum
    {
        MARKED_RO = 0xffffffe1,
        MARKED_RO_SELF_ONLY = 0xffffffc1,
        UNMARKED = 0xfffffff1
    };

    hkUint32 m_threadId;
    int m_stackTraceId;
    hkUint16 m_markCount;

protected:
    hkUint16 m_markBitStack;

};


// src: PC_PDB_2019 0x14175b2b0
void hkMultiThreadCheck::unmarkForReadImpl()
{
    if (!isCheckingEnabled())
    {
        return;
    }
    hkCriticalSectionLock lock(hkMultiThreadCheck_m_criticalSection);

    m_markCount--;
    // pop the read bit
    m_markBitStack = hkUint16(m_markBitStack >> 1);
    if (m_markCount == 0)
    {
        m_threadId = hkUint32(UNMARKED);
    }
}
}   // namespace f4m_14175b2b0

// @f4 0x14175b310
// hkMultiThreadCheck::unmarkForWriteImpl   hkmultithreadcheck.cpp:208
namespace f4m_14175b320 {
// Windows critical section (the kit has no windows.h)
struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned __int64 SpinCount;
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* section);

// Havok 2014.1 hkCriticalSection.h, hkWin32CriticalSection.inl
class hkCriticalSection
{
public:
    inline void enter()
    {
        EnterCriticalSection(&m_section);
    }
    inline void leave()
    {
        LeaveCriticalSection(&m_section);
    }

protected:
    _RTL_CRITICAL_SECTION m_section;
};

// Havok 2014.1 hkCriticalSection.h
class hkCriticalSectionLock
{
public:
    inline hkCriticalSectionLock(hkCriticalSection* section)
    {
        m_section = section;
        section->enter();
    }
    inline ~hkCriticalSectionLock()
    {
        m_section->leave();
    }

protected:
    hkCriticalSection* m_section;
};

// hkMultiThreadCheck::m_criticalSection (not bound in the shared map)
extern "C" hkCriticalSection* hkMultiThreadCheck_m_criticalSection;

// Havok 2014.1 hkMultiThreadCheck.h
class hkMultiThreadCheck
{
public:
    enum ReadMode
    {
        THIS_OBJECT_ONLY,
        RECURSIVE
    };

    inline bool isCheckingEnabled() const
    {
        return ((0x8000 & m_markCount) == 0 && hkMultiThreadCheck_m_criticalSection);
    }

protected:
    void unmarkForWriteImpl();

public:
    enum
    {
        MARKED_RO = 0xffffffe1,
        MARKED_RO_SELF_ONLY = 0xffffffc1,
        UNMARKED = 0xfffffff1
    };

    hkUint32 m_threadId;
    int m_stackTraceId;
    hkUint16 m_markCount;

protected:
    hkUint16 m_markBitStack;

};


// src: PC_PDB_2019 0x14175b320
void hkMultiThreadCheck::unmarkForWriteImpl()
{
    if (!isCheckingEnabled())
    {
        return;
    }
    hkCriticalSectionLock lock(hkMultiThreadCheck_m_criticalSection);

    m_markCount--;
    // pop the write bit
    m_markBitStack = hkUint16(m_markBitStack >> 1);
    if (m_markCount == 0)
    {
        m_threadId = hkUint32(UNMARKED);
    }
}
}   // namespace f4m_14175b320

// @f4 0x14175b490
// hkCriticalSectionLock::hkCriticalSectionLock   hkcriticalsection.h:198
namespace f4m_14175b4a0 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);

uint64_t * hkCriticalSectionLock_ctor(uint64_t *argument1,uint64_t argument2)
{
  *argument1 = argument2;
  EnterCriticalSection((void *)(argument2));
  return argument1;
}
}   // namespace f4m_14175b4a0

// @f4 0x14175b4e0
// hkCriticalSection::operator new   hkcriticalsection.h:58
namespace f4m_14175b4f0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkCriticalSection_op_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x28));
  return;
}
}   // namespace f4m_14175b4f0

// @f4 0x14175b520
// hkCriticalSection::operator delete   hkcriticalsection.h:58
namespace f4m_14175b530 {
extern int hkMemoryRouter_s_memoryRouter;

struct ThreadData_14175b530
{
    uint8_t unk00[0x58];
    void* heapAllocator;
};

struct AllocatorVtable_14175b530
{
    void* unk00;
    void* unk08;
    void (*deallocate)(void* allocator, void* object, uint32_t size);
};

void hkCriticalSection_op_delete(void* object)
{
    if (object != 0)
    {
        ThreadData_14175b530* threadData = (ThreadData_14175b530*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* allocator = threadData->heapAllocator;
        ((AllocatorVtable_14175b530*)*(void**)allocator)->deallocate(allocator, object, 0x28);
    }
}
}   // namespace f4m_14175b530

// @f4 0x14175b560
// hkStackTracer::CallTree::`scalar deleting destructor'
namespace f4m_14175b570 {
void hkStackTracer_CallTree_dtor(void*);

void* hkStackTracer_CallTree_scalar_deleting_destructor(void* apArg1)
{
    hkStackTracer_CallTree_dtor(apArg1);
    return apArg1;
}
}   // namespace f4m_14175b570

// @f4 0x14175b580
// hkCriticalSection::`scalar deleting destructor'
namespace f4m_14175b590 {
extern int hkMemoryRouter_s_memoryRouter;

struct Object_14175b590
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* block, uint32_t size);
};

struct AllocatorHolder_14175b590
{
    Object_14175b590* allocator;
};

struct ThreadData_14175b590
{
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
    AllocatorHolder_14175b590* holder;
};

CRITICAL_SECTION* hkCriticalSection_scalar_deleting_destructor(CRITICAL_SECTION* section, uint32_t flags)
{
    DeleteCriticalSection(section);

    if ((flags & 1) != 0 && section != 0)
    {
        void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        ThreadData_14175b590* threadData = reinterpret_cast<ThreadData_14175b590*>(tls);
        AllocatorHolder_14175b590* holder = reinterpret_cast<AllocatorHolder_14175b590*>(reinterpret_cast<uint8_t*>(tls) + 0x58);
        Object_14175b590* allocator = holder->allocator;
        allocator->unk10(section, 0x28);
    }

    return section;
}
}   // namespace f4m_14175b590

// @f4 0x142ae1a10
// `dynamic initializer for 'hkMultiThreadCheck::s_stackTracer''   hkmultithreadcheck.cpp:15
namespace f4m_142ae1a20 {
struct GlobalObject;
extern GlobalObject hkMultiThreadCheck_s_stackTracer;
void hkStackTracer_ctor(GlobalObject* object);
void destroy_s_stackTracer();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_s_stackTracer()
{
    hkStackTracer_ctor(&hkMultiThreadCheck_s_stackTracer);
    return atexit_f(destroy_s_stackTracer);
}
}   // namespace f4m_142ae1a20

// @f4 0x142bfca60
// `dynamic atexit destructor for 'hkMultiThreadCheck::s_stackTracer''
namespace f4m_142bfca70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char hkMultiThreadCheck_s_stackTracer;
void hkStackTracer_dtor(void *object);

void destroy_s_stackTracer() { hkStackTracer_dtor(&hkMultiThreadCheck_s_stackTracer); }
}   // namespace f4m_142bfca70
