#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x140644850
// Atmosphere::Atmosphere   atmosphere.cpp:46
namespace f4m_140644860 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


class RefObject_140644860
{
public:
    virtual void v0();
    virtual void DeleteThis();
    volatile long refCount;     // 0x08
};

class Base_FUN_140658b80
{
public:
    Base_FUN_140658b80() throw();
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    char pad[8];                // 0x08
};

struct Ptr_140644860
{
    RefObject_140644860* p;
    Ptr_140644860() throw() : p(0) {}
    void Reset() throw()
    {
        RefObject_140644860* old = p;
        if (old)
        {
            p = 0;
            if (AtomicDecrement(&old->refCount) == 0)
                old->DeleteThis();
        }
    }
};

class Atmosphere : public Base_FUN_140658b80
{
public:
    Atmosphere() throw();

    Ptr_140644860 a;            // 0x10
    Ptr_140644860 b;            // 0x18
    Ptr_140644860 c;            // 0x20
    Ptr_140644860 d;            // 0x28
    bool flag;                  // 0x30
};

Atmosphere::Atmosphere() throw()
{
    a.Reset();
    d.Reset();
    c.Reset();
    b.Reset();
    flag = true;
}
}   // namespace f4m_140644860

// @f4 0x140644910
// Atmosphere::~Atmosphere   atmosphere.cpp:57
namespace f4m_140644920 {
struct Atmosphere;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Atmosphere
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object3* m10; // +0x10
    Object2* m18; // +0x18
    Object5* m20; // +0x20
    Object4* m28; // +0x28
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern unsigned char DAT_142cbf5b8[];
void SkyObject_dtor(void*);

void Atmosphere_dtor(Atmosphere* apThis)
{
    apThis->m0 = DAT_142cbf5b8;
    if (apThis->m18 != 0)
    {
        Object2* value = apThis->m18;
        apThis->m18 = 0;
        long count0 = _InterlockedDecrement((long*)&value->m8);
        if (count0 == 0)
        {
            value->vf1();
        }
    }
    if (apThis->m10 != 0)
    {
        Object3* value3 = apThis->m10;
        apThis->m10 = 0;
        if (_InterlockedDecrement((long*)&value3->m8) == 0)
        {
            value3->vf1();
        }
    }
    if (apThis->m28 != 0)
    {
        Object4* value5 = apThis->m28;
        apThis->m28 = 0;
        if (_InterlockedDecrement((long*)&value5->m8) == 0)
        {
            value5->vf1();
        }
    }
    if (apThis->m20 != 0)
    {
        Object5* value7 = apThis->m20;
        apThis->m20 = 0;
        if (_InterlockedDecrement((long*)&value7->m8) == 0)
        {
            value7->vf1();
        }
    }
    if (apThis->m28 != 0)
    {
        Object4* value9 = apThis->m28;
        if (_InterlockedDecrement((long*)&apThis->m28->m8) == 0)
        {
            value9->vf1();
        }
    }
    if (apThis->m20 != 0)
    {
        Object5* value11 = apThis->m20;
        if (_InterlockedDecrement((long*)&apThis->m20->m8) == 0)
        {
            value11->vf1();
        }
    }
    if (apThis->m18 != 0)
    {
        Object2* value13 = apThis->m18;
        if (_InterlockedDecrement((long*)&apThis->m18->m8) == 0)
        {
            value13->vf1();
        }
    }
    if (apThis->m10 != 0)
    {
        Object3* value15 = apThis->m10;
        if (_InterlockedDecrement((long*)&apThis->m10->m8) == 0)
        {
            value15->vf1();
        }
    }
    SkyObject_dtor(apThis);
}
}   // namespace f4m_140644920

// @f4 0x140645560
// Atmosphere::`scalar deleting destructor'
namespace f4m_140645570 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void Atmosphere_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* Atmosphere_scalar_deleting_destructor(void* object, uint32_t flags)
{
    Atmosphere_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140645570

// @f4 0x1429da0d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_1429da0e0 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_1429da0e0

// @f4 0x1429da0e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429da0f0 {
extern uint8_t destroy_MaxKeyValue_5;
void* atexit_f(void*);

void* init_MaxKeyValue_5(void) {
    return atexit_f(&destroy_MaxKeyValue_5);
}
}   // namespace f4m_1429da0f0

// @f4 0x142b70860
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142b70870 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_9()
{
}
}   // namespace f4m_142b70870

// @f4 0x142b70870
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b70880 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_10()
{
}
}   // namespace f4m_142b70880
