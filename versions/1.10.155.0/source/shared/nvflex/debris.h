#pragma once
#include "shared/sharedenums.h"

struct FlexExtAsset;

namespace NVFlex {

struct DebrisTemplate {
    DebrisTemplate();
    char * path;  // 0x0
    FlexExtAsset * asset;  // 0x8
    float scale;  // 0x10
    float frequency;  // 0x14
    float normalVelocity;  // 0x18
    float randomVelocity;  // 0x1c
    float lifetime;  // 0x20
};

struct ExplosionTemplate {
    ExplosionTemplate();
    float strengthMinScale;  // 0x0
    float strengthMaxScale;  // 0x4
    float biasScale;  // 0x8
    float radiusScale;  // 0xc
    char * weapon;  // 0x10
    int countMin;  // 0x18
    int countMax;  // 0x1c
    float lifetime;  // 0x20
};

struct CreatureTemplate {
    CreatureTemplate();
    float strengthMinScale;  // 0x0
    float strengthMaxScale;  // 0x4
    char * creature;  // 0x8
    int countMin;  // 0x10
    int countMax;  // 0x14
    NVFlex::DebrisType debrisType;  // 0x18
    unsigned int formId;  // 0x1c
};

}  // namespace NVFlex
