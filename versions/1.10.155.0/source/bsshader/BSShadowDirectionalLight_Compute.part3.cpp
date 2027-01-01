#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x14286db40
// BSShadowDirectionalLight_Compute::ReloadShaders   bsshadowdirectionallight_compute.cpp:169
namespace f4m_14286db50 {
extern void* BSShadowDirectionalLight_Compute_pSDSMCS;
void BSComputeShader_FreeComputeShaders(void*);

void BSShadowDirectionalLight_Compute_ReloadShaders()
{
    BSComputeShader_FreeComputeShaders(BSShadowDirectionalLight_Compute_pSDSMCS);
}
}   // namespace f4m_14286db50

// @f4 0x14286db60
// BSShadowDirectionalLight_Compute::Free   bsshadowdirectionallight_compute.cpp:176
namespace f4m_14286db70 {
extern unsigned char BSGraphics_gRenderer[];
extern void* BSShadowDirectionalLight_Compute_pSBPartition;
extern void* BSShadowDirectionalLight_Compute_pSBBound;
extern void* BSShadowDirectionalLight_Compute_pSDSMCS;
void BSGraphics_Renderer_DecRef(void*, void*);
void BSComputeShader_FreeComputeShaders(void*);

int BSShadowDirectionalLight_Compute_Free()
{
    BSComputeShader_FreeComputeShaders(BSShadowDirectionalLight_Compute_pSDSMCS);
    BSGraphics_Renderer_DecRef(BSGraphics_gRenderer, BSShadowDirectionalLight_Compute_pSBPartition);
    BSGraphics_Renderer_DecRef(BSGraphics_gRenderer, BSShadowDirectionalLight_Compute_pSBBound);
    BSShadowDirectionalLight_Compute_pSBPartition = 0;
    BSShadowDirectionalLight_Compute_pSBBound = 0;
    BSShadowDirectionalLight_Compute_pSDSMCS = 0;
    return 0;
}
}   // namespace f4m_14286db70
