#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x140658b70
// SkyObject::SkyObject   skyobject.cpp:27
namespace f4m_140658b80 {
struct Object
{
	void** pVtable;
	volatile unsigned __int64 u8;
};
extern void* DAT_142cc0228[];

Object* SkyObject_ctor(Object* apThis)
{
	apThis->pVtable = DAT_142cc0228;
	apThis->u8 = 0;
	return apThis;
}
}   // namespace f4m_140658b80

// @f4 0x140658b90
// SkyObject::~SkyObject   skyobject.cpp:34
namespace f4m_140658ba0 {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface140658ba0_46 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface140658ba0_31 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

extern unsigned char DAT_142cc0228[];

void SkyObject_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cc0228);
    const uint64_t value231 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value231 == 0)) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = 0;
        const uint32_t atomicValue401 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value231)->value));
        if (!(atomicValue401 != 0)) {
            const uint64_t value461 = *reinterpret_cast<const uint64_t*>(value231);
            reinterpret_cast<DispatchInterface140658ba0_31*>(value231)->Invoke();
        }
    }
    const uint64_t value521 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value521 == 0)) {
        const uint32_t atomicValue611 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value521)->value));
        if (!(atomicValue611 != 0)) {
            const uint64_t value671 = *reinterpret_cast<const uint64_t*>(value521);
            reinterpret_cast<DispatchInterface140658ba0_46*>(value521)->Invoke();
        }
    }
}
}   // namespace f4m_140658ba0

// @f4 0x140658bf0
// SkyObject::GetRoot   skyobject.cpp:43
namespace f4m_140658c00 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* SkyObject_GetRoot(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140658c00

// @f4 0x140658c00
// SkyObject::InitSkyObj   skyobject.cpp:52
namespace f4m_140658c10 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
    uint8_t padc[0xfc];
    __int64 m108; // +0x108
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void* vf58(void*, unsigned char);
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Allocate(void*, int, int, unsigned char);
void* MemoryManager_UpdateInitState(void*, void*);
Object2* NiNode_ctor(void*, int);

void SkyObject_InitSkyObj(Object* apArg1, Object4* apArg2)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result2 = MemoryManager_Allocate(DAT_1438cc980, 0x140, 0x10, 1);
    Object2* value4 = (Object2*)result2;
    if (result2 != 0)
    {
        Object2* result3 = (Object2*)(NiNode_ctor(result2, 0));
        value4 = result3;
    }
    if ((void*)apArg1->m8 != (void*)value4)
    {
        Object3* value6 = apArg1->m8;
        if (value4 != 0)
        {
            void* value5 = apArg1->m8;
            _InterlockedIncrement((long*)&value4->m8);
            value6 = (Object3*)value5;
        }
        apArg1->m8 = (Object3*)value4;
        if (value6 != 0)
        {
            long count0 = _InterlockedDecrement((long*)&value6->m8);
            if (count0 == 0)
            {
                value6->vf1();
            }
        }
    }
    apArg1->m8->m108 |= 2;
    apArg1->m8->m108 |= 0x20;
    if (apArg2 != 0)
    {
        apArg2->vf58(apArg1->m8, 1);
    }
}
}   // namespace f4m_140658c10

// @f4 0x140658cc0
// SkyObject::Update   skyobject.cpp:68
namespace f4m_140658cd0 {
// src: RTTI .?AVSkyObject@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class SkyObject {
public:
    virtual void SkyObject_Update();  // vtable slot 2
};

// Does nothing in this class.
void SkyObject::SkyObject_Update()
{
}
}   // namespace f4m_140658cd0

// @f4 0x140658cd0
// SkyObject::SetDisplayObject   skyobject.cpp:73
namespace f4m_140658ce0 {
extern "C" void SkyObject_SetDisplayObject(void* rcx, uint8_t r8)
{
    struct InnerStruct {
        uint8_t unk00[0x108];
        uint64_t value;
    };

    struct OuterStruct {
        uint8_t unk00[0x8];
        InnerStruct* inner;
    };

    OuterStruct* outer = (OuterStruct*)rcx;
    InnerStruct* inner = outer->inner;

    if (r8 != 0)
    {
        inner->value |= 0x20;
    }
    else
    {
        inner->value &= 0xffffffffffffffdf;
    }
}
}   // namespace f4m_140658ce0

// @f4 0x140658cf0
// SkyObject::`scalar deleting destructor'
namespace f4m_140658d00 {
extern "C" const void* const DAT_142cc0228[];

extern "C" int DAT_1438cce00;
extern "C" uint64_t DAT_1438cc980;

struct RefCountedHandle_140658d00
{
    virtual void unk00();
    virtual void unk08();

    long refCount;              
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, void* object, int mode);

// src: RTTI
class SkyObject
{
public:
    const void* const* vtable;  
    RefCountedHandle_140658d00* unk08;    

    void* SkyObject_scalar_deleting_destructor(uint32_t flags);
};

void* SkyObject::SkyObject_scalar_deleting_destructor(uint32_t flags)
{
    vtable = DAT_142cc0228;

    RefCountedHandle_140658d00* old = unk08;
    if (old) {
        unk08 = 0;
        long count0 = _InterlockedDecrement(&old->refCount);
        if (count0 == 0)
            old->unk08();
    }

    RefCountedHandle_140658d00* current = unk08;
    if (current) {
        if (_InterlockedDecrement(&current->refCount) == 0)
            current->unk08();
    }

    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_140658d00
