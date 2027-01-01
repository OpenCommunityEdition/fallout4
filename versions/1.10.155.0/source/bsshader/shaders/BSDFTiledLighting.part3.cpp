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
