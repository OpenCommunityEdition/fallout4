#pragma once
#include "shared/tesforms/objects/tesobjectweapdef.h"

class TESObjectWEAP;
template <class T> class BGSObjectInstanceT;

class ActionPoints {
public:
    enum Action {
        ACTION_ATTACK_UNARMED,
        ACTION_ATTACK_ONE_HAND_MELEE,
        ACTION_ATTACK_TWO_HAND_MELEE,
        ACTION_ATTACK_MAGIC,
        ACTION_ATTACK_RANGED,
        ACTION_RELOAD,
        ACTION_SWITCH_WEAPON,
        ACTION_TOGGLE_WEAPON_DRAWN,
        ACTION_HEAL,
        ACTION_PLAYER_VATS_DEATH,
        ACTION_PLAYER_DIALOGUE,
        ACTION_SIGHTED_ENTER,
        ACTION_COUNT,
    };
    static ActionPoints::Action GetAttackAction(WEAPON_TYPE aeWeaponType);
    static float GetBaseActionPoints(ActionPoints::Action aeAction);
    static float GetActionPoints(ActionPoints::Action aeAction, bool abVATS, bool abSpecialAttack);
    static float GetWeaponAttackActionPoints(BGSObjectInstanceT<TESObjectWEAP> aWeapon, bool abVATS, bool abSpecialAttack);
    static float AdjustActionPoints(ActionPoints::Action aeAction, float afBaseActionPoints, bool abVATS, bool abSpecialAttack);
    static float GetActionPointsRestoreRate();
    static bool IsAttackAction(ActionPoints::Action aeAction);
    static bool IsMeleeAttackAction(ActionPoints::Action aeAction);
#ifdef BETAVERSION
public:
    static const char *GetActionPointsString(ActionPoints::Action aeAction);
#endif
};
