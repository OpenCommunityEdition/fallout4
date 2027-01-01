#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x14286dbc0
// BSDFTiledLighting::AddLight   bsdftiledlighting.cpp:47
namespace f4m_14286dbd0 {
struct Vec3_14286dbd0
{
	Vec3_14286dbd0& operator=(const Vec3_14286dbd0& other)
	{
		x = other.x;
		y = other.y;
		z = other.z;
		return *this;
	}

	float x, y, z;
};

struct Record_14286dbd0
{
	uint32_t flags;           // 0x00
	Vec3_14286dbd0 a;         // 0x04
	float value;              // 0x10
	Vec3_14286dbd0 b;         // 0x14
	Vec3_14286dbd0 c;         // 0x20
	uint32_t pad2c;           // 0x2c
};

extern uint32_t BSDFTiledLighting_uiBuffer;                 // current lane
extern uint32_t BSDFTiledLighting_uiNumLights[];               // per-lane record counters
extern Record_14286dbd0 BSDFTiledLighting_pLightDataList[][0x271];  // records per lane

void BSDFTiledLighting_AddLight(int mode, const Vec3_14286dbd0* a, float value, const Vec3_14286dbd0* b,
                   const Vec3_14286dbd0* c, bool f1, bool f2, bool f3, bool f4)
{
	uint32_t lane = BSDFTiledLighting_uiBuffer;
	uint32_t& count = BSDFTiledLighting_uiNumLights[lane];
	uint32_t index = count;
	Record_14286dbd0* r = &BSDFTiledLighting_pLightDataList[lane][index];
	r->flags = mode == 0;
	r->a = *a;
	r->value = value;
	r->b = *b;
	r->c = *c;
	r->flags |= (f1 ? 2 : 0) | (f2 ? 4 : 0) | (f3 ? 8 : 0) | (f4 ? 0x10 : 0);
	++count;
}
}   // namespace f4m_14286dbd0

// @f4 0x14286de90
// BSDFTiledLighting::ReloadShaders   bsdftiledlighting.cpp:180
namespace f4m_14286dea0 {
extern void* BSDFTiledLighting_pDFTLCS;
void BSComputeShader_FreeComputeShaders(void*);

void BSDFTiledLighting_ReloadShaders()
{
    BSComputeShader_FreeComputeShaders(BSDFTiledLighting_pDFTLCS);
}
}   // namespace f4m_14286dea0

// @f4 0x14286deb0
// BSDFTiledLighting::Free   bsdftiledlighting.cpp:187
namespace f4m_14286dec0 {
extern void* BSDFTiledLighting_pDFTLCS;
extern void* BSDFTiledLighting_pSBLightData;
extern void* DAT_146723c08;
extern void* BSDFTiledLighting_pSBLightIndices;
extern void* BSDFTiledLighting_pSBDepthBound;
extern char BSGraphics_gRenderer;

void BSComputeShader_FreeComputeShaders(void* object);
void BSGraphics_Renderer_DecRef(void* pool, void* entry);

// Shuts down BSDFTiledLighting_pDFTLCS and returns the four cached entries to the pool.
void BSDFTiledLighting_Free()
{
    BSComputeShader_FreeComputeShaders(BSDFTiledLighting_pDFTLCS);
    BSGraphics_Renderer_DecRef(&BSGraphics_gRenderer, BSDFTiledLighting_pSBLightData);
    BSGraphics_Renderer_DecRef(&BSGraphics_gRenderer, DAT_146723c08);
    BSGraphics_Renderer_DecRef(&BSGraphics_gRenderer, BSDFTiledLighting_pSBLightIndices);
    BSGraphics_Renderer_DecRef(&BSGraphics_gRenderer, BSDFTiledLighting_pSBDepthBound);
    BSDFTiledLighting_pDFTLCS = 0;
}
}   // namespace f4m_14286dec0
