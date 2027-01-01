#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x1425035d0
// BSPathingGoal::SetFaceTarget   bspathinggoal.cpp:132
namespace f4m_1425035e0 {
float BSPathingGoal_SetFaceTarget(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    if (!(value1 == 0)) {
        if (!(value1 == 1)) {
            if (!((value1 + 0xfffffffeu) > 1)) {
                const uint32_t value221 = *reinterpret_cast<const uint32_t*>(arg2 + 0x4);
                *reinterpret_cast<uint32_t*>(arg1) = value221;
                const uint32_t value271 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
                *reinterpret_cast<uint32_t*>(arg1 + 0x4) = value271;
                const uint32_t value331 = *reinterpret_cast<const uint32_t*>(arg2 + 0xc);
                *reinterpret_cast<uint32_t*>(arg1 + 0x8) = value331;
                const uint32_t value391 = *reinterpret_cast<const uint32_t*>(arg2);
                const uint8_t value551 = *reinterpret_cast<const uint8_t*>(arg1 + 0x3b);
                *reinterpret_cast<uint8_t*>(arg1 + 0x3b) = (static_cast<uint8_t>((value391 == 2) ? 8 : 12) | (static_cast<uint8_t>(static_cast<uint32_t>(value551)) & 0xf3));
            }
        } else {
            *reinterpret_cast<uint8_t*>(arg1 + 0x3b) = (*reinterpret_cast<const uint8_t*>(arg1 + 0x3b) & 0xf7);
            *reinterpret_cast<uint8_t*>(arg1 + 0x3b) = (*reinterpret_cast<const uint8_t*>(arg1 + 0x3b) | 4);
            const uint32_t value781 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
            *reinterpret_cast<uint32_t*>(arg1) = value781;
        }
    } else {
        *reinterpret_cast<uint8_t*>(arg1 + 0x3b) = (*reinterpret_cast<const uint8_t*>(arg1 + 0x3b) & 0xf3);
    }
    const float value891 = *reinterpret_cast<const float*>(arg2 + 0x18);
    const float value941 = *reinterpret_cast<const float*>(arg2 + 0x14);
    if (!(value941 >= value891)) {
        *reinterpret_cast<float*>(arg1 + 0xc) = value941;
    } else {
        *reinterpret_cast<float*>(arg1 + 0xc) = value891;
    }
    return value891;
}
}   // namespace f4m_1425035e0

// @f4 0x1425038a0
// BSPathingGoal::ExtractFaceTarget   bspathinggoal.cpp:158
namespace f4m_1425038b0 {
// Fills a light description from a light's settings: the light kind (bits 2-3 of +0x3b) picks the output type
// (0, 1 with the first value as radius, or 2/3 with the position), and the intensity (+0xc) goes to both output
// slots. Real names unknown.

struct Vector3u1425038b0
{
    uint32_t x, y, z;
};

struct LightSource1425038b0
{
    Vector3u1425038b0 position;   // 00
    float intensity;              // 0c
    char unk10[0x3b - 0x10];
    uint8_t flags;                // 3b
};

struct LightDesc1425038b0
{
    uint32_t type;                // 00
    Vector3u1425038b0 position;   // 04
    uint32_t radius;              // 10
    float intensity0;             // 14
    float intensity1;             // 18
};

void FillLightDesc1425038b0(const LightSource1425038b0& light, LightDesc1425038b0& desc)
{
    switch (light.flags & 0xc) {
    case 0:
        desc.type = 0;
        break;
    case 4:
        desc.type = 1;
        desc.radius = light.position.x;
        break;
    case 8:
    case 0xc:
        desc.type = ((light.flags & 0xc) != 8) + 2;
        desc.position = light.position;
        break;
    }
    desc.intensity0 = desc.intensity1 = light.intensity;
}
}   // namespace f4m_1425038b0

// @f4 0x142503960
// BSPathingGoal::Write   bspathinggoal.cpp:23
namespace f4m_142503970 {
uint64_t BSPathingLocation_Write(uint64_t);
class DispatchInterface142503970_24 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface142503970_32 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface142503970_3f {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface142503970_4d {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface142503970_5b {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface142503970_69 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface142503970_81 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};

uint64_t BSPathingGoal_Write(uint64_t arg1, uint64_t arg2)
{
    BSPathingLocation_Write((arg1 + 16));
    const float value3 = *reinterpret_cast<const float*>(arg1 + 0x44);
    reinterpret_cast<DispatchInterface142503970_24*>(arg2)->Invoke(value3);
    const float value6 = *reinterpret_cast<const float*>(arg1 + 0x40);
    reinterpret_cast<DispatchInterface142503970_32*>(arg2)->Invoke(value6);
    const float value9 = *reinterpret_cast<const float*>(arg1);
    reinterpret_cast<DispatchInterface142503970_3f*>(arg2)->Invoke(value9);
    const float value12 = *reinterpret_cast<const float*>(arg1 + 0x4);
    reinterpret_cast<DispatchInterface142503970_4d*>(arg2)->Invoke(value12);
    const float value15 = *reinterpret_cast<const float*>(arg1 + 0x8);
    reinterpret_cast<DispatchInterface142503970_5b*>(arg2)->Invoke(value15);
    const float value18 = *reinterpret_cast<const float*>(arg1 + 0xc);
    reinterpret_cast<DispatchInterface142503970_69*>(arg2)->Invoke(value18);
    const float value21 = *reinterpret_cast<const float*>(arg1 + 0x48);
    return reinterpret_cast<DispatchInterface142503970_81*>(arg2)->Invoke(value21);
}
}   // namespace f4m_142503970

// @f4 0x1425039f0
// BSPathingGoal::Read   bspathinggoal.cpp:36
namespace f4m_142503a00 {
class Stream_142503a00 {
public:
    virtual void Unk00();
    virtual void Serialize(void* value);
};

struct Obj_142503a00 {
    float f00;
    float f04;
    float f08;
    float f0c;
    char sub[0x30];
    float f40;
    float f44;
    float f48;
};

void BSPathingLocation_Read(void* sub);

void BSPathingGoal_Read(Obj_142503a00* self, Stream_142503a00* s) {
    BSPathingLocation_Read(self->sub);
    s->Serialize(&self->f44);
    s->Serialize(&self->f40);
    s->Serialize(&self->f00);
    s->Serialize(&self->f04);
    s->Serialize(&self->f08);
    s->Serialize(&self->f0c);
    s->Serialize(&self->f48);
}
}   // namespace f4m_142503a00
