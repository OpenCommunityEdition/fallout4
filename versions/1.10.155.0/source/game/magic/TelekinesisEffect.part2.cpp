#include "f4_common.h"
#include <cstdint>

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
