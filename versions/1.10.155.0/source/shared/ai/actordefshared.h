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
    ACTOR_STANCE QStance() const;
    ACTOR_STANCE_MODIFIER QStanceModifier() const;
    bool QMirrored() const;
protected:
    unsigned char ucStance;  // 0x0
    unsigned char ucStanceModifier;  // 0x1
    bool bMirrored;  // 0x2
};
