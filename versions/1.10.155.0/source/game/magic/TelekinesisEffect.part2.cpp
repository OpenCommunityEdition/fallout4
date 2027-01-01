#include "f4_common.h"
#include <cstdint>

// @f4 0x140c89a70
// TelekinesisEffect::AdjustMoveVelocity   telekinesiseffect.cpp:438
namespace f4m_140c89a80 {
extern float DAT_14372d9d0;
extern float DAT_14372d9e8;
extern float DAT_14372d868;
extern float DAT_14372d880;
extern float DAT_14372d898;

struct State_140c89a80
{
    char pad00[0x98];
    float value;        // 0x98
    float level;        // 0x9c
    char padA0[4];
    uint32_t state;     // 0xa4
    bool active;        // 0xa8

    void TelekinesisEffect_AdjustMoveVelocity(float dt);
};

void State_140c89a80::TelekinesisEffect_AdjustMoveVelocity(float dt)
{
    switch (state) {
    case 0:
        if (value < DAT_14372d868)
            value = DAT_14372d868;
        value = DAT_14372d880 * dt + value;
        if (value > DAT_14372d898)
            value = DAT_14372d898;
        break;
    case 1: {
        value = 0.0f;
        if (level < DAT_14372d9d0) {
            level = DAT_14372d9e8 * dt + level;
            if (!active)
                active = level > 0.0f;
        }
        break;
    }
    }
}
}   // namespace f4m_140c89a80

// @f4 0x140c89b20
// TelekinesisEffect::CheckCastFunction   telekinesiseffect.cpp:117
namespace f4m_140c89b30 {
extern "C" void* TESObjectREFR_pPlayerRefr;
extern "C" void* pPlayer;
extern "C" int uiTelekinesisNoRecastReason;
extern "C" int TelekinesisEffect_GetNoRecastString();
extern "C" int MagicSystem_RegisterNoCastReason(void* fn);

struct Cls_140c89b30 {
    uint8_t unk00[0x40];
    float unk40;
};

extern "C" bool TelekinesisEffect_CheckCastFunction(Cls_140c89b30* self, uint32_t a2, uint32_t a3, int* out)
{
    if (self == nullptr) {
        return false;
    }
    if (self->unk40 != 0.0f) {
        return true;
    }
    void** vtbl = *reinterpret_cast<void***>(self);
    void* rax = reinterpret_cast<void*(*)(Cls_140c89b30*)>(vtbl[0xd])(self);
    if (rax == nullptr) {
        return false;
    }
    if (rax == TESObjectREFR_pPlayerRefr) {
        void* p = pPlayer;
        if (*reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(p) + 0xb48) == 0) {
            return true;
        }
    }
    int eax = uiTelekinesisNoRecastReason;
    if (eax == -1) {
        eax = MagicSystem_RegisterNoCastReason(reinterpret_cast<void*>(&TelekinesisEffect_GetNoRecastString));
        uiTelekinesisNoRecastReason = eax;
    }
    *out = eax;
    return false;
}
}   // namespace f4m_140c89b30

// @f4 0x140c8a220
// MagicCaster::GetIsReRelease   magiccaster.h:178
namespace f4m_140c8a230 {
struct Object_140c8a230
{
    bool MagicCaster_GetIsReRelease() const;

    uint8_t unk00[0x40];
    float   value; // 0x40
};

// Whether the value is non-zero.
bool Object_140c8a230::MagicCaster_GetIsReRelease() const
{
    return value != 0.0f;
}
}   // namespace f4m_140c8a230
