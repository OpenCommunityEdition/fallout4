#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x142895ea0
// ImageSpaceEffectPipboyScreen::~ImageSpaceEffectPipboyScreen   imagespaceeffectpipboyscreen.cpp:43
namespace f4m_142895eb0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    Object2* m30; // +0x30
    uint8_t pad38[0x2];
    unsigned short m3a; // +0x3a
    unsigned short m3c; // +0x3c
    uint8_t pad3e[0xa];
    Object4* m48; // +0x48
    uint8_t pad50[0x60];
    Object6* mb0; // +0xb0
    Object5* mb8; // +0xb8
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    virtual void* vf0(int);
};

struct Object4
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    void* m18; // +0x18
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object6
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_14309a278[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* ImageSpaceTexture_dtor(void*);
void ImageSpaceEffect_dtor(void*);

void ImageSpaceEffectPipboyScreen_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_14309a278;
    if (apArg1->m30->m0 != 0)
    {
        apArg1->m30->m0->vf0(1);
        if (0 >= apArg1->m3a)
        {
            apArg1->m3a = 1;
        }
        else
        {
            if (apArg1->m30->m0 != 0)
            {
                apArg1->m3c += 0xffff;
            }
        }
        apArg1->m30->m0 = 0;
    }
    void* value7 = apArg1->m48->m10;
    if (apArg1->m48->m10 != 0)
    {
        void* value3 = apArg1->m48->m10;
        ImageSpaceTexture_dtor(apArg1->m48->m10);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, value3, 0);
        value7 = value3;
    }
    void* value12 = apArg1->m48->m18;
    if (apArg1->m48->m18 != 0)
    {
        void* value8 = apArg1->m48->m18;
        ImageSpaceTexture_dtor(apArg1->m48->m18);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, value8, 0);
        value12 = value8;
    }
    if (apArg1->mb8 != 0)
    {
        Object5* value13 = apArg1->mb8;
        long count0 = _InterlockedDecrement((long*)&apArg1->mb8->m8);
        if (count0 == 0)
        {
            value13->vf1();
        }
    }
    if (apArg1->mb0 != 0)
    {
        Object6* value15 = apArg1->mb0;
        if (_InterlockedDecrement((long*)&apArg1->mb0->m8) == 0)
        {
            value15->vf1();
        }
    }
    ImageSpaceEffect_dtor(apArg1);
}
}   // namespace f4m_142895eb0

// @f4 0x142896600
// ImageSpaceTexture::`scalar deleting destructor'
namespace f4m_142896610 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void ImageSpaceTexture_dtor(void*, int);

void* ImageSpaceTexture_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    ImageSpaceTexture_dtor(apArg1, apArg2);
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
}   // namespace f4m_142896610
