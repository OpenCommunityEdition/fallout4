#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>
#include <math.h>
#include "BSTArray.h"

// @f4 0x142833a70
// ImageSpaceEffectVatsTarget::~ImageSpaceEffectVatsTarget   imagespaceeffectvatstarget.cpp:38
namespace f4m_142833a80 {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long refCount; // 0x08
};

struct Owned_142833a80
{
    virtual ~Owned_142833a80();
};

// src: Gamebryo (NiTArray)
struct ObjectArray_142833a80
{
    void SetAt(uint16_t index, Owned_142833a80* element)
    {
        if (index >= highWater)
        {
            highWater = index + 1;
            if (element)
            {
                ++count;
            }
        }
        else if (element)
        {
            if (!items[index])
            {
                ++count;
            }
        }
        else if (items[index])
        {
            --count;
        }
        items[index] = element;
    }

    void*             vtable;    // 0x00
    Owned_142833a80** items;     // 0x08
    uint16_t          capacity;  // 0x10
    uint16_t          highWater; // 0x12
    uint16_t          count;     // 0x14
    uint16_t          growBy;    // 0x16
};

// src: RTTI
struct ImageSpaceEffectVatsTarget
{
    // Only installs the vtable: the base class is constructed and destroyed by address.
    ImageSpaceEffectVatsTarget() {}
    virtual void unk00();

    void ImageSpaceEffect_dtor(); // base class destructor
    void ImageSpaceEffectVatsTarget_dtor();

    uint8_t               unk08[0x20];
    ObjectArray_142833a80 effects;  // 0x28
    uint8_t               unk40[0x70];
    NiRefObject*          texture0; // 0xB0
    NiRefObject*          texture1; // 0xB8
};

inline void Release_142833a80(NiRefObject* object)
{
    if (object)
    {
        long count = _InterlockedDecrement(&object->refCount);
        if (count == 0)
        {
            object->DeleteThis();
        }
    }
}

// Destructor, written out by hand: deletes the first effect, releases the two textures, then destroys
// the base class.
void ImageSpaceEffectVatsTarget::ImageSpaceEffectVatsTarget_dtor()
{
    this->ImageSpaceEffectVatsTarget::ImageSpaceEffectVatsTarget();
    if (effects.items[0])
    {
        delete effects.items[0];
        effects.SetAt(0, NULL);
    }
    Release_142833a80(texture1);
    Release_142833a80(texture0);
    ImageSpaceEffect_dtor();
}
}   // namespace f4m_142833a80

// @f4 0x1428340e0
// ImageSpaceEffectVatsTarget::SetOverrideColor   imagespaceeffectvatstarget.cpp:137
namespace f4m_1428340f0 {
extern "C" float powf_f(float x, float y);
extern "C" float ImageSpaceEffectVatsTarget_OverrideColor_Linearized;
extern "C" float DAT_1467230dc;
extern "C" float DAT_1467230e0;
extern "C" uint8_t ImageSpaceEffectVatsTarget_UseOverrideColor;

extern "C" void ImageSpaceEffectVatsTarget_SetOverrideColor(float a, float b, float c)
{
    float p0 = powf_f(a, 2.2f);
    float p1 = powf_f(b, 2.2f);
    float p2 = powf_f(c, 2.2f);
    ImageSpaceEffectVatsTarget_OverrideColor_Linearized = p0;
    DAT_1467230dc = p1;
    ImageSpaceEffectVatsTarget_UseOverrideColor = 1;
    DAT_1467230e0 = p2;
}
}   // namespace f4m_1428340f0
