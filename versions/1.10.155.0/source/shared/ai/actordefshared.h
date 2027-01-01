#pragma once
#include "shared/sharedenums.h"

class ActorStance;

enum ACTOR_MOVEMENT_TYPE {
    AMT_WALK,
    AMT_RUN,
    AMT_SNEAK,
    AMT_BLEEDOUT,
    AMT_SWIM,
    AMT_COUNT,
};

struct ACTOR_MOVEMENT_TYPE_DATA {
    unsigned int uiUniqueID;  // 0x0
    const char * pDisplayName;  // 0x8
};

enum ACTOR_STANCE {
    STANCE_NORMAL,
    STANCE_SNEAKING,
    STANCE_COVER_VERY_LOW,
    STANCE_COVER_LOW,
    STANCE_COVER_MID,
    STANCE_COVER_HIGH,
    STANCE_COUNT,
};

class ActorStance {
public:
    ActorStance(const ActorStance & arStance, ACTOR_STANCE_MODIFIER aeStanceModifier);
    ActorStance(const ActorStance & arStance, ACTOR_STANCE aeStanceModifier);
    ActorStance(unsigned int auiStanceKey);
    ActorStance(ACTOR_STANCE aeStance, ACTOR_STANCE_MODIFIER aeStanceModifier, bool abMirrored);
    unsigned int QStanceKey() const;
    ACTOR_STANCE QStance() const { return static_cast<ACTOR_STANCE>(ucStance); }
    ACTOR_STANCE_MODIFIER QStanceModifier() const { return static_cast<ACTOR_STANCE_MODIFIER>(ucStanceModifier); }
    bool QMirrored() const { return bMirrored; }
protected:
    unsigned char ucStance;  // 0x0
    unsigned char ucStanceModifier;  // 0x1
    bool bMirrored;  // 0x2
};
