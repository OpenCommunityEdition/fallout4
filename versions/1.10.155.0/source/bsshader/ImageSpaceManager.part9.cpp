#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <d3d11.h>
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x142801800
// BSImagespaceShaderWaterDisplacementWadingRipple::`scalar deleting destructor'
namespace f4m_142801810 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderWaterDisplacementWadingRipple_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace f4m_142801810

// @f4 0x142801860
// BSImagespaceShaderWaterRainHeightmap::`scalar deleting destructor'
namespace f4m_142801870 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderWaterRainHeightmap_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace f4m_142801870

// @f4 0x1428018c0
// BSImagespaceShaderWaterSmoothHeightmap::`scalar deleting destructor'
namespace f4m_1428018d0 {
struct MemoryManager;
struct ImagespaceShader;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void BSImagespaceShader_dtor(ImagespaceShader* shader);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

ImagespaceShader* BSImagespaceShaderWaterSmoothHeightmap_scalar_deleting_destructor(ImagespaceShader* shader, uint32_t destructionFlags)
{
    BSImagespaceShader_dtor(shader);
    if (destructionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, shader, false);
    }
    return shader;
}
}   // namespace f4m_1428018d0

// @f4 0x142801920
// BSImagespaceShaderWaterWadingHeightmap::`scalar deleting destructor'
namespace f4m_142801930 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderWaterWadingHeightmap_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace f4m_142801930

// @f4 0x142801980
// ImageSpaceLUTData::`scalar deleting destructor'
namespace f4m_142801990 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void ImageSpaceLUTData_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* ImageSpaceLUTData_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    ImageSpaceLUTData_dtor(apArg1, apArg2);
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
}   // namespace f4m_142801990

// @f4 0x1428019e0
// BSTArray<char const *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1428019f0 {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(char* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t CharPtrArray::Add(char* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(char*));
    if (index != (uint32_t)-1) {
        new (&static_cast<char**>(data)[index]) char*(item);
    }
    return index;
}
}   // namespace f4m_1428019f0

// @f4 0x142801a60
// BSGraphics::Renderer::ApplyConstantGroupPS   bsgraphicsrenderer.inl:1731
namespace f4m_142801a70 {
// src: PC_PDB_2019 0x142801a70

// Private stand-ins until include/ has the types.

namespace BSGraphics
{
// src: PDB 1.10.155 (enumerators)
enum ConstantGroupLevel
{
    CONSTANT_GROUP_LEVEL_TECHNIQUE = 0,
    CONSTANT_GROUP_LEVEL_MATERIAL = 1,
    CONSTANT_GROUP_LEVEL_GEOMETRY = 2,
    CONSTANT_GROUP_LEVEL_COUNT = 3
};

// src: PDB 1.10.155 (member)
class ConstantGroup
{
public:
    ID3D11Buffer* pBuffer;
    uint8_t unknown008[0x10];
};

// src: PDB 1.10.155 (member, size 0x910)
struct RendererShadowState
{
    uint8_t unknown000[0x638];
    ID3D11Buffer* pPixelConstantBuffer[3];
    uint8_t unknown650[0x2C0];
};

// src: PDB 1.10.155 (member)
class Context
{
public:
    uint8_t unknown0000[0x1B70];
    RendererShadowState ShadowState;
    uint8_t unknown2480[0xB70];
};

// src: PDB 1.10.155 (CheckCurrentThread)
void CheckCurrentThread();
}

extern __declspec(thread) BSGraphics::Context* BSGraphics_pCurContext;  // BSGraphics::pCurContext (src: PDB 1.10.155)
extern BSGraphics::Context* BSGraphics_pDefaultContext;                     // BSGraphics::pDefaultContext (src: PDB 1.10.155)
extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;  // this thread's device context

namespace BSGraphics
{
// The renderer state of this thread's context, else of the default context.
inline RendererShadowState& GetRendererShadowState()
{
    Context* pcontext = BSGraphics_pCurContext;
    return pcontext ? pcontext->ShadowState : BSGraphics_pDefaultContext->ShadowState;
}

// src: PDB 1.10.155 (ApplyConstantGroupPS and its parameters)
class Renderer
{
public:
    void ApplyConstantGroupPS(ConstantGroup* apConstantGroup, ConstantGroupLevel aeLevel);
};

void Renderer::ApplyConstantGroupPS(ConstantGroup* apConstantGroup, ConstantGroupLevel aeLevel)
{
    CheckCurrentThread();
    RendererShadowState& rState = GetRendererShadowState();
    if (aeLevel >= CONSTANT_GROUP_LEVEL_COUNT || apConstantGroup->pBuffer != rState.pPixelConstantBuffer[aeLevel])
    {
        BSGraphics_pContext->PSSetConstantBuffers(aeLevel, 1, &apConstantGroup->pBuffer);
        if (aeLevel < CONSTANT_GROUP_LEVEL_COUNT)
            rState.pPixelConstantBuffer[aeLevel] = apConstantGroup->pBuffer;
    }
}
}
}   // namespace f4m_142801a70

// @f4 0x142801b00
// BSGraphics::Renderer::ApplyConstantGroupVSPS   bsgraphicsrenderer.inl:1752
namespace f4m_142801b10 {
// src: PC_PDB_2019 0x142801b10
// void BSGraphics::Renderer::ApplyConstantGroupVSPS(ConstantGroup*, ConstantGroup*, ConstantGroupLevel)
// (BSShader/ImageSpaceManager.cpp): binds the vertex and pixel shader constant buffers of a group level on the
// thread's device context, skipping a stage whose buffer the shadow state already holds.

struct ID3D11Buffer;

// src: Direct3D 11 SDK (ID3D11DeviceContext, vtable order up to PSSetConstantBuffers; arguments of the
// methods not used here are left out)
struct ID3D11DeviceContext
{
    virtual long __stdcall QueryInterface() = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual void __stdcall GetDevice() = 0;
    virtual long __stdcall GetPrivateData() = 0;
    virtual long __stdcall SetPrivateData() = 0;
    virtual long __stdcall SetPrivateDataInterface() = 0;
    virtual void __stdcall VSSetConstantBuffers(unsigned int StartSlot, unsigned int NumBuffers,
        ID3D11Buffer* const* ppConstantBuffers) = 0;
    virtual void __stdcall PSSetShaderResources() = 0;
    virtual void __stdcall PSSetShader() = 0;
    virtual void __stdcall PSSetSamplers() = 0;
    virtual void __stdcall VSSetShader() = 0;
    virtual void __stdcall DrawIndexed() = 0;
    virtual void __stdcall Draw() = 0;
    virtual long __stdcall Map() = 0;
    virtual void __stdcall Unmap() = 0;
    virtual void __stdcall PSSetConstantBuffers(unsigned int StartSlot, unsigned int NumBuffers,
        ID3D11Buffer* const* ppConstantBuffers) = 0;
};

namespace BSGraphics {

// src: PC_PDB_2019 (BSGraphics::ConstantGroup, 24 bytes)
class ConstantGroup
{
public:
    ID3D11Buffer* pBuffer;         // 00
    float* pData;                  // 08
    bool DataIsCpuWorkBuffer;      // 10
};

enum ConstantGroupLevel
{
};

// Renderer state as last set (layout reduced to what this needs).
struct RendererShadowState
{
    char unk000[0x620];
    ID3D11Buffer* VSConstantBuffers[3];   // 620
    ID3D11Buffer* PSConstantBuffers[3];   // 638
};

// The renderer context; the shadow state sits at +0x1b70.
struct Context
{
    char unk0000[0x1b70];
    RendererShadowState ShadowState;   // 1b70
};

void CheckCurrentThread();

}   // namespace BSGraphics

extern __declspec(thread) BSGraphics::Context* BSGraphics_pCurContext;   // the thread's current renderer context
extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;   // the thread's device context
extern BSGraphics::Context* BSGraphics_pDefaultContext;                       // the default renderer context

namespace BSGraphics {

inline RendererShadowState* GetCurrentShadowState()
{
    Context* context = BSGraphics_pCurContext;
    if (context)
        return &context->ShadowState;
    return &BSGraphics_pDefaultContext->ShadowState;
}

// src: PC_PDB_2019 (BSGraphics::Renderer)
class Renderer
{
public:
    void ApplyConstantGroupVSPS(ConstantGroup* apConstantGroupVS, ConstantGroup* apConstantGroupPS,
        ConstantGroupLevel aeLevel);
};

void Renderer::ApplyConstantGroupVSPS(ConstantGroup* apConstantGroupVS, ConstantGroup* apConstantGroupPS,
    ConstantGroupLevel aeLevel)
{
    CheckCurrentThread();
    RendererShadowState* pState = GetCurrentShadowState();
    if (aeLevel >= 3 || apConstantGroupVS->pBuffer != pState->VSConstantBuffers[aeLevel])
    {
        BSGraphics_pContext->VSSetConstantBuffers(aeLevel, 1, &apConstantGroupVS->pBuffer);
        if (aeLevel < 3)
            pState->VSConstantBuffers[aeLevel] = apConstantGroupVS->pBuffer;
    }
    if (aeLevel >= 3 || apConstantGroupPS->pBuffer != pState->PSConstantBuffers[aeLevel])
    {
        BSGraphics_pContext->PSSetConstantBuffers(aeLevel, 1, &apConstantGroupPS->pBuffer);
        if (aeLevel < 3)
            pState->PSConstantBuffers[aeLevel] = apConstantGroupPS->pBuffer;
    }
}

}   // namespace BSGraphics
}   // namespace f4m_142801b10

// @f4 0x142801c40
// ImageSpaceEffect::BorrowTextures   imagespaceeffect.h:59
namespace f4m_142801c50 {
class BSImagespaceShaderVatsTargetDebug;

void ImageSpaceEffect_BorrowTextures(BSImagespaceShaderVatsTargetDebug*)
{
}
}   // namespace f4m_142801c50

// @f4 0x142801c50
// BSGraphics::Renderer::ClearTextureStencil   bsgraphicsrenderer.inl:1336
namespace f4m_142801c60 {
struct RenderState_142801c60 {
    uint32_t flags;             // 0x00
    char pad04[0x10];
    uint32_t dirty;             // 0x14
    char pad18[0x11];
    uint8_t clean;              // 0x29
    char pad2a[0x3e0 - 0x2a];
    void* values[32];           // 0x3e0
};

struct Context_142801c60 {
    char pad[0x1b70];
    RenderState_142801c60 state;
};

extern __declspec(thread) Context_142801c60* BSGraphics_pCurContext;
extern Context_142801c60* BSGraphics_pDefaultContext;

void BSGraphics_Renderer_ClearTextureStencil(void* unused, uint32_t index)
{
    RenderState_142801c60& s = BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
    if (s.values[index] != 0) {
        s.values[index] = 0;
        s.clean = 0;
        s.dirty |= 1 << index;
        s.flags |= 1;
    }
}
}   // namespace f4m_142801c60

// @f4 0x142801cc0
// BSImagespaceShaderCopy::CopyRenderTarget   bsimagespaceshadercopy.h:74
namespace f4m_142801cd0 {
// src: PC_PDB_2019 0x142801cd0 (declaration types; members are read and written at byte offsets)

extern __declspec(thread) uint8_t BSGraphics_pCurContext[];
extern uint64_t BSGraphics_pDefaultContext;
extern uint64_t ImageSpaceManager_pInstance;
extern uint8_t BSGraphics_gRenderTargetManager[];
extern uint8_t BSGraphics_gRenderer[];
bool BSBatchRenderer_BeginPass(uint32_t, uint8_t*);
void BSGraphics_Renderer_DrawTriShape(uint8_t*, uint8_t*, uint32_t, uint32_t);
void BSGraphics_RenderTargetManager_SetCurrentRenderTarget(uint8_t*, int32_t, int32_t, int32_t);
void BSGraphics_RenderTargetManager_SetCurrentViewportForceToRenderTargetDimensions(uint8_t*);
void BSGraphics_RenderTargetManager_SetTextureRenderTarget(uint8_t*, uint32_t, int32_t, bool);
void BSBatchRenderer_EndPass();
void BSShader_EndTechnique(uint8_t*);

void BSImagespaceShaderCopy_CopyRenderTarget(uint8_t* self, int32_t a1, int32_t a2)
{
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    BSGraphics_RenderTargetManager_SetCurrentRenderTarget(BSGraphics_gRenderTargetManager, 0, a1, 3);
    BSGraphics_RenderTargetManager_SetCurrentViewportForceToRenderTargetDimensions(BSGraphics_gRenderTargetManager);
    BSBatchRenderer_BeginPass(0, self);
    BSGraphics_RenderTargetManager_SetTextureRenderTarget(BSGraphics_gRenderTargetManager, 0, a2, false);
    BSGraphics_Renderer_DrawTriShape(BSGraphics_gRenderer, (uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)ImageSpaceManager_pInstance + 0x28) + 0x148), 0, *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)ImageSpaceManager_pInstance + 0x28) + 0x160));
    if ((*(uint64_t*)(BSGraphics_pCurContext) != (uint64_t)0)) {
        v0 = (*(uint64_t*)(BSGraphics_pCurContext) + (uint64_t)0x1b70);
    } else {
        v0 = (BSGraphics_pDefaultContext + (uint64_t)0x1b70);
    }
    if ((*(uint64_t*)((uint8_t*)(uint8_t*)v0 + 0x3e0) != (uint64_t)0)) {
        *(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0x14) = (*(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0x14) | 1);
        *(uint64_t*)((uint8_t*)(uint8_t*)v0 + 0x3e0) = (uint64_t)0;
    }
    if ((*(uint64_t*)(BSGraphics_pCurContext) != (uint64_t)0)) {
        v1 = (*(uint64_t*)(BSGraphics_pCurContext) + (uint64_t)0x1b70);
    } else {
        v1 = (BSGraphics_pDefaultContext + (uint64_t)0x1b70);
    }
    if ((*(uint32_t*)((uint8_t*)(uint8_t*)v1 + 0xd0) != 1)) {
        *(uint32_t*)((uint8_t*)(uint8_t*)v1) = (*(uint32_t*)((uint8_t*)(uint8_t*)v1) | 0x10);
        *(uint32_t*)((uint8_t*)(uint8_t*)v1 + 0xd0) = 1;
    }
    if ((*(uint64_t*)(BSGraphics_pCurContext) != (uint64_t)0)) {
        v2 = (*(uint64_t*)(BSGraphics_pCurContext) + (uint64_t)0x1b70);
    } else {
        v2 = (BSGraphics_pDefaultContext + (uint64_t)0x1b70);
    }
    if ((*(uint32_t*)((uint8_t*)(uint8_t*)v2 + 0xa8) != 3)) {
        *(uint32_t*)((uint8_t*)(uint8_t*)v2) = (*(uint32_t*)((uint8_t*)(uint8_t*)v2) | 4);
        *(uint32_t*)((uint8_t*)(uint8_t*)v2 + 0xa8) = 3;
    }
    BSShader_EndTechnique(self);
    BSBatchRenderer_EndPass();
}
}   // namespace f4m_142801cd0
