#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>

// @f4 0x14204ffc0
// UIMessageDataFactory::CreateT<BSUIScaleformData>   iuimessagedata.h:32
namespace f4m_14204ffd0 {
struct Object_14204ffd0;
struct Object2_14204ffd0;

struct Object_14204ffd0
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
};

struct Object2_14204ffd0
{
    void* m0; // +0x0
};

extern int DAT_1438cce00;
extern unsigned char DAT_142eaee80[];
extern unsigned char DAT_1438cc980[];
Object_14204ffd0* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* UIMessage_ctor(Object_14204ffd0*);

void* UIMessageDataFactory_CreateT(Object2_14204ffd0* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Object_14204ffd0* result2 = (Object_14204ffd0*)(MemoryManager_Allocate(DAT_1438cc980, 0 + 0x20, 0, 0));
    if (result2 != 0)
    {
        UIMessage_ctor(result2);
        result2->m18 = 0;
        result2->m0 = DAT_142eaee80;
        apArg1->m0 = result2;
        return apArg1;
    }
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace f4m_14204ffd0

// @f4 0x1420500b0
// BSUIScaleformData::BSUIScaleformData   bsuimessagedata.h:64
namespace f4m_1420500c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
};

extern unsigned char DAT_142eaee80[];
void UIMessage_ctor(void*);

void* BSUIScaleformData_ctor(Object* apArg1)
{
    UIMessage_ctor(apArg1);
    apArg1->m0 = DAT_142eaee80;
    apArg1->m18 = 0;
    return apArg1;
}
}   // namespace f4m_1420500c0

// @f4 0x142050160
// BSUIScaleformData::`scalar deleting destructor'
namespace f4m_142050170 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c9c110[];
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void UIMessage_dtor(Object*, int);

void* BSUIScaleformData_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142c9c110;
    UIMessage_dtor(apArg1, apArg2);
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
}   // namespace f4m_142050170

// @f4 0x142b14ff0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_array.h:61
namespace f4m_142b15000 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142b15000()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142b15000
