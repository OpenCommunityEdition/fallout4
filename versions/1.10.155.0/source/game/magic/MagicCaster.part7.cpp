#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include "Actor.h"
#include "TESObjectREFR.h"

// @f4 0x140c67c50
// MagicCaster::TestProjectilePlacement   magiccaster.cpp:1723
namespace f4m_140c67c60 {
class BGSProjectile;

class EffectSetting
{
public:
    char pad000[0xE0];
    BGSProjectile* projectileBase;  // E0
    char pad0E8[0xF4 - 0xE8];
    int32_t delivery;  // F4
};

class EffectItem
{
public:
    float magnitude;               // 00
    uint32_t area;                 // 04
    uint32_t duration;             // 08
    EffectSetting* effectSetting;  // 10
};

class bhkPickData
{
public:
    bool HasHit() const;

    char pad000[0xAC];
    uint32_t collisionFilterInfo;  // AC
    char pad0B0[0xDE - 0xB0];
    bool ignoreHit;  // DE
};

class MagicCaster
{
protected:
    static bool TestProjectilePlacement(const EffectItem& effect, const bhkPickData& pickData);
};

// src: PC_PDB_2019 0x140c67c60
bool MagicCaster::TestProjectilePlacement(const EffectItem& effect, const bhkPickData& pickData)
{
    const EffectSetting* setting = effect.effectSetting;
    if (setting->delivery == 4 && setting->projectileBase) {
        if (pickData.ignoreHit || !pickData.HasHit()) {
            return false;
        }
        int32_t layer = pickData.collisionFilterInfo & 0x7F;
        switch (layer) {
        case 17:
        case 13:
        case 1:
            return true;
        }
        return false;
    }
    return true;
}
}   // namespace f4m_140c67c60
