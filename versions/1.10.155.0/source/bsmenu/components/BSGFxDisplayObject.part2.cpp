#include "f4_common.h"
#include <math.h>

// @f4 0x14210dda0
// BSGFxDisplayObjectScopedUpdate::SetX   bsgfxdisplayobject.cpp:252
namespace f4m_14210ddb0 {
extern float DAT_142c4caf0[4];

struct Target
{
    uint8_t unknown000[0x10];
    double value010;
    uint8_t unknown018[0xd8];
    double value0f0;
    uint8_t unknown0f8[0xcc];
    uint16_t flags1c4;
};

void BSGFxDisplayObjectScopedUpdate_SetX(Target* object, float input)
{
    float stored = (float)object->value010;
    float difference = input - stored;
    float magnitude = fabsf(difference);
    if (magnitude > DAT_142c4caf0[0]) {
        object->flags1c4 |= 1;
        object->value0f0 = (double)input;
    }
}
}   // namespace f4m_14210ddb0

// @f4 0x14210dde0
// BSGFxDisplayObjectScopedUpdate::SetY   bsgfxdisplayobject.cpp:266
namespace f4m_14210ddf0 {
struct Object
{
    uint8_t unknown000[0x18];
    double unknown018;
    uint8_t unknown020[0xd8];
    double unknown0f8;
    uint8_t unknown100[0xc4];
    uint16_t unknown1c4;
};

extern float DAT_142c48f30[4];
extern float DAT_142c4caf0[4];

void BSGFxDisplayObjectScopedUpdate_SetY(Object* object, float value)
{
    float difference = value - (float)object->unknown018;
    if (fabsf(difference) > DAT_142c4caf0[0])
    {
        object->unknown1c4 |= 2;
        object->unknown0f8 = value;
    }
}
}   // namespace f4m_14210ddf0

// @f4 0x14210de60
// BSGFxDisplayObjectScopedUpdate::SetXScale   bsgfxdisplayobject.cpp:294
namespace f4m_14210de70 {
extern float DAT_142c4caf0;

struct Obj_14210de70 {
    char pad0[0x28];
    double a;
    char pad1[0x108 - 0x30];
    double b;
    char pad2[0x1c4 - 0x110];
    uint16_t flags;
    void BSGFxDisplayObjectScopedUpdate_SetXScale(float value);
};

void Obj_14210de70::BSGFxDisplayObjectScopedUpdate_SetXScale(float value)
{
    if (fabsf(value - (float)a) > DAT_142c4caf0) {
        flags |= 8;
        b = value;
    }
}
}   // namespace f4m_14210de70

// @f4 0x14210dea0
// BSGFxDisplayObjectScopedUpdate::SetYScale   bsgfxdisplayobject.cpp:308
namespace f4m_14210deb0 {
class BSGFxDisplayObjectScopedUpdate;
class BSGFxDisplayObjectScopedUpdate {
public:
    void SetYScale(float yscale);
};

// src: PC_PDB_2019 0x14210deb0
void BSGFxDisplayObjectScopedUpdate::SetYScale(float yscale)
{
    uint8_t *self = (uint8_t *)this;
    if (fabs(yscale - (float)*(double *)(self + 0x30)) > 0.0001f) {
        *(uint16_t *)(self + 0x1c4) = *(uint16_t *)(self + 0x1c4) | 0x10;
        *(double *)(self + 0x110) = (double)yscale;
    }
    return;
}
}   // namespace f4m_14210deb0

// @f4 0x14210dee0
// BSGFxDisplayObjectScopedUpdate::SetAlpha   bsgfxdisplayobject.cpp:322
namespace f4m_14210def0 {
namespace Scaleform
{
    namespace GFx
    {
        class Value
        {
        public:
            // src: Scaleform GFx 4 SDK (Value::DisplayInfo, 0xe0 bytes, 16-byte aligned)
            class __declspec(align(16)) DisplayInfo
            {
            public:
                enum Flags
                {
                    V_x = 0x01,
                    V_y = 0x02,
                    V_rotation = 0x04,
                    V_xscale = 0x08,
                    V_yscale = 0x10,
                    V_alpha = 0x20,
                    V_visible = 0x40
                };

                void SetAlpha(double aAlpha) { Alpha = aAlpha; SetFlags(V_alpha); }
                void SetVisible(bool abVisible) { SetFlags(V_visible); Visible = abVisible; }
                double GetAlpha() const { return Alpha; }
                bool GetVisible() const { return Visible; }
                void SetFlags(unsigned short ausFlags) { VarsSet |= ausFlags; }

                double X;                    // 0x00
                double Y;                    // 0x08
                double Rotation;             // 0x10
                double XScale;               // 0x18
                double YScale;               // 0x20
                double Alpha;                // 0x28
                char cData30[0xd4 - 0x30];
                unsigned short VarsSet;      // 0xd4
                bool Visible;                // 0xd6
            };
        };
    }
}

class BSGFxDisplayObject;

// src: PC_PDB_2019 (BSGFxDisplayObjectScopedUpdate, 464 bytes: the object, its display info as read and the update to write back)
class BSGFxDisplayObjectScopedUpdate
{
public:
    void SetAlpha(float alpha);

    BSGFxDisplayObject& RefDisplayObject;                            // 0x00
    Scaleform::GFx::Value::DisplayInfo BeginningDisplayInfo;          // 0x10
    Scaleform::GFx::Value::DisplayInfo DisplayInfoUpdate;             // 0xf0
};

// Sets the object's alpha (0 to 100), hiding it at 0; snaps to 0 and 100 and skips changes too small to see.
// src: PC_PDB_2019 0x14210def0
void BSGFxDisplayObjectScopedUpdate::SetAlpha(float alpha)
{
    const bool bVisible = fabsf(alpha) > 0.0001f;
    if (bVisible != BeginningDisplayInfo.GetVisible())
    {
        DisplayInfoUpdate.SetVisible(bVisible);
    }
    const float fCurrentAlpha = static_cast<float>(BeginningDisplayInfo.GetAlpha());
    if (fabsf(alpha) <= 0.0001f && fCurrentAlpha != 0.0f)
    {
        DisplayInfoUpdate.SetAlpha(0.0);
    }
    else if (fabsf(alpha - 100.0f) <= 0.0001f && fCurrentAlpha != 100.0f)
    {
        DisplayInfoUpdate.SetAlpha(100.0);
    }
    else if (fabsf(fCurrentAlpha - alpha) > 0.0001f)
    {
        DisplayInfoUpdate.SetAlpha(alpha);
    }
}
}   // namespace f4m_14210def0

// @f4 0x14210e010
// BSGFxDisplayObjectScopedUpdate::SetYRotation   bsgfxdisplayobject.cpp:384
namespace f4m_14210e020 {
// Tolerance used when deciding whether the incoming value changed.
extern "C" const float DAT_142c4caf0;

// Object whose cached scalar value is compared against the incoming one.
struct Target {
    uint8_t pad0[0x50];
    double value;              // +0x50
    uint8_t pad1[0x130 - 0x58];
    double stored;             // +0x130
    uint8_t pad2[0x1C4 - 0x138];
    uint16_t flags;            // +0x1C4
};

void BSGFxDisplayObjectScopedUpdate_SetYRotation(Target* self, float arg)
{
    float ref = (float)self->value;
    float diff = fabsf(arg - ref);
    if (diff > DAT_142c4caf0) {
        self->flags |= 0x200;
        self->stored = (double)arg;
    }
}
}   // namespace f4m_14210e020

// @f4 0x14210e060
// BSGFxDisplayObjectScopedUpdate::SetZScale   bsgfxdisplayobject.cpp:398
namespace f4m_14210e070 {
extern "C" float DAT_142c4caf0;

struct SampledValue
{
    char reserved00[0x58];
    double currentValue;
    char reserved60[0x138 - 0x60];
    double storedValue;
    char reserved140[0x1c4 - 0x140];
    unsigned short changeFlags;
};

void BSGFxDisplayObjectScopedUpdate_SetZScale(SampledValue* self, float value)
{
    if (fabsf(value - (float)self->currentValue) > DAT_142c4caf0)
    {
        self->changeFlags |= 0x0400u;
        self->storedValue = (double)value;
    }
}
}   // namespace f4m_14210e070

// @f4 0x14210e0b0
// BSGFxDisplayObjectScopedUpdate::SetFOV   bsgfxdisplayobject.cpp:412
namespace f4m_14210e0c0 {
extern "C" float DAT_142c4caf0;

struct SampledValue
{
    char reserved00[0x60];
    double currentValue;
    char reserved68[0x140 - 0x68];
    double storedValue;
    char reserved148[0x1c4 - 0x148];
    unsigned short changeFlags;
};

void BSGFxDisplayObjectScopedUpdate_SetFOV(SampledValue* self, float value)
{
    if (fabsf(value - (float)self->currentValue) > DAT_142c4caf0)
    {
        self->changeFlags |= 0x0800u;
        self->storedValue = (double)value;
    }
}
}   // namespace f4m_14210e0c0

// @f4 0x14210e100
// BSGFxDisplayObjectScopedUpdate::ScaleToWidth   bsgfxdisplayobject.cpp:421
namespace f4m_14210e110 {
class BSGFxDisplayObjectScopedUpdate;
class BSGFxDisplayObjectScopedUpdate {
public:
    void ScaleToWidth(float aWidth);
};

// src: PC_PDB_2019 0x14210e110
void BSGFxDisplayObjectScopedUpdate::ScaleToWidth(float aWidth)
{
    uint8_t *self = (uint8_t *)this;
    float v1;

    v1 = (aWidth / *(float *)(*(int64_t *)self + 0x48)) * 100.0f;
    if (fabs(v1 - (float)*(double *)(self + 0x28)) > 0.0001f) {
        *(uint16_t *)(self + 0x1c4) = *(uint16_t *)(self + 0x1c4) | 8;
        *(double *)(self + 0x108) = (double)v1;
    }
    if (fabs(v1 - (float)*(double *)(self + 0x30)) > 0.0001f) {
        *(uint16_t *)(self + 0x1c4) = *(uint16_t *)(self + 0x1c4) | 0x10;
        *(double *)(self + 0x110) = (double)v1;
    }
    return;
}
}   // namespace f4m_14210e110

// @f4 0x14210e190
// BSGFxDisplayObjectScopedUpdate::ScaleToHeight   bsgfxdisplayobject.cpp:429
namespace f4m_14210e1a0 {
class BSGFxDisplayObjectScopedUpdate;
class BSGFxDisplayObjectScopedUpdate {
public:
    void ScaleToHeight(float aHeight);
};

// src: PC_PDB_2019 0x14210e1a0
void BSGFxDisplayObjectScopedUpdate::ScaleToHeight(float aHeight)
{
    uint8_t *self = (uint8_t *)this;
    float v1;

    v1 = (aHeight / *(float *)(*(int64_t *)self + 0x4c)) * 100.0f;
    if (fabs(v1 - (float)*(double *)(self + 0x28)) > 0.0001f) {
        *(uint16_t *)(self + 0x1c4) = *(uint16_t *)(self + 0x1c4) | 8;
        *(double *)(self + 0x108) = (double)v1;
    }
    if (fabs(v1 - (float)*(double *)(self + 0x30)) > 0.0001f) {
        *(uint16_t *)(self + 0x1c4) = *(uint16_t *)(self + 0x1c4) | 0x10;
        *(double *)(self + 0x110) = (double)v1;
    }
    return;
}
}   // namespace f4m_14210e1a0

// @f4 0x14210e220
// BSGFxDisplayObjectScopedUpdate::AlignVertical   bsgfxdisplayobject.cpp:437
namespace f4m_14210e230 {
template <typename T>
class NiRect {
public:
    T m_left;
    T m_right;
    T m_top;
    T m_bottom;
};

namespace Scaleform {
namespace GFx {
class Value {
public:
    class DisplayInfo {
    public:
        double X;
        double Y;
        uint8_t pad10[0xC4];
        uint16_t VarsSet;
        uint8_t padD6[0x0A];
    };
};
}
}

class BSGFxDisplayObjectScopedUpdate;

class BSGFxDisplayObject {
    friend class BSGFxDisplayObjectScopedUpdate;
protected:
    NiRect<float> GetBounds(const char* apRelativeTo) const;
};

class BSGFxDisplayObjectScopedUpdate {
public:
    enum VERTICAL_ALIGNMENT {
        kAlignTop = 0,
        kAlignCenter = 1,
        kAlignBottom = 2
    };

    BSGFxDisplayObject& RefDisplayObject;
    uint8_t pad08[8];
    Scaleform::GFx::Value::DisplayInfo BeginningDisplayInfo;
    Scaleform::GFx::Value::DisplayInfo DisplayInfoUpdate;

    void AlignVertical(VERTICAL_ALIGNMENT eAlignment, float aY);
};

// src: PC_PDB_2019 0x14210e230
void BSGFxDisplayObjectScopedUpdate::AlignVertical(VERTICAL_ALIGNMENT eAlignment, float aY) {
    NiRect<float> currentBounds = RefDisplayObject.GetBounds("parent");
    float deltaY = 0.0f;
    switch (eAlignment) {
    case kAlignTop:
        deltaY = aY - currentBounds.m_bottom;
        break;
    case kAlignCenter:
        deltaY = aY - (currentBounds.m_top + currentBounds.m_bottom) * 0.5f;
        break;
    case kAlignBottom:
        deltaY = aY - currentBounds.m_top;
        break;
    }

    float oldY = static_cast<float>(BeginningDisplayInfo.Y);
    float newY = oldY + deltaY;
    if (fabsf(newY - oldY) > 0.0001f) {
        DisplayInfoUpdate.VarsSet |= 2;
        DisplayInfoUpdate.Y = static_cast<double>(newY);
    }
}
}   // namespace f4m_14210e230

// @f4 0x14210e3a0
// BSGFxDisplayObjectScopedUpdate::ModifyAlpha   bsgfxdisplayobject.cpp:477
namespace f4m_14210e3b0 {
// Adds a delta to the stored progress (kept as a double), clamps the result to [0, max], applies it and returns it.

extern const float DAT_142c4b7a8;  // the maximum

struct ProgressValue
{
	void BSGFxDisplayObjectScopedUpdate_SetAlpha(float a_value);  // apply
	float BSGFxDisplayObjectScopedUpdate_ModifyAlpha(float a_delta);

	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
	double value;    // 38
};

float ProgressValue::BSGFxDisplayObjectScopedUpdate_ModifyAlpha(float a_delta)
{
	float result = (float)value + a_delta;
	float clamped;
	if (result > DAT_142c4b7a8)
		clamped = DAT_142c4b7a8;
	else if (result < 0.0f)
		clamped = 0.0f;
	else
		clamped = result;
	BSGFxDisplayObjectScopedUpdate_SetAlpha(clamped);
	return clamped;
}
}   // namespace f4m_14210e3b0
