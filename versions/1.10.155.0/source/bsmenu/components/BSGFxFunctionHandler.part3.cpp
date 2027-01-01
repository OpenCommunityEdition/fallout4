#include "f4_common.h"
#include "BSTArray.h"
#include <memory>
#include <string.h>

// @f4 0x1420f0480
// BSGFxFunctionBase::BSGFxFunctionBase   bsgfxfunctionhandler.cpp:80
namespace f4m_1420f0490 {
// rewrite: vol (insights L0646)

// src: PC_PDB_2019 0x1420f0490 (declaration types; members are read and written at byte offsets)

extern uint64_t Scaleform_Memory_pGlobalHeap;
extern uint8_t DAT_142d274a0[];
extern uint8_t DAT_142eb43c0[];
extern uint8_t DAT_142eb43d8[];
void BSFixedStringCS_ctor(uint8_t*);
void BSFixedStringCS_ctor_2(uint8_t*, uint8_t*);
void BSGFxFunctionHandler_InitFunctionHandler(uint8_t*, uint8_t*, uint8_t*, uint8_t*);

struct Vol1420f0490_8_uint32_t
{
    uint8_t pad0[0x8];
    uint32_t volatile f;
};

struct Vol1420f0490_0_uint64_t
{
    uint64_t volatile f;
};

uint64_t BSGFxFunctionBase_ctor(uint8_t* a0, uint64_t a1, uint64_t a2, uint64_t a3)
{
    uint64_t v0;
    uint64_t t0;
    uint64_t t1;
    uint64_t r2;
    uint8_t* t3;
    uint64_t t4;
    *(uint64_t*)(a0) = (uint64_t)DAT_142eb43d8;
    t0 = Scaleform_Memory_pGlobalHeap;
    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0);
    r2 = ((uint64_t (*)(uint64_t, uint32_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0x50))(t0, (0 + 0x60), 0);
    t3 = *(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0x50);
    if ((r2 != (uint64_t)0)) {
        *(uint64_t*)((uint8_t*)(uint8_t*)r2) = (uint64_t)DAT_142d274a0;
        ((Vol1420f0490_8_uint32_t*)((uint8_t*)(uint8_t*)r2))->f = 1;
        ((Vol1420f0490_0_uint64_t*)((uint8_t*)(uint8_t*)r2))->f = (uint64_t)DAT_142eb43c0;
        ((uint64_t*)((uint8_t*)(uint8_t*)r2 + 0x10))[0] = (uint64_t)0;
        *(uint32_t*)((uint8_t*)(uint8_t*)r2 + 0x18) = 0;
        *(uint64_t*)((uint8_t*)(uint8_t*)r2 + 0x30) = (uint64_t)0;
        *(uint32_t*)((uint8_t*)(uint8_t*)r2 + 0x38) = 0;
        BSFixedStringCS_ctor((uint8_t*)(r2 + (uint64_t)0x50));
        *(uint64_t*)((uint8_t*)(uint8_t*)r2 + 0x58) = (uint64_t)0;
        v0 = r2;
    } else {
        v0 = 0;
    }
    *(uint64_t*)(a0 + 0x8) = v0;
    BSFixedStringCS_ctor_2((a0 + 0x10), (uint8_t*)a2);
    t4 = *(uint64_t*)(a0 + 0x8);
    *(uint64_t*)(a0 + 0x18) = a1;
    BSGFxFunctionHandler_InitFunctionHandler((uint8_t*)t4, a0, (uint8_t*)a2, (uint8_t*)a3);
    return (uint64_t)a0;
}
}   // namespace f4m_1420f0490

// @f4 0x142b151c0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_array.h:61
namespace f4m_142b151d0 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142b151d0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142b151d0
