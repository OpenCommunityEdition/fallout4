#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <new>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "hkPlanarPrelude.h"

// @f4 0x141dc1f40
// hknpBSMouseSpringAction::hknpBSMouseSpringAction   hknpbsmousespringaction.cpp:37
namespace f4m_141dc1f50 {
struct Object_141dc1f50;
struct Object2_141dc1f50;

struct Object_141dc1f50
{
    __m128 m0; // +0x0
    __m128 m10; // +0x10
    __m128 m20; // +0x20
    __m128 m30; // +0x30
    __m128 m40; // +0x40
    __m128 m50; // +0x50
    __m128 m60; // +0x60
    __m128 m70; // +0x70
    __m128 m80; // +0x80
    int m90; // +0x90
    int m94; // +0x94
    int m98; // +0x98
    int m9c; // +0x9c
    int ma0; // +0xa0
    int ma4; // +0xa4
};

struct Object2_141dc1f50
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    int m18; // +0x18
    uint8_t pad1c[0x4];
    __m128 m20; // +0x20
    __m128 m30; // +0x30
    __m128 m40; // +0x40
    __m128 m50; // +0x50
    __m128 m60; // +0x60
    __m128 m70; // +0x70
    __m128 m80; // +0x80
    __m128 m90; // +0x90
    __m128 ma0; // +0xa0
    __m128 mb0; // +0xb0
    int mc0; // +0xc0
    int mc4; // +0xc4
    int mc8; // +0xc8
    int mcc; // +0xcc
    int md0; // +0xd0
};


extern __m128 DAT_143828670;
extern unsigned char DAT_142e43838[];

Object2_141dc1f50* hknpBSMouseSpringAction_ctor(Object2_141dc1f50* apArg1, Object_141dc1f50* apArg2)
{
    int value = apArg2->m90;
    apArg1->m8 = 0xffff0001;
    apArg1->m10 = 0;
    apArg1->m18 = value;
    apArg1->m0 = DAT_142e43838;
    __m128 value2 = apArg2->m10;
    __m128 value3 = apArg2->m20;
    __m128 value4 = apArg2->m30;
    apArg1->m20 = apArg2->m0;
    apArg1->m30 = value2;
    apArg1->m40 = value3;
    apArg1->m50 = value4;
    apArg1->m60 = apArg2->m40;
    apArg1->m70 = apArg2->m50;
    apArg1->m80 = apArg2->m60;
    apArg1->m90 = apArg2->m70;
    apArg1->ma0 = apArg2->m80;
    apArg1->mc0 = apArg2->m94;
    apArg1->mc4 = apArg2->m98;
    apArg1->mc8 = apArg2->m9c;
    apArg1->mcc = apArg2->ma0;
    apArg1->md0 = apArg2->ma4;
    apArg1->mb0 = DAT_143828670;
    return apArg1;
}
}   // namespace f4m_141dc1f50

// @f4 0x141dc2010
// hknpBSMouseSpringAction::applyAction   hknpbsmousespringaction.cpp:160
namespace f4m_141dc2020 {
void hknpBSMouseSpringAction_applyAction(void*, void*, void*, unsigned char);

int hknpBSMouseSpringAction_applyAction_2(void* apArg1, void* apArg2, void* apArg3)
{
    hknpBSMouseSpringAction_applyAction(apArg1, apArg2, apArg3, 1);
    return 0;
}
}   // namespace f4m_141dc2020

// @f4 0x141dc2030
// hknpBSMouseSpringAction::applyActionForPhysicsUpdate   hknpbsmousespringaction.cpp:148
namespace f4m_141dc2040 {
void hknpBSMouseSpringAction_applyAction(void*, void*, void*, int);

int hknpBSMouseSpringAction_applyActionForPhysicsUpdate(void* apArg1, void* apArg2, void* apArg3)
{
    hknpBSMouseSpringAction_applyAction(apArg1, apArg2, apArg3, 0);
    return 0;
}
}   // namespace f4m_141dc2040

// @f4 0x141dc2050
// hknpBSMouseSpringAction::setWorldPosition   hknpbsmousespringaction.cpp:170
namespace f4m_141dc2060 {
struct Object_141dc2060
{
    uint8_t unk00[0x90];   
    __m128 value;          
};

void hknpBSMouseSpringAction_setWorldPosition(Object_141dc2060* object, const __m128* value)
{
    object->value = *value;
}
}   // namespace f4m_141dc2060

// @f4 0x141dc2070
// hknpBSMouseSpringAction::setGoalRotation   hknpbsmousespringaction.cpp:196
namespace f4m_141dc2080 {
struct Float4_141dc2080
{
    __m128 v;                            
};

struct Float3x4_141dc2080
{
    Float4_141dc2080 r0;                 
    Float4_141dc2080 r1;                 
    Float4_141dc2080 r2;                 
};

struct Float4x4_141dc2080
{
    Float3x4_141dc2080 rows;             
    Float4_141dc2080 r3;                 
};

struct OutputObject_141dc2080
{
    uint64_t unk00;                      
    uint64_t unk08;                      
    uint64_t unk10;                      
    uint64_t unk18;                      
    Float4x4_141dc2080 source;           
    Float3x4_141dc2080 result;           
};

void hkTransformf_setMul(Float4x4_141dc2080* out, void* third, Float4x4_141dc2080* source);
void hkMatrix3f_mul(Float4x4_141dc2080* out, void* second);

void hknpBSMouseSpringAction_setGoalRotation(OutputObject_141dc2080* output, void* second, void* third)
{
    Float4x4_141dc2080 local;
    hkTransformf_setMul(&local, third, &output->source);
    hkMatrix3f_mul(&local, second);
    output->result = local.rows;
}
}   // namespace f4m_141dc2080

// @f4 0x141dc20d0
// hknpBSMouseSpringAction::getWorldPosition   hknpbsmousespringaction.cpp:178
namespace f4m_141dc20e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x90];
    unsigned char m90; // +0x90
};


void* hknpBSMouseSpringAction_getWorldPosition(Object* apArg1)
{
    return &apArg1->m90;
}
}   // namespace f4m_141dc20e0

// @f4 0x141dc20e0
// hknpBSMouseSpringAction::getLocalPosition   hknpbsmousespringaction.cpp:186
namespace f4m_141dc20f0 {
struct Object;

struct Object
{
    uint8_t pad0[0xa0];
    unsigned char ma0; // +0xa0
};


void* hknpBSMouseSpringAction_getLocalPosition(Object* apArg1)
{
    return &apArg1->ma0;
}
}   // namespace f4m_141dc20f0

// @f4 0x141dc2630
// hknpBSMouseSpringAction::operator delete   hknpbsmousespringaction.h:59
namespace f4m_141dc2640 {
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

void hknpBSMouseSpringAction_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141dc2640

// @f4 0x141dc2680
// hknpBSMouseSpringAction::`scalar deleting destructor'
namespace f4m_141dc2690 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct hknpBSMouseSpringAction;
struct hkMemoryRouter;
struct hkMemoryAllocator;

struct hknpBSMouseSpringAction
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned short m_memSize; // +0xa, upper half of m_memSizeAndRefCount
};

struct hkMemoryRouter
{
    uint8_t pad0[0x58];
    hkMemoryAllocator* m_heap; // +0x58
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void vf1();
    virtual void* blockFree(void*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
// hkBaseObject's vtable
extern unsigned char DAT_142c4a7c0[];
extern "C" __declspec(dllimport) hkMemoryRouter* __stdcall TlsGetValue(int);

// src: PC_PDB_2019 0x141dc2690 (hknpBSMouseSpringAction scalar deleting destructor)
void* hknpBSMouseSpringAction_ScalarDeletingDestructor(hknpBSMouseSpringAction* self, unsigned char flags)
{
    self->m0 = DAT_142c4a7c0;
    if ((flags & 1) != 0)
    {
        int value = 0xe0;
        if (self->m_memSize != 0xffff)
        {
            value = self->m_memSize;
        }
        hkMemoryRouter* result = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result->m_heap->blockFree(self, value);
    }
    return self;
}
}   // namespace f4m_141dc2690

// @f4 0x142af8bb0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142af8bc0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142af8bc0

// @f4 0x142af8bd0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142af8be0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_1465653e4;
extern float DAT_1465653e8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_1465653e4 = fBS2HkScaleSC_f;
	DAT_1465653e8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142af8be0
