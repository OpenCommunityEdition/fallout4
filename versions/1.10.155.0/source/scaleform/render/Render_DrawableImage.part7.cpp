#include "f4_common.h"
#include <cstdint>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>
#include <new>
#include <string.h>
#include <stddef.h>

// @f4 0x1422d2d60
// Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_Clear,Scaleform::Render::DICommand>::DICommandImpl<Scaleform::Render::DICommand_Clear,Scaleform::Render::DICommand>
namespace f4m_1422d2d70 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(Object2*);
};

extern unsigned char DAT_142ee6ad0[];
extern unsigned char DAT_142ee6bc0[];

void* Render_DICommandImpl_ctor(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->vf1(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = DAT_142ee6bc0;
    return apArg1;
}
}   // namespace f4m_1422d2d70

// @f4 0x1422d2fe0
// Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_FloodFill,Scaleform::Render::DICommand>::DICommandImpl<Scaleform::Render::DICommand_FloodFill,Scaleform::Render::DICommand>
namespace f4m_1422d2ff0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(Object2*);
};

extern unsigned char DAT_142ee6ad0[];
extern unsigned char DAT_142ee71c0[];

void* Render_DICommandImpl_ctor_9(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->vf1(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = DAT_142ee71c0;
    return apArg1;
}
}   // namespace f4m_1422d2ff0

// @f4 0x1422d3440
// Scaleform::Render::DICommandImpl<Scaleform::Render::DICommand_PerlinNoise,Scaleform::Render::DICommand>::DICommandImpl<Scaleform::Render::DICommand_PerlinNoise,Scaleform::Render::DICommand>
namespace f4m_1422d3450 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(Object2*);
};

extern unsigned char DAT_142ee6ad0[];
extern unsigned char DAT_142ee77a0[];

void* Render_DICommandImpl_ctor_23(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = DAT_142ee6ad0;
    if (apArg2->m8 != 0)
    {
        apArg2->m8->vf1(apArg2);
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m0 = DAT_142ee77a0;
    return apArg1;
}
}   // namespace f4m_1422d3450

// @f4 0x1422d3720
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_ColorTransform>::DICommand_SourceRectImpl<Scaleform::Render::DICommand_ColorTransform>
namespace f4m_1422d3730 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee6fa0[];
void Render_DICommand_SourceRect_ctor(void*);

void* Render_DICommand_SourceRectImpl_ctor_2(Object* apArg1)
{
    Render_DICommand_SourceRect_ctor(apArg1);
    apArg1->m0 = DAT_142ee6fa0;
    return apArg1;
}
}   // namespace f4m_1422d3730

// @f4 0x1422d3900
// Scaleform::Render::DICommand_SourceRectImpl<Scaleform::Render::DICommand_PaletteMap>::DICommand_SourceRectImpl<Scaleform::Render::DICommand_PaletteMap>
namespace f4m_1422d3910 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ee76e0[];
void Render_DICommand_SourceRect_ctor(void*);

void* Render_DICommand_SourceRectImpl_ctor_8(Object* apArg1)
{
    Render_DICommand_SourceRect_ctor(apArg1);
    apArg1->m0 = DAT_142ee76e0;
    return apArg1;
}
}   // namespace f4m_1422d3910
