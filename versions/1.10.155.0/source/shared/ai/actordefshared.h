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

inline bool IsCoverStance(ACTOR_STANCE aeStance) { return aeStance >= STANCE_COVER_VERY_LOW && aeStance <= STANCE_COVER_HIGH; }
inline bool IsLowCoverStance(ACTOR_STANCE aeStance) { return aeStance >= STANCE_COVER_VERY_LOW && aeStance <= STANCE_COVER_LOW; }
unsigned int GetStanceKey(ACTOR_STANCE aeStance, ACTOR_STANCE_MODIFIER aeModifier);

class ActorStance {
public:
    ActorStance(const ActorStance &arStance, ACTOR_STANCE_MODIFIER aeStanceModifier)
        : ucStance(arStance.ucStance), ucStanceModifier(aeStanceModifier), bMirrored(arStance.bMirrored) {}
    ActorStance(const ActorStance &arStance, ACTOR_STANCE aeStanceModifier)
        : ucStance(aeStanceModifier), ucStanceModifier(arStance.ucStanceModifier), bMirrored(arStance.bMirrored) {}
    ActorStance(unsigned int auiStanceKey) : ucStance(auiStanceKey), ucStanceModifier(auiStanceKey >> 8), bMirrored(false) {}
    ActorStance(ACTOR_STANCE aeStance, ACTOR_STANCE_MODIFIER aeStanceModifier, bool abMirrored)
        : ucStance(aeStance), ucStanceModifier(aeStanceModifier), bMirrored(abMirrored) {}
    unsigned int QStanceKey() const {
        return GetStanceKey(static_cast<ACTOR_STANCE>(ucStance), static_cast<ACTOR_STANCE_MODIFIER>(ucStanceModifier));
    }
    ACTOR_STANCE QStance() const { return static_cast<ACTOR_STANCE>(ucStance); }
    ACTOR_STANCE_MODIFIER QStanceModifier() const { return static_cast<ACTOR_STANCE_MODIFIER>(ucStanceModifier); }
    bool QMirrored() const { return bMirrored; }
protected:
    unsigned char ucStance;  // 0x0
    unsigned char ucStanceModifier;  // 0x1
    bool bMirrored;  // 0x2
};
