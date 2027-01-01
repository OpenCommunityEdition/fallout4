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

// @f4 0x140378c10
// BGSLightingTemplate::InitializeData   bgslightingtemplate.cpp:41
namespace f4m_140378c20 {
void BGSLightingTemplate_InitializeData(void* self)
{
    *reinterpret_cast<uint64_t*>(static_cast<unsigned char*>(self) + 0xb0) = 0;
}
}   // namespace f4m_140378c20

// @f4 0x140378c30
// BGSLightingTemplate::GetDataAmbient   bgslightingtemplate.cpp:124
namespace f4m_140378c40 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_140378c40 {
    uint8_t unknown0[32];
    int value;
};

// Reads the value through argument 1.
int BGSLightingTemplate_GetDataAmbient(Owner_140378c40* p) { return p->value; }
}   // namespace f4m_140378c40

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

// @f4 0x140378ca0
// BGSLightingTemplate::SetDataAmbient   bgslightingtemplate.cpp:143
namespace f4m_140378cb0 {
// Stand-in for the owner class until include/ defines it.
struct Owner_140378cb0 {
    uint8_t unknown0[32];
    int value;
};

// Stores the incoming value into the object's field.
void BGSLightingTemplate_SetDataAmbient(Owner_140378cb0* p, int value) { p->value = value; }
}   // namespace f4m_140378cb0

// @f4 0x140378cb0
// BGSLightingTemplate::GetDataDirectional   bgslightingtemplate.cpp:152
namespace f4m_140378cc0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_140378cc0 {
    uint8_t unknown0[36];
    int value;
};

// Reads the value through argument 1.
int BGSLightingTemplate_GetDataDirectional(Owner_140378cc0* p) { return p->value; }
}   // namespace f4m_140378cc0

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

// @f4 0x140378d20
// BGSLightingTemplate::SetDataDirectional   bgslightingtemplate.cpp:171
namespace f4m_140378d30 {
// Stand-in for the owner class until include/ defines it.
struct Owner_140378d30 {
    uint8_t unknown0[36];
    int value;
};

// Stores the incoming value into the object's field.
void BGSLightingTemplate_SetDataDirectional(Owner_140378d30* p, int value) { p->value = value; }
}   // namespace f4m_140378d30

// @f4 0x140378d30
// BGSLightingTemplate::GetDataDirectionalXY   bgslightingtemplate.cpp:179
namespace f4m_140378d40 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_140378d40 {
    uint8_t unknown0[52];
    int value;
};

// Reads the value through argument 1.
int BGSLightingTemplate_GetDataDirectionalXY(Owner_140378d40* p) { return p->value; }
}   // namespace f4m_140378d40

// @f4 0x140378d40
// BGSLightingTemplate::SetDataDirectionalXY   bgslightingtemplate.cpp:186
namespace f4m_140378d50 {
// Reasoned: an angle in degrees, clamped to 360.
struct FUN_140378d50_Object
{
    void BGSLightingTemplate_SetDataDirectionalXY(uint32_t degrees);

    uint8_t  unk00[0x34];
    uint32_t angle; // 0x34
};

void FUN_140378d50_Object::BGSLightingTemplate_SetDataDirectionalXY(uint32_t degrees)
{
    angle = degrees > 360 ? 360 : degrees;
}
}   // namespace f4m_140378d50

// @f4 0x140378d60
// BGSLightingTemplate::GetDataDirectionalZ   bgslightingtemplate.cpp:194
namespace f4m_140378d70 {
uint32_t BGSLightingTemplate_GetDataDirectionalZ(const unsigned char* object)
{
    return *reinterpret_cast<const uint32_t*>(object + 0x38);
}
}   // namespace f4m_140378d70

// @f4 0x140378d70
// BGSLightingTemplate::SetDataDirectionalZ   bgslightingtemplate.cpp:201
namespace f4m_140378d80 {
// Reasoned: an angle in degrees, clamped to 360.
struct FUN_140378d80_Object
{
    void BGSLightingTemplate_SetDataDirectionalZ(uint32_t degrees);

    uint8_t  unk00[0x38];
    uint32_t angle; // 0x38
};

void FUN_140378d80_Object::BGSLightingTemplate_SetDataDirectionalZ(uint32_t degrees)
{
    angle = degrees > 360 ? 360 : degrees;
}
}   // namespace f4m_140378d80

// @f4 0x140378d90
// BGSLightingTemplate::GetDataDirectionalFade   bgslightingtemplate.cpp:208
namespace f4m_140378da0 {
// Stand-in for the object this getter reads.
struct RatioOwnerA0
{
    uint64_t unk00; // 00
    uint64_t unk08; // 08
    uint64_t unk10; // 10
    uint64_t unk18; // 18
    uint64_t unk20; // 20
    uint64_t unk28; // 28
    uint64_t unk30; // 30
    float unk38;    // 38
    float ratio;    // 3C
};

float BGSLightingTemplate_GetDataDirectionalFade(RatioOwnerA0* owner)
{
    return owner->ratio;
}
}   // namespace f4m_140378da0

// @f4 0x140378da0
// BGSLightingTemplate::SetDataDirectionalFade   bgslightingtemplate.cpp:215
namespace f4m_140378db0 {
// Stand-in for the object this setter writes.
struct RatioOwnerB0
{
    uint64_t unk00; // 00
    uint64_t unk08; // 08
    uint64_t unk10; // 10
    uint64_t unk18; // 18
    uint64_t unk20; // 20
    uint64_t unk28; // 28
    uint64_t unk30; // 30
    float unk38;    // 38
    float ratio;    // 3C
};

void BGSLightingTemplate_SetDataDirectionalFade(RatioOwnerB0* owner, float ratio)
{
    owner->ratio = ratio;
}
}   // namespace f4m_140378db0

// @f4 0x140378db0
// BGSLightingTemplate::GetDataFogNear   bgslightingtemplate.cpp:224
namespace f4m_140378dc0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_140378dc0 {
    uint8_t unknown0[40];
    int value;
};

// Reads the value through argument 1.
int BGSLightingTemplate_GetDataFogNear(Owner_140378dc0* p) { return p->value; }
}   // namespace f4m_140378dc0

// @f4 0x140378dc0
// BGSLightingTemplate::GetDataFogFar   bgslightingtemplate.cpp:228
namespace f4m_140378dd0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_140378dd0 {
    uint8_t unknown0[104];
    int value;
};

// Reads the value through argument 1.
int BGSLightingTemplate_GetDataFogFar(Owner_140378dd0* p) { return p->value; }
}   // namespace f4m_140378dd0

// @f4 0x140378dd0
// BGSLightingTemplate::GetDataFogHighNear   bgslightingtemplate.cpp:232
namespace f4m_140378de0 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    unsigned char pad80;
    unsigned char pad81;
    unsigned char pad82;
    unsigned char pad83;
    unsigned int unk84;
};

unsigned int BGSLightingTemplate_GetDataFogHighNear(C* self)
{
    return self->unk84;
}
}   // namespace f4m_140378de0

// @f4 0x140378de0
// BGSLightingTemplate::GetDataFogHighFar   bgslightingtemplate.cpp:236
namespace f4m_140378df0 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    long long unk80;
    unsigned int unk88;
};

unsigned int BGSLightingTemplate_GetDataFogHighFar(C* self)
{
    return self->unk88;
}
}   // namespace f4m_140378df0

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

// @f4 0x140378f70
// BGSLightingTemplate::SetDataFogNear   bgslightingtemplate.cpp:255
namespace f4m_140378f80 {
// Stand-in for the owner class until include/ defines it.
struct Owner_140378f80 {
    uint8_t unknown0[40];
    int value;
};

// Stores the incoming value into the object's field.
void BGSLightingTemplate_SetDataFogNear(Owner_140378f80* p, int value) { p->value = value; }
}   // namespace f4m_140378f80

// @f4 0x140378f80
// BGSLightingTemplate::SetDataFogFar   bgslightingtemplate.cpp:274
namespace f4m_140378f90 {
// Stand-in for the owner class until include/ defines it.
struct Owner_140378f90 {
    uint8_t unknown0[104];
    int value;
};

// Stores the incoming value into the object's field.
void BGSLightingTemplate_SetDataFogFar(Owner_140378f90* p, int value) { p->value = value; }
}   // namespace f4m_140378f90

// @f4 0x140378f90
// BGSLightingTemplate::SetDataFogHighNear   bgslightingtemplate.cpp:293
namespace f4m_140378fa0 {
struct Obj {
    char m_pad[0x84];
    int m_value;
};

void BGSLightingTemplate_SetDataFogHighNear(Obj* self, int v) { self->m_value = v; }
}   // namespace f4m_140378fa0

// @f4 0x140378fa0
// BGSLightingTemplate::SetDataFogHighFar   bgslightingtemplate.cpp:312
namespace f4m_140378fb0 {
struct Obj {
    char m_pad[0x88];
    int m_value;
};

void BGSLightingTemplate_SetDataFogHighFar(Obj* self, int v) { self->m_value = v; }
}   // namespace f4m_140378fb0

// @f4 0x140378fb0
// BGSLightingTemplate::GetDataFogNearColorScale   bgslightingtemplate.cpp:317
namespace f4m_140378fc0 {
float BGSLightingTemplate_GetDataFogNearColorScale(const void *object) {
  const char *bytes = static_cast<const char *>(object);
  return *reinterpret_cast<const float *>(bytes + 0x90);
}
}   // namespace f4m_140378fc0

// @f4 0x140378fc0
// BGSLightingTemplate::GetDataFogFarColorScale   bgslightingtemplate.cpp:321
namespace f4m_140378fd0 {
float BGSLightingTemplate_GetDataFogFarColorScale(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0x94);
}
}   // namespace f4m_140378fd0

// @f4 0x140378fd0
// BGSLightingTemplate::GetDataFogHighNearColorScale   bgslightingtemplate.cpp:325
namespace f4m_140378fe0 {
float BGSLightingTemplate_GetDataFogHighNearColorScale(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0x98);
}
}   // namespace f4m_140378fe0

// @f4 0x140378fe0
// BGSLightingTemplate::GetDataFogHighFarColorScale   bgslightingtemplate.cpp:329
namespace f4m_140378ff0 {
float BGSLightingTemplate_GetDataFogHighFarColorScale(const void* record)
{
    const char* data = static_cast<const char*>(record);
    return *reinterpret_cast<const float*>(data + 0x9c);
}
}   // namespace f4m_140378ff0

// @f4 0x140378ff0
// BGSLightingTemplate::SetDataFogNearColorScale   bgslightingtemplate.cpp:333
namespace f4m_140379000 {
void BGSLightingTemplate_SetDataFogNearColorScale(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x90) = value;
}
}   // namespace f4m_140379000

// @f4 0x140379000
// BGSLightingTemplate::SetDataFogFarColorScale   bgslightingtemplate.cpp:337
namespace f4m_140379010 {
void BGSLightingTemplate_SetDataFogFarColorScale(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x94) = value;
}
}   // namespace f4m_140379010

// @f4 0x140379010
// BGSLightingTemplate::SetDataFogHighNearColorScale   bgslightingtemplate.cpp:341
namespace f4m_140379020 {
void BGSLightingTemplate_SetDataFogHighNearColorScale(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x98) = value;
}
}   // namespace f4m_140379020

// @f4 0x140379020
// BGSLightingTemplate::SetDataFogHighFarColorScale   bgslightingtemplate.cpp:345
namespace f4m_140379030 {
void BGSLightingTemplate_SetDataFogHighFarColorScale(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x9c) = value;
}
}   // namespace f4m_140379030

// @f4 0x140379030
// BGSLightingTemplate::GetDataFogNearPlane   bgslightingtemplate.cpp:354
namespace f4m_140379040 {
// Owner of a float at 0x2c; the class is not identified yet.
class Unknown140379040 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    int unk28;
    float unk2c;

    float BGSLightingTemplate_GetDataFogNearPlane() const;
};

// Returns the float stored at 0x2c.
float Unknown140379040::BGSLightingTemplate_GetDataFogNearPlane() const
{
    return unk2c;
}
}   // namespace f4m_140379040

// @f4 0x140379040
// BGSLightingTemplate::SetDataFogNearPlane   bgslightingtemplate.cpp:361
namespace f4m_140379050 {
// Stand-in for the object whose length field this setter writes.
struct LengthOwner50
{
    uint64_t unk00; // 00
    uint64_t unk08; // 08
    uint64_t unk10; // 10
    uint64_t unk18; // 18
    uint64_t unk20; // 20
    uint32_t unk28; // 28
    float length;   // 2C
};

void BGSLightingTemplate_SetDataFogNearPlane(LengthOwner50* owner, float length)
{
    owner->length = length;
}
}   // namespace f4m_140379050

// @f4 0x140379050
// BGSLightingTemplate::GetDataFogFarPlane   bgslightingtemplate.cpp:370
namespace f4m_140379060 {
// Owner of a float at 0x30; the class is not identified yet.
class Unknown140379060 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    float unk30;

    float BGSLightingTemplate_GetDataFogFarPlane() const;
};

// Returns the float stored at 0x30.
float Unknown140379060::BGSLightingTemplate_GetDataFogFarPlane() const
{
    return unk30;
}
}   // namespace f4m_140379060

// @f4 0x140379060
// BGSLightingTemplate::SetDataFogFarPlane   bgslightingtemplate.cpp:377
namespace f4m_140379070 {
struct Self140379070 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028;
    float value;
};

// src: reasoned - field accessor at offset 0x30
void BGSLightingTemplate_SetDataFogFarPlane(Self140379070* self, float value)
{
    self->value = value;
}
}   // namespace f4m_140379070

// @f4 0x140379070
// BGSLightingTemplate::GetDataFogHeightMid   bgslightingtemplate.cpp:384
namespace f4m_140379080 {
// Owner of a float at 0x7c; the class is not identified yet.
class Unknown140379080 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    int unk78;
    float unk7c;

    float BGSLightingTemplate_GetDataFogHeightMid() const;
};

// Returns the float stored at 0x7c.
float Unknown140379080::BGSLightingTemplate_GetDataFogHeightMid() const
{
    return unk7c;
}
}   // namespace f4m_140379080

// @f4 0x140379080
// BGSLightingTemplate::SetDataFogHeightMid   bgslightingtemplate.cpp:391
namespace f4m_140379090 {
struct Self140379090 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048; void* f050; void* f058; void* f060; void* f068; void* f070; int f078;
    float value;
};

// src: reasoned - field accessor at offset 0x7c
void BGSLightingTemplate_SetDataFogHeightMid(Self140379090* self, float value)
{
    self->value = value;
}
}   // namespace f4m_140379090

// @f4 0x140379090
// BGSLightingTemplate::GetDataFogHeightRange   bgslightingtemplate.cpp:398
namespace f4m_1403790a0 {
float BGSLightingTemplate_GetDataFogHeightRange(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0x80);
}
}   // namespace f4m_1403790a0

// @f4 0x1403790a0
// BGSLightingTemplate::SetDataFogHeightRange   bgslightingtemplate.cpp:405
namespace f4m_1403790b0 {
void BGSLightingTemplate_SetDataFogHeightRange(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x80) = value;
}
}   // namespace f4m_1403790b0

// @f4 0x1403790b0
// BGSLightingTemplate::GetDataFogFarHeightMid   bgslightingtemplate.cpp:412
namespace f4m_1403790c0 {
float BGSLightingTemplate_GetDataFogFarHeightMid(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0xa0);
}
}   // namespace f4m_1403790c0

// @f4 0x1403790c0
// BGSLightingTemplate::SetDataFogFarHeightMid   bgslightingtemplate.cpp:419
namespace f4m_1403790d0 {
void BGSLightingTemplate_SetDataFogFarHeightMid(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0xa0) = value;
}
}   // namespace f4m_1403790d0

// @f4 0x1403790d0
// BGSLightingTemplate::GetDataFogFarHeightRange   bgslightingtemplate.cpp:426
namespace f4m_1403790e0 {
float BGSLightingTemplate_GetDataFogFarHeightRange(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0xa4);
}
}   // namespace f4m_1403790e0

// @f4 0x1403790e0
// BGSLightingTemplate::SetDataFogFarHeightRange   bgslightingtemplate.cpp:433
namespace f4m_1403790f0 {
void BGSLightingTemplate_SetDataFogFarHeightRange(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0xa4) = value;
}
}   // namespace f4m_1403790f0

// @f4 0x1403790f0
// BGSLightingTemplate::GetDataFogPower   bgslightingtemplate.cpp:440
namespace f4m_140379100 {
// Owner of a float at 0x44; the class is not identified yet.
class Unknown140379100 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    int unk40;
    float unk44;

    float BGSLightingTemplate_GetDataFogPower() const;
};

// Returns the float stored at 0x44.
float Unknown140379100::BGSLightingTemplate_GetDataFogPower() const
{
    return unk44;
}
}   // namespace f4m_140379100

// @f4 0x140379100
// BGSLightingTemplate::SetDataFogPower   bgslightingtemplate.cpp:447
namespace f4m_140379110 {
struct Self140379110 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; int f040;
    float value;
};

// src: reasoned - field accessor at offset 0x44
void BGSLightingTemplate_SetDataFogPower(Self140379110* self, float value)
{
    self->value = value;
}
}   // namespace f4m_140379110

// @f4 0x140379110
// BGSLightingTemplate::GetDataFogClamp   bgslightingtemplate.cpp:454
namespace f4m_140379120 {
struct Self140379120 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048; void* f050; void* f058; void* f060; int f068;
    float value;
};

// src: reasoned - field accessor at offset 0x6c
float BGSLightingTemplate_GetDataFogClamp(Self140379120* self)
{
    return self->value;
}
}   // namespace f4m_140379120

// @f4 0x140379120
// BGSLightingTemplate::SetDataFogClamp   bgslightingtemplate.cpp:461
namespace f4m_140379130 {
struct Self140379130 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048; void* f050; void* f058; void* f060; int f068;
    float value;
};

// src: reasoned - field accessor at offset 0x6c
void BGSLightingTemplate_SetDataFogClamp(Self140379130* self, float value)
{
    self->value = value;
}
}   // namespace f4m_140379130

// @f4 0x140379130
// BGSLightingTemplate::GetDataFogHighDensityScale   bgslightingtemplate.cpp:468
namespace f4m_140379140 {
float BGSLightingTemplate_GetDataFogHighDensityScale(const void* lightingTemplate)
{
    const char* data = static_cast<const char*>(lightingTemplate);
    const float* fogHighDensityScale = reinterpret_cast<const float*>(data + 0x8C);
    return *fogHighDensityScale;
}
}   // namespace f4m_140379140

// @f4 0x140379140
// BGSLightingTemplate::SetDataFogHighDensityScale   bgslightingtemplate.cpp:475
namespace f4m_140379150 {
void BGSLightingTemplate_SetDataFogHighDensityScale(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x8c) = value;
}
}   // namespace f4m_140379150

// @f4 0x140379150
// BGSLightingTemplate::GetDataClipDist   bgslightingtemplate.cpp:484
namespace f4m_140379160 {
struct Self140379160 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038;
    float value;
};

// src: reasoned - field accessor at offset 0x40
float BGSLightingTemplate_GetDataClipDist(Self140379160* self)
{
    return self->value;
}
}   // namespace f4m_140379160

// @f4 0x140379160
// BGSLightingTemplate::SetDataClipDist   bgslightingtemplate.cpp:491
namespace f4m_140379170 {
struct Self140379170 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038;
    float value;
};

// src: reasoned - field accessor at offset 0x40
void BGSLightingTemplate_SetDataClipDist(Self140379170* self, float value)
{
    self->value = value;
}
}   // namespace f4m_140379170

// @f4 0x140379170
// BGSLightingTemplate::GetDataLightFadeStart   bgslightingtemplate.cpp:511
namespace f4m_140379180 {
struct Self140379180 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048; void* f050; void* f058; void* f060; void* f068;
    float value;
};

// src: reasoned - field accessor at offset 0x70
float BGSLightingTemplate_GetDataLightFadeStart(Self140379180* self)
{
    return self->value;
}
}   // namespace f4m_140379180

// @f4 0x140379180
// BGSLightingTemplate::SetDataLightFadeStart   bgslightingtemplate.cpp:518
namespace f4m_140379190 {
struct Self140379190 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048; void* f050; void* f058; void* f060; void* f068;
    float value;
};

// src: reasoned - field accessor at offset 0x70
void BGSLightingTemplate_SetDataLightFadeStart(Self140379190* self, float value)
{
    self->value = value;
}
}   // namespace f4m_140379190

// @f4 0x140379190
// BGSLightingTemplate::GetDataLightFadeEnd   bgslightingtemplate.cpp:525
namespace f4m_1403791a0 {
struct Self1403791a0 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048; void* f050; void* f058; void* f060; void* f068; int f070;
    float value;
};

// src: reasoned - field accessor at offset 0x74
float BGSLightingTemplate_GetDataLightFadeEnd(Self1403791a0* self)
{
    return self->value;
}
}   // namespace f4m_1403791a0

// @f4 0x1403791a0
// BGSLightingTemplate::SetDataLightFadeEnd   bgslightingtemplate.cpp:532
namespace f4m_1403791b0 {
struct Self1403791b0 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048; void* f050; void* f058; void* f060; void* f068; int f070;
    float value;
};

// src: reasoned - field accessor at offset 0x74
void BGSLightingTemplate_SetDataLightFadeEnd(Self1403791b0* self, float value)
{
    self->value = value;
}
}   // namespace f4m_1403791b0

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

// @f4 0x1403791d0
// BGSLightingTemplate::GetDataAmbientFresnel   bgslightingtemplate.cpp:503
namespace f4m_1403791e0 {
float BGSLightingTemplate_GetDataAmbientFresnel(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0xd4);
}
}   // namespace f4m_1403791e0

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

// @f4 0x140379590
// ConcreteFormFactory<BGSLightingTemplate,112>::ConcreteFormFactory<BGSLightingTemplate,112>   tesform.h:206
namespace f4m_1403795a0 {
class TESForm;
class BGSLightingTemplate;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSLightingTemplate, 112>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(112, this);
}
}   // namespace f4m_1403795a0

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

// @f4 0x140379690
// ConcreteFormFactory<BGSLightingTemplate,112>::~ConcreteFormFactory<BGSLightingTemplate,112>   tesform.h:207
namespace f4m_1403796a0 {
class TESForm;
class BGSLightingTemplate;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSLightingTemplate, 112>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(112);
    IFormFactory_dtor(this);
}
}   // namespace f4m_1403796a0

// @f4 0x1403796f0
// ConcreteFormFactory<BGSLightingTemplate,112>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_140379700 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSLightingTemplate;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<BGSLightingTemplate, 112>* ConcreteFormFactory_scalar_deleting_destructor(ConcreteFormFactory<BGSLightingTemplate, 112>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSLightingTemplate, 112>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140379700
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140379760
// ConcreteObjectFormFactory<BGSLightingTemplate,112,87,7>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_140379770 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSLightingTemplate;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<BGSLightingTemplate, 112>* ConcreteObjectFormFactory_scalar_deleting_destructor(ConcreteFormFactory<BGSLightingTemplate, 112>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSLightingTemplate, 112>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140379770
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1403797d0
// BGSLightingTemplate::`scalar deleting destructor'
namespace f4m_1403797e0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void TESForm_dtor(void* object);

// src: RTTI (BGSLightingTemplate, vtable slot 0 is its scalar deleting destructor)
class BGSLightingTemplate
{
public:
	virtual ~BGSLightingTemplate() { TESForm_dtor(this); }

	void* BGSLightingTemplate_scalar_deleting_destructor(unsigned int flags);
};

void* BGSLightingTemplate::BGSLightingTemplate_scalar_deleting_destructor(unsigned int flags)
{
	this->BGSLightingTemplate::~BGSLightingTemplate();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1403797e0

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

// @f4 0x1403798c0
// ConcreteFormFactory<BGSLightingTemplate,112>::GetFormID   tesform.h:219
namespace f4m_1403798d0 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSLightingTemplate factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSLightingTemplateFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x70);
}
}   // namespace f4m_1403798d0

// @f4 0x1403798d0
// ConcreteFormFactory<BGSLightingTemplate,112>::GetFormName   tesform.h:215
namespace f4m_1403798e0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1403798e0

// @f4 0x1403798e0
// ConcreteObjectFormFactory<BGSLightingTemplate,112,87,7>::GetObjectCategory   tesform.h:235
namespace f4m_1403798f0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSLightingTemplate factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSLightingTemplateFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x7);
}
}   // namespace f4m_1403798f0

// @f4 0x1403798f0
// ConcreteObjectFormFactory<BGSLightingTemplate,112,87,7>::GetObjectName   tesform.h:233
namespace f4m_140379900 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140379900

// @f4 0x140379900
// ConcreteObjectFormFactory<BGSLightingTemplate,112,87,7>::GetObjectType   tesform.h:234
namespace f4m_140379910 {
class LightingTemplateFormFactory
{
public:
    unsigned int ConcreteObjectFormFactory_GetObjectType() const;
};

// The factory's registered object type for BGSLightingTemplate.
unsigned int LightingTemplateFormFactory::ConcreteObjectFormFactory_GetObjectType() const
{
    return 87;
}
}   // namespace f4m_140379910

// @f4 0x140379910
// BGSDirectionalAmbientLightingColors::QColor   bgsdirectionalambientlightingcolors.h:53
namespace f4m_140379920 {
// Indexed read of a 32-bit element from a contiguous array; the index is signed.
int BGSDirectionalAmbientLightingColors_QColor(const int* elements, int index)
{
    return elements[index];
}
}   // namespace f4m_140379920

// @f4 0x140379920
// BGSDirectionalAmbientLightingColors::QFresnel   bgsdirectionalambientlightingcolors.h:56
namespace f4m_140379930 {
struct Self140379930 {
    void* f000; void* f008; void* f010; int f018;
    float value;
};

// src: reasoned - field accessor at offset 0x1c
float BGSDirectionalAmbientLightingColors_QFresnel(Self140379930* self)
{
    return self->value;
}
}   // namespace f4m_140379930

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
