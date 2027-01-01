#pragma once
#include "bscore/bsscraparray.h"
#include "game/ai/tesactiondata.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/animation/animationsystemutils.h"
#include "shared/misc/bgsactiondata.h"

class Actor;
class BGSAction;
class BSFixedString;
class NiPoint3;
class TESObjectREFR;
namespace AnimationSystemUtils { struct UtilsClipData; }

class CombatAnimation {
public:
    enum ANIM {
        MELEE_ATTACK,
        BASH_ATTACK,
        SPECIAL_ATTACK_LEFT,
        SPECIAL_ATTACK_RIGHT,
        STOP_ATTACK,
        INTERRUPT_ATTACK,
        START_BLOCK,
        STOP_BLOCK,
        PARRY,
        DRAW_BOW,
        RELEASE_BOW,
        LOWER_BOW,
        SNEAK,
        ACTIVATE,
        FIRE,
        START_FIRING,
        STOP_FIRING,
        START_CHARGING,
        FIRE_CHARGE,
        FIRE_RELEASE,
        THROW,
        ENTER_IRONSIGHTS,
        EXIT_IRONSIGHTS,
        COVER_SPRINT_START,
        COVER_SPRINT_STOP,
        INTIMIDATE,
        RELOAD,
        FLIP_THROW,
        MANTLE,
        SHUFFLE,
        EVADE,
        DODGE,
        AOE_ATTACK,
        PANIC,
        COWER,
        REMOVE_TURRET,
        TUNNEL,
        GUN_RELAX,
        GUN_READY,
        HIDE,
        STOP_IDLE,
        ANIM_COUNT,
    };
    enum STATE {
        UNLOADED,
        LOADED,
        FAILED,
    };
    CombatAnimation(Actor * apActor, TESObjectREFR * apTarget, BGSAction * aeAnim, ActionInput::Data aActionData);
    CombatAnimation(Actor * apActor, TESObjectREFR * apTarget, CombatAnimation::ANIM aeAnim, ActionInput::Data aActionData);
    CombatAnimation(Actor * apActor, BGSAction * aeAnim, ActionInput::Data aActionData);
    CombatAnimation(Actor * apActor, CombatAnimation::ANIM aeAnim, ActionInput::Data aActionData);
    Actor & QActor() const;
    TESObjectREFR * QTarget() const;
    bool Check();
    static bool Execute(Actor * apActor, TESObjectREFR * apTarget, CombatAnimation::ANIM aeAnim, ActionInput::Data aActionData);
    static bool Execute(Actor * apActor, CombatAnimation::ANIM aeAnim, ActionInput::Data aActionData);
    bool Execute();
    bool ExecuteTween(float arLocation);
    bool ExecuteTween(const NiPoint3 & arLocation);
    static bool CanExecute(Actor * apActor, CombatAnimation::ANIM aeAnim);
    bool CanExecute() const;
    bool GetEventData(const BSFixedString & arEvent, float & arfTime, NiPoint3 & arTranslation);
    bool GetEventData(const BSFixedString & arEvent, float & arfTime);
    bool GetTranslation(NiPoint3 & arTranslation);
    bool GetTranslationForDistance(float afDistance, float & arfTime, NiPoint3 & arTranslation);
    bool GetLocationForDistance(float afDistance, float & arfTime, NiPoint3 & arLocation);
    float GetEventTime(const BSFixedString & arEvent);
    float GetLength();
    float GetDistance();
    float GetDirection();
    const TESActionData & QActionData() const;

    void SetEvent(const BSFixedString &arEvent) {
        ActionData.SetAnimEvent(arEvent);
        ClipData.Clear();
        eState = static_cast<STATE>(0);
    }

    bool FindAnimation(float afMinDistance, float afMaxDistance, float afDirection, float afDirectionThreshold);
    bool FindAnimation();
    static float CalculateEventTime(const Actor & arActor, const BSFixedString & arEvent);
protected:
    bool LoadClipData();
    bool CheckAnimation(float afMinDistance, float afMaxDistance, float afDirection, float afDirectionThreshold);
    TESActionData ActionData;  // 0x0
    BSScrapArray<AnimationSystemUtils::UtilsClipData> ClipData;  // 0x60
    CombatAnimation::STATE eState;  // 0x80
};

class CombatMovementAnimation : public CombatAnimation {
public:
    CombatMovementAnimation(Actor * apActor, CombatAnimation::ANIM aeAnim, const NiPoint3 & arMovementVector);
    bool FindAnimation(float afMinDistance, float afMaxDistance, float afDirection, float afDirectionThreshold);
    bool Execute();
    float QMovementDistance() const { return fMovementDistance; }
    const NiPoint3 & QEndLocation() const { return EndLocation; }
protected:
    NiPoint3 MovementVector;  // 0x88
    NiPoint3 EndLocation;  // 0x94
    float fMovementDirection;  // 0xa0
    float fMovementDistance;  // 0xa4
};
