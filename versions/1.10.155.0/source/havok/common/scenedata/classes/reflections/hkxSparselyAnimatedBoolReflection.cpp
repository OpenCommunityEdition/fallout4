#include "f4_common.h"
#include <xmmintrin.h>
#include <new>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141ab8610
// finishLoadedObjecthkxSparselyAnimatedBool   hkxsparselyanimatedboolreflection.cpp:71
namespace f4m_141ab8620 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e07268;

void finishLoadedObjecthkxSparselyAnimatedBool_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e07268;
    }
}
}   // namespace f4m_141ab8620

// @f4 0x141ab8630
// cleanupLoadedObjecthkxSparselyAnimatedBool   hkxsparselyanimatedboolreflection.cpp:77
namespace f4m_141ab8640 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkxSparselyAnimatedBool_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141ab8640

// @f4 0x141ab8640
// getVtablehkxSparselyAnimatedBool   hkxsparselyanimatedboolreflection.cpp:81
namespace f4m_141ab8650 {
extern unsigned char DAT_142e07268[];

void* getVtablehkxSparselyAnimatedBool_f()
{
    return DAT_142e07268;
}
}   // namespace f4m_141ab8650

// @f4 0x141ab8650
// hkArray<hkBool,hkContainerHeapAllocator>::hkArray<hkBool,hkContainerHeapAllocator>   hkarray.h:327
namespace f4m_141ab8660 {
// src: PC_PDB_2019 0x141ab8660  hkArrayBase<hkBool>::hkArrayBase<hkBool>(hkFinishLoadedObjectFlag f)
struct hkArray_ctor
{
    hkArray_ctor();
};

hkArray_ctor::hkArray_ctor()
{
}
}   // namespace f4m_141ab8660

// @f4 0x141ab8660
// hkArrayBase<hkBool>::hkArrayBase<hkBool>   hkarray.h:291
namespace f4m_141ab8670 {
// src: PC_PDB_2019 0x141ab8670  hkArrayBase<hkBool>::hkArrayBase<hkBool>(hkFinishLoadedObjectFlag f)
struct hkArrayBase_ctor
{
    hkArrayBase_ctor();
};

hkArrayBase_ctor::hkArrayBase_ctor()
{
}
}   // namespace f4m_141ab8670

// @f4 0x141ab8670
// hkxSparselyAnimatedBool::hkxSparselyAnimatedBool   hkxsparselyanimatedbool.h:26
namespace f4m_141ab8680 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142e07268[];

Object* hkxSparselyAnimatedBool_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142e07268;
    return apArg1;
}
}   // namespace f4m_141ab8680

// @f4 0x141ab8680
// hkxSparselyAnimatedBool::~hkxSparselyAnimatedBool
namespace f4m_141ab8690 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    int m18; // +0x18
    int m1c; // +0x1c
    void* m20; // +0x20
    int m28; // +0x28
    int m2c; // +0x2c
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

extern unsigned char DAT_142c4a7c0[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];

void* hkxSparselyAnimatedBool_dtor(Object* apArg1)
{
    int value = apArg1->m2c;
    apArg1->m28 = 0;
    if (value >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m20, (value & 0x3fffffff) * 4);
    }
    apArg1->m20 = 0;
    apArg1->m2c = 0x80000000;
    int value2 = (&apArg1->m1c)[0];
    apArg1->m18 = 0;
    if (value2 >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m10, value2 & 0x3fffffff);
    }
    apArg1->m10 = 0;
    (&apArg1->m1c)[0] = 0x80000000;
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141ab8690

// @f4 0x141ab8720
// hkxSparselyAnimatedBool::operator delete   hkxsparselyanimatedbool.h:22
namespace f4m_141ab8730 {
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

void hkxSparselyAnimatedBool_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141ab8730

// @f4 0x141ab8770
// hkxSparselyAnimatedBool::`scalar deleting destructor'
namespace f4m_141ab8780 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

class hkMemoryRouter
{
public:
    uint8_t m_stack[0x50];
    hkMemoryAllocator* m_temp;
    hkMemoryAllocator* m_heap;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    uint16_t m_referenceCount;
    uint16_t m_memSize;
};

template <class T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkxSparselyAnimatedBool : public hkReferencedObject
{
public:
    virtual ~hkxSparselyAnimatedBool();

    void* hkxSparselyAnimatedBool_scalar_deleting_destructor(unsigned int flags);

    hkArray<bool> m_bools;
    hkArray<float> m_times;
};

// Scalar deleting destructor: destroy, then hand the block back to the thread's heap allocator.
void* hkxSparselyAnimatedBool::hkxSparselyAnimatedBool_scalar_deleting_destructor(unsigned int flags)
{
    this->hkxSparselyAnimatedBool::~hkxSparselyAnimatedBool();
    if (flags & 1)
    {
        int size = sizeof(hkxSparselyAnimatedBool);
        if (m_memSize != 0xFFFF)
            size = m_memSize;
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->m_heap->blockFree(this, size);
    }
    return this;
}
}   // namespace f4m_141ab8780

// @f4 0x142aea670
// `dynamic initializer for 'hkxSparselyAnimatedBoolClass''   hkxsparselyanimatedboolreflection.cpp:61
namespace f4m_142aea680 {
extern unsigned char hkxSparselyAnimatedBoolClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkxSparselyAnimatedBoolClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkxSparselyAnimatedBoolClass()
{
    hkClass_ctor(hkxSparselyAnimatedBoolClass_f, "hkxSparselyAnimatedBool", hkReferencedObjectClass_f, 48, 0, 0, 0, 0, hkxSparselyAnimatedBoolClass_Members, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142aea680

// @f4 0x142aea6e0
// `dynamic initializer for 'hkxSparselyAnimatedBoolTypeInfo''   hkxsparselyanimatedboolreflection.cpp:103
namespace f4m_142aea6f0 {
// The class description a Havok serializer registers at start-up.
// src: STRING "hkxSparselyAnimatedBool" (class name in the executable)
struct hkClassDescription {
    const char* name;        // 0x00
    const char* typeName;    // 0x08
    void* first;             // 0x10
    void* second;            // 0x18
    void* registered;        // 0x20
    uint64_t objectSize;     // 0x28
};

extern hkClassDescription hkxSparselyAnimatedBoolTypeInfo_f;
extern "C" void* getVtablehkxSparselyAnimatedBool_f();
extern "C" unsigned char finishLoadedObjecthkxSparselyAnimatedBool_2[];
extern "C" unsigned char cleanupLoadedObjecthkxSparselyAnimatedBool_2[];

// src: STRING "hkxSparselyAnimatedBool"
void hkxSparselyAnimatedBool_Register()
{
    void* registered = getVtablehkxSparselyAnimatedBool_f();
    hkxSparselyAnimatedBoolTypeInfo_f.name = "hkxSparselyAnimatedBool";
    hkxSparselyAnimatedBoolTypeInfo_f.typeName = "!hkxSparselyAnimatedBool";
    hkxSparselyAnimatedBoolTypeInfo_f.first = finishLoadedObjecthkxSparselyAnimatedBool_2;
    hkxSparselyAnimatedBoolTypeInfo_f.second = cleanupLoadedObjecthkxSparselyAnimatedBool_2;
    hkxSparselyAnimatedBoolTypeInfo_f.registered = registered;
    hkxSparselyAnimatedBoolTypeInfo_f.objectSize = 0x30;
}
}   // namespace f4m_142aea6f0
