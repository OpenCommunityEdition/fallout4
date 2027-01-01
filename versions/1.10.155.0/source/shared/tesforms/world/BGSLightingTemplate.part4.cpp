#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include "TESObjectREFR.h"
#include "BSScrapArray.h"
#include <new>

// @f4 0x140378ba0
// BGSLightingTemplate::BGSLightingTemplate   bgslightingtemplate.cpp:27
namespace f4m_140378bb0 {
extern "C" void TESForm_ctor(void* self);
extern "C" void INTERIOR_DATA_ctor(void* self);
extern "C" void BGSDirectionalAmbientLightingColors_ctor(void* self);
extern "C" void* DAT_142c83078;

struct BGSLightingTemplate_140378bb0 {
    void* vtable;
    uint8_t unk08[0x12];
    uint8_t unk1a;
    uint8_t unk1b[0x95];
    uint64_t unk_b0;
    uint8_t unk_b8[0x8];
};

extern "C" BGSLightingTemplate_140378bb0* BGSLightingTemplate_ctor(BGSLightingTemplate_140378bb0* self)
{
    TESForm_ctor(self);
    self->vtable = &DAT_142c83078;
    INTERIOR_DATA_ctor(reinterpret_cast<uint8_t*>(self) + 0x20);
    BGSDirectionalAmbientLightingColors_ctor(reinterpret_cast<uint8_t*>(self) + 0xB8);
    self->unk1a = 0x70;
    self->unk_b0 = 0;
    return self;
}
}   // namespace f4m_140378bb0

// @f4 0x140378c40
// BGSLightingTemplate::GetDataAmbientColor   bgslightingtemplate.cpp:133
namespace f4m_140378c50 {
extern float DAT_142c5b73c;

struct ColorSource_140378c50
{
    char pad00[0x20];
    uint32_t color;
};

struct ColorFloat_140378c50
{
    float r;
    float g;
    float b;
};

void BGSLightingTemplate_GetDataAmbientColor(const ColorSource_140378c50* source, ColorFloat_140378c50* out)
{
    uint32_t color = source->color;
    float scale = DAT_142c5b73c;
    uint16_t word = (uint16_t)color;
    out->r = (float)(uint8_t)color * scale;
    out->g = (float)(uint8_t)(word >> 8) * scale;
    out->b = (float)(uint8_t)(color >> 16) * scale;
}
}   // namespace f4m_140378c50

// @f4 0x140378cc0
// BGSLightingTemplate::GetDataDirectionalColor   bgslightingtemplate.cpp:161
namespace f4m_140378cd0 {
extern float DAT_142c5b73c;

struct ColorSource_140378cd0
{
    char pad00[0x24];
    uint32_t color;
};

struct ColorFloat_140378cd0
{
    float r;
    float g;
    float b;
};

void BGSLightingTemplate_GetDataDirectionalColor(ColorSource_140378cd0* source, ColorFloat_140378cd0* out)
{
    uint32_t color = source->color;
    float scale = DAT_142c5b73c;
    uint16_t low = (uint16_t)color;
    uint8_t g = (uint8_t)(low >> 8);
    uint8_t b = (uint8_t)(color >> 16);
    out->r = (float)(uint8_t)color * scale;
    out->g = (float)g * scale;
    out->b = (float)b * scale;
}
}   // namespace f4m_140378cd0

// @f4 0x140378df0
// BGSLightingTemplate::GetDataFogColorNear   bgslightingtemplate.cpp:245
namespace f4m_140378e00 {
extern const float DAT_142c5b73c;

struct NiColor
{
    float r, g, b;
};

// src: PDB 1.10.155 (BGSLightingTemplate::Data) - packed RGB fog color at +0x28
struct BGSLightingTemplate
{
    char pad[0x28];
    unsigned int iFogColorNear;
};

// src: PDB 1.10.155 BGSLightingTemplate::GetDataFogColorNear
void BGSLightingTemplate_GetDataFogColorNear(BGSLightingTemplate* this_ptr, NiColor* acolColor)
{
    unsigned int iFogColorNear = this_ptr->iFogColorNear;
    float scale = DAT_142c5b73c;
    acolColor->r = (float)(unsigned char)(iFogColorNear) * scale;
    acolColor->g = (float)(unsigned char)((unsigned short)iFogColorNear >> 8) * scale;
    acolColor->b = (float)(unsigned char)(iFogColorNear >> 16) * scale;
}
}   // namespace f4m_140378e00

// @f4 0x140378e50
// BGSLightingTemplate::GetDataFogColorFar   bgslightingtemplate.cpp:264
namespace f4m_140378e60 {
// Reciprocal of 255, used to normalise 8-bit colour channels.
extern float DAT_142c5b73c;

// An object holding a packed 24-bit colour at offset 0x68.
struct PackedColourSource {
    char reserved[0x68];
    uint32_t colour;
};

// Expands the three packed colour channels into normalised floating-point
// components, writing the result to out.
void BGSLightingTemplate_GetDataFogColorFar(const PackedColourSource* source, float* out)
{
    uint32_t packed = source->colour;
    float scale = DAT_142c5b73c;

    uint8_t red = uint8_t(packed);
    uint8_t green = uint8_t(uint16_t(packed) >> 8);
    uint8_t blue = uint8_t(packed >> 16);

    out[0] = float(int(red)) * scale;
    out[1] = float(int(green)) * scale;
    out[2] = float(int(blue)) * scale;
}
}   // namespace f4m_140378e60

// @f4 0x140378eb0
// BGSLightingTemplate::GetDataFogColorHighNear   bgslightingtemplate.cpp:283
namespace f4m_140378ec0 {
extern float DAT_142c5b73c;

struct ColorSource_140378ec0
{
    char pad00[0x84];
    uint32_t color;
};

struct ColorFloat_140378ec0
{
    float r;
    float g;
    float b;
};

void BGSLightingTemplate_GetDataFogColorHighNear(ColorSource_140378ec0* source, ColorFloat_140378ec0* out)
{
    uint32_t color = source->color;
    float scale = DAT_142c5b73c;
    int r = (uint8_t)color;
    int g = (uint8_t)((uint16_t)color >> 8);
    int b = (uint8_t)(color >> 16);
    out->r = (float)r * scale;
    out->g = (float)g * scale;
    out->b = (float)b * scale;
}
}   // namespace f4m_140378ec0

// @f4 0x140378f10
// BGSLightingTemplate::GetDataFogColorHighFar   bgslightingtemplate.cpp:302
namespace f4m_140378f20 {
void BGSLightingTemplate_GetDataFogColorHighFar(const void* self, float* out) {
    const uint32_t packed = static_cast<const uint32_t*>(self)[34];
    const float scale = 1.0f / 255.0f;

    out[0] = static_cast<float>(static_cast<int>(static_cast<uint8_t>(packed))) * scale;
    out[1] = static_cast<float>(static_cast<int>(static_cast<uint8_t>(static_cast<uint16_t>(packed) >> 8))) * scale;
    out[2] = static_cast<float>(static_cast<int>(static_cast<uint8_t>(packed >> 16))) * scale;
}
}   // namespace f4m_140378f20

// @f4 0x1403791b0
// BGSLightingTemplate::GetDataDirectionalAmbientColor   bgslightingtemplate.cpp:497
namespace f4m_1403791c0 {
struct Object_1403791c0
{
    uint32_t BGSLightingTemplate_GetDataDirectionalAmbientColor(int32_t index) const;

    uint8_t unk00[0xB8];
    uint32_t values[1]; // 0xB8
};

// Returns the value at the index.
uint32_t Object_1403791c0::BGSLightingTemplate_GetDataDirectionalAmbientColor(int32_t index) const
{
    return values[index];
}
}   // namespace f4m_1403791c0

// @f4 0x1403794b0
// BGSLightingTemplate::InitItemImpl   bgslightingtemplate.cpp:108
namespace f4m_1403794c0 {
class TESFile;
class BGSGodRays;

class TESForm
{
public:
    TESFile* GetFile(int index);
    static void AddCompileIndex(uint32_t& formId, TESFile* file);

    virtual ~TESForm();
    char pad08[0x10 - 0x8];
    uint32_t flags;             // 0x10
    char pad14[0xB0 - 0x14];
    union
    {
        uint32_t godRaysId;     // 0xB0
        BGSGodRays* godRays;
    };
    bool IsDeleted() const { return (flags >> 3) & 1; }
};

class BGSGodRays : public TESForm
{
};

TESForm* TESForm_GetFormByNumericID(uint32_t formId);
void TESForm_SetInitialized(void* self, bool flag);

class BGSLightingTemplate : public TESForm
{
public:
    void BGSLightingTemplate_InitItemImpl();

};

void BGSLightingTemplate::BGSLightingTemplate_InitItemImpl()
{
    if (!IsDeleted())
    {
        uint32_t id = godRaysId;
        if (id)
        {
            AddCompileIndex(id, GetFile(-1));
            godRays = dynamic_cast<BGSGodRays*>(TESForm_GetFormByNumericID(id));
        }
        TESForm_SetInitialized(this, true);
    }
}
}   // namespace f4m_1403794c0

// @f4 0x140379600
// INTERIOR_DATA::INTERIOR_DATA   tesobjectcell.h:288
namespace f4m_140379610 {
struct Member28
{
	char data[0x20];
};

#pragma pack(push, 1)
struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned int u18;
	unsigned __int64 u1c;
	unsigned int u24;
	Member28 k28;
	unsigned int u48;
	unsigned __int64 u4c;
	unsigned int u54;
	unsigned __int64 u58;
	unsigned __int64 u60;
	unsigned int u68;
	unsigned int u6c;
	unsigned int u70;
	unsigned int u74;
	unsigned int u78;
	unsigned __int64 u7c;
	unsigned __int64 u84;
};
#pragma pack(pop)
void BGSDirectionalAmbientLightingColors_ctor(void* apThis);

Object* INTERIOR_DATA_ctor(Object* apThis)
{
	BGSDirectionalAmbientLightingColors_ctor(&apThis->k28);
	apThis->u1c = 0x3f800000;
	apThis->u18 = 0;
	apThis->u48 = 0;
	apThis->u54 = 0;
	apThis->u0 = 0;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u84 = 0;
	apThis->u68 = 0;
	apThis->u24 = 0x3f800000;
	apThis->u4c = 0x3f800000;
	apThis->u58 = 0x79f;
	apThis->u60 = 0x461c4000;
	apThis->u7c = 0x3f800000;
	apThis->u6c = 0x3f800000;
	apThis->u70 = 0x3f800000;
	apThis->u74 = 0x3f800000;
	apThis->u78 = 0x3f800000;
	return apThis;
}
}   // namespace f4m_140379610

// @f4 0x140379830
// ConcreteFormFactory<BGSLightingTemplate,112>::Create   tesform.h:210
namespace f4m_140379840 {
struct Result1;

struct Member20_Result1
{
	char data[0x90];
};

struct Memberb8_Result1
{
	char data[0x8];
};

struct Result1
{
	void** pVtable;
	char pad08[0x12];
	unsigned char u1a;
	char pad1b[0x5];
	Member20_Result1 k20;
	unsigned __int64 ub0;
	Memberb8_Result1 kb8;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142c83078[];
void MemoryManager_UpdateInitState(void*, void*);
void TESForm_ctor(Result1*);
void INTERIOR_DATA_ctor(void*);
void BGSDirectionalAmbientLightingColors_ctor(void*);

Result1* ConcreteFormFactory_Create()
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0xd8, 0, false));
	if (r1)
	{
	TESForm_ctor(r1);
	r1->pVtable = DAT_142c83078;
	INTERIOR_DATA_ctor(&r1->k20);
	BGSDirectionalAmbientLightingColors_ctor(&r1->kb8);
	r1->u1a = 0x70;
	r1->ub0 = 0;
	return r1;
	}
	return r1;
}
}   // namespace f4m_140379840

// @f4 0x1429cac90
// `anonymous namespace'::`dynamic initializer for 'sLightingTemplateFactory''   bgslightingtemplate.cpp:20
namespace f4m_1429caca0 {
extern void* sLightingTemplateFactory_f;
extern void* DAT_142c83328[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void destroy_sLightingTemplateFactory();
int atexit_f(void (*apFunc)());

void init_sLightingTemplateFactory()
{
	IFormFactory_RegisterFormFactory(0x70, &sLightingTemplateFactory_f);
	sLightingTemplateFactory_f = DAT_142c83328;
	atexit_f(destroy_sLightingTemplateFactory);
}
}   // namespace f4m_1429caca0
