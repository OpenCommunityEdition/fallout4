#pragma once
#include "shared/formcomponents/tesformdef.h"
#include "shared/sharedenums.h"

class Actor;
class ActorValueInfo;
class ActorValueOwner;
class TESActorBase;
class TESClass;
class TESForm;
class TESObjectREFR;
struct DetectionFormulaData;

class AiFormulas {
    AiFormulas();
    ~AiFormulas();
public:
    static float RandomHour(float afMin, float afMax);
    static int GetActorDetectionSize(float);
    static float GetDetectionDistance(RACE_SIZE aeTargetSize, bool abExterior, bool abFlying, bool abTargetObserved);
    static float CalculateDetectionDistanceAttenuation(float apActor, float apTarget);
    static float CalculateDetectionDistanceAttenuation(Actor * apActor, Actor * apTarget);
    static bool GetInDetectionExterior(Actor * apActor);
    static void CalculateDetectionEventFormula(DetectionFormulaData & arDetectionData);
    static void CalculateDetectionFormula(Actor & arActor, Actor & arTarget, DetectionFormulaData & arDetectionData);
    static float CalculateDetectionRange(const DetectionFormulaData & arDetectionData, float afDesiredDetectionLevel);
    static float CalculateSoundDetectionRange(const DetectionFormulaData & arDetectionData, float afDesiredDetectionLevel);
    static int GetSoundLevelValue(SOUND_LEVEL aeSoundLevel, float afSoundLevelMult);
    static float GetSpeechChallengeChance(float afCharisma, CHARISMA_CHALLENGE_DIFFICULTY aeChallengeLevel, TESObjectREFR * apRefTarget);
    static float GetSpeechChallangeXP(CHARISMA_CHALLENGE_DIFFICULTY aeChallengeLevel, TESObjectREFR * apRefTarget);
    static float GetBarterValue(float afBaseValue, float afCharisma, bool abSelling, TESObjectREFR * apRefTarget);
    static float GetRaceSizeMultGamesetting(RACE_SIZE aeSize);
    static float GetWaterKnockdownMult(RACE_SIZE aeSize);
    static float GetFollowRadiusStop(float afbasePackRadius);
    static float GetFollowRadiusSlow(float afbasePackRadius);
    static float GetFollowRadiusStartMoving(float afbasePackRadius);
    static float GetFollowRadiusMatchSpeed(float afbasePackRadius);
    static float GetFollowRadiusWalk(float afbasePackRadius);
    static float GetFollowRadiusFudgeForMultipleFollowers(Actor * apActor, Actor * apFollowTarget);
    static int ComputePickpocketSuccess(float afThiefSkill, float afTargetSkill, unsigned int auiValueStolen, float afWeightStolen, Actor * apThief, Actor * apTarget, TESForm * apItemPickpocketing, bool aPlacingItem);
    static bool ComputeShouldSendAlarm(int aiDispostiontotarget, int aiResponsiblity);
    static float ComputeTimeTillNextWander(int aiEngergyLevel);
    static float ComputeTimeTillNextIdle(int aiEngergyLevel);
    static void ComputeRandomSandboxActivityStartAndDuration(int aiActivity, float & afStartOut, float & afDurationOut);
    static float ComputeRandomSandboxSubProcessDuration(float afEngergyLevel, int aiProcIndex);
    static float AVDeriveUnarmedDamage(const ActorValueOwner * apActor, const ActorValueInfo & arInfo);
    static float AVDeriveMeleeDamage(const ActorValueOwner * apActor, const ActorValueInfo & arInfo);
    static float AVDeriveRegenRate(const ActorValueOwner * apActor, const ActorValueInfo & arInfo);
    static float AVDeriveVoiceRate(const ActorValueOwner * apActor, const ActorValueInfo & arInfo);
    static float AVDeriveBowSpeedBonus(const ActorValueOwner * apActor, const ActorValueInfo & arInfo);
    static float CalcBleedoutHealth(ActorValueOwner * apActor, TESActorBase * apActorBase, TESClass * apClass);
    static float CalcBleedoutTimer(float afCurrentHealth, float afBleedoutHealth);
    static float ApplySpeechCraftFavorModifier(float afBaseCost, float afSpeechCraft);
    static int ModifiedRegardLost(int aiBaseCost, bool abPersonal);
    static float ApplySpeechCraftFavorModifierToTotalPoints(float afBaseCost, float afSpeechCraft);
    static const ActorValueInfo * DetermineStimpakTarget(const Actor & arTarget);
    static float AVDeriveActionPoints(const ActorValueOwner * apOwner, const ActorValueInfo & arInfo);
    static float AVDeriveCarryWeight(const ActorValueOwner * apOwner, const ActorValueInfo & arInfo);
    static float AVDeriveHealth(const ActorValueOwner * apOwner, const ActorValueInfo & arInfo);
    static float AVDeriveFatigueAPMax(const ActorValueOwner *, const ActorValueInfo &);
    static float AVDeriveRadHealthMax(const ActorValueOwner * apOwner, const ActorValueInfo & arInfo);
    static void ModEarnedExperience(float afXPModifier, float & arfXPOut);
    static ACTOR_INTELLIGENCE_LEVEL GetIntelligenceLevel(unsigned int auiIntelligenceValue);
};
