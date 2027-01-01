#include "f4_common.h"
#include <new>
#include <cmath>

// @f4 0x140a38a10
// HUDMarkerData::GetMinorFrame   hudmarkerdata.cpp:288
namespace f4m_140a38a20 {
class BSFixedStringCS {
public:
    BSFixedStringCS(const char*) throw();

private:
    void* entry;
};

class PowerArmorGeometry {
public:
    bool GetPowerArmorShouldBeVisible() const;
};

namespace nsHUDMarkerData {
const BSFixedStringCS& QCSTargeted();
const BSFixedStringCS& QCSDiscovered();
const BSFixedStringCS& QCSUndiscovered();
const BSFixedStringCS& QCSAbovePlayer();
const BSFixedStringCS& QCSBelowPlayer();
const BSFixedStringCS& QCSLevelWithPlayer();
}

extern unsigned DAT_1458d0688;
extern BSFixedStringCS DAT_1458d0680;
extern const char DAT_142c4bb83[];
extern const float DAT_142c4b7a8;
extern PowerArmorGeometry* DAT_145a601b0;
extern void QEmptyString_2_destroy_empty();
extern "C" int atexit(void (*)());

class HUDMarkerData {
public:
    const BSFixedStringCS& GetMinorFrame() const;

private:
    uint32_t hMarkerTarget;
    float tMarkerLocation[3];
    float MovieCoords[2];
    float fHeading;
    float fDistanceToPlayerSqr;
    float fMarkerDisplayDistance;
    int eMarkerIconType;
    int eRelativeMarkerHeight;
    int eMapMarkerSubCategories;
};

// src: PC_PDB_2019 0x140a38a20
const BSFixedStringCS& HUDMarkerData::GetMinorFrame() const
{
    using namespace nsHUDMarkerData;
    const int icon = eMarkerIconType;
    switch (icon) {
    default:
    empty:
        if ((DAT_1458d0688 & 1) == 0) {
            DAT_1458d0688 |= 1;
            new (&DAT_1458d0680) BSFixedStringCS(DAT_142c4bb83);
            atexit(QEmptyString_2_destroy_empty);
        }
        return DAT_1458d0680;
    case 5:
        switch (eMapMarkerSubCategories) {
        case 1: return QCSUndiscovered();
        case 2: return QCSDiscovered();
        case 3: return QCSTargeted();
        default: goto empty;
        }
    case 1: case 2: case 3: case 4:
    case 6: case 7: case 8: case 9: case 10:
        if (static_cast<unsigned>(icon - 1) <= 1 && DAT_142c4b7a8 <= fMarkerDisplayDistance)
            return QCSLevelWithPlayer();
        if (DAT_145a601b0->GetPowerArmorShouldBeVisible())
            return QCSLevelWithPlayer();
        switch (eRelativeMarkerHeight) {
        case 1: return QCSBelowPlayer();
        case 2: return QCSLevelWithPlayer();
        case 3: return QCSAbovePlayer();
        default: goto empty;
        }
    }
}
}   // namespace f4m_140a38a20

// @f4 0x140a39050
// HUDMarkerData::CalculateLocationMarkerScale   hudmarkerdata.cpp:511
namespace f4m_140a39060 {
// addr: 0x140a39060
// src: Fallout 4 PC_PDB_2019 0x140a39060 HUDMarkerData::CalculateLocationMarkerScale

extern float HUDMarkerData_fMarkerRevealDistSqr;
extern float DAT_143730448;
extern float DAT_143730430;
extern float DAT_1437637e8;
extern float DAT_142c4b198;

struct HUDMarkerData_140a39060 {
    uint32_t hRef;
    float tMarkerLocation[3];
    float MovieCoords[2];
    float fHeading;
    float fDistanceToPlayerSqr;
    float fMarkerDisplayDistance;
    int eMarkerIconType;
    int eRelativeMarker;
    char pad[12];
};

float HUDMarkerData_CalculateLocationMarkerScale(const HUDMarkerData_140a39060* self)
{
    float maxDist = HUDMarkerData_fMarkerRevealDistSqr;
    float scale;
    if (maxDist != 0.0f) {
        float dist = self->fDistanceToPlayerSqr;
        if (dist >= maxDist)
            dist = maxDist;
        float t = (dist - maxDist) / (0.0f - maxDist);
        scale = (DAT_143730448 - DAT_143730430) * t + DAT_143730430;
    } else {
        scale = DAT_143730448;
    }
    return DAT_142c4b198 * DAT_1437637e8 * scale;
}
}   // namespace f4m_140a39060

// @f4 0x140a390c0
// HUDMarkerData::CalculateLocationMarkerAlpha   hudmarkerdata.cpp:520
namespace f4m_140a390d0 {
extern float DAT_1437303a0;
extern float HUDMarkerData_fMarkerRevealDistSqr;
extern float HUDMarkerData_fMarkerFullAlphaDistanceSqr;

// src: PDB 1.10.155 HUDMarkerData::CalculateLocationMarkerAlpha
struct HUDMarkerData
{
    int hMarkerTarget;
    float tMarkerLocation[3];
    float MovieCoords[2];
    float fHeading;
    float fDistanceToPlayerSqr;

    float HUDMarkerData_CalculateLocationMarkerAlpha();
};

float HUDMarkerData::HUDMarkerData_CalculateLocationMarkerAlpha()
{
    float reveal = HUDMarkerData_fMarkerRevealDistSqr;
    float full = HUDMarkerData_fMarkerFullAlphaDistanceSqr;
    if (reveal != full)
    {
        float distance = fDistanceToPlayerSqr;
        if (distance >= reveal)
            distance = reveal;

        float alpha = (distance - reveal) / (full - reveal) * (100.0f - DAT_1437303a0) + DAT_1437303a0;
        if (alpha > 100.0f)
            return 100.0f;
        if (alpha < 0.0f)
            return 0.0f;
        return alpha;
    }
    return 100.0f;
}
}   // namespace f4m_140a390d0

// @f4 0x140a392b0
// HUDMarkerData::CalculateFloatingQuestMarkerAlpha   hudmarkerdata.cpp:497
namespace f4m_140a392c0 {
extern const float DAT_142c4b7a8;
extern float DAT_14372fb30;
extern float DAT_14372fb48;

class HUDMarkerData {
public:
    float CalculateFloatingQuestMarkerAlpha() const;

private:
    enum MarkerIconTypes {
        kQuestMarker = 1,
        kDoorQuestMarker = 2,
    };

    unsigned int hMarkerTarget;
    float tMarkerLocation[3];
    float movieCoords[2];
    float fHeading;
    float fDistanceToPlayerSqr;
    float fMarkerDisplayDistance;
    MarkerIconTypes eMarkerIconType;
};

// src: PC_PDB_2019 0x140a392c0
float HUDMarkerData::CalculateFloatingQuestMarkerAlpha() const {
    const float fullAlpha = DAT_142c4b7a8;
    if (eMarkerIconType == kQuestMarker || eMarkerIconType == kDoorQuestMarker) {
        const float alpha = (std::sqrt(fDistanceToPlayerSqr) - DAT_14372fb48) /
                            (DAT_14372fb30 - DAT_14372fb48) * fullAlpha;
        if (!(alpha > fullAlpha)) {
            if (alpha < 0.0f) {
                return 0.0f;
            }
            return alpha;
        }
    }
    return fullAlpha;
}
}   // namespace f4m_140a392c0
