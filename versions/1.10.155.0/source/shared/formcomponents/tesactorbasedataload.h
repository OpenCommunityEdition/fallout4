#pragma once

struct ACTOR_BASE_DATA;

namespace `anonymous-namespace' {

struct OLD_ACTOR_BASE_DATA {
    void Copy(ACTOR_BASE_DATA &) const;
    int iActorBaseFlags;  // 0x0
    short sActionPointsOffset;  // 0x4
    short sXPValueOffset;  // 0x6
    unsigned short sLevel;  // 0x8
    unsigned short usCalcLevelMin;  // 0xa
    unsigned short usCalcLevelMax;  // 0xc
    unsigned short usSpeedMult;  // 0xe
    unsigned short usBaseDisposition;  // 0x10
    unsigned short sTemplateUseFlags;  // 0x12
    short sHealthOffset;  // 0x14
    short sBleedoutOverride;  // 0x16
};

}  // namespace `anonymous-namespace'
