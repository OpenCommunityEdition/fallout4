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
