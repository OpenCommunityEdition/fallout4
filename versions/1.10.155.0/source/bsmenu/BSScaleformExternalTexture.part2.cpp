#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSFixedString.h"
#include <atomic>
#include <new>
#include "Setting.h"
#include <string.h>

// @f4 0x142114310
// BSScaleformExternalTexture::BSScaleformExternalTexture   bsscaleformexternaltexture.cpp:17
namespace f4m_142114320 {
void BSFixedString_ctor(void*);

void* BSScaleformExternalTexture_ctor(void* apArg1)
{
    *(uintptr_t*)((uint8_t*)apArg1 + 0) = 0;
    *(int*)((uint8_t*)apArg1 + 8) = 0;
    BSFixedString_ctor((uint8_t*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace f4m_142114320

// @f4 0x142114340
// BSScaleformExternalTexture::~BSScaleformExternalTexture   bsscaleformexternaltexture.cpp:22
namespace f4m_142114350 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object3* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x28];
    void* m28; // +0x28
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern Object2* DAT_1458de410;
void* BSFixedString_dtor(void*);
void* BSFixedString_op_shift_left(void*, int);
int BSFixedString_QLength(void*);
void* BSScaleformImageLoader_RemoveTexture(void*, Object*);

void BSScaleformExternalTexture_dtor(Object* apArg1)
{
    int result;
    void* result2;
    Object3* value3;
    void* result3;
    void* result4;
    void* result5;
    Object3* value7;
    void* result6;
    if (apArg1->m0 == 0)
    {
        result = BSFixedString_QLength(&apArg1->m10);
        if (result == 0)
        {
            goto L_38;
        }
    }
    result2 = BSScaleformImageLoader_RemoveTexture(DAT_1458de410->m28, apArg1);
    L_38: ;
    if (apArg1->m0 != 0)
    {
        value3 = apArg1->m0;
        apArg1->m0 = 0;
        long count0 = _InterlockedDecrement((long*)&value3->m8);
        if (count0 == 0)
        {
            result3 = value3->vf1();
        }
    }
    result4 = BSFixedString_op_shift_left(&apArg1->m10, 0);
    result5 = BSFixedString_dtor(&apArg1->m10);
    if (apArg1->m0 != 0)
    {
        value7 = apArg1->m0;
        if (_InterlockedDecrement((long*)&apArg1->m0->m8) == 0)
        {
            result6 = value7->vf1();
        }
    }
}
}   // namespace f4m_142114350

// @f4 0x142114440
// BSScaleformExternalTexture::SetTexture   bsscaleformexternaltexture.cpp:46
namespace f4m_142114450 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object3* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x28];
    void* m28; // +0x28
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object4
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


extern Object2* DAT_1458de410;
void* BSFixedString_op_shift_left(void*, int);
int BSFixedString_QLength(void*);
bool BSScaleformImageLoader_AddTexture(void*, Object*);
void* BSScaleformImageLoader_RemoveTexture(void*, Object*);

bool BSScaleformExternalTexture_SetTexture(Object* apArg1, Object4* apArg2)
{
    int result;
    void* __restrict result2;
    Object3* value3;
    long result3;
    void* result4;
    void* result5;
    void* value7;
    Object3* value8;
    void* result6;
    if ((void*)apArg1->m0 != (void*)apArg2)
    {
        if (apArg1->m0 == 0)
        {
            result = BSFixedString_QLength(&apArg1->m10);
            if (0 == result)
            {
                goto L_46;
            }
        }
        result2 = BSScaleformImageLoader_RemoveTexture(DAT_1458de410->m28, apArg1);
        L_46: ;
        if (apArg1->m0 != 0)
        {
            value3 = apArg1->m0;
            apArg1->m0 = 0;
            result3 = _InterlockedExchangeAdd((long*)&value3->m8, -1);
            if ((result3 - 1) == 0)
            {
                result4 = value3->vf1();
            }
        }
        result5 = BSFixedString_op_shift_left(&apArg1->m10, 0);
        if ((void*)apArg1->m0 != (void*)apArg2)
        {
            value8 = apArg1->m0;
            if (0 != apArg2)
            {
                value7 = apArg1->m0;
                _InterlockedIncrement((long*)&apArg2->m8);
                value8 = (Object3*)value7;
            }
            (&apArg1->m0)[0] = (Object3*)apArg2;
            if (0 != value8)
            {
                long count0;
                count0 = _InterlockedDecrement((long*)&value8->m8);
                if (count0 == 0)
                {
                    result6 = value8->vf1();
                }
            }
        }
        if (apArg1->m0 != 0)
        {
            auto t1 = DAT_1458de410->m28;
            return BSScaleformImageLoader_AddTexture(t1, apArg1);
        }
    }
    return false;
}
}   // namespace f4m_142114450
