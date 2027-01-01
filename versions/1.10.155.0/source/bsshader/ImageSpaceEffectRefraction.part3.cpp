#include "f4_common.h"


// @f4 0x1428d0370
// ImageSpaceEffectRefraction::~ImageSpaceEffectRefraction   imagespaceeffectrefraction.cpp:36
namespace f4m_1428d0380 {
struct Object;
struct Type1_30;
class Type2_0;

struct Memberb0_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x28];
	Type1_30* p30;
	char pad38[0x2];
	unsigned short u3a;
	unsigned short u3c;
	char pad3e[0x72];
	Memberb0_Object kb0;
};

struct Type1_30
{
	Type2_0* p0;
};

class Type2_0
{

public:
	virtual void V0(unsigned int);
};

extern void* DAT_14309de08[];
unsigned __int64 ImageSpaceTexture_GetTexture(void*);
void ImageSpaceTexture_ClearTexture(void*);
void ImageSpaceTexture_dtor(void*);
void ImageSpaceEffect_dtor(Object*);

void ImageSpaceEffectRefraction_dtor(Object* apThis)
{
	apThis->pVtable = DAT_14309de08;
	Type2_0* v0 = apThis->p30->p0;
	if (v0)
	{
	v0->V0(1);
	if (0 >= apThis->u3a)
	{
	apThis->u3a = 1;
	}
	else
	{
	if (apThis->p30->p0)
	{
	apThis->u3c = apThis->u3c + 0xffff;
	}
	}
	apThis->p30->p0 = 0;
	}
	unsigned __int64 r1 = ImageSpaceTexture_GetTexture(&apThis->kb0);
	if (r1)
	{
	ImageSpaceTexture_ClearTexture(&apThis->kb0);
	}
	ImageSpaceTexture_dtor(&apThis->kb0);
	ImageSpaceEffect_dtor(apThis);
}
}   // namespace f4m_1428d0380

// @f4 0x1428d0580
// ImageSpaceEffectRefraction::Render   imagespaceeffectrefraction.cpp:78
namespace f4m_1428d0590 {
// src: PC_PDB_2019 0x1428d0590 (declaration types; members are read and written at byte offsets)

extern uint8_t ImageSpaceEffectRefraction_bClearedNormalsTexture;
extern uint8_t ImageSpaceEffectRefraction_bActive;
void ImageSpaceEffect_SetTexture(uint8_t*, int32_t, uint8_t*, int32_t);

void ImageSpaceEffectRefraction_Render(uint8_t* self, uint8_t* a1, uint8_t* a2)
{
    uint64_t v0;
    uint64_t t0;
    uint64_t r1;
    uint64_t t2;
    uint64_t t3;
    if ((*(uint8_t*)(self + 0x9) != (uint8_t)0x0)) {
        t0 = *(uint64_t*)(self);
        r1 = ((uint64_t (*)(uint8_t*, uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t0 + 0x48))(self, a2);
        *(uint8_t*)(self + 0x9) = (uint8_t)r1;
    }
    if ((*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x18)) != (uint64_t)0)) {
        v0 = (*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x18)) + 0xfffffffffffffee8ull);
    } else {
        v0 = 0;
    }
    t2 = *(uint64_t*)(self + 0x30);
    t3 = *(uint64_t*)((uint8_t*)(uint8_t*)t2);
    ImageSpaceEffect_SetTexture((uint8_t*)(v0 + (uint64_t)0x118), 0, (uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x48)), 0);
    ImageSpaceEffect_SetTexture((uint8_t*)(v0 + (uint64_t)0x118), 1, (uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x48) + 0x8), 1);
    ImageSpaceEffect_SetTexture((uint8_t*)(v0 + (uint64_t)0x118), (int32_t)(0 + 2), (self + 0xb0), 0);
    ((void (*)(uint64_t, uint8_t*, uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)(v0 + (uint64_t)0x118)) + 0x8))((v0 + (uint64_t)0x118), a1, t3);
    ImageSpaceEffect_SetTexture((uint8_t*)(v0 + (uint64_t)0x118), 0, 0, 0);
    ImageSpaceEffect_SetTexture((uint8_t*)(v0 + (uint64_t)0x118), (int32_t)(0 + 1), 0, 0);
    ImageSpaceEffect_SetTexture((uint8_t*)(v0 + (uint64_t)0x118), (int32_t)(0 + 2), 0, 0);
    ImageSpaceEffectRefraction_bClearedNormalsTexture = (uint8_t)0x0;
    ImageSpaceEffectRefraction_bActive = (uint8_t)0x0;
}
}   // namespace f4m_1428d0590

// @f4 0x142b4fee0
// `dynamic initializer for 'ImageSpaceEffectRefraction::kRenderNormalScreenSpaceBoundMax''   imagespaceeffectrefraction.cpp:26
namespace f4m_142b4fef0 {
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern float ImageSpaceEffectRefraction_kRenderNormalScreenSpaceBoundMax;
extern float DAT_146733424;
extern float DAT_146733428;

void init_kRenderNormalScreenSpaceBoundMax()
{
    ImageSpaceEffectRefraction_kRenderNormalScreenSpaceBoundMax = NiPoint3_ZERO;
    DAT_146733424 = DAT_145c08da4;
    DAT_146733428 = DAT_145c08da8;
}
}   // namespace f4m_142b4fef0

// @f4 0x142b4ff20
// `dynamic initializer for 'ImageSpaceEffectRefraction::kRenderNormalScreenSpaceBoundMin''   imagespaceeffectrefraction.cpp:25
namespace f4m_142b4ff30 {
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern float ImageSpaceEffectRefraction_kRenderNormalScreenSpaceBoundMin;
extern float DAT_146733414;
extern float DAT_146733418;

void init_kRenderNormalScreenSpaceBoundMin()
{
    ImageSpaceEffectRefraction_kRenderNormalScreenSpaceBoundMin = NiPoint3_ZERO;
    DAT_146733414 = DAT_145c08da4;
    DAT_146733418 = DAT_145c08da8;
}
}   // namespace f4m_142b4ff30
