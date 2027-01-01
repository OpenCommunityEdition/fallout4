#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <stdint.h>

// @f4 0x1414ba030
// hkReferencedObject::removeReferences   hkreferencedobject.cpp:176
namespace f4m_1414ba040 {
class hkBaseObject {
public:
    virtual ~hkBaseObject();
    virtual void calcContentStatistics(void*, const void*) const;
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;
};

class hkReferencedObject : public hkBaseObject {
public:
    mutable union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    static void removeReferences(const hkReferencedObject* const* objects, int numObjects, int pointerStriding);
};

// src: PC_PDB_2019 0x1414ba040
void hkReferencedObject::removeReferences(const hkReferencedObject* const* objects, int numObjects, int pointerStriding) {
    const char* cur = reinterpret_cast<const char*>(objects);
    for (int i = 0; i < numObjects; ++i) {
        const hkReferencedObject* obj = *reinterpret_cast<const hkReferencedObject* const*>(cur);
        if (obj->m_memSizeAndFlags != 0) {
            long* refCountPtr = const_cast<long*>(&obj->m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *refCountPtr;
                newVal = (oldVal & static_cast<long>(0xffff0000u)) | ((oldVal - 1) & 0xffff);
            } while (_InterlockedCompareExchange(refCountPtr, newVal, oldVal) != oldVal);
            if ((newVal & 0xffff) == 0) {
                obj->deleteThisReferencedObject();
            }
        }
        cur += pointerStriding;
    }
}
}   // namespace f4m_1414ba040

// @f4 0x1414ba0b0
// hkReferencedObject::setLockMode   hkreferencedobject.cpp:110
namespace f4m_1414ba0c0 {
// The engine-wide settings object for referenced objects (the shared symbols do not name the global
// at 0x145b02a50).
class ReferencedObjectSettings
{
public:
    uint8_t Header[0x10];       // 0x00
    int     LockMode;           // 0x10
};

extern ReferencedObjectSettings* hkSingleton_s_instance;

// Writes the lock mode into the global settings object.
// src: REASONED (the body stores its argument through the global; the pack's PDB name for the
// address is getLockMode, which is a getter, so the placeholder is kept)
void hkReferencedObject_setLockMode(int mode)
{
    hkSingleton_s_instance->LockMode = mode;
}
}   // namespace f4m_1414ba0c0

// @f4 0x1414ba0d0
// hkReferencedObject::getLockMode   hkreferencedobject.cpp:131
namespace f4m_1414ba0e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    int m10; // +0x10
};

extern Object* hkSingleton_s_instance;

int hkReferencedObject_getLockMode()
{
    return hkSingleton_s_instance->m10;
}
}   // namespace f4m_1414ba0e0

// @f4 0x1414ba0f0
// hkReferencedObject::lockAll   hkreferencedobject.cpp:137
namespace f4m_1414ba100 {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern uint64_t hkSingleton_s_instance;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkReferencedObject_lockAll(void)
{
  int64_t value1;
  int64_t value2;

  value1 = hkSingleton_s_instance;
  value2 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  if (*(int *)(value2 + 0x78) == 0x23df4554) {
    *(int *)(value1 + 0x14) = *(int *)(value1 + 0x14) + 1;
    return;
  }
  EnterCriticalSection((void *)(value1 + 0x28));
  *(uint32_t *)(value1 + 0x14) = 1;
  *(uint32_t *)(value2 + 0x78) = 0x23df4554;
  return;
}
}   // namespace f4m_1414ba100

// @f4 0x1414ba150
// hkReferencedObject::unlockAll   hkreferencedobject.cpp:143
namespace f4m_1414ba160 {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern void* hkSingleton_s_instance;

struct LockState_1414ba160
{
    uint8_t unk00[0x14];
    int32_t refCount;            
    uint8_t unk18[0x10];
    CRITICAL_SECTION section;    
};

struct ThreadState_1414ba160
{
    uint8_t unk00[0x78];
    uint32_t changed;            
};

void hkReferencedObject_unlockAll()
{
    uint32_t slot = hkMemoryRouter_s_memoryRouter;
    LockState_1414ba160* state = (LockState_1414ba160*)hkSingleton_s_instance;
    ThreadState_1414ba160* thread = (ThreadState_1414ba160*)TlsGetValue(slot);
    if (--state->refCount > 0)
        return;
    thread->changed = 0;
    LeaveCriticalSection(&state->section);
}
}   // namespace f4m_1414ba160

// @f4 0x1414ba1c0
// hkReferencedObject::lockInit   hkreferencedobject.cpp:116
namespace f4m_1414ba1d0 {
// addr: 0x1414ba1d0
// src: public symbol name, PC_PDB_2019 0x1414ba1d0

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator_1414ba1d0 {
public:
    virtual ~hkMemoryAllocator_1414ba1d0();
    virtual void* blockAlloc(int numBytes);
};

struct hkMemoryRouter_1414ba1d0 {
    char m_pad[0x58];
    hkMemoryAllocator_1414ba1d0* m_heap;
};

struct hkReferencedObjectLock_1414ba1d0 {
    void* m_vtable;
    void* m_pad;
    unsigned int m_lockMode;
    char m_rest[0x50 - 0x14];
};

extern hkReferencedObjectLock_1414ba1d0* hkSingleton_s_instance;
extern hkReferencedObjectLock_1414ba1d0* hkReferencedObjectLock_ctor(void* self);
extern void hkSingleton_replaceInstance(hkReferencedObjectLock_1414ba1d0* instance);

void hkReferencedObject_lockInit(unsigned int lockMode) {
    hkReferencedObjectLock_1414ba1d0* lock = hkSingleton_s_instance;
    if (lock == 0) {
        hkMemoryRouter_1414ba1d0* router = static_cast<hkMemoryRouter_1414ba1d0*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* mem = router->m_heap->blockAlloc(sizeof(hkReferencedObjectLock_1414ba1d0));
        hkReferencedObjectLock_1414ba1d0* created = mem ? hkReferencedObjectLock_ctor(mem) : 0;
        created->m_lockMode = lockMode;
        hkSingleton_replaceInstance(created);
        return;
    }
    lock->m_lockMode = lockMode;
}
}   // namespace f4m_1414ba1d0

// @f4 0x1414ba230
// hkReferencedObject::initializeLock   hkreferencedobject.cpp:100
namespace f4m_1414ba240 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
struct hkMemoryRouter;
struct hkMemoryAllocator;

struct hkMemoryRouter
{
    uint8_t pad0[0x58];
    hkMemoryAllocator* m_heap; // +0x58
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void* blockAlloc(int);
};


extern int hkMemoryRouter_s_memoryRouter;
extern void* hkSingleton_s_instance;
void* hkReferencedObjectLock_ctor(void*);
extern "C" __declspec(dllimport) hkMemoryRouter* __stdcall TlsGetValue(int);

struct hkReferencedObjectRef
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void removeReferenceOf(void* p)
{
    hkReferencedObjectRef* o = (hkReferencedObjectRef*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

class hkReferencedObject
{
public:
    static void initializeLock();
};

// src: PC_PDB_2019 0x1414ba240
void hkReferencedObject::initializeLock()
{
    hkMemoryRouter* result = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* result2 = result->m_heap->blockAlloc(0x50);
    void* value5;
    if (result2 != 0)
    {
        void* result3 = hkReferencedObjectLock_ctor(result2);
        value5 = result3;
    }
    else
    {
        value5 = 0;
    }
    if (hkSingleton_s_instance != 0)
    {
        removeReferenceOf(hkSingleton_s_instance);
    }
    hkSingleton_s_instance = value5;
}
}   // namespace f4m_1414ba240

// @f4 0x1414ba2c0
// hkReferencedObject::deinitializeLock   hkreferencedobject.cpp:105
namespace f4m_1414ba2d0 {
extern void* hkSingleton_s_instance;

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void hkReferencedObject_deinitializeLock()
{
    if (hkSingleton_s_instance != 0)
    {
        HkRemoveReference(hkSingleton_s_instance);
    }
    hkSingleton_s_instance = 0;
}
}   // namespace f4m_1414ba2d0

// @f4 0x1414ba320
// hkReferencedObject::getClassType   hkreferencedobject.cpp:34
namespace f4m_1414ba330 {
int hkReferencedObject_getClassType()
{
    return 0;
}
}   // namespace f4m_1414ba330

// @f4 0x1414ba330
// hkReferencedObject::deleteThisReferencedObject   hkreferencedobject.cpp:162
namespace f4m_1414ba340 {
// Havok base object types. The shared headers do not declare them.
// src: PC_PDB_2019 0x1414ba340

class hkBaseObject
{
public:
    virtual ~hkBaseObject();
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual ~hkReferencedObject();

protected:
    virtual void deleteThisReferencedObject() const;

public:
    unsigned int m_memSizeAndRefCount; // 0x08
};

void hkReferencedObject::deleteThisReferencedObject() const
{
    if (this)
        delete this;
}
}   // namespace f4m_1414ba340

// @f4 0x1414ba350
// finishLoadedObjecthkBaseObject   hkreferencedobject.cpp:12
namespace f4m_1414ba360 {
// Nothing to unload for a base object.
// src: PC_PDB_2019 0x1414ba360
void cleanupLoadedObjecthkBaseObject()
{
}
}   // namespace f4m_1414ba360

// @f4 0x1414ba360
// cleanupLoadedObjecthkBaseObject   hkreferencedobject.cpp:15
namespace f4m_1414ba370 {
void cleanupLoadedObjecthkBaseObject_f(void* apObject)
{
}
}   // namespace f4m_1414ba370

// @f4 0x1414ba370
// getVtablehkBaseObject   hkreferencedobject.cpp:18
namespace f4m_1414ba380 {
extern unsigned char DAT_142c4a7c0[];

void* getVtablehkBaseObject_f()
{
    return DAT_142c4a7c0;
}
}   // namespace f4m_1414ba380

// @f4 0x1414ba380
// hkAddByteOffsetConst<hkReferencedObject const *>   hkbasetypes.h:57
namespace f4m_1414ba390 {
// hkAddByteOffsetConst_f: adds a byte offset to a buffer pointer.
char* hkAddByteOffsetConst_f(char* a, size_t b) {
    return a + b;
}
}   // namespace f4m_1414ba390

// @f4 0x1414ba390
// hkSingleton<hkReferencedObjectLock>::hkSingleton<hkReferencedObjectLock>   hksingleton.h:61
namespace f4m_1414ba3a0 {
// src: PC_PDB_2019 0x1414ba3a0  hkSingleton<hkReferencedObjectLock>::hkSingleton<hkReferencedObjectLock>()
struct hkSingleton_ctor
{
    hkSingleton_ctor();
};

hkSingleton_ctor::hkSingleton_ctor()
{
}
}   // namespace f4m_1414ba3a0

// @f4 0x1414ba3a0
// hkBaseObject::hkBaseObject   hkbaseobject.h:33
namespace f4m_1414ba3b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

Object* hkBaseObject_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return apArg1;
}
}   // namespace f4m_1414ba3b0

// @f4 0x1414ba3b0
// hkFinishLoadedObjectFlag::hkFinishLoadedObjectFlag   hkbasetypes.h:128
namespace f4m_1414ba3c0 {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* hkFinishLoadedObjectFlag_ctor(Object* apArg1)
{
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace f4m_1414ba3c0

// @f4 0x1414ba3c0
// hkMultiThreadCheck::hkMultiThreadCheck   hkmultithreadcheck.h:208
namespace f4m_1414ba3d0 {
struct Object;

struct Object
{
    unsigned int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned short m8; // +0x8
};


Object* hkMultiThreadCheck_ctor(Object* apArg1)
{
    apArg1->m0 = 0xfffffff1;
    apArg1->m8 = 0x8000;
    return apArg1;
}
}   // namespace f4m_1414ba3d0

// @f4 0x1414ba3e0
// hkReferencedObjectLock::hkReferencedObjectLock   hkreferencedobject.cpp:50
namespace f4m_1414ba3f0 {
struct Object;

struct Object
{
    void* __restrict m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    int m10; // +0x10
    int m14; // +0x14
    unsigned int m18; // +0x18
    uint8_t pad1c[0x4];
    unsigned short m20; // +0x20
    uint8_t pad22[0x6];
    unsigned char m28; // +0x28
};

extern unsigned char DAT_142dba6c8[];
void hkCriticalSection_ctor(void*, int);
void hkMultiThreadCheck_enableChecks(void*);

Object* hkReferencedObjectLock_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    (&apArg1->m0)[0] = DAT_142dba6c8;
    (&apArg1->m18)[0] = 0xfffffff1;
    (&apArg1->m20)[0] = 0x8000;
    hkCriticalSection_ctor(&apArg1->m28, 0xfa0);
    apArg1->m10 = 1;
    hkMultiThreadCheck_enableChecks(&apArg1->m18);
    (&apArg1->m14)[0] = 0;
    return apArg1;
}
}   // namespace f4m_1414ba3f0

// @f4 0x1414ba4b0
// hkReferencedObjectLock::~hkReferencedObjectLock
namespace f4m_1414ba4c0 {
extern uint8_t DAT_142c4a7c0[];
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void *);

void hkReferencedObjectLock_dtor(uint64_t *argument1)
{
  DeleteCriticalSection((void *)(argument1 + 5));
  *argument1 = reinterpret_cast<uint64_t>(DAT_142c4a7c0);
  return;
}
}   // namespace f4m_1414ba4c0

// @f4 0x1414ba4e0
// hkReferencedObjectLock::operator new   hkreferencedobject.cpp:47
namespace f4m_1414ba4f0 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkReferencedObjectLock_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1414ba4f0

// @f4 0x1414ba510
// hkReferencedObjectLock::operator delete   hkreferencedobject.cpp:47
namespace f4m_1414ba520 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkReferencedObjectLock_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1414ba520

// @f4 0x1414ba560
// hkReferencedObjectLock::`scalar deleting destructor'
namespace f4m_1414ba570 {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern char DAT_142c4a7c0;

struct Allocator_1414ba570
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* ptr, uint32_t size);
};

struct TlsData_1414ba570
{
    char pad00[0x58];
    Allocator_1414ba570* allocator;
};

struct Object_1414ba570
{
    void* vtable;
    char pad08[0x2];
    uint16_t size0a;
    char pad0c[0x1c];
    CRITICAL_SECTION cs28;
};

Object_1414ba570* hkReferencedObjectLock_scalar_deleting_destructor(Object_1414ba570* self, int flags)
{
    DeleteCriticalSection(&self->cs28);
    self->vtable = &DAT_142c4a7c0;

    if (flags & 1)
    {
        uint32_t size = 0x50;
        uint16_t stored = self->size0a;
        if (stored != 0xffff)
            size = stored;

        TlsData_1414ba570* tls = (TlsData_1414ba570*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        Allocator_1414ba570* allocator = tls->allocator;
        allocator->unk10(self, size);
    }

    return self;
}
}   // namespace f4m_1414ba570

// @f4 0x1414ba5f0
// hkReferencedObjectLock::lock   hkreferencedobject.cpp:59
namespace f4m_1414ba600 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* section);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct Cls_1414ba600 {
    uint8_t unk00[0x14];
    uint32_t lockCount;
    uint8_t unk18[0x10];
    uint8_t criticalSection[0x28];
};

struct TlsBlock_1414ba600 {
    uint8_t unk00[0x78];
    uint32_t marker;
};

extern "C" void hkReferencedObjectLock_lock(Cls_1414ba600* self)
{
    TlsBlock_1414ba600* tls = static_cast<TlsBlock_1414ba600*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    if (tls->marker == 0x23df4554U) {
        ++self->lockCount;
        return;
    }
    EnterCriticalSection(self->criticalSection);
    self->lockCount = 1;
    tls->marker = 0x23df4554U;
}
}   // namespace f4m_1414ba600

// @f4 0x1414ba650
// hkSingleton<hkReferencedObjectLock>::replaceInstance   hksingleton.h:34
namespace f4m_1414ba660 {
extern "C" void* hkSingleton_s_instance;

struct Cls_1414ba660 {
    void* vtable;
    volatile long refCount;
    uint16_t unk0c;
    uint16_t unk0e;
    uint16_t unk10;
};

extern "C" void hkSingleton_replaceInstance(Cls_1414ba660* obj)
{
    Cls_1414ba660* p = static_cast<Cls_1414ba660*>(hkSingleton_s_instance);
    if (p != nullptr && *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(p) + 0xa) != 0) {
        long old;
        long val;
        do {
            old = p->refCount;
            val = (old - 1) ^ old;
            val = (val & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&p->refCount, val, old) != old);
        if ((val & 0xFFFF) == 0) {
            void** vt = static_cast<void**>(p->vtable);
            typedef void (*Fn)(Cls_1414ba660*);
            Fn fn = reinterpret_cast<Fn>(vt[3]);
            fn(p);
        }
    }
    hkSingleton_s_instance = obj;
}
}   // namespace f4m_1414ba660

// @f4 0x1414ba6b0
// hkReferencedObjectLock::unlock   hkreferencedobject.cpp:75
namespace f4m_1414ba6c0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* section);

extern unsigned long hkMemoryRouter_s_memoryRouter;

// src: reasoned; the per-thread context keeps a lock marker at +0x78
struct ThreadContext_1414ba6c0 {
    char unk00[0x78];
    unsigned int owned;  // 78
};

struct Lock_1414ba6c0 {
    char unk00[0x14];
    int depth;            // 14
    char unk18[0x10];
    char section[0x28];   // 28
};

// src: Windows import (LeaveCriticalSection); drops one level and leaves the section at zero, clearing the thread marker. Name unknown.
void hkReferencedObjectLock_unlock(Lock_1414ba6c0* lock)
{
    ThreadContext_1414ba6c0* context = static_cast<ThreadContext_1414ba6c0*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    --lock->depth;
    if (lock->depth <= 0) {
        context->owned = 0;
        LeaveCriticalSection(lock->section);
    }
}
}   // namespace f4m_1414ba6c0

// @f4 0x142adfc10
// `dynamic initializer for 'hkBaseObjectTypeInfo''   hkreferencedobject.cpp:28
namespace f4m_142adfc20 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* getVtablehkBaseObject_f();
void finishLoadedObjecthkBaseObject_f();
void cleanupLoadedObjecthkBaseObject_f();

extern const char* hkBaseObjectTypeInfo_f;
extern const char* DAT_145b02a60;
extern void (*DAT_145b02a68)();
extern void (*DAT_145b02a70)();
extern void* DAT_145b02a78;
extern uint64_t DAT_145b02a80;

void init_hkBaseObjectTypeInfo()
{
    void* parent = getVtablehkBaseObject_f();
    DAT_145b02a80 = 0x10;
    hkBaseObjectTypeInfo_f = "hkBaseObject";
    DAT_145b02a60 = "!hkBaseObject";
    DAT_145b02a68 = finishLoadedObjecthkBaseObject_f;
    DAT_145b02a70 = cleanupLoadedObjecthkBaseObject_f;
    DAT_145b02a78 = parent;
}
}   // namespace f4m_142adfc20

// @f4 0x142adfc70
// `dynamic initializer for 'hkSingletonRegisterhkReferencedObjectLock''   hkreferencedobject.cpp:97
namespace f4m_142adfc80 {
extern unsigned char hkSingletonRegisterhkReferencedObjectLock_f[];
extern void* DAT_143829288;
extern void* hkSingletonInitList_f;

void* init_hkSingletonRegisterhkReferencedObjectLock()
{
    DAT_143829288 = hkSingletonInitList_f;
    hkSingletonInitList_f = hkSingletonRegisterhkReferencedObjectLock_f;
    return hkSingletonRegisterhkReferencedObjectLock_f;
}
}   // namespace f4m_142adfc80
