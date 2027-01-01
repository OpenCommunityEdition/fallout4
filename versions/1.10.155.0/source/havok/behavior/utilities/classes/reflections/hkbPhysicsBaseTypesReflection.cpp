#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x1419b54d0
// finishLoadedObjecthkbCharacterControllerSetup   hkbphysicsbasetypesreflection.cpp:77
namespace f4m_1419b54e0 {
void hkStringPtr_ctor(void* ptr);

void finishLoadedObjecthkbCharacterControllerSetup_f(void* object)
{
    if (object != 0)
        hkStringPtr_ctor((uint8_t*)object + 0x10);
}
}   // namespace f4m_1419b54e0

// @f4 0x1419b54f0
// cleanupLoadedObjecthkbCharacterControllerSetup   hkbphysicsbasetypesreflection.cpp:83
namespace f4m_1419b5500 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    void* m20; // +0x20
};


void hkStringPtr_dtor(void*);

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

void cleanupLoadedObjecthkbCharacterControllerSetup_f(Object* apArg1)
{
    if (apArg1->m20 != 0)
    {
        HkRemoveReference(apArg1->m20);
    }
    apArg1->m20 = 0;
    hkStringPtr_dtor(&apArg1->m10);
}
}   // namespace f4m_1419b5500

// @f4 0x1419b5550
// cleanupLoadedObjecthkbConstraintSetup   hkbphysicsbasetypesreflection.cpp:142
namespace f4m_1419b5560 {
// Nothing to unload for a ragdoll controller setup.
// src: PC_PDB_2019 0x1419b5560
void cleanupLoadedObjecthkbRagdollControllerSetup()
{
}
}   // namespace f4m_1419b5560

// @f4 0x1419b5560
// cleanupLoadedObjecthkbRagdollControllerSetup   hkbphysicsbasetypesreflection.cpp:201
namespace f4m_1419b5570 {
void cleanupLoadedObjecthkbRagdollControllerSetup_f()
{
}
}   // namespace f4m_1419b5570

// @f4 0x1419b5570
// finishLoadedObjecthkbRigidBodySetup   hkbphysicsbasetypesreflection.cpp:295
namespace f4m_1419b5580 {
void hkStringPtr_ctor(void* ptr);

void finishLoadedObjecthkbRigidBodySetup_f(void* object)
{
    if (object != 0)
        hkStringPtr_ctor((uint8_t*)object + 0x10);
}
}   // namespace f4m_1419b5580

// @f4 0x1419b5590
// cleanupLoadedObjecthkbRigidBodySetup   hkbphysicsbasetypesreflection.cpp:301
namespace f4m_1419b55a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void hkStringPtr_dtor(void*);

void cleanupLoadedObjecthkbRigidBodySetup_f(Object* apArg1)
{
    hkStringPtr_dtor(&apArg1->m10);
}
}   // namespace f4m_1419b55a0

// @f4 0x1419b55a0
// finishLoadedObjecthkbShapeSetup   hkbphysicsbasetypesreflection.cpp:410
namespace f4m_1419b55b0 {
void hkStringPtr_ctor(void* ptr);

void finishLoadedObjecthkbShapeSetup_f(void* object)
{
    if (object != 0)
        hkStringPtr_ctor((uint8_t*)object + 8);
}
}   // namespace f4m_1419b55b0

// @f4 0x1419b55c0
// cleanupLoadedObjecthkbShapeSetup   hkbphysicsbasetypesreflection.cpp:416
namespace f4m_1419b55d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void hkStringPtr_dtor(void*);

void cleanupLoadedObjecthkbShapeSetup_f(Object* apArg1)
{
    hkStringPtr_dtor(&apArg1->m8);
}
}   // namespace f4m_1419b55d0

// @f4 0x1419b55d0
// hkbCharacterControllerSetup::operator new   hkbphysicsbasetypes.h:237
namespace f4m_1419b55e0 {
// src: PC_PDB_2019 0x1419b55e0  static void* hkbShapeSetup::operator new(unsigned __int64, void* p)
void* hkbCharacterControllerSetup_op_new(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_1419b55e0

// @f4 0x1419b55e0
// hkbRigidBodySetup::operator new   hkbphysicsbasetypes.h:215
namespace f4m_1419b55f0 {
// src: PC_PDB_2019 0x1419b55f0  static void* hkbRigidBodySetup::operator new(unsigned __int64, void* p)
void* hkbRigidBodySetup_op_new(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_1419b55f0

// @f4 0x1419b55f0
// hkbShapeSetup::operator new   hkbphysicsbasetypes.h:174
namespace f4m_1419b5600 {
// src: PC_PDB_2019 0x1419b5600  static void* hkbShapeSetup::operator new(unsigned __int64, void* p)
void* hkbShapeSetup_op_new(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_1419b5600

// @f4 0x1419b5600
// hkbCharacterControllerSetup::operator delete   hkbphysicsbasetypes.h:237
namespace f4m_1419b5610 {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ThreadData_1419b5610
{
    uint8_t unk00[0x58];
    void* heapAllocator;
};

struct AllocatorVtable_1419b5610
{
    void* unk00;
    void* unk08;
    void (*deallocate)(void* allocator, void* object, uint32_t size);
};

void hkbCharacterControllerSetup_op_delete(void* object)
{
    if (object != 0)
    {
        ThreadData_1419b5610* threadData = (ThreadData_1419b5610*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* allocator = threadData->heapAllocator;
        ((AllocatorVtable_1419b5610*)*(void**)allocator)->deallocate(allocator, object, 0x28);
    }
}
}   // namespace f4m_1419b5610

// @f4 0x1419b5640
// hkbRigidBodySetup::operator delete   hkbphysicsbasetypes.h:215
namespace f4m_1419b5650 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkbRigidBodySetup_op_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x20));
  }
  return;
}
}   // namespace f4m_1419b5650

// @f4 0x1419b5680
// hkbShapeSetup::operator delete   hkbphysicsbasetypes.h:174
namespace f4m_1419b5690 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

void hkbShapeSetup_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace f4m_1419b5690

// @f4 0x1419b56c0
// hkbCharacterControllerSetup::`scalar deleting destructor'
namespace f4m_1419b56d0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    void* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x58];
    Object3* m58; // +0x58
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(Object*, int);
};


extern int hkMemoryRouter_s_memoryRouter;
void hkStringPtr_dtor(void*);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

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

Object* hkbCharacterControllerSetup_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m20 != 0)
    {
        HkRemoveReference(apArg1->m20);
    }
    apArg1->m20 = 0;
    hkStringPtr_dtor(&apArg1->m10);
    if ((apArg2 & 1) != 0)
    {
        Object2* result2 = (Object2*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result2->m58->vf2(apArg1, 0x28);
    }
    return apArg1;
}
}   // namespace f4m_1419b56d0

// @f4 0x1419b5760
// hkbRigidBodySetup::`scalar deleting destructor'
namespace f4m_1419b5770 {
extern uint32_t hkMemoryRouter_s_memoryRouter;

void hkStringPtr_dtor(void* context);

struct ArgContext_1419b5770
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct TaskObject_1419b5770
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(ArgContext_1419b5770* arg, uint32_t size);
};

struct ThreadContext_1419b5770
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
    uint64_t unk50;
    TaskObject_1419b5770* task;
};

ArgContext_1419b5770* hkbRigidBodySetup_scalar_deleting_destructor(ArgContext_1419b5770* arg, uint32_t flags)
{
    hkStringPtr_dtor(&arg->unk10);
    if ((flags & 1) != 0 && arg != 0)
    {
        ThreadContext_1419b5770* context = (ThreadContext_1419b5770*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        context->task->unk10(arg, 0x20);
    }
    return arg;
}
}   // namespace f4m_1419b5770

// @f4 0x1419b57b0
// hkbShapeSetup::`scalar deleting destructor'
namespace f4m_1419b57c0 {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern void* imp_TlsGetValue;

struct ThreadData_1419b57c0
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
    uint64_t unk50;
    void* allocator;
};

struct AllocatorBase_1419b57c0
{
    void* vtable;
};

struct AllocatorVtable_1419b57c0
{
    void* unk00;
    void* unk08;
    void (*free)(void* allocator, void* pointer, uint32_t size);
};

void hkStringPtr_dtor(void* object);

void* hkbShapeSetup_scalar_deleting_destructor(void* object, uint32_t flags)
{
    hkStringPtr_dtor((uint8_t*)object + 8);

    if ((flags & 1) != 0 && object != 0)
    {
        void* tls = ((void* (*)(uint32_t))imp_TlsGetValue)(hkMemoryRouter_s_memoryRouter);
        ThreadData_1419b57c0* threadData = (ThreadData_1419b57c0*)tls;
        AllocatorBase_1419b57c0* allocator = (AllocatorBase_1419b57c0*)threadData->allocator;
        AllocatorVtable_1419b57c0* vtable = (AllocatorVtable_1419b57c0*)allocator->vtable;
        vtable->free(allocator, object, 0x18);
    }

    return object;
}
}   // namespace f4m_1419b57c0

// @f4 0x142ae53b0
// `dynamic initializer for 'hkbCharacterControllerSetupClass''   hkbphysicsbasetypesreflection.cpp:67
namespace f4m_142ae53c0 {
extern unsigned char hkbCharacterControllerSetupClass_Members[];
extern unsigned char hkbCharacterControllerSetupClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbCharacterControllerSetupClass()
{
    hkClass_ctor(hkbCharacterControllerSetupClass_f, "hkbCharacterControllerSetup", 0, 40, 0, 0, 0, 0, hkbCharacterControllerSetupClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142ae53c0

// @f4 0x142ae5410
// `dynamic initializer for 'hkbConstraintSetupClass''   hkbphysicsbasetypesreflection.cpp:132
namespace f4m_142ae5420 {
extern unsigned char hkbConstraintSetupEnums[];
extern unsigned char hkbConstraintSetupClass_Members_f[];
extern unsigned char hkbConstraintSetupClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbConstraintSetupClass()
{
    hkClass_ctor(hkbConstraintSetupClass_f, "hkbConstraintSetup", 0, 1, 0, 0, hkbConstraintSetupEnums, 1, hkbConstraintSetupClass_Members_f, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae5420

// @f4 0x142ae5480
// `dynamic initializer for 'hkbConstraintSetupClass_Members''   hkbphysicsbasetypesreflection.cpp:115
namespace f4m_142ae5490 {
extern uint64_t hkbConstraintSetupTypeEnum;
extern uint64_t DAT_143839cf0;

void init_hkbConstraintSetupClass_Members()
{
    DAT_143839cf0 = hkbConstraintSetupTypeEnum;
}
}   // namespace f4m_142ae5490

// @f4 0x142ae5490
// `dynamic initializer for 'hkbRagdollControllerSetupClass''   hkbphysicsbasetypesreflection.cpp:191
namespace f4m_142ae54a0 {
extern unsigned char hkbRagdollControllerSetupEnums[];
extern unsigned char hkbRagdollControllerSetupClass_Members_f[];
extern unsigned char hkbRagdollControllerSetupClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbRagdollControllerSetupClass()
{
    hkClass_ctor(hkbRagdollControllerSetupClass_f, "hkbRagdollControllerSetup", 0, 1, 0, 0, hkbRagdollControllerSetupEnums, 1, hkbRagdollControllerSetupClass_Members_f, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae54a0

// @f4 0x142ae5500
// `dynamic initializer for 'hkbRagdollControllerSetupClass_Members''   hkbphysicsbasetypesreflection.cpp:174
namespace f4m_142ae5510 {
extern uint64_t hkbRagdollControllerSetupTypeEnum;
extern uint64_t DAT_143839d48;

void init_hkbRagdollControllerSetupClass_Members()
{
    DAT_143839d48 = hkbRagdollControllerSetupTypeEnum;
}
}   // namespace f4m_142ae5510

// @f4 0x142ae5510
// `dynamic initializer for 'hkbRigidBodySetupClass''   hkbphysicsbasetypesreflection.cpp:285
namespace f4m_142ae5520 {
extern unsigned char hkbRigidBodySetupEnums[];
extern unsigned char hkbRigidBodySetup_Default[];
extern unsigned char hkbRigidBodySetupClass_Members_f[];
extern unsigned char hkbRigidBodySetupClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, int);

void init_hkbRigidBodySetupClass()
{
    hkClass_ctor(hkbRigidBodySetupClass_f, "hkbRigidBodySetup", 0, 32, 0, 0, hkbRigidBodySetupEnums, 1, hkbRigidBodySetupClass_Members_f, 3, hkbRigidBodySetup_Default, 0, 0, 0);
}
}   // namespace f4m_142ae5520

// @f4 0x142ae5580
// `dynamic initializer for 'hkbRigidBodySetupClass_Members''   hkbphysicsbasetypesreflection.cpp:247
namespace f4m_142ae5590 {
extern uint64_t hkbRigidBodySetupTypeEnum;
extern uint64_t DAT_143839dc8;

void init_hkbRigidBodySetupClass_Members()
{
    DAT_143839dc8 = hkbRigidBodySetupTypeEnum;
}
}   // namespace f4m_142ae5590

// @f4 0x142ae5590
// `dynamic initializer for 'hkbShapeSetupClass''   hkbphysicsbasetypesreflection.cpp:400
namespace f4m_142ae55a0 {
extern unsigned char hkbShapeSetupEnums[];
extern unsigned char hkbShapeSetup_Default[];
extern unsigned char hkbShapeSetupClass_Members_f[];
extern unsigned char hkbShapeSetupClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, int);

void init_hkbShapeSetupClass()
{
    hkClass_ctor(hkbShapeSetupClass_f, "hkbShapeSetup", 0, 24, 0, 0, hkbShapeSetupEnums, 1, hkbShapeSetupClass_Members_f, 4, hkbShapeSetup_Default, 0, 0, 0);
}
}   // namespace f4m_142ae55a0

// @f4 0x142ae5600
// `dynamic initializer for 'hkbShapeSetupClass_Members''   hkbphysicsbasetypesreflection.cpp:362
namespace f4m_142ae5610 {
extern uint64_t hkbShapeSetupTypeEnum;
extern uint64_t DAT_143839ee8;

void init_hkbShapeSetupClass_Members()
{
    DAT_143839ee8 = hkbShapeSetupTypeEnum;
}
}   // namespace f4m_142ae5610
