#include "f4_common.h"
#include <atomic>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141d120e0
// BSGraphics::Renderer::LoadZPrePassShader   bsgraphicsrenderer.cpp:9825
namespace f4m_141d120f0 {
struct BinaryStream { void* implementation; };
struct ShaderFile { void* owner; BinaryStream stream; };
struct ShaderManager;
struct Shader;
struct Buffer;
struct BufferDescription {
    unsigned byteWidth, usage, bindFlags, cpuAccess, miscFlags, stride;
};
struct Device {
    virtual long QueryInterface(const void*, void**) = 0;
    virtual unsigned AddRef() = 0;
    virtual unsigned Release() = 0;
    virtual long CreateBuffer(const BufferDescription*, const void*, Buffer**) = 0;
};

extern Device* BSGraphics_pDevice;
extern ShaderManager BSGraphics_gRenderer;
extern Shader *BSGraphics_pZPrePassShader, *BSGraphics_pAlphaTestZPrePassShader, *BSGraphics_pAlphaTestZPrePassShaderPS, *BSGraphics_pInstancedZPrePassShader, *BSGraphics_pInstancedAlphaTestZPrePassShader, *BSGraphics_pInstancedAlphaTestZPrePassShaderPS, *BSGraphics_pZMergeInstancedZPrePassShader, *BSGraphics_pAlphaTestMergeInstancedZPrePassShader, *BSGraphics_pAlphaTestMergeInstancedZPrePassShaderPS;
extern Buffer *BSGraphics_pZPrePassConstantBuffer, *BSGraphics_pAlphaTestZPrePassConstantBufferPS, *BSGraphics_pMergeInstancedZPrePassConstantBuffer;
extern void BSIOStreamTraits_Read(BinaryStream*, void*, unsigned);
extern Shader* BSGraphics_Renderer_CreateVertexShaderFromStream(ShaderManager*, ShaderFile*);
extern Shader* BSGraphics_Renderer_CreatePixelShaderFromStream(ShaderManager*, ShaderFile*);


static inline void CreateConstants(unsigned byteWidth, Buffer** result)
{
    BufferDescription desc;
    desc.usage = 2;
    desc.bindFlags = 4;
    desc.cpuAccess = 0x10000;
    desc.miscFlags = 0;
    desc.stride = 0;
    desc.byteWidth = byteWidth;
    BSGraphics_pDevice->CreateBuffer(&desc, 0, result);
}

void BSGraphics_Renderer_LoadZPrePassShader(ShaderManager*, ShaderFile* file)
{
    unsigned version = 0, major = 0, minor = 0, stage = 0, flags = 0;
    BSIOStreamTraits_Read(&file->stream, &version, sizeof(version));
    BSIOStreamTraits_Read(&file->stream, &major, sizeof(major));
    BSIOStreamTraits_Read(&file->stream, &minor, sizeof(minor));
    BSIOStreamTraits_Read(&file->stream, &stage, sizeof(stage));
    BSIOStreamTraits_Read(&file->stream, &flags, sizeof(flags));
    if (version == 1 && major == 0 && minor == 0 && stage == 0) {
        BSGraphics_pZPrePassShader = BSGraphics_Renderer_CreateVertexShaderFromStream(&BSGraphics_gRenderer, file);
    } else {
        BSGraphics_pZPrePassShader = 0;
    }
    CreateConstants(80, &BSGraphics_pZPrePassConstantBuffer);

    version = 0;
    major = 0;
    minor = 0;
    stage = 0;
    flags = 0;
    BSIOStreamTraits_Read(&file->stream, &version, sizeof(version));
    BSIOStreamTraits_Read(&file->stream, &major, sizeof(major));
    BSIOStreamTraits_Read(&file->stream, &minor, sizeof(minor));
    BSIOStreamTraits_Read(&file->stream, &stage, sizeof(stage));
    BSIOStreamTraits_Read(&file->stream, &flags, sizeof(flags));
    if (version == 1 && major == 0 && minor == 0 && stage == 1) {
        BSGraphics_pAlphaTestZPrePassShader = BSGraphics_Renderer_CreateVertexShaderFromStream(&BSGraphics_gRenderer, file);
        BSGraphics_pAlphaTestZPrePassShaderPS = BSGraphics_Renderer_CreatePixelShaderFromStream(&BSGraphics_gRenderer, file);
    } else {
        BSGraphics_pAlphaTestZPrePassShader = 0;
    }
    CreateConstants(16, &BSGraphics_pAlphaTestZPrePassConstantBufferPS);

    version = 0;
    major = 0;
    minor = 0;
    stage = 0;
    flags = 0;
    BSIOStreamTraits_Read(&file->stream, &version, sizeof(version));
    BSIOStreamTraits_Read(&file->stream, &major, sizeof(major));
    BSIOStreamTraits_Read(&file->stream, &minor, sizeof(minor));
    BSIOStreamTraits_Read(&file->stream, &stage, sizeof(stage));
    BSIOStreamTraits_Read(&file->stream, &flags, sizeof(flags));
    if (version == 1 && major == 0 && minor == 0 && stage == 0) {
        BSGraphics_pInstancedZPrePassShader = BSGraphics_Renderer_CreateVertexShaderFromStream(&BSGraphics_gRenderer, file);
    } else {
        BSGraphics_pInstancedZPrePassShader = 0;
    }

    version = 0;
    major = 0;
    minor = 0;
    stage = 0;
    flags = 0;
    BSIOStreamTraits_Read(&file->stream, &version, sizeof(version));
    BSIOStreamTraits_Read(&file->stream, &major, sizeof(major));
    BSIOStreamTraits_Read(&file->stream, &minor, sizeof(minor));
    BSIOStreamTraits_Read(&file->stream, &stage, sizeof(stage));
    BSIOStreamTraits_Read(&file->stream, &flags, sizeof(flags));
    if (version == 1 && major == 0 && minor == 0 && stage == 1) {
        BSGraphics_pInstancedAlphaTestZPrePassShader = BSGraphics_Renderer_CreateVertexShaderFromStream(&BSGraphics_gRenderer, file);
        BSGraphics_pInstancedAlphaTestZPrePassShaderPS = BSGraphics_Renderer_CreatePixelShaderFromStream(&BSGraphics_gRenderer, file);
    } else {
        BSGraphics_pInstancedAlphaTestZPrePassShader = 0;
        BSGraphics_pInstancedAlphaTestZPrePassShaderPS = 0;
    }

    version = 0;
    major = 0;
    minor = 0;
    stage = 0;
    flags = 0;
    BSIOStreamTraits_Read(&file->stream, &version, sizeof(version));
    BSIOStreamTraits_Read(&file->stream, &major, sizeof(major));
    BSIOStreamTraits_Read(&file->stream, &minor, sizeof(minor));
    BSIOStreamTraits_Read(&file->stream, &stage, sizeof(stage));
    BSIOStreamTraits_Read(&file->stream, &flags, sizeof(flags));
    if (version == 1 && major == 0 && minor == 0 && stage == 0) {
        BSGraphics_pZMergeInstancedZPrePassShader = BSGraphics_Renderer_CreateVertexShaderFromStream(&BSGraphics_gRenderer, file);
    }
    CreateConstants(112, &BSGraphics_pMergeInstancedZPrePassConstantBuffer);

    version = 0;
    major = 0;
    minor = 0;
    stage = 0;
    flags = 0;
    BSIOStreamTraits_Read(&file->stream, &version, sizeof(version));
    BSIOStreamTraits_Read(&file->stream, &major, sizeof(major));
    BSIOStreamTraits_Read(&file->stream, &minor, sizeof(minor));
    BSIOStreamTraits_Read(&file->stream, &stage, sizeof(stage));
    BSIOStreamTraits_Read(&file->stream, &flags, sizeof(flags));
    if (version == 1 && major == 0 && minor == 0 && stage == 1) {
        BSGraphics_pAlphaTestMergeInstancedZPrePassShader = BSGraphics_Renderer_CreateVertexShaderFromStream(&BSGraphics_gRenderer, file);
        BSGraphics_pAlphaTestMergeInstancedZPrePassShaderPS = BSGraphics_Renderer_CreatePixelShaderFromStream(&BSGraphics_gRenderer, file);
    } else {
        BSGraphics_pAlphaTestMergeInstancedZPrePassShader = 0;
        BSGraphics_pAlphaTestMergeInstancedZPrePassShaderPS = 0;
    }

}
}   // namespace f4m_141d120f0

// @f4 0x141d125d0
// BSGraphics::Renderer::ResetZPrePass   bsgraphicsrenderer.cpp:9566
namespace f4m_141d125e0 {
extern int BSGraphics_ZPrePassDrawDataCount;
extern int BSGraphics_FPZPrePassDrawDataCount;
extern int BSGraphics_AlphaTestZPrePassDrawDataCount;
extern int BSGraphics_FPAlphaTestZPrePassDrawDataCount;
extern int BSGraphics_MergeInstancedZPrePassDrawDataCount;
extern int BSGraphics_AlphaTestMergeInstancedZPrePassDrawDataCount;

int BSGraphics_Renderer_ResetZPrePass()
{
    BSGraphics_ZPrePassDrawDataCount = 0;
    BSGraphics_FPZPrePassDrawDataCount = 0;
    BSGraphics_AlphaTestZPrePassDrawDataCount = 0;
    BSGraphics_FPAlphaTestZPrePassDrawDataCount = 0;
    BSGraphics_MergeInstancedZPrePassDrawDataCount = 0;
    BSGraphics_AlphaTestMergeInstancedZPrePassDrawDataCount = 0;
    return 0;
}
}   // namespace f4m_141d125e0

// @f4 0x141d12600
// BSGraphics::Renderer::RegisterForZPrePass   bsgraphicsrenderer.cpp:10031
namespace f4m_141d12610 {
extern std::atomic<uint32_t> BSGraphics_ZPrePassDrawDataCount;
extern unsigned char DAT_140000000[];
extern std::atomic<uint32_t> BSGraphics_FPZPrePassDrawDataCount;

void BSGraphics_Renderer_RegisterForZPrePass(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5, uint64_t arg6, uint64_t arg7, uint64_t arg8)
{
    if (!(static_cast<uint8_t>(arg2) == 0)) {
        const uint32_t atomicValue1 = static_cast<uint32_t>((&BSGraphics_FPZPrePassDrawDataCount)->fetch_add(1));
        if (!(atomicValue1 >= 0x4000)) {
            *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(atomicValue1) << 5) + reinterpret_cast<uintptr_t>(DAT_140000000) + 0x611dbf8) = arg5;
            *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(atomicValue1) << 5) + reinterpret_cast<uintptr_t>(DAT_140000000) + 0x611dbf0) = arg3;
            *reinterpret_cast<uint16_t*>((static_cast<uint64_t>(atomicValue1) << 5) + reinterpret_cast<uintptr_t>(DAT_140000000) + 0x611dc0c) = static_cast<uint16_t>(static_cast<uint32_t>(static_cast<uint16_t>(arg6)));
            *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(atomicValue1) << 5) + reinterpret_cast<uintptr_t>(DAT_140000000) + 0x611dc08) = static_cast<uint32_t>(arg4);
            *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(atomicValue1) << 5) + reinterpret_cast<uintptr_t>(DAT_140000000) + 0x611dc00) = arg7;
            *reinterpret_cast<uint16_t*>((static_cast<uint64_t>(atomicValue1) << 5) + reinterpret_cast<uintptr_t>(DAT_140000000) + 0x611dc0e) = static_cast<uint16_t>(static_cast<uint32_t>(static_cast<uint16_t>(arg8)));
            return;
        }
        return;
    }
    const uint32_t atomicValue1 = static_cast<uint32_t>((&BSGraphics_ZPrePassDrawDataCount)->fetch_add(1));
    if (!(atomicValue1 >= 0x4000)) {
        *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(atomicValue1) << 5) + reinterpret_cast<uintptr_t>(DAT_140000000) + 0x609dbf8) = arg5;
        *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(atomicValue1) << 5) + reinterpret_cast<uintptr_t>(DAT_140000000) + 0x609dbf0) = arg3;
        *reinterpret_cast<uint16_t*>((static_cast<uint64_t>(atomicValue1) << 5) + reinterpret_cast<uintptr_t>(DAT_140000000) + 0x609dc0c) = static_cast<uint16_t>(static_cast<uint32_t>(static_cast<uint16_t>(arg6)));
        *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(atomicValue1) << 5) + reinterpret_cast<uintptr_t>(DAT_140000000) + 0x609dc08) = static_cast<uint32_t>(arg4);
        *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(atomicValue1) << 5) + reinterpret_cast<uintptr_t>(DAT_140000000) + 0x609dc00) = arg7;
        *reinterpret_cast<uint16_t*>((static_cast<uint64_t>(atomicValue1) << 5) + reinterpret_cast<uintptr_t>(DAT_140000000) + 0x609dc0e) = static_cast<uint16_t>(static_cast<uint32_t>(static_cast<uint16_t>(arg8)));
        return;
    }
    return;
}
}   // namespace f4m_141d12610

// @f4 0x141d126e0
// BSGraphics::Renderer::RegisterForAlphaTestZPrePass   bsgraphicsrenderer.cpp:10084
namespace f4m_141d126f0 {
// rewrite: sign (insights R1780)

// src: PC_PDB_2019 0x141d126f0 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_140000000[];
extern uint8_t BSGraphics_AlphaTestZPrePassDrawDataCount[];
extern uint8_t BSGraphics_FPAlphaTestZPrePassDrawDataCount[];

void BSGraphics_Renderer_RegisterForAlphaTestZPrePass(uint8_t* self, bool a1, uint8_t* a2, uint32_t a3, uint8_t* a4, uint16_t a5, uint8_t* a6, uint8_t* a7, uint8_t* a8, uint32_t a9, uint16_t a10, uint8_t* a11)
{
    uint32_t v0;
    uint32_t r0;
    uint32_t r1;
    if (((uint8_t)a1 != (uint8_t)0x0)) {
        r0 = _InterlockedExchangeAdd((long*)BSGraphics_FPAlphaTestZPrePassDrawDataCount, 1);
        if (((uint32_t)r0 < 0x4000)) {
            *(uint64_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r0 + ((uint64_t)r0 * (uint64_t)8)) * (uint64_t)8) + (int64_t)DAT_140000000) + 0x6305308) = (uint64_t)a4;
            *(uint64_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r0 + ((uint64_t)r0 * (uint64_t)8)) * (uint64_t)8) + (int64_t)DAT_140000000) + 0x6305300) = (uint64_t)a2;
            *(uint16_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r0 + ((uint64_t)r0 * (uint64_t)8)) * (uint64_t)8) + (int64_t)DAT_140000000) + 0x630531c) = (uint16_t)a5;
            *(uint32_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r0 + ((uint64_t)r0 * (uint64_t)8)) * (uint64_t)8) + (int64_t)DAT_140000000) + 0x6305318) = a3;
            *(uint64_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r0 + ((uint64_t)r0 * (uint64_t)8)) * (uint64_t)8) + (int64_t)DAT_140000000) + 0x6305310) = (uint64_t)a6;
            *(uint64_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r0 + ((uint64_t)r0 * (uint64_t)8)) * (uint64_t)8) + (int64_t)DAT_140000000) + 0x6305320) = (uint64_t)a7;
            *(uint32_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r0 + ((uint64_t)r0 * (uint64_t)8)) * (uint64_t)8) + (int64_t)DAT_140000000) + 0x6305330) = *(uint32_t*)((uint8_t*)(uint8_t*)a11);
            *(uint32_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r0 + ((uint64_t)r0 * (uint64_t)8)) * (uint64_t)8) + (int64_t)DAT_140000000) + 0x6305334) = *(uint32_t*)((uint8_t*)(uint8_t*)a11 + 0x4);
            *(uint32_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r0 + ((uint64_t)r0 * (uint64_t)8)) * (uint64_t)8) + (int64_t)DAT_140000000) + 0x6305338) = *(uint32_t*)((uint8_t*)(uint8_t*)a11 + 0x8);
            *(uint32_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r0 + ((uint64_t)r0 * (uint64_t)8)) * (uint64_t)8) + (int64_t)DAT_140000000) + 0x630533c) = *(uint32_t*)((uint8_t*)(uint8_t*)a11 + 0xc);
            *(uint64_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r0 + ((uint64_t)r0 * (uint64_t)8)) * (uint64_t)8) + (int64_t)DAT_140000000) + 0x6305328) = (uint64_t)a8;
            *(uint32_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r0 + ((uint64_t)r0 * (uint64_t)8)) * (uint64_t)8) + (int64_t)DAT_140000000) + 0x6305340) = a9;
            *(uint16_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r0 + ((uint64_t)r0 * (uint64_t)8)) * (uint64_t)8) + (int64_t)DAT_140000000) + 0x630531e) = (uint16_t)a10;
            return;
        } else {
            return;
        }
    } else {
        r1 = _InterlockedExchangeAdd((long*)BSGraphics_AlphaTestZPrePassDrawDataCount, 1);
        if (((uint32_t)r1 < 0x4000)) {
            *(uint64_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r1 + ((uint64_t)r1 * (uint64_t)8)) * (uint64_t)8) + (int64_t)DAT_140000000) + 0x61e5308) = (uint64_t)a4;
            *(uint64_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r1 + ((uint64_t)r1 * (uint64_t)8)) * (uint64_t)8) + (int64_t)DAT_140000000) + 0x61e5300) = (uint64_t)a2;
            *(uint16_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r1 + ((uint64_t)r1 * (uint64_t)8)) * (uint64_t)8) + (int64_t)DAT_140000000) + 0x61e531c) = (uint16_t)a5;
            *(uint32_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r1 + ((uint64_t)r1 * (uint64_t)8)) * (uint64_t)8) + (int64_t)DAT_140000000) + 0x61e5318) = a3;
            *(uint64_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r1 + ((uint64_t)r1 * (uint64_t)8)) * (uint64_t)8) + (int64_t)DAT_140000000) + 0x61e5310) = (uint64_t)a6;
            *(uint64_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r1 + ((uint64_t)r1 * (uint64_t)8)) * (uint64_t)8) + (int64_t)DAT_140000000) + 0x61e5320) = (uint64_t)a7;
            *(uint32_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r1 + ((uint64_t)r1 * (uint64_t)8)) * (uint64_t)8) + (int64_t)DAT_140000000) + 0x61e5330) = *(uint32_t*)((uint8_t*)(uint8_t*)a11);
            *(uint32_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r1 + ((uint64_t)r1 * (uint64_t)8)) * (uint64_t)8) + (int64_t)DAT_140000000) + 0x61e5334) = *(uint32_t*)((uint8_t*)(uint8_t*)a11 + 0x4);
            *(uint32_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r1 + ((uint64_t)r1 * (uint64_t)8)) * (uint64_t)8) + (int64_t)DAT_140000000) + 0x61e5338) = *(uint32_t*)((uint8_t*)(uint8_t*)a11 + 0x8);
            *(uint32_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r1 + ((uint64_t)r1 * (uint64_t)8)) * (uint64_t)8) + (int64_t)DAT_140000000) + 0x61e533c) = *(uint32_t*)((uint8_t*)(uint8_t*)a11 + 0xc);
            *(uint64_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r1 + ((uint64_t)r1 * (uint64_t)8)) * (uint64_t)8) + (int64_t)DAT_140000000) + 0x61e5328) = (uint64_t)a8;
            *(uint32_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r1 + ((uint64_t)r1 * (uint64_t)8)) * (uint64_t)8) + (int64_t)DAT_140000000) + 0x61e5340) = a9;
            *(uint16_t*)(((uint8_t*)(uint8_t*)(((uint64_t)r1 + ((uint64_t)r1 * (uint64_t)8)) * (uint64_t)8) + (int64_t)DAT_140000000) + 0x61e531e) = (uint16_t)a10;
            v0 = (uint32_t)a10;
        } else {
            v0 = (uint32_t)r1;
        }
        return;
    }
}
}   // namespace f4m_141d126f0

// @f4 0x141d12890
// BSGraphics::Renderer::RegisterForMergeInstancedZPrePass   bsgraphicsrenderer.cpp:9977
namespace f4m_141d128a0 {
extern std::atomic<uint32_t> BSGraphics_MergeInstancedZPrePassDrawDataCount;
extern unsigned char BSGraphics_pMergeInstancedZPrePassDrawDataA[];

void BSGraphics_Renderer_RegisterForMergeInstancedZPrePass(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    const uint32_t atomicValue1 = static_cast<uint32_t>((&BSGraphics_MergeInstancedZPrePassDrawDataCount)->fetch_add(1));
    if (atomicValue1 >= 0x4000) {
        return;
    }
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uintptr_t>(BSGraphics_pMergeInstancedZPrePassDrawDataA) + ((static_cast<uint64_t>(atomicValue1) + static_cast<uint64_t>(atomicValue1)) * 8)) = arg2;
    *reinterpret_cast<uint16_t*>(reinterpret_cast<uintptr_t>(BSGraphics_pMergeInstancedZPrePassDrawDataA) + ((static_cast<uint64_t>(atomicValue1) + static_cast<uint64_t>(atomicValue1)) * 8) + 0xc) = static_cast<uint16_t>(arg4);
    *reinterpret_cast<uint16_t*>(reinterpret_cast<uintptr_t>(BSGraphics_pMergeInstancedZPrePassDrawDataA) + ((static_cast<uint64_t>(atomicValue1) + static_cast<uint64_t>(atomicValue1)) * 8) + 0xe) = static_cast<uint16_t>(static_cast<uint32_t>(static_cast<uint16_t>(arg5)));
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(BSGraphics_pMergeInstancedZPrePassDrawDataA) + ((static_cast<uint64_t>(atomicValue1) + static_cast<uint64_t>(atomicValue1)) * 8) + 0x8) = static_cast<uint32_t>(arg3);
    return;
}
}   // namespace f4m_141d128a0

// @f4 0x141d128e0
// BSGraphics::Renderer::RegisterForAlphaTestMergeInstancedZPrePass   bsgraphicsrenderer.cpp:10002
namespace f4m_141d128f0 {
extern std::atomic<uint32_t> BSGraphics_AlphaTestMergeInstancedZPrePassDrawDataCount;
extern unsigned char BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA[];

void BSGraphics_Renderer_RegisterForAlphaTestMergeInstancedZPrePass(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5, uint64_t arg6, uint64_t arg7, uint64_t arg8, uint64_t arg9)
{
    const uint32_t atomicValue1 = static_cast<uint32_t>((&BSGraphics_AlphaTestMergeInstancedZPrePassDrawDataCount)->fetch_add(1));
    if (atomicValue1 >= 0x4000) {
        return;
    }
    *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(atomicValue1) * 0x38) + reinterpret_cast<uintptr_t>(BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA)) = arg2;
    *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(atomicValue1) * 0x38) + reinterpret_cast<uintptr_t>(BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA) + 0x18) = arg5;
    *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(atomicValue1) * 0x38) + reinterpret_cast<uintptr_t>(BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA) + 0x10) = arg4;
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg9);
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(atomicValue1) * 0x38) + reinterpret_cast<uintptr_t>(BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA) + 0x20) = value5;
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arg9 + 0x4);
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(atomicValue1) * 0x38) + reinterpret_cast<uintptr_t>(BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA) + 0x24) = value7;
    const uint32_t value9 = *reinterpret_cast<const uint32_t*>(arg9 + 0x8);
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(atomicValue1) * 0x38) + reinterpret_cast<uintptr_t>(BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA) + 0x28) = value9;
    const uint32_t value11 = *reinterpret_cast<const uint32_t*>(arg9 + 0xc);
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(atomicValue1) * 0x38) + reinterpret_cast<uintptr_t>(BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA) + 0x8) = static_cast<uint32_t>(arg3);
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(atomicValue1) * 0x38) + reinterpret_cast<uintptr_t>(BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA) + 0x2c) = value11;
    *reinterpret_cast<uint16_t*>((static_cast<uint64_t>(atomicValue1) * 0x38) + reinterpret_cast<uintptr_t>(BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA) + 0xc) = static_cast<uint16_t>(static_cast<uint32_t>(static_cast<uint16_t>(arg6)));
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(atomicValue1) * 0x38) + reinterpret_cast<uintptr_t>(BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA) + 0x30) = static_cast<uint32_t>(arg7);
    *reinterpret_cast<uint16_t*>((static_cast<uint64_t>(atomicValue1) * 0x38) + reinterpret_cast<uintptr_t>(BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA) + 0xe) = static_cast<uint16_t>(static_cast<uint32_t>(static_cast<uint16_t>(arg8)));
    return;
}
}   // namespace f4m_141d128f0

// @f4 0x141d12970
// BSGraphics::Renderer::DoZPrePass   bsgraphicsrenderer.cpp:10332
namespace f4m_141d12980 {
// Direct3D 11 layouts (public API facts: vtable slot order and struct fields).
struct BufferDesc
{
    uint32_t byteWidth;
    uint32_t usage;
    uint32_t bindFlags;
    uint32_t cpuAccessFlags;
    uint32_t miscFlags;
    uint32_t structureByteStride;
};

struct MappedSubresource
{
    void* data;
    uint32_t rowPitch;
    uint32_t depthPitch;
};

class GraphicsBuffer
{
public:
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void Release();
    virtual void GetDevice();
    virtual void GetPrivateData();
    virtual void SetPrivateData();
    virtual void SetPrivateDataInterface();
    virtual void GetType();
    virtual void SetEvictionPriority();
    virtual void GetEvictionPriority();
    virtual void GetDesc(BufferDesc* desc);
};

class DeviceContext
{
public:
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void Release();
    virtual void GetDevice();
    virtual void GetPrivateData();
    virtual void SetPrivateData();
    virtual void SetPrivateDataInterface();
    virtual void VSSetConstantBuffers(uint32_t slot, uint32_t count, GraphicsBuffer* const* buffers);
    virtual void PSSetShaderResources(uint32_t slot, uint32_t count, void* const* views);
    virtual void PSSetShader(void* shader, void* const* instances, uint32_t count);
    virtual void PSSetSamplers(uint32_t slot, uint32_t count, void* const* samplers);
    virtual void VSSetShader(void* shader, void* const* instances, uint32_t count);
    virtual void DrawIndexed();
    virtual void Draw(uint32_t vertexCount, uint32_t startVertex);
    virtual void Map(GraphicsBuffer* resource, uint32_t subresource, uint32_t mapType, uint32_t mapFlags, MappedSubresource* mapped);
    virtual void Unmap(GraphicsBuffer* resource, uint32_t subresource);
    virtual void PSSetConstantBuffers(uint32_t slot, uint32_t count, GraphicsBuffer* const* buffers);
    virtual void IASetInputLayout(void* layout);
    virtual void IASetVertexBuffers(uint32_t slot, uint32_t count, void* const* buffers, const uint32_t* strides, const uint32_t* offsets);
    virtual void IASetIndexBuffer(void* buffer, uint32_t format, uint32_t offset);
    virtual void DrawIndexedInstanced();
    virtual void DrawInstanced();
    virtual void GSSetConstantBuffers();
    virtual void GSSetShader();
    virtual void IASetPrimitiveTopology(uint32_t topology);
    virtual void VSSetShaderResources(uint32_t slot, uint32_t count, void* const* views);
    virtual void VSSetSamplers();
    virtual void Begin();
    virtual void End();
    virtual void GetData();
    virtual void SetPredication();
    virtual void GSSetShaderResources();
    virtual void GSSetSamplers();
    virtual void OMSetRenderTargets();
    virtual void OMSetRenderTargetsAndUnorderedAccessViews();
    virtual void OMSetBlendState();
    virtual void OMSetDepthStencilState();
    virtual void SOSetTargets();
    virtual void DrawAuto();
    virtual void DrawIndexedInstancedIndirect();
    virtual void DrawInstancedIndirect();
    virtual void Dispatch();
    virtual void DispatchIndirect();
    virtual void RSSetState(void* state);
};

struct ShaderObject
{
    void* unk00;
    void* shader;
};

struct ShadowState
{
    uint32_t flags;          // 000
    uint32_t unk004;         // 004
    uint32_t unk008[3];      // 008
    uint32_t unk014;         // 014
    uint32_t unk018;         // 018
    uint32_t unk01C[39];     // 01C
    int32_t unk0B8;          // 0B8
    uint32_t unk0BC[2];      // 0BC
    int32_t unk0C4;          // 0C4
    uint32_t unk0C8[346];    // 0C8
    GraphicsBuffer* vertexConstants2;   // 630
    void* unk638[2];         // 638
    GraphicsBuffer* pixelConstants2;    // 648
    void* unk650[6];         // 650
    int64_t unk680;          // 680
    ShaderObject* vertexShader;   // 688
    void* unk690[2];         // 690
    ShaderObject* pixelShader;    // 6A0
    uint32_t topology;       // 6A8
};

struct RenderContext
{
    uint8_t unk0000[0x1B70];
    ShadowState state;       // 1B70
};

struct StreamedTexture
{
    void* unk00[3];          // 00
    void* view;              // 18
    void* unk20;             // 20
    void** event;            // 28
    uint32_t unk30[5];       // 30
    uint32_t pending;        // 44
    uint8_t unk48[6];        // 48
    volatile uint8_t busy;   // 4E
};

struct StreamedBuffer
{
    void* unk00;             // 00
    void* view;              // 08
    void* unk10[3];          // 10
    void** event;            // 28
    uint32_t pending;        // 30
};

struct TexturePair
{
    void* unk00;             // 00
    StreamedTexture* first;  // 08
    StreamedTexture* second; // 10
};

struct DrawObject
{
    uint8_t unk000[0x70];
    __m128 rotate[3];        // 070
    __m128 translate;        // 0A0
    uint8_t unk0B0[0x98];
    TexturePair* textures;   // 148
    uint8_t unk150[0x20];
    StreamedBuffer* buffer;  // 170
    StreamedTexture* texture;// 178
    uint32_t unk180[8];      // 180
};

struct BatchA { uint64_t unk00[4]; };
struct BatchB { uint64_t unk00[9]; };

struct BatchC
{
    DrawObject* object;      // 00
    uint32_t vertexCount;    // 08
    uint16_t fill;           // 0C
    uint16_t cull;           // 0E
};

struct SurfaceInfo
{
    void* view;              // 00
    uint8_t unk08[0x34];
    uint8_t samplerMode;     // 3C
};

struct LayerInfo
{
    uint8_t unk00[0x2A];
    uint8_t level;           // 2A
};

struct BatchD
{
    DrawObject* object;      // 00
    uint32_t vertexCount;    // 08
    uint16_t fill;           // 0C
    uint16_t cull;           // 0E
    SurfaceInfo* surface;    // 10
    LayerInfo* layer;        // 18
    uint32_t color[4];       // 20
    uint32_t sampler;        // 30
};

struct ConstantsC
{
    __m128 world[4];         // 00
    uint32_t extra[8];       // 40
};

struct ConstantsD
{
    __m128 world[4];         // 00
    uint32_t color[4];       // 40
    uint32_t extra[8];       // 50
};

struct PixelConstantsD
{
    float level;
    float range;
};

struct LoaderOwner
{
    void* unk00;
    void* loader;
};

extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* handle, unsigned long ms, int alertable);

extern __declspec(thread) DeviceContext* BSGraphics_pContext;
extern __declspec(thread) RenderContext* BSGraphics_pCurContext;
extern RenderContext* BSGraphics_pDefaultContext;

extern uint32_t BSGraphics_ZPrePassDrawDataCount;
extern uint32_t BSGraphics_FPZPrePassDrawDataCount;
extern uint32_t BSGraphics_AlphaTestZPrePassDrawDataCount;
extern uint32_t BSGraphics_FPAlphaTestZPrePassDrawDataCount;
extern uint32_t BSGraphics_MergeInstancedZPrePassDrawDataCount;
extern uint32_t BSGraphics_AlphaTestMergeInstancedZPrePassDrawDataCount;

extern ShaderObject* BSGraphics_pZPrePassShader;
extern ShaderObject* BSGraphics_pAlphaTestZPrePassShader;
extern ShaderObject* BSGraphics_pAlphaTestZPrePassShaderPS;
extern ShaderObject* BSGraphics_pZMergeInstancedZPrePassShader;
extern ShaderObject* BSGraphics_pAlphaTestMergeInstancedZPrePassShader;
extern ShaderObject* BSGraphics_pAlphaTestMergeInstancedZPrePassShaderPS;
extern GraphicsBuffer* BSGraphics_pZPrePassConstantBuffer;
extern GraphicsBuffer* BSGraphics_pAlphaTestZPrePassConstantBufferPS;
extern GraphicsBuffer* BSGraphics_pMergeInstancedZPrePassConstantBuffer;

extern BatchA BSGraphics_pZPrePassDrawDataA[];
extern BatchA BSGraphics_pFPZPrePassDrawDataA[];
extern BatchC BSGraphics_pMergeInstancedZPrePassDrawDataA[];
extern BatchB BSGraphics_pAlphaTestZPrePassDrawDataA[];
extern BatchB BSGraphics_pFPAlphaTestZPrePassDrawDataA[];
extern BatchD BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA[];

extern void* BSGraphics_RasterStateObject[][3][9][2];
extern void* DAT_14609d350[][80];
extern LoaderOwner* BSGraphics_pData;
extern uint8_t BSGraphics_gState;
extern const __m128 DirectX_g_XMMask3;
extern const __m128i DirectX_g_XMIdentityR3;

void BSGraphics_SetDirtyStates(int a, int b);
void BSGraphics_State_SetCameraData(void* target, void* source, bool flag, float a, float b);
__declspec(noalias) void BSGraphics_RenderZPrePass(ShadowState* state, BatchA* batch, uint64_t* last, uint16_t* fill, uint16_t* cull);
__declspec(noalias) void BSGraphics_RenderAlphaTestZPrePass(ShadowState* state, BatchB* batch, uint64_t* last, uint16_t* fill, uint16_t* cull, uint64_t* lastTexture);
void BSD3DResourceCreator_EscalatePriorityForResource(void* loader, void* resource, int flag);
void BSD3DResourceCreator_Flush(void* loader, DeviceContext* context);

static inline void WaitForTexture(StreamedTexture* texture, DeviceContext* context)
{
    if (texture)
    {
        if (texture->pending > 0)
            BSD3DResourceCreator_EscalatePriorityForResource(BSGraphics_pData->loader, texture, 0);
        while (texture->busy)
            BSD3DResourceCreator_Flush(BSGraphics_pData->loader, context);
        if (texture->pending > 0)
            WaitForSingleObjectEx(*texture->event, 0xFFFFFFFF, 0);
    }
}

static inline void WaitForBuffer(StreamedBuffer* buffer)
{
    if (buffer->pending > 0)
    {
        BSD3DResourceCreator_EscalatePriorityForResource(BSGraphics_pData->loader, buffer, 1);
        if (buffer->pending > 0)
            WaitForSingleObjectEx(*buffer->event, 0xFFFFFFFF, 0);
    }
}

struct Matrix
{
    __m128 r[4];
};

static inline Matrix Transpose(const Matrix& m)
{
    __m128 t1 = _mm_shuffle_ps(m.r[0], m.r[1], 0x44);
    __m128 t3 = _mm_shuffle_ps(m.r[0], m.r[1], 0xEE);
    __m128 t2 = _mm_shuffle_ps(m.r[2], m.r[3], 0x44);
    __m128 t4 = _mm_shuffle_ps(m.r[2], m.r[3], 0xEE);
    Matrix result;
    result.r[0] = _mm_shuffle_ps(t1, t2, 0x88);
    result.r[1] = _mm_shuffle_ps(t1, t2, 0xDD);
    result.r[2] = _mm_shuffle_ps(t3, t4, 0x88);
    result.r[3] = _mm_shuffle_ps(t3, t4, 0xDD);
    return result;
}

static inline void StoreWorld(__m128* out, const DrawObject* object)
{
    __m128 t = object->translate;
    Matrix m;
    m.r[3] = DirectX_g_XMMask3;
    __m128 scale = _mm_shuffle_ps(t, t, 0xFF);
    m.r[3] = _mm_and_ps(m.r[3], t);
    m.r[3] = _mm_castsi128_ps(_mm_or_si128(_mm_castps_si128(m.r[3]), DirectX_g_XMIdentityR3));
    m.r[0] = _mm_mul_ps(object->rotate[0], scale);
    m.r[2] = _mm_mul_ps(object->rotate[2], scale);
    m.r[1] = _mm_mul_ps(object->rotate[1], scale);
    *(Matrix*)out = Transpose(m);
}

static inline ShadowState* GetState()
{
    RenderContext* rc = BSGraphics_pCurContext;
    return rc ? &rc->state : &BSGraphics_pDefaultContext->state;
}

void BSGraphics_Renderer_DoZPrePass(void* unused, void* firstTarget, void* secondTarget, float a4, float a5, float a6, float a7)
{
    uint64_t last1, last2, lastTexture2, last3, last4, lastTexture4;
    BufferDesc desc5, desc6;
    MappedSubresource mapped5, mapped6;
    void* views5[4];
    void* views6[4];
    if (BSGraphics_ZPrePassDrawDataCount + BSGraphics_FPZPrePassDrawDataCount + BSGraphics_AlphaTestZPrePassDrawDataCount + BSGraphics_FPAlphaTestZPrePassDrawDataCount + BSGraphics_MergeInstancedZPrePassDrawDataCount + BSGraphics_AlphaTestMergeInstancedZPrePassDrawDataCount == 0)
        return;

    ShadowState* state = GetState();
    state->flags &= ~0x20;
    BSGraphics_SetDirtyStates(0, 0);
    if (state->topology != 4)
    {
        state->topology = 4;
        BSGraphics_pContext->IASetPrimitiveTopology(4);
    }

    uint16_t fill = 0xFFFF;
    uint16_t cull = 0xFFFF;

    if (BSGraphics_FPAlphaTestZPrePassDrawDataCount + BSGraphics_FPZPrePassDrawDataCount != 0)
    {
        if (firstTarget)
        {
            BSGraphics_State_SetCameraData(&BSGraphics_gState, firstTarget, true, a4, a5);
            BSGraphics_SetDirtyStates(0, 0);
        }
        if (BSGraphics_pAlphaTestZPrePassShader)
        {
            if (BSGraphics_FPZPrePassDrawDataCount)
            {
                BSGraphics_pContext->VSSetShader(BSGraphics_pZPrePassShader->shader, 0, 0);
                state->vertexShader = BSGraphics_pZPrePassShader;
                BSGraphics_pContext->PSSetShader(0, 0, 0);
                state->pixelShader = 0;
                BSGraphics_pContext->VSSetConstantBuffers(2, 1, &BSGraphics_pZPrePassConstantBuffer);
                state->vertexConstants2 = BSGraphics_pZPrePassConstantBuffer;
                last1 = 0;
                uint32_t count = BSGraphics_FPZPrePassDrawDataCount < 0x4000 ? BSGraphics_FPZPrePassDrawDataCount : 0x4000;
                for (uint32_t i = 0; i < count; ++i)
                    BSGraphics_RenderZPrePass(state, &BSGraphics_pFPZPrePassDrawDataA[i], &last1, &fill, &cull);
            }
            if (BSGraphics_pAlphaTestZPrePassShader && BSGraphics_pAlphaTestZPrePassShaderPS && BSGraphics_FPAlphaTestZPrePassDrawDataCount > 0)
            {
                BSGraphics_pContext->VSSetShader(BSGraphics_pAlphaTestZPrePassShader->shader, 0, 0);
                state->vertexShader = BSGraphics_pAlphaTestZPrePassShader;
                BSGraphics_pContext->PSSetShader(BSGraphics_pAlphaTestZPrePassShaderPS->shader, 0, 0);
                state->pixelShader = BSGraphics_pAlphaTestZPrePassShaderPS;
                BSGraphics_pContext->VSSetConstantBuffers(2, 1, &BSGraphics_pZPrePassConstantBuffer);
                state->vertexConstants2 = BSGraphics_pZPrePassConstantBuffer;
                BSGraphics_pContext->PSSetConstantBuffers(2, 1, &BSGraphics_pAlphaTestZPrePassConstantBufferPS);
                state->pixelConstants2 = BSGraphics_pAlphaTestZPrePassConstantBufferPS;
                last2 = 0;
                lastTexture2 = 0;
                uint32_t count = BSGraphics_FPAlphaTestZPrePassDrawDataCount < 0x4000 ? BSGraphics_FPAlphaTestZPrePassDrawDataCount : 0x4000;
                for (uint32_t i = 0; i < count; ++i)
                    BSGraphics_RenderAlphaTestZPrePass(state, &BSGraphics_pFPAlphaTestZPrePassDrawDataA[i], &last2, &fill, &cull, &lastTexture2);
                state->unk018 |= 1;
                state->unk014 |= 1;
            }
        }
    }

    if (secondTarget)
    {
        BSGraphics_State_SetCameraData(&BSGraphics_gState, secondTarget, true, a6, a7);
        BSGraphics_SetDirtyStates(0, 0);
    }

    if (BSGraphics_pZPrePassShader && BSGraphics_ZPrePassDrawDataCount > 0)
    {
        BSGraphics_pContext->VSSetShader(BSGraphics_pZPrePassShader->shader, 0, 0);
        state->vertexShader = BSGraphics_pZPrePassShader;
        BSGraphics_pContext->PSSetShader(0, 0, 0);
        state->pixelShader = 0;
        BSGraphics_pContext->VSSetConstantBuffers(2, 1, &BSGraphics_pZPrePassConstantBuffer);
        state->vertexConstants2 = BSGraphics_pZPrePassConstantBuffer;
        last3 = 0;
        uint32_t count = BSGraphics_ZPrePassDrawDataCount < 0x4000 ? BSGraphics_ZPrePassDrawDataCount : 0x4000;
        for (uint32_t i = 0; i < count; ++i)
            BSGraphics_RenderZPrePass(state, &BSGraphics_pZPrePassDrawDataA[i], &last3, &fill, &cull);
    }

    if (BSGraphics_pAlphaTestZPrePassShader && BSGraphics_pAlphaTestZPrePassShaderPS && BSGraphics_AlphaTestZPrePassDrawDataCount > 0)
    {
        BSGraphics_pContext->VSSetShader(BSGraphics_pAlphaTestZPrePassShader->shader, 0, 0);
        state->vertexShader = BSGraphics_pAlphaTestZPrePassShader;
        BSGraphics_pContext->PSSetShader(BSGraphics_pAlphaTestZPrePassShaderPS->shader, 0, 0);
        state->pixelShader = BSGraphics_pAlphaTestZPrePassShaderPS;
        BSGraphics_pContext->VSSetConstantBuffers(2, 1, &BSGraphics_pZPrePassConstantBuffer);
        state->vertexConstants2 = BSGraphics_pZPrePassConstantBuffer;
        BSGraphics_pContext->PSSetConstantBuffers(2, 1, &BSGraphics_pAlphaTestZPrePassConstantBufferPS);
        state->pixelConstants2 = BSGraphics_pAlphaTestZPrePassConstantBufferPS;
        last4 = 0;
        lastTexture4 = 0;
        uint32_t count = BSGraphics_AlphaTestZPrePassDrawDataCount < 0x4000 ? BSGraphics_AlphaTestZPrePassDrawDataCount : 0x4000;
        for (uint32_t i = 0; i < count; ++i)
            BSGraphics_RenderAlphaTestZPrePass(state, &BSGraphics_pAlphaTestZPrePassDrawDataA[i], &last4, &fill, &cull, &lastTexture4);
        state->unk018 |= 1;
        state->unk014 |= 1;
    }

    if (BSGraphics_pZMergeInstancedZPrePassShader && BSGraphics_MergeInstancedZPrePassDrawDataCount > 0)
    {
        BSGraphics_pMergeInstancedZPrePassConstantBuffer->GetDesc(&desc5);
        BSGraphics_pContext->VSSetShader(BSGraphics_pZMergeInstancedZPrePassShader->shader, 0, 0);
        state->vertexShader = BSGraphics_pZMergeInstancedZPrePassShader;
        BSGraphics_pContext->PSSetShader(0, 0, 0);
        state->pixelShader = 0;
        BSGraphics_pContext->VSSetConstantBuffers(2, 1, &BSGraphics_pMergeInstancedZPrePassConstantBuffer);
        state->vertexConstants2 = BSGraphics_pMergeInstancedZPrePassConstantBuffer;
        BSGraphics_pContext->IASetInputLayout(0);
        BSGraphics_pContext->IASetIndexBuffer(0, 0, 0);
        BSGraphics_pContext->IASetVertexBuffers(0, 0, 0, 0, 0);
        uint32_t count = BSGraphics_MergeInstancedZPrePassDrawDataCount < 0x4000 ? BSGraphics_MergeInstancedZPrePassDrawDataCount : 0x4000;
        for (uint32_t i = 0; i < count; ++i)
        {
            DrawObject* object = BSGraphics_pMergeInstancedZPrePassDrawDataA[i].object;
            BSGraphics_pContext->Map(BSGraphics_pMergeInstancedZPrePassConstantBuffer, 0, 4, 0, &mapped5);
            ConstantsC* constants = static_cast<ConstantsC*>(mapped5.data);
            StoreWorld(constants->world, object);
            memcpy_s(static_cast<ConstantsC*>(mapped5.data)->extra, desc5.byteWidth, object->unk180, 0x20);
            BSGraphics_pContext->Unmap(BSGraphics_pMergeInstancedZPrePassConstantBuffer, 0);
            TexturePair* pair = object->textures;
            WaitForTexture(pair->first, BSGraphics_pContext);
            views5[0] = pair->first->view;
            WaitForTexture(pair->second, BSGraphics_pContext);
            views5[1] = pair->second->view;
            WaitForTexture(object->texture, BSGraphics_pContext);
            views5[2] = object->texture->view;
            WaitForBuffer(object->buffer);
            views5[3] = object->buffer->view;
            BSGraphics_pContext->VSSetShaderResources(4, 4, views5);
            if (fill != BSGraphics_pMergeInstancedZPrePassDrawDataA[i].fill || cull != BSGraphics_pMergeInstancedZPrePassDrawDataA[i].cull)
            {
                fill = BSGraphics_pMergeInstancedZPrePassDrawDataA[i].fill;
                cull = BSGraphics_pMergeInstancedZPrePassDrawDataA[i].cull;
                BSGraphics_pContext->RSSetState(BSGraphics_RasterStateObject[state->unk0B8][fill][cull][state->unk0C4]);
            }
            BSGraphics_pContext->Draw(BSGraphics_pMergeInstancedZPrePassDrawDataA[i].vertexCount, 0);
        }
        state->unk004 &= 0xFFFFFF0F;
    }

    if (BSGraphics_pAlphaTestMergeInstancedZPrePassShader && BSGraphics_pAlphaTestMergeInstancedZPrePassShaderPS && BSGraphics_AlphaTestMergeInstancedZPrePassDrawDataCount > 0)
    {
        BSGraphics_pContext->VSSetShader(BSGraphics_pAlphaTestMergeInstancedZPrePassShader->shader, 0, 0);
        state->vertexShader = BSGraphics_pAlphaTestMergeInstancedZPrePassShader;
        BSGraphics_pContext->PSSetShader(BSGraphics_pAlphaTestMergeInstancedZPrePassShaderPS->shader, 0, 0);
        state->pixelShader = BSGraphics_pAlphaTestMergeInstancedZPrePassShaderPS;
        BSGraphics_pContext->VSSetConstantBuffers(2, 1, &BSGraphics_pMergeInstancedZPrePassConstantBuffer);
        state->vertexConstants2 = BSGraphics_pMergeInstancedZPrePassConstantBuffer;
        BSGraphics_pContext->PSSetConstantBuffers(2, 1, &BSGraphics_pAlphaTestZPrePassConstantBufferPS);
        state->pixelConstants2 = BSGraphics_pAlphaTestZPrePassConstantBufferPS;
        BSGraphics_pMergeInstancedZPrePassConstantBuffer->GetDesc(&desc6);
        void* lastSampler = 0;
        uint32_t count = BSGraphics_AlphaTestMergeInstancedZPrePassDrawDataCount < 0x4000 ? BSGraphics_AlphaTestMergeInstancedZPrePassDrawDataCount : 0x4000;
        for (uint32_t i = 0; i < count; ++i)
        {
            DrawObject* object = BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA[i].object;
            LayerInfo* layer = BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA[i].layer;
            SurfaceInfo* surface = BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA[i].surface;
            BSGraphics_pContext->Map(BSGraphics_pMergeInstancedZPrePassConstantBuffer, 0, 4, 0, &mapped6);
            StoreWorld(static_cast<ConstantsD*>(mapped6.data)->world, object);
            ConstantsD* constants = static_cast<ConstantsD*>(mapped6.data);
            constants->color[0] = BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA[i].color[0];
            constants->color[1] = BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA[i].color[1];
            constants->color[2] = BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA[i].color[2];
            constants->color[3] = BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA[i].color[3];
            memcpy_s(static_cast<ConstantsD*>(mapped6.data)->extra, desc6.byteWidth, object->unk180, 0x20);
            BSGraphics_pContext->Unmap(BSGraphics_pMergeInstancedZPrePassConstantBuffer, 0);
            TexturePair* pair = object->textures;
            WaitForTexture(pair->first, BSGraphics_pContext);
            views6[0] = pair->first->view;
            WaitForTexture(pair->second, BSGraphics_pContext);
            views6[1] = pair->second->view;
            WaitForTexture(object->texture, BSGraphics_pContext);
            views6[2] = object->texture->view;
            WaitForBuffer(object->buffer);
            views6[3] = object->buffer->view;
            BSGraphics_pContext->VSSetShaderResources(4, 4, views6);
            bool fixed = object->unk180[3] != 0;
            BSGraphics_pContext->Map(BSGraphics_pAlphaTestZPrePassConstantBufferPS, 0, 4, 0, &mapped6);
            static_cast<PixelConstantsD*>(mapped6.data)->level = (float)layer->level * 0.00392156886f + 0.00392152928f;
            static_cast<PixelConstantsD*>(mapped6.data)->range = fixed ? 0.0f : 10000.0f;
            BSGraphics_pContext->Unmap(BSGraphics_pAlphaTestZPrePassConstantBufferPS, 0);
            BSGraphics_pContext->PSSetShaderResources(0, 1, &surface->view);
            void* sampler = DAT_14609d350[BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA[i].sampler][surface->samplerMode];
            if (lastSampler != sampler)
            {
                lastSampler = sampler;
                BSGraphics_pContext->PSSetSamplers(0, 1, &sampler);
            }
            if (fill != BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA[i].fill || cull != BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA[i].cull)
            {
                fill = BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA[i].fill;
                cull = BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA[i].cull;
                BSGraphics_pContext->RSSetState(BSGraphics_RasterStateObject[state->unk0B8][fill][cull][state->unk0C4]);
            }
            BSGraphics_pContext->Draw(BSGraphics_pAlphaTestMergeInstancedZPrePassDrawDataA[i].vertexCount, 0);
        }
        state->unk018 |= 1;
        state->unk014 |= 1;
    }

    state->flags |= 8;
    state->unk680 = -1;
}
}   // namespace f4m_141d12980
