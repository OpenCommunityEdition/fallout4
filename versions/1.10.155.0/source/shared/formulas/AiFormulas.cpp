#include "f4_common.h"
#include "Setting.h"
#include <math.h>
#include <type_traits>
#include <intrin.h>
#include "Actor.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <emmintrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSScrapArray.h"

// @f4 0x14065c0b0
// AiFormulas::GetDetectionDistance   aiformulas.cpp:1039
namespace f4m_14065c0c0 {
enum RACE_SIZE {
    RACE_SIZE_SMALL = 0,
    RACE_SIZE_MEDIUM = 1,
    RACE_SIZE_LARGE = 2,
    RACE_SIZE_EXTRALARGE = 3,
};

extern SettingT<GameSettingCollection> fSneakMaxDistance;
extern SettingT<GameSettingCollection> fSneakExteriorDistanceMult;
extern SettingT<GameSettingCollection> fSneakTargetObservedDistanceMult;
extern SettingT<GameSettingCollection> fSneakFlyingDistanceMult;
extern SettingT<GameSettingCollection> fSneakDetectionSizeSmall;
extern SettingT<GameSettingCollection> fSneakDetectionSizeNormal;
extern SettingT<GameSettingCollection> fSneakDetectionSizeLarge;
extern SettingT<GameSettingCollection> fSneakDetectionSizeVeryLarge;
extern SettingT<GameSettingCollection> fSneakLargeActorDistanceMult;

class AiFormulas {
public:
    static float GetDetectionDistance(RACE_SIZE aeTargetSize, bool abExterior, bool abFlying, bool abTargetObserved);
};

// src: PC_PDB_2019 0x14065c0c0
float AiFormulas::GetDetectionDistance(RACE_SIZE aeTargetSize, bool abExterior, bool abFlying, bool abTargetObserved) {
    float fDistance = fSneakMaxDistance.uValue.f;
    if (abExterior) {
        fDistance *= fSneakExteriorDistanceMult.uValue.f;
    }
    fDistance *= abTargetObserved ? fSneakTargetObservedDistanceMult.uValue.f : 1.0f;
    fDistance *= abFlying ? fSneakFlyingDistanceMult.uValue.f : 1.0f;

    float fSizeMult;
    switch (aeTargetSize) {
    case RACE_SIZE_SMALL:
        fSizeMult = fSneakDetectionSizeSmall.uValue.f;
        break;
    case RACE_SIZE_MEDIUM:
        fSizeMult = fSneakDetectionSizeNormal.uValue.f;
        break;
    case RACE_SIZE_LARGE:
        fSizeMult = fSneakDetectionSizeLarge.uValue.f;
        break;
    case RACE_SIZE_EXTRALARGE:
        fSizeMult = fSneakDetectionSizeVeryLarge.uValue.f;
        break;
    default:
        return fDistance;
    }
    if (fSizeMult > 1.0f) {
        fDistance *= fSneakLargeActorDistanceMult.uValue.f * fSizeMult;
    }
    return fDistance;
}
}   // namespace f4m_14065c0c0

// @f4 0x14065c150
// AiFormulas::CalculateDetectionDistanceAttenuation   aiformulas.cpp:1055
namespace f4m_14065c160 {
class Actor;
class BGSLightingTemplate;

// src: PC_PDB_2019 0x1410287b0
class CombatGroup
{
public:
    bool GetTargetObserved(Actor* apTarget) const;
};

// src: reasoned layout, with the interior flag in the cell record.
class TESObjectCELL
{
    std::aligned_storage<0x40, 8>::type cellForm;

public:
    enum CellFlag
    {
        kInterior = 1
    };
    unsigned short sCellFlags;
};

// src: reasoned layout, with the lighting template used for interior lighting.
class TESWorldSpace
{
    std::aligned_storage<0x190, 8>::type worldSpaceData;

public:
    BGSLightingTemplate* pLightingTemplate;
};

// src: PDB 1.10.155
enum RACE_SIZE : int;

struct RACE_DATA
{
    std::aligned_storage<0x2C, 4>::type raceAttributes;
    RACE_SIZE eRaceSize;
};

class TESRace
{
    std::aligned_storage<0x180, 8>::type raceForm;

public:
    RACE_DATA Data;
};

// src: reasoned declaration for virtual slots whose signatures are unrecovered.
template <unsigned int Count>
class ActorVirtualSlots : public ActorVirtualSlots<Count - 1>
{
    virtual void UnidentifiedVirtual(ActorVirtualSlots<Count>*) = 0;
};

template <>
class ActorVirtualSlots<0>
{};

// src: PC_PDB_2019 0x14040f290, 0x14040f620
class TESObjectREFR : public ActorVirtualSlots<242>
{
    std::aligned_storage<0xB0, 8>::type referenceData;

public:
    TESWorldSpace* GetWorldspace();
    float GetDistanceFromReference(const TESObjectREFR* apReference, bool abIgnoreWorldSpace,
                                   bool abIgnoreZ) const;

    TESObjectCELL* pParentCell;

private:
    std::aligned_storage<0x50, 8>::type referenceRuntimeData;
};

// src: PDB 1.10.155
class ActorState
{
    void* stateVtable;

public:
    unsigned int nMoveMode : 14;
    unsigned int nFlyState : 3;
    unsigned int nLifeState : 4;
    unsigned int nKnockState : 4;
    unsigned int nMeleeAttackState : 3;
    unsigned int bTalkingToPlayer : 1;
    unsigned int bForceRun : 1;
    unsigned int bForceSneak : 1;
    unsigned int bHeadTracking : 1;
    unsigned int nActionState;
};

// src: PC_PDB_2019 0x14065c160
class Actor : public TESObjectREFR
{
    std::aligned_storage<0x18, 8>::type magicTarget;

public:
    virtual CombatGroup* GetCombatGroup();

    ActorState actorState;

private:
    std::aligned_storage<0x2E0, 8>::type actorData;

public:
    TESRace* pRace;
};

// src: PC_PDB_2019 0x14065c0c0, 0x14065c160
class AiFormulas
{
public:
    static float GetDetectionDistance(RACE_SIZE aeRaceSize, bool abExterior, bool abFlying,
                                      bool abTargetObserved);
    static float CalculateDetectionDistanceAttenuation(Actor* apActor, Actor* apTarget);
};

extern SettingT<GameSettingCollection> fSneakDistanceAttenuationExponent;

// src: reasoned name for the exterior detection rules.
static inline bool IsExteriorForDetection(Actor* apTarget)
{
    TESObjectCELL* pParentCell = apTarget->pParentCell;
    bool bExterior;
    if (pParentCell)
        bExterior = (pParentCell->sCellFlags & TESObjectCELL::kInterior) == 0;
    else
        bExterior = true;
    if (bExterior) {
        TESWorldSpace* pWorldSpace = apTarget->GetWorldspace();
        bExterior = !pWorldSpace || !pWorldSpace->pLightingTemplate;
    }

    return bExterior;
}

// src: PC_PDB_2019 0x14065c160
float AiFormulas::CalculateDetectionDistanceAttenuation(Actor* apActor, Actor* apTarget)
{
    CombatGroup* pCombatGroup;
    float fDetectionDistance =
        GetDetectionDistance(apTarget->pRace->Data.eRaceSize, IsExteriorForDetection(apTarget),
                             (apActor->actorState.nFlyState != 0 && apActor->actorState.nFlyState != 5) ||
         (apTarget->actorState.nFlyState != 0 && apTarget->actorState.nFlyState != 5),
                             (pCombatGroup = apActor->GetCombatGroup()) && pCombatGroup->GetTargetObserved(apTarget));
    float fDistance = apActor->GetDistanceFromReference(apTarget, false, false);
    float fAttenuation = (fDetectionDistance - fDistance) / fDetectionDistance;
    if (!(fAttenuation > 0.0f))
        fAttenuation = 0.0f;
    return powf(fAttenuation, fSneakDistanceAttenuationExponent.uValue.f);
}
}   // namespace f4m_14065c160

// @f4 0x14065c2a0
// AiFormulas::GetInDetectionExterior   aiformulas.cpp:1077
namespace f4m_14065c2b0 {
class TESWorldSpace;

struct LoadedData_14065c2b0
{
    uint8_t unk00[0x40];
    uint8_t loaded3D : 1; // 0x40 bit 0
    uint8_t unk40_1 : 7;
};

// src: Bethesda's TESObjectREFR (GetWorldspace is a named function)
class TESObjectREFR
{
public:
    TESWorldSpace* GetWorldspace();
    bool AiFormulas_GetInDetectionExterior();

    uint8_t               unk000[0xb8];
    LoadedData_14065c2b0* loaded; // 0xb8
};

struct WorldSpace_14065c2b0
{
    uint8_t unk000[0x190];
    void*   unk190; // 0x190
};

bool TESObjectREFR::AiFormulas_GetInDetectionExterior()
{
    bool result = true;
    if (loaded)
    {
        result = !loaded->loaded3D;
    }
    if (result)
    {
        WorldSpace_14065c2b0* world = (WorldSpace_14065c2b0*)GetWorldspace();
        result = !world || !world->unk190;
    }
    return result;
}
}   // namespace f4m_14065c2b0

// @f4 0x14065cb50
// AiFormulas::GetSoundLevelValue   aiformulas.cpp:824
namespace f4m_14065cb60 {
enum SOUND_LEVEL { SOUND_LEVEL_LOUD, SOUND_LEVEL_NORMAL, SOUND_LEVEL_SILENT, SOUND_LEVEL_VERY_LOUD, SOUND_LEVEL_QUIET };

extern Setting iSoundLevelLoud_f;
extern Setting iSoundLevelNormal_f;
extern Setting iSoundLevelSilent_f;
extern Setting iSoundLevelVeryLoud_f;
extern Setting iSoundLevelQuiet_f;

class AiFormulas
{
public:
    static int GetSoundLevelValue(SOUND_LEVEL aeSoundLevel, float afSoundLevelMult);
};

// src: PC_PDB_2019 0x14065cb60
int AiFormulas::GetSoundLevelValue(SOUND_LEVEL aeSoundLevel, float afSoundLevelMult)
{
    int iValue = 0;
    switch (aeSoundLevel)
    {
    case 0: iValue = iSoundLevelLoud_f.uValue.i; break;
    case 1: iValue = iSoundLevelNormal_f.uValue.i; break;
    case 2: iValue = iSoundLevelSilent_f.uValue.i; break;
    case 3: iValue = iSoundLevelVeryLoud_f.uValue.i; break;
    case 4: iValue = iSoundLevelQuiet_f.uValue.i; break;
    }
    return (int)(iValue * afSoundLevelMult);
}
}   // namespace f4m_14065cb60

// @f4 0x14065cbe0
// AiFormulas::GetSpeechChallengeChance   aiformulas.cpp:846
namespace f4m_14065cbf0 {
class PlayerCharacter : public Actor {};

enum CHARISMA_CHALLENGE_DIFFICULTY
{
    kEasy = 1,
    kMedium,
    kHard,
    kAlwaysSucceed,
    kEasyAlternate,
    kMediumAlternate,
    kHardAlternate
};

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();
    long DecRef() { return _InterlockedDecrement(&refCount); }

private:
    long refCount;
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* object, TBO_InstanceData* data);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* data = instanceData;
        if (data && data->DecRef() == 0)
            delete data;
    }

private:
    TESForm* object;
    TBO_InstanceData* instanceData;
};

class BGSEntryPoint
{
public:
    enum ENTRY_POINT { kModSpeechChallengeChance = 0x5f };
    static bool HandleEntryPoint(ENTRY_POINT entryPoint, Actor* actor, ...);
};

extern PlayerCharacter* pPlayer_f;
extern SettingT<GameSettingCollection> fAVDCharismaMultEasy_f; // fAVDCharismaMultEasy
extern SettingT<GameSettingCollection> fAVDCharismaBaseEasy_f; // fAVDCharismaBaseEasy
extern SettingT<GameSettingCollection> fAVDCharismaMultMedium_f; // fAVDCharismaMultMedium
extern SettingT<GameSettingCollection> fAVDCharismaBaseMedium_f; // fAVDCharismaBaseMedium
extern SettingT<GameSettingCollection> fAVDCharismaMultHard_f; // fAVDCharismaMultHard
extern SettingT<GameSettingCollection> fAVDCharismaBaseHard_f; // fAVDCharismaBaseHard
extern SettingT<GameSettingCollection> fAVDCharismaMin_f; // fAVDCharismaMin
extern SettingT<GameSettingCollection> fAVDCharismaMax_f; // fAVDCharismaMax

class AiFormulas
{
public:
    static float GetSpeechChallengeChance(float charisma, CHARISMA_CHALLENGE_DIFFICULTY challengeLevel,
                                          TESObjectREFR* target);
};

// src: PC_PDB_2019 0x14065cbf0
float AiFormulas::GetSpeechChallengeChance(float charisma, CHARISMA_CHALLENGE_DIFFICULTY challengeLevel,
                                            TESObjectREFR* target)
{
    float chance;
    switch (challengeLevel) {
    case kAlwaysSucceed:
        chance = 100.0f;
        break;
    case kEasy:
    case kEasyAlternate:
        chance = fAVDCharismaMultEasy_f.uValue.f * charisma + fAVDCharismaBaseEasy_f.uValue.f;
        break;
    case kMedium:
    case kMediumAlternate:
        chance = fAVDCharismaMultMedium_f.uValue.f * charisma + fAVDCharismaBaseMedium_f.uValue.f;
        break;
    case kHard:
    case kHardAlternate:
        chance = fAVDCharismaMultHard_f.uValue.f * charisma + fAVDCharismaBaseHard_f.uValue.f;
        break;
    default:
        goto useMinimum;
    }
    if (!(chance > fAVDCharismaMin_f.uValue.f)) {
    useMinimum:
        chance = fAVDCharismaMin_f.uValue.f;
    }
    if (chance >= fAVDCharismaMax_f.uValue.f)
        chance = fAVDCharismaMax_f.uValue.f;
    BGSObjectInstance instance(target, nullptr);
    BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::kModSpeechChallengeChance, pPlayer_f, &instance, &chance);
    return chance;
}
}   // namespace f4m_14065cbf0

// @f4 0x14065cd10
// AiFormulas::GetSpeechChallangeXP   aiformulas.cpp:893
namespace f4m_14065cd20 {
extern float DAT_14371a730;
extern float DAT_14371a748;
extern float DAT_14371a760;
extern void* pPlayer_f;

class Counted_14065cd20
{
public:
    virtual ~Counted_14065cd20();
    volatile long refCount;     // 0x08
};

class Handle_FUN_1402f7b50
{
public:
    Handle_FUN_1402f7b50(void* source, void* flags) throw();
    ~Handle_FUN_1402f7b50() throw()
    {
        Counted_14065cd20* p = object;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
            delete p;
    }

    void* unused;
    Counted_14065cd20* object;  // 0x08
};

void BGSEntryPoint_HandleEntryPoint(uint32_t id, void* context, Handle_FUN_1402f7b50* handle, float* value) throw();

float AiFormulas_GetSpeechChallangeXP(uint32_t kind, void* source)
{
    float value = 0.0f;
    switch (kind)
    {
    case 1:
    case 4:
        value = DAT_14371a730;
        break;
    case 2:
        value = DAT_14371a748;
        break;
    case 3:
        value = DAT_14371a760;
        break;
    }
    Handle_FUN_1402f7b50 handle(source, 0);
    BGSEntryPoint_HandleEntryPoint(0x79, pPlayer_f, &handle, &value);
    return value;
}
}   // namespace f4m_14065cd20

// @f4 0x14065cdb0
// AiFormulas::GetBarterValue   aiformulas.cpp:937
namespace f4m_14065cdc0 {
extern const float DAT_142c48d60;         // src: PDB 1.10.155  one
extern const float DAT_142c5442c;         // src: PDB 1.10.155  tenth
extern float DAT_14371a778;               // src: PDB 1.10.155  fBarterMax
extern float DAT_14371a790;               // src: PDB 1.10.155  fBarterMin
extern float DAT_14371a7a8;               // src: PDB 1.10.155  fBarterBuyMax
extern float DAT_14371a7c0;               // src: PDB 1.10.155  fBarterSellMax
extern unsigned __int64 pPlayer_f;    // src: PDB 1.10.155  pPlayer.m_pObject

class TESObjectREFR : public TESForm {};  // src: PDB 1.10.155
class Actor;

class TBO_InstanceData                    // src: PDB 1.10.155
{
public:
    void** vfptr;
    volatile long refCount;
};

class BSTSmartPointer                     // src: PDB 1.10.155
{
public:
    TBO_InstanceData* pPtr;

    ~BSTSmartPointer()
    {
        TBO_InstanceData* p = pPtr;
        if (p != nullptr && _InterlockedDecrement(&p->refCount) == 0)
            reinterpret_cast<void(__fastcall*)(TBO_InstanceData*, __int64)>(p->vfptr[0])(p, 1);
    }
};

class BGSObjectInstance                   // src: PDB 1.10.155
{
public:
    BGSObjectInstance(TESForm* pObject, TBO_InstanceData* pInstanceData); // src: PC_PDB_2019 0x1402f7b50

    TESForm* pObject;
    BSTSmartPointer spInstanceData;
};

class BGSEntryPoint                       // src: PDB 1.10.155
{
public:
    enum ENTRY_POINT
    {
        eBarterBuy = 8,                   // src: reasoned
        eBarterSell = 60,                 // src: reasoned
    };
    static bool HandleEntryPoint(ENTRY_POINT eEntryPoint, Actor* pActor, ...); // src: PC_PDB_2019 0x140560d00
};

class AiFormulas                          // src: PDB 1.10.155
{
public:
    static float GetBarterValue(float afBaseValue, float afCharisma, bool abSelling, TESObjectREFR* apRefTarget); // src: PC_PDB_2019 0x14065cdc0
};

float AiFormulas::GetBarterValue(float afBaseValue, float afCharisma, bool abSelling, TESObjectREFR* apRefTarget)
{
    float fPriceFactor;
    if (abSelling)
    {
        fPriceFactor = DAT_142c48d60 / (DAT_14371a778 - (DAT_14371a778 - DAT_14371a790) * afCharisma * DAT_142c5442c);
        fPriceFactor = (fPriceFactor >= 0.0f)
            ? ((fPriceFactor > DAT_142c48d60) ? DAT_142c48d60 : fPriceFactor)
            : DAT_142c48d60;
    }
    else
    {
        fPriceFactor = DAT_14371a778 - (DAT_14371a778 - DAT_14371a790) * afCharisma * DAT_142c5442c;
        fPriceFactor = (fPriceFactor >= DAT_142c48d60) ? fPriceFactor : DAT_142c48d60;
    }

    float fNewPrice = fPriceFactor * afBaseValue;
    BGSObjectInstance instance(apRefTarget, nullptr);
    BGSEntryPoint::HandleEntryPoint(
        abSelling ? BGSEntryPoint::eBarterSell : BGSEntryPoint::eBarterBuy,
        reinterpret_cast<Actor*>(pPlayer_f), &instance, &fNewPrice);

    float fResult = fNewPrice;
    float fRatio = fNewPrice / afBaseValue;
    float fLimit;
    if (abSelling)
    {
        fLimit = DAT_14371a7c0;
        if (!(fRatio > fLimit))
            goto done;
    }
    else
    {
        fLimit = DAT_14371a7a8;
        if (fRatio >= fLimit)
            goto done;
    }
    fResult = fLimit * afBaseValue;
    fNewPrice = fResult;
done:
    return fResult;
}
}   // namespace f4m_14065cdc0

// @f4 0x14065cf50
// AiFormulas::GetWaterKnockdownMult   aiformulas.cpp:1008
namespace f4m_14065cf60 {
enum RACE_SIZE { RACE_SIZE_SMALL, RACE_SIZE_MEDIUM, RACE_SIZE_LARGE, RACE_SIZE_EXTRALARGE };

extern float DAT_143719f80;  // fWaterKnockdownSizeSmall
extern float DAT_143719f98;  // fWaterKnockdownSizeNormal
extern float DAT_143719fb0;  // fWaterKnockdownSizeLarge
extern float DAT_143719fc8;  // fWaterKnockdownSizeHuge
extern const float DAT_142c48d60;  // 1.0f

namespace AiFormulas
{
	float GetWaterKnockdownMult(RACE_SIZE aeSize);

	// src: PC_PDB_2019 0x14065cf60
	float GetWaterKnockdownMult(RACE_SIZE aeSize)
	{
		float fMult = DAT_142c48d60;
		switch (aeSize) {
		case RACE_SIZE_SMALL:
			fMult = DAT_143719f80;
			break;
		case RACE_SIZE_MEDIUM:
			fMult = DAT_143719f98;
			break;
		case RACE_SIZE_LARGE:
			fMult = DAT_143719fb0;
			break;
		case RACE_SIZE_EXTRALARGE:
			fMult = DAT_143719fc8;
			break;
		}
		return fMult;
	}
}
}   // namespace f4m_14065cf60

// @f4 0x14065cfa0
// AiFormulas::GetFollowRadiusStop   aiformulas.cpp:1433
namespace f4m_14065cfb0 {
extern "C" float DAT_14371c170;
extern "C" float DAT_14371c158;

extern "C" float AiFormulas_GetFollowRadiusStop(float scalar)
{
    float half = DAT_14371c170;
    float threshold = DAT_14371c158;

    float diff = scalar - threshold;
    float product = half * scalar;

    if (product > diff)
    {
        return product;
    }

    return diff;
}
}   // namespace f4m_14065cfb0

// @f4 0x14065cfd0
// AiFormulas::GetFollowRadiusSlow   aiformulas.cpp:1446
namespace f4m_14065cfe0 {
// Does nothing (an empty override or callback).
void AiFormulas_GetFollowRadiusSlow()
{
}
}   // namespace f4m_14065cfe0

// @f4 0x14065cfe0
// AiFormulas::GetFollowRadiusStartMoving   aiformulas.cpp:1453
namespace f4m_14065cff0 {
extern const float DAT_14371c1a0;
extern const float DAT_142c4b1a0;

float AiFormulas_GetFollowRadiusStartMoving(float value)
{
    return (DAT_142c4b1a0 * DAT_14371c1a0) + value;
}
}   // namespace f4m_14065cff0

// @f4 0x14065d000
// AiFormulas::GetFollowRadiusMatchSpeed   aiformulas.cpp:1460
namespace f4m_14065d010 {
extern "C" float DAT_14371c1a0;

float AiFormulas_GetFollowRadiusMatchSpeed(float scalar)
{
    float val = DAT_14371c1a0;
    return val + scalar;
}
}   // namespace f4m_14065d010

// @f4 0x14065d020
// AiFormulas::GetFollowRadiusWalk   aiformulas.cpp:1440
namespace f4m_14065d030 {
extern "C" float DAT_14371c188;

float AiFormulas_GetFollowRadiusWalk(float scalar)
{
    float factor = DAT_14371c188;
    return scalar * factor;
}
}   // namespace f4m_14065d030

// @f4 0x14065d350
// AiFormulas::ComputePickpocketSuccess   aiformulas.cpp:1288
namespace f4m_14065d360 {
extern float DAT_14371c6e8;
extern float DAT_14371c700;
extern float DAT_14371c718;
extern float DAT_14371c730;
extern float DAT_14371c748;
extern float DAT_14371c760;
extern float DAT_14371c790;
extern float DAT_14371c7a8;
extern float DAT_14371c7c0;
extern float DAT_14371c7d8;
extern float DAT_14371c7f0;
extern float DAT_142c4b1a0;

struct Shared_14065d360
{
    virtual void unk00(uint32_t flags) = 0;

    long refCount;                      

    void DecRef()
    {
        uint32_t newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0)
            unk00(1);
    }
};

struct TrackedRef_14065d360
{
    void* unk00;                        
    Shared_14065d360* object;
};

void BGSObjectInstance_ctor(TrackedRef_14065d360* ref, void* source, bool flag);
void BGSEntryPoint_HandleEntryPoint(uint32_t code, void* context, TrackedRef_14065d360* first,
                   TrackedRef_14065d360* second, float* result);

// src: PC_PDB_2019 0x14065d360
int AiFormulas_ComputePickpocketSuccess(float first, float second, uint32_t index, float fourth,
                  void* context, void* source1, void* source2, bool flag)
{
    TrackedRef_14065d360 ref2;
    TrackedRef_14065d360 ref1;

    float value = DAT_14371c700 * first + DAT_14371c6e8;
    value = value + (DAT_14371c730 * second + DAT_14371c718);
    value = value + (static_cast<float>(index) * DAT_14371c760 + DAT_14371c748);
    value = value + (DAT_14371c7a8 * fourth + DAT_14371c790);

    BGSObjectInstance_ctor(&ref2, source1, false);
    BGSObjectInstance_ctor(&ref1, source2, false);
    BGSEntryPoint_HandleEntryPoint(0x38, context, &ref2, &ref1, &value);

    if (flag)
        value *= DAT_14371c7f0;

    value = value > DAT_14371c7d8 ? DAT_14371c7d8
          : (value >= DAT_14371c7c0 ? value : DAT_14371c7c0);

    int truncated = static_cast<int>(value);
    int adjusted = truncated + (value - static_cast<float>(truncated) >= DAT_142c4b1a0 ? 1 : 0);
    float rounded = static_cast<float>(adjusted);
    int result = static_cast<int>(rounded);
    if (ref1.object) ref1.object->DecRef();
    if (ref2.object) ref2.object->DecRef();
    return result;
}
}   // namespace f4m_14065d360

// @f4 0x14065d500
// AiFormulas::ComputeTimeTillNextWander   aiformulas.cpp:1326
namespace f4m_14065d510 {
extern "C" float DAT_14371aca0;
extern "C" float DAT_14371ac88;
extern "C" float DAT_14371ac70;
extern "C" float DAT_142c4b1a0;
extern "C" float BSRandom_Float(float a, float b);

float AiFormulas_ComputeTimeTillNextWander(int x)
{
    float xf = (float)x;
    float v = DAT_14371aca0 - (xf * DAT_14371ac88 + DAT_14371ac70);
    v *= DAT_142c4b1a0;
    return BSRandom_Float(0.0f, v);
}
}   // namespace f4m_14065d510

// @f4 0x14065d5b0
// AiFormulas::ComputeRandomSandboxActivityStartAndDuration   aiformulas.cpp:1349
namespace f4m_14065d5c0 {
struct SettingValue // src: reasoned
{
    char pad[8];
    float f;
};

struct PerActivitySettings // src: reasoned
{
    SettingValue* StartMin;
    SettingValue* StartMax;
    SettingValue* DurMin;
    SettingValue* DurMax;
};

extern PerActivitySettings SandboxActivitySettings[];

float BSRandom_Float(float min, float max);

// AiFormulas::ComputeRandomSandboxActivityStartAndDuration // src: PDB 1.10.155
void __fastcall AiFormulas_ComputeRandomSandboxActivityStartAndDuration(
    int aiActivity,
    float* afStartOut,
    float* afDurationOut)
{
    PerActivitySettings* pSettings = &SandboxActivitySettings[aiActivity];
    float fStartMax = pSettings->StartMax->f;
    float fStartMin = pSettings->StartMin->f;
    if (fStartMin > fStartMax)
        fStartMax = fStartMax + 24.0f;
    float fStart = BSRandom_Float(fStartMin, fStartMax);
    if ((fStart - 24.0f) >= 0.0f)
        fStart = fStart - 24.0f;
    *afStartOut = fStart;
    *afDurationOut = BSRandom_Float(pSettings->DurMin->f, pSettings->DurMax->f);
}
}   // namespace f4m_14065d5c0

// @f4 0x14065d650
// AiFormulas::ComputeRandomSandboxSubProcessDuration   aiformulas.cpp:1357
namespace f4m_14065d660 {
extern SettingT<GameSettingCollection> fSandboxDurationBase;
extern SettingT<GameSettingCollection> fSandboxEnergyMult;
extern SettingT<GameSettingCollection> fSandboxDurationRangeMult;

// Per sandbox sub-process type: the fSandboxDurationMult* and fSandboxEnergyMult* settings.
extern Setting* fSandboxDurationMultProc[7];
extern Setting* fSandboxEnergyMultProc[7];

namespace BSRandom {
float Float(float min, float max);
}

class AiFormulas
{
public:
    static float ComputeRandomSandboxSubProcessDuration(float energy, int type);
};

// src: PC_PDB_2019 0x14065d660
float AiFormulas::ComputeRandomSandboxSubProcessDuration(float energy, int type)
{
    float duration = (fSandboxEnergyMult.uValue.f * fSandboxEnergyMultProc[type]->uValue.f * energy + 1.0f) * (fSandboxDurationBase.uValue.f * fSandboxDurationMultProc[type]->uValue.f);
    float minDuration = (1.0f - fSandboxDurationRangeMult.uValue.f) * duration;
    float maxDuration = (fSandboxDurationRangeMult.uValue.f + 1.0f) * duration;
    return BSRandom::Float(minDuration, maxDuration);
}
}   // namespace f4m_14065d660

// @f4 0x14065d6c0
// AiFormulas::AVDeriveUnarmedDamage   aiformulas.cpp:1374
namespace f4m_14065d6d0 {
extern "C" void* BSTSingletonImplicit_QInstance();
extern "C" float DAT_14371c808;

struct Vtbl_14065d6d0 {
    void* unk00;
    float (__fastcall* fn08)(void* self, void* arg);
};

struct Obj_14065d6d0 {
    uint64_t unk_field_1[11];
    Vtbl_14065d6d0* vtbl;
};

extern "C" float AiFormulas_AVDeriveUnarmedDamage(void* self)
{
    Obj_14065d6d0* obj;
    if (self != nullptr) {
        obj = reinterpret_cast<Obj_14065d6d0*>(reinterpret_cast<uint8_t*>(self) - 0x58);
    } else {
        obj = nullptr;
    }
    float half = DAT_14371c808;
    void* result = BSTSingletonImplicit_QInstance();
    void* arg = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(result) + 0x248);
    Vtbl_14065d6d0* vtbl = obj->vtbl;
    float value = vtbl->fn08(&obj->vtbl, arg);
    return value * half;
}
}   // namespace f4m_14065d6d0

// @f4 0x14065d710
// AiFormulas::AVDeriveMeleeDamage   aiformulas.cpp:1392
namespace f4m_14065d720 {
extern "C" void* BSTSingletonImplicit_QInstance();
extern "C" float DAT_14371c820;

struct Vtbl_14065d6d0 {
    void* unk00;
    float (__fastcall* fn08)(void* self, void* arg);
};

struct Obj_14065d6d0 {
    uint64_t unk_field_1[11];
    Vtbl_14065d6d0* vtbl;
};

extern "C" float AiFormulas_AVDeriveMeleeDamage(void* self)
{
    Obj_14065d6d0* obj;
    if (self != nullptr) {
        obj = reinterpret_cast<Obj_14065d6d0*>(reinterpret_cast<uint8_t*>(self) - 0x58);
    } else {
        obj = nullptr;
    }
    float half = DAT_14371c820;
    void* result = BSTSingletonImplicit_QInstance();
    void* arg = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(result) + 0x248);
    Vtbl_14065d6d0* vtbl = obj->vtbl;
    float value = vtbl->fn08(&obj->vtbl, arg);
    return value * half;
}
}   // namespace f4m_14065d720

// @f4 0x14065d760
// AiFormulas::AVDeriveRegenRate   aiformulas.cpp:1598
namespace f4m_14065d770 {
struct Primary_14065d770
{
    char pad[0x418];
    char* component;
};

bool AVDeriveRegenRate_CheckException_f(Primary_14065d770* self);
float BGSPropertySheet_GetPropertyValue(void* component, void* arg);

float AiFormulas_AVDeriveRegenRate(void* secondary, void* arg)
{
    float result = 0.0f;
    if (secondary)
    {
        Primary_14065d770* self = (Primary_14065d770*)((char*)secondary - 0x58);
        if (self && !AVDeriveRegenRate_CheckException_f(self))
            result = BGSPropertySheet_GetPropertyValue(self->component + 0xa8, arg);
    }
    return result;
}
}   // namespace f4m_14065d770

// @f4 0x14065d7d0
// AiFormulas::AVDeriveVoiceRate   aiformulas.cpp:1411
namespace f4m_14065d7e0 {
// Same code as 0x14007b910 (matched). Original name unknown.

extern float DAT_14371c850;

float AiFormulas_AVDeriveVoiceRate()
{
    return DAT_14371c850;
}
}   // namespace f4m_14065d7e0

// @f4 0x14065d7e0
// AiFormulas::AVDeriveBowSpeedBonus   aiformulas.cpp:1668
namespace f4m_14065d7f0 {
// Same code as 0x14007b910 (matched). Original name unknown.

extern float DAT_14371ca00;

float AiFormulas_AVDeriveBowSpeedBonus()
{
    return DAT_14371ca00;
}
}   // namespace f4m_14065d7f0

// @f4 0x14065da20
// AiFormulas::AVDeriveActionPoints   aiformulas.cpp:1734
namespace f4m_14065da30 {
extern "C" void* BSTSingletonImplicit_QInstance(void* self);
extern "C" float ActorValueOwner_GetClampedActorValue(void* self, void* param);
extern "C" float DAT_14371ca48;
extern "C" float DAT_14371ca60;

extern "C" float AiFormulas_AVDeriveActionPoints(void* self)
{
    void* p = BSTSingletonImplicit_QInstance(self);
    void* param = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x18);
    float c6 = DAT_14371ca48;
    float c7 = DAT_14371ca60;
    float v = ActorValueOwner_GetClampedActorValue(self, param);
    return v * c6 + c7;
}
}   // namespace f4m_14065da30

// @f4 0x14065da80
// AiFormulas::AVDeriveCarryWeight   aiformulas.cpp:1746
namespace f4m_14065da90 {
extern "C" void* BSTSingletonImplicit_QInstance(void* self);
extern "C" float ActorValueOwner_GetClampedActorValue(void* self, void* param);
extern "C" float DAT_14371ca78;
extern "C" float DAT_14371ca90;

extern "C" float AiFormulas_AVDeriveCarryWeight(void* self)
{
    void* p = BSTSingletonImplicit_QInstance(self);
    void* arg = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x248);
    float k6 = DAT_14371ca78;
    float k7 = DAT_14371ca90;
    float v = ActorValueOwner_GetClampedActorValue(self, arg);
    return v * k6 + k7;
}
}   // namespace f4m_14065da90

// @f4 0x14065dae0
// AiFormulas::AVDeriveHealth   aiformulas.cpp:1822
namespace f4m_14065daf0 {
// addr: 0x14065daf0
// src: PC_PDB_2019 0x14065daf0
// src: public symbol name, PC_PDB_2019 0x14065daf0
// AiFormulas::AVDeriveHealth(apOwner, arInfo)

class ActorValueInfo_14065daf0;

class ActorValue_14065daf0
{
public:
    char pad00[0xc0];
    const ActorValueInfo_14065daf0* pEndurance;     // 0xc0
};

class ActorValueOwner_14065daf0
{
public:
    virtual void slot0();
    virtual float GetValue(const ActorValueInfo_14065daf0* akInfo) const;
    virtual float GetBaseValue(const ActorValueInfo_14065daf0* akInfo) const;
};

class ActorBase_14065daf0
{
public:
    virtual void v0();
    char pad08[0x50];
};

class Actor_14065daf0 : public ActorBase_14065daf0, public ActorValueOwner_14065daf0
{
};

// BSTSingletonImplicit<ActorValue>::QInstance
ActorValue_14065daf0& BSTSingletonImplicit_QInstance();
// ActorValueInfo::ClampActorValue
float ActorValueInfo_ClampActorValue(const ActorValueInfo_14065daf0* apInfo, float afValue);
// Actor::GetLevel
uint16_t Actor_GetLevel(const Actor_14065daf0* apActor);

extern Actor_14065daf0* TESObjectREFR_pPlayerRefr;  // player
extern float DAT_14371cb20;             // health gained per endurance point per level
extern float DAT_14371cb08;             // health gained per endurance point
extern float DAT_14371cb38;             // health gained per level

float AiFormulas_AVDeriveHealth(const ActorValueOwner_14065daf0* apOwner, const ActorValueInfo_14065daf0& arInfo)
{
    float fHealth = 0.0f;
    const Actor_14065daf0* pActor = static_cast<const Actor_14065daf0*>(apOwner);
    if (pActor && pActor == TESObjectREFR_pPlayerRefr)
    {
        const ActorValueInfo_14065daf0* pAV = BSTSingletonImplicit_QInstance().pEndurance;
        const ActorValueInfo_14065daf0* pClamp = BSTSingletonImplicit_QInstance().pEndurance;
        float fEndurance = ActorValueInfo_ClampActorValue(pClamp, pActor->GetBaseValue(pAV));
        int iLevel = Actor_GetLevel(pActor) - 1;
        int iBonus = iLevel > 0 ? iLevel : 0;
        fHealth = (DAT_14371cb20 * fEndurance + DAT_14371cb38) * (float)iBonus + DAT_14371cb08 * fEndurance;
    }
    return fHealth;
}
}   // namespace f4m_14065daf0

// @f4 0x14065dbd0
// AiFormulas::AVDeriveFatigueAPMax   aiformulas.cpp:1759
namespace f4m_14065dbe0 {
extern float DAT_14372c528;
extern float DAT_14371caa8;
extern float DAT_14371cac0;

class ActorValueInfo;
class Actor;

class ActorValue
{
public:
    char pad00[8];
    const ActorValueInfo* pHealth;          // 0x08
    char pad10[0x1e0 - 0x10];
    const ActorValueInfo* pFatigue;         // 0x1e0
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class ActorValueOwner
{
public:
    virtual void slot0();
    virtual float GetValue(const ActorValueInfo* akInfo) const;
    virtual float GetBaseValue(const ActorValueInfo* akInfo) const;
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual float GetModifier(uint32_t aeModifier, const ActorValueInfo* akInfo) const;
};

class BGSEntryPoint
{
public:
    enum ENTRY_POINT { kAPMax = 0x9c };
    static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor* apActor, ...);
};

class AiFormulas
{
public:
    static float AVDeriveFatigueAPMax(const ActorValueOwner* apOwner, const ActorValueInfo&);
};

// src: PC_PDB_2019 0x14065dbe0
float AiFormulas::AVDeriveFatigueAPMax(const ActorValueOwner* apOwner, const ActorValueInfo&)
{
    const ActorValueInfo* pInfo = BSTSingletonImplicit<ActorValue>::QInstance().pHealth;
    float fBase = apOwner->GetBaseValue(pInfo);
    pInfo = BSTSingletonImplicit<ActorValue>::QInstance().pHealth;
    float fMod = apOwner->GetModifier(1, pInfo);
    float fTotal = fMod + fBase;
    pInfo = BSTSingletonImplicit<ActorValue>::QInstance().pFatigue;
    float ffatigue = apOwner->GetValue(pInfo);
    BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::kAPMax, (Actor*)((char*)apOwner - 0x58), &ffatigue);
    float fMin = DAT_14371caa8 * fTotal;
    float fResult = powf((DAT_14372c528 - ffatigue) / DAT_14372c528, DAT_14371cac0) * (fTotal - fMin) + fMin;
    return fResult >= 0.0f ? fResult : 0.0f;
}
}   // namespace f4m_14065dbe0

// @f4 0x14065dd70
// AiFormulas::ModEarnedExperience   aiformulas.cpp:1853
namespace f4m_14065dd80 {
extern const float DAT_14371cb68;
extern const float DAT_142c48d60;
extern const float DAT_14371cb50;

void AiFormulas_ModEarnedExperience(float value, float* target)
{
    float result = (DAT_14371cb68 * value + DAT_14371cb50) * *target;
    float one = DAT_142c48d60;
    *target = result;
    if (result > one)
        *target = result;
    else
        *target = one;
}
}   // namespace f4m_14065dd80

// @f4 0x14065ddb0
// AiFormulas::GetIntelligenceLevel   aiformulas.cpp:1869
namespace f4m_14065ddc0 {
// Threshold record: the intelligence-value threshold lives at +0x08.
struct IntelligenceThreshold {
    unsigned long long unk00;
    unsigned int threshold;
};

// Last (highest-priority) pointer of a three-entry descending pointer table.
extern IntelligenceThreshold* DAT_1437192d8;

// src: PC_PDB_2019 0x14065ddc0
class AiFormulas {
public:
    static unsigned int GetIntelligenceLevel(unsigned int auiIntelligenceValue);
};
unsigned int AiFormulas::GetIntelligenceLevel(unsigned int auiIntelligenceValue)
{
    unsigned int level = 0;
    unsigned int remaining = 3;
    IntelligenceThreshold** entry = &DAT_1437192d8;
loop:
    if (level != 0) goto done;
    IntelligenceThreshold* p = *entry;
    if (auiIntelligenceValue >= p->threshold) level = remaining;
    --entry;
    --remaining;
    if (remaining != 0) goto loop;
done:
    return level;
}
}   // namespace f4m_14065ddc0

// @f4 0x14065dde0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_14065ddf0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_14065ddf0

// @f4 0x14065ddf0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14065de00 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14065de00

// @f4 0x14065de40
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14065de50 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(DispatchSink* sink, Record* record);

bool lambda_4b841932_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14065de50

// @f4 0x14065deb0
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_14065dec0 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int lambda_b4f61d57_op_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_14065dec0

// @f4 0x14065df10
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_14065df20 {
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int lambda_8070c6ed_op_call(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}
}   // namespace f4m_14065df20

// @f4 0x14065df80
// `anonymous namespace'::AVDeriveRegenRate_CheckException   aiformulas.cpp:1588
namespace f4m_14065df90 {
class ActorValueInfo;
class ActorValue;

template <class T> class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class ActorValue {
public:
    char pad00[0x2a0];
    ActorValueInfo* pTarget;            // 0x2a0
};

class TESRace
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual bool Check(int arg);        // 0xe8
};

class Actor
{
public:
    bool GetEssential(bool arFlag) const;

    char pad00[0x418];
    TESRace* pRace;                     // 0x418
};

extern bool DAT_14371c970;
extern Actor* TESObjectREFR_pPlayerRefr;

namespace {

// src: PC_PDB_2019 0x14065df90
bool AVDeriveRegenRate_CheckException(const Actor& arActor, const ActorValueInfo& arInfo)
{
    if (&arInfo == BSTSingletonImplicit<ActorValue>::QInstance().pTarget
        && DAT_14371c970
        && &arActor != TESObjectREFR_pPlayerRefr
        && arActor.pRace->Check(0)
        && !arActor.GetEssential(true))
        return true;
    return false;
}

}
}   // namespace f4m_14065df90

// @f4 0x14065e080
// <lambda_3f39df3ea30df20110c8f65b36bd4deb>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14065e090 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3f39df3e_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14065e090

// @f4 0x14065e100
// <lambda_632508981b6a1d251e7e82cdd780b4f4>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14065e110 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_63250898_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14065e110

// @f4 0x14065e190
// <lambda_87fd7ffc9b09f7b2476d10630e27e850>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14065e1a0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_87fd7ffc_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14065e1a0

// @f4 0x14065e1b0
// <lambda_87fd7ffc9b09f7b2476d10630e27e850>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14065e1c0 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_87fd7ffc(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14065e1c0

// @f4 0x14065e220
// <lambda_7acc6c16a34c599e92cac8b2ab6d308b>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14065e230 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(DispatchSink* sink, Record* record);

bool lambda_7acc6c16_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14065e230

// @f4 0x14065e270
// <lambda_7acc6c16a34c599e92cac8b2ab6d308b>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14065e280 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_7acc6c16(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14065e280

// @f4 0x14065e5d0
// ArrayQuickSortRecursive<FollowerDist,ArrayQuickSortFunctor<FollowerDist>,BSScrapArrayAllocator>   bstarrayalg.inl:75
namespace f4m_14065e5e0 {
struct Sorter {
    uint32_t field_00[6];
    uint32_t count;
};

uint32_t ArrayPartitionRecursive(Sorter* sorter, void* data, uint32_t low, uint32_t high);

// Recursive quicksort over the range [low, high): partitions, recurses on the left, loops on the right.
void ArrayQuickSortRecursive_f(Sorter* sorter, void* data, uint32_t low, uint32_t high)
{
    if (low < high) {
        do {
            uint32_t pivot = ArrayPartitionRecursive(sorter, data, low, high);
            if (pivot != 0)
                ArrayQuickSortRecursive_f(sorter, data, low, pivot - 1);
            if (pivot >= sorter->count - 1)
                break;
            low = pivot + 1;
        } while (low < high);
    }
}
}   // namespace f4m_14065e5e0

// @f4 0x14065e730
// TESDataHandler::ForEachFormOfType<<lambda_cebdbe9067da53288dd4147a5f462769> >   tesdatahandler.h:413
namespace f4m_14065e740 {
enum ENUM_FORM_ID {
    kFormID_None = 0
};

class TESForm {
public:
    uint64_t pad00[45];
    uint32_t pad168;
    uint32_t uFlags;
    uint32_t eAVType;
};

class ActorValueInfo : public TESForm {
public:
    bool IsRestricted() const {
        return ((uFlags >> 1) & 1) != 0;
    }
};

class Actor {
public:
    float GetActorValuePercentage(const ActorValueInfo& arInfo) const;
};

struct StimpakFunctor {
    Actor* pActor;
    float* pfLowestPct;
    ActorValueInfo** ppResult;

    void operator()(ActorValueInfo* apInfo) const {
        float fPct = pActor->GetActorValuePercentage(*apInfo);
        if (fPct >= *pfLowestPct) {
            return;
        }
        *pfLowestPct = fPct;
        *ppResult = apInfo;
    }
};

struct ForEachActorValueLambda {
    const int32_t* peAVType;
    const StimpakFunctor* pFunctor;

    void operator()(TESForm* apForm) const {
        ActorValueInfo* pInfo = static_cast<ActorValueInfo*>(apForm);
        if (pInfo) {
            int32_t eType = *peAVType;
            if (eType == 10 || static_cast<int32_t>(pInfo->eAVType) == eType) {
                if (!pInfo->IsRestricted()) {
                    (*pFunctor)(pInfo);
                }
            }
        }
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    struct iterator {
        T* pCur;
        iterator(T* apCur = nullptr) : pCur(apCur) {}
        T& operator*() const { return *pCur; }
        iterator& operator++() { ++pCur; return *this; }
        bool operator!=(const iterator& arOther) const { return pCur != arOther.pCur; }
    };
    iterator begin() {
        T* pResult = nullptr;
        if (size) {
            pResult = static_cast<T*>(data);
        }
        return iterator(pResult);
    }
    iterator end() {
        T* pResult = nullptr;
        if (size) {
            pResult = static_cast<T*>(data) + size;
        }
        return iterator(pResult);
    }
};

class TESDataHandler {
public:
    uint64_t eventSourceData[11];
    uint64_t singletonPad;
    void* pObjectList;
    BSTArray<TESForm*> pFormArrayA[159];

    // src: PC_PDB_2019 0x14065e740
    void TESDataHandler_ForEachFormOfType(ENUM_FORM_ID aeType, const ForEachActorValueLambda& arFunc);
};

void TESDataHandler::TESDataHandler_ForEachFormOfType(ENUM_FORM_ID aeType, const ForEachActorValueLambda& arFunc) {
    for (TESForm* pForm : pFormArrayA[aeType]) {
        arFunc(pForm);
    }
}
}   // namespace f4m_14065e740

// @f4 0x14065e7f0
// QuickSort<FollowerDist,ArrayQuickSortFunctor<FollowerDist>,BSScrapArrayAllocator>   bstarrayalg.inl:99
namespace f4m_14065e800 {
struct SortList
{
    uint8_t field_00[0x18];
    uint32_t count;
};

uint32_t ArrayPartitionRecursive(SortList* list, void* context, uint32_t low, uint32_t high);
void ArrayQuickSortRecursive_f(SortList* list, void* context, uint32_t low, uint32_t high);

// Sorts a counted list by partitioning once and then sorting each side.
void QuickSort_f(SortList* list, void* context)
{
    uint32_t count = list->count;
    if (count > 1)
    {
        uint32_t last = count - 1;
        if (last != 0)
        {
            uint32_t pivot = ArrayPartitionRecursive(list, context, 0, last);
            if (pivot != 0)
                ArrayQuickSortRecursive_f(list, context, 0, pivot - 1);
            if (pivot < list->count - 1)
                ArrayQuickSortRecursive_f(list, context, pivot + 1, last);
        }
    }
}
}   // namespace f4m_14065e800

// @f4 0x14065e870
// QuickSort<FollowerDist,BSScrapArrayAllocator>   bstarrayalg.inl:107
namespace f4m_14065e880 {
// The empty ordering functor passed by address.  src: reasoned name
struct Less {};

// An array sorted in place; the element count sits at +0x18.  src: reasoned name
struct SortedArray {
    char unknown000[0x18];
    uint32_t size;

    void QuickSort_2();
};

uint32_t ArrayPartitionRecursive(SortedArray* array, Less* less, uint32_t low, uint32_t high);
void ArrayQuickSortRecursive_f(SortedArray* array, Less* less, uint32_t low, uint32_t high);

// Quick-sorts the whole array with the given ordering: partition, then sort each side.  src: reasoned name
template <class Compare>
inline void SortAll(SortedArray* array, Compare* compare)
{
    uint32_t count = array->size;
    if (count > 1) {
        uint32_t high = count - 1;
        if (0 < high) {
            uint32_t pivot = ArrayPartitionRecursive(array, compare, 0, high);
            if (0 < pivot)
                ArrayQuickSortRecursive_f(array, compare, 0, pivot - 1);
            if (pivot < array->size - 1)
                ArrayQuickSortRecursive_f(array, compare, pivot + 1, high);
        }
    }
}

// Sorts the whole array.
void SortedArray::QuickSort_2()
{
    SortAll(this, &Less());
}
}   // namespace f4m_14065e880

// @f4 0x14065e8f0
// BSScrapArray<FollowerDist>::BSScrapArray<FollowerDist>   bsscraparray.inl:48
namespace f4m_14065e900 {
void BSTArray_ctor(void* apThis);

void* BSScrapArray_ctor(void* apThis)
{
	BSTArray_ctor(apThis);
	return apThis;
}
}   // namespace f4m_14065e900

// @f4 0x14065e910
// BSTArray<FollowerDist,BSScrapArrayAllocator>::BSTArray<FollowerDist,BSScrapArrayAllocator>   bstarray.inl:72
namespace f4m_14065e920 {
class BSScrapArrayAllocator {
};

extern void BSTArrayBase_ctor(BSTArrayBase*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor&, uint32_t, uint32_t);

class Owner_14065e920 : public BSScrapArrayAllocator {
public:
    uint64_t f00;
    uint64_t f08;
    uint32_t f10;
    uint32_t unk14;
    BSTArrayBase base;

    Owner_14065e920* BSTArray_ctor(uint32_t a2, uint32_t a3);
};

Owner_14065e920* Owner_14065e920::BSTArray_ctor(uint32_t a2, uint32_t a3)
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&base);
    uint32_t cap = a2 > a3 ? a2 : a3;
    base.size = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    bool ok = BSTArrayBase_InitialReserve(&base, functor, cap, 0x18);
    if (ok && a3 != 0) { base.size = a3; }
    return this;
}
}   // namespace f4m_14065e920

// @f4 0x14065e9c0
// BSScrapArray<FollowerDist>::~BSScrapArray<FollowerDist>
namespace f4m_14065e9d0 {
struct FollowerDist;  // FollowerDist
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<FollowerDist, BSScrapArrayAllocator>
struct FollowerDistArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void FollowerDistArrayScrap::BSScrapArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_14065e9d0

// @f4 0x14065e9f0
// BSTArray<FollowerDist,BSScrapArrayAllocator>::~BSTArray<FollowerDist,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_14065ea00 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_14065ea00

// @f4 0x14065eac0
// BSTArray<FollowerDist,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_14065ead0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear(bool enable);
};

void NiCamera::BSTArray_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_14065ead0

// @f4 0x14065eb20
// BSTArray<FollowerDist,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_14065eb30 {
class ScrapArray_14065eb30 : public BSScrapArrayAllocator
{
public:
    void BSTArray_InitialReserve(uint32_t count);

    BSTArrayBase base;      // 0x18
};

// BSTArrayBase member (not declared in BSTArray.h yet): sizes the block for count items.
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// Reserves room for count 24-byte items.
void ScrapArray_14065eb30::BSTArray_InitialReserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(&base, functor, count, 0x18);
}
}   // namespace f4m_14065eb30

// @f4 0x14065eb60
// BSTArray<FollowerDist,BSScrapArrayAllocator>::InitialSetup   bstarray.inl:1495
namespace f4m_14065eb70 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> vftable, addressed directly
// (the checker compares resolved addresses).
extern char DAT_142c49db8;

// Stand-ins (Q5 flagged until include/ has the classes).
struct Base14065eb70 {
    uint32_t size;          // +0x00
};

class Cls14065eb70 {
public:
    void* unk00;            // +0x00
    void* unk08;            // +0x08
    void* unk10;            // +0x10
    Base14065eb70 f18;      // +0x18

    void BSTArray_InitialSetup(uint32_t a2, uint32_t a3);
};

struct FunctorF_14065eb70 {
    void* vtbl;
    void* owner;
};

extern bool BSTArrayBase_InitialReserve(Base14065eb70*, FunctorF_14065eb70*, uint32_t, uint32_t);

void Cls14065eb70::BSTArray_InitialSetup(uint32_t a2, uint32_t a3)
{
    FunctorF_14065eb70 functor;
    functor.owner = this;
    f18.size = 0;
    functor.vtbl = &DAT_142c49db8;
    uint32_t m = a2 > a3 ? a2 : a3;
    bool ok = BSTArrayBase_InitialReserve(&f18, &functor, m, 0x18);
    if (ok && a3 != 0) {
        f18.size = a3;
    }
}
}   // namespace f4m_14065eb70

// @f4 0x14065ebc0
// ActorValue::QAGILITY   actorvalue.h:194
namespace f4m_14065ebd0 {
struct LookupResult
{
    uint64_t unk00[3];
    void*    value; // 0x18
};

struct LookupSource;
LookupResult* BSTSingletonImplicit_QInstance(LookupSource* source);

// Returns the value field of the source's lookup result.
void* ActorValue_QAGILITY(LookupSource* source)
{
    return BSTSingletonImplicit_QInstance(source)->value;
}
}   // namespace f4m_14065ebd0

// @f4 0x14065ebf0
// ActorValue::QENDURANCE   actorvalue.h:215
namespace f4m_14065ec00 {
// ActorValue_QENDURANCE: the pointer at +0xC0 of the object BSTSingletonImplicit_QInstance returns.
// src: reasoned (name unknown)
struct Inner_14065ec00 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    void*    value;  // C0
};

Inner_14065ec00* BSTSingletonImplicit_QInstance();

void* ActorValue_QENDURANCE()
{
    return BSTSingletonImplicit_QInstance()->value;
}
}   // namespace f4m_14065ec00

// @f4 0x14065ec10
// ActorValue::QFATIGUE   actorvalue.h:251
namespace f4m_14065ec20 {
// ActorValue_QFATIGUE: the pointer at +0x1E0 of the object BSTSingletonImplicit_QInstance returns.
// src: reasoned (name unknown)
struct Inner_14065ec20 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    void*    value;  // 1E0
};

Inner_14065ec20* BSTSingletonImplicit_QInstance();

void* ActorValue_QFATIGUE()
{
    return BSTSingletonImplicit_QInstance()->value;
}
}   // namespace f4m_14065ec20

// @f4 0x14065ec30
// ActorValue::QRADS   actorvalue.h:249
namespace f4m_14065ec40 {
// ActorValue_QRADS: the pointer at +0x1D0 of the object BSTSingletonImplicit_QInstance returns.
// src: reasoned (name unknown)
struct Inner_14065ec40 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    void*    value;  // 1D0
};

Inner_14065ec40* BSTSingletonImplicit_QInstance();

void* ActorValue_QRADS()
{
    return BSTSingletonImplicit_QInstance()->value;
}
}   // namespace f4m_14065ec40

// @f4 0x14065ec50
// ActorValue::QSTRENGTH   actorvalue.h:265
namespace f4m_14065ec60 {
// ActorValue_QSTRENGTH: the pointer at +0x248 of the object BSTSingletonImplicit_QInstance returns.
// src: reasoned (name unknown)
struct Inner_14065ec60 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    void*    value;  // 248
};

Inner_14065ec60* BSTSingletonImplicit_QInstance();

void* ActorValue_QSTRENGTH()
{
    return BSTSingletonImplicit_QInstance()->value;
}
}   // namespace f4m_14065ec60

// @f4 0x14065ec70
// BSTArray<FollowerDist,BSScrapArrayAllocator>::SetSize   bstarray.inl:380
namespace f4m_14065ec80 {
struct FollowerDist;  // FollowerDist
class ScrapHeap;

// BSScrapArrayAllocator: a BSTArray block taken from a scrap heap.
class BSScrapArrayAllocator {
public:
    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};
// BSScrapArrayAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Allocate(BSScrapArrayAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSScrapArrayAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Reallocate(BSScrapArrayAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<FollowerDist, BSScrapArrayAllocator>
struct FollowerDistArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool FollowerDistArrayScrap::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = BSScrapArrayAllocator_Allocate(this, newSize, 24  /* sizeof(FollowerDist) */);
        } else {
            result = BSScrapArrayAllocator_Reallocate(this, newSize, size, 0, 0, 24  /* sizeof(FollowerDist) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_14065ec80

// @f4 0x14065ed00
// BSTArray<FollowerDist,BSScrapArrayAllocator>::Swap   bstarray.inl:1300
namespace f4m_14065ed10 {
struct Entry
{
    uint8_t unknown000[0x18];
};

struct Container
{
    uint8_t unknown000[8];
    Entry* entries;
};

void BSTArrayInternal_SwapElements(const Entry* first, const Entry* second, uint8_t* result, uint32_t size);

void BSTArray_Swap(Container* object, uint32_t firstIndex, uint32_t secondIndex)
{
    uint8_t result[0x18];
    BSTArrayInternal_SwapElements(&object->entries[firstIndex], &object->entries[secondIndex], result, 0x18);
}
}   // namespace f4m_14065ed10

// @f4 0x14065ed40
// BSTArrayInternal::SwapItems<FollowerDist,24>::Swap   bstarray.inl:1231
namespace f4m_14065ed50 {
void BSTArrayInternal_SwapElements(void* apA, void* apB, void* apBuffer, unsigned int auiSize);

void BSTArrayInternal_SwapItems_Swap(void* apA, void* apB)
{
	char acBuffer[24];
	BSTArrayInternal_SwapElements(apA, apB, acBuffer, 24);
}
}   // namespace f4m_14065ed50

// @f4 0x1429dc0e0
// `dynamic initializer for 'CommandModeActivatePackageDO_SC''   aiformulas.cpp:735
namespace f4m_1429dc0f0 {
extern unsigned char CommandModeActivatePackageDO_SC_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_CommandModeActivatePackageDO_SC();

void init_CommandModeActivatePackageDO_SC()
{
    BGSDefaultObject_ctor(CommandModeActivatePackageDO_SC_f, "CommandModeActivatePackage_DO", 0x52, "Package used when the player gives a companion the command to activate something.");
    atexit_f(destroy_CommandModeActivatePackageDO_SC);
}
}   // namespace f4m_1429dc0f0

// @f4 0x1429dc120
// `dynamic initializer for 'CommandModeTravelPackageDO_SC''   aiformulas.cpp:734
namespace f4m_1429dc130 {
extern unsigned char CommandModeTravelPackageDO_SC_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_CommandModeTravelPackageDO_SC();

void init_CommandModeTravelPackageDO_SC()
{
    BGSDefaultObject_ctor(CommandModeTravelPackageDO_SC_f, "CommandModeTravelPackage_DO", 0x52, "Package used when the player gives a companion the command to travel to somewhere.");
    atexit_f(destroy_CommandModeTravelPackageDO_SC);
}
}   // namespace f4m_1429dc130

// @f4 0x1429dc160
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429dc170 {
extern float DEG_1_f;
extern float DEG_15_f;

// Recomputes the derived value as fifteen times the base value.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_1429dc170

// @f4 0x1429dc180
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429dc190 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429dc190

// @f4 0x1429dc1a0
// `dynamic initializer for 'DEG_90''   bscoremath.h:52
namespace f4m_1429dc1b0 {
extern float DEG_1_f;
extern float DAT_142c4cd98;
extern float DEG_90_f;

void init_DEG_90()
{
	DEG_90_f = DAT_142c4cd98 * DEG_1_f;
}
}   // namespace f4m_1429dc1b0

// @f4 0x1429dc1c0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429dc1d0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429dc1d0

// @f4 0x1429dc1d0
// `dynamic initializer for 'LeaveWorkstationPackageDO_SC''   aiformulas.cpp:736
namespace f4m_1429dc1e0 {
extern unsigned char LeaveWorkstationPackageDO_SC_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_LeaveWorkstationPackageDO_SC();

void init_LeaveWorkstationPackageDO_SC()
{
    BGSDefaultObject_ctor(LeaveWorkstationPackageDO_SC_f, "LeaveWorkstationPackage_DO", 0x52, "Package used when the player activates a crafting station or terminal that is in use.");
    atexit_f(destroy_LeaveWorkstationPackageDO_SC);
}
}   // namespace f4m_1429dc1e0

// @f4 0x1429dc210
// `dynamic initializer for 'LinkedRefBroadcastSpeaker_DO''   aiformulas.cpp:737
namespace f4m_1429dc220 {
extern unsigned char LinkedRefBroadcastSpeaker_DO_f[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_LinkedRefBroadcastSpeaker_DO();

void init_LinkedRefBroadcastSpeaker_DO()
{
    BGSDefaultObject_ctor(LinkedRefBroadcastSpeaker_DO_f, "LinkedRefBroadcastSpeakerKeyword", 4, "Keyword used to have a linked ref say the same line of as its linked Ref");
    atexit_f(destroy_LinkedRefBroadcastSpeaker_DO);
}
}   // namespace f4m_1429dc220

// @f4 0x1429dc250
// `dynamic initializer for 'bHealthRegenFromRacePlayerOnly''   aiformulas.cpp:1578
namespace f4m_1429dc260 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting bHealthRegenFromRacePlayerOnly_f;   // INISetting "bHealthRegenFromRacePlayerOnly:General"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bHealthRegenFromRacePlayerOnly();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bHealthRegenFromRacePlayerOnly:General": registers it with the INISettingCollection.
// src: STRING "bHealthRegenFromRacePlayerOnly:General" (the key of the setting at bHealthRegenFromRacePlayerOnly_f)
void InitINISetting_bHealthRegenFromRacePlayerOnly_General()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&bHealthRegenFromRacePlayerOnly_f);
    etMemContextS = uiSaved;
    atexit_f(destroy_bHealthRegenFromRacePlayerOnly);
}
}   // namespace f4m_1429dc260

// @f4 0x1429dc2b0
// `dynamic initializer for 'fAIAcquireObjectDistance''   aiformulas.cpp:302
namespace f4m_1429dc2c0 {
// src: PC_PDB_2019 0x1429dc2c0: fAIAcquireObjectDistance. One definition, two functions: its dynamic initializer 0x1429dc2c0 and its atexit
// destructor 0x142b71bd0.
SettingT<GameSettingCollection> fAIAcquireObjectDistance("fAIAcquireObjectDistance", 4000.0f);
}   // namespace f4m_1429dc2c0

// @f4 0x1429dc320
// `dynamic initializer for 'fAIActivateHeight''   aiformulas.cpp:317
namespace f4m_1429dc330 {
// src: PC_PDB_2019 0x1429dc330: fAIActivateHeight. One definition, two functions: its dynamic initializer 0x1429dc330 and its atexit
// destructor 0x142b71c10.
SettingT<GameSettingCollection> fAIActivateHeight("fAIActivateHeight", 200.0f);
}   // namespace f4m_1429dc330

// @f4 0x1429dc390
// `dynamic initializer for 'fAIActivateReach''   aiformulas.cpp:316
namespace f4m_1429dc3a0 {
// src: PC_PDB_2019 0x1429dc3a0: fAIActivateReach. One definition, two functions: its dynamic initializer 0x1429dc3a0 and its atexit
// destructor 0x142b71c50.
SettingT<GameSettingCollection> fAIActivateReach("fAIActivateReach", 300.0f);
}   // namespace f4m_1429dc3a0

// @f4 0x1429dc400
// `dynamic initializer for 'fAIActorPackTargetHeadTrackMod''   aiformulas.cpp:412
namespace f4m_1429dc410 {
// src: PC_PDB_2019 0x1429dc410: fAIActorPackTargetHeadTrackMod. One definition, two functions: its dynamic initializer 0x1429dc410 and its atexit
// destructor 0x142b71c90.
SettingT<GameSettingCollection> fAIActorPackTargetHeadTrackMod("fAIActorPackTargetHeadTrackMod", 2.0f);
}   // namespace f4m_1429dc410

// @f4 0x1429dc470
// `dynamic initializer for 'fAIAimBlockedHalfCircleRadius''   aiformulas.cpp:537
namespace f4m_1429dc480 {
// src: PC_PDB_2019 0x1429dc480: fAIAimBlockedHalfCircleRadius. One definition, two functions: its dynamic initializer 0x1429dc480 and its atexit
// destructor 0x142b71cd0.
SettingT<GameSettingCollection> fAIAimBlockedHalfCircleRadius("fAIAimBlockedHalfCircleRadius", 250.0f);
}   // namespace f4m_1429dc480

// @f4 0x1429dc4e0
// `dynamic initializer for 'fAIAimBlockedToleranceDegrees''   aiformulas.cpp:536
namespace f4m_1429dc4f0 {
// src: PC_PDB_2019 0x1429dc4f0: fAIAimBlockedToleranceDegrees. One definition, two functions: its dynamic initializer 0x1429dc4f0 and its atexit
// destructor 0x142b71d10.
SettingT<GameSettingCollection> fAIAimBlockedToleranceDegrees("fAIAimBlockedToleranceDegrees", 10.0f);
}   // namespace f4m_1429dc4f0

// @f4 0x1429dc550
// `dynamic initializer for 'fAIAwareofPlayerTimer''   aiformulas.cpp:464
namespace f4m_1429dc560 {
// src: PC_PDB_2019 0x1429dc560: fAIAwareofPlayerTimer. One definition, two functions: its dynamic initializer 0x1429dc560 and its atexit
// destructor 0x142b71d50.
SettingT<GameSettingCollection> fAIAwareofPlayerTimer("fAIAwareofPlayerTimer", 5.0f);
}   // namespace f4m_1429dc560

// @f4 0x1429dc5c0
// `dynamic initializer for 'fAIBestHeadTrackDistance''   aiformulas.cpp:408
namespace f4m_1429dc5d0 {
// src: PC_PDB_2019 0x1429dc5d0: fAIBestHeadTrackDistance. One definition, two functions: its dynamic initializer 0x1429dc5d0 and its atexit
// destructor 0x142b71d90.
SettingT<GameSettingCollection> fAIBestHeadTrackDistance("fAIBestHeadTrackDistance", 500.0f);
}   // namespace f4m_1429dc5d0

// @f4 0x1429dc630
// `dynamic initializer for 'fAIButtonDelayOnInterrupt''   aiformulas.cpp:478
namespace f4m_1429dc640 {
// src: PC_PDB_2019 0x1429dc640: fAIButtonDelayOnInterrupt. One definition, two functions: its dynamic initializer 0x1429dc640 and its atexit
// destructor 0x142b71dd0.
SettingT<GameSettingCollection> fAIButtonDelayOnInterrupt("fAIButtonDelayOnInterrupt", 0.08f);
}   // namespace f4m_1429dc640

// @f4 0x1429dc6a0
// `dynamic initializer for 'fAICallCommandDistance''   aiformulas.cpp:251
namespace f4m_1429dc6b0 {
// src: PC_PDB_2019 0x1429dc6b0: fAICallCommandDistance. One definition, two functions: its dynamic initializer 0x1429dc6b0 and its atexit
// destructor 0x142b71e10.
SettingT<GameSettingCollection> fAICallCommandDistance("fAICallCommandDistance", 1500.0f);
}   // namespace f4m_1429dc6b0

// @f4 0x1429dc710
// `dynamic initializer for 'fAICanInterruptGreetingTimer''   aiformulas.cpp:480
namespace f4m_1429dc720 {
// src: PC_PDB_2019 0x1429dc720: fAICanInterruptGreetingTimer. One definition, two functions: its dynamic initializer 0x1429dc720 and its atexit
// destructor 0x142b71e50.
SettingT<GameSettingCollection> fAICanInterruptGreetingTimer("fAICanInterruptGreetingTimer", 2.0f);
}   // namespace f4m_1429dc720

// @f4 0x1429dc780
// `dynamic initializer for 'fAICommentTimeWindow''   aiformulas.cpp:338
namespace f4m_1429dc790 {
// src: PC_PDB_2019 0x1429dc790: fAICommentTimeWindow. One definition, two functions: its dynamic initializer 0x1429dc790 and its atexit
// destructor 0x142b71e90.
SettingT<GameSettingCollection> fAICommentTimeWindow("fAICommentTimeWindow", 1.0f);
}   // namespace f4m_1429dc790

// @f4 0x1429dc7f0
// `dynamic initializer for 'fAICommentWaitingForPlayerInput''   aiformulas.cpp:467
namespace f4m_1429dc800 {
// src: PC_PDB_2019 0x1429dc800: fAICommentWaitingForPlayerInput. One definition, two functions: its dynamic initializer 0x1429dc800 and its atexit
// destructor 0x142b71ed0.
SettingT<GameSettingCollection> fAICommentWaitingForPlayerInput("fAICommentWaitingForPlayerInput", 10.0f);
}   // namespace f4m_1429dc800

// @f4 0x1429dc860
// `dynamic initializer for 'fAIConversationExploreTime''   aiformulas.cpp:474
namespace f4m_1429dc870 {
// src: PC_PDB_2019 0x1429dc870: fAIConversationExploreTime. One definition, two functions: its dynamic initializer 0x1429dc870 and its atexit
// destructor 0x142b71f10.
SettingT<GameSettingCollection> fAIConversationExploreTime("fAIConversationExploreTime", 0.25f);
}   // namespace f4m_1429dc870

// @f4 0x1429dc8d0
// `dynamic initializer for 'fAIDefaultSpeechMult''   aiformulas.cpp:423
namespace f4m_1429dc8e0 {
// src: PC_PDB_2019 0x1429dc8e0: fAIDefaultSpeechMult. One definition, two functions: its dynamic initializer 0x1429dc8e0 and its atexit
// destructor 0x142b71f50.
SettingT<GameSettingCollection> fAIDefaultSpeechMult("fAIDefaultSpeechMult", 0.05f);
}   // namespace f4m_1429dc8e0

// @f4 0x1429dc940
// `dynamic initializer for 'fAIDelayShowDialogueMenuonFocus''   aiformulas.cpp:481
namespace f4m_1429dc950 {
// src: PC_PDB_2019 0x1429dc950: fAIDelayShowDialogueMenuonFocus. One definition, two functions: its dynamic initializer 0x1429dc950 and its atexit
// destructor 0x142b71f90.
SettingT<GameSettingCollection> fAIDelayShowDialogueMenuonFocus("fAIDelayShowDialogueMenuonFocus", 1.0f);
}   // namespace f4m_1429dc950

// @f4 0x1429dc9b0
// `dynamic initializer for 'fAIDialogueDistance''   aiformulas.cpp:475
namespace f4m_1429dc9c0 {
// src: PC_PDB_2019 0x1429dc9c0: fAIDialogueDistance. One definition, two functions: its dynamic initializer 0x1429dc9c0 and its atexit
// destructor 0x142b71fd0.
SettingT<GameSettingCollection> fAIDialogueDistance("fAIDialogueDistance", 170.0f);
}   // namespace f4m_1429dc9c0

// @f4 0x1429dca20
// `dynamic initializer for 'fAIDialogueGunDownTimer''   aiformulas.cpp:479
namespace f4m_1429dca30 {
// src: PC_PDB_2019 0x1429dca30: fAIDialogueGunDownTimer. One definition, two functions: its dynamic initializer 0x1429dca30 and its atexit
// destructor 0x142b72010.
SettingT<GameSettingCollection> fAIDialogueGunDownTimer("fAIDialogueGunDownTimer", 0.5f);
}   // namespace f4m_1429dca30

// @f4 0x1429dca90
// `dynamic initializer for 'fAIDistanceRadiusForceToMinLocation''   aiformulas.cpp:456
namespace f4m_1429dcaa0 {
// src: PC_PDB_2019 0x1429dcaa0: fAIDistanceRadiusForceToMinLocation. One definition, two functions: its dynamic initializer 0x1429dcaa0 and its atexit
// destructor 0x142b72050.
SettingT<GameSettingCollection> fAIDistanceRadiusForceToMinLocation("fAIDistanceRadiusForceToMinLocation", 25.0f);
}   // namespace f4m_1429dcaa0

// @f4 0x1429dcb00
// `dynamic initializer for 'fAIDistanceRadiusMinLocation''   aiformulas.cpp:455
namespace f4m_1429dcb10 {
// src: PC_PDB_2019 0x1429dcb10: fAIDistanceRadiusMinLocation. One definition, two functions: its dynamic initializer 0x1429dcb10 and its atexit
// destructor 0x142b72090.
SettingT<GameSettingCollection> fAIDistanceRadiusMinLocation("fAIDistanceRadiusMinLocation", 100.0f);
}   // namespace f4m_1429dcb10

// @f4 0x1429dcb70
// `dynamic initializer for 'fAIDistanceTeammateDrawWeapon''   aiformulas.cpp:387
namespace f4m_1429dcb80 {
// src: PC_PDB_2019 0x1429dcb80: fAIDistanceTeammateDrawWeapon. One definition, two functions: its dynamic initializer 0x1429dcb80 and its atexit
// destructor 0x142b720d0.
SettingT<GameSettingCollection> fAIDistanceTeammateDrawWeapon("fAIDistanceTeammateDrawWeapon", 2000.0f);
}   // namespace f4m_1429dcb80

// @f4 0x1429dcbe0
// `dynamic initializer for 'fAIEnergyLevelBase''   aiformulas.cpp:349
namespace f4m_1429dcbf0 {
// src: PC_PDB_2019 0x1429dcbf0: fAIEnergyLevelBase. One definition, two functions: its dynamic initializer 0x1429dcbf0 and its atexit
// destructor 0x142b72110.
SettingT<GameSettingCollection> fAIEnergyLevelBase("fAIEnergyLevelBase", 0.0f);
}   // namespace f4m_1429dcbf0

// @f4 0x1429dcc50
// `dynamic initializer for 'fAIEnergyLevelMult''   aiformulas.cpp:350
namespace f4m_1429dcc60 {
// src: PC_PDB_2019 0x1429dcc60: fAIEnergyLevelMult. One definition, two functions: its dynamic initializer 0x1429dcc60 and its atexit
// destructor 0x142b72150.
SettingT<GameSettingCollection> fAIEnergyLevelMult("fAIEngergyLevelMult", 1.0f);
}   // namespace f4m_1429dcc60

// @f4 0x1429dccc0
// `dynamic initializer for 'fAIEscortFastTravelMaxDistFromPath''   aiformulas.cpp:400
namespace f4m_1429dccd0 {
// src: PC_PDB_2019 0x1429dccd0: fAIEscortFastTravelMaxDistFromPath. One definition, two functions: its dynamic initializer 0x1429dccd0 and its atexit
// destructor 0x142b72190.
SettingT<GameSettingCollection> fAIEscortFastTravelMaxDistFromPath("fAIEscortFastTravelMaxDistFromPath", 5000.0f);
}   // namespace f4m_1429dccd0

// @f4 0x1429dcd30
// `dynamic initializer for 'fAIEscortHysteresisWidth''   aiformulas.cpp:398
namespace f4m_1429dcd40 {
// src: PC_PDB_2019 0x1429dcd40: fAIEscortHysteresisWidth. One definition, two functions: its dynamic initializer 0x1429dcd40 and its atexit
// destructor 0x142b721d0.
SettingT<GameSettingCollection> fAIEscortHysteresisWidth("fAIEscortHysteresisWidth", 50.0f);
}   // namespace f4m_1429dcd40

// @f4 0x1429dcda0
// `dynamic initializer for 'fAIEscortStartStopDelayTime''   aiformulas.cpp:399
namespace f4m_1429dcdb0 {
// src: PC_PDB_2019 0x1429dcdb0: fAIEscortStartStopDelayTime. One definition, two functions: its dynamic initializer 0x1429dcdb0 and its atexit
// destructor 0x142b72210.
SettingT<GameSettingCollection> fAIEscortStartStopDelayTime("fAIEscortStartStopDelayTime", 1.0f);
}   // namespace f4m_1429dcdb0

// @f4 0x1429dce10
// `dynamic initializer for 'fAIEscortWaitDistanceExterior''   aiformulas.cpp:396
namespace f4m_1429dce20 {
// src: PC_PDB_2019 0x1429dce20: fAIEscortWaitDistanceExterior. One definition, two functions: its dynamic initializer 0x1429dce20 and its atexit
// destructor 0x142b72250.
SettingT<GameSettingCollection> fAIEscortWaitDistanceExterior("fAIEscortWaitDistanceExterior", 2.0f);
}   // namespace f4m_1429dce20

// @f4 0x1429dce80
// `dynamic initializer for 'fAIEscortWaitDistanceInterior''   aiformulas.cpp:397
namespace f4m_1429dce90 {
// src: PC_PDB_2019 0x1429dce90: fAIEscortWaitDistanceInterior. One definition, two functions: its dynamic initializer 0x1429dce90 and its atexit
// destructor 0x142b72290.
SettingT<GameSettingCollection> fAIEscortWaitDistanceInterior("fAIEscortWaitDistanceInterior", 512.0f);
}   // namespace f4m_1429dce90

// @f4 0x1429dcef0
// `dynamic initializer for 'fAIExclusiveGreetingTimer''   aiformulas.cpp:422
namespace f4m_1429dcf00 {
// src: PC_PDB_2019 0x1429dcf00: fAIExclusiveGreetingTimer. One definition, two functions: its dynamic initializer 0x1429dcf00 and its atexit
// destructor 0x142b722d0.
SettingT<GameSettingCollection> fAIExclusiveGreetingTimer("fAIExclusiveGreetingTimer", 2.0f);
}   // namespace f4m_1429dcf00

// @f4 0x1429dcf60
// `dynamic initializer for 'fAIExteriorSpectatorDetection''   aiformulas.cpp:445
namespace f4m_1429dcf70 {
// src: PC_PDB_2019 0x1429dcf70: fAIExteriorSpectatorDetection. One definition, two functions: its dynamic initializer 0x1429dcf70 and its atexit
// destructor 0x142b72310.
SettingT<GameSettingCollection> fAIExteriorSpectatorDetection("fAIExteriorSpectatorDetection", 1000.0f);
}   // namespace f4m_1429dcf70

// @f4 0x1429dcfd0
// `dynamic initializer for 'fAIExteriorSpectatorDistance''   aiformulas.cpp:446
namespace f4m_1429dcfe0 {
// src: PC_PDB_2019 0x1429dcfe0: fAIExteriorSpectatorDistance. One definition, two functions: its dynamic initializer 0x1429dcfe0 and its atexit
// destructor 0x142b72350.
SettingT<GameSettingCollection> fAIExteriorSpectatorDistance("fAIExteriorSpectatorDistance", 450.0f);
}   // namespace f4m_1429dcfe0

// @f4 0x1429dd040
// `dynamic initializer for 'fAIFindBedChairsDistance''   aiformulas.cpp:303
namespace f4m_1429dd050 {
// src: PC_PDB_2019 0x1429dd050: fAIFindBedChairsDistance. One definition, two functions: its dynamic initializer 0x1429dd050 and its atexit
// destructor 0x142b72390.
SettingT<GameSettingCollection> fAIFindBedChairsDistance("fAIFindBedChairsDistance", 8000.0f);
}   // namespace f4m_1429dd050

// @f4 0x1429dd0b0
// `dynamic initializer for 'fAIForceGreetingTimer''   aiformulas.cpp:421
namespace f4m_1429dd0c0 {
// src: PC_PDB_2019 0x1429dd0c0: fAIForceGreetingTimer. One definition, two functions: its dynamic initializer 0x1429dd0c0 and its atexit
// destructor 0x142b723d0.
SettingT<GameSettingCollection> fAIForceGreetingTimer("fAIForceGreetingTimer", 3.0f);
}   // namespace f4m_1429dd0c0

// @f4 0x1429dd120
// `dynamic initializer for 'fAIFurnitureDestinationRadius''   aiformulas.cpp:322
namespace f4m_1429dd130 {
// src: PC_PDB_2019 0x1429dd130: fAIFurnitureDestinationRadius. One definition, two functions: its dynamic initializer 0x1429dd130 and its atexit
// destructor 0x142b72410.
SettingT<GameSettingCollection> fAIFurnitureDestinationRadius("fAIFurnitureDestinationRadius", 25.0f);
}   // namespace f4m_1429dd130

// @f4 0x1429dd190
// `dynamic initializer for 'fAIGreetingTimer''   aiformulas.cpp:420
namespace f4m_1429dd1a0 {
// src: PC_PDB_2019 0x1429dd1a0: fAIGreetingTimer. One definition, two functions: its dynamic initializer 0x1429dd1a0 and its atexit
// destructor 0x142b72450.
SettingT<GameSettingCollection> fAIGreetingTimer("fAIGreetingTimer", 20.0f);
}   // namespace f4m_1429dd1a0

// @f4 0x1429dd200
// `dynamic initializer for 'fAIHeadTrackDialogueOffsetRandomValue''   aiformulas.cpp:437
namespace f4m_1429dd210 {
// src: PC_PDB_2019 0x1429dd210: fAIHeadTrackDialogueOffsetRandomValue. One definition, two functions: its dynamic initializer 0x1429dd210 and its atexit
// destructor 0x142b72490.
SettingT<GameSettingCollection> fAIHeadTrackDialogueOffsetRandomValue("fAIHeadTrackDialogueOffsetRandomValue", 30.0f);
}   // namespace f4m_1429dd210

// @f4 0x1429dd270
// `dynamic initializer for 'fAIHeadTrackDialoguePickNewOffsetTimer''   aiformulas.cpp:433
namespace f4m_1429dd280 {
// src: PC_PDB_2019 0x1429dd280: fAIHeadTrackDialoguePickNewOffsetTimer. One definition, two functions: its dynamic initializer 0x1429dd280 and its atexit
// destructor 0x142b724d0.
SettingT<GameSettingCollection> fAIHeadTrackDialoguePickNewOffsetTimer("fAIHeadTrackDialoguePickNewOffsetTimer", 5.0f);
}   // namespace f4m_1429dd280

// @f4 0x1429dd2e0
// `dynamic initializer for 'fAIHeadTrackDialogueResetPositionTimer''   aiformulas.cpp:434
namespace f4m_1429dd2f0 {
// src: PC_PDB_2019 0x1429dd2f0: fAIHeadTrackDialogueResetPositionTimer. One definition, two functions: its dynamic initializer 0x1429dd2f0 and its atexit
// destructor 0x142b72510.
SettingT<GameSettingCollection> fAIHeadTrackDialogueResetPositionTimer("fAIHeadTrackDialogueResetPositionTimer", 10.0f);
}   // namespace f4m_1429dd2f0

// @f4 0x1429dd350
// `dynamic initializer for 'fAIHeadTrackDialogueStayInOffsetMax''   aiformulas.cpp:436
namespace f4m_1429dd360 {
// src: PC_PDB_2019 0x1429dd360: fAIHeadTrackDialogueStayInOffsetMax. One definition, two functions: its dynamic initializer 0x1429dd360 and its atexit
// destructor 0x142b72550.
SettingT<GameSettingCollection> fAIHeadTrackDialogueStayInOffsetMax("fAIHeadTrackDialogueStayInOffsetMax", 4.0f);
}   // namespace f4m_1429dd360

// @f4 0x1429dd3c0
// `dynamic initializer for 'fAIHeadTrackDialogueStayInOffsetMin''   aiformulas.cpp:435
namespace f4m_1429dd3d0 {
// src: PC_PDB_2019 0x1429dd3d0: fAIHeadTrackDialogueStayInOffsetMin. One definition, two functions: its dynamic initializer 0x1429dd3d0 and its atexit
// destructor 0x142b72590.
SettingT<GameSettingCollection> fAIHeadTrackDialogueStayInOffsetMin("fAIHeadTrackDialogueStayInOffsetMin", 1.0f);
}   // namespace f4m_1429dd3d0

// @f4 0x1429dd430
// `dynamic initializer for 'fAIHeadTrackOffsetRandomValueMax''   aiformulas.cpp:431
namespace f4m_1429dd440 {
// src: PC_PDB_2019 0x1429dd440: fAIHeadTrackOffsetRandomValueMax. One definition, two functions: its dynamic initializer 0x1429dd440 and its atexit
// destructor 0x142b725d0.
SettingT<GameSettingCollection> fAIHeadTrackOffsetRandomValueMax("fAIHeadTrackOffsetRandomValueMax", 60.0f);
}   // namespace f4m_1429dd440

// @f4 0x1429dd4a0
// `dynamic initializer for 'fAIHeadTrackOffsetRandomValueMin''   aiformulas.cpp:430
namespace f4m_1429dd4b0 {
// src: PC_PDB_2019 0x1429dd4b0: fAIHeadTrackOffsetRandomValueMin. One definition, two functions: its dynamic initializer 0x1429dd4b0 and its atexit
// destructor 0x142b72610.
SettingT<GameSettingCollection> fAIHeadTrackOffsetRandomValueMin("fAIHeadTrackOffsetRandomValueMin", 30.0f);
}   // namespace f4m_1429dd4b0

// @f4 0x1429dd510
// `dynamic initializer for 'fAIHeadTrackPickNewOffsetTimer''   aiformulas.cpp:426
namespace f4m_1429dd520 {
// src: PC_PDB_2019 0x1429dd520: fAIHeadTrackPickNewOffsetTimer. One definition, two functions: its dynamic initializer 0x1429dd520 and its atexit
// destructor 0x142b72650.
SettingT<GameSettingCollection> fAIHeadTrackPickNewOffsetTimer("fAIHeadTrackPickNewOffsetTimer", 2.0f);
}   // namespace f4m_1429dd520

// @f4 0x1429dd580
// `dynamic initializer for 'fAIHeadTrackResetPositionTimer''   aiformulas.cpp:427
namespace f4m_1429dd590 {
// src: PC_PDB_2019 0x1429dd590: fAIHeadTrackResetPositionTimer. One definition, two functions: its dynamic initializer 0x1429dd590 and its atexit
// destructor 0x142b72690.
SettingT<GameSettingCollection> fAIHeadTrackResetPositionTimer("fAIHeadTrackResetPositionTimer", 10.0f);
}   // namespace f4m_1429dd590

// @f4 0x1429dd5f0
// `dynamic initializer for 'fAIHeadTrackStayInOffsetMax''   aiformulas.cpp:429
namespace f4m_1429dd600 {
// src: PC_PDB_2019 0x1429dd600: fAIHeadTrackStayInOffsetMax. One definition, two functions: its dynamic initializer 0x1429dd600 and its atexit
// destructor 0x142b726d0.
SettingT<GameSettingCollection> fAIHeadTrackStayInOffsetMax("fAIHeadTrackStayInOffsetMax", 6.0f);
}   // namespace f4m_1429dd600

// @f4 0x1429dd660
// `dynamic initializer for 'fAIHeadTrackStayInOffsetMin''   aiformulas.cpp:428
namespace f4m_1429dd670 {
// src: PC_PDB_2019 0x1429dd670: fAIHeadTrackStayInOffsetMin. One definition, two functions: its dynamic initializer 0x1429dd670 and its atexit
// destructor 0x142b72710.
SettingT<GameSettingCollection> fAIHeadTrackStayInOffsetMin("fAIHeadTrackStayInOffsetMin", 3.0f);
}   // namespace f4m_1429dd670

// @f4 0x1429dd6d0
// `dynamic initializer for 'fAIHelloTimer''   aiformulas.cpp:465
namespace f4m_1429dd6e0 {
// src: PC_PDB_2019 0x1429dd6e0: fAIHelloTimer. One definition, two functions: its dynamic initializer 0x1429dd6e0 and its atexit
// destructor 0x142b72750.
SettingT<GameSettingCollection> fAIHelloTimer("fAIHelloTimer", 5.0f);
}   // namespace f4m_1429dd6e0

// @f4 0x1429dd740
// `dynamic initializer for 'fAIHoldDefaultHeadTrackTimer''   aiformulas.cpp:424
namespace f4m_1429dd750 {
// src: PC_PDB_2019 0x1429dd750: fAIHoldDefaultHeadTrackTimer. One definition, two functions: its dynamic initializer 0x1429dd750 and its atexit
// destructor 0x142b72790.
SettingT<GameSettingCollection> fAIHoldDefaultHeadTrackTimer("fAIHoldDefaultHeadTrackTimer", 5.0f);
}   // namespace f4m_1429dd750

// @f4 0x1429dd7b0
// `dynamic initializer for 'fAIHorseSearchDistance''   aiformulas.cpp:709
namespace f4m_1429dd7c0 {
// src: PC_PDB_2019 0x1429dd7c0: fAIHorseSearchDistance. One definition, two functions: its dynamic initializer 0x1429dd7c0 and its atexit
// destructor 0x142b727d0.
SettingT<GameSettingCollection> fAIHorseSearchDistance("fAIHorseSearchDistance", 3000.0f);
}   // namespace f4m_1429dd7c0

// @f4 0x1429dd820
// `dynamic initializer for 'fAIIdleAnimationDistance''   aiformulas.cpp:527
namespace f4m_1429dd830 {
// src: PC_PDB_2019 0x1429dd830: fAIIdleAnimationDistance. One definition, two functions: its dynamic initializer 0x1429dd830 and its atexit
// destructor 0x142b72810.
SettingT<GameSettingCollection> fAIIdleAnimationDistance("fAIIdleAnimationDistance", 2000.0f);
}   // namespace f4m_1429dd830

// @f4 0x1429dd890
// `dynamic initializer for 'fAIIdleAnimationLargeCreatureDistanceMult''   aiformulas.cpp:528
namespace f4m_1429dd8a0 {
// src: PC_PDB_2019 0x1429dd8a0: fAIIdleAnimationLargeCreatureDistanceMult. One definition, two functions: its dynamic initializer 0x1429dd8a0 and its atexit
// destructor 0x142b72850.
SettingT<GameSettingCollection> fAIIdleAnimationLargeCreatureDistanceMult("fAIIdleAnimationLargeCreatureDistanceMult", 3.0f);
}   // namespace f4m_1429dd8a0

// @f4 0x1429dd900
// `dynamic initializer for 'fAIIdleChatterDistance''   aiformulas.cpp:419
namespace f4m_1429dd910 {
// src: PC_PDB_2019 0x1429dd910: fAIIdleChatterDistance. One definition, two functions: its dynamic initializer 0x1429dd910 and its atexit
// destructor 0x142b72890.
SettingT<GameSettingCollection> fAIIdleChatterDistance("fAIIdleChatterDistance", 1000.0f);
}   // namespace f4m_1429dd910

// @f4 0x1429dd970
// `dynamic initializer for 'fAIIdleWaitTime''   aiformulas.cpp:354
namespace f4m_1429dd980 {
// src: PC_PDB_2019 0x1429dd980: fAIIdleWaitTime. One definition, two functions: its dynamic initializer 0x1429dd980 and its atexit
// destructor 0x142b728d0.
SettingT<GameSettingCollection> fAIIdleWaitTime("fAIIdleWaitTime", 1.0f);
}   // namespace f4m_1429dd980

// @f4 0x1429dd9e0
// `dynamic initializer for 'fAIIdleWaitTimeComplexScene''   aiformulas.cpp:355
namespace f4m_1429dd9f0 {
// src: PC_PDB_2019 0x1429dd9f0: fAIIdleWaitTimeComplexScene. One definition, two functions: its dynamic initializer 0x1429dd9f0 and its atexit
// destructor 0x142b72910.
SettingT<GameSettingCollection> fAIIdleWaitTimeComplexScene("fAIIdleWaitTimeComplexScene", 3.0f);
}   // namespace f4m_1429dd9f0

// @f4 0x1429dda50
// `dynamic initializer for 'fAIInDialogueCameraPlayerDistanceEntry''   aiformulas.cpp:471
namespace f4m_1429dda60 {
// src: PC_PDB_2019 0x1429dda60: fAIInDialogueCameraPlayerDistanceEntry. One definition, two functions: its dynamic initializer 0x1429dda60 and its atexit
// destructor 0x142b72950.
SettingT<GameSettingCollection> fAIInDialogueCameraPlayerDistanceEntry("fAIInDialogueCameraPlayerDistanceEntry", 250.0f);
}   // namespace f4m_1429dda60

// @f4 0x1429ddac0
// `dynamic initializer for 'fAIInDialogueCameraPlayerDistanceExit''   aiformulas.cpp:472
namespace f4m_1429ddad0 {
// src: PC_PDB_2019 0x1429ddad0: fAIInDialogueCameraPlayerDistanceExit. One definition, two functions: its dynamic initializer 0x1429ddad0 and its atexit
// destructor 0x142b72990.
SettingT<GameSettingCollection> fAIInDialogueCameraPlayerDistanceExit("fAIInDialogueCameraPlayerDistanceExit", 300.0f);
}   // namespace f4m_1429ddad0

// @f4 0x1429ddb30
// `dynamic initializer for 'fAIInDialogueModeSlowDownPlayerDistance''   aiformulas.cpp:473
namespace f4m_1429ddb40 {
// src: PC_PDB_2019 0x1429ddb40: fAIInDialogueModeSlowDownPlayerDistance. One definition, two functions: its dynamic initializer 0x1429ddb40 and its atexit
// destructor 0x142b729d0.
SettingT<GameSettingCollection> fAIInDialogueModeSlowDownPlayerDistance("fAIInDialogueModeSlowDownPlayerDistance", 190.0f);
}   // namespace f4m_1429ddb40

// @f4 0x1429ddba0
// `dynamic initializer for 'fAIInDialogueModeWithPlayerDistance''   aiformulas.cpp:470
namespace f4m_1429ddbb0 {
// src: PC_PDB_2019 0x1429ddbb0: fAIInDialogueModeWithPlayerDistance. One definition, two functions: its dynamic initializer 0x1429ddbb0 and its atexit
// destructor 0x142b72a10.
SettingT<GameSettingCollection> fAIInDialogueModeWithPlayerDistance("fAIInDialogueModeWithPlayerDistance", 250.0f);
}   // namespace f4m_1429ddbb0

// @f4 0x1429ddc10
// `dynamic initializer for 'fAIInDialogueModewithPlayerTimer''   aiformulas.cpp:468
namespace f4m_1429ddc20 {
// src: PC_PDB_2019 0x1429ddc20: fAIInDialogueModewithPlayerTimer. One definition, two functions: its dynamic initializer 0x1429ddc20 and its atexit
// destructor 0x142b72a50.
SettingT<GameSettingCollection> fAIInDialogueModewithPlayerTimer("fAIInDialogueModewithPlayerTimer", 30.0f);
}   // namespace f4m_1429ddc20

// @f4 0x1429ddc80
// `dynamic initializer for 'fAIInspectCommandTimer''   aiformulas.cpp:346
namespace f4m_1429ddc90 {
// src: PC_PDB_2019 0x1429ddc90: fAIInspectCommandTimer. One definition, two functions: its dynamic initializer 0x1429ddc90 and its atexit
// destructor 0x142b72a90.
SettingT<GameSettingCollection> fAIInspectCommandTimer("fAIInspectCommandTimer", 5.0f);
}   // namespace f4m_1429ddc90

// @f4 0x1429ddcf0
// `dynamic initializer for 'fAIInteriorHeadTrackMult''   aiformulas.cpp:417
namespace f4m_1429ddd00 {
// src: PC_PDB_2019 0x1429ddd00: fAIInteriorHeadTrackMult. One definition, two functions: its dynamic initializer 0x1429ddd00 and its atexit
// destructor 0x142b72ad0.
SettingT<GameSettingCollection> fAIInteriorHeadTrackMult("fAIInteriorHeadTrackMult", 0.5f);
}   // namespace f4m_1429ddd00

// @f4 0x1429ddd60
// `dynamic initializer for 'fAIInteriorSpectatorDetection''   aiformulas.cpp:447
namespace f4m_1429ddd70 {
// src: PC_PDB_2019 0x1429ddd70: fAIInteriorSpectatorDetection. One definition, two functions: its dynamic initializer 0x1429ddd70 and its atexit
// destructor 0x142b72b10.
SettingT<GameSettingCollection> fAIInteriorSpectatorDetection("fAIInteriorSpectatorDetection", 600.0f);
}   // namespace f4m_1429ddd70

// @f4 0x1429dddd0
// `dynamic initializer for 'fAIInteriorSpectatorDistance''   aiformulas.cpp:448
namespace f4m_1429ddde0 {
// src: PC_PDB_2019 0x1429ddde0: fAIInteriorSpectatorDistance. One definition, two functions: its dynamic initializer 0x1429ddde0 and its atexit
// destructor 0x142b72b50.
SettingT<GameSettingCollection> fAIInteriorSpectatorDistance("fAIInteriorSpectatorDistance", 200.0f);
}   // namespace f4m_1429ddde0

// @f4 0x1429dde40
// `dynamic initializer for 'fAILockDoorsSeenRecentlySeconds''   aiformulas.cpp:459
namespace f4m_1429dde50 {
// src: PC_PDB_2019 0x1429dde50: fAILockDoorsSeenRecentlySeconds. One definition, two functions: its dynamic initializer 0x1429dde50 and its atexit
// destructor 0x142b72b90.
SettingT<GameSettingCollection> fAILockDoorsSeenRecentlySeconds("fAILockDoorsSeenRecentlySeconds", 5.0f);
}   // namespace f4m_1429dde50

// @f4 0x1429ddeb0
// `dynamic initializer for 'fAIMarkerDestinationRadius''   aiformulas.cpp:323
namespace f4m_1429ddec0 {
// src: PC_PDB_2019 0x1429ddec0: fAIMarkerDestinationRadius. One definition, two functions: its dynamic initializer 0x1429ddec0 and its atexit
// destructor 0x142b72bd0.
SettingT<GameSettingCollection> fAIMarkerDestinationRadius("fAIMarkerDestinationRadius", 25.0f);
}   // namespace f4m_1429ddec0

// @f4 0x1429ddf20
// `dynamic initializer for 'fAIMaxAngleRangeMovingToStartSceneDialogue''   aiformulas.cpp:411
namespace f4m_1429ddf30 {
// src: PC_PDB_2019 0x1429ddf30: fAIMaxAngleRangeMovingToStartSceneDialogue. One definition, two functions: its dynamic initializer 0x1429ddf30 and its atexit
// destructor 0x142b72c10.
SettingT<GameSettingCollection> fAIMaxAngleRangeMovingToStartSceneDialogue("fAIMaxAngleRangeMovingToStartSceneDialogue", 80.0f);
}   // namespace f4m_1429ddf30

// @f4 0x1429ddf90
// `dynamic initializer for 'fAIMaxAngleRangeToStartSceneDialogue''   aiformulas.cpp:410
namespace f4m_1429ddfa0 {
// src: PC_PDB_2019 0x1429ddfa0: fAIMaxAngleRangeToStartSceneDialogue. One definition, two functions: its dynamic initializer 0x1429ddfa0 and its atexit
// destructor 0x142b72c50.
SettingT<GameSettingCollection> fAIMaxAngleRangeToStartSceneDialogue("fAIMinAngleRangeToStartSceneDialogue", 10.0f);
}   // namespace f4m_1429ddfa0

// @f4 0x1429de000
// `dynamic initializer for 'fAIMaxHeadTrackDistance''   aiformulas.cpp:406
namespace f4m_1429de010 {
// src: PC_PDB_2019 0x1429de010: fAIMaxHeadTrackDistance. One definition, two functions: its dynamic initializer 0x1429de010 and its atexit
// destructor 0x142b72c90.
SettingT<GameSettingCollection> fAIMaxHeadTrackDistance("fAIMaxHeadTrackDistance", 400.0f);
}   // namespace f4m_1429de010

// @f4 0x1429de070
// `dynamic initializer for 'fAIMaxHeadTrackDistanceFar''   aiformulas.cpp:407
namespace f4m_1429de080 {
// src: PC_PDB_2019 0x1429de080: fAIMaxHeadTrackDistanceFar. One definition, two functions: its dynamic initializer 0x1429de080 and its atexit
// destructor 0x142b72cd0.
SettingT<GameSettingCollection> fAIMaxHeadTrackDistanceFar("fAIMaxHeadTrackDistanceFar", 3000.0f);
}   // namespace f4m_1429de080

// @f4 0x1429de0e0
// `dynamic initializer for 'fAIMaxHeadTrackDistanceFromPC''   aiformulas.cpp:405
namespace f4m_1429de0f0 {
// src: PC_PDB_2019 0x1429de0f0: fAIMaxHeadTrackDistanceFromPC. One definition, two functions: its dynamic initializer 0x1429de0f0 and its atexit
// destructor 0x142b72d10.
SettingT<GameSettingCollection> fAIMaxHeadTrackDistanceFromPC("fAIMaxHeadTrackDistanceFromPC", 2000.0f);
}   // namespace f4m_1429de0f0

// @f4 0x1429de150
// `dynamic initializer for 'fAIMaxHeadTrackDistanceWhileMoving''   aiformulas.cpp:413
namespace f4m_1429de160 {
// src: PC_PDB_2019 0x1429de160: fAIMaxHeadTrackDistanceWhileMoving. One definition, two functions: its dynamic initializer 0x1429de160 and its atexit
// destructor 0x142b72d50.
SettingT<GameSettingCollection> fAIMaxHeadTrackDistanceWhileMoving("fAIMaxHeadTrackDistanceWhileMoving", 250.0f);
}   // namespace f4m_1429de160

// @f4 0x1429de1c0
// `dynamic initializer for 'fAIMaxLargeCreatureHeadTrackDistance''   aiformulas.cpp:409
namespace f4m_1429de1d0 {
// src: PC_PDB_2019 0x1429de1d0: fAIMaxLargeCreatureHeadTrackDistance. One definition, two functions: its dynamic initializer 0x1429de1d0 and its atexit
// destructor 0x142b72d90.
SettingT<GameSettingCollection> fAIMaxLargeCreatureHeadTrackDistance("fAIMaxLargeCreatureHeadTrackDistance", 12000.0f);
}   // namespace f4m_1429de1d0

// @f4 0x1429de230
// `dynamic initializer for 'fAIMaxRangeOverrideMod''   aiformulas.cpp:344
namespace f4m_1429de240 {
// src: PC_PDB_2019 0x1429de240: fAIMaxRangeOverrideMod. One definition, two functions: its dynamic initializer 0x1429de240 and its atexit
// destructor 0x142b72dd0.
SettingT<GameSettingCollection> fAIMaxRangeOverrideMod("fAIMaxRangeOverrideMod", 2.0f);
}   // namespace f4m_1429de240

// @f4 0x1429de2a0
// `dynamic initializer for 'fAIMaxWanderTime''   aiformulas.cpp:351
namespace f4m_1429de2b0 {
// src: PC_PDB_2019 0x1429de2b0: fAIMaxWanderTime. One definition, two functions: its dynamic initializer 0x1429de2b0 and its atexit
// destructor 0x142b72e10.
SettingT<GameSettingCollection> fAIMaxWanderTime("fAIMaxWanderTime", 100.0f);
}   // namespace f4m_1429de2b0

// @f4 0x1429de310
// `dynamic initializer for 'fAIMinGreetingDistance''   aiformulas.cpp:418
namespace f4m_1429de320 {
// src: PC_PDB_2019 0x1429de320: fAIMinGreetingDistance. One definition, two functions: its dynamic initializer 0x1429de320 and its atexit
// destructor 0x142b72e50.
SettingT<GameSettingCollection> fAIMinGreetingDistance("fAIMinGreetingDistance", 150.0f);
}   // namespace f4m_1429de320

// @f4 0x1429de380
// `dynamic initializer for 'fAIMinLocationHeight''   aiformulas.cpp:457
namespace f4m_1429de390 {
// src: PC_PDB_2019 0x1429de390: fAIMinLocationHeight. One definition, two functions: its dynamic initializer 0x1429de390 and its atexit
// destructor 0x142b72e90.
SettingT<GameSettingCollection> fAIMinLocationHeight("fAIMinLocationHeight", 100.0f);
}   // namespace f4m_1429de390

// @f4 0x1429de3f0
// `dynamic initializer for 'fAIMinRangeOverrideMod''   aiformulas.cpp:343
namespace f4m_1429de400 {
// src: PC_PDB_2019 0x1429de400: fAIMinRangeOverrideMod. One definition, two functions: its dynamic initializer 0x1429de400 and its atexit
// destructor 0x142b72ed0.
SettingT<GameSettingCollection> fAIMinRangeOverrideMod("fAIMinRangeOverrideMod", 0.5f);
}   // namespace f4m_1429de400

// @f4 0x1429de460
// `dynamic initializer for 'fAIMoveCommandTimer''   aiformulas.cpp:345
namespace f4m_1429de470 {
// src: PC_PDB_2019 0x1429de470: fAIMoveCommandTimer. One definition, two functions: its dynamic initializer 0x1429de470 and its atexit
// destructor 0x142b72f10.
SettingT<GameSettingCollection> fAIMoveCommandTimer("fAIMoveCommandTimer", 20.0f);
}   // namespace f4m_1429de470

// @f4 0x1429de4d0
// `dynamic initializer for 'fAIMoveDistanceToRecalcFollowPath''   aiformulas.cpp:393
namespace f4m_1429de4e0 {
// src: PC_PDB_2019 0x1429de4e0: fAIMoveDistanceToRecalcFollowPath. One definition, two functions: its dynamic initializer 0x1429de4e0 and its atexit
// destructor 0x142b72f50.
SettingT<GameSettingCollection> fAIMoveDistanceToRecalcFollowPath("fAIMoveDistanceToRecalcFollowPath", 300.0f);
}   // namespace f4m_1429de4e0

// @f4 0x1429de540
// `dynamic initializer for 'fAIMoveDistanceToRecalcTravelPath''   aiformulas.cpp:391
namespace f4m_1429de550 {
// src: PC_PDB_2019 0x1429de550: fAIMoveDistanceToRecalcTravelPath. One definition, two functions: its dynamic initializer 0x1429de550 and its atexit
// destructor 0x142b72f90.
SettingT<GameSettingCollection> fAIMoveDistanceToRecalcTravelPath("fAIMoveDistanceToRecalcTravelPath", 300.0f);
}   // namespace f4m_1429de550

// @f4 0x1429de5b0
// `dynamic initializer for 'fAIMoveDistanceToRecalcTravelToActor''   aiformulas.cpp:390
namespace f4m_1429de5c0 {
// src: PC_PDB_2019 0x1429de5c0: fAIMoveDistanceToRecalcTravelToActor. One definition, two functions: its dynamic initializer 0x1429de5c0 and its atexit
// destructor 0x142b72fd0.
SettingT<GameSettingCollection> fAIMoveDistanceToRecalcTravelToActor("fAIMoveDistanceToRecalcTravelToActor", 100.0f);
}   // namespace f4m_1429de5c0

// @f4 0x1429de620
// `dynamic initializer for 'fAIPatrolHysteresisWidth''   aiformulas.cpp:706
namespace f4m_1429de630 {
// src: PC_PDB_2019 0x1429de630: fAIPatrolHysteresisWidth. One definition, two functions: its dynamic initializer 0x1429de630 and its atexit
// destructor 0x142b73010.
SettingT<GameSettingCollection> fAIPatrolHysteresisWidth("fAIPatrolHysteresisWidth", 25.0f);
}   // namespace f4m_1429de630

// @f4 0x1429de690
// `dynamic initializer for 'fAIPatrolMinSecondsAtNormalFurniture''   aiformulas.cpp:707
namespace f4m_1429de6a0 {
// src: PC_PDB_2019 0x1429de6a0: fAIPatrolMinSecondsAtNormalFurniture. One definition, two functions: its dynamic initializer 0x1429de6a0 and its atexit
// destructor 0x142b73050.
SettingT<GameSettingCollection> fAIPatrolMinSecondsAtNormalFurniture("fAIPatrolMinSecondsAtNormalFurniture", 0.0f);
}   // namespace f4m_1429de6a0

// @f4 0x1429de700
// `dynamic initializer for 'fAIPercentPCapSpokenRunEndResult''   aiformulas.cpp:340
namespace f4m_1429de710 {
// src: PC_PDB_2019 0x1429de710: fAIPercentPCapSpokenRunEndResult. One definition, two functions: its dynamic initializer 0x1429de710 and its atexit
// destructor 0x142b73090.
SettingT<GameSettingCollection> fAIPercentPCapSpokenRunEndResult("fAIPercentPCapSpokenRunEndResult", 0.3f);
}   // namespace f4m_1429de710

// @f4 0x1429de770
// `dynamic initializer for 'fAIPercentSpokenRunEndResult''   aiformulas.cpp:339
namespace f4m_1429de780 {
// src: PC_PDB_2019 0x1429de780: fAIPercentSpokenRunEndResult. One definition, two functions: its dynamic initializer 0x1429de780 and its atexit
// destructor 0x142b730d0.
SettingT<GameSettingCollection> fAIPercentSpokenRunEndResult("fAIPercentSpokenRunEndResult", 0.3f);
}   // namespace f4m_1429de780

// @f4 0x1429de7e0
// `dynamic initializer for 'fAIPercentSpokenRunStartSceneEnd''   aiformulas.cpp:341
namespace f4m_1429de7f0 {
// src: PC_PDB_2019 0x1429de7f0: fAIPercentSpokenRunStartSceneEnd. One definition, two functions: its dynamic initializer 0x1429de7f0 and its atexit
// destructor 0x142b73110.
SettingT<GameSettingCollection> fAIPercentSpokenRunStartSceneEnd("fAIPercentSpokenRunStartSceneEnd", 0.5f);
}   // namespace f4m_1429de7f0

// @f4 0x1429de850
// `dynamic initializer for 'fAIPercentVoicePlayListenIdle''   aiformulas.cpp:469
namespace f4m_1429de860 {
// src: PC_PDB_2019 0x1429de860: fAIPercentVoicePlayListenIdle. One definition, two functions: its dynamic initializer 0x1429de860 and its atexit
// destructor 0x142b73150.
SettingT<GameSettingCollection> fAIPercentVoicePlayListenIdle("fAIPercentVoicePlayListenIdle", 70.0f);
}   // namespace f4m_1429de860

// @f4 0x1429de8c0
// `dynamic initializer for 'fAIPursueDistanceLineOfSight''   aiformulas.cpp:394
namespace f4m_1429de8d0 {
// src: PC_PDB_2019 0x1429de8d0: fAIPursueDistanceLineOfSight. One definition, two functions: its dynamic initializer 0x1429de8d0 and its atexit
// destructor 0x142b73190.
SettingT<GameSettingCollection> fAIPursueDistanceLineOfSight("fAIPursueDistanceLineOfSight", 2500.0f);
}   // namespace f4m_1429de8d0

// @f4 0x1429de930
// `dynamic initializer for 'fAIRandomChancePlayerInterrupt''   aiformulas.cpp:477
namespace f4m_1429de940 {
// src: PC_PDB_2019 0x1429de940: fAIRandomChancePlayerInterrupt. One definition, two functions: its dynamic initializer 0x1429de940 and its atexit
// destructor 0x142b731d0.
SettingT<GameSettingCollection> fAIRandomChancePlayerInterrupt("fAIRandomChancePlayerInterrupt", 100.0f);
}   // namespace f4m_1429de940

// @f4 0x1429de9a0
// `dynamic initializer for 'fAIRandomizeInitialLocationMinRadius''   aiformulas.cpp:392
namespace f4m_1429de9b0 {
// src: PC_PDB_2019 0x1429de9b0: fAIRandomizeInitialLocationMinRadius. One definition, two functions: its dynamic initializer 0x1429de9b0 and its atexit
// destructor 0x142b73210.
SettingT<GameSettingCollection> fAIRandomizeInitialLocationMinRadius("fAIRandomizeInitialLocationMinRadius", 200.0f);
}   // namespace f4m_1429de9b0

// @f4 0x1429dea10
// `dynamic initializer for 'fAIRangeLineFormationSpacing''   aiformulas.cpp:729
namespace f4m_1429dea20 {
// src: PC_PDB_2019 0x1429dea20: fAIRangeLineFormationSpacing. One definition, two functions: its dynamic initializer 0x1429dea20 and its atexit
// destructor 0x142b73250.
SettingT<GameSettingCollection> fAIRangeLineFormationSpacing("fAIRangeLineFormationSpacing", 50.0f);
}   // namespace f4m_1429dea20

// @f4 0x1429dea80
// `dynamic initializer for 'fAIRangeMinOffScreenRangingSpeed''   aiformulas.cpp:728
namespace f4m_1429dea90 {
// src: PC_PDB_2019 0x1429dea90: fAIRangeMinOffScreenRangingSpeed. One definition, two functions: its dynamic initializer 0x1429dea90 and its atexit
// destructor 0x142b73290.
SettingT<GameSettingCollection> fAIRangeMinOffScreenRangingSpeed("fAIRangeMinOffScreenRangingSpeed", 2.5f);
}   // namespace f4m_1429dea90

// @f4 0x1429deaf0
// `dynamic initializer for 'fAIRangeSideSwitchCooldown''   aiformulas.cpp:726
namespace f4m_1429deb00 {
// src: PC_PDB_2019 0x1429deb00: fAIRangeSideSwitchCooldown. One definition, two functions: its dynamic initializer 0x1429deb00 and its atexit
// destructor 0x142b732d0.
SettingT<GameSettingCollection> fAIRangeSideSwitchCooldown("fAIRangeSideSwitchCooldown", 5.0f);
}   // namespace f4m_1429deb00

// @f4 0x1429deb60
// `dynamic initializer for 'fAIRangeStartIdlingCooldown''   aiformulas.cpp:727
namespace f4m_1429deb70 {
// src: PC_PDB_2019 0x1429deb70: fAIRangeStartIdlingCooldown. One definition, two functions: its dynamic initializer 0x1429deb70 and its atexit
// destructor 0x142b73310.
SettingT<GameSettingCollection> fAIRangeStartIdlingCooldown("fAIRangeStartIdlingCooldown", 15.0f);
}   // namespace f4m_1429deb70

// @f4 0x1429debd0
// `dynamic initializer for 'fAIRangeWaypointVelocityFactor''   aiformulas.cpp:730
namespace f4m_1429debe0 {
// src: PC_PDB_2019 0x1429debe0: fAIRangeWaypointVelocityFactor. One definition, two functions: its dynamic initializer 0x1429debe0 and its atexit
// destructor 0x142b73350.
SettingT<GameSettingCollection> fAIRangeWaypointVelocityFactor("fAIRangeWaypointVelocityFactor", 2.0f);
}   // namespace f4m_1429debe0

// @f4 0x1429dec40
// `dynamic initializer for 'fAIReturnFaceTimer''   aiformulas.cpp:320
namespace f4m_1429dec50 {
// src: PC_PDB_2019 0x1429dec50: fAIReturnFaceTimer. One definition, two functions: its dynamic initializer 0x1429dec50 and its atexit
// destructor 0x142b73390.
SettingT<GameSettingCollection> fAIReturnFaceTimer("fAIReturnFaceTimer", 20.0f);
}   // namespace f4m_1429dec50

// @f4 0x1429decb0
// `dynamic initializer for 'fAIRevertToScriptTracking''   aiformulas.cpp:717
namespace f4m_1429decc0 {
// src: PC_PDB_2019 0x1429decc0: fAIRevertToScriptTracking. One definition, two functions: its dynamic initializer 0x1429decc0 and its atexit
// destructor 0x142b733d0.
SettingT<GameSettingCollection> fAIRevertToScriptTracking("fAIRevertToScriptTracking", -3.0f);
}   // namespace f4m_1429decc0

// @f4 0x1429ded20
// `dynamic initializer for 'fAIShoutMinAimSeconds''   aiformulas.cpp:534
namespace f4m_1429ded30 {
// src: PC_PDB_2019 0x1429ded30: fAIShoutMinAimSeconds. One definition, two functions: its dynamic initializer 0x1429ded30 and its atexit
// destructor 0x142b73410.
SettingT<GameSettingCollection> fAIShoutMinAimSeconds("fAIShoutMinAimSeconds", 2.0f);
}   // namespace f4m_1429ded30

// @f4 0x1429ded90
// `dynamic initializer for 'fAIShoutRetryDelaySeconds''   aiformulas.cpp:535
namespace f4m_1429deda0 {
// src: PC_PDB_2019 0x1429deda0: fAIShoutRetryDelaySeconds. One definition, two functions: its dynamic initializer 0x1429deda0 and its atexit
// destructor 0x142b73450.
SettingT<GameSettingCollection> fAIShoutRetryDelaySeconds("fAIShoutRetryDelaySeconds", 4.0f);
}   // namespace f4m_1429deda0

// @f4 0x1429dee00
// `dynamic initializer for 'fAIShoutToleranceDegrees''   aiformulas.cpp:533
namespace f4m_1429dee10 {
// src: PC_PDB_2019 0x1429dee10: fAIShoutToleranceDegrees. One definition, two functions: its dynamic initializer 0x1429dee10 and its atexit
// destructor 0x142b73490.
SettingT<GameSettingCollection> fAIShoutToleranceDegrees("fAIShoutToleranceDegrees", 5.0f);
}   // namespace f4m_1429dee10

// @f4 0x1429dee70
// `dynamic initializer for 'fAISocialRadiusToTriggerConversation''   aiformulas.cpp:304
namespace f4m_1429dee80 {
// src: PC_PDB_2019 0x1429dee80: fAISocialRadiusToTriggerConversation. One definition, two functions: its dynamic initializer 0x1429dee80 and its atexit
// destructor 0x142b734d0.
SettingT<GameSettingCollection> fAISocialRadiusToTriggerConversation("fAISocialRadiusToTriggerConversation", 900.0f);
}   // namespace f4m_1429dee80

// @f4 0x1429deee0
// `dynamic initializer for 'fAISocialRadiusToTriggerConversationInterior''   aiformulas.cpp:305
namespace f4m_1429deef0 {
// src: PC_PDB_2019 0x1429deef0: fAISocialRadiusToTriggerConversationInterior. One definition, two functions: its dynamic initializer 0x1429deef0 and its atexit
// destructor 0x142b73510.
SettingT<GameSettingCollection> fAISocialRadiusToTriggerConversationInterior("fAISocialRadiusToTriggerConversationInterior", 500.0f);
}   // namespace f4m_1429deef0

// @f4 0x1429def50
// `dynamic initializer for 'fAISocialTimerForConversationsMax''   aiformulas.cpp:308
namespace f4m_1429def60 {
// src: PC_PDB_2019 0x1429def60: fAISocialTimerForConversationsMax. One definition, two functions: its dynamic initializer 0x1429def60 and its atexit
// destructor 0x142b73550.
SettingT<GameSettingCollection> fAISocialTimerForConversationsMax("fAISocialTimerForConversationsMax", 30.0f);
}   // namespace f4m_1429def60

// @f4 0x1429defc0
// `dynamic initializer for 'fAISocialTimerForConversationsMin''   aiformulas.cpp:309
namespace f4m_1429defd0 {
// src: PC_PDB_2019 0x1429defd0: fAISocialTimerForConversationsMin. One definition, two functions: its dynamic initializer 0x1429defd0 and its atexit
// destructor 0x142b73590.
SettingT<GameSettingCollection> fAISocialTimerForConversationsMin("fAISocialTimerForConversationsMin", 5.0f);
}   // namespace f4m_1429defd0

// @f4 0x1429df030
// `dynamic initializer for 'fAISocialTimerToWaitForEvent''   aiformulas.cpp:312
namespace f4m_1429df040 {
// src: PC_PDB_2019 0x1429df040: fAISocialTimerToWaitForEvent. One definition, two functions: its dynamic initializer 0x1429df040 and its atexit
// destructor 0x142b735d0.
SettingT<GameSettingCollection> fAISocialTimerToWaitForEvent("fAISocialTimerToWaitForEvent", 20.0f);
}   // namespace f4m_1429df040

// @f4 0x1429df0a0
// `dynamic initializer for 'fAISocialchanceForConversation''   aiformulas.cpp:306
namespace f4m_1429df0b0 {
// src: PC_PDB_2019 0x1429df0b0: fAISocialchanceForConversation. One definition, two functions: its dynamic initializer 0x1429df0b0 and its atexit
// destructor 0x142b73610.
SettingT<GameSettingCollection> fAISocialchanceForConversation("fAISocialchanceForConversation", 60.0f);
}   // namespace f4m_1429df0b0

// @f4 0x1429df110
// `dynamic initializer for 'fAISocialchanceForConversationInterior''   aiformulas.cpp:307
namespace f4m_1429df120 {
// src: PC_PDB_2019 0x1429df120: fAISocialchanceForConversationInterior. One definition, two functions: its dynamic initializer 0x1429df120 and its atexit
// destructor 0x142b73650.
SettingT<GameSettingCollection> fAISocialchanceForConversationInterior("fAISocialchanceForConversationInterior", 25.0f);
}   // namespace f4m_1429df120

// @f4 0x1429df180
// `dynamic initializer for 'fAISpectatorCommentTimer''   aiformulas.cpp:325
namespace f4m_1429df190 {
// src: PC_PDB_2019 0x1429df190: fAISpectatorCommentTimer. One definition, two functions: its dynamic initializer 0x1429df190 and its atexit
// destructor 0x142b73690.
SettingT<GameSettingCollection> fAISpectatorCommentTimer("fAISpectatorCommentTimer", 20.0f);
}   // namespace f4m_1429df190

// @f4 0x1429df1f0
// `dynamic initializer for 'fAISpectatorRememberThreatTimer''   aiformulas.cpp:326
namespace f4m_1429df200 {
// src: PC_PDB_2019 0x1429df200: fAISpectatorRememberThreatTimer. One definition, two functions: its dynamic initializer 0x1429df200 and its atexit
// destructor 0x142b736d0.
SettingT<GameSettingCollection> fAISpectatorRememberThreatTimer("fAISpectatorRememberThreatTimer", 20.0f);
}   // namespace f4m_1429df200

// @f4 0x1429df260
// `dynamic initializer for 'fAISpectatorShutdownDistance''   aiformulas.cpp:327
namespace f4m_1429df270 {
// src: PC_PDB_2019 0x1429df270: fAISpectatorShutdownDistance. One definition, two functions: its dynamic initializer 0x1429df270 and its atexit
// destructor 0x142b73710.
SettingT<GameSettingCollection> fAISpectatorShutdownDistance("fAISpectatorShutdownDistance", 1000.0f);
}   // namespace f4m_1429df270

// @f4 0x1429df2d0
// `dynamic initializer for 'fAISpectatorThreatDistExplosion''   aiformulas.cpp:452
namespace f4m_1429df2e0 {
// src: PC_PDB_2019 0x1429df2e0: fAISpectatorThreatDistExplosion. One definition, two functions: its dynamic initializer 0x1429df2e0 and its atexit
// destructor 0x142b73750.
SettingT<GameSettingCollection> fAISpectatorThreatDistExplosion("fAISpectatorThreatDistExplosion", 512.0f);
}   // namespace f4m_1429df2e0

// @f4 0x1429df340
// `dynamic initializer for 'fAISpectatorThreatDistMelee''   aiformulas.cpp:450
namespace f4m_1429df350 {
// src: PC_PDB_2019 0x1429df350: fAISpectatorThreatDistMelee. One definition, two functions: its dynamic initializer 0x1429df350 and its atexit
// destructor 0x142b73790.
SettingT<GameSettingCollection> fAISpectatorThreatDistMelee("fAISpectatorThreatDistMelee", 512.0f);
}   // namespace f4m_1429df350

// @f4 0x1429df3b0
// `dynamic initializer for 'fAISpectatorThreatDistMine''   aiformulas.cpp:453
namespace f4m_1429df3c0 {
// src: PC_PDB_2019 0x1429df3c0: fAISpectatorThreatDistMine. One definition, two functions: its dynamic initializer 0x1429df3c0 and its atexit
// destructor 0x142b737d0.
SettingT<GameSettingCollection> fAISpectatorThreatDistMine("fAISpectatorThreatDistMine", 256.0f);
}   // namespace f4m_1429df3c0

// @f4 0x1429df420
// `dynamic initializer for 'fAISpectatorThreatDistRanged''   aiformulas.cpp:451
namespace f4m_1429df430 {
// src: PC_PDB_2019 0x1429df430: fAISpectatorThreatDistRanged. One definition, two functions: its dynamic initializer 0x1429df430 and its atexit
// destructor 0x142b73810.
SettingT<GameSettingCollection> fAISpectatorThreatDistRanged("fAISpectatorThreatDistRanged", 256.0f);
}   // namespace f4m_1429df430

// @f4 0x1429df490
// `dynamic initializer for 'fAISpeechChallengeRewardDelay''   aiformulas.cpp:466
namespace f4m_1429df4a0 {
// src: PC_PDB_2019 0x1429df4a0: fAISpeechChallengeRewardDelay. One definition, two functions: its dynamic initializer 0x1429df4a0 and its atexit
// destructor 0x142b73850.
SettingT<GameSettingCollection> fAISpeechChallengeRewardDelay("fAISpeechChallengeRewardDelay", 1.0f);
}   // namespace f4m_1429df4a0

// @f4 0x1429df500
// `dynamic initializer for 'fAIStayAwayHysteresis''   aiformulas.cpp:647
namespace f4m_1429df510 {
// src: PC_PDB_2019 0x1429df510: fAIStayAwayHysteresis. One definition, two functions: its dynamic initializer 0x1429df510 and its atexit
// destructor 0x142b73890.
SettingT<GameSettingCollection> fAIStayAwayHysteresis("fAIStayAwayHysteresis", 25.0f);
}   // namespace f4m_1429df510

// @f4 0x1429df570
// `dynamic initializer for 'fAIStayonScriptHeadtrack''   aiformulas.cpp:718
namespace f4m_1429df580 {
// src: PC_PDB_2019 0x1429df580: fAIStayonScriptHeadtrack. One definition, two functions: its dynamic initializer 0x1429df580 and its atexit
// destructor 0x142b738d0.
SettingT<GameSettingCollection> fAIStayonScriptHeadtrack("fAIStayonScriptHeadtrack", 20.0f);
}   // namespace f4m_1429df580

// @f4 0x1429df5e0
// `dynamic initializer for 'fAISwitchHeadtrackTargetTimerMax''   aiformulas.cpp:318
namespace f4m_1429df5f0 {
// src: PC_PDB_2019 0x1429df5f0: fAISwitchHeadtrackTargetTimerMax. One definition, two functions: its dynamic initializer 0x1429df5f0 and its atexit
// destructor 0x142b73910.
SettingT<GameSettingCollection> fAISwitchHeadtrackTargetTimerMax("fAISwitchHeadtrackTargetTimerMax", 10.0f);
}   // namespace f4m_1429df5f0

// @f4 0x1429df650
// `dynamic initializer for 'fAISwitchHeadtrackTargetTimerMin''   aiformulas.cpp:319
namespace f4m_1429df660 {
// src: PC_PDB_2019 0x1429df660: fAISwitchHeadtrackTargetTimerMin. One definition, two functions: its dynamic initializer 0x1429df660 and its atexit
// destructor 0x142b73950.
SettingT<GameSettingCollection> fAISwitchHeadtrackTargetTimerMin("fAISwitchHeadtrackTargetTimerMin", 2.0f);
}   // namespace f4m_1429df660

// @f4 0x1429df6c0
// `dynamic initializer for 'fAITeammateKeepWeaponDrawnAfterCombatTimer''   aiformulas.cpp:388
namespace f4m_1429df6d0 {
// src: PC_PDB_2019 0x1429df6d0: fAITeammateKeepWeaponDrawnAfterCombatTimer. One definition, two functions: its dynamic initializer 0x1429df6d0 and its atexit
// destructor 0x142b73990.
SettingT<GameSettingCollection> fAITeammateKeepWeaponDrawnAfterCombatTimer("fAITeammateKeepWeaponDrawnAfterCombatTimer", 20.0f);
}   // namespace f4m_1429df6d0

// @f4 0x1429df730
// `dynamic initializer for 'fAITrespassWarningTimer''   aiformulas.cpp:461
namespace f4m_1429df740 {
// src: PC_PDB_2019 0x1429df740: fAITrespassWarningTimer. One definition, two functions: its dynamic initializer 0x1429df740 and its atexit
// destructor 0x142b739d0.
SettingT<GameSettingCollection> fAITrespassWarningTimer("fAITrespassWarningTimer", 10.0f);
}   // namespace f4m_1429df740

// @f4 0x1429df7a0
// `dynamic initializer for 'fAIUseMagicToleranceDegrees''   aiformulas.cpp:532
namespace f4m_1429df7b0 {
// src: PC_PDB_2019 0x1429df7b0: fAIUseMagicToleranceDegrees. One definition, two functions: its dynamic initializer 0x1429df7b0 and its atexit
// destructor 0x142b73a10.
SettingT<GameSettingCollection> fAIUseMagicToleranceDegrees("fAIUseMagicToleranceDegrees", 5.0f);
}   // namespace f4m_1429df7b0

// @f4 0x1429df810
// `dynamic initializer for 'fAIUseWeaponAnimationTimeoutSeconds''   aiformulas.cpp:529
namespace f4m_1429df820 {
// src: PC_PDB_2019 0x1429df820: fAIUseWeaponAnimationTimeoutSeconds. One definition, two functions: its dynamic initializer 0x1429df820 and its atexit
// destructor 0x142b73a50.
SettingT<GameSettingCollection> fAIUseWeaponAnimationTimeoutSeconds("fAIUseWeaponAnimationTimeoutSeconds", 10.0f);
}   // namespace f4m_1429df820

// @f4 0x1429df880
// `dynamic initializer for 'fAIUseWeaponDistance''   aiformulas.cpp:530
namespace f4m_1429df890 {
// src: PC_PDB_2019 0x1429df890: fAIUseWeaponDistance. One definition, two functions: its dynamic initializer 0x1429df890 and its atexit
// destructor 0x142b73a90.
SettingT<GameSettingCollection> fAIUseWeaponDistance("fAIUseWeaponDistance", 5000.0f);
}   // namespace f4m_1429df890

// @f4 0x1429df8f0
// `dynamic initializer for 'fAIUseWeaponToleranceDegrees''   aiformulas.cpp:531
namespace f4m_1429df900 {
// src: PC_PDB_2019 0x1429df900: fAIUseWeaponToleranceDegrees. One definition, two functions: its dynamic initializer 0x1429df900 and its atexit
// destructor 0x142b73ad0.
SettingT<GameSettingCollection> fAIUseWeaponToleranceDegrees("fAIUseWeaponToleranceDegrees", 20.0f);
}   // namespace f4m_1429df900

// @f4 0x1429df960
// `dynamic initializer for 'fAIWaitingforScriptCallback''   aiformulas.cpp:463
namespace f4m_1429df970 {
// src: PC_PDB_2019 0x1429df970: fAIWaitingforScriptCallback. One definition, two functions: its dynamic initializer 0x1429df970 and its atexit
// destructor 0x142b73b10.
SettingT<GameSettingCollection> fAIWaitingforScriptCallback("fAIWaitingforScriptCallback", 5.0f);
}   // namespace f4m_1429df970

// @f4 0x1429df9d0
// `dynamic initializer for 'fAIWalkAwayTimerForConversation''   aiformulas.cpp:313
namespace f4m_1429df9e0 {
// src: PC_PDB_2019 0x1429df9e0: fAIWalkAwayTimerForConversation. One definition, two functions: its dynamic initializer 0x1429df9e0 and its atexit
// destructor 0x142b73b50.
SettingT<GameSettingCollection> fAIWalkAwayTimerForConversation("fAIWalkAwayTimerForConversation", 2.0f);
}   // namespace f4m_1429df9e0

// @f4 0x1429dfa40
// `dynamic initializer for 'fAIWanderDefaultMinDist''   aiformulas.cpp:352
namespace f4m_1429dfa50 {
// src: PC_PDB_2019 0x1429dfa50: fAIWanderDefaultMinDist. One definition, two functions: its dynamic initializer 0x1429dfa50 and its atexit
// destructor 0x142b73b90.
SettingT<GameSettingCollection> fAIWanderDefaultMinDist("fAIWanderDefaultMinDist", 200.0f);
}   // namespace f4m_1429dfa50

// @f4 0x1429dfab0
// `dynamic initializer for 'fAItalktoNPCtimer''   aiformulas.cpp:403
namespace f4m_1429dfac0 {
// src: PC_PDB_2019 0x1429dfac0: fAItalktoNPCtimer. One definition, two functions: its dynamic initializer 0x1429dfac0 and its atexit
// destructor 0x142b73bd0.
SettingT<GameSettingCollection> fAItalktoNPCtimer("fAItalktoNPCtimer", 60.0f);
}   // namespace f4m_1429dfac0

// @f4 0x1429dfb20
// `dynamic initializer for 'fAItalktosameNPCtimer''   aiformulas.cpp:402
namespace f4m_1429dfb30 {
// src: PC_PDB_2019 0x1429dfb30: fAItalktosameNPCtimer. One definition, two functions: its dynamic initializer 0x1429dfb30 and its atexit
// destructor 0x142b73c10.
SettingT<GameSettingCollection> fAItalktosameNPCtimer("fAItalktosameNPCtimer", 120.0f);
}   // namespace f4m_1429dfb30

// @f4 0x1429dfb90
// `dynamic initializer for 'fAVDActionPointsBase''   aiformulas.cpp:1728
namespace f4m_1429dfba0 {
// src: PC_PDB_2019 0x1429dfba0: fAVDActionPointsBase. One definition, two functions: its dynamic initializer 0x1429dfba0 and its atexit
// destructor 0x142b73c50.
SettingT<GameSettingCollection> fAVDActionPointsBase("fAVDActionPointsBase", 65.0f);
}   // namespace f4m_1429dfba0

// @f4 0x1429dfc00
// `dynamic initializer for 'fAVDActionPointsMult''   aiformulas.cpp:1727
namespace f4m_1429dfc10 {
// src: PC_PDB_2019 0x1429dfc10: fAVDActionPointsMult. One definition, two functions: its dynamic initializer 0x1429dfc10 and its atexit
// destructor 0x142b73c90.
SettingT<GameSettingCollection> fAVDActionPointsMult("fAVDActionPointsMult", 2.0f);
}   // namespace f4m_1429dfc10

// @f4 0x1429dfc70
// `dynamic initializer for 'fAVDCarryWeightBase''   aiformulas.cpp:1740
namespace f4m_1429dfc80 {
// src: PC_PDB_2019 0x1429dfc80: fAVDCarryWeightBase. One definition, two functions: its dynamic initializer 0x1429dfc80 and its atexit
// destructor 0x142b73cd0.
SettingT<GameSettingCollection> fAVDCarryWeightBase("fAVDCarryWeightBase", 150.0f);
}   // namespace f4m_1429dfc80

// @f4 0x1429dfce0
// `dynamic initializer for 'fAVDCarryWeightMult''   aiformulas.cpp:1739
namespace f4m_1429dfcf0 {
// src: PC_PDB_2019 0x1429dfcf0: fAVDCarryWeightMult. One definition, two functions: its dynamic initializer 0x1429dfcf0 and its atexit
// destructor 0x142b73d10.
SettingT<GameSettingCollection> fAVDCarryWeightMult("fAVDCarryWeightMult", 25.0f);
}   // namespace f4m_1429dfcf0

// @f4 0x1429dfd50
// `dynamic initializer for 'fAVDCharismaBaseEasy''   aiformulas.cpp:266
namespace f4m_1429dfd60 {
// src: PC_PDB_2019 0x1429dfd60: fAVDCharismaBaseEasy. One definition, two functions: its dynamic initializer 0x1429dfd60 and its atexit
// destructor 0x142b73d50.
SettingT<GameSettingCollection> fAVDCharismaBaseEasy("fAVDCharismaBaseEasy", 50.0f);
}   // namespace f4m_1429dfd60

// @f4 0x1429dfdc0
// `dynamic initializer for 'fAVDCharismaBaseHard''   aiformulas.cpp:268
namespace f4m_1429dfdd0 {
// src: PC_PDB_2019 0x1429dfdd0: fAVDCharismaBaseHard. One definition, two functions: its dynamic initializer 0x1429dfdd0 and its atexit
// destructor 0x142b73d90.
SettingT<GameSettingCollection> fAVDCharismaBaseHard("fAVDCharismaBaseHard", 0.0f);
}   // namespace f4m_1429dfdd0

// @f4 0x1429dfe30
// `dynamic initializer for 'fAVDCharismaBaseMedium''   aiformulas.cpp:267
namespace f4m_1429dfe40 {
// src: PC_PDB_2019 0x1429dfe40: fAVDCharismaBaseMedium. One definition, two functions: its dynamic initializer 0x1429dfe40 and its atexit
// destructor 0x142b73dd0.
SettingT<GameSettingCollection> fAVDCharismaBaseMedium("fAVDCharismaBaseMedium", 25.0f);
}   // namespace f4m_1429dfe40

// @f4 0x1429dfea0
// `dynamic initializer for 'fAVDCharismaMax''   aiformulas.cpp:275
namespace f4m_1429dfeb0 {
// src: PC_PDB_2019 0x1429dfeb0: fAVDCharismaMax. One definition, two functions: its dynamic initializer 0x1429dfeb0 and its atexit
// destructor 0x142b73e10.
SettingT<GameSettingCollection> fAVDCharismaMax("fAVDCharismaMax", 95.0f);
}   // namespace f4m_1429dfeb0

// @f4 0x1429dff10
// `dynamic initializer for 'fAVDCharismaMin''   aiformulas.cpp:274
namespace f4m_1429dff20 {
// src: PC_PDB_2019 0x1429dff20: fAVDCharismaMin. One definition, two functions: its dynamic initializer 0x1429dff20 and its atexit
// destructor 0x142b73e50.
SettingT<GameSettingCollection> fAVDCharismaMin("fAVDCharismaMin", 5.0f);
}   // namespace f4m_1429dff20

// @f4 0x1429dff80
// `dynamic initializer for 'fAVDCharismaMultEasy''   aiformulas.cpp:271
namespace f4m_1429dff90 {
// src: PC_PDB_2019 0x1429dff90: fAVDCharismaMultEasy. One definition, two functions: its dynamic initializer 0x1429dff90 and its atexit
// destructor 0x142b73e90.
SettingT<GameSettingCollection> fAVDCharismaMultEasy("fAVDCharismaMultEasy", 5.0f);
}   // namespace f4m_1429dff90

// @f4 0x1429dfff0
// `dynamic initializer for 'fAVDCharismaMultHard''   aiformulas.cpp:273
namespace f4m_1429e0000 {
// src: PC_PDB_2019 0x1429e0000: fAVDCharismaMultHard. One definition, two functions: its dynamic initializer 0x1429e0000 and its atexit
// destructor 0x142b73ed0.
SettingT<GameSettingCollection> fAVDCharismaMultHard("fAVDCharismaMultHard", 3.0f);
}   // namespace f4m_1429e0000

// @f4 0x1429e0060
// `dynamic initializer for 'fAVDCharismaMultMedium''   aiformulas.cpp:272
namespace f4m_1429e0070 {
// src: PC_PDB_2019 0x1429e0070: fAVDCharismaMultMedium. One definition, two functions: its dynamic initializer 0x1429e0070 and its atexit
// destructor 0x142b73f10.
SettingT<GameSettingCollection> fAVDCharismaMultMedium("fAVDCharismaMultMedium", 4.0f);
}   // namespace f4m_1429e0070

// @f4 0x1429e00d0
// `dynamic initializer for 'fAVDCharismaXPEasy''   aiformulas.cpp:276
namespace f4m_1429e00e0 {
// src: PC_PDB_2019 0x1429e00e0: fAVDCharismaXPEasy. One definition, two functions: its dynamic initializer 0x1429e00e0 and its atexit
// destructor 0x142b73f50.
SettingT<GameSettingCollection> fAVDCharismaXPEasy("fAVDCharismaXPEasy", 5.0f);
}   // namespace f4m_1429e00e0

// @f4 0x1429e0140
// `dynamic initializer for 'fAVDCharismaXPHard''   aiformulas.cpp:278
namespace f4m_1429e0150 {
// src: PC_PDB_2019 0x1429e0150: fAVDCharismaXPHard. One definition, two functions: its dynamic initializer 0x1429e0150 and its atexit
// destructor 0x142b73f90.
SettingT<GameSettingCollection> fAVDCharismaXPHard("fAVDCharismaXPHard", 15.0f);
}   // namespace f4m_1429e0150

// @f4 0x1429e01b0
// `dynamic initializer for 'fAVDCharismaXPMedium''   aiformulas.cpp:277
namespace f4m_1429e01c0 {
// src: PC_PDB_2019 0x1429e01c0: fAVDCharismaXPMedium. One definition, two functions: its dynamic initializer 0x1429e01c0 and its atexit
// destructor 0x142b73fd0.
SettingT<GameSettingCollection> fAVDCharismaXPMedium("fAVDCharismaXPMedium", 10.0f);
}   // namespace f4m_1429e01c0

// @f4 0x1429e0220
// `dynamic initializer for 'fAVDHealthStartEndMult''   aiformulas.cpp:1814
namespace f4m_1429e0230 {
// src: PC_PDB_2019 0x1429e0230: fAVDHealthStartEndMult. One definition, two functions: its dynamic initializer 0x1429e0230 and its atexit
// destructor 0x142b74010.
SettingT<GameSettingCollection> fAVDHealthStartEndMult("fAVDHealthStartEndMult", 10.0f);
}   // namespace f4m_1429e0230

// @f4 0x1429e0290
// `dynamic initializer for 'fAVDMeleeDamageMult''   aiformulas.cpp:1386
namespace f4m_1429e02a0 {
// src: PC_PDB_2019 0x1429e02a0: fAVDMeleeDamageMult. One definition, two functions: its dynamic initializer 0x1429e02a0 and its atexit
// destructor 0x142b74050.
SettingT<GameSettingCollection> fAVDMeleeDamageMult("fAVDMeleeDamageMult", 0.01f);
}   // namespace f4m_1429e02a0

// @f4 0x1429e0300
// `dynamic initializer for 'fAVDUnarmedDamageMult''   aiformulas.cpp:1368
namespace f4m_1429e0310 {
// src: PC_PDB_2019 0x1429e0310: fAVDUnarmedDamageMult. One definition, two functions: its dynamic initializer 0x1429e0310 and its atexit
// destructor 0x142b74090.
SettingT<GameSettingCollection> fAVDUnarmedDamageMult("fAVDUnarmedDamageMult", 0.5f);
}   // namespace f4m_1429e0310

// @f4 0x1429e0370
// `dynamic initializer for 'fActionPointsRegenDelayMax''   aiformulas.cpp:1563
namespace f4m_1429e0380 {
// src: PC_PDB_2019 0x1429e0380: fActionPointsRegenDelayMax. One definition, two functions: its dynamic initializer 0x1429e0380 and its atexit
// destructor 0x142b740d0.
SettingT<GameSettingCollection> fActionPointsRegenDelayMax("fActionPointsRegenDelayMax", 5.0f);
}   // namespace f4m_1429e0380

// @f4 0x1429e03e0
// `dynamic initializer for 'fActorAlertSoundTimer''   aiformulas.cpp:111
namespace f4m_1429e03f0 {
// src: PC_PDB_2019 0x1429e03f0: fActorAlertSoundTimer. One definition, two functions: its dynamic initializer 0x1429e03f0 and its atexit
// destructor 0x142b74110.
SettingT<GameSettingCollection> fActorAlertSoundTimer("fActorAlertSoundTimer", 2.0f);
}   // namespace f4m_1429e03f0

// @f4 0x1429e0450
// `dynamic initializer for 'fActorAlphaFadeSeconds''   aiformulas.cpp:190
namespace f4m_1429e0460 {
// src: PC_PDB_2019 0x1429e0460: fActorAlphaFadeSeconds. One definition, two functions: its dynamic initializer 0x1429e0460 and its atexit
// destructor 0x142b74150.
SettingT<GameSettingCollection> fActorAlphaFadeSeconds("fActorAlphaFadeSeconds", 1.0f);
}   // namespace f4m_1429e0460

// @f4 0x1429e04c0
// `dynamic initializer for 'fActorDefaultTurningSpeed''   aiformulas.cpp:486
namespace f4m_1429e04d0 {
// src: PC_PDB_2019 0x1429e04d0: fActorDefaultTurningSpeed. One definition, two functions: its dynamic initializer 0x1429e04d0 and its atexit
// destructor 0x142b74190.
SettingT<GameSettingCollection> fActorDefaultTurningSpeed("fActorDefaultTurningSpeed", 6.2831855f);
}   // namespace f4m_1429e04d0

// @f4 0x1429e0530
// `dynamic initializer for 'fActorLookingHeightMult''   aiformulas.cpp:732
namespace f4m_1429e0540 {
// src: PC_PDB_2019 0x1429e0540: fActorLookingHeightMult. One definition, two functions: its dynamic initializer 0x1429e0540 and its atexit
// destructor 0x142b741d0.
SettingT<GameSettingCollection> fActorLookingHeightMult("fActorLookingHeightMult", 0.75f);
}   // namespace f4m_1429e0540

// @f4 0x1429e05a0
// `dynamic initializer for 'fActorTeleportFadeSeconds''   aiformulas.cpp:188
namespace f4m_1429e05b0 {
// src: PC_PDB_2019 0x1429e05b0: fActorTeleportFadeSeconds. One definition, two functions: its dynamic initializer 0x1429e05b0 and its atexit
// destructor 0x142b74210.
SettingT<GameSettingCollection> fActorTeleportFadeSeconds("fActorTeleportFadeSeconds", 0.5f);
}   // namespace f4m_1429e05b0

// @f4 0x1429e0610
// `dynamic initializer for 'fAggroRadiusViolatedAttackRadiusMult''   aiformulas.cpp:565
namespace f4m_1429e0620 {
// src: PC_PDB_2019 0x1429e0620: fAggroRadiusViolatedAttackRadiusMult. One definition, two functions: its dynamic initializer 0x1429e0620 and its atexit
// destructor 0x142b74250.
SettingT<GameSettingCollection> fAggroRadiusViolatedAttackRadiusMult("fAggroRadiusViolatedAttackRadiusMult", 0.67f);
}   // namespace f4m_1429e0620

// @f4 0x1429e0680
// `dynamic initializer for 'fAggroRadiusViolatedCheckProjectileDistance''   aiformulas.cpp:563
namespace f4m_1429e0690 {
// src: PC_PDB_2019 0x1429e0690: fAggroRadiusViolatedCheckProjectileDistance. One definition, two functions: its dynamic initializer 0x1429e0690 and its atexit
// destructor 0x142b74290.
SettingT<GameSettingCollection> fAggroRadiusViolatedCheckProjectileDistance("fAggroRadiusViolatedCheckProjectileDistance", 384.0f);
}   // namespace f4m_1429e0690

// @f4 0x1429e06f0
// `dynamic initializer for 'fAggroRadiusViolatedCheckProjectileTime''   aiformulas.cpp:562
namespace f4m_1429e0700 {
// src: PC_PDB_2019 0x1429e0700: fAggroRadiusViolatedCheckProjectileTime. One definition, two functions: its dynamic initializer 0x1429e0700 and its atexit
// destructor 0x142b742d0.
SettingT<GameSettingCollection> fAggroRadiusViolatedCheckProjectileTime("fAggroRadiusViolatedCheckProjectileTime", 0.1f);
}   // namespace f4m_1429e0700

// @f4 0x1429e0760
// `dynamic initializer for 'fAggroRadiusViolatedWarnAttackRadiusMult''   aiformulas.cpp:564
namespace f4m_1429e0770 {
// src: PC_PDB_2019 0x1429e0770: fAggroRadiusViolatedWarnAttackRadiusMult. One definition, two functions: its dynamic initializer 0x1429e0770 and its atexit
// destructor 0x142b74310.
SettingT<GameSettingCollection> fAggroRadiusViolatedWarnAttackRadiusMult("fAggroRadiusViolatedWarnAttackRadiusMult", 0.33f);
}   // namespace f4m_1429e0770

// @f4 0x1429e07d0
// `dynamic initializer for 'fAiAcquireKillBase''   aiformulas.cpp:289
namespace f4m_1429e07e0 {
// src: PC_PDB_2019 0x1429e07e0: fAiAcquireKillBase. One definition, two functions: its dynamic initializer 0x1429e07e0 and its atexit
// destructor 0x142b74350.
SettingT<GameSettingCollection> fAiAcquireKillBase("fAiAcquireKillBase", 50.0f);
}   // namespace f4m_1429e07e0

// @f4 0x1429e0840
// `dynamic initializer for 'fAiAcquireKillMult''   aiformulas.cpp:290
namespace f4m_1429e0850 {
// src: PC_PDB_2019 0x1429e0850: fAiAcquireKillMult. One definition, two functions: its dynamic initializer 0x1429e0850 and its atexit
// destructor 0x142b74390.
SettingT<GameSettingCollection> fAiAcquireKillMult("fAiAcquireKillMult", -1.0f);
}   // namespace f4m_1429e0850

// @f4 0x1429e08b0
// `dynamic initializer for 'fAiAcquirePickBase''   aiformulas.cpp:287
namespace f4m_1429e08c0 {
// src: PC_PDB_2019 0x1429e08c0: fAiAcquirePickBase. One definition, two functions: its dynamic initializer 0x1429e08c0 and its atexit
// destructor 0x142b743d0.
SettingT<GameSettingCollection> fAiAcquirePickBase("fAiAcquirePickBase", 0.0f);
}   // namespace f4m_1429e08c0

// @f4 0x1429e0920
// `dynamic initializer for 'fAiAcquirePickMult''   aiformulas.cpp:288
namespace f4m_1429e0930 {
// src: PC_PDB_2019 0x1429e0930: fAiAcquirePickMult. One definition, two functions: its dynamic initializer 0x1429e0930 and its atexit
// destructor 0x142b74410.
SettingT<GameSettingCollection> fAiAcquirePickMult("fAiAcquirePickMult", -1.0f);
}   // namespace f4m_1429e0930

// @f4 0x1429e0990
// `dynamic initializer for 'fAiAcquireStealBase''   aiformulas.cpp:285
namespace f4m_1429e09a0 {
// src: PC_PDB_2019 0x1429e09a0: fAiAcquireStealBase. One definition, two functions: its dynamic initializer 0x1429e09a0 and its atexit
// destructor 0x142b74450.
SettingT<GameSettingCollection> fAiAcquireStealBase("fAiAcquireStealBase", 0.0f);
}   // namespace f4m_1429e09a0

// @f4 0x1429e0a00
// `dynamic initializer for 'fAiAcquireStealMult''   aiformulas.cpp:286
namespace f4m_1429e0a10 {
// src: PC_PDB_2019 0x1429e0a10: fAiAcquireStealMult. One definition, two functions: its dynamic initializer 0x1429e0a10 and its atexit
// destructor 0x142b74490.
SettingT<GameSettingCollection> fAiAcquireStealMult("fAiAcquireStealMult", -1.0f);
}   // namespace f4m_1429e0a10

// @f4 0x1429e0a70
// `dynamic initializer for 'fAmbushOverRideRadiusforPlayerDetection''   aiformulas.cpp:573
namespace f4m_1429e0a80 {
// src: PC_PDB_2019 0x1429e0a80: fAmbushOverRideRadiusforPlayerDetection. One definition, two functions: its dynamic initializer 0x1429e0a80 and its atexit
// destructor 0x142b744d0.
SettingT<GameSettingCollection> fAmbushOverRideRadiusforPlayerDetection("fAmbushOverRideRadiusforPlayerDetection", 1000.0f);
}   // namespace f4m_1429e0a80

// @f4 0x1429e0ae0
// `dynamic initializer for 'fAttractionObjectRememberOccluded''   aiformulas.cpp:332
namespace f4m_1429e0af0 {
// src: PC_PDB_2019 0x1429e0af0: fAttractionObjectRememberOccluded. One definition, two functions: its dynamic initializer 0x1429e0af0 and its atexit
// destructor 0x142b74510.
SettingT<GameSettingCollection> fAttractionObjectRememberOccluded("fAttractionObjectRememberOccluded", 1.0f);
}   // namespace f4m_1429e0af0

// @f4 0x1429e0b50
// `dynamic initializer for 'fAttractionObjectRememberVisible''   aiformulas.cpp:331
namespace f4m_1429e0b60 {
// src: PC_PDB_2019 0x1429e0b60: fAttractionObjectRememberVisible. One definition, two functions: its dynamic initializer 0x1429e0b60 and its atexit
// destructor 0x142b74550.
SettingT<GameSettingCollection> fAttractionObjectRememberVisible("fAttractionObjectRememberVisible", 10.0f);
}   // namespace f4m_1429e0b60

// @f4 0x1429e0bc0
// `dynamic initializer for 'fAvoidPlayerDistance''   aiformulas.cpp:109
namespace f4m_1429e0bd0 {
// src: PC_PDB_2019 0x1429e0bd0: fAvoidPlayerDistance. One definition, two functions: its dynamic initializer 0x1429e0bd0 and its atexit
// destructor 0x142b74590.
SettingT<GameSettingCollection> fAvoidPlayerDistance("fAvoidPlayerDistance", 100.0f);
}   // namespace f4m_1429e0bd0

// @f4 0x1429e0c30
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429e0c40 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429e0c40

// @f4 0x1429e0c50
// `dynamic initializer for 'fBarterBuyMax''   aiformulas.cpp:282
namespace f4m_1429e0c60 {
// src: PC_PDB_2019 0x1429e0c60: fBarterBuyMax. One definition, two functions: its dynamic initializer 0x1429e0c60 and its atexit
// destructor 0x142b745d0.
SettingT<GameSettingCollection> fBarterBuyMax("fBarterBuyMax", 1.05f);
}   // namespace f4m_1429e0c60

// @f4 0x1429e0cc0
// `dynamic initializer for 'fBarterMax''   aiformulas.cpp:280
namespace f4m_1429e0cd0 {
// src: PC_PDB_2019 0x1429e0cd0: fBarterMax. One definition, two functions: its dynamic initializer 0x1429e0cd0 and its atexit
// destructor 0x142b74610.
SettingT<GameSettingCollection> fBarterMax("fBarterMax", 2.5f);
}   // namespace f4m_1429e0cd0

// @f4 0x1429e0d30
// `dynamic initializer for 'fBarterMin''   aiformulas.cpp:281
namespace f4m_1429e0d40 {
// src: PC_PDB_2019 0x1429e0d40: fBarterMin. One definition, two functions: its dynamic initializer 0x1429e0d40 and its atexit
// destructor 0x142b74650.
SettingT<GameSettingCollection> fBarterMin("fBarterMin", 1.5f);
}   // namespace f4m_1429e0d40

// @f4 0x1429e0da0
// `dynamic initializer for 'fBarterSellMax''   aiformulas.cpp:283
namespace f4m_1429e0db0 {
// src: PC_PDB_2019 0x1429e0db0: fBarterSellMax. One definition, two functions: its dynamic initializer 0x1429e0db0 and its atexit
// destructor 0x142b74690.
SettingT<GameSettingCollection> fBarterSellMax("fBarterSellMax", 0.95f);
}   // namespace f4m_1429e0db0

// @f4 0x1429e0e10
// `dynamic initializer for 'fBigBumpSpeed''   aiformulas.cpp:117
namespace f4m_1429e0e20 {
// src: PC_PDB_2019 0x1429e0e20: fBigBumpSpeed. One definition, two functions: its dynamic initializer 0x1429e0e20 and its atexit
// destructor 0x142b746d0.
SettingT<GameSettingCollection> fBigBumpSpeed("fBigBumpSpeed", 600.0f);
}   // namespace f4m_1429e0e20

// @f4 0x1429e0e80
// `dynamic initializer for 'fBleedoutCheck''   aiformulas.cpp:1620
namespace f4m_1429e0e90 {
// src: PC_PDB_2019 0x1429e0e90: fBleedoutCheck. One definition, two functions: its dynamic initializer 0x1429e0e90 and its atexit
// destructor 0x142b74710.
SettingT<GameSettingCollection> fBleedoutCheck("fBleedoutCheck", 1.0f);
}   // namespace f4m_1429e0e90

// @f4 0x1429e0ef0
// `dynamic initializer for 'fBleedoutDefault''   aiformulas.cpp:1617
namespace f4m_1429e0f00 {
// src: PC_PDB_2019 0x1429e0f00: fBleedoutDefault. One definition, two functions: its dynamic initializer 0x1429e0f00 and its atexit
// destructor 0x142b74750.
SettingT<GameSettingCollection> fBleedoutDefault("fBleedoutDefault", 0.2f);
}   // namespace f4m_1429e0f00

// @f4 0x1429e0f60
// `dynamic initializer for 'fBleedoutMin''   aiformulas.cpp:1619
namespace f4m_1429e0f70 {
// src: PC_PDB_2019 0x1429e0f70: fBleedoutMin. One definition, two functions: its dynamic initializer 0x1429e0f70 and its atexit
// destructor 0x142b74790.
SettingT<GameSettingCollection> fBleedoutMin("fBleedoutMin", 5.0f);
}   // namespace f4m_1429e0f70

// @f4 0x1429e0fd0
// `dynamic initializer for 'fBleedoutRate''   aiformulas.cpp:1618
namespace f4m_1429e0fe0 {
// src: PC_PDB_2019 0x1429e0fe0: fBleedoutRate. One definition, two functions: its dynamic initializer 0x1429e0fe0 and its atexit
// destructor 0x142b747d0.
SettingT<GameSettingCollection> fBleedoutRate("fBleedoutRate", 15.0f);
}   // namespace f4m_1429e0fe0

// @f4 0x1429e1040
// `dynamic initializer for 'fBleedoutRecover''   aiformulas.cpp:1616
namespace f4m_1429e1050 {
// src: PC_PDB_2019 0x1429e1050: fBleedoutRecover. One definition, two functions: its dynamic initializer 0x1429e1050 and its atexit
// destructor 0x142b74810.
SettingT<GameSettingCollection> fBleedoutRecover("fBleedoutRecover", 0.0f);
}   // namespace f4m_1429e1050

// @f4 0x1429e10b0
// `dynamic initializer for 'fBowHoldTimer''   aiformulas.cpp:501
namespace f4m_1429e10c0 {
// src: PC_PDB_2019 0x1429e10c0: fBowHoldTimer. One definition, two functions: its dynamic initializer 0x1429e10c0 and its atexit
// destructor 0x142b74850.
SettingT<GameSettingCollection> fBowHoldTimer("fBowHoldTimer", 0.8f);
}   // namespace f4m_1429e10c0

// @f4 0x1429e1120
// `dynamic initializer for 'fBribeCostCurve''   aiformulas.cpp:256
namespace f4m_1429e1130 {
// src: PC_PDB_2019 0x1429e1130: fBribeCostCurve. One definition, two functions: its dynamic initializer 0x1429e1130 and its atexit
// destructor 0x142b74890.
SettingT<GameSettingCollection> fBribeCostCurve("fBribeCostCurve", 1.5f);
}   // namespace f4m_1429e1130

// @f4 0x1429e1190
// `dynamic initializer for 'fBribeMoralityMult''   aiformulas.cpp:258
namespace f4m_1429e11a0 {
// src: PC_PDB_2019 0x1429e11a0: fBribeMoralityMult. One definition, two functions: its dynamic initializer 0x1429e11a0 and its atexit
// destructor 0x142b748d0.
SettingT<GameSettingCollection> fBribeMoralityMult("fBribeMoralityMult", 1.0f);
}   // namespace f4m_1429e11a0

// @f4 0x1429e1200
// `dynamic initializer for 'fBribeNPCLevelMult''   aiformulas.cpp:254
namespace f4m_1429e1210 {
// src: PC_PDB_2019 0x1429e1210: fBribeNPCLevelMult. One definition, two functions: its dynamic initializer 0x1429e1210 and its atexit
// destructor 0x142b74910.
SettingT<GameSettingCollection> fBribeNPCLevelMult("fBribeNPCLevelMult", 0.1f);
}   // namespace f4m_1429e1210

// @f4 0x1429e1270
// `dynamic initializer for 'fBribeScale''   aiformulas.cpp:255
namespace f4m_1429e1280 {
// src: PC_PDB_2019 0x1429e1280: fBribeScale. One definition, two functions: its dynamic initializer 0x1429e1280 and its atexit
// destructor 0x142b74950.
SettingT<GameSettingCollection> fBribeScale("fBribeScale", 1.0f);
}   // namespace f4m_1429e1280

// @f4 0x1429e12e0
// `dynamic initializer for 'fBribeSpeechcraftMult''   aiformulas.cpp:257
namespace f4m_1429e12f0 {
// src: PC_PDB_2019 0x1429e12f0: fBribeSpeechcraftMult. One definition, two functions: its dynamic initializer 0x1429e12f0 and its atexit
// destructor 0x142b74990.
SettingT<GameSettingCollection> fBribeSpeechcraftMult("fBribeSpeechcraftMult", 0.03f);
}   // namespace f4m_1429e12f0

// @f4 0x1429e1350
// `dynamic initializer for 'fBumpReactionIdealMoveDist''   aiformulas.cpp:696
namespace f4m_1429e1360 {
// src: PC_PDB_2019 0x1429e1360: fBumpReactionIdealMoveDist. One definition, two functions: its dynamic initializer 0x1429e1360 and its atexit
// destructor 0x142b749d0.
SettingT<GameSettingCollection> fBumpReactionIdealMoveDist("fBumpReactionIdealMoveDist", 150.0f);
}   // namespace f4m_1429e1360

// @f4 0x1429e13c0
// `dynamic initializer for 'fBumpReactionMaxMoveDist''   aiformulas.cpp:697
namespace f4m_1429e13d0 {
// src: PC_PDB_2019 0x1429e13d0: fBumpReactionMaxMoveDist. One definition, two functions: its dynamic initializer 0x1429e13d0 and its atexit
// destructor 0x142b74a10.
SettingT<GameSettingCollection> fBumpReactionMaxMoveDist("fBumpReactionMaxMoveDist", 500.0f);
}   // namespace f4m_1429e13d0

// @f4 0x1429e1430
// `dynamic initializer for 'fBumpReactionMinMoveDist''   aiformulas.cpp:695
namespace f4m_1429e1440 {
// src: PC_PDB_2019 0x1429e1440: fBumpReactionMinMoveDist. One definition, two functions: its dynamic initializer 0x1429e1440 and its atexit
// destructor 0x142b74a50.
SettingT<GameSettingCollection> fBumpReactionMinMoveDist("fBumpReactionMinMoveDist", 50.0f);
}   // namespace f4m_1429e1440

// @f4 0x1429e14a0
// `dynamic initializer for 'fBumpReactionSmallDelayTime''   aiformulas.cpp:699
namespace f4m_1429e14b0 {
// src: PC_PDB_2019 0x1429e14b0: fBumpReactionSmallDelayTime. One definition, two functions: its dynamic initializer 0x1429e14b0 and its atexit
// destructor 0x142b74a90.
SettingT<GameSettingCollection> fBumpReactionSmallDelayTime("fBumpReactionSmallDelayTime", 5.0f);
}   // namespace f4m_1429e14b0

// @f4 0x1429e1510
// `dynamic initializer for 'fBumpReactionSmallWaitTimer''   aiformulas.cpp:700
namespace f4m_1429e1520 {
// src: PC_PDB_2019 0x1429e1520: fBumpReactionSmallWaitTimer. One definition, two functions: its dynamic initializer 0x1429e1520 and its atexit
// destructor 0x142b74ad0.
SettingT<GameSettingCollection> fBumpReactionSmallWaitTimer("fBumpReactionSmallWaitTimer", 5.0f);
}   // namespace f4m_1429e1520

// @f4 0x1429e1580
// `dynamic initializer for 'fCheckDeadBodyTimer''   aiformulas.cpp:524
namespace f4m_1429e1590 {
// src: PC_PDB_2019 0x1429e1590: fCheckDeadBodyTimer. One definition, two functions: its dynamic initializer 0x1429e1590 and its atexit
// destructor 0x142b74b10.
SettingT<GameSettingCollection> fCheckDeadBodyTimer("fCheckDeadBodyTimer", 20.0f);
}   // namespace f4m_1429e1590

// @f4 0x1429e15f0
// `dynamic initializer for 'fClosetoPlayerDistance''   aiformulas.cpp:539
namespace f4m_1429e1600 {
// src: PC_PDB_2019 0x1429e1600: fClosetoPlayerDistance. One definition, two functions: its dynamic initializer 0x1429e1600 and its atexit
// destructor 0x142b74b50.
SettingT<GameSettingCollection> fClosetoPlayerDistance("fClosetoPlayerDistance", 800.0f);
}   // namespace f4m_1429e1600

// @f4 0x1429e1660
// `dynamic initializer for 'fCombatActionPointsRegenRateMult''   aiformulas.cpp:1569
namespace f4m_1429e1670 {
// src: PC_PDB_2019 0x1429e1670: fCombatActionPointsRegenRateMult. One definition, two functions: its dynamic initializer 0x1429e1670 and its atexit
// destructor 0x142b74b90.
SettingT<GameSettingCollection> fCombatActionPointsRegenRateMult("fCombatActionPointsRegenRateMult", 0.75f);
}   // namespace f4m_1429e1670

// @f4 0x1429e16d0
// `dynamic initializer for 'fCombatAngleTolerance''   aiformulas.cpp:684
namespace f4m_1429e16e0 {
// src: PC_PDB_2019 0x1429e16e0: fCombatAngleTolerance. One definition, two functions: its dynamic initializer 0x1429e16e0 and its atexit
// destructor 0x142b74bd0.
SettingT<GameSettingCollection> fCombatAngleTolerance("fCombatAngleTolerance", 1.0f);
}   // namespace f4m_1429e16e0

// @f4 0x1429e1740
// `dynamic initializer for 'fCombatConditionRegenRateMult''   aiformulas.cpp:1568
namespace f4m_1429e1750 {
// src: PC_PDB_2019 0x1429e1750: fCombatConditionRegenRateMult. One definition, two functions: its dynamic initializer 0x1429e1750 and its atexit
// destructor 0x142b74c10.
SettingT<GameSettingCollection> fCombatConditionRegenRateMult("fCombatConditionRegenRateMult", 0.2f);
}   // namespace f4m_1429e1750

// @f4 0x1429e17b0
// `dynamic initializer for 'fCombatHealthRegenRateMult''   aiformulas.cpp:1567
namespace f4m_1429e17c0 {
// src: PC_PDB_2019 0x1429e17c0: fCombatHealthRegenRateMult. One definition, two functions: its dynamic initializer 0x1429e17c0 and its atexit
// destructor 0x142b74c50.
SettingT<GameSettingCollection> fCombatHealthRegenRateMult("fCombatHealthRegenRateMult", 0.75f);
}   // namespace f4m_1429e17c0

// @f4 0x1429e1820
// `dynamic initializer for 'fCombatRoundAmount''   aiformulas.cpp:506
namespace f4m_1429e1830 {
// src: PC_PDB_2019 0x1429e1830: fCombatRoundAmount. One definition, two functions: its dynamic initializer 0x1429e1830 and its atexit
// destructor 0x142b74c90.
SettingT<GameSettingCollection> fCombatRoundAmount("fCombatRoundAmount", 3.0f);
}   // namespace f4m_1429e1830

// @f4 0x1429e1890
// `dynamic initializer for 'fCommandRequestPickDistance''   aiformulas.cpp:245
namespace f4m_1429e18a0 {
// src: PC_PDB_2019 0x1429e18a0: fCommandRequestPickDistance. One definition, two functions: its dynamic initializer 0x1429e18a0 and its atexit
// destructor 0x142b74cd0.
SettingT<GameSettingCollection> fCommandRequestPickDistance("fCommandRequestPickDistance", 2000.0f);
}   // namespace f4m_1429e18a0

// @f4 0x1429e1900
// `dynamic initializer for 'fCommandRunDistance''   aiformulas.cpp:246
namespace f4m_1429e1910 {
// src: PC_PDB_2019 0x1429e1910: fCommandRunDistance. One definition, two functions: its dynamic initializer 0x1429e1910 and its atexit
// destructor 0x142b74d10.
SettingT<GameSettingCollection> fCommandRunDistance("fCommandRunDistance", 500.0f);
}   // namespace f4m_1429e1910

// @f4 0x1429e1970
// `dynamic initializer for 'fConditionRegenDelayMax''   aiformulas.cpp:1561
namespace f4m_1429e1980 {
// src: PC_PDB_2019 0x1429e1980: fConditionRegenDelayMax. One definition, two functions: its dynamic initializer 0x1429e1980 and its atexit
// destructor 0x142b74d50.
SettingT<GameSettingCollection> fConditionRegenDelayMax("fConditionRegenDelayMax", 15.0f);
}   // namespace f4m_1429e1980

// @f4 0x1429e19e0
// `dynamic initializer for 'fCrimeAlarmRespMult''   aiformulas.cpp:383
namespace f4m_1429e19f0 {
// src: PC_PDB_2019 0x1429e19f0: fCrimeAlarmRespMult. One definition, two functions: its dynamic initializer 0x1429e19f0 and its atexit
// destructor 0x142b74d90.
SettingT<GameSettingCollection> fCrimeAlarmRespMult("fCrimeAlarmRespMult", 1.7f);
}   // namespace f4m_1429e19f0

// @f4 0x1429e1a50
// `dynamic initializer for 'fCrimeFavorMult''   aiformulas.cpp:222
namespace f4m_1429e1a60 {
// src: PC_PDB_2019 0x1429e1a60: fCrimeFavorMult. One definition, two functions: its dynamic initializer 0x1429e1a60 and its atexit
// destructor 0x142b74dd0.
SettingT<GameSettingCollection> fCrimeFavorMult("fCrimeFavorMult", 1.0f);
}   // namespace f4m_1429e1a60

// @f4 0x1429e1ac0
// `dynamic initializer for 'fCrimePersonalRegardMult''   aiformulas.cpp:225
namespace f4m_1429e1ad0 {
// src: PC_PDB_2019 0x1429e1ad0: fCrimePersonalRegardMult. One definition, two functions: its dynamic initializer 0x1429e1ad0 and its atexit
// destructor 0x142b74e10.
SettingT<GameSettingCollection> fCrimePersonalRegardMult("fCrimePersonalRegardMult", 1.0f);
}   // namespace f4m_1429e1ad0

// @f4 0x1429e1b30
// `dynamic initializer for 'fCrimeRegardMult''   aiformulas.cpp:223
namespace f4m_1429e1b40 {
// src: PC_PDB_2019 0x1429e1b40: fCrimeRegardMult. One definition, two functions: its dynamic initializer 0x1429e1b40 and its atexit
// destructor 0x142b74e50.
SettingT<GameSettingCollection> fCrimeRegardMult("fCrimeRegardMult", 0.25f);
}   // namespace f4m_1429e1b40

// @f4 0x1429e1ba0
// `dynamic initializer for 'fCrimeSoundBase''   aiformulas.cpp:180
namespace f4m_1429e1bb0 {
// src: PC_PDB_2019 0x1429e1bb0: fCrimeSoundBase. One definition, two functions: its dynamic initializer 0x1429e1bb0 and its atexit
// destructor 0x142b74e90.
SettingT<GameSettingCollection> fCrimeSoundBase("fCrimeSoundBase", 1.0f);
}   // namespace f4m_1429e1bb0

// @f4 0x1429e1c10
// `dynamic initializer for 'fCrimeSoundMult''   aiformulas.cpp:181
namespace f4m_1429e1c20 {
// src: PC_PDB_2019 0x1429e1c20: fCrimeSoundMult. One definition, two functions: its dynamic initializer 0x1429e1c20 and its atexit
// destructor 0x142b74ed0.
SettingT<GameSettingCollection> fCrimeSoundMult("fCrimeSoundMult", 1.0f);
}   // namespace f4m_1429e1c20

// @f4 0x1429e1c80
// `dynamic initializer for 'fCrimeWitnessRegardMult''   aiformulas.cpp:226
namespace f4m_1429e1c90 {
// src: PC_PDB_2019 0x1429e1c90: fCrimeWitnessRegardMult. One definition, two functions: its dynamic initializer 0x1429e1c90 and its atexit
// destructor 0x142b74f10.
SettingT<GameSettingCollection> fCrimeWitnessRegardMult("fCrimeWitnessRegardMult", 0.25f);
}   // namespace f4m_1429e1c90

// @f4 0x1429e1cf0
// `dynamic initializer for 'fDeadReactionDistance''   aiformulas.cpp:525
namespace f4m_1429e1d00 {
// src: PC_PDB_2019 0x1429e1d00: fDeadReactionDistance. One definition, two functions: its dynamic initializer 0x1429e1d00 and its atexit
// destructor 0x142b74f50.
SettingT<GameSettingCollection> fDeadReactionDistance("fDeadReactionDistance", 400.0f);
}   // namespace f4m_1429e1d00

// @f4 0x1429e1d60
// `dynamic initializer for 'fDefaultAngleTolerance''   aiformulas.cpp:685
namespace f4m_1429e1d70 {
// src: PC_PDB_2019 0x1429e1d70: fDefaultAngleTolerance. One definition, two functions: its dynamic initializer 0x1429e1d70 and its atexit
// destructor 0x142b74f90.
SettingT<GameSettingCollection> fDefaultAngleTolerance("fDefaultAngleTolerance", 5.0f);
}   // namespace f4m_1429e1d70

// @f4 0x1429e1dd0
// `dynamic initializer for 'fDefaultBowSpeedBonus''   aiformulas.cpp:1663
namespace f4m_1429e1de0 {
// src: PC_PDB_2019 0x1429e1de0: fDefaultBowSpeedBonus. One definition, two functions: its dynamic initializer 0x1429e1de0 and its atexit
// destructor 0x142b74fd0.
SettingT<GameSettingCollection> fDefaultBowSpeedBonus("fDefaultBowSpeedBonus", 0.5f);
}   // namespace f4m_1429e1de0

// @f4 0x1429e1e40
// `dynamic initializer for 'fDetectEventDistanceNPC''   aiformulas.cpp:120
namespace f4m_1429e1e50 {
// src: PC_PDB_2019 0x1429e1e50: fDetectEventDistanceNPC. One definition, two functions: its dynamic initializer 0x1429e1e50 and its atexit
// destructor 0x142b75010.
SettingT<GameSettingCollection> fDetectEventDistanceNPC("fDetectEventDistanceNPC", 512.0f);
}   // namespace f4m_1429e1e50

// @f4 0x1429e1eb0
// `dynamic initializer for 'fDetectEventDistancePlayer''   aiformulas.cpp:119
namespace f4m_1429e1ec0 {
// src: PC_PDB_2019 0x1429e1ec0: fDetectEventDistancePlayer. One definition, two functions: its dynamic initializer 0x1429e1ec0 and its atexit
// destructor 0x142b75050.
SettingT<GameSettingCollection> fDetectEventDistancePlayer("fDetectEventDistancePlayer", 2048.0f);
}   // namespace f4m_1429e1ec0

// @f4 0x1429e1f20
// `dynamic initializer for 'fDetectEventDistanceVeryLoudMult''   aiformulas.cpp:121
namespace f4m_1429e1f30 {
// src: PC_PDB_2019 0x1429e1f30: fDetectEventDistanceVeryLoudMult. One definition, two functions: its dynamic initializer 0x1429e1f30 and its atexit
// destructor 0x142b75090.
SettingT<GameSettingCollection> fDetectEventDistanceVeryLoudMult("fDetectEventDistanceVeryLoudMult", 2.0f);
}   // namespace f4m_1429e1f30

// @f4 0x1429e1f90
// `dynamic initializer for 'fDetectEventMaxDistanceMult''   aiformulas.cpp:122
namespace f4m_1429e1fa0 {
// src: PC_PDB_2019 0x1429e1fa0: fDetectEventMaxDistanceMult. One definition, two functions: its dynamic initializer 0x1429e1fa0 and its atexit
// destructor 0x142b750d0.
SettingT<GameSettingCollection> fDetectEventMaxDistanceMult("fDetectEventMaxDistanceMult", 2.0f);
}   // namespace f4m_1429e1fa0

// @f4 0x1429e2000
// `dynamic initializer for 'fDetectProjectileDistanceNPC''   aiformulas.cpp:126
namespace f4m_1429e2010 {
// src: PC_PDB_2019 0x1429e2010: fDetectProjectileDistanceNPC. One definition, two functions: its dynamic initializer 0x1429e2010 and its atexit
// destructor 0x142b75110.
SettingT<GameSettingCollection> fDetectProjectileDistanceNPC("fDetectProjectileDistanceNPC", 256.0f);
}   // namespace f4m_1429e2010

// @f4 0x1429e2070
// `dynamic initializer for 'fDetectProjectileDistancePlayer''   aiformulas.cpp:125
namespace f4m_1429e2080 {
// src: PC_PDB_2019 0x1429e2080: fDetectProjectileDistancePlayer. One definition, two functions: its dynamic initializer 0x1429e2080 and its atexit
// destructor 0x142b75150.
SettingT<GameSettingCollection> fDetectProjectileDistancePlayer("fDetectProjectileDistancePlayer", 512.0f);
}   // namespace f4m_1429e2080

// @f4 0x1429e20e0
// `dynamic initializer for 'fDetectProjectileTime''   aiformulas.cpp:127
namespace f4m_1429e20f0 {
// src: PC_PDB_2019 0x1429e20f0: fDetectProjectileTime. One definition, two functions: its dynamic initializer 0x1429e20f0 and its atexit
// destructor 0x142b75190.
SettingT<GameSettingCollection> fDetectProjectileTime("fDetectProjectileTime", 0.33f);
}   // namespace f4m_1429e20f0

// @f4 0x1429e2150
// `dynamic initializer for 'fDetectionActionTimer''   aiformulas.cpp:522
namespace f4m_1429e2160 {
// src: PC_PDB_2019 0x1429e2160: fDetectionActionTimer. One definition, two functions: its dynamic initializer 0x1429e2160 and its atexit
// destructor 0x142b751d0.
SettingT<GameSettingCollection> fDetectionActionTimer("fDetectionActionTimer", 1.2f);
}   // namespace f4m_1429e2160

// @f4 0x1429e21c0
// `dynamic initializer for 'fDetectionCheckShouldHelpDeadAllyTime''   aiformulas.cpp:138
namespace f4m_1429e21d0 {
// src: PC_PDB_2019 0x1429e21d0: fDetectionCheckShouldHelpDeadAllyTime. One definition, two functions: its dynamic initializer 0x1429e21d0 and its atexit
// destructor 0x142b75210.
SettingT<GameSettingCollection> fDetectionCheckShouldHelpDeadAllyTime("fDetectionCheckShouldHelpDeadAllyTime", 5.0f);
}   // namespace f4m_1429e21d0

// @f4 0x1429e2230
// `dynamic initializer for 'fDetectionCheckShouldHelpTargetDistance''   aiformulas.cpp:137
namespace f4m_1429e2240 {
// src: PC_PDB_2019 0x1429e2240: fDetectionCheckShouldHelpTargetDistance. One definition, two functions: its dynamic initializer 0x1429e2240 and its atexit
// destructor 0x142b75250.
SettingT<GameSettingCollection> fDetectionCheckShouldHelpTargetDistance("fDetectionCheckShouldHelpTargetDistance", 8192.0f);
}   // namespace f4m_1429e2240

// @f4 0x1429e22a0
// `dynamic initializer for 'fDetectionCombatNonTargetDistanceMult''   aiformulas.cpp:157
namespace f4m_1429e22b0 {
// src: PC_PDB_2019 0x1429e22b0: fDetectionCombatNonTargetDistanceMult. One definition, two functions: its dynamic initializer 0x1429e22b0 and its atexit
// destructor 0x142b75290.
SettingT<GameSettingCollection> fDetectionCombatNonTargetDistanceMult("fDetectionCombatNonTargetDistanceMult", 0.75f);
}   // namespace f4m_1429e22b0

// @f4 0x1429e2310
// `dynamic initializer for 'fDetectionCommentTimer''   aiformulas.cpp:328
namespace f4m_1429e2320 {
// src: PC_PDB_2019 0x1429e2320: fDetectionCommentTimer. One definition, two functions: its dynamic initializer 0x1429e2320 and its atexit
// destructor 0x142b752d0.
SettingT<GameSettingCollection> fDetectionCommentTimer("fDetectionCommentTimer", 20.0f);
}   // namespace f4m_1429e2320

// @f4 0x1429e2380
// `dynamic initializer for 'fDetectionCoverDistance''   aiformulas.cpp:153
namespace f4m_1429e2390 {
// src: PC_PDB_2019 0x1429e2390: fDetectionCoverDistance. One definition, two functions: its dynamic initializer 0x1429e2390 and its atexit
// destructor 0x142b75310.
SettingT<GameSettingCollection> fDetectionCoverDistance("fDetectionCoverDistance", 192.0f);
}   // namespace f4m_1429e2390

// @f4 0x1429e23f0
// `dynamic initializer for 'fDetectionCoverOffset''   aiformulas.cpp:151
namespace f4m_1429e2400 {
// src: PC_PDB_2019 0x1429e2400: fDetectionCoverOffset. One definition, two functions: its dynamic initializer 0x1429e2400 and its atexit
// destructor 0x142b75350.
SettingT<GameSettingCollection> fDetectionCoverOffset("fDetectionCoverOffset", 12.0f);
}   // namespace f4m_1429e2400

// @f4 0x1429e2460
// `dynamic initializer for 'fDetectionCoverVerticalDistanceMult''   aiformulas.cpp:155
namespace f4m_1429e2470 {
// src: PC_PDB_2019 0x1429e2470: fDetectionCoverVerticalDistanceMult. One definition, two functions: its dynamic initializer 0x1429e2470 and its atexit
// destructor 0x142b75390.
SettingT<GameSettingCollection> fDetectionCoverVerticalDistanceMult("fDetectionCoverVerticalDistanceMult", 2.0f);
}   // namespace f4m_1429e2470

// @f4 0x1429e24d0
// `dynamic initializer for 'fDetectionCoverVerticalHeight''   aiformulas.cpp:154
namespace f4m_1429e24e0 {
// src: PC_PDB_2019 0x1429e24e0: fDetectionCoverVerticalHeight. One definition, two functions: its dynamic initializer 0x1429e24e0 and its atexit
// destructor 0x142b753d0.
SettingT<GameSettingCollection> fDetectionCoverVerticalHeight("fDetectionCoverVerticalHeight", 256.0f);
}   // namespace f4m_1429e24e0

// @f4 0x1429e2540
// `dynamic initializer for 'fDetectionCoverVerticalOffset''   aiformulas.cpp:152
namespace f4m_1429e2550 {
// src: PC_PDB_2019 0x1429e2550: fDetectionCoverVerticalOffset. One definition, two functions: its dynamic initializer 0x1429e2550 and its atexit
// destructor 0x142b75410.
SettingT<GameSettingCollection> fDetectionCoverVerticalOffset("fDetectionCoverVerticalOffset", 18.0f);
}   // namespace f4m_1429e2550

// @f4 0x1429e25b0
// `dynamic initializer for 'fDetectionDistanceHeightMult''   aiformulas.cpp:158
namespace f4m_1429e25c0 {
// src: PC_PDB_2019 0x1429e25c0: fDetectionDistanceHeightMult. One definition, two functions: its dynamic initializer 0x1429e25c0 and its atexit
// destructor 0x142b75450.
SettingT<GameSettingCollection> fDetectionDistanceHeightMult("fDetectionDistanceHeightMult", 0.25f);
}   // namespace f4m_1429e25c0

// @f4 0x1429e2620
// `dynamic initializer for 'fDetectionForceDetectTime''   aiformulas.cpp:156
namespace f4m_1429e2630 {
// src: PC_PDB_2019 0x1429e2630: fDetectionForceDetectTime. One definition, two functions: its dynamic initializer 0x1429e2630 and its atexit
// destructor 0x142b75490.
SettingT<GameSettingCollection> fDetectionForceDetectTime("fDetectionForceDetectTime", 1.0f);
}   // namespace f4m_1429e2630

// @f4 0x1429e2690
// `dynamic initializer for 'fDetectionLOSDistanceAngle''   aiformulas.cpp:148
namespace f4m_1429e26a0 {
// src: PC_PDB_2019 0x1429e26a0: fDetectionLOSDistanceAngle. One definition, two functions: its dynamic initializer 0x1429e26a0 and its atexit
// destructor 0x142b754d0.
SettingT<GameSettingCollection> fDetectionLOSDistanceAngle("fDetectionLOSDistanceAngle", 45.0f);
}   // namespace f4m_1429e26a0

// @f4 0x1429e2700
// `dynamic initializer for 'fDetectionLOSDistanceMultExterior''   aiformulas.cpp:149
namespace f4m_1429e2710 {
// src: PC_PDB_2019 0x1429e2710: fDetectionLOSDistanceMultExterior. One definition, two functions: its dynamic initializer 0x1429e2710 and its atexit
// destructor 0x142b75510.
SettingT<GameSettingCollection> fDetectionLOSDistanceMultExterior("fDetectionLOSDistanceMultExterior", 0.5f);
}   // namespace f4m_1429e2710

// @f4 0x1429e2770
// `dynamic initializer for 'fDetectionLOSDistanceMultInterior''   aiformulas.cpp:150
namespace f4m_1429e2780 {
// src: PC_PDB_2019 0x1429e2780: fDetectionLOSDistanceMultInterior. One definition, two functions: its dynamic initializer 0x1429e2780 and its atexit
// destructor 0x142b75550.
SettingT<GameSettingCollection> fDetectionLOSDistanceMultInterior("fDetectionLOSDistanceMultInterior", 0.5f);
}   // namespace f4m_1429e2780

// @f4 0x1429e27e0
// `dynamic initializer for 'fDetectionMaxDistance''   aiformulas.cpp:128
namespace f4m_1429e27f0 {
// src: PC_PDB_2019 0x1429e27f0: fDetectionMaxDistance. One definition, two functions: its dynamic initializer 0x1429e27f0 and its atexit
// destructor 0x142b75590.
SettingT<GameSettingCollection> fDetectionMaxDistance("fDetectionMaxDistance", 4096.0f);
}   // namespace f4m_1429e27f0

// @f4 0x1429e2850
// `dynamic initializer for 'fDetectionMaxDistancePlayer''   aiformulas.cpp:129
namespace f4m_1429e2860 {
// src: PC_PDB_2019 0x1429e2860: fDetectionMaxDistancePlayer. One definition, two functions: its dynamic initializer 0x1429e2860 and its atexit
// destructor 0x142b755d0.
SettingT<GameSettingCollection> fDetectionMaxDistancePlayer("fDetectionMaxDistancePlayer", 8192.0f);
}   // namespace f4m_1429e2860

// @f4 0x1429e28c0
// `dynamic initializer for 'fDetectionMaxDistanceVisible''   aiformulas.cpp:130
namespace f4m_1429e28d0 {
// src: PC_PDB_2019 0x1429e28d0: fDetectionMaxDistanceVisible. One definition, two functions: its dynamic initializer 0x1429e28d0 and its atexit
// destructor 0x142b75610.
SettingT<GameSettingCollection> fDetectionMaxDistanceVisible("fDetectionMaxDistanceVisible", 6144.0f);
}   // namespace f4m_1429e28d0

// @f4 0x1429e2930
// `dynamic initializer for 'fDetectionMaxDistanceVisiblePlayer''   aiformulas.cpp:131
namespace f4m_1429e2940 {
// src: PC_PDB_2019 0x1429e2940: fDetectionMaxDistanceVisiblePlayer. One definition, two functions: its dynamic initializer 0x1429e2940 and its atexit
// destructor 0x142b75650.
SettingT<GameSettingCollection> fDetectionMaxDistanceVisiblePlayer("fDetectionMaxDistanceVisiblePlayer", 16384.0f);
}   // namespace f4m_1429e2940

// @f4 0x1429e29a0
// `dynamic initializer for 'fDetectionObjectVisibilityMult''   aiformulas.cpp:159
namespace f4m_1429e29b0 {
// src: PC_PDB_2019 0x1429e29b0: fDetectionObjectVisibilityMult. One definition, two functions: its dynamic initializer 0x1429e29b0 and its atexit
// destructor 0x142b75690.
SettingT<GameSettingCollection> fDetectionObjectVisibilityMult("fDetectionObjectVisibilityMult", 0.4f);
}   // namespace f4m_1429e29b0

// @f4 0x1429e2a10
// `dynamic initializer for 'fDetectionObjectVisibilityMultMin''   aiformulas.cpp:161
namespace f4m_1429e2a20 {
// src: PC_PDB_2019 0x1429e2a20: fDetectionObjectVisibilityMultMin. One definition, two functions: its dynamic initializer 0x1429e2a20 and its atexit
// destructor 0x142b756d0.
SettingT<GameSettingCollection> fDetectionObjectVisibilityMultMin("fDetectionObjectVisibilityMultMin", 0.15f);
}   // namespace f4m_1429e2a20

// @f4 0x1429e2a80
// `dynamic initializer for 'fDetectionObjectVisibilityMultOffset''   aiformulas.cpp:160
namespace f4m_1429e2a90 {
// src: PC_PDB_2019 0x1429e2a90: fDetectionObjectVisibilityMultOffset. One definition, two functions: its dynamic initializer 0x1429e2a90 and its atexit
// destructor 0x142b75710.
SettingT<GameSettingCollection> fDetectionObjectVisibilityMultOffset("fDetectionObjectVisibilityMultOffset", 0.15f);
}   // namespace f4m_1429e2a90

// @f4 0x1429e2af0
// `dynamic initializer for 'fDetectionSneakLightMod''   aiformulas.cpp:89
namespace f4m_1429e2b00 {
// src: PC_PDB_2019 0x1429e2b00: fDetectionSneakLightMod. One definition, two functions: its dynamic initializer 0x1429e2b00 and its atexit
// destructor 0x142b75750.
SettingT<GameSettingCollection> fDetectionSneakLightMod("fDetectionSneakLightMod", 15.0f);
}   // namespace f4m_1429e2b00

// @f4 0x1429e2b60
// `dynamic initializer for 'fDetectionStateExpireTime''   aiformulas.cpp:136
namespace f4m_1429e2b70 {
// src: PC_PDB_2019 0x1429e2b70: fDetectionStateExpireTime. One definition, two functions: its dynamic initializer 0x1429e2b70 and its atexit
// destructor 0x142b75790.
SettingT<GameSettingCollection> fDetectionStateExpireTime("fDetectionStateExpireTime", 30.0f);
}   // namespace f4m_1429e2b70

// @f4 0x1429e2bd0
// `dynamic initializer for 'fDetectionUpdateTimeMax''   aiformulas.cpp:133
namespace f4m_1429e2be0 {
// src: PC_PDB_2019 0x1429e2be0: fDetectionUpdateTimeMax. One definition, two functions: its dynamic initializer 0x1429e2be0 and its atexit
// destructor 0x142b757d0.
SettingT<GameSettingCollection> fDetectionUpdateTimeMax("fDetectionUpdateTimeMax", 2.0f);
}   // namespace f4m_1429e2be0

// @f4 0x1429e2c40
// `dynamic initializer for 'fDetectionUpdateTimeMaxComplex''   aiformulas.cpp:135
namespace f4m_1429e2c50 {
// src: PC_PDB_2019 0x1429e2c50: fDetectionUpdateTimeMaxComplex. One definition, two functions: its dynamic initializer 0x1429e2c50 and its atexit
// destructor 0x142b75810.
SettingT<GameSettingCollection> fDetectionUpdateTimeMaxComplex("fDetectionUpdateTimeMaxComplex", 5.0f);
}   // namespace f4m_1429e2c50

// @f4 0x1429e2cb0
// `dynamic initializer for 'fDetectionUpdateTimeMin''   aiformulas.cpp:132
namespace f4m_1429e2cc0 {
// src: PC_PDB_2019 0x1429e2cc0: fDetectionUpdateTimeMin. One definition, two functions: its dynamic initializer 0x1429e2cc0 and its atexit
// destructor 0x142b75850.
SettingT<GameSettingCollection> fDetectionUpdateTimeMin("fDetectionUpdateTimeMin", 1.0f);
}   // namespace f4m_1429e2cc0

// @f4 0x1429e2d20
// `dynamic initializer for 'fDetectionUpdateTimeMinComplex''   aiformulas.cpp:134
namespace f4m_1429e2d30 {
// src: PC_PDB_2019 0x1429e2d30: fDetectionUpdateTimeMinComplex. One definition, two functions: its dynamic initializer 0x1429e2d30 and its atexit
// destructor 0x142b75890.
SettingT<GameSettingCollection> fDetectionUpdateTimeMinComplex("fDetectionUpdateTimeMinComplex", 2.5f);
}   // namespace f4m_1429e2d30

// @f4 0x1429e2d90
// `dynamic initializer for 'fDetectionViewCone''   aiformulas.cpp:104
namespace f4m_1429e2da0 {
// src: PC_PDB_2019 0x1429e2da0: fDetectionViewCone. One definition, two functions: its dynamic initializer 0x1429e2da0 and its atexit
// destructor 0x142b758d0.
SettingT<GameSettingCollection> fDetectionViewCone("fDetectionViewCone", 190.0f);
}   // namespace f4m_1429e2da0

// @f4 0x1429e2e00
// `dynamic initializer for 'fDetectionVisualDistanceAngle''   aiformulas.cpp:139
namespace f4m_1429e2e10 {
// src: PC_PDB_2019 0x1429e2e10: fDetectionVisualDistanceAngle. One definition, two functions: its dynamic initializer 0x1429e2e10 and its atexit
// destructor 0x142b75910.
SettingT<GameSettingCollection> fDetectionVisualDistanceAngle("fDetectionVisualDistanceAngle", 30.0f);
}   // namespace f4m_1429e2e10

// @f4 0x1429e2e70
// `dynamic initializer for 'fDetectionVisualDistanceAngleDownMax''   aiformulas.cpp:145
namespace f4m_1429e2e80 {
// src: PC_PDB_2019 0x1429e2e80: fDetectionVisualDistanceAngleDownMax. One definition, two functions: its dynamic initializer 0x1429e2e80 and its atexit
// destructor 0x142b75950.
SettingT<GameSettingCollection> fDetectionVisualDistanceAngleDownMax("fDetectionVisualDistanceAngleDownMax", 60.0f);
}   // namespace f4m_1429e2e80

// @f4 0x1429e2ee0
// `dynamic initializer for 'fDetectionVisualDistanceAngleDownMin''   aiformulas.cpp:144
namespace f4m_1429e2ef0 {
// src: PC_PDB_2019 0x1429e2ef0: fDetectionVisualDistanceAngleDownMin. One definition, two functions: its dynamic initializer 0x1429e2ef0 and its atexit
// destructor 0x142b75990.
SettingT<GameSettingCollection> fDetectionVisualDistanceAngleDownMin("fDetectionVisualDistanceAngleDownMin", 15.0f);
}   // namespace f4m_1429e2ef0

// @f4 0x1429e2f50
// `dynamic initializer for 'fDetectionVisualDistanceAngleUpMax''   aiformulas.cpp:143
namespace f4m_1429e2f60 {
// src: PC_PDB_2019 0x1429e2f60: fDetectionVisualDistanceAngleUpMax. One definition, two functions: its dynamic initializer 0x1429e2f60 and its atexit
// destructor 0x142b759d0.
SettingT<GameSettingCollection> fDetectionVisualDistanceAngleUpMax("fDetectionVisualDistanceAngleUpMax", 45.0f);
}   // namespace f4m_1429e2f60

// @f4 0x1429e2fc0
// `dynamic initializer for 'fDetectionVisualDistanceAngleUpMin''   aiformulas.cpp:142
namespace f4m_1429e2fd0 {
// src: PC_PDB_2019 0x1429e2fd0: fDetectionVisualDistanceAngleUpMin. One definition, two functions: its dynamic initializer 0x1429e2fd0 and its atexit
// destructor 0x142b75a10.
SettingT<GameSettingCollection> fDetectionVisualDistanceAngleUpMin("fDetectionVisualDistanceAngleUpMin", 15.0f);
}   // namespace f4m_1429e2fd0

// @f4 0x1429e3030
// `dynamic initializer for 'fDetectionVisualDistanceDownMult''   aiformulas.cpp:147
namespace f4m_1429e3040 {
// src: PC_PDB_2019 0x1429e3040: fDetectionVisualDistanceDownMult. One definition, two functions: its dynamic initializer 0x1429e3040 and its atexit
// destructor 0x142b75a50.
SettingT<GameSettingCollection> fDetectionVisualDistanceDownMult("fDetectionVisualDistanceDownMult", 0.1f);
}   // namespace f4m_1429e3040

// @f4 0x1429e30a0
// `dynamic initializer for 'fDetectionVisualDistanceMultExterior''   aiformulas.cpp:140
namespace f4m_1429e30b0 {
// src: PC_PDB_2019 0x1429e30b0: fDetectionVisualDistanceMultExterior. One definition, two functions: its dynamic initializer 0x1429e30b0 and its atexit
// destructor 0x142b75a90.
SettingT<GameSettingCollection> fDetectionVisualDistanceMultExterior("fDetectionVisualDistanceMultExterior", 0.33f);
}   // namespace f4m_1429e30b0

// @f4 0x1429e3110
// `dynamic initializer for 'fDetectionVisualDistanceMultInterior''   aiformulas.cpp:141
namespace f4m_1429e3120 {
// src: PC_PDB_2019 0x1429e3120: fDetectionVisualDistanceMultInterior. One definition, two functions: its dynamic initializer 0x1429e3120 and its atexit
// destructor 0x142b75ad0.
SettingT<GameSettingCollection> fDetectionVisualDistanceMultInterior("fDetectionVisualDistanceMultInterior", 0.33f);
}   // namespace f4m_1429e3120

// @f4 0x1429e3180
// `dynamic initializer for 'fDetectionVisualDistanceUpMult''   aiformulas.cpp:146
namespace f4m_1429e3190 {
// src: PC_PDB_2019 0x1429e3190: fDetectionVisualDistanceUpMult. One definition, two functions: its dynamic initializer 0x1429e3190 and its atexit
// destructor 0x142b75b10.
SettingT<GameSettingCollection> fDetectionVisualDistanceUpMult("fDetectionVisualDistanceUpMult", 0.1f);
}   // namespace f4m_1429e3190

// @f4 0x1429e31f0
// `dynamic initializer for 'fDialogueCameraPlayerAngleTolerance''   aiformulas.cpp:686
namespace f4m_1429e3200 {
// src: PC_PDB_2019 0x1429e3200: fDialogueCameraPlayerAngleTolerance. One definition, two functions: its dynamic initializer 0x1429e3200 and its atexit
// destructor 0x142b75b50.
SettingT<GameSettingCollection> fDialogueCameraPlayerAngleTolerance("fDialogueCameraPlayerAngleTolerance", 10.0f);
}   // namespace f4m_1429e3200

// @f4 0x1429e3260
// `dynamic initializer for 'fDirectionalFogPower''   aiformulas.cpp:168
namespace f4m_1429e3270 {
// src: PC_PDB_2019 0x1429e3270: fDirectionalFogPower. One definition, two functions: its dynamic initializer 0x1429e3270 and its atexit
// destructor 0x142b75b90.
SettingT<GameSettingCollection> fDirectionalFogPower("fDirectionalFogPower", 8.0f);
}   // namespace f4m_1429e3270

// @f4 0x1429e32d0
// `dynamic initializer for 'fDistanceExteriorReactCombat''   aiformulas.cpp:496
namespace f4m_1429e32e0 {
// src: PC_PDB_2019 0x1429e32e0: fDistanceExteriorReactCombat. One definition, two functions: its dynamic initializer 0x1429e32e0 and its atexit
// destructor 0x142b75bd0.
SettingT<GameSettingCollection> fDistanceExteriorReactCombat("fDistanceExteriorReactCombat", 600.0f);
}   // namespace f4m_1429e32e0

// @f4 0x1429e3340
// `dynamic initializer for 'fDistanceInteriorReactCombat''   aiformulas.cpp:497
namespace f4m_1429e3350 {
// src: PC_PDB_2019 0x1429e3350: fDistanceInteriorReactCombat. One definition, two functions: its dynamic initializer 0x1429e3350 and its atexit
// destructor 0x142b75c10.
SettingT<GameSettingCollection> fDistanceInteriorReactCombat("fDistanceInteriorReactCombat", 300.0f);
}   // namespace f4m_1429e3350

// @f4 0x1429e33b0
// `dynamic initializer for 'fDistanceProjectileExplosionDetection''   aiformulas.cpp:335
namespace f4m_1429e33c0 {
// src: PC_PDB_2019 0x1429e33c0: fDistanceProjectileExplosionDetection. One definition, two functions: its dynamic initializer 0x1429e33c0 and its atexit
// destructor 0x142b75c50.
SettingT<GameSettingCollection> fDistanceProjectileExplosionDetection("fDistanceProjectileExplosionDetection", 400.0f);
}   // namespace f4m_1429e33c0

// @f4 0x1429e3420
// `dynamic initializer for 'fDistanceforAttractionObject''   aiformulas.cpp:330
namespace f4m_1429e3430 {
// src: PC_PDB_2019 0x1429e3430: fDistanceforAttractionObject. One definition, two functions: its dynamic initializer 0x1429e3430 and its atexit
// destructor 0x142b75c90.
SettingT<GameSettingCollection> fDistanceforAttractionObject("fDistanceforAttractionObject", 600.0f);
}   // namespace f4m_1429e3430

// @f4 0x1429e3490
// `dynamic initializer for 'fDistancetoPlayerforConversations''   aiformulas.cpp:329
namespace f4m_1429e34a0 {
// src: PC_PDB_2019 0x1429e34a0: fDistancetoPlayerforConversations. One definition, two functions: its dynamic initializer 0x1429e34a0 and its atexit
// destructor 0x142b75cd0.
SettingT<GameSettingCollection> fDistancetoPlayerforConversations("fDistancetoPlayerforConversations", 3000.0f);
}   // namespace f4m_1429e34a0

// @f4 0x1429e3500
// `dynamic initializer for 'fDrinkRepeatRate''   aiformulas.cpp:193
namespace f4m_1429e3510 {
// src: PC_PDB_2019 0x1429e3510: fDrinkRepeatRate. One definition, two functions: its dynamic initializer 0x1429e3510 and its atexit
// destructor 0x142b75d10.
SettingT<GameSettingCollection> fDrinkRepeatRate("fDrinkRepeatRate", 1.0f);
}   // namespace f4m_1429e3510

// @f4 0x1429e3570
// `dynamic initializer for 'fDyingTimer''   aiformulas.cpp:512
namespace f4m_1429e3580 {
// src: PC_PDB_2019 0x1429e3580: fDyingTimer. One definition, two functions: its dynamic initializer 0x1429e3580 and its atexit
// destructor 0x142b75d50.
SettingT<GameSettingCollection> fDyingTimer("fDyingTimer", 3.0f);
}   // namespace f4m_1429e3580

// @f4 0x1429e35e0
// `dynamic initializer for 'fEssentialDownCombatHealthRegenMult''   aiformulas.cpp:1576
namespace f4m_1429e35f0 {
// src: PC_PDB_2019 0x1429e35f0: fEssentialDownCombatHealthRegenMult. One definition, two functions: its dynamic initializer 0x1429e35f0 and its atexit
// destructor 0x142b75d90.
SettingT<GameSettingCollection> fEssentialDownCombatHealthRegenMult("fEssentialDownCombatHealthRegenMult", 0.75f);
}   // namespace f4m_1429e35f0

// @f4 0x1429e3650
// `dynamic initializer for 'fEssentialNPCMinimumHealth''   aiformulas.cpp:715
namespace f4m_1429e3660 {
// src: PC_PDB_2019 0x1429e3660: fEssentialNPCMinimumHealth. One definition, two functions: its dynamic initializer 0x1429e3660 and its atexit
// destructor 0x142b75dd0.
SettingT<GameSettingCollection> fEssentialNPCMinimumHealth("fEssentialNPCMinimumHealth", -30.0f);
}   // namespace f4m_1429e3660

// @f4 0x1429e36c0
// `dynamic initializer for 'fEssentialNonCombatFatigueRate''   aiformulas.cpp:1573
namespace f4m_1429e36d0 {
// src: PC_PDB_2019 0x1429e36d0: fEssentialNonCombatFatigueRate. One definition, two functions: its dynamic initializer 0x1429e36d0 and its atexit
// destructor 0x142b75e10.
SettingT<GameSettingCollection> fEssentialNonCombatFatigueRate("fEssentialNonCombatFatigueRate", 10.0f);
}   // namespace f4m_1429e36d0

// @f4 0x1429e3730
// `dynamic initializer for 'fEssentialNonCombatHealRateBonus''   aiformulas.cpp:716
namespace f4m_1429e3740 {
// src: PC_PDB_2019 0x1429e3740: fEssentialNonCombatHealRateBonus. One definition, two functions: its dynamic initializer 0x1429e3740 and its atexit
// destructor 0x142b75e50.
SettingT<GameSettingCollection> fEssentialNonCombatHealRateBonus("fEssentialNonCombatHealRateBonus", 5.0f);
}   // namespace f4m_1429e3740

// @f4 0x1429e37a0
// `dynamic initializer for 'fEssentialNonCombatRadsRate''   aiformulas.cpp:1572
namespace f4m_1429e37b0 {
// src: PC_PDB_2019 0x1429e37b0: fEssentialNonCombatRadsRate. One definition, two functions: its dynamic initializer 0x1429e37b0 and its atexit
// destructor 0x142b75e90.
SettingT<GameSettingCollection> fEssentialNonCombatRadsRate("fEssentialNonCombatRadsRate", 10.0f);
}   // namespace f4m_1429e37b0

// @f4 0x1429e3810
// `dynamic initializer for 'fEvaluatePackageTimer''   aiformulas.cpp:690
namespace f4m_1429e3820 {
// src: PC_PDB_2019 0x1429e3820: fEvaluatePackageTimer. One definition, two functions: its dynamic initializer 0x1429e3820 and its atexit
// destructor 0x142b75ed0.
SettingT<GameSettingCollection> fEvaluatePackageTimer("fEvaluatePackageTimer", 15.0f);
}   // namespace f4m_1429e3820

// @f4 0x1429e3880
// `dynamic initializer for 'fEvaluateProcedureTimer''   aiformulas.cpp:691
namespace f4m_1429e3890 {
// src: PC_PDB_2019 0x1429e3890: fEvaluateProcedureTimer. One definition, two functions: its dynamic initializer 0x1429e3890 and its atexit
// destructor 0x142b75f10.
SettingT<GameSettingCollection> fEvaluateProcedureTimer("fEvaluateProcedureTimer", 3.0f);
}   // namespace f4m_1429e3890

// @f4 0x1429e38f0
// `dynamic initializer for 'fFastWalkInterpolationBetweenWalkAndRun''   aiformulas.cpp:490
namespace f4m_1429e3900 {
// src: PC_PDB_2019 0x1429e3900: fFastWalkInterpolationBetweenWalkAndRun. One definition, two functions: its dynamic initializer 0x1429e3900 and its atexit
// destructor 0x142b75f50.
SettingT<GameSettingCollection> fFastWalkInterpolationBetweenWalkAndRun("fFastWalkInterpolationBetweenWalkAndRun", 0.25f);
}   // namespace f4m_1429e3900

// @f4 0x1429e3960
// `dynamic initializer for 'fFatigueAPCurve''   aiformulas.cpp:1752
namespace f4m_1429e3970 {
// src: PC_PDB_2019 0x1429e3970: fFatigueAPCurve. One definition, two functions: its dynamic initializer 0x1429e3970 and its atexit
// destructor 0x142b75f90.
SettingT<GameSettingCollection> fFatigueAPCurve("fFatigueAPCurve", 1.0f);
}   // namespace f4m_1429e3970

// @f4 0x1429e39d0
// `dynamic initializer for 'fFatigueAPMin''   aiformulas.cpp:1751
namespace f4m_1429e39e0 {
// src: PC_PDB_2019 0x1429e39e0: fFatigueAPMin. One definition, two functions: its dynamic initializer 0x1429e39e0 and its atexit
// destructor 0x142b75fd0.
SettingT<GameSettingCollection> fFatigueAPMin("fFatigueAPMin", 0.0f);
}   // namespace f4m_1429e39e0

// @f4 0x1429e3a40
// `dynamic initializer for 'fFavorCostActivator''   aiformulas.cpp:238
namespace f4m_1429e3a50 {
// src: PC_PDB_2019 0x1429e3a50: fFavorCostActivator. One definition, two functions: its dynamic initializer 0x1429e3a50 and its atexit
// destructor 0x142b76010.
SettingT<GameSettingCollection> fFavorCostActivator("fFavorCostActivator", 5.0f);
}   // namespace f4m_1429e3a50

// @f4 0x1429e3ab0
// `dynamic initializer for 'fFavorCostAttack''   aiformulas.cpp:239
namespace f4m_1429e3ac0 {
// src: PC_PDB_2019 0x1429e3ac0: fFavorCostAttack. One definition, two functions: its dynamic initializer 0x1429e3ac0 and its atexit
// destructor 0x142b76050.
SettingT<GameSettingCollection> fFavorCostAttack("fFavorCostAttack", 50.0f);
}   // namespace f4m_1429e3ac0

// @f4 0x1429e3b20
// `dynamic initializer for 'fFavorCostAttackCrimeMult''   aiformulas.cpp:241
namespace f4m_1429e3b30 {
// src: PC_PDB_2019 0x1429e3b30: fFavorCostAttackCrimeMult. One definition, two functions: its dynamic initializer 0x1429e3b30 and its atexit
// destructor 0x142b76090.
SettingT<GameSettingCollection> fFavorCostAttackCrimeMult("fFavorCostAttackCrimeMult", 3.0f);
}   // namespace f4m_1429e3b30

// @f4 0x1429e3b90
// `dynamic initializer for 'fFavorCostLoadDoor''   aiformulas.cpp:236
namespace f4m_1429e3ba0 {
// src: PC_PDB_2019 0x1429e3ba0: fFavorCostLoadDoor. One definition, two functions: its dynamic initializer 0x1429e3ba0 and its atexit
// destructor 0x142b760d0.
SettingT<GameSettingCollection> fFavorCostLoadDoor("fFavorCostLoadDoor", 10.0f);
}   // namespace f4m_1429e3ba0

// @f4 0x1429e3c00
// `dynamic initializer for 'fFavorCostNonLoadDoor''   aiformulas.cpp:237
namespace f4m_1429e3c10 {
// src: PC_PDB_2019 0x1429e3c10: fFavorCostNonLoadDoor. One definition, two functions: its dynamic initializer 0x1429e3c10 and its atexit
// destructor 0x142b76110.
SettingT<GameSettingCollection> fFavorCostNonLoadDoor("fFavorCostNonLoadDoor", 0.0f);
}   // namespace f4m_1429e3c10

// @f4 0x1429e3c70
// `dynamic initializer for 'fFavorCostOwnedDoorMult''   aiformulas.cpp:233
namespace f4m_1429e3c80 {
// src: PC_PDB_2019 0x1429e3c80: fFavorCostOwnedDoorMult. One definition, two functions: its dynamic initializer 0x1429e3c80 and its atexit
// destructor 0x142b76150.
SettingT<GameSettingCollection> fFavorCostOwnedDoorMult("fFavorCostOwnedDoorMult", 2.0f);
}   // namespace f4m_1429e3c80

// @f4 0x1429e3ce0
// `dynamic initializer for 'fFavorCostStealContainerCrime''   aiformulas.cpp:240
namespace f4m_1429e3cf0 {
// src: PC_PDB_2019 0x1429e3cf0: fFavorCostStealContainerCrime. One definition, two functions: its dynamic initializer 0x1429e3cf0 and its atexit
// destructor 0x142b76190.
SettingT<GameSettingCollection> fFavorCostStealContainerCrime("fFavorCostStealContainerCrime", 25.0f);
}   // namespace f4m_1429e3cf0

// @f4 0x1429e3d50
// `dynamic initializer for 'fFavorCostStealContainerMult''   aiformulas.cpp:235
namespace f4m_1429e3d60 {
// src: PC_PDB_2019 0x1429e3d60: fFavorCostStealContainerMult. One definition, two functions: its dynamic initializer 0x1429e3d60 and its atexit
// destructor 0x142b761d0.
SettingT<GameSettingCollection> fFavorCostStealContainerMult("fFavorCostStealContainerMult", 1.0f);
}   // namespace f4m_1429e3d60

// @f4 0x1429e3dc0
// `dynamic initializer for 'fFavorCostStealObjectMult''   aiformulas.cpp:231
namespace f4m_1429e3dd0 {
// src: PC_PDB_2019 0x1429e3dd0: fFavorCostStealObjectMult. One definition, two functions: its dynamic initializer 0x1429e3dd0 and its atexit
// destructor 0x142b76210.
SettingT<GameSettingCollection> fFavorCostStealObjectMult("fFavorCostStealObjectMult", 1.0f);
}   // namespace f4m_1429e3dd0

// @f4 0x1429e3e30
// `dynamic initializer for 'fFavorCostTakeObject''   aiformulas.cpp:230
namespace f4m_1429e3e40 {
// src: PC_PDB_2019 0x1429e3e40: fFavorCostTakeObject. One definition, two functions: its dynamic initializer 0x1429e3e40 and its atexit
// destructor 0x142b76250.
SettingT<GameSettingCollection> fFavorCostTakeObject("fFavorCostTakeObject", 5.0f);
}   // namespace f4m_1429e3e40

// @f4 0x1429e3ea0
// `dynamic initializer for 'fFavorCostUnlockContainer''   aiformulas.cpp:234
namespace f4m_1429e3eb0 {
// src: PC_PDB_2019 0x1429e3eb0: fFavorCostUnlockContainer. One definition, two functions: its dynamic initializer 0x1429e3eb0 and its atexit
// destructor 0x142b76290.
SettingT<GameSettingCollection> fFavorCostUnlockContainer("fFavorCostUnlockContainer", 25.0f);
}   // namespace f4m_1429e3eb0

// @f4 0x1429e3f10
// `dynamic initializer for 'fFavorCostUnlockDoor''   aiformulas.cpp:232
namespace f4m_1429e3f20 {
// src: PC_PDB_2019 0x1429e3f20: fFavorCostUnlockDoor. One definition, two functions: its dynamic initializer 0x1429e3f20 and its atexit
// destructor 0x142b762d0.
SettingT<GameSettingCollection> fFavorCostUnlockDoor("fFavorCostUnlockDoor", 25.0f);
}   // namespace f4m_1429e3f20

// @f4 0x1429e3f80
// `dynamic initializer for 'fFavorEventStopDistance''   aiformulas.cpp:248
namespace f4m_1429e3f90 {
// src: PC_PDB_2019 0x1429e3f90: fFavorEventStopDistance. One definition, two functions: its dynamic initializer 0x1429e3f90 and its atexit
// destructor 0x142b76310.
SettingT<GameSettingCollection> fFavorEventStopDistance("fFavorEventStopDistance", 650.0f);
}   // namespace f4m_1429e3f90

// @f4 0x1429e3ff0
// `dynamic initializer for 'fFavorEventTriggerDistance''   aiformulas.cpp:247
namespace f4m_1429e4000 {
// src: PC_PDB_2019 0x1429e4000: fFavorEventTriggerDistance. One definition, two functions: its dynamic initializer 0x1429e4000 and its atexit
// destructor 0x142b76350.
SettingT<GameSettingCollection> fFavorEventTriggerDistance("fFavorEventTriggerDistance", 220.0f);
}   // namespace f4m_1429e4000

// @f4 0x1429e4060
// `dynamic initializer for 'fFavorRequestRadius''   aiformulas.cpp:244
namespace f4m_1429e4070 {
// src: PC_PDB_2019 0x1429e4070: fFavorRequestRadius. One definition, two functions: its dynamic initializer 0x1429e4070 and its atexit
// destructor 0x142b76390.
SettingT<GameSettingCollection> fFavorRequestRadius("fFavorRequestRadius", 1000.0f);
}   // namespace f4m_1429e4070

// @f4 0x1429e40d0
// `dynamic initializer for 'fFavorRequestWaitTimer''   aiformulas.cpp:243
namespace f4m_1429e40e0 {
// src: PC_PDB_2019 0x1429e40e0: fFavorRequestWaitTimer. One definition, two functions: its dynamic initializer 0x1429e40e0 and its atexit
// destructor 0x142b763d0.
SettingT<GameSettingCollection> fFavorRequestWaitTimer("fFavorRequestWaitTimer", 20.0f);
}   // namespace f4m_1429e40e0

// @f4 0x1429e4140
// `dynamic initializer for 'fFleeIsSafeTimer''   aiformulas.cpp:499
namespace f4m_1429e4150 {
// src: PC_PDB_2019 0x1429e4150: fFleeIsSafeTimer. One definition, two functions: its dynamic initializer 0x1429e4150 and its atexit
// destructor 0x142b76410.
SettingT<GameSettingCollection> fFleeIsSafeTimer("fFleeIsSafeTimer", 30.0f);
}   // namespace f4m_1429e4150

// @f4 0x1429e41b0
// `dynamic initializer for 'fFlyingActorDefaultTurningSpeed''   aiformulas.cpp:485
namespace f4m_1429e41c0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1(void*);
};

extern Object* SettingT_pCollection_2;
extern __declspec(thread) int etMemContextS;
extern float DAT_14371b690;
extern float DEG_90_f;
extern unsigned char fFlyingActorDefaultTurningSpeed_f[];
void SettingT_InitCollection_2(float);
void atexit_f(void (*)());
void destroy_fFlyingActorDefaultTurningSpeed();

void init_fFlyingActorDefaultTurningSpeed()
{
    DAT_14371b690 = DEG_90_f;
    int value = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2(DEG_90_f);
    SettingT_pCollection_2->vf1(fFlyingActorDefaultTurningSpeed_f);
    etMemContextS = value;
    atexit_f(destroy_fFlyingActorDefaultTurningSpeed);
}
}   // namespace f4m_1429e41c0

// @f4 0x1429e4230
// `dynamic initializer for 'fFollowExtraCatchUpSpeedMult''   aiformulas.cpp:667
namespace f4m_1429e4240 {
// src: PC_PDB_2019 0x1429e4240: fFollowExtraCatchUpSpeedMult. One definition, two functions: its dynamic initializer 0x1429e4240 and its atexit
// destructor 0x142b76490.
SettingT<GameSettingCollection> fFollowExtraCatchUpSpeedMult("fFollowExtraCatchUpSpeedMult", 0.2f);
}   // namespace f4m_1429e4240

// @f4 0x1429e42a0
// `dynamic initializer for 'fFollowMatchSpeedZoneWidth''   aiformulas.cpp:666
namespace f4m_1429e42b0 {
// src: PC_PDB_2019 0x1429e42b0: fFollowMatchSpeedZoneWidth. One definition, two functions: its dynamic initializer 0x1429e42b0 and its atexit
// destructor 0x142b764d0.
SettingT<GameSettingCollection> fFollowMatchSpeedZoneWidth("fFollowMatchSpeedZoneWidth", 128.0f);
}   // namespace f4m_1429e42b0

// @f4 0x1429e4310
// `dynamic initializer for 'fFollowMaxRadiusPadding''   aiformulas.cpp:672
namespace f4m_1429e4320 {
// src: PC_PDB_2019 0x1429e4320: fFollowMaxRadiusPadding. One definition, two functions: its dynamic initializer 0x1429e4320 and its atexit
// destructor 0x142b76510.
SettingT<GameSettingCollection> fFollowMaxRadiusPadding("fFollowMaxRadiusPadding", 50.0f);
}   // namespace f4m_1429e4320

// @f4 0x1429e4380
// `dynamic initializer for 'fFollowMinRadiusPadding''   aiformulas.cpp:671
namespace f4m_1429e4390 {
// src: PC_PDB_2019 0x1429e4390: fFollowMinRadiusPadding. One definition, two functions: its dynamic initializer 0x1429e4390 and its atexit
// destructor 0x142b76550.
SettingT<GameSettingCollection> fFollowMinRadiusPadding("fFollowMinRadiusPadding", 50.0f);
}   // namespace f4m_1429e4390

// @f4 0x1429e43f0
// `dynamic initializer for 'fFollowRunMaxSpeedupMultiplier''   aiformulas.cpp:661
namespace f4m_1429e4400 {
// src: PC_PDB_2019 0x1429e4400: fFollowRunMaxSpeedupMultiplier. One definition, two functions: its dynamic initializer 0x1429e4400 and its atexit
// destructor 0x142b76590.
SettingT<GameSettingCollection> fFollowRunMaxSpeedupMultiplier("fFollowRunMaxSpeedupMultiplier", 1.25f);
}   // namespace f4m_1429e4400

// @f4 0x1429e4460
// `dynamic initializer for 'fFollowRunMinSlowdownMultiplier''   aiformulas.cpp:662
namespace f4m_1429e4470 {
// src: PC_PDB_2019 0x1429e4470: fFollowRunMinSlowdownMultiplier. One definition, two functions: its dynamic initializer 0x1429e4470 and its atexit
// destructor 0x142b765d0.
SettingT<GameSettingCollection> fFollowRunMinSlowdownMultiplier("fFollowRunMinSlowdownMultiplier", 0.9f);
}   // namespace f4m_1429e4470

// @f4 0x1429e44d0
// `dynamic initializer for 'fFollowSlowdownZoneWidth''   aiformulas.cpp:663
namespace f4m_1429e44e0 {
// src: PC_PDB_2019 0x1429e44e0: fFollowSlowdownZoneWidth. One definition, two functions: its dynamic initializer 0x1429e44e0 and its atexit
// destructor 0x142b76610.
SettingT<GameSettingCollection> fFollowSlowdownZoneWidth("fFollowSlowdownZoneWidth", 150.0f);
}   // namespace f4m_1429e44e0

// @f4 0x1429e4540
// `dynamic initializer for 'fFollowSpaceBetweenFollowers''   aiformulas.cpp:668
namespace f4m_1429e4550 {
// src: PC_PDB_2019 0x1429e4550: fFollowSpaceBetweenFollowers. One definition, two functions: its dynamic initializer 0x1429e4550 and its atexit
// destructor 0x142b76650.
SettingT<GameSettingCollection> fFollowSpaceBetweenFollowers("fFollowSpaceBetweenFollowers", 100.0f);
}   // namespace f4m_1429e4550

// @f4 0x1429e45b0
// `dynamic initializer for 'fFollowStartSprintDistance''   aiformulas.cpp:670
namespace f4m_1429e45c0 {
// src: PC_PDB_2019 0x1429e45c0: fFollowStartSprintDistance. One definition, two functions: its dynamic initializer 0x1429e45c0 and its atexit
// destructor 0x142b76690.
SettingT<GameSettingCollection> fFollowStartSprintDistance("fFollowStartSprintDistance", 500.0f);
}   // namespace f4m_1429e45c0

// @f4 0x1429e4620
// `dynamic initializer for 'fFollowStopZoneMinMult''   aiformulas.cpp:664
namespace f4m_1429e4630 {
// src: PC_PDB_2019 0x1429e4630: fFollowStopZoneMinMult. One definition, two functions: its dynamic initializer 0x1429e4630 and its atexit
// destructor 0x142b766d0.
SettingT<GameSettingCollection> fFollowStopZoneMinMult("fFollowStopZoneMinMult", 0.5f);
}   // namespace f4m_1429e4630

// @f4 0x1429e4690
// `dynamic initializer for 'fFollowWalkMaxPlayerinDialogueDistance''   aiformulas.cpp:675
namespace f4m_1429e46a0 {
// src: PC_PDB_2019 0x1429e46a0: fFollowWalkMaxPlayerinDialogueDistance. One definition, two functions: its dynamic initializer 0x1429e46a0 and its atexit
// destructor 0x142b76710.
SettingT<GameSettingCollection> fFollowWalkMaxPlayerinDialogueDistance("fFollowWalkMaxPlayerinDialogueDistance", 400.0f);
}   // namespace f4m_1429e46a0

// @f4 0x1429e4700
// `dynamic initializer for 'fFollowWalkMaxSpeedupMultiplier''   aiformulas.cpp:659
namespace f4m_1429e4710 {
// src: PC_PDB_2019 0x1429e4710: fFollowWalkMaxSpeedupMultiplier. One definition, two functions: its dynamic initializer 0x1429e4710 and its atexit
// destructor 0x142b76750.
SettingT<GameSettingCollection> fFollowWalkMaxSpeedupMultiplier("fFollowWalkMaxSpeedupMultiplier", 1.5f);
}   // namespace f4m_1429e4710

// @f4 0x1429e4770
// `dynamic initializer for 'fFollowWalkMinPlayerinDialogueDistance''   aiformulas.cpp:674
namespace f4m_1429e4780 {
// src: PC_PDB_2019 0x1429e4780: fFollowWalkMinPlayerinDialogueDistance. One definition, two functions: its dynamic initializer 0x1429e4780 and its atexit
// destructor 0x142b76790.
SettingT<GameSettingCollection> fFollowWalkMinPlayerinDialogueDistance("fFollowWalkMinPlayerinDialogueDistance", 300.0f);
}   // namespace f4m_1429e4780

// @f4 0x1429e47e0
// `dynamic initializer for 'fFollowWalkMinSlowdownMultiplier''   aiformulas.cpp:660
namespace f4m_1429e47f0 {
// src: PC_PDB_2019 0x1429e47f0: fFollowWalkMinSlowdownMultiplier. One definition, two functions: its dynamic initializer 0x1429e47f0 and its atexit
// destructor 0x142b767d0.
SettingT<GameSettingCollection> fFollowWalkMinSlowdownMultiplier("fFollowWalkMinSlowdownMultiplier", 0.75f);
}   // namespace f4m_1429e47f0

// @f4 0x1429e4850
// `dynamic initializer for 'fFollowWalkZoneMult''   aiformulas.cpp:665
namespace f4m_1429e4860 {
// src: PC_PDB_2019 0x1429e4860: fFollowWalkZoneMult. One definition, two functions: its dynamic initializer 0x1429e4860 and its atexit
// destructor 0x142b76810.
SettingT<GameSettingCollection> fFollowWalkZoneMult("fFollowWalkZoneMult", 1.0f);
}   // namespace f4m_1429e4860

// @f4 0x1429e48c0
// `dynamic initializer for 'fFollowerSpacingAtTeleportDoors''   aiformulas.cpp:669
namespace f4m_1429e48d0 {
// src: PC_PDB_2019 0x1429e48d0: fFollowerSpacingAtTeleportDoors. One definition, two functions: its dynamic initializer 0x1429e48d0 and its atexit
// destructor 0x142b76850.
SettingT<GameSettingCollection> fFollowerSpacingAtTeleportDoors("fFollowerSpacingAtDoors", 200.0f);
}   // namespace f4m_1429e48d0

// @f4 0x1429e4930
// `dynamic initializer for 'fFriendHitTimer''   aiformulas.cpp:293
namespace f4m_1429e4940 {
// src: PC_PDB_2019 0x1429e4940: fFriendHitTimer. One definition, two functions: its dynamic initializer 0x1429e4940 and its atexit
// destructor 0x142b76890.
SettingT<GameSettingCollection> fFriendHitTimer("fFriendHitTimer", 10.0f);
}   // namespace f4m_1429e4940

// @f4 0x1429e49a0
// `dynamic initializer for 'fFriendMinimumLastHitTime''   aiformulas.cpp:294
namespace f4m_1429e49b0 {
// src: PC_PDB_2019 0x1429e49b0: fFriendMinimumLastHitTime. One definition, two functions: its dynamic initializer 0x1429e49b0 and its atexit
// destructor 0x142b768d0.
SettingT<GameSettingCollection> fFriendMinimumLastHitTime("fFriendMinimumLastHitTime", 0.5f);
}   // namespace f4m_1429e49b0

// @f4 0x1429e4a10
// `dynamic initializer for 'fFurnitureEntryHolsterDistance''   aiformulas.cpp:687
namespace f4m_1429e4a20 {
// src: PC_PDB_2019 0x1429e4a20: fFurnitureEntryHolsterDistance. One definition, two functions: its dynamic initializer 0x1429e4a20 and its atexit
// destructor 0x142b76910.
SettingT<GameSettingCollection> fFurnitureEntryHolsterDistance("fFurnitureEntryHolsterDistance", 275.0f);
}   // namespace f4m_1429e4a20

// @f4 0x1429e4a80
// `dynamic initializer for 'fFurnitureMarkerAngleTolerance''   aiformulas.cpp:681
namespace f4m_1429e4a90 {
// src: PC_PDB_2019 0x1429e4a90: fFurnitureMarkerAngleTolerance. One definition, two functions: its dynamic initializer 0x1429e4a90 and its atexit
// destructor 0x142b76950.
SettingT<GameSettingCollection> fFurnitureMarkerAngleTolerance("fFurnitureMarkerAngleTolerance", 1.0f);
}   // namespace f4m_1429e4a90

// @f4 0x1429e4af0
// `dynamic initializer for 'fFurnitureScaleAnimDurationNPC''   aiformulas.cpp:720
namespace f4m_1429e4b00 {
// src: PC_PDB_2019 0x1429e4b00: fFurnitureScaleAnimDurationNPC. One definition, two functions: its dynamic initializer 0x1429e4b00 and its atexit
// destructor 0x142b76990.
SettingT<GameSettingCollection> fFurnitureScaleAnimDurationNPC("fFurnitureScaleAnimDurationNPC", 0.5f);
}   // namespace f4m_1429e4b00

// @f4 0x1429e4b60
// `dynamic initializer for 'fFurnitureScaleAnimDurationPlayer''   aiformulas.cpp:721
namespace f4m_1429e4b70 {
// src: PC_PDB_2019 0x1429e4b70: fFurnitureScaleAnimDurationPlayer. One definition, two functions: its dynamic initializer 0x1429e4b70 and its atexit
// destructor 0x142b769d0.
SettingT<GameSettingCollection> fFurnitureScaleAnimDurationPlayer("fFurnitureScaleAnimDurationPlayer", 0.01f);
}   // namespace f4m_1429e4b70

// @f4 0x1429e4bd0
// `dynamic initializer for 'fGuardPackageAttackRadiusMult''   aiformulas.cpp:570
namespace f4m_1429e4be0 {
// src: PC_PDB_2019 0x1429e4be0: fGuardPackageAttackRadiusMult. One definition, two functions: its dynamic initializer 0x1429e4be0 and its atexit
// destructor 0x142b76a10.
SettingT<GameSettingCollection> fGuardPackageAttackRadiusMult("fGuardPackageAttackRadiusMult", 0.25f);
}   // namespace f4m_1429e4be0

// @f4 0x1429e4c40
// `dynamic initializer for 'fGuardWarnApproachDistance''   aiformulas.cpp:558
namespace f4m_1429e4c50 {
// src: PC_PDB_2019 0x1429e4c50: fGuardWarnApproachDistance. One definition, two functions: its dynamic initializer 0x1429e4c50 and its atexit
// destructor 0x142b76a50.
SettingT<GameSettingCollection> fGuardWarnApproachDistance("fGuardWarnApproachDistance", 450.0f);
}   // namespace f4m_1429e4c50

// @f4 0x1429e4cb0
// `dynamic initializer for 'fGuardWarnStartApproachDistance''   aiformulas.cpp:559
namespace f4m_1429e4cc0 {
// src: PC_PDB_2019 0x1429e4cc0: fGuardWarnStartApproachDistance. One definition, two functions: its dynamic initializer 0x1429e4cc0 and its atexit
// destructor 0x142b76a90.
SettingT<GameSettingCollection> fGuardWarnStartApproachDistance("fGuardWarnStartApproachDistance", 950.0f);
}   // namespace f4m_1429e4cc0

// @f4 0x1429e4d20
// `dynamic initializer for 'fHeadTrackSpeedMax''   aiformulas.cpp:440
namespace f4m_1429e4d30 {
// src: PC_PDB_2019 0x1429e4d30: fHeadTrackSpeedMax. One definition, two functions: its dynamic initializer 0x1429e4d30 and its atexit
// destructor 0x142b76ad0.
SettingT<GameSettingCollection> fHeadTrackSpeedMax("fHeadTrackSpeedMax", 150.0f);
}   // namespace f4m_1429e4d30

// @f4 0x1429e4d90
// `dynamic initializer for 'fHeadTrackSpeedMaxAngle''   aiformulas.cpp:442
namespace f4m_1429e4da0 {
// src: PC_PDB_2019 0x1429e4da0: fHeadTrackSpeedMaxAngle. One definition, two functions: its dynamic initializer 0x1429e4da0 and its atexit
// destructor 0x142b76b10.
SettingT<GameSettingCollection> fHeadTrackSpeedMaxAngle("fHeadTrackSpeedMaxAngle", 40.0f);
}   // namespace f4m_1429e4da0

// @f4 0x1429e4e00
// `dynamic initializer for 'fHeadTrackSpeedMin''   aiformulas.cpp:439
namespace f4m_1429e4e10 {
// src: PC_PDB_2019 0x1429e4e10: fHeadTrackSpeedMin. One definition, two functions: its dynamic initializer 0x1429e4e10 and its atexit
// destructor 0x142b76b50.
SettingT<GameSettingCollection> fHeadTrackSpeedMin("fHeadTrackSpeedMin", 50.0f);
}   // namespace f4m_1429e4e10

// @f4 0x1429e4e70
// `dynamic initializer for 'fHeadTrackSpeedMinAngle''   aiformulas.cpp:441
namespace f4m_1429e4e80 {
// src: PC_PDB_2019 0x1429e4e80: fHeadTrackSpeedMinAngle. One definition, two functions: its dynamic initializer 0x1429e4e80 and its atexit
// destructor 0x142b76b90.
SettingT<GameSettingCollection> fHeadTrackSpeedMinAngle("fHeadTrackSpeedMinAngle", 5.0f);
}   // namespace f4m_1429e4e80

// @f4 0x1429e4ee0
// `dynamic initializer for 'fHeadingMarkerAngleTolerance''   aiformulas.cpp:682
namespace f4m_1429e4ef0 {
// src: PC_PDB_2019 0x1429e4ef0: fHeadingMarkerAngleTolerance. One definition, two functions: its dynamic initializer 0x1429e4ef0 and its atexit
// destructor 0x142b76bd0.
SettingT<GameSettingCollection> fHeadingMarkerAngleTolerance("fHeadingMarkerAngleTolerance", 5.0f);
}   // namespace f4m_1429e4ef0

// @f4 0x1429e4f50
// `dynamic initializer for 'fHealthEnduranceMult''   aiformulas.cpp:1815
namespace f4m_1429e4f60 {
// src: PC_PDB_2019 0x1429e4f60: fHealthEnduranceMult. One definition, two functions: its dynamic initializer 0x1429e4f60 and its atexit
// destructor 0x142b76c10.
SettingT<GameSettingCollection> fHealthEnduranceMult("fHealthEnduranceMult", 0.5f);
}   // namespace f4m_1429e4f60

// @f4 0x1429e4fc0
// `dynamic initializer for 'fHealthEnduranceOffset''   aiformulas.cpp:1816
namespace f4m_1429e4fd0 {
// src: PC_PDB_2019 0x1429e4fd0: fHealthEnduranceOffset. One definition, two functions: its dynamic initializer 0x1429e4fd0 and its atexit
// destructor 0x142b76c50.
SettingT<GameSettingCollection> fHealthEnduranceOffset("fHealthEnduranceOffset", 5.0f);
}   // namespace f4m_1429e4fd0

// @f4 0x1429e5030
// `dynamic initializer for 'fHealthRegenDelayMax''   aiformulas.cpp:1560
namespace f4m_1429e5040 {
// src: PC_PDB_2019 0x1429e5040: fHealthRegenDelayMax. One definition, two functions: its dynamic initializer 0x1429e5040 and its atexit
// destructor 0x142b76c90.
SettingT<GameSettingCollection> fHealthRegenDelayMax("fHealthRegenDelayMax", 5.0f);
}   // namespace f4m_1429e5040

// @f4 0x1429e50a0
// `dynamic initializer for 'fIdleMarkerAngleTolerance''   aiformulas.cpp:683
namespace f4m_1429e50b0 {
// src: PC_PDB_2019 0x1429e50b0: fIdleMarkerAngleTolerance. One definition, two functions: its dynamic initializer 0x1429e50b0 and its atexit
// destructor 0x142b76cd0.
SettingT<GameSettingCollection> fIdleMarkerAngleTolerance("fIdleMarkerAngleTolerance", 1.0f);
}   // namespace f4m_1429e50b0

// @f4 0x1429e5110
// `dynamic initializer for 'fIntimidateConfidenceMultAverage''   aiformulas.cpp:262
namespace f4m_1429e5120 {
// src: PC_PDB_2019 0x1429e5120: fIntimidateConfidenceMultAverage. One definition, two functions: its dynamic initializer 0x1429e5120 and its atexit
// destructor 0x142b76d10.
SettingT<GameSettingCollection> fIntimidateConfidenceMultAverage("fIntimidateConfidenceMultAverage", 1.0f);
}   // namespace f4m_1429e5120

// @f4 0x1429e5180
// `dynamic initializer for 'fIntimidateConfidenceMultBrave''   aiformulas.cpp:263
namespace f4m_1429e5190 {
// src: PC_PDB_2019 0x1429e5190: fIntimidateConfidenceMultBrave. One definition, two functions: its dynamic initializer 0x1429e5190 and its atexit
// destructor 0x142b76d50.
SettingT<GameSettingCollection> fIntimidateConfidenceMultBrave("fIntimidateConfidenceMultBrave", 1.5f);
}   // namespace f4m_1429e5190

// @f4 0x1429e51f0
// `dynamic initializer for 'fIntimidateConfidenceMultCautious''   aiformulas.cpp:261
namespace f4m_1429e5200 {
// src: PC_PDB_2019 0x1429e5200: fIntimidateConfidenceMultCautious. One definition, two functions: its dynamic initializer 0x1429e5200 and its atexit
// destructor 0x142b76d90.
SettingT<GameSettingCollection> fIntimidateConfidenceMultCautious("fIntimidateConfidenceMultCautious", 0.5f);
}   // namespace f4m_1429e5200

// @f4 0x1429e5260
// `dynamic initializer for 'fIntimidateConfidenceMultCowardly''   aiformulas.cpp:260
namespace f4m_1429e5270 {
// src: PC_PDB_2019 0x1429e5270: fIntimidateConfidenceMultCowardly. One definition, two functions: its dynamic initializer 0x1429e5270 and its atexit
// destructor 0x142b76dd0.
SettingT<GameSettingCollection> fIntimidateConfidenceMultCowardly("fIntimidateConfidenceMultCowardly", 0.0f);
}   // namespace f4m_1429e5270

// @f4 0x1429e52d0
// `dynamic initializer for 'fIntimidateConfidenceMultFoolhardy''   aiformulas.cpp:264
namespace f4m_1429e52e0 {
// src: PC_PDB_2019 0x1429e52e0: fIntimidateConfidenceMultFoolhardy. One definition, two functions: its dynamic initializer 0x1429e52e0 and its atexit
// destructor 0x142b76e10.
SettingT<GameSettingCollection> fIntimidateConfidenceMultFoolhardy("fIntimidateConfidenceMultFoolhardy", 100.0f);
}   // namespace f4m_1429e52e0

// @f4 0x1429e5340
// `dynamic initializer for 'fIntimidateSpeechcraftCurve''   aiformulas.cpp:259
namespace f4m_1429e5350 {
// src: PC_PDB_2019 0x1429e5350: fIntimidateSpeechcraftCurve. One definition, two functions: its dynamic initializer 0x1429e5350 and its atexit
// destructor 0x142b76e50.
SettingT<GameSettingCollection> fIntimidateSpeechcraftCurve("fIntimidateSpeechcraftCurve", 1.5f);
}   // namespace f4m_1429e5350

// @f4 0x1429e53b0
// `dynamic initializer for 'fJogInterpolationBetweenWalkAndRun''   aiformulas.cpp:489
namespace f4m_1429e53c0 {
// src: PC_PDB_2019 0x1429e53c0: fJogInterpolationBetweenWalkAndRun. One definition, two functions: its dynamic initializer 0x1429e53c0 and its atexit
// destructor 0x142b76e90.
SettingT<GameSettingCollection> fJogInterpolationBetweenWalkAndRun("fJogInterpolationBetweenWalkAndRun", 0.5f);
}   // namespace f4m_1429e53c0

// @f4 0x1429e5420
// `dynamic initializer for 'fKarmaModKillingEvilActor''   aiformulas.cpp:651
namespace f4m_1429e5430 {
// src: PC_PDB_2019 0x1429e5430: fKarmaModKillingEvilActor. One definition, two functions: its dynamic initializer 0x1429e5430 and its atexit
// destructor 0x142b76ed0.
SettingT<GameSettingCollection> fKarmaModKillingEvilActor("fKarmaModKillingEvilActor", 1.0f);
}   // namespace f4m_1429e5430

// @f4 0x1429e5490
// `dynamic initializer for 'fKarmaModMurderingNonEvilCreature''   aiformulas.cpp:653
namespace f4m_1429e54a0 {
// src: PC_PDB_2019 0x1429e54a0: fKarmaModMurderingNonEvilCreature. One definition, two functions: its dynamic initializer 0x1429e54a0 and its atexit
// destructor 0x142b76f10.
SettingT<GameSettingCollection> fKarmaModMurderingNonEvilCreature("fKarmaModMurderingNonEvilCreature", -25.0f);
}   // namespace f4m_1429e54a0

// @f4 0x1429e5500
// `dynamic initializer for 'fKarmaModMurderingNonEvilNPC''   aiformulas.cpp:652
namespace f4m_1429e5510 {
// src: PC_PDB_2019 0x1429e5510: fKarmaModMurderingNonEvilNPC. One definition, two functions: its dynamic initializer 0x1429e5510 and its atexit
// destructor 0x142b76f50.
SettingT<GameSettingCollection> fKarmaModMurderingNonEvilNPC("fKarmaModMurderingNonEvilNPC", -100.0f);
}   // namespace f4m_1429e5510

// @f4 0x1429e5570
// `dynamic initializer for 'fKarmaModStealing''   aiformulas.cpp:654
namespace f4m_1429e5580 {
// src: PC_PDB_2019 0x1429e5580: fKarmaModStealing. One definition, two functions: its dynamic initializer 0x1429e5580 and its atexit
// destructor 0x142b76f90.
SettingT<GameSettingCollection> fKarmaModStealing("fKarmaModStealing", -5.0f);
}   // namespace f4m_1429e5580

// @f4 0x1429e55e0
// `dynamic initializer for 'fKillWitnessesTimerSetting''   aiformulas.cpp:551
namespace f4m_1429e55f0 {
// src: PC_PDB_2019 0x1429e55f0: fKillWitnessesTimerSetting. One definition, two functions: its dynamic initializer 0x1429e55f0 and its atexit
// destructor 0x142b76fd0.
SettingT<GameSettingCollection> fKillWitnessesTimerSetting("fKillWitnessesTimerSetting", 30.0f);
}   // namespace f4m_1429e55f0

// @f4 0x1429e5650
// `dynamic initializer for 'fLightLevelMuzzleFlashRadiusMax''   aiformulas.cpp:84
namespace f4m_1429e5660 {
// src: PC_PDB_2019 0x1429e5660: fLightLevelMuzzleFlashRadiusMax. One definition, two functions: its dynamic initializer 0x1429e5660 and its atexit
// destructor 0x142b77010.
SettingT<GameSettingCollection> fLightLevelMuzzleFlashRadiusMax("fLightLevelMuzzleFlashRadiusMax", 512.0f);
}   // namespace f4m_1429e5660

// @f4 0x1429e56c0
// `dynamic initializer for 'fLightLevelMuzzleFlashRadiusMin''   aiformulas.cpp:83
namespace f4m_1429e56d0 {
// src: PC_PDB_2019 0x1429e56d0: fLightLevelMuzzleFlashRadiusMin. One definition, two functions: its dynamic initializer 0x1429e56d0 and its atexit
// destructor 0x142b77050.
SettingT<GameSettingCollection> fLightLevelMuzzleFlashRadiusMin("fLightLevelMuzzleFlashRadiusMin", 0.0f);
}   // namespace f4m_1429e56d0

// @f4 0x1429e5730
// `dynamic initializer for 'fLightLevelMuzzleFlashRadiusMultMax''   aiformulas.cpp:86
namespace f4m_1429e5740 {
// src: PC_PDB_2019 0x1429e5740: fLightLevelMuzzleFlashRadiusMultMax. One definition, two functions: its dynamic initializer 0x1429e5740 and its atexit
// destructor 0x142b77090.
SettingT<GameSettingCollection> fLightLevelMuzzleFlashRadiusMultMax("fLightLevelMuzzleFlashRadiusMultMax", 1.0f);
}   // namespace f4m_1429e5740

// @f4 0x1429e57a0
// `dynamic initializer for 'fLightLevelMuzzleFlashRadiusMultMin''   aiformulas.cpp:85
namespace f4m_1429e57b0 {
// src: PC_PDB_2019 0x1429e57b0: fLightLevelMuzzleFlashRadiusMultMin. One definition, two functions: its dynamic initializer 0x1429e57b0 and its atexit
// destructor 0x142b770d0.
SettingT<GameSettingCollection> fLightLevelMuzzleFlashRadiusMultMin("fLightLevelMuzzleFlashRadiusMultMin", 0.0f);
}   // namespace f4m_1429e57b0

// @f4 0x1429e5810
// `dynamic initializer for 'fLightLevelMuzzleFlashTimeThreshold''   aiformulas.cpp:82
namespace f4m_1429e5820 {
// src: PC_PDB_2019 0x1429e5820: fLightLevelMuzzleFlashTimeThreshold. One definition, two functions: its dynamic initializer 0x1429e5820 and its atexit
// destructor 0x142b77110.
SettingT<GameSettingCollection> fLightLevelMuzzleFlashTimeThreshold("fLightLevelMuzzleFlashTimeThreshold", 1.5f);
}   // namespace f4m_1429e5820

// @f4 0x1429e5880
// `dynamic initializer for 'fLightRecalcTimer''   aiformulas.cpp:92
namespace f4m_1429e5890 {
// src: PC_PDB_2019 0x1429e5890: fLightRecalcTimer. One definition, two functions: its dynamic initializer 0x1429e5890 and its atexit
// destructor 0x142b77150.
SettingT<GameSettingCollection> fLightRecalcTimer("fLightRecalcTimer", 2.0f);
}   // namespace f4m_1429e5890

// @f4 0x1429e58f0
// `dynamic initializer for 'fLightRecalcTimerPlayer''   aiformulas.cpp:93
namespace f4m_1429e5900 {
// src: PC_PDB_2019 0x1429e5900: fLightRecalcTimerPlayer. One definition, two functions: its dynamic initializer 0x1429e5900 and its atexit
// destructor 0x142b77190.
SettingT<GameSettingCollection> fLightRecalcTimerPlayer("fLightRecalcTimerPlayer", 0.5f);
}   // namespace f4m_1429e5900

// @f4 0x1429e5960
// `dynamic initializer for 'fLockLevelBase''   aiformulas.cpp:369
namespace f4m_1429e5970 {
// src: PC_PDB_2019 0x1429e5970: fLockLevelBase. One definition, two functions: its dynamic initializer 0x1429e5970 and its atexit
// destructor 0x142b771d0.
SettingT<GameSettingCollection> fLockLevelBase("fLockLevelBase", 0.0f);
}   // namespace f4m_1429e5970

// @f4 0x1429e59d0
// `dynamic initializer for 'fLockLevelMult''   aiformulas.cpp:370
namespace f4m_1429e59e0 {
// src: PC_PDB_2019 0x1429e59e0: fLockLevelMult. One definition, two functions: its dynamic initializer 0x1429e59e0 and its atexit
// destructor 0x142b77210.
SettingT<GameSettingCollection> fLockLevelMult("fLockLevelMult", -1.0f);
}   // namespace f4m_1429e59e0

// @f4 0x1429e5a40
// `dynamic initializer for 'fLockPickBreakBase''   aiformulas.cpp:373
namespace f4m_1429e5a50 {
// src: PC_PDB_2019 0x1429e5a50: fLockPickBreakBase. One definition, two functions: its dynamic initializer 0x1429e5a50 and its atexit
// destructor 0x142b77250.
SettingT<GameSettingCollection> fLockPickBreakBase("fLockPickBreakBase", 0.05f);
}   // namespace f4m_1429e5a50

// @f4 0x1429e5ab0
// `dynamic initializer for 'fLockPickBreakMult''   aiformulas.cpp:374
namespace f4m_1429e5ac0 {
// src: PC_PDB_2019 0x1429e5ac0: fLockPickBreakMult. One definition, two functions: its dynamic initializer 0x1429e5ac0 and its atexit
// destructor 0x142b77290.
SettingT<GameSettingCollection> fLockPickBreakMult("fLockPickBreakMult", -0.001f);
}   // namespace f4m_1429e5ac0

// @f4 0x1429e5b20
// `dynamic initializer for 'fLockPickQualityBase''   aiformulas.cpp:371
namespace f4m_1429e5b30 {
// src: PC_PDB_2019 0x1429e5b30: fLockPickQualityBase. One definition, two functions: its dynamic initializer 0x1429e5b30 and its atexit
// destructor 0x142b772d0.
SettingT<GameSettingCollection> fLockPickQualityBase("fLockPickQualityBase", 1.0f);
}   // namespace f4m_1429e5b30

// @f4 0x1429e5b90
// `dynamic initializer for 'fLockPickQualityMult''   aiformulas.cpp:372
namespace f4m_1429e5ba0 {
// src: PC_PDB_2019 0x1429e5ba0: fLockPickQualityMult. One definition, two functions: its dynamic initializer 0x1429e5ba0 and its atexit
// destructor 0x142b77310.
SettingT<GameSettingCollection> fLockPickQualityMult("fLockPickQualityMult", 0.02f);
}   // namespace f4m_1429e5ba0

// @f4 0x1429e5c00
// `dynamic initializer for 'fLockTrapGoOffBase''   aiformulas.cpp:375
namespace f4m_1429e5c10 {
// src: PC_PDB_2019 0x1429e5c10: fLockTrapGoOffBase. One definition, two functions: its dynamic initializer 0x1429e5c10 and its atexit
// destructor 0x142b77350.
SettingT<GameSettingCollection> fLockTrapGoOffBase("fLockTrapGoOffBase", 0.02f);
}   // namespace f4m_1429e5c10

// @f4 0x1429e5c70
// `dynamic initializer for 'fLockTrapGoOffMult''   aiformulas.cpp:376
namespace f4m_1429e5c80 {
// src: PC_PDB_2019 0x1429e5c80: fLockTrapGoOffMult. One definition, two functions: its dynamic initializer 0x1429e5c80 and its atexit
// destructor 0x142b77390.
SettingT<GameSettingCollection> fLockTrapGoOffMult("fLockTrapGoOffMult", -0.002f);
}   // namespace f4m_1429e5c80

// @f4 0x1429e5ce0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429e5cf0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429e5cf0

// @f4 0x1429e5d00
// `dynamic initializer for 'fMaxFurnitureApproachAngleToMaintainSpeed''   aiformulas.cpp:723
namespace f4m_1429e5d10 {
// src: PC_PDB_2019 0x1429e5d10: fMaxFurnitureApproachAngleToMaintainSpeed. One definition, two functions: its dynamic initializer 0x1429e5d10 and its atexit
// destructor 0x142b773d0.
SettingT<GameSettingCollection> fMaxFurnitureApproachAngleToMaintainSpeed("fMaxFurnitureApproachAngleToMaintainSpeed", 0.18f);
}   // namespace f4m_1429e5d10

// @f4 0x1429e5d70
// `dynamic initializer for 'fMaxFurnitureExitAngleToConsiderSmooth''   aiformulas.cpp:724
namespace f4m_1429e5d80 {
// src: PC_PDB_2019 0x1429e5d80: fMaxFurnitureExitAngleToConsiderSmooth. One definition, two functions: its dynamic initializer 0x1429e5d80 and its atexit
// destructor 0x142b77410.
SettingT<GameSettingCollection> fMaxFurnitureExitAngleToConsiderSmooth("fMaxFurnitureExitAngleToConsiderSmooth", 0.7f);
}   // namespace f4m_1429e5d80

// @f4 0x1429e5de0
// `dynamic initializer for 'fMaxSandboxRescanSeconds''   aiformulas.cpp:593
namespace f4m_1429e5df0 {
// src: PC_PDB_2019 0x1429e5df0: fMaxSandboxRescanSeconds. One definition, two functions: its dynamic initializer 0x1429e5df0 and its atexit
// destructor 0x142b77450.
SettingT<GameSettingCollection> fMaxSandboxRescanSeconds("fMaxSandboxRescanSeconds", 6.0f);
}   // namespace f4m_1429e5df0

// @f4 0x1429e5e50
// `dynamic initializer for 'fMinSandboxRescanSeconds''   aiformulas.cpp:592
namespace f4m_1429e5e60 {
// src: PC_PDB_2019 0x1429e5e60: fMinSandboxRescanSeconds. One definition, two functions: its dynamic initializer 0x1429e5e60 and its atexit
// destructor 0x142b77490.
SettingT<GameSettingCollection> fMinSandboxRescanSeconds("fMinSandboxRescanSeconds", 3.0f);
}   // namespace f4m_1429e5e60

// @f4 0x1429e5ec0
// `dynamic initializer for 'fMotionBlurIntensity''   aiformulas.cpp:166
namespace f4m_1429e5ed0 {
// src: PC_PDB_2019 0x1429e5ed0: fMotionBlurIntensity. One definition, two functions: its dynamic initializer 0x1429e5ed0 and its atexit
// destructor 0x142b774d0.
SettingT<GameSettingCollection> fMotionBlurIntensity("fMotionBlurIntensity", 50.0f);
}   // namespace f4m_1429e5ed0

// @f4 0x1429e5f30
// `dynamic initializer for 'fMotionBlurMaxBlur''   aiformulas.cpp:167
namespace f4m_1429e5f40 {
// src: PC_PDB_2019 0x1429e5f40: fMotionBlurMaxBlur. One definition, two functions: its dynamic initializer 0x1429e5f40 and its atexit
// destructor 0x142b77510.
SettingT<GameSettingCollection> fMotionBlurMaxBlur("fMotionBlurMaxBlur", 0.01f);
}   // namespace f4m_1429e5f40

// @f4 0x1429e5fa0
// `dynamic initializer for 'fMountedMaxLookingDown''   aiformulas.cpp:493
namespace f4m_1429e5fb0 {
// src: PC_PDB_2019 0x1429e5fb0: fMountedMaxLookingDown. One definition, two functions: its dynamic initializer 0x1429e5fb0 and its atexit
// destructor 0x142b77550.
SettingT<GameSettingCollection> fMountedMaxLookingDown("fMountedMaxLookingDown", 40.0f);
}   // namespace f4m_1429e5fb0

// @f4 0x1429e6010
// `dynamic initializer for 'fNormalizedSpeedForPlayerToPathToFurnitureS''   aiformulas.cpp:688
namespace f4m_1429e6020 {
// src: PC_PDB_2019 0x1429e6020: fNormalizedSpeedForPlayerToPathToFurnitureS. One definition, two functions: its dynamic initializer 0x1429e6020 and its atexit
// destructor 0x142b77590.
SettingT<GameSettingCollection> fNormalizedSpeedForPlayerToPathToFurnitureS("fNormalizedSpeedForPlayerToPathToFurniture", 1.5f);
}   // namespace f4m_1429e6020

// @f4 0x1429e6080
// `dynamic initializer for 'fObjectVisibilityExtentsOffset''   aiformulas.cpp:164
namespace f4m_1429e6090 {
// src: PC_PDB_2019 0x1429e6090: fObjectVisibilityExtentsOffset. One definition, two functions: its dynamic initializer 0x1429e6090 and its atexit
// destructor 0x142b775d0.
SettingT<GameSettingCollection> fObjectVisibilityExtentsOffset("fObjectVisibilityExtentsOffset", 16.0f);
}   // namespace f4m_1429e6090

// @f4 0x1429e60f0
// `dynamic initializer for 'fObjectWeightPickupDetectionMult''   aiformulas.cpp:518
namespace f4m_1429e6100 {
// src: PC_PDB_2019 0x1429e6100: fObjectWeightPickupDetectionMult. One definition, two functions: its dynamic initializer 0x1429e6100 and its atexit
// destructor 0x142b77610.
SettingT<GameSettingCollection> fObjectWeightPickupDetectionMult("fObjectWeightPickupDetectionMult", 1.0f);
}   // namespace f4m_1429e6100

// @f4 0x1429e6160
// `dynamic initializer for 'fPerceptionMult''   aiformulas.cpp:568
namespace f4m_1429e6170 {
// src: PC_PDB_2019 0x1429e6170: fPerceptionMult. One definition, two functions: its dynamic initializer 0x1429e6170 and its atexit
// destructor 0x142b77650.
SettingT<GameSettingCollection> fPerceptionMult("fPerceptionMult", 400.0f);
}   // namespace f4m_1429e6170

// @f4 0x1429e61d0
// `dynamic initializer for 'fPickLevelBase''   aiformulas.cpp:365
namespace f4m_1429e61e0 {
// src: PC_PDB_2019 0x1429e61e0: fPickLevelBase. One definition, two functions: its dynamic initializer 0x1429e61e0 and its atexit
// destructor 0x142b77690.
SettingT<GameSettingCollection> fPickLevelBase("fPickLevelBase", 0.0f);
}   // namespace f4m_1429e61e0

// @f4 0x1429e6240
// `dynamic initializer for 'fPickLevelMult''   aiformulas.cpp:366
namespace f4m_1429e6250 {
// src: PC_PDB_2019 0x1429e6250: fPickLevelMult. One definition, two functions: its dynamic initializer 0x1429e6250 and its atexit
// destructor 0x142b776d0.
SettingT<GameSettingCollection> fPickLevelMult("fPickLevelMult", 0.0f);
}   // namespace f4m_1429e6250

// @f4 0x1429e62b0
// `dynamic initializer for 'fPickNumBase''   aiformulas.cpp:358
namespace f4m_1429e62c0 {
// src: PC_PDB_2019 0x1429e62c0: fPickNumBase. One definition, two functions: its dynamic initializer 0x1429e62c0 and its atexit
// destructor 0x142b77710.
SettingT<GameSettingCollection> fPickNumBase("fPickNumBase", 1.0f);
}   // namespace f4m_1429e62c0

// @f4 0x1429e6320
// `dynamic initializer for 'fPickNumMult''   aiformulas.cpp:359
namespace f4m_1429e6330 {
// src: PC_PDB_2019 0x1429e6330: fPickNumMult. One definition, two functions: its dynamic initializer 0x1429e6330 and its atexit
// destructor 0x142b77750.
SettingT<GameSettingCollection> fPickNumMult("fPickNumMult", 0.1f);
}   // namespace f4m_1429e6330

// @f4 0x1429e6390
// `dynamic initializer for 'fPickPocketActorSkillBase''   aiformulas.cpp:1257
namespace f4m_1429e63a0 {
// src: PC_PDB_2019 0x1429e63a0: fPickPocketActorSkillBase. One definition, two functions: its dynamic initializer 0x1429e63a0 and its atexit
// destructor 0x142b77790.
SettingT<GameSettingCollection> fPickPocketActorSkillBase("fPickPocketActorSkillBase", 50.0f);
}   // namespace f4m_1429e63a0

// @f4 0x1429e6400
// `dynamic initializer for 'fPickPocketActorSkillMult''   aiformulas.cpp:1258
namespace f4m_1429e6410 {
// src: PC_PDB_2019 0x1429e6410: fPickPocketActorSkillMult. One definition, two functions: its dynamic initializer 0x1429e6410 and its atexit
// destructor 0x142b777d0.
SettingT<GameSettingCollection> fPickPocketActorSkillMult("fPickPocketActorSkillMult", 5.0f);
}   // namespace f4m_1429e6410

// @f4 0x1429e6470
// `dynamic initializer for 'fPickPocketAmountBase''   aiformulas.cpp:1261
namespace f4m_1429e6480 {
// src: PC_PDB_2019 0x1429e6480: fPickPocketAmountBase. One definition, two functions: its dynamic initializer 0x1429e6480 and its atexit
// destructor 0x142b77810.
SettingT<GameSettingCollection> fPickPocketAmountBase("fPickPocketAmountBase", 0.0f);
}   // namespace f4m_1429e6480

// @f4 0x1429e64e0
// `dynamic initializer for 'fPickPocketAmountMult''   aiformulas.cpp:1262
namespace f4m_1429e64f0 {
// src: PC_PDB_2019 0x1429e64f0: fPickPocketAmountMult. One definition, two functions: its dynamic initializer 0x1429e64f0 and its atexit
// destructor 0x142b77850.
SettingT<GameSettingCollection> fPickPocketAmountMult("fPickPocketAmountMult", -0.25f);
}   // namespace f4m_1429e64f0

// @f4 0x1429e6550
// `dynamic initializer for 'fPickPocketDetected''   aiformulas.cpp:1263
namespace f4m_1429e6560 {
// src: PC_PDB_2019 0x1429e6560: fPickPocketDetected. One definition, two functions: its dynamic initializer 0x1429e6560 and its atexit
// destructor 0x142b77890.
SettingT<GameSettingCollection> fPickPocketDetected("fPickPocketDetected", 25.0f);
}   // namespace f4m_1429e6560

// @f4 0x1429e65c0
// `dynamic initializer for 'fPickPocketMaxChance''   aiformulas.cpp:1267
namespace f4m_1429e65d0 {
// src: PC_PDB_2019 0x1429e65d0: fPickPocketMaxChance. One definition, two functions: its dynamic initializer 0x1429e65d0 and its atexit
// destructor 0x142b778d0.
SettingT<GameSettingCollection> fPickPocketMaxChance("fPickPocketMaxChance", 95.0f);
}   // namespace f4m_1429e65d0

// @f4 0x1429e6630
// `dynamic initializer for 'fPickPocketMinChance''   aiformulas.cpp:1266
namespace f4m_1429e6640 {
// src: PC_PDB_2019 0x1429e6640: fPickPocketMinChance. One definition, two functions: its dynamic initializer 0x1429e6640 and its atexit
// destructor 0x142b77910.
SettingT<GameSettingCollection> fPickPocketMinChance("fPickPocketMinChance", 5.0f);
}   // namespace f4m_1429e6640

// @f4 0x1429e66a0
// `dynamic initializer for 'fPickPocketPlaceChanceMult''   aiformulas.cpp:1268
namespace f4m_1429e66b0 {
// src: PC_PDB_2019 0x1429e66b0: fPickPocketPlaceChanceMult. One definition, two functions: its dynamic initializer 0x1429e66b0 and its atexit
// destructor 0x142b77950.
SettingT<GameSettingCollection> fPickPocketPlaceChanceMult("fPickPocketPlantChanceMult", 1.0f);
}   // namespace f4m_1429e66b0

// @f4 0x1429e6710
// `dynamic initializer for 'fPickPocketTargetSkillBase''   aiformulas.cpp:1259
namespace f4m_1429e6720 {
// src: PC_PDB_2019 0x1429e6720: fPickPocketTargetSkillBase. One definition, two functions: its dynamic initializer 0x1429e6720 and its atexit
// destructor 0x142b77990.
SettingT<GameSettingCollection> fPickPocketTargetSkillBase("fPickPocketTargetSkillBase", 0.0f);
}   // namespace f4m_1429e6720

// @f4 0x1429e6780
// `dynamic initializer for 'fPickPocketTargetSkillMult''   aiformulas.cpp:1260
namespace f4m_1429e6790 {
// src: PC_PDB_2019 0x1429e6790: fPickPocketTargetSkillMult. One definition, two functions: its dynamic initializer 0x1429e6790 and its atexit
// destructor 0x142b779d0.
SettingT<GameSettingCollection> fPickPocketTargetSkillMult("fPickPocketTargetSkillMult", -5.0f);
}   // namespace f4m_1429e6790

// @f4 0x1429e67f0
// `dynamic initializer for 'fPickPocketWeightBase''   aiformulas.cpp:1264
namespace f4m_1429e6800 {
// src: PC_PDB_2019 0x1429e6800: fPickPocketWeightBase. One definition, two functions: its dynamic initializer 0x1429e6800 and its atexit
// destructor 0x142b77a10.
SettingT<GameSettingCollection> fPickPocketWeightBase("fPickPocketWeightBase", 0.0f);
}   // namespace f4m_1429e6800

// @f4 0x1429e6860
// `dynamic initializer for 'fPickPocketWeightMult''   aiformulas.cpp:1265
namespace f4m_1429e6870 {
// src: PC_PDB_2019 0x1429e6870: fPickPocketWeightMult. One definition, two functions: its dynamic initializer 0x1429e6870 and its atexit
// destructor 0x142b77a50.
SettingT<GameSettingCollection> fPickPocketWeightMult("fPickPocketWeightMult", -0.5f);
}   // namespace f4m_1429e6870

// @f4 0x1429e68d0
// `dynamic initializer for 'fPickSpring1''   aiformulas.cpp:360
namespace f4m_1429e68e0 {
// src: PC_PDB_2019 0x1429e68e0: fPickSpring1. One definition, two functions: its dynamic initializer 0x1429e68e0 and its atexit
// destructor 0x142b77a90.
SettingT<GameSettingCollection> fPickSpring1("fPickSpring1", 5.0f);
}   // namespace f4m_1429e68e0

// @f4 0x1429e6940
// `dynamic initializer for 'fPickSpring2''   aiformulas.cpp:361
namespace f4m_1429e6950 {
// src: PC_PDB_2019 0x1429e6950: fPickSpring2. One definition, two functions: its dynamic initializer 0x1429e6950 and its atexit
// destructor 0x142b77ad0.
SettingT<GameSettingCollection> fPickSpring2("fPickSpring2", 4.0f);
}   // namespace f4m_1429e6950

// @f4 0x1429e69b0
// `dynamic initializer for 'fPickSpring3''   aiformulas.cpp:362
namespace f4m_1429e69c0 {
// src: PC_PDB_2019 0x1429e69c0: fPickSpring3. One definition, two functions: its dynamic initializer 0x1429e69c0 and its atexit
// destructor 0x142b77b10.
SettingT<GameSettingCollection> fPickSpring3("fPickSpring3", 3.0f);
}   // namespace f4m_1429e69c0

// @f4 0x1429e6a20
// `dynamic initializer for 'fPickSpring4''   aiformulas.cpp:363
namespace f4m_1429e6a30 {
// src: PC_PDB_2019 0x1429e6a30: fPickSpring4. One definition, two functions: its dynamic initializer 0x1429e6a30 and its atexit
// destructor 0x142b77b50.
SettingT<GameSettingCollection> fPickSpring4("fPickSpring4", 2.0f);
}   // namespace f4m_1429e6a30

// @f4 0x1429e6a90
// `dynamic initializer for 'fPickSpring5''   aiformulas.cpp:364
namespace f4m_1429e6aa0 {
// src: PC_PDB_2019 0x1429e6aa0: fPickSpring5. One definition, two functions: its dynamic initializer 0x1429e6aa0 and its atexit
// destructor 0x142b77b90.
SettingT<GameSettingCollection> fPickSpring5("fPickSpring5", 1.0f);
}   // namespace f4m_1429e6aa0

// @f4 0x1429e6b00
// `dynamic initializer for 'fPickUpWeaponDelay''   aiformulas.cpp:178
namespace f4m_1429e6b10 {
// src: PC_PDB_2019 0x1429e6b10: fPickUpWeaponDelay. One definition, two functions: its dynamic initializer 0x1429e6b10 and its atexit
// destructor 0x142b77bd0.
SettingT<GameSettingCollection> fPickUpWeaponDelay("fPickUpWeaponDelay", 0.8f);
}   // namespace f4m_1429e6b10

// @f4 0x1429e6b70
// `dynamic initializer for 'fPlayerBaseSneakPerkMult''   aiformulas.cpp:62
namespace f4m_1429e6b80 {
// src: PC_PDB_2019 0x1429e6b80: fPlayerBaseSneakPerkMult. One definition, two functions: its dynamic initializer 0x1429e6b80 and its atexit
// destructor 0x142b77c10.
SettingT<GameSettingCollection> fPlayerBaseSneakPerkMult("fPlayerBaseSneakPerkMult", 10.0f);
}   // namespace f4m_1429e6b80

// @f4 0x1429e6be0
// `dynamic initializer for 'fPlayerDeathReloadTime''   aiformulas.cpp:516
namespace f4m_1429e6bf0 {
// src: PC_PDB_2019 0x1429e6bf0: fPlayerDeathReloadTime. One definition, two functions: its dynamic initializer 0x1429e6bf0 and its atexit
// destructor 0x142b77c50.
SettingT<GameSettingCollection> fPlayerDeathReloadTime("fPlayerDeathReloadTime", 5.0f);
}   // namespace f4m_1429e6bf0

// @f4 0x1429e6c50
// `dynamic initializer for 'fPlayerDetectionSkillMult''   aiformulas.cpp:61
namespace f4m_1429e6c60 {
// src: PC_PDB_2019 0x1429e6c60: fPlayerDetectionSkillMult. One definition, two functions: its dynamic initializer 0x1429e6c60 and its atexit
// destructor 0x142b77c90.
SettingT<GameSettingCollection> fPlayerDetectionSkillMult("fPlayerDetectionSkillMult", 0.4f);
}   // namespace f4m_1429e6c60

// @f4 0x1429e6cc0
// `dynamic initializer for 'fPlayerDetectionSneakBase''   aiformulas.cpp:815
namespace f4m_1429e6cd0 {
// src: PC_PDB_2019 0x1429e6cd0: fPlayerDetectionSneakBase. One definition, two functions: its dynamic initializer 0x1429e6cd0 and its atexit
// destructor 0x142b77cd0.
SettingT<GameSettingCollection> fPlayerDetectionSneakBase("fPlayerDetectionSneakBase", 0.0f);
}   // namespace f4m_1429e6cd0

// @f4 0x1429e6d30
// `dynamic initializer for 'fPlayerDetectionSneakMult''   aiformulas.cpp:816
namespace f4m_1429e6d40 {
// src: PC_PDB_2019 0x1429e6d40: fPlayerDetectionSneakMult. One definition, two functions: its dynamic initializer 0x1429e6d40 and its atexit
// destructor 0x142b77d10.
SettingT<GameSettingCollection> fPlayerDetectionSneakMult("fPlayerDetectionSneakMult", 1.0f);
}   // namespace f4m_1429e6d40

// @f4 0x1429e6da0
// `dynamic initializer for 'fPlayerGreetingSameActorTimer''   aiformulas.cpp:702
namespace f4m_1429e6db0 {
// src: PC_PDB_2019 0x1429e6db0: fPlayerGreetingSameActorTimer. One definition, two functions: its dynamic initializer 0x1429e6db0 and its atexit
// destructor 0x142b77d50.
SettingT<GameSettingCollection> fPlayerGreetingSameActorTimer("fPlayerGreetingSameActorTimer", 2.0f);
}   // namespace f4m_1429e6db0

// @f4 0x1429e6e10
// `dynamic initializer for 'fPlayerMobilityBothLegsCrippledSpeedMult''   aiformulas.cpp:503
namespace f4m_1429e6e20 {
// src: PC_PDB_2019 0x1429e6e20: fPlayerMobilityBothLegsCrippledSpeedMult. One definition, two functions: its dynamic initializer 0x1429e6e20 and its atexit
// destructor 0x142b77d90.
SettingT<GameSettingCollection> fPlayerMobilityBothLegsCrippledSpeedMult("fPlayerMobilityBothLegsCrippledSpeedMult", 0.4f);
}   // namespace f4m_1429e6e20

// @f4 0x1429e6e80
// `dynamic initializer for 'fPlayerMobilityOneLegCrippledSpeedMult''   aiformulas.cpp:502
namespace f4m_1429e6e90 {
// src: PC_PDB_2019 0x1429e6e90: fPlayerMobilityOneLegCrippledSpeedMult. One definition, two functions: its dynamic initializer 0x1429e6e90 and its atexit
// destructor 0x142b77dd0.
SettingT<GameSettingCollection> fPlayerMobilityOneLegCrippledSpeedMult("fPlayerMobilityOneLegCrippledSpeedMult", 0.5f);
}   // namespace f4m_1429e6e90

// @f4 0x1429e6ef0
// `dynamic initializer for 'fPlayerTeleportFadeSeconds''   aiformulas.cpp:189
namespace f4m_1429e6f00 {
// src: PC_PDB_2019 0x1429e6f00: fPlayerTeleportFadeSeconds. One definition, two functions: its dynamic initializer 0x1429e6f00 and its atexit
// destructor 0x142b77e10.
SettingT<GameSettingCollection> fPlayerTeleportFadeSeconds("fPlayerTeleportFadeSeconds", 0.001f);
}   // namespace f4m_1429e6f00

// @f4 0x1429e6f60
// `dynamic initializer for 'fRadiationHealthCurve''   aiformulas.cpp:1788
namespace f4m_1429e6f70 {
// src: PC_PDB_2019 0x1429e6f70: fRadiationHealthCurve. One definition, two functions: its dynamic initializer 0x1429e6f70 and its atexit
// destructor 0x142b77e50.
SettingT<GameSettingCollection> fRadiationHealthCurve("fRadiationHealthCurve", 1.0f);
}   // namespace f4m_1429e6f70

// @f4 0x1429e6fd0
// `dynamic initializer for 'fRadiationHealthMin''   aiformulas.cpp:1787
namespace f4m_1429e6fe0 {
// src: PC_PDB_2019 0x1429e6fe0: fRadiationHealthMin. One definition, two functions: its dynamic initializer 0x1429e6fe0 and its atexit
// destructor 0x142b77e90.
SettingT<GameSettingCollection> fRadiationHealthMin("fRadiationHealthMin", 0.0f);
}   // namespace f4m_1429e6fe0

// @f4 0x1429e7040
// `dynamic initializer for 'fRadsRegenDelayMax''   aiformulas.cpp:1564
namespace f4m_1429e7050 {
// src: PC_PDB_2019 0x1429e7050: fRadsRegenDelayMax. One definition, two functions: its dynamic initializer 0x1429e7050 and its atexit
// destructor 0x142b77ed0.
SettingT<GameSettingCollection> fRadsRegenDelayMax("fRadsRegenDelayMax", 5.0f);
}   // namespace f4m_1429e7050

// @f4 0x1429e70b0
// `dynamic initializer for 'fRandomSceneAgainMaxTime''   aiformulas.cpp:315
namespace f4m_1429e70c0 {
// src: PC_PDB_2019 0x1429e70c0: fRandomSceneAgainMaxTime. One definition, two functions: its dynamic initializer 0x1429e70c0 and its atexit
// destructor 0x142b77f10.
SettingT<GameSettingCollection> fRandomSceneAgainMaxTime("fRandomSceneAgainMaxTime", 10.0f);
}   // namespace f4m_1429e70c0

// @f4 0x1429e7120
// `dynamic initializer for 'fRandomSceneAgainMinTime''   aiformulas.cpp:314
namespace f4m_1429e7130 {
// src: PC_PDB_2019 0x1429e7130: fRandomSceneAgainMinTime. One definition, two functions: its dynamic initializer 0x1429e7130 and its atexit
// destructor 0x142b77f50.
SettingT<GameSettingCollection> fRandomSceneAgainMinTime("fRandomSceneAgainMinTime", 5.0f);
}   // namespace f4m_1429e7130

// @f4 0x1429e7190
// `dynamic initializer for 'fReEquipArmorTime''   aiformulas.cpp:514
namespace f4m_1429e71a0 {
// src: PC_PDB_2019 0x1429e71a0: fReEquipArmorTime. One definition, two functions: its dynamic initializer 0x1429e71a0 and its atexit
// destructor 0x142b77f90.
SettingT<GameSettingCollection> fReEquipArmorTime("fReEquipArmorTime", 1.0f);
}   // namespace f4m_1429e71a0

// @f4 0x1429e7200
// `dynamic initializer for 'fRelationshipBase''   aiformulas.cpp:197
namespace f4m_1429e7210 {
// src: PC_PDB_2019 0x1429e7210: fRelationshipBase. One definition, two functions: its dynamic initializer 0x1429e7210 and its atexit
// destructor 0x142b77fd0.
SettingT<GameSettingCollection> fRelationshipBase("fRelationshipBase", 15.0f);
}   // namespace f4m_1429e7210

// @f4 0x1429e7270
// `dynamic initializer for 'fRelationshipMult''   aiformulas.cpp:196
namespace f4m_1429e7280 {
// src: PC_PDB_2019 0x1429e7280: fRelationshipMult. One definition, two functions: its dynamic initializer 0x1429e7280 and its atexit
// destructor 0x142b78010.
SettingT<GameSettingCollection> fRelationshipMult("fRelationshipMult", 0.05f);
}   // namespace f4m_1429e7280

// @f4 0x1429e72e0
// `dynamic initializer for 'fRemoteCombatMissedAttack''   aiformulas.cpp:510
namespace f4m_1429e72f0 {
// src: PC_PDB_2019 0x1429e72f0: fRemoteCombatMissedAttack. One definition, two functions: its dynamic initializer 0x1429e72f0 and its atexit
// destructor 0x142b78050.
SettingT<GameSettingCollection> fRemoteCombatMissedAttack("fRemoteCombatMissedAttack", 4.0f);
}   // namespace f4m_1429e72f0

// @f4 0x1429e7350
// `dynamic initializer for 'fReservationExpirationSeconds''   aiformulas.cpp:576
namespace f4m_1429e7360 {
// src: PC_PDB_2019 0x1429e7360: fReservationExpirationSeconds. One definition, two functions: its dynamic initializer 0x1429e7360 and its atexit
// destructor 0x142b78090.
SettingT<GameSettingCollection> fReservationExpirationSeconds("fReservationExpirationSeconds", 5.0f);
}   // namespace f4m_1429e7360

// @f4 0x1429e73c0
// `dynamic initializer for 'fResistArrestTimer''   aiformulas.cpp:556
namespace f4m_1429e73d0 {
// src: PC_PDB_2019 0x1429e73d0: fResistArrestTimer. One definition, two functions: its dynamic initializer 0x1429e73d0 and its atexit
// destructor 0x142b780d0.
SettingT<GameSettingCollection> fResistArrestTimer("fResistArrestTimer", 300.0f);
}   // namespace f4m_1429e73d0

// @f4 0x1429e7430
// `dynamic initializer for 'fSandBoxDelayEvalSeconds''   aiformulas.cpp:596
namespace f4m_1429e7440 {
// src: PC_PDB_2019 0x1429e7440: fSandBoxDelayEvalSeconds. One definition, two functions: its dynamic initializer 0x1429e7440 and its atexit
// destructor 0x142b78110.
SettingT<GameSettingCollection> fSandBoxDelayEvalSeconds("fSandBoxDelayEvalSeconds", 5.0f);
}   // namespace f4m_1429e7440

// @f4 0x1429e74a0
// `dynamic initializer for 'fSandBoxExtraDialogueRange''   aiformulas.cpp:586
namespace f4m_1429e74b0 {
// src: PC_PDB_2019 0x1429e74b0: fSandBoxExtraDialogueRange. One definition, two functions: its dynamic initializer 0x1429e74b0 and its atexit
// destructor 0x142b78150.
SettingT<GameSettingCollection> fSandBoxExtraDialogueRange("fSandBoxExtraDialogueRange", 384.0f);
}   // namespace f4m_1429e74b0

// @f4 0x1429e7510
// `dynamic initializer for 'fSandBoxInterMarkerMinDist''   aiformulas.cpp:599
namespace f4m_1429e7520 {
// src: PC_PDB_2019 0x1429e7520: fSandBoxInterMarkerMinDist. One definition, two functions: its dynamic initializer 0x1429e7520 and its atexit
// destructor 0x142b78190.
SettingT<GameSettingCollection> fSandBoxInterMarkerMinDist("fSandBoxInterMarkerMinDist", 100.0f);
}   // namespace f4m_1429e7520

// @f4 0x1429e7580
// `dynamic initializer for 'fSandBoxRadiusHysteresis''   aiformulas.cpp:589
namespace f4m_1429e7590 {
// src: PC_PDB_2019 0x1429e7590: fSandBoxRadiusHysteresis. One definition, two functions: its dynamic initializer 0x1429e7590 and its atexit
// destructor 0x142b781d0.
SettingT<GameSettingCollection> fSandBoxRadiusHysteresis("fSandBoxRadiusHysteresis", 250.0f);
}   // namespace f4m_1429e7590

// @f4 0x1429e75f0
// `dynamic initializer for 'fSandBoxSearchRadius''   aiformulas.cpp:579
namespace f4m_1429e7600 {
// src: PC_PDB_2019 0x1429e7600: fSandBoxSearchRadius. One definition, two functions: its dynamic initializer 0x1429e7600 and its atexit
// destructor 0x142b78210.
SettingT<GameSettingCollection> fSandBoxSearchRadius("fSandBoxSearchRadius", 6000.0f);
}   // namespace f4m_1429e7600

// @f4 0x1429e7660
// `dynamic initializer for 'fSandboxBreakfastMax''   aiformulas.cpp:612
namespace f4m_1429e7670 {
// src: PC_PDB_2019 0x1429e7670: fSandboxBreakfastMax. One definition, two functions: its dynamic initializer 0x1429e7670 and its atexit
// destructor 0x142b78250.
SettingT<GameSettingCollection> fSandboxBreakfastMax("fSandboxBreakfastMax", 9.0f);
}   // namespace f4m_1429e7670

// @f4 0x1429e76d0
// `dynamic initializer for 'fSandboxBreakfastMin''   aiformulas.cpp:611
namespace f4m_1429e76e0 {
// src: PC_PDB_2019 0x1429e76e0: fSandboxBreakfastMin. One definition, two functions: its dynamic initializer 0x1429e76e0 and its atexit
// destructor 0x142b78290.
SettingT<GameSettingCollection> fSandboxBreakfastMin("fSandboxBreakfastMin", 6.0f);
}   // namespace f4m_1429e76e0

// @f4 0x1429e7740
// `dynamic initializer for 'fSandboxCylinderBottom''   aiformulas.cpp:583
namespace f4m_1429e7750 {
// src: PC_PDB_2019 0x1429e7750: fSandboxCylinderBottom. One definition, two functions: its dynamic initializer 0x1429e7750 and its atexit
// destructor 0x142b782d0.
SettingT<GameSettingCollection> fSandboxCylinderBottom("fSandboxCylinderBottom", -50.0f);
}   // namespace f4m_1429e7750

// @f4 0x1429e77b0
// `dynamic initializer for 'fSandboxCylinderTop''   aiformulas.cpp:582
namespace f4m_1429e77c0 {
// src: PC_PDB_2019 0x1429e77c0: fSandboxCylinderTop. One definition, two functions: its dynamic initializer 0x1429e77c0 and its atexit
// destructor 0x142b78310.
SettingT<GameSettingCollection> fSandboxCylinderTop("fSandboxCylinderTop", 150.0f);
}   // namespace f4m_1429e77c0

// @f4 0x1429e7820
// `dynamic initializer for 'fSandboxDinnerMax''   aiformulas.cpp:616
namespace f4m_1429e7830 {
// src: PC_PDB_2019 0x1429e7830: fSandboxDinnerMax. One definition, two functions: its dynamic initializer 0x1429e7830 and its atexit
// destructor 0x142b78350.
SettingT<GameSettingCollection> fSandboxDinnerMax("fSandboxDinnerMax", 19.0f);
}   // namespace f4m_1429e7830

// @f4 0x1429e7890
// `dynamic initializer for 'fSandboxDinnerMin''   aiformulas.cpp:615
namespace f4m_1429e78a0 {
// src: PC_PDB_2019 0x1429e78a0: fSandboxDinnerMin. One definition, two functions: its dynamic initializer 0x1429e78a0 and its atexit
// destructor 0x142b78390.
SettingT<GameSettingCollection> fSandboxDinnerMin("fSandboxDinnerMin", 18.0f);
}   // namespace f4m_1429e78a0

// @f4 0x1429e7900
// `dynamic initializer for 'fSandboxDurationBase''   aiformulas.cpp:621
namespace f4m_1429e7910 {
// src: PC_PDB_2019 0x1429e7910: fSandboxDurationBase. One definition, two functions: its dynamic initializer 0x1429e7910 and its atexit
// destructor 0x142b783d0.
SettingT<GameSettingCollection> fSandboxDurationBase("fSandboxDurationBase", 0.02f);
}   // namespace f4m_1429e7910

// @f4 0x1429e7970
// `dynamic initializer for 'fSandboxDurationMultEatSitting''   aiformulas.cpp:626
namespace f4m_1429e7980 {
// src: PC_PDB_2019 0x1429e7980: fSandboxDurationMultEatSitting. One definition, two functions: its dynamic initializer 0x1429e7980 and its atexit
// destructor 0x142b78410.
SettingT<GameSettingCollection> fSandboxDurationMultEatSitting("fSandboxDurationMultEatSitting", 0.75f);
}   // namespace f4m_1429e7980

// @f4 0x1429e79e0
// `dynamic initializer for 'fSandboxDurationMultEatStanding''   aiformulas.cpp:627
namespace f4m_1429e79f0 {
// src: PC_PDB_2019 0x1429e79f0: fSandboxDurationMultEatStanding. One definition, two functions: its dynamic initializer 0x1429e79f0 and its atexit
// destructor 0x142b78450.
SettingT<GameSettingCollection> fSandboxDurationMultEatStanding("fSandboxDurationMultEatStanding", 0.75f);
}   // namespace f4m_1429e79f0

// @f4 0x1429e7a50
// `dynamic initializer for 'fSandboxDurationMultFurniture''   aiformulas.cpp:624
namespace f4m_1429e7a60 {
// src: PC_PDB_2019 0x1429e7a60: fSandboxDurationMultFurniture. One definition, two functions: its dynamic initializer 0x1429e7a60 and its atexit
// destructor 0x142b78490.
SettingT<GameSettingCollection> fSandboxDurationMultFurniture("fSandboxDurationMultFurniture", 2.0f);
}   // namespace f4m_1429e7a60

// @f4 0x1429e7ac0
// `dynamic initializer for 'fSandboxDurationMultIdleMarker''   aiformulas.cpp:625
namespace f4m_1429e7ad0 {
// src: PC_PDB_2019 0x1429e7ad0: fSandboxDurationMultIdleMarker. One definition, two functions: its dynamic initializer 0x1429e7ad0 and its atexit
// destructor 0x142b784d0.
SettingT<GameSettingCollection> fSandboxDurationMultIdleMarker("fSandboxDurationMultIdleMarker", 1.0f);
}   // namespace f4m_1429e7ad0

// @f4 0x1429e7b30
// `dynamic initializer for 'fSandboxDurationMultSitting''   aiformulas.cpp:622
namespace f4m_1429e7b40 {
// src: PC_PDB_2019 0x1429e7b40: fSandboxDurationMultSitting. One definition, two functions: its dynamic initializer 0x1429e7b40 and its atexit
// destructor 0x142b78510.
SettingT<GameSettingCollection> fSandboxDurationMultSitting("fSandboxDurationMultSitting", 2.0f);
}   // namespace f4m_1429e7b40

// @f4 0x1429e7ba0
// `dynamic initializer for 'fSandboxDurationMultSleeping''   aiformulas.cpp:623
namespace f4m_1429e7bb0 {
// src: PC_PDB_2019 0x1429e7bb0: fSandboxDurationMultSleeping. One definition, two functions: its dynamic initializer 0x1429e7bb0 and its atexit
// destructor 0x142b78550.
SettingT<GameSettingCollection> fSandboxDurationMultSleeping("fSandboxDurationMultSleeping", 2.0f);
}   // namespace f4m_1429e7bb0

// @f4 0x1429e7c10
// `dynamic initializer for 'fSandboxDurationMultWandering''   aiformulas.cpp:628
namespace f4m_1429e7c20 {
// src: PC_PDB_2019 0x1429e7c20: fSandboxDurationMultWandering. One definition, two functions: its dynamic initializer 0x1429e7c20 and its atexit
// destructor 0x142b78590.
SettingT<GameSettingCollection> fSandboxDurationMultWandering("fSandboxDurationMultWandering", 0.5f);
}   // namespace f4m_1429e7c20

// @f4 0x1429e7c80
// `dynamic initializer for 'fSandboxDurationRangeMult''   aiformulas.cpp:638
namespace f4m_1429e7c90 {
// src: PC_PDB_2019 0x1429e7c90: fSandboxDurationRangeMult. One definition, two functions: its dynamic initializer 0x1429e7c90 and its atexit
// destructor 0x142b785d0.
SettingT<GameSettingCollection> fSandboxDurationRangeMult("fSandboxDurationRangeMult", 0.25f);
}   // namespace f4m_1429e7c90

// @f4 0x1429e7cf0
// `dynamic initializer for 'fSandboxEnergyMult''   aiformulas.cpp:630
namespace f4m_1429e7d00 {
// src: PC_PDB_2019 0x1429e7d00: fSandboxEnergyMult. One definition, two functions: its dynamic initializer 0x1429e7d00 and its atexit
// destructor 0x142b78610.
SettingT<GameSettingCollection> fSandboxEnergyMult("fSandboxEnergyMult", 0.05f);
}   // namespace f4m_1429e7d00

// @f4 0x1429e7d60
// `dynamic initializer for 'fSandboxEnergyMultEatSitting''   aiformulas.cpp:635
namespace f4m_1429e7d70 {
// src: PC_PDB_2019 0x1429e7d70: fSandboxEnergyMultEatSitting. One definition, two functions: its dynamic initializer 0x1429e7d70 and its atexit
// destructor 0x142b78650.
SettingT<GameSettingCollection> fSandboxEnergyMultEatSitting("fSandboxEnergyMultEatSitting", -0.05f);
}   // namespace f4m_1429e7d70

// @f4 0x1429e7dd0
// `dynamic initializer for 'fSandboxEnergyMultEatStanding''   aiformulas.cpp:636
namespace f4m_1429e7de0 {
// src: PC_PDB_2019 0x1429e7de0: fSandboxEnergyMultEatStanding. One definition, two functions: its dynamic initializer 0x1429e7de0 and its atexit
// destructor 0x142b78690.
SettingT<GameSettingCollection> fSandboxEnergyMultEatStanding("fSandboxEnergyMultEatStanding", -0.05f);
}   // namespace f4m_1429e7de0

// @f4 0x1429e7e40
// `dynamic initializer for 'fSandboxEnergyMultFurniture''   aiformulas.cpp:633
namespace f4m_1429e7e50 {
// src: PC_PDB_2019 0x1429e7e50: fSandboxEnergyMultFurniture. One definition, two functions: its dynamic initializer 0x1429e7e50 and its atexit
// destructor 0x142b786d0.
SettingT<GameSettingCollection> fSandboxEnergyMultFurniture("fSandboxEnergyMultFurniture", -0.1f);
}   // namespace f4m_1429e7e50

// @f4 0x1429e7eb0
// `dynamic initializer for 'fSandboxEnergyMultIdleMarker''   aiformulas.cpp:634
namespace f4m_1429e7ec0 {
// src: PC_PDB_2019 0x1429e7ec0: fSandboxEnergyMultIdleMarker. One definition, two functions: its dynamic initializer 0x1429e7ec0 and its atexit
// destructor 0x142b78710.
SettingT<GameSettingCollection> fSandboxEnergyMultIdleMarker("fSandboxEnergyMultIdleMarker", 0.05f);
}   // namespace f4m_1429e7ec0

// @f4 0x1429e7f20
// `dynamic initializer for 'fSandboxEnergyMultSitting''   aiformulas.cpp:631
namespace f4m_1429e7f30 {
// src: PC_PDB_2019 0x1429e7f30: fSandboxEnergyMultSitting. One definition, two functions: its dynamic initializer 0x1429e7f30 and its atexit
// destructor 0x142b78750.
SettingT<GameSettingCollection> fSandboxEnergyMultSitting("fSandboxEnergyMultSitting", -0.1f);
}   // namespace f4m_1429e7f30

// @f4 0x1429e7f90
// `dynamic initializer for 'fSandboxEnergyMultSleeping''   aiformulas.cpp:632
namespace f4m_1429e7fa0 {
// src: PC_PDB_2019 0x1429e7fa0: fSandboxEnergyMultSleeping. One definition, two functions: its dynamic initializer 0x1429e7fa0 and its atexit
// destructor 0x142b78790.
SettingT<GameSettingCollection> fSandboxEnergyMultSleeping("fSandboxEnergyMultSleeping", -0.1f);
}   // namespace f4m_1429e7fa0

// @f4 0x1429e8000
// `dynamic initializer for 'fSandboxEnergyMultWandering''   aiformulas.cpp:637
namespace f4m_1429e8010 {
// src: PC_PDB_2019 0x1429e8010: fSandboxEnergyMultWandering. One definition, two functions: its dynamic initializer 0x1429e8010 and its atexit
// destructor 0x142b787d0.
SettingT<GameSettingCollection> fSandboxEnergyMultWandering("fSandboxEnergyMultWandering", 0.2f);
}   // namespace f4m_1429e8010

// @f4 0x1429e8070
// `dynamic initializer for 'fSandboxGoalTooCloseToPlayer''   aiformulas.cpp:602
namespace f4m_1429e8080 {
// src: PC_PDB_2019 0x1429e8080: fSandboxGoalTooCloseToPlayer. One definition, two functions: its dynamic initializer 0x1429e8080 and its atexit
// destructor 0x142b78810.
SettingT<GameSettingCollection> fSandboxGoalTooCloseToPlayer("fSandboxGoalTooCloseToPlayer", 50.0f);
}   // namespace f4m_1429e8080

// @f4 0x1429e80e0
// `dynamic initializer for 'fSandboxLunchMax''   aiformulas.cpp:614
namespace f4m_1429e80f0 {
// src: PC_PDB_2019 0x1429e80f0: fSandboxLunchMax. One definition, two functions: its dynamic initializer 0x1429e80f0 and its atexit
// destructor 0x142b78850.
SettingT<GameSettingCollection> fSandboxLunchMax("fSandboxLunchMax", 12.5f);
}   // namespace f4m_1429e80f0

// @f4 0x1429e8150
// `dynamic initializer for 'fSandboxLunchMin''   aiformulas.cpp:613
namespace f4m_1429e8160 {
// src: PC_PDB_2019 0x1429e8160: fSandboxLunchMin. One definition, two functions: its dynamic initializer 0x1429e8160 and its atexit
// destructor 0x142b78890.
SettingT<GameSettingCollection> fSandboxLunchMin("fSandboxLunchMin", 11.5f);
}   // namespace f4m_1429e8160

// @f4 0x1429e81c0
// `dynamic initializer for 'fSandboxMealDurationMax''   aiformulas.cpp:618
namespace f4m_1429e81d0 {
// src: PC_PDB_2019 0x1429e81d0: fSandboxMealDurationMax. One definition, two functions: its dynamic initializer 0x1429e81d0 and its atexit
// destructor 0x142b788d0.
SettingT<GameSettingCollection> fSandboxMealDurationMax("fSandboxMealDurationMax", 0.25f);
}   // namespace f4m_1429e81d0

// @f4 0x1429e8230
// `dynamic initializer for 'fSandboxMealDurationMin''   aiformulas.cpp:617
namespace f4m_1429e8240 {
// src: PC_PDB_2019 0x1429e8240: fSandboxMealDurationMin. One definition, two functions: its dynamic initializer 0x1429e8240 and its atexit
// destructor 0x142b78910.
SettingT<GameSettingCollection> fSandboxMealDurationMin("fSandboxMealDurationMin", 0.1f);
}   // namespace f4m_1429e8240

// @f4 0x1429e82a0
// `dynamic initializer for 'fSandboxSleepDurationMax''   aiformulas.cpp:608
namespace f4m_1429e82b0 {
// src: PC_PDB_2019 0x1429e82b0: fSandboxSleepDurationMax. One definition, two functions: its dynamic initializer 0x1429e82b0 and its atexit
// destructor 0x142b78950.
SettingT<GameSettingCollection> fSandboxSleepDurationMax("fSandboxSleepDurationMax", 10.0f);
}   // namespace f4m_1429e82b0

// @f4 0x1429e8310
// `dynamic initializer for 'fSandboxSleepDurationMin''   aiformulas.cpp:607
namespace f4m_1429e8320 {
// src: PC_PDB_2019 0x1429e8320: fSandboxSleepDurationMin. One definition, two functions: its dynamic initializer 0x1429e8320 and its atexit
// destructor 0x142b78990.
SettingT<GameSettingCollection> fSandboxSleepDurationMin("fSandboxSleepDurationMin", 6.0f);
}   // namespace f4m_1429e8320

// @f4 0x1429e8380
// `dynamic initializer for 'fSandboxSleepStartMax''   aiformulas.cpp:606
namespace f4m_1429e8390 {
// src: PC_PDB_2019 0x1429e8390: fSandboxSleepStartMax. One definition, two functions: its dynamic initializer 0x1429e8390 and its atexit
// destructor 0x142b789d0.
SettingT<GameSettingCollection> fSandboxSleepStartMax("fSandboxSleepStartMax", 1.0f);
}   // namespace f4m_1429e8390

// @f4 0x1429e83f0
// `dynamic initializer for 'fSandboxSleepStartMin''   aiformulas.cpp:605
namespace f4m_1429e8400 {
// src: PC_PDB_2019 0x1429e8400: fSandboxSleepStartMin. One definition, two functions: its dynamic initializer 0x1429e8400 and its atexit
// destructor 0x142b78a10.
SettingT<GameSettingCollection> fSandboxSleepStartMin("fSandboxSleepStartMin", 19.0f);
}   // namespace f4m_1429e8400

// @f4 0x1429e8460
// `dynamic initializer for 'fSceneFillerMaxDistFromPlayer''   aiformulas.cpp:644
namespace f4m_1429e8470 {
// src: PC_PDB_2019 0x1429e8470: fSceneFillerMaxDistFromPlayer. One definition, two functions: its dynamic initializer 0x1429e8470 and its atexit
// destructor 0x142b78a50.
SettingT<GameSettingCollection> fSceneFillerMaxDistFromPlayer("fSceneFillerMaxDistFromPlayer", 1000.0f);
}   // namespace f4m_1429e8470

// @f4 0x1429e84d0
// `dynamic initializer for 'fSceneFillerMinDistFromPlayer''   aiformulas.cpp:643
namespace f4m_1429e84e0 {
// src: PC_PDB_2019 0x1429e84e0: fSceneFillerMinDistFromPlayer. One definition, two functions: its dynamic initializer 0x1429e84e0 and its atexit
// destructor 0x142b78a90.
SettingT<GameSettingCollection> fSceneFillerMinDistFromPlayer("fSceneFillerMinDistFromPlayer", 100.0f);
}   // namespace f4m_1429e84e0

// @f4 0x1429e8540
// `dynamic initializer for 'fSceneFillerSecondsAfterRepositionBeforeNextReposition''   aiformulas.cpp:642
namespace f4m_1429e8550 {
// src: PC_PDB_2019 0x1429e8550: fSceneFillerSecondsAfterRepositionBeforeNextReposition. One definition, two functions: its dynamic initializer 0x1429e8550 and its atexit
// destructor 0x142b78ad0.
SettingT<GameSettingCollection> fSceneFillerSecondsAfterRepositionBeforeNextReposition("fSceneFillerSecondsAfterRepositionBeforeNextReposition", 2.0f);
}   // namespace f4m_1429e8550

// @f4 0x1429e85b0
// `dynamic initializer for 'fSceneFillerSecondsOffscreenBeforeReposition''   aiformulas.cpp:641
namespace f4m_1429e85c0 {
// src: PC_PDB_2019 0x1429e85c0: fSceneFillerSecondsOffscreenBeforeReposition. One definition, two functions: its dynamic initializer 0x1429e85c0 and its atexit
// destructor 0x142b78b10.
SettingT<GameSettingCollection> fSceneFillerSecondsOffscreenBeforeReposition("fSceneFillerTimeOffscreenBeforeReposition", 4.0f);
}   // namespace f4m_1429e85c0

// @f4 0x1429e8620
// `dynamic initializer for 'fSittingMaxLookingDown''   aiformulas.cpp:494
namespace f4m_1429e8630 {
// src: PC_PDB_2019 0x1429e8630: fSittingMaxLookingDown. One definition, two functions: its dynamic initializer 0x1429e8630 and its atexit
// destructor 0x142b78b50.
SettingT<GameSettingCollection> fSittingMaxLookingDown("fSittingMaxLookingDown", 40.0f);
}   // namespace f4m_1429e8630

// @f4 0x1429e8690
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429e86a0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429e86a0

// @f4 0x1429e86b0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429e86c0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429e86c0

// @f4 0x1429e86d0
// `dynamic initializer for 'fSmallBumpSpeed''   aiformulas.cpp:118
namespace f4m_1429e86e0 {
// src: PC_PDB_2019 0x1429e86e0: fSmallBumpSpeed. One definition, two functions: its dynamic initializer 0x1429e86e0 and its atexit
// destructor 0x142b78b90.
SettingT<GameSettingCollection> fSmallBumpSpeed("fSmallBumpSpeed", 300.0f);
}   // namespace f4m_1429e86e0

// @f4 0x1429e8740
// `dynamic initializer for 'fSneakActionMult''   aiformulas.cpp:88
namespace f4m_1429e8750 {
// src: PC_PDB_2019 0x1429e8750: fSneakActionMult. One definition, two functions: its dynamic initializer 0x1429e8750 and its atexit
// destructor 0x142b78bd0.
SettingT<GameSettingCollection> fSneakActionMult("fSneakActionMult", 1.0f);
}   // namespace f4m_1429e8750

// @f4 0x1429e87b0
// `dynamic initializer for 'fSneakAgilitySkillMax''   aiformulas.cpp:65
namespace f4m_1429e87c0 {
// src: PC_PDB_2019 0x1429e87c0: fSneakAgilitySkillMax. One definition, two functions: its dynamic initializer 0x1429e87c0 and its atexit
// destructor 0x142b78c10.
SettingT<GameSettingCollection> fSneakAgilitySkillMax("fSneakAgilitySkillMax", 50.0f);
}   // namespace f4m_1429e87c0

// @f4 0x1429e8820
// `dynamic initializer for 'fSneakAgilitySkillMin''   aiformulas.cpp:64
namespace f4m_1429e8830 {
// src: PC_PDB_2019 0x1429e8830: fSneakAgilitySkillMin. One definition, two functions: its dynamic initializer 0x1429e8830 and its atexit
// destructor 0x142b78c50.
SettingT<GameSettingCollection> fSneakAgilitySkillMin("fSneakAgilitySkillMin", 0.0f);
}   // namespace f4m_1429e8830

// @f4 0x1429e8890
// `dynamic initializer for 'fSneakAlertMod''   aiformulas.cpp:95
namespace f4m_1429e88a0 {
// src: PC_PDB_2019 0x1429e88a0: fSneakAlertMod. One definition, two functions: its dynamic initializer 0x1429e88a0 and its atexit
// destructor 0x142b78c90.
SettingT<GameSettingCollection> fSneakAlertMod("fSneakAlertMod", 0.0f);
}   // namespace f4m_1429e88a0

// @f4 0x1429e8900
// `dynamic initializer for 'fSneakAmbushNonTargetMod''   aiformulas.cpp:337
namespace f4m_1429e8910 {
// src: PC_PDB_2019 0x1429e8910: fSneakAmbushNonTargetMod. One definition, two functions: its dynamic initializer 0x1429e8910 and its atexit
// destructor 0x142b78cd0.
SettingT<GameSettingCollection> fSneakAmbushNonTargetMod("fSneakAmbushNonTargetMod", -0.25f);
}   // namespace f4m_1429e8910

// @f4 0x1429e8970
// `dynamic initializer for 'fSneakAmbushTargetMod''   aiformulas.cpp:53
namespace f4m_1429e8980 {
// src: PC_PDB_2019 0x1429e8980: fSneakAmbushTargetMod. One definition, two functions: its dynamic initializer 0x1429e8980 and its atexit
// destructor 0x142b78d10.
SettingT<GameSettingCollection> fSneakAmbushTargetMod("fSneakAmbushTargetMod", 0.5f);
}   // namespace f4m_1429e8980

// @f4 0x1429e89e0
// `dynamic initializer for 'fSneakCombatMod''   aiformulas.cpp:336
namespace f4m_1429e89f0 {
// src: PC_PDB_2019 0x1429e89f0: fSneakCombatMod. One definition, two functions: its dynamic initializer 0x1429e89f0 and its atexit
// destructor 0x142b78d50.
SettingT<GameSettingCollection> fSneakCombatMod("fSneakCombatMod", -0.4f);
}   // namespace f4m_1429e89f0

// @f4 0x1429e8a50
// `dynamic initializer for 'fSneakDetectionSizeLarge''   aiformulas.cpp:107
namespace f4m_1429e8a60 {
// src: PC_PDB_2019 0x1429e8a60: fSneakDetectionSizeLarge. One definition, two functions: its dynamic initializer 0x1429e8a60 and its atexit
// destructor 0x142b78d90.
SettingT<GameSettingCollection> fSneakDetectionSizeLarge("fSneakDetectionSizeLarge", 1.5f);
}   // namespace f4m_1429e8a60

// @f4 0x1429e8ac0
// `dynamic initializer for 'fSneakDetectionSizeNormal''   aiformulas.cpp:106
namespace f4m_1429e8ad0 {
// src: PC_PDB_2019 0x1429e8ad0: fSneakDetectionSizeNormal. One definition, two functions: its dynamic initializer 0x1429e8ad0 and its atexit
// destructor 0x142b78dd0.
SettingT<GameSettingCollection> fSneakDetectionSizeNormal("fSneakDetectionSizeNormal", 1.0f);
}   // namespace f4m_1429e8ad0

// @f4 0x1429e8b30
// `dynamic initializer for 'fSneakDetectionSizeSmall''   aiformulas.cpp:105
namespace f4m_1429e8b40 {
// src: PC_PDB_2019 0x1429e8b40: fSneakDetectionSizeSmall. One definition, two functions: its dynamic initializer 0x1429e8b40 and its atexit
// destructor 0x142b78e10.
SettingT<GameSettingCollection> fSneakDetectionSizeSmall("fSneakDetectionSizeSmall", 0.5f);
}   // namespace f4m_1429e8b40

// @f4 0x1429e8ba0
// `dynamic initializer for 'fSneakDetectionSizeVeryLarge''   aiformulas.cpp:108
namespace f4m_1429e8bb0 {
// src: PC_PDB_2019 0x1429e8bb0: fSneakDetectionSizeVeryLarge. One definition, two functions: its dynamic initializer 0x1429e8bb0 and its atexit
// destructor 0x142b78e50.
SettingT<GameSettingCollection> fSneakDetectionSizeVeryLarge("fSneakDetectionSizeVeryLarge", 2.0f);
}   // namespace f4m_1429e8bb0

// @f4 0x1429e8c10
// `dynamic initializer for 'fSneakDistanceAttenuationExponent''   aiformulas.cpp:99
namespace f4m_1429e8c20 {
// src: PC_PDB_2019 0x1429e8c20: fSneakDistanceAttenuationExponent. One definition, two functions: its dynamic initializer 0x1429e8c20 and its atexit
// destructor 0x142b78e90.
SettingT<GameSettingCollection> fSneakDistanceAttenuationExponent("fSneakDistanceAttenuationExponent", 2.0f);
}   // namespace f4m_1429e8c20

// @f4 0x1429e8c80
// `dynamic initializer for 'fSneakEquippedWeightBase''   aiformulas.cpp:71
namespace f4m_1429e8c90 {
// src: PC_PDB_2019 0x1429e8c90: fSneakEquippedWeightBase. One definition, two functions: its dynamic initializer 0x1429e8c90 and its atexit
// destructor 0x142b78ed0.
SettingT<GameSettingCollection> fSneakEquippedWeightBase("fSneakEquippedWeightBase", 12.0f);
}   // namespace f4m_1429e8c90

// @f4 0x1429e8cf0
// `dynamic initializer for 'fSneakEquippedWeightMult''   aiformulas.cpp:72
namespace f4m_1429e8d00 {
// src: PC_PDB_2019 0x1429e8d00: fSneakEquippedWeightMult. One definition, two functions: its dynamic initializer 0x1429e8d00 and its atexit
// destructor 0x142b78f10.
SettingT<GameSettingCollection> fSneakEquippedWeightMult("fSneakEquippedWeightMult", 0.5f);
}   // namespace f4m_1429e8d00

// @f4 0x1429e8d60
// `dynamic initializer for 'fSneakExteriorDistanceMult''   aiformulas.cpp:66
namespace f4m_1429e8d70 {
// src: PC_PDB_2019 0x1429e8d70: fSneakExteriorDistanceMult. One definition, two functions: its dynamic initializer 0x1429e8d70 and its atexit
// destructor 0x142b78f50.
SettingT<GameSettingCollection> fSneakExteriorDistanceMult("fSneakExteriorDistanceMult", 1.25f);
}   // namespace f4m_1429e8d70

// @f4 0x1429e8dd0
// `dynamic initializer for 'fSneakFlyingDistanceMult''   aiformulas.cpp:98
namespace f4m_1429e8de0 {
// src: PC_PDB_2019 0x1429e8de0: fSneakFlyingDistanceMult. One definition, two functions: its dynamic initializer 0x1429e8de0 and its atexit
// destructor 0x142b78f90.
SettingT<GameSettingCollection> fSneakFlyingDistanceMult("fSneakFlyingDistanceMult", 3.0f);
}   // namespace f4m_1429e8de0

// @f4 0x1429e8e40
// `dynamic initializer for 'fSneakLargeActorDistanceMult''   aiformulas.cpp:103
namespace f4m_1429e8e50 {
// src: PC_PDB_2019 0x1429e8e50: fSneakLargeActorDistanceMult. One definition, two functions: its dynamic initializer 0x1429e8e50 and its atexit
// destructor 0x142b78fd0.
SettingT<GameSettingCollection> fSneakLargeActorDistanceMult("fSneakLargeActorDistanceMult", 1.0f);
}   // namespace f4m_1429e8e50

// @f4 0x1429e8eb0
// `dynamic initializer for 'fSneakLightExteriorMult''   aiformulas.cpp:77
namespace f4m_1429e8ec0 {
// src: PC_PDB_2019 0x1429e8ec0: fSneakLightExteriorMult. One definition, two functions: its dynamic initializer 0x1429e8ec0 and its atexit
// destructor 0x142b79010.
SettingT<GameSettingCollection> fSneakLightExteriorMult("fSneakLightExteriorMult", 0.5f);
}   // namespace f4m_1429e8ec0

// @f4 0x1429e8f20
// `dynamic initializer for 'fSneakLightMoveMult''   aiformulas.cpp:90
namespace f4m_1429e8f30 {
// src: PC_PDB_2019 0x1429e8f30: fSneakLightMoveMult. One definition, two functions: its dynamic initializer 0x1429e8f30 and its atexit
// destructor 0x142b79050.
SettingT<GameSettingCollection> fSneakLightMoveMult("fSneakLightMoveMult", 0.2f);
}   // namespace f4m_1429e8f30

// @f4 0x1429e8f90
// `dynamic initializer for 'fSneakLightMult''   aiformulas.cpp:76
namespace f4m_1429e8fa0 {
// src: PC_PDB_2019 0x1429e8fa0: fSneakLightMult. One definition, two functions: its dynamic initializer 0x1429e8fa0 and its atexit
// destructor 0x142b79090.
SettingT<GameSettingCollection> fSneakLightMult("fSneakLightMult", 0.33f);
}   // namespace f4m_1429e8fa0

// @f4 0x1429e9000
// `dynamic initializer for 'fSneakLightRunMult''   aiformulas.cpp:91
namespace f4m_1429e9010 {
// src: PC_PDB_2019 0x1429e9010: fSneakLightRunMult. One definition, two functions: its dynamic initializer 0x1429e9010 and its atexit
// destructor 0x142b790d0.
SettingT<GameSettingCollection> fSneakLightRunMult("fSneakLightRunMult", 0.4f);
}   // namespace f4m_1429e9010

// @f4 0x1429e9070
// `dynamic initializer for 'fSneakMaxDistance''   aiformulas.cpp:69
namespace f4m_1429e9080 {
// src: PC_PDB_2019 0x1429e9080: fSneakMaxDistance. One definition, two functions: its dynamic initializer 0x1429e9080 and its atexit
// destructor 0x142b79110.
SettingT<GameSettingCollection> fSneakMaxDistance("fSneakMaxDistance", 4096.0f);
}   // namespace f4m_1429e9080

// @f4 0x1429e90e0
// `dynamic initializer for 'fSneakNoticedMin''   aiformulas.cpp:63
namespace f4m_1429e90f0 {
// src: PC_PDB_2019 0x1429e90f0: fSneakNoticedMin. One definition, two functions: its dynamic initializer 0x1429e90f0 and its atexit
// destructor 0x142b79150.
SettingT<GameSettingCollection> fSneakNoticedMin("fSneakNoticedMin", 0.0f);
}   // namespace f4m_1429e90f0

// @f4 0x1429e9150
// `dynamic initializer for 'fSneakPerceptionSkillMax''   aiformulas.cpp:97
namespace f4m_1429e9160 {
// src: PC_PDB_2019 0x1429e9160: fSneakPerceptionSkillMax. One definition, two functions: its dynamic initializer 0x1429e9160 and its atexit
// destructor 0x142b79190.
SettingT<GameSettingCollection> fSneakPerceptionSkillMax("fSneakPerceptionSkillMax", 90.0f);
}   // namespace f4m_1429e9160

// @f4 0x1429e91c0
// `dynamic initializer for 'fSneakPerceptionSkillMin''   aiformulas.cpp:96
namespace f4m_1429e91d0 {
// src: PC_PDB_2019 0x1429e91d0: fSneakPerceptionSkillMin. One definition, two functions: its dynamic initializer 0x1429e91d0 and its atexit
// destructor 0x142b791d0.
SettingT<GameSettingCollection> fSneakPerceptionSkillMin("fSneakPerceptionSkillMin", 10.0f);
}   // namespace f4m_1429e91d0

// @f4 0x1429e9230
// `dynamic initializer for 'fSneakRunningMult''   aiformulas.cpp:75
namespace f4m_1429e9240 {
// src: PC_PDB_2019 0x1429e9240: fSneakRunningMult. One definition, two functions: its dynamic initializer 0x1429e9240 and its atexit
// destructor 0x142b79210.
SettingT<GameSettingCollection> fSneakRunningMult("fSneakRunningMult", 2.0f);
}   // namespace f4m_1429e9240

// @f4 0x1429e92a0
// `dynamic initializer for 'fSneakSizeBase''   aiformulas.cpp:87
namespace f4m_1429e92b0 {
// src: PC_PDB_2019 0x1429e92b0: fSneakSizeBase. One definition, two functions: its dynamic initializer 0x1429e92b0 and its atexit
// destructor 0x142b79250.
SettingT<GameSettingCollection> fSneakSizeBase("fSneakSizeBase", 20.0f);
}   // namespace f4m_1429e92b0

// @f4 0x1429e9310
// `dynamic initializer for 'fSneakSkillMovementMult''   aiformulas.cpp:55
namespace f4m_1429e9320 {
// src: PC_PDB_2019 0x1429e9320: fSneakSkillMovementMult. One definition, two functions: its dynamic initializer 0x1429e9320 and its atexit
// destructor 0x142b79290.
SettingT<GameSettingCollection> fSneakSkillMovementMult("fSneakSkillMovementMult", 0.25f);
}   // namespace f4m_1429e9320

// @f4 0x1429e9380
// `dynamic initializer for 'fSneakSkillMult''   aiformulas.cpp:73
namespace f4m_1429e9390 {
// src: PC_PDB_2019 0x1429e9390: fSneakSkillMult. One definition, two functions: its dynamic initializer 0x1429e9390 and its atexit
// destructor 0x142b792d0.
SettingT<GameSettingCollection> fSneakSkillMult("fSneakSkillMult", 0.5f);
}   // namespace f4m_1429e9390

// @f4 0x1429e93f0
// `dynamic initializer for 'fSneakSleepBonus''   aiformulas.cpp:102
namespace f4m_1429e9400 {
// src: PC_PDB_2019 0x1429e9400: fSneakSleepBonus. One definition, two functions: its dynamic initializer 0x1429e9400 and its atexit
// destructor 0x142b79310.
SettingT<GameSettingCollection> fSneakSleepBonus("fSneakSleepBonus", 0.0f);
}   // namespace f4m_1429e9400

// @f4 0x1429e9460
// `dynamic initializer for 'fSneakSleepMod''   aiformulas.cpp:94
namespace f4m_1429e9470 {
// src: PC_PDB_2019 0x1429e9470: fSneakSleepMod. One definition, two functions: its dynamic initializer 0x1429e9470 and its atexit
// destructor 0x142b79350.
SettingT<GameSettingCollection> fSneakSleepMod("fSneakSleepMod", 0.0f);
}   // namespace f4m_1429e9470

// @f4 0x1429e94d0
// `dynamic initializer for 'fSneakSoundBaseValue''   aiformulas.cpp:68
namespace f4m_1429e94e0 {
// src: PC_PDB_2019 0x1429e94e0: fSneakSoundBaseValue. One definition, two functions: its dynamic initializer 0x1429e94e0 and its atexit
// destructor 0x142b79390.
SettingT<GameSettingCollection> fSneakSoundBaseValue("fSneakSoundBaseValue", -20.0f);
}   // namespace f4m_1429e94e0

// @f4 0x1429e9540
// `dynamic initializer for 'fSneakSoundLosMult''   aiformulas.cpp:74
namespace f4m_1429e9550 {
// src: PC_PDB_2019 0x1429e9550: fSneakSoundLosMult. One definition, two functions: its dynamic initializer 0x1429e9550 and its atexit
// destructor 0x142b793d0.
SettingT<GameSettingCollection> fSneakSoundLosMult("fSneakSoundLosMult", 0.3f);
}   // namespace f4m_1429e9550

// @f4 0x1429e95b0
// `dynamic initializer for 'fSneakSoundRatingMult''   aiformulas.cpp:56
namespace f4m_1429e95c0 {
// src: PC_PDB_2019 0x1429e95c0: fSneakSoundRatingMult. One definition, two functions: its dynamic initializer 0x1429e95c0 and its atexit
// destructor 0x142b79410.
SettingT<GameSettingCollection> fSneakSoundRatingMult("fSneakSoundRatingMult", 0.025f);
}   // namespace f4m_1429e95c0

// @f4 0x1429e9620
// `dynamic initializer for 'fSneakSoundsMult''   aiformulas.cpp:78
namespace f4m_1429e9630 {
// src: PC_PDB_2019 0x1429e9630: fSneakSoundsMult. One definition, two functions: its dynamic initializer 0x1429e9630 and its atexit
// destructor 0x142b79450.
SettingT<GameSettingCollection> fSneakSoundsMult("fSneakSoundsMult", 1.0f);
}   // namespace f4m_1429e9630

// @f4 0x1429e9690
// `dynamic initializer for 'fSneakStealthBoyMult''   aiformulas.cpp:100
namespace f4m_1429e96a0 {
// src: PC_PDB_2019 0x1429e96a0: fSneakStealthBoyMult. One definition, two functions: its dynamic initializer 0x1429e96a0 and its atexit
// destructor 0x142b79490.
SettingT<GameSettingCollection> fSneakStealthBoyMult("fSneakStealthBoyMult", 0.0f);
}   // namespace f4m_1429e96a0

// @f4 0x1429e9700
// `dynamic initializer for 'fSneakTargetObservedDistanceMult''   aiformulas.cpp:70
namespace f4m_1429e9710 {
// src: PC_PDB_2019 0x1429e9710: fSneakTargetObservedDistanceMult. One definition, two functions: its dynamic initializer 0x1429e9710 and its atexit
// destructor 0x142b794d0.
SettingT<GameSettingCollection> fSneakTargetObservedDistanceMult("fSneakTargetObservedDistanceMult", 1.25f);
}   // namespace f4m_1429e9710

// @f4 0x1429e9770
// `dynamic initializer for 'fSneakVisualBaseValue''   aiformulas.cpp:67
namespace f4m_1429e9780 {
// src: PC_PDB_2019 0x1429e9780: fSneakVisualBaseValue. One definition, two functions: its dynamic initializer 0x1429e9780 and its atexit
// destructor 0x142b79510.
SettingT<GameSettingCollection> fSneakVisualBaseValue("fSneakVisualBaseValue", -20.0f);
}   // namespace f4m_1429e9780

// @f4 0x1429e97e0
// `dynamic initializer for 'fSneakVisualCoverMod''   aiformulas.cpp:101
namespace f4m_1429e97f0 {
// src: PC_PDB_2019 0x1429e97f0: fSneakVisualCoverMod. One definition, two functions: its dynamic initializer 0x1429e97f0 and its atexit
// destructor 0x142b79550.
SettingT<GameSettingCollection> fSneakVisualCoverMod("fSneakVisualCoverMod", 0.5f);
}   // namespace f4m_1429e97f0

// @f4 0x1429e9850
// `dynamic initializer for 'fSneakVisualMinAngle''   aiformulas.cpp:59
namespace f4m_1429e9860 {
// src: PC_PDB_2019 0x1429e9860: fSneakVisualMinAngle. One definition, two functions: its dynamic initializer 0x1429e9860 and its atexit
// destructor 0x142b79590.
SettingT<GameSettingCollection> fSneakVisualMinAngle("fSneakVisualMinAngle", 45.0f);
}   // namespace f4m_1429e9860

// @f4 0x1429e98c0
// `dynamic initializer for 'fSneakVisualMinDistanceMax''   aiformulas.cpp:58
namespace f4m_1429e98d0 {
// src: PC_PDB_2019 0x1429e98d0: fSneakVisualMinDistanceMax. One definition, two functions: its dynamic initializer 0x1429e98d0 and its atexit
// destructor 0x142b795d0.
SettingT<GameSettingCollection> fSneakVisualMinDistanceMax("fSneakVisualMinDistanceMax", 300.0f);
}   // namespace f4m_1429e98d0

// @f4 0x1429e9930
// `dynamic initializer for 'fSneakVisualMinDistanceMin''   aiformulas.cpp:57
namespace f4m_1429e9940 {
// src: PC_PDB_2019 0x1429e9940: fSneakVisualMinDistanceMin. One definition, two functions: its dynamic initializer 0x1429e9940 and its atexit
// destructor 0x142b79610.
SettingT<GameSettingCollection> fSneakVisualMinDistanceMin("fSneakVisualMinDistanceMin", 150.0f);
}   // namespace f4m_1429e9940

// @f4 0x1429e99a0
// `dynamic initializer for 'fSneakVisualMinValue''   aiformulas.cpp:60
namespace f4m_1429e99b0 {
// src: PC_PDB_2019 0x1429e99b0: fSneakVisualMinValue. One definition, two functions: its dynamic initializer 0x1429e99b0 and its atexit
// destructor 0x142b79650.
SettingT<GameSettingCollection> fSneakVisualMinValue("fSneakVisualMinValue", 25.0f);
}   // namespace f4m_1429e99b0

// @f4 0x1429e9a10
// `dynamic initializer for 'fSneakVisualRatingMult''   aiformulas.cpp:54
namespace f4m_1429e9a20 {
// src: PC_PDB_2019 0x1429e9a20: fSneakVisualRatingMult. One definition, two functions: its dynamic initializer 0x1429e9a20 and its atexit
// destructor 0x142b79690.
SettingT<GameSettingCollection> fSneakVisualRatingMult("fSneakVisualRatingMult", 0.025f);
}   // namespace f4m_1429e9a20

// @f4 0x1429e9a80
// `dynamic initializer for 'fSortActorDistanceListTimer''   aiformulas.cpp:540
namespace f4m_1429e9a90 {
// src: PC_PDB_2019 0x1429e9a90: fSortActorDistanceListTimer. One definition, two functions: its dynamic initializer 0x1429e9a90 and its atexit
// destructor 0x142b796d0.
SettingT<GameSettingCollection> fSortActorDistanceListTimer("fSortActorDistanceListTimer", 3.0f);
}   // namespace f4m_1429e9a90

// @f4 0x1429e9af0
// `dynamic initializer for 'fSpeechcraftFavorMax''   aiformulas.cpp:1675
namespace f4m_1429e9b00 {
// src: PC_PDB_2019 0x1429e9b00: fSpeechcraftFavorMax. One definition, two functions: its dynamic initializer 0x1429e9b00 and its atexit
// destructor 0x142b79710.
SettingT<GameSettingCollection> fSpeechcraftFavorMax("fSpeechcraftFavorMax", 1.0f);
}   // namespace f4m_1429e9b00

// @f4 0x1429e9b60
// `dynamic initializer for 'fSpeechcraftFavorMin''   aiformulas.cpp:1674
namespace f4m_1429e9b70 {
// src: PC_PDB_2019 0x1429e9b70: fSpeechcraftFavorMin. One definition, two functions: its dynamic initializer 0x1429e9b70 and its atexit
// destructor 0x142b79750.
SettingT<GameSettingCollection> fSpeechcraftFavorMin("fSpeechcraftFavorMin", 0.5f);
}   // namespace f4m_1429e9b70

// @f4 0x1429e9bd0
// `dynamic initializer for 'fSpellCastingDetectionHitActorMod''   aiformulas.cpp:520
namespace f4m_1429e9be0 {
// src: PC_PDB_2019 0x1429e9be0: fSpellCastingDetectionHitActorMod. One definition, two functions: its dynamic initializer 0x1429e9be0 and its atexit
// destructor 0x142b79790.
SettingT<GameSettingCollection> fSpellCastingDetectionHitActorMod("fSpellCastingDetectionHitActorMod", 40.0f);
}   // namespace f4m_1429e9be0

// @f4 0x1429e9c40
// `dynamic initializer for 'fSpellCastingDetectionMod''   aiformulas.cpp:519
namespace f4m_1429e9c50 {
// src: PC_PDB_2019 0x1429e9c50: fSpellCastingDetectionMod. One definition, two functions: its dynamic initializer 0x1429e9c50 and its atexit
// destructor 0x142b797d0.
SettingT<GameSettingCollection> fSpellCastingDetectionMod("fSpellCastingDetectionMod", 10.0f);
}   // namespace f4m_1429e9c50

// @f4 0x1429e9cb0
// `dynamic initializer for 'fStaminaRegenDelayMax''   aiformulas.cpp:1562
namespace f4m_1429e9cc0 {
// src: PC_PDB_2019 0x1429e9cc0: fStaminaRegenDelayMax. One definition, two functions: its dynamic initializer 0x1429e9cc0 and its atexit
// destructor 0x142b79810.
SettingT<GameSettingCollection> fStaminaRegenDelayMax("fStaminaRegenDelayMax", 5.0f);
}   // namespace f4m_1429e9cc0

// @f4 0x1429e9d20
// `dynamic initializer for 'fSummonedCreatureFadeOutSeconds''   aiformulas.cpp:191
namespace f4m_1429e9d30 {
// src: PC_PDB_2019 0x1429e9d30: fSummonedCreatureFadeOutSeconds. One definition, two functions: its dynamic initializer 0x1429e9d30 and its atexit
// destructor 0x142b79850.
SettingT<GameSettingCollection> fSummonedCreatureFadeOutSeconds("fSummonedCreatureFadeOutSeconds", 3.0f);
}   // namespace f4m_1429e9d30

// @f4 0x1429e9d90
// `dynamic initializer for 'fSummonedCreatureMaxFollowDist''   aiformulas.cpp:678
namespace f4m_1429e9da0 {
// src: PC_PDB_2019 0x1429e9da0: fSummonedCreatureMaxFollowDist. One definition, two functions: its dynamic initializer 0x1429e9da0 and its atexit
// destructor 0x142b79890.
SettingT<GameSettingCollection> fSummonedCreatureMaxFollowDist("fSummonedCreatureMaxFollowDist", 400.0f);
}   // namespace f4m_1429e9da0

// @f4 0x1429e9e00
// `dynamic initializer for 'fSummonedCreatureMinFollowDist''   aiformulas.cpp:677
namespace f4m_1429e9e10 {
// src: PC_PDB_2019 0x1429e9e10: fSummonedCreatureMinFollowDist. One definition, two functions: its dynamic initializer 0x1429e9e10 and its atexit
// destructor 0x142b798d0.
SettingT<GameSettingCollection> fSummonedCreatureMinFollowDist("fSummonedCreatureMinFollowDist", 200.0f);
}   // namespace f4m_1429e9e10

// @f4 0x1429e9e70
// `dynamic initializer for 'fTakeBackTimerSetting''   aiformulas.cpp:550
namespace f4m_1429e9e80 {
// src: PC_PDB_2019 0x1429e9e80: fTakeBackTimerSetting. One definition, two functions: its dynamic initializer 0x1429e9e80 and its atexit
// destructor 0x142b79910.
SettingT<GameSettingCollection> fTakeBackTimerSetting("fTakeBackTimerSetting", 20.0f);
}   // namespace f4m_1429e9e80

// @f4 0x1429e9ee0
// `dynamic initializer for 'fTeammateAggroOnDistancefromPlayer''   aiformulas.cpp:249
namespace f4m_1429e9ef0 {
// src: PC_PDB_2019 0x1429e9ef0: fTeammateAggroOnDistancefromPlayer. One definition, two functions: its dynamic initializer 0x1429e9ef0 and its atexit
// destructor 0x142b79950.
SettingT<GameSettingCollection> fTeammateAggroOnDistancefromPlayer("fTeammateAggroOnDistancefromPlayer", 4000.0f);
}   // namespace f4m_1429e9ef0

// @f4 0x1429e9f50
// `dynamic initializer for 'fTeleportDoorActivateDelayTimer''   aiformulas.cpp:484
namespace f4m_1429e9f60 {
// src: PC_PDB_2019 0x1429e9f60: fTeleportDoorActivateDelayTimer. One definition, two functions: its dynamic initializer 0x1429e9f60 and its atexit
// destructor 0x142b79990.
SettingT<GameSettingCollection> fTeleportDoorActivateDelayTimer("fTeleportDoorActivateDelayTimer", 0.0f);
}   // namespace f4m_1429e9f60

// @f4 0x1429e9fc0
// `dynamic initializer for 'fTeleportDoorActivatePlayerBusyTimer''   aiformulas.cpp:491
namespace f4m_1429e9fd0 {
// src: PC_PDB_2019 0x1429e9fd0: fTeleportDoorActivatePlayerBusyTimer. One definition, two functions: its dynamic initializer 0x1429e9fd0 and its atexit
// destructor 0x142b799d0.
SettingT<GameSettingCollection> fTeleportDoorActivatePlayerBusyTimer("fTeleportDoorActivatePlayerBusyTimer", 7.0f);
}   // namespace f4m_1429e9fd0

// @f4 0x1429ea030
// `dynamic initializer for 'fTimeBetweenIdleChatter''   aiformulas.cpp:171
namespace f4m_1429ea040 {
// src: PC_PDB_2019 0x1429ea040: fTimeBetweenIdleChatter. One definition, two functions: its dynamic initializer 0x1429ea040 and its atexit
// destructor 0x142b79a10.
SettingT<GameSettingCollection> fTimeBetweenIdleChatter("fTimeBetweenIdleChatter", 4.0f);
}   // namespace f4m_1429ea040

// @f4 0x1429ea0a0
// `dynamic initializer for 'fTriggerAvoidPlayerDistance''   aiformulas.cpp:110
namespace f4m_1429ea0b0 {
// src: PC_PDB_2019 0x1429ea0b0: fTriggerAvoidPlayerDistance. One definition, two functions: its dynamic initializer 0x1429ea0b0 and its atexit
// destructor 0x142b79a50.
SettingT<GameSettingCollection> fTriggerAvoidPlayerDistance("fTriggerAvoidPlayerDistance", 400.0f);
}   // namespace f4m_1429ea0b0

// @f4 0x1429ea110
// `dynamic initializer for 'fVoiceRateBase''   aiformulas.cpp:1406
namespace f4m_1429ea120 {
// src: PC_PDB_2019 0x1429ea120: fVoiceRateBase. One definition, two functions: its dynamic initializer 0x1429ea120 and its atexit
// destructor 0x142b79a90.
SettingT<GameSettingCollection> fVoiceRateBase("fVoiceRateBase", 5.0f);
}   // namespace f4m_1429ea120

// @f4 0x1429ea180
// `dynamic initializer for 'fWarningTimer''   aiformulas.cpp:549
namespace f4m_1429ea190 {
// src: PC_PDB_2019 0x1429ea190: fWarningTimer. One definition, two functions: its dynamic initializer 0x1429ea190 and its atexit
// destructor 0x142b79ad0.
SettingT<GameSettingCollection> fWarningTimer("fWarningTimer", 5.0f);
}   // namespace f4m_1429ea190

// @f4 0x1429ea1f0
// `dynamic initializer for 'fWarningWarnTimer''   aiformulas.cpp:548
namespace f4m_1429ea200 {
// src: PC_PDB_2019 0x1429ea200: fWarningWarnTimer. One definition, two functions: its dynamic initializer 0x1429ea200 and its atexit
// destructor 0x142b79b10.
SettingT<GameSettingCollection> fWarningWarnTimer("fWarningWarnTimer", 1.0f);
}   // namespace f4m_1429ea200

// @f4 0x1429ea260
// `dynamic initializer for 'fWaterKnockdownSizeLarge''   aiformulas.cpp:175
namespace f4m_1429ea270 {
// src: PC_PDB_2019 0x1429ea270: fWaterKnockdownSizeLarge. One definition, two functions: its dynamic initializer 0x1429ea270 and its atexit
// destructor 0x142b79b50.
SettingT<GameSettingCollection> fWaterKnockdownSizeLarge("fWaterKnockdownSizeLarge", 0.75f);
}   // namespace f4m_1429ea270

// @f4 0x1429ea2d0
// `dynamic initializer for 'fWaterKnockdownSizeNormal''   aiformulas.cpp:174
namespace f4m_1429ea2e0 {
// src: PC_PDB_2019 0x1429ea2e0: fWaterKnockdownSizeNormal. One definition, two functions: its dynamic initializer 0x1429ea2e0 and its atexit
// destructor 0x142b79b90.
SettingT<GameSettingCollection> fWaterKnockdownSizeNormal("fWaterKnockdownSizeNormal", 0.5f);
}   // namespace f4m_1429ea2e0

// @f4 0x1429ea340
// `dynamic initializer for 'fWaterKnockdownSizeSmall''   aiformulas.cpp:173
namespace f4m_1429ea350 {
// src: PC_PDB_2019 0x1429ea350: fWaterKnockdownSizeSmall. One definition, two functions: its dynamic initializer 0x1429ea350 and its atexit
// destructor 0x142b79bd0.
SettingT<GameSettingCollection> fWaterKnockdownSizeSmall("fWaterKnockdownSizeSmall", 0.25f);
}   // namespace f4m_1429ea350

// @f4 0x1429ea3b0
// `dynamic initializer for 'fWaterKnockdownSizeVeryLarge''   aiformulas.cpp:176
namespace f4m_1429ea3c0 {
// src: PC_PDB_2019 0x1429ea3c0: fWaterKnockdownSizeVeryLarge. One definition, two functions: its dynamic initializer 0x1429ea3c0 and its atexit
// destructor 0x142b79c10.
SettingT<GameSettingCollection> fWaterKnockdownSizeVeryLarge("fWaterKnockdownSizeVeryLarge", 1.0f);
}   // namespace f4m_1429ea3c0

// @f4 0x1429ea420
// `dynamic initializer for 'fWaterKnockdownVelocity''   aiformulas.cpp:172
namespace f4m_1429ea430 {
// src: PC_PDB_2019 0x1429ea430: fWaterKnockdownVelocity. One definition, two functions: its dynamic initializer 0x1429ea430 and its atexit
// destructor 0x142b79c50.
SettingT<GameSettingCollection> fWaterKnockdownVelocity("fWaterKnockdownVelocity", 10.0f);
}   // namespace f4m_1429ea430

// @f4 0x1429ea490
// `dynamic initializer for 'fXPModBase''   aiformulas.cpp:1846
namespace f4m_1429ea4a0 {
// src: PC_PDB_2019 0x1429ea4a0: fXPModBase. One definition, two functions: its dynamic initializer 0x1429ea4a0 and its atexit
// destructor 0x142b79c90.
SettingT<GameSettingCollection> fXPModBase("fXPModBase", 0.5f);
}   // namespace f4m_1429ea4a0

// @f4 0x1429ea500
// `dynamic initializer for 'fXPModMult''   aiformulas.cpp:1847
namespace f4m_1429ea510 {
// src: PC_PDB_2019 0x1429ea510: fXPModMult. One definition, two functions: its dynamic initializer 0x1429ea510 and its atexit
// destructor 0x142b79cd0.
SettingT<GameSettingCollection> fXPModMult("fXPModMult", 0.1f);
}   // namespace f4m_1429ea510

// @f4 0x1429ea570
// `dynamic initializer for 'iAIMaxSocialDistanceToTriggerEvent''   aiformulas.cpp:311
namespace f4m_1429ea580 {
// src: PC_PDB_2019 0x1429ea580: iAIMaxSocialDistanceToTriggerEvent. One definition, two functions: its dynamic initializer 0x1429ea580 and its atexit
// destructor 0x142b79d10.
SettingT<GameSettingCollection> iAIMaxSocialDistanceToTriggerEvent("iAIMaxSocialDistanceToTriggerEvent", 500);
}   // namespace f4m_1429ea580

// @f4 0x1429ea5d0
// `dynamic initializer for 'iAINumberActorsComplexScene''   aiformulas.cpp:538
namespace f4m_1429ea5e0 {
// src: PC_PDB_2019 0x1429ea5e0: iAINumberActorsComplexScene. One definition, two functions: its dynamic initializer 0x1429ea5e0 and its atexit
// destructor 0x142b79d50.
SettingT<GameSettingCollection> iAINumberActorsComplexScene("iAINumberActorsComplexScene", 20);
}   // namespace f4m_1429ea5e0

// @f4 0x1429ea630
// `dynamic initializer for 'iAINumberDaysToStayAngryforCrime''   aiformulas.cpp:713
namespace f4m_1429ea640 {
// src: PC_PDB_2019 0x1429ea640: iAINumberDaysToStayAngryforCrime. One definition, two functions: its dynamic initializer 0x1429ea640 and its atexit
// destructor 0x142b79d90.
SettingT<GameSettingCollection> iAINumberDaysToStayAngryforCrime("iAINumberDaysToStayAngryforCrime", 1);
}   // namespace f4m_1429ea640

// @f4 0x1429ea690
// `dynamic initializer for 'iAINumberDaysToStayBribed''   aiformulas.cpp:712
namespace f4m_1429ea6a0 {
// src: PC_PDB_2019 0x1429ea6a0: iAINumberDaysToStayBribed. One definition, two functions: its dynamic initializer 0x1429ea6a0 and its atexit
// destructor 0x142b79dd0.
SettingT<GameSettingCollection> iAINumberDaysToStayBribed("iAINumberDaysToStayBribed", 1);
}   // namespace f4m_1429ea6a0

// @f4 0x1429ea6f0
// `dynamic initializer for 'iAINumberDaysToStayIntimidated''   aiformulas.cpp:711
namespace f4m_1429ea700 {
// src: PC_PDB_2019 0x1429ea700: iAINumberDaysToStayIntimidated. One definition, two functions: its dynamic initializer 0x1429ea700 and its atexit
// destructor 0x142b79e10.
SettingT<GameSettingCollection> iAINumberDaysToStayIntimidated("iAINumberDaysToStayIntimidated", 1);
}   // namespace f4m_1429ea700

// @f4 0x1429ea750
// `dynamic initializer for 'iAISocialDistanceToTriggerEvent''   aiformulas.cpp:310
namespace f4m_1429ea760 {
// src: PC_PDB_2019 0x1429ea760: iAISocialDistanceToTriggerEvent. One definition, two functions: its dynamic initializer 0x1429ea760 and its atexit
// destructor 0x142b79e50.
SettingT<GameSettingCollection> iAISocialDistanceToTriggerEvent("iAISocialDistanceToTriggerEvent", 90);
}   // namespace f4m_1429ea760

// @f4 0x1429ea7b0
// `dynamic initializer for 'iAIVoicefileFadeOut''   aiformulas.cpp:476
namespace f4m_1429ea7c0 {
// src: PC_PDB_2019 0x1429ea7c0: iAIVoicefileFadeOut. One definition, two functions: its dynamic initializer 0x1429ea7c0 and its atexit
// destructor 0x142b79e90.
SettingT<GameSettingCollection> iAIVoicefileFadeOut("iAIVoicefileFadeOut", 1000);
}   // namespace f4m_1429ea7c0

// @f4 0x1429ea810
// `dynamic initializer for 'iActorIntelligenceHigh''   aiformulas.cpp:1861
namespace f4m_1429ea820 {
// src: PC_PDB_2019 0x1429ea820: iActorIntelligenceHigh. One definition, two functions: its dynamic initializer 0x1429ea820 and its atexit
// destructor 0x142b79ed0.
SettingT<GameSettingCollection> iActorIntelligenceHigh("iActorIntelligenceHigh", 7);
}   // namespace f4m_1429ea820

// @f4 0x1429ea870
// `dynamic initializer for 'iActorIntelligenceModerate''   aiformulas.cpp:1859
namespace f4m_1429ea880 {
// src: PC_PDB_2019 0x1429ea880: iActorIntelligenceModerate. One definition, two functions: its dynamic initializer 0x1429ea880 and its atexit
// destructor 0x142b79f10.
SettingT<GameSettingCollection> iActorIntelligenceModerate("iActorIntelligenceModerate", 3);
}   // namespace f4m_1429ea880

// @f4 0x1429ea8d0
// `dynamic initializer for 'iActorIntelligenceNone''   aiformulas.cpp:1858
namespace f4m_1429ea8e0 {
// src: PC_PDB_2019 0x1429ea8e0: iActorIntelligenceNone. One definition, two functions: its dynamic initializer 0x1429ea8e0 and its atexit
// destructor 0x142b79f50.
SettingT<GameSettingCollection> iActorIntelligenceNone("iActorIntelligenceNone", 0);
}   // namespace f4m_1429ea8e0

// @f4 0x1429ea930
// `dynamic initializer for 'iActorIntelligenceNormal''   aiformulas.cpp:1860
namespace f4m_1429ea940 {
// src: PC_PDB_2019 0x1429ea940: iActorIntelligenceNormal. One definition, two functions: its dynamic initializer 0x1429ea940 and its atexit
// destructor 0x142b79f90.
SettingT<GameSettingCollection> iActorIntelligenceNormal("iActorIntelligenceNormal", 5);
}   // namespace f4m_1429ea940

// @f4 0x1429ea990
// `dynamic initializer for 'iActorKeepTurnDegree''   aiformulas.cpp:488
namespace f4m_1429ea9a0 {
// src: PC_PDB_2019 0x1429ea9a0: iActorKeepTurnDegree. One definition, two functions: its dynamic initializer 0x1429ea9a0 and its atexit
// destructor 0x142b79fd0.
SettingT<GameSettingCollection> iActorKeepTurnDegree("iActorKeepTurnDegree", 10);
}   // namespace f4m_1429ea9a0

// @f4 0x1429ea9f0
// `dynamic initializer for 'iActorTorsoMaxRotation''   aiformulas.cpp:487
namespace f4m_1429eaa00 {
// src: PC_PDB_2019 0x1429eaa00: iActorTorsoMaxRotation. One definition, two functions: its dynamic initializer 0x1429eaa00 and its atexit
// destructor 0x142b7a010.
SettingT<GameSettingCollection> iActorTorsoMaxRotation("iActorTorsoMaxRotation", 45);
}   // namespace f4m_1429eaa00

// @f4 0x1429eaa50
// `dynamic initializer for 'iAlertAgressionMin''   aiformulas.cpp:380
namespace f4m_1429eaa60 {
// src: PC_PDB_2019 0x1429eaa60: iAlertAgressionMin. One definition, two functions: its dynamic initializer 0x1429eaa60 and its atexit
// destructor 0x142b7a050.
SettingT<GameSettingCollection> iAlertAgressionMin("iAlertAgressionMin", 50);
}   // namespace f4m_1429eaa60

// @f4 0x1429eaab0
// `dynamic initializer for 'iAllyHitCombatAllowed''   aiformulas.cpp:297
namespace f4m_1429eaac0 {
// src: PC_PDB_2019 0x1429eaac0: iAllyHitCombatAllowed. One definition, two functions: its dynamic initializer 0x1429eaac0 and its atexit
// destructor 0x142b7a090.
SettingT<GameSettingCollection> iAllyHitCombatAllowed("iAllyHitCombatAllowed", 1000);
}   // namespace f4m_1429eaac0

// @f4 0x1429eab10
// `dynamic initializer for 'iAllyHitNonCombatAllowed''   aiformulas.cpp:298
namespace f4m_1429eab20 {
// src: PC_PDB_2019 0x1429eab20: iAllyHitNonCombatAllowed. One definition, two functions: its dynamic initializer 0x1429eab20 and its atexit
// destructor 0x142b7a0d0.
SettingT<GameSettingCollection> iAllyHitNonCombatAllowed("iAllyHitNonCombatAllowed", 3);
}   // namespace f4m_1429eab20

// @f4 0x1429eab70
// `dynamic initializer for 'iArrestOnSightNonViolent''   aiformulas.cpp:552
namespace f4m_1429eab80 {
// src: PC_PDB_2019 0x1429eab80: iArrestOnSightNonViolent. One definition, two functions: its dynamic initializer 0x1429eab80 and its atexit
// destructor 0x142b7a110.
SettingT<GameSettingCollection> iArrestOnSightNonViolent("iArrestOnSightNonViolent", 1000);
}   // namespace f4m_1429eab80

// @f4 0x1429eabd0
// `dynamic initializer for 'iArrestOnSightViolent''   aiformulas.cpp:553
namespace f4m_1429eabe0 {
// src: PC_PDB_2019 0x1429eabe0: iArrestOnSightViolent. One definition, two functions: its dynamic initializer 0x1429eabe0 and its atexit
// destructor 0x142b7a150.
SettingT<GameSettingCollection> iArrestOnSightViolent("iArrestOnSightViolent", 999);
}   // namespace f4m_1429eabe0

// @f4 0x1429eac30
// `dynamic initializer for 'iAttackOnSightNonViolent''   aiformulas.cpp:554
namespace f4m_1429eac40 {
// src: PC_PDB_2019 0x1429eac40: iAttackOnSightNonViolent. One definition, two functions: its dynamic initializer 0x1429eac40 and its atexit
// destructor 0x142b7a190.
SettingT<GameSettingCollection> iAttackOnSightNonViolent("iAttackOnSightNonViolent", 0);
}   // namespace f4m_1429eac40

// @f4 0x1429eac90
// `dynamic initializer for 'iAttackOnSightViolent''   aiformulas.cpp:555
namespace f4m_1429eaca0 {
// src: PC_PDB_2019 0x1429eaca0: iAttackOnSightViolent. One definition, two functions: its dynamic initializer 0x1429eaca0 and its atexit
// destructor 0x142b7a1d0.
SettingT<GameSettingCollection> iAttackOnSightViolent("iAttackOnSightViolent", 2999);
}   // namespace f4m_1429eaca0

// @f4 0x1429eacf0
// `dynamic initializer for 'iBoneLODDistMult''   aiformulas.cpp:187
namespace f4m_1429ead00 {
// src: PC_PDB_2019 0x1429ead00: iBoneLODDistMult. One definition, two functions: its dynamic initializer 0x1429ead00 and its atexit
// destructor 0x142b7a210.
SettingT<GameSettingCollection> iBoneLODDistMult("iBoneLODDistMult", 1000);
}   // namespace f4m_1429ead00

// @f4 0x1429ead50
// `dynamic initializer for 'iCombatCurrentTargetBonus''   aiformulas.cpp:507
namespace f4m_1429ead60 {
// src: PC_PDB_2019 0x1429ead60: iCombatCurrentTargetBonus. One definition, two functions: its dynamic initializer 0x1429ead60 and its atexit
// destructor 0x142b7a250.
SettingT<GameSettingCollection> iCombatCurrentTargetBonus("iCurrentTargetBonus", 50);
}   // namespace f4m_1429ead60

// @f4 0x1429eadb0
// `dynamic initializer for 'iCrimeAlarmLowRecDistance''   aiformulas.cpp:382
namespace f4m_1429eadc0 {
// src: PC_PDB_2019 0x1429eadc0: iCrimeAlarmLowRecDistance. One definition, two functions: its dynamic initializer 0x1429eadc0 and its atexit
// destructor 0x142b7a290.
SettingT<GameSettingCollection> iCrimeAlarmLowRecDistance("iCrimeAlarmLowRecDistance", 2000);
}   // namespace f4m_1429eadc0

// @f4 0x1429eae10
// `dynamic initializer for 'iCrimeAlarmRecDistance''   aiformulas.cpp:381
namespace f4m_1429eae20 {
// src: PC_PDB_2019 0x1429eae20: iCrimeAlarmRecDistance. One definition, two functions: its dynamic initializer 0x1429eae20 and its atexit
// destructor 0x142b7a2d0.
SettingT<GameSettingCollection> iCrimeAlarmRecDistance("iCrimeAlarmRecDistance", 4000);
}   // namespace f4m_1429eae20

// @f4 0x1429eae70
// `dynamic initializer for 'iCrimeCommentNumber''   aiformulas.cpp:182
namespace f4m_1429eae80 {
// src: PC_PDB_2019 0x1429eae80: iCrimeCommentNumber. One definition, two functions: its dynamic initializer 0x1429eae80 and its atexit
// destructor 0x142b7a310.
SettingT<GameSettingCollection> iCrimeCommentNumber("iCrimeCommentNumber", 2);
}   // namespace f4m_1429eae80

// @f4 0x1429eaed0
// `dynamic initializer for 'iCrimeEnemyCoolDownTimer''   aiformulas.cpp:557
namespace f4m_1429eaee0 {
// src: PC_PDB_2019 0x1429eaee0: iCrimeEnemyCoolDownTimer. One definition, two functions: its dynamic initializer 0x1429eaee0 and its atexit
// destructor 0x142b7a350.
SettingT<GameSettingCollection> iCrimeEnemyCoolDownTimer("iCrimeEnemyCoolDownTimer", 24);
}   // namespace f4m_1429eaee0

// @f4 0x1429eaf30
// `dynamic initializer for 'iCrimeFavorBaseValue''   aiformulas.cpp:221
namespace f4m_1429eaf40 {
// src: PC_PDB_2019 0x1429eaf40: iCrimeFavorBaseValue. One definition, two functions: its dynamic initializer 0x1429eaf40 and its atexit
// destructor 0x142b7a390.
SettingT<GameSettingCollection> iCrimeFavorBaseValue("iCrimeFavorBaseValue", 0);
}   // namespace f4m_1429eaf40

// @f4 0x1429eaf90
// `dynamic initializer for 'iCrimeRegardBaseValue''   aiformulas.cpp:224
namespace f4m_1429eafa0 {
// src: PC_PDB_2019 0x1429eafa0: iCrimeRegardBaseValue. One definition, two functions: its dynamic initializer 0x1429eafa0 and its atexit
// destructor 0x142b7a3d0.
SettingT<GameSettingCollection> iCrimeRegardBaseValue("iCrimeRegardBaseValue", 0);
}   // namespace f4m_1429eafa0

// @f4 0x1429eaff0
// `dynamic initializer for 'iCrimeStealDontCareValue''   aiformulas.cpp:183
namespace f4m_1429eb000 {
// src: PC_PDB_2019 0x1429eb000: iCrimeStealDontCareValue. One definition, two functions: its dynamic initializer 0x1429eb000 and its atexit
// destructor 0x142b7a410.
SettingT<GameSettingCollection> iCrimeStealDontCareValue("iCrimeStealDontCareValue", 3);
}   // namespace f4m_1429eb000

// @f4 0x1429eb050
// `dynamic initializer for 'iDetectEventLightLevelExterior''   aiformulas.cpp:123
namespace f4m_1429eb060 {
// src: PC_PDB_2019 0x1429eb060: iDetectEventLightLevelExterior. One definition, two functions: its dynamic initializer 0x1429eb060 and its atexit
// destructor 0x142b7a450.
SettingT<GameSettingCollection> iDetectEventLightLevelExterior("iDetectEventLightLevelExterior", 100);
}   // namespace f4m_1429eb060

// @f4 0x1429eb0b0
// `dynamic initializer for 'iDetectEventLightLevelInterior''   aiformulas.cpp:124
namespace f4m_1429eb0c0 {
// src: PC_PDB_2019 0x1429eb0c0: iDetectEventLightLevelInterior. One definition, two functions: its dynamic initializer 0x1429eb0c0 and its atexit
// destructor 0x142b7a490.
SettingT<GameSettingCollection> iDetectEventLightLevelInterior("iDetectEventLightLevelInterior", 100);
}   // namespace f4m_1429eb0c0

// @f4 0x1429eb110
// `dynamic initializer for 'iDetectionObjectVisibilityMax''   aiformulas.cpp:162
namespace f4m_1429eb120 {
// src: PC_PDB_2019 0x1429eb120: iDetectionObjectVisibilityMax. One definition, two functions: its dynamic initializer 0x1429eb120 and its atexit
// destructor 0x142b7a4d0.
SettingT<GameSettingCollection> iDetectionObjectVisibilityMax("iDetectionObjectVisibilityMax", 3);
}   // namespace f4m_1429eb120

// @f4 0x1429eb170
// `dynamic initializer for 'iDispKaramMax''   aiformulas.cpp:542
namespace f4m_1429eb180 {
// src: PC_PDB_2019 0x1429eb180: iDispKaramMax. One definition, two functions: its dynamic initializer 0x1429eb180 and its atexit
// destructor 0x142b7a510.
SettingT<GameSettingCollection> iDispKaramMax("iDispKaramMax", 20);
}   // namespace f4m_1429eb180

// @f4 0x1429eb1d0
// `dynamic initializer for 'iDistancetoAttackedTarget''   aiformulas.cpp:334
namespace f4m_1429eb1e0 {
// src: PC_PDB_2019 0x1429eb1e0: iDistancetoAttackedTarget. One definition, two functions: its dynamic initializer 0x1429eb1e0 and its atexit
// destructor 0x142b7a550.
SettingT<GameSettingCollection> iDistancetoAttackedTarget("iDistancetoAttackedTarget", 384);
}   // namespace f4m_1429eb1e0

// @f4 0x1429eb230
// `dynamic initializer for 'iFavorAcquaintanceValue''   aiformulas.cpp:214
namespace f4m_1429eb240 {
// src: PC_PDB_2019 0x1429eb240: iFavorAcquaintanceValue. One definition, two functions: its dynamic initializer 0x1429eb240 and its atexit
// destructor 0x142b7a590.
SettingT<GameSettingCollection> iFavorAcquaintanceValue("iFavorAcquaintanceValue", 0);
}   // namespace f4m_1429eb240

// @f4 0x1429eb290
// `dynamic initializer for 'iFavorAllyValue''   aiformulas.cpp:211
namespace f4m_1429eb2a0 {
// src: PC_PDB_2019 0x1429eb2a0: iFavorAllyValue. One definition, two functions: its dynamic initializer 0x1429eb2a0 and its atexit
// destructor 0x142b7a5d0.
SettingT<GameSettingCollection> iFavorAllyValue("iFavorAllyValue", 300);
}   // namespace f4m_1429eb2a0

// @f4 0x1429eb2f0
// `dynamic initializer for 'iFavorArchnemesisValue''   aiformulas.cpp:218
namespace f4m_1429eb300 {
// src: PC_PDB_2019 0x1429eb300: iFavorArchnemesisValue. One definition, two functions: its dynamic initializer 0x1429eb300 and its atexit
// destructor 0x142b7a610.
SettingT<GameSettingCollection> iFavorArchnemesisValue("iFavorArchnemesisValue", 0);
}   // namespace f4m_1429eb300

// @f4 0x1429eb350
// `dynamic initializer for 'iFavorConfidantValue''   aiformulas.cpp:212
namespace f4m_1429eb360 {
// src: PC_PDB_2019 0x1429eb360: iFavorConfidantValue. One definition, two functions: its dynamic initializer 0x1429eb360 and its atexit
// destructor 0x142b7a650.
SettingT<GameSettingCollection> iFavorConfidantValue("iFavorConfidantValue", 200);
}   // namespace f4m_1429eb360

// @f4 0x1429eb3b0
// `dynamic initializer for 'iFavorEnemyValue''   aiformulas.cpp:217
namespace f4m_1429eb3c0 {
// src: PC_PDB_2019 0x1429eb3c0: iFavorEnemyValue. One definition, two functions: its dynamic initializer 0x1429eb3c0 and its atexit
// destructor 0x142b7a690.
SettingT<GameSettingCollection> iFavorEnemyValue("iFavorEnemyValue", 0);
}   // namespace f4m_1429eb3c0

// @f4 0x1429eb410
// `dynamic initializer for 'iFavorFoeValue''   aiformulas.cpp:216
namespace f4m_1429eb420 {
// src: PC_PDB_2019 0x1429eb420: iFavorFoeValue. One definition, two functions: its dynamic initializer 0x1429eb420 and its atexit
// destructor 0x142b7a6d0.
SettingT<GameSettingCollection> iFavorFoeValue("iFavorFoeValue", 0);
}   // namespace f4m_1429eb420

// @f4 0x1429eb470
// `dynamic initializer for 'iFavorFriendValue''   aiformulas.cpp:213
namespace f4m_1429eb480 {
// src: PC_PDB_2019 0x1429eb480: iFavorFriendValue. One definition, two functions: its dynamic initializer 0x1429eb480 and its atexit
// destructor 0x142b7a710.
SettingT<GameSettingCollection> iFavorFriendValue("iFavorFriendValue", 100);
}   // namespace f4m_1429eb480

// @f4 0x1429eb4d0
// `dynamic initializer for 'iFavorLoverValue''   aiformulas.cpp:210
namespace f4m_1429eb4e0 {
// src: PC_PDB_2019 0x1429eb4e0: iFavorLoverValue. One definition, two functions: its dynamic initializer 0x1429eb4e0 and its atexit
// destructor 0x142b7a750.
SettingT<GameSettingCollection> iFavorLoverValue("iFavorLoverValue", 400);
}   // namespace f4m_1429eb4e0

// @f4 0x1429eb530
// `dynamic initializer for 'iFavorPointsRestore''   aiformulas.cpp:227
namespace f4m_1429eb540 {
// src: PC_PDB_2019 0x1429eb540: iFavorPointsRestore. One definition, two functions: its dynamic initializer 0x1429eb540 and its atexit
// destructor 0x142b7a790.
SettingT<GameSettingCollection> iFavorPointsRestore("iFavorPointsRestore", 4);
}   // namespace f4m_1429eb540

// @f4 0x1429eb590
// `dynamic initializer for 'iFavorRivalValue''   aiformulas.cpp:215
namespace f4m_1429eb5a0 {
// src: PC_PDB_2019 0x1429eb5a0: iFavorRivalValue. One definition, two functions: its dynamic initializer 0x1429eb5a0 and its atexit
// destructor 0x142b7a7d0.
SettingT<GameSettingCollection> iFavorRivalValue("iFavorRivalValue", 0);
}   // namespace f4m_1429eb5a0

// @f4 0x1429eb5f0
// `dynamic initializer for 'iFriendHitCombatAllowed''   aiformulas.cpp:295
namespace f4m_1429eb600 {
// src: PC_PDB_2019 0x1429eb600: iFriendHitCombatAllowed. One definition, two functions: its dynamic initializer 0x1429eb600 and its atexit
// destructor 0x142b7a810.
SettingT<GameSettingCollection> iFriendHitCombatAllowed("iFriendHitCombatAllowed", 3);
}   // namespace f4m_1429eb600

// @f4 0x1429eb650
// `dynamic initializer for 'iFriendHitNonCombatAllowed''   aiformulas.cpp:296
namespace f4m_1429eb660 {
// src: PC_PDB_2019 0x1429eb660: iFriendHitNonCombatAllowed. One definition, two functions: its dynamic initializer 0x1429eb660 and its atexit
// destructor 0x142b7a850.
SettingT<GameSettingCollection> iFriendHitNonCombatAllowed("iFriendHitNonCombatAllowed", 0);
}   // namespace f4m_1429eb660

// @f4 0x1429eb6b0
// `dynamic initializer for 'iGuardWarnings''   aiformulas.cpp:546
namespace f4m_1429eb6c0 {
// src: PC_PDB_2019 0x1429eb6c0: iGuardWarnings. One definition, two functions: its dynamic initializer 0x1429eb6c0 and its atexit
// destructor 0x142b7a890.
SettingT<GameSettingCollection> iGuardWarnings("iGuardWarnings", 2);
}   // namespace f4m_1429eb6c0

// @f4 0x1429eb710
// `dynamic initializer for 'iKarmaMax''   aiformulas.cpp:657
namespace f4m_1429eb720 {
// src: PC_PDB_2019 0x1429eb720: iKarmaMax. One definition, two functions: its dynamic initializer 0x1429eb720 and its atexit
// destructor 0x142b7a8d0.
SettingT<GameSettingCollection> iKarmaMax("iKarmaMax", 1000);
}   // namespace f4m_1429eb720

// @f4 0x1429eb770
// `dynamic initializer for 'iKarmaMin''   aiformulas.cpp:656
namespace f4m_1429eb780 {
// src: PC_PDB_2019 0x1429eb780: iKarmaMin. One definition, two functions: its dynamic initializer 0x1429eb780 and its atexit
// destructor 0x142b7a910.
SettingT<GameSettingCollection> iKarmaMin("iKarmaMin", -1000);
}   // namespace f4m_1429eb780

// @f4 0x1429eb7d0
// `dynamic initializer for 'iLightLevelExteriorMod''   aiformulas.cpp:80
namespace f4m_1429eb7e0 {
// src: PC_PDB_2019 0x1429eb7e0: iLightLevelExteriorMod. One definition, two functions: its dynamic initializer 0x1429eb7e0 and its atexit
// destructor 0x142b7a950.
SettingT<GameSettingCollection> iLightLevelExteriorMod("iLightLevelExteriorMod", 0);
}   // namespace f4m_1429eb7e0

// @f4 0x1429eb830
// `dynamic initializer for 'iLightLevelInteriorMod''   aiformulas.cpp:79
namespace f4m_1429eb840 {
// src: PC_PDB_2019 0x1429eb840: iLightLevelInteriorMod. One definition, two functions: its dynamic initializer 0x1429eb840 and its atexit
// destructor 0x142b7a990.
SettingT<GameSettingCollection> iLightLevelInteriorMod("iLightLevelInteriorMod", 50);
}   // namespace f4m_1429eb840

// @f4 0x1429eb890
// `dynamic initializer for 'iLightLevelMax''   aiformulas.cpp:81
namespace f4m_1429eb8a0 {
// src: PC_PDB_2019 0x1429eb8a0: iLightLevelMax. One definition, two functions: its dynamic initializer 0x1429eb8a0 and its atexit
// destructor 0x142b7a9d0.
SettingT<GameSettingCollection> iLightLevelMax("iLightLevelMax", 300);
}   // namespace f4m_1429eb8a0

// @f4 0x1429eb8f0
// `dynamic initializer for 'iMoodFaceValue''   aiformulas.cpp:704
namespace f4m_1429eb900 {
// src: PC_PDB_2019 0x1429eb900: iMoodFaceValue. One definition, two functions: its dynamic initializer 0x1429eb900 and its atexit
// destructor 0x142b7aa10.
SettingT<GameSettingCollection> iMoodFaceValue("iMoodFaceValue", 50);
}   // namespace f4m_1429eb900

// @f4 0x1429eb950
// `dynamic initializer for 'iNumberActorsAllowedToFollowPlayer''   aiformulas.cpp:386
namespace f4m_1429eb960 {
// src: PC_PDB_2019 0x1429eb960: iNumberActorsAllowedToFollowPlayer. One definition, two functions: its dynamic initializer 0x1429eb960 and its atexit
// destructor 0x142b7aa50.
SettingT<GameSettingCollection> iNumberActorsAllowedToFollowPlayer("iNumberActorsAllowedToFollowPlayer", 6);
}   // namespace f4m_1429eb960

// @f4 0x1429eb9b0
// `dynamic initializer for 'iNumberActorsInCombatPlayer''   aiformulas.cpp:385
namespace f4m_1429eb9c0 {
// src: PC_PDB_2019 0x1429eb9c0: iNumberActorsInCombatPlayer. One definition, two functions: its dynamic initializer 0x1429eb9c0 and its atexit
// destructor 0x142b7aa90.
SettingT<GameSettingCollection> iNumberActorsInCombatPlayer("iNumberActorsInCombatPlayer", 20);
}   // namespace f4m_1429eb9c0

// @f4 0x1429eba10
// `dynamic initializer for 'iNumberGuardsCrimeResponse''   aiformulas.cpp:384
namespace f4m_1429eba20 {
// src: PC_PDB_2019 0x1429eba20: iNumberGuardsCrimeResponse. One definition, two functions: its dynamic initializer 0x1429eba20 and its atexit
// destructor 0x142b7aad0.
SettingT<GameSettingCollection> iNumberGuardsCrimeResponse("iNumberGuardsCrimeResponse", 4);
}   // namespace f4m_1429eba20

// @f4 0x1429eba70
// `dynamic initializer for 'iPickPocketWarnings''   aiformulas.cpp:545
namespace f4m_1429eba80 {
// src: PC_PDB_2019 0x1429eba80: iPickPocketWarnings. One definition, two functions: its dynamic initializer 0x1429eba80 and its atexit
// destructor 0x142b7ab10.
SettingT<GameSettingCollection> iPickPocketWarnings("iPickPocketWarnings", 2);
}   // namespace f4m_1429eba80

// @f4 0x1429ebad0
// `dynamic initializer for 'iRelationshipAcquaintanceValue''   aiformulas.cpp:202
namespace f4m_1429ebae0 {
// src: PC_PDB_2019 0x1429ebae0: iRelationshipAcquaintanceValue. One definition, two functions: its dynamic initializer 0x1429ebae0 and its atexit
// destructor 0x142b7ab50.
SettingT<GameSettingCollection> iRelationshipAcquaintanceValue("iRelationshipAcquaintanceValue", 0);
}   // namespace f4m_1429ebae0

// @f4 0x1429ebb30
// `dynamic initializer for 'iRelationshipAllyValue''   aiformulas.cpp:199
namespace f4m_1429ebb40 {
// src: PC_PDB_2019 0x1429ebb40: iRelationshipAllyValue. One definition, two functions: its dynamic initializer 0x1429ebb40 and its atexit
// destructor 0x142b7ab90.
SettingT<GameSettingCollection> iRelationshipAllyValue("iRelationshipAllyValue", 300);
}   // namespace f4m_1429ebb40

// @f4 0x1429ebb90
// `dynamic initializer for 'iRelationshipArchnemesisValue''   aiformulas.cpp:206
namespace f4m_1429ebba0 {
// src: PC_PDB_2019 0x1429ebba0: iRelationshipArchnemesisValue. One definition, two functions: its dynamic initializer 0x1429ebba0 and its atexit
// destructor 0x142b7abd0.
SettingT<GameSettingCollection> iRelationshipArchnemesisValue("iRelationshipArchnemesisValue", -400);
}   // namespace f4m_1429ebba0

// @f4 0x1429ebbf0
// `dynamic initializer for 'iRelationshipConfidantValue''   aiformulas.cpp:200
namespace f4m_1429ebc00 {
// src: PC_PDB_2019 0x1429ebc00: iRelationshipConfidantValue. One definition, two functions: its dynamic initializer 0x1429ebc00 and its atexit
// destructor 0x142b7ac10.
SettingT<GameSettingCollection> iRelationshipConfidantValue("iRelationshipConfidantValue", 200);
}   // namespace f4m_1429ebc00

// @f4 0x1429ebc50
// `dynamic initializer for 'iRelationshipEnemyValue''   aiformulas.cpp:205
namespace f4m_1429ebc60 {
// src: PC_PDB_2019 0x1429ebc60: iRelationshipEnemyValue. One definition, two functions: its dynamic initializer 0x1429ebc60 and its atexit
// destructor 0x142b7ac50.
SettingT<GameSettingCollection> iRelationshipEnemyValue("iRelationshipEnemyValue", -300);
}   // namespace f4m_1429ebc60

// @f4 0x1429ebcb0
// `dynamic initializer for 'iRelationshipFoeValue''   aiformulas.cpp:204
namespace f4m_1429ebcc0 {
// src: PC_PDB_2019 0x1429ebcc0: iRelationshipFoeValue. One definition, two functions: its dynamic initializer 0x1429ebcc0 and its atexit
// destructor 0x142b7ac90.
SettingT<GameSettingCollection> iRelationshipFoeValue("iRelationshipFoeValue", -200);
}   // namespace f4m_1429ebcc0

// @f4 0x1429ebd10
// `dynamic initializer for 'iRelationshipFriendValue''   aiformulas.cpp:201
namespace f4m_1429ebd20 {
// src: PC_PDB_2019 0x1429ebd20: iRelationshipFriendValue. One definition, two functions: its dynamic initializer 0x1429ebd20 and its atexit
// destructor 0x142b7acd0.
SettingT<GameSettingCollection> iRelationshipFriendValue("iRelationshipFriendValue", 100);
}   // namespace f4m_1429ebd20

// @f4 0x1429ebd70
// `dynamic initializer for 'iRelationshipLoverValue''   aiformulas.cpp:198
namespace f4m_1429ebd80 {
// src: PC_PDB_2019 0x1429ebd80: iRelationshipLoverValue. One definition, two functions: its dynamic initializer 0x1429ebd80 and its atexit
// destructor 0x142b7ad10.
SettingT<GameSettingCollection> iRelationshipLoverValue("iRelationshipLoverValue", 400);
}   // namespace f4m_1429ebd80

// @f4 0x1429ebdd0
// `dynamic initializer for 'iRelationshipRivalValue''   aiformulas.cpp:203
namespace f4m_1429ebde0 {
// src: PC_PDB_2019 0x1429ebde0: iRelationshipRivalValue. One definition, two functions: its dynamic initializer 0x1429ebde0 and its atexit
// destructor 0x142b7ad50.
SettingT<GameSettingCollection> iRelationshipRivalValue("iRelationshipRivalValue", -100);
}   // namespace f4m_1429ebde0

// @f4 0x1429ebe30
// `dynamic initializer for 'iSecondsToSleepPerUpdate''   aiformulas.cpp:693
namespace f4m_1429ebe40 {
// src: PC_PDB_2019 0x1429ebe40: iSecondsToSleepPerUpdate. One definition, two functions: its dynamic initializer 0x1429ebe40 and its atexit
// destructor 0x142b7ad90.
SettingT<GameSettingCollection> iSecondsToSleepPerUpdate("iSecondsToSleepPerUpdate", 900);
}   // namespace f4m_1429ebe40

// @f4 0x1429ebe90
// `dynamic initializer for 'iSkillPointsTagSkillMult''   aiformulas.cpp:649
namespace f4m_1429ebea0 {
// src: PC_PDB_2019 0x1429ebea0: iSkillPointsTagSkillMult. One definition, two functions: its dynamic initializer 0x1429ebea0 and its atexit
// destructor 0x142b7add0.
SettingT<GameSettingCollection> iSkillPointsTagSkillMult("iSkillPointsTagSkillMult", 1);
}   // namespace f4m_1429ebea0

// @f4 0x1429ebef0
// `dynamic initializer for 'iSneakSkillUseDistance''   aiformulas.cpp:185
namespace f4m_1429ebf00 {
// src: PC_PDB_2019 0x1429ebf00: iSneakSkillUseDistance. One definition, two functions: its dynamic initializer 0x1429ebf00 and its atexit
// destructor 0x142b7ae10.
SettingT<GameSettingCollection> iSneakSkillUseDistance("iSneakSkillUseDistance", 1000);
}   // namespace f4m_1429ebf00

// @f4 0x1429ebf50
// `dynamic initializer for 'iSoundLevelLoud''   aiformulas.cpp:115
namespace f4m_1429ebf60 {
// src: PC_PDB_2019 0x1429ebf60: iSoundLevelLoud. One definition, two functions: its dynamic initializer 0x1429ebf60 and its atexit
// destructor 0x142b7ae50.
SettingT<GameSettingCollection> iSoundLevelLoud("iSoundLevelLoud", 100);
}   // namespace f4m_1429ebf60

// @f4 0x1429ebfb0
// `dynamic initializer for 'iSoundLevelNormal''   aiformulas.cpp:114
namespace f4m_1429ebfc0 {
// src: PC_PDB_2019 0x1429ebfc0: iSoundLevelNormal. One definition, two functions: its dynamic initializer 0x1429ebfc0 and its atexit
// destructor 0x142b7ae90.
SettingT<GameSettingCollection> iSoundLevelNormal("iSoundLevelNormal", 50);
}   // namespace f4m_1429ebfc0

// @f4 0x1429ec010
// `dynamic initializer for 'iSoundLevelQuiet''   aiformulas.cpp:113
namespace f4m_1429ec020 {
// src: PC_PDB_2019 0x1429ec020: iSoundLevelQuiet. One definition, two functions: its dynamic initializer 0x1429ec020 and its atexit
// destructor 0x142b7aed0.
SettingT<GameSettingCollection> iSoundLevelQuiet("iSoundLevelQuiet", 25);
}   // namespace f4m_1429ec020

// @f4 0x1429ec070
// `dynamic initializer for 'iSoundLevelSilent''   aiformulas.cpp:112
namespace f4m_1429ec080 {
// src: PC_PDB_2019 0x1429ec080: iSoundLevelSilent. One definition, two functions: its dynamic initializer 0x1429ec080 and its atexit
// destructor 0x142b7af10.
SettingT<GameSettingCollection> iSoundLevelSilent("iSoundLevelSilent", 10);
}   // namespace f4m_1429ec080

// @f4 0x1429ec0d0
// `dynamic initializer for 'iSoundLevelVeryLoud''   aiformulas.cpp:116
namespace f4m_1429ec0e0 {
// src: PC_PDB_2019 0x1429ec0e0: iSoundLevelVeryLoud. One definition, two functions: its dynamic initializer 0x1429ec0e0 and its atexit
// destructor 0x142b7af50.
SettingT<GameSettingCollection> iSoundLevelVeryLoud("iSoundLevelVeryLoud", 200);
}   // namespace f4m_1429ec0e0

// @f4 0x1429ec130
// `dynamic initializer for 'iStealWarnings''   aiformulas.cpp:544
namespace f4m_1429ec140 {
// src: PC_PDB_2019 0x1429ec140: iStealWarnings. One definition, two functions: its dynamic initializer 0x1429ec140 and its atexit
// destructor 0x142b7af90.
SettingT<GameSettingCollection> iStealWarnings("iStealWarnings", 2);
}   // namespace f4m_1429ec140

// @f4 0x1429ec190
// `dynamic initializer for 'iTrespassWarnings''   aiformulas.cpp:547
namespace f4m_1429ec1a0 {
// src: PC_PDB_2019 0x1429ec1a0: iTrespassWarnings. One definition, two functions: its dynamic initializer 0x1429ec1a0 and its atexit
// destructor 0x142b7afd0.
SettingT<GameSettingCollection> iTrespassWarnings("iTrespassWarnings", 2);
}   // namespace f4m_1429ec1a0

// @f4 0x1429ec1f0
// `dynamic initializer for 'iVoicePointsDefault''   aiformulas.cpp:1404
namespace f4m_1429ec200 {
// src: PC_PDB_2019 0x1429ec200: iVoicePointsDefault. One definition, two functions: its dynamic initializer 0x1429ec200 and its atexit
// destructor 0x142b7b010.
SettingT<GameSettingCollection> iVoicePointsDefault("iVoicePointsDefault", 50);
}   // namespace f4m_1429ec200

// @f4 0x1429ec250
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429ec260 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_1459dbb74;
extern float DAT_1459dbb78;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_1459dbb74 = fBS2HkScaleSC_f;
	DAT_1459dbb78 = fBS2HkScaleSC_f;
}
}   // namespace f4m_1429ec260

// @f4 0x1429ec280
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429ec290 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_1459dbb64;
extern float DAT_1459dbb68;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_1459dbb64 = fHk2BSScaleSC;
	DAT_1459dbb68 = fHk2BSScaleSC;
}
}   // namespace f4m_1429ec290

// @f4 0x142b71a80
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b71a90 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142b71a90() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142b71a90

// @f4 0x142b71b40
// `dynamic atexit destructor for 'CommandModeActivatePackageDO_SC''
namespace f4m_142b71b50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CommandModeActivatePackageDO_SC_f;
void BGSDefaultObject_dtor(void *object);

void destroy_CommandModeActivatePackageDO_SC() { BGSDefaultObject_dtor(&CommandModeActivatePackageDO_SC_f); }
}   // namespace f4m_142b71b50

// @f4 0x142b71b50
// `dynamic atexit destructor for 'CommandModeTravelPackageDO_SC''
namespace f4m_142b71b60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CommandModeTravelPackageDO_SC_f;
void BGSDefaultObject_dtor(void *object);

void destroy_CommandModeTravelPackageDO_SC() { BGSDefaultObject_dtor(&CommandModeTravelPackageDO_SC_f); }
}   // namespace f4m_142b71b60

// @f4 0x142b71b60
// `dynamic atexit destructor for 'LeaveWorkstationPackageDO_SC''
namespace f4m_142b71b70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char LeaveWorkstationPackageDO_SC_f;
void BGSDefaultObject_dtor(void *object);

void destroy_LeaveWorkstationPackageDO_SC() { BGSDefaultObject_dtor(&LeaveWorkstationPackageDO_SC_f); }
}   // namespace f4m_142b71b70

// @f4 0x142b71b70
// `dynamic atexit destructor for 'LinkedRefBroadcastSpeaker_DO''
namespace f4m_142b71b80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char LinkedRefBroadcastSpeaker_DO_f;
void BGSDefaultObject_dtor(void *object);

void destroy_LinkedRefBroadcastSpeaker_DO() { BGSDefaultObject_dtor(&LinkedRefBroadcastSpeaker_DO_f); }
}   // namespace f4m_142b71b80

// @f4 0x142b71b80
// `dynamic atexit destructor for 'bHealthRegenFromRacePlayerOnly''
namespace f4m_142b71b90 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bHealthRegenFromRacePlayerOnly:General".
extern SettingT<INISettingCollection> bHealthRegenFromRacePlayerOnly_f;

// Exit-time destructor of the INI setting "bHealthRegenFromRacePlayerOnly:General".  src: STRING "bHealthRegenFromRacePlayerOnly:General" (the setting's key)
void DestroyINISetting_bHealthRegenFromRacePlayerOnly_General()
{
    bHealthRegenFromRacePlayerOnly_f.~SettingT();
}
}   // namespace f4m_142b71b90

// @f4 0x142b71bc0
// `dynamic atexit destructor for 'fAIAcquireObjectDistance''
namespace f4m_142b71bd0 {
// src: PC_PDB_2019 0x1429dc2c0: fAIAcquireObjectDistance. One definition, two functions: its dynamic initializer 0x1429dc2c0 and its atexit
// destructor 0x142b71bd0.
SettingT<GameSettingCollection> fAIAcquireObjectDistance("fAIAcquireObjectDistance", 4000.0f);
}   // namespace f4m_142b71bd0

// @f4 0x142b71c00
// `dynamic atexit destructor for 'fAIActivateHeight''
namespace f4m_142b71c10 {
// src: PC_PDB_2019 0x1429dc330: fAIActivateHeight. One definition, two functions: its dynamic initializer 0x1429dc330 and its atexit
// destructor 0x142b71c10.
SettingT<GameSettingCollection> fAIActivateHeight("fAIActivateHeight", 200.0f);
}   // namespace f4m_142b71c10

// @f4 0x142b71c40
// `dynamic atexit destructor for 'fAIActivateReach''
namespace f4m_142b71c50 {
// src: PC_PDB_2019 0x1429dc3a0: fAIActivateReach. One definition, two functions: its dynamic initializer 0x1429dc3a0 and its atexit
// destructor 0x142b71c50.
SettingT<GameSettingCollection> fAIActivateReach("fAIActivateReach", 300.0f);
}   // namespace f4m_142b71c50

// @f4 0x142b71c80
// `dynamic atexit destructor for 'fAIActorPackTargetHeadTrackMod''
namespace f4m_142b71c90 {
// src: PC_PDB_2019 0x1429dc410: fAIActorPackTargetHeadTrackMod. One definition, two functions: its dynamic initializer 0x1429dc410 and its atexit
// destructor 0x142b71c90.
SettingT<GameSettingCollection> fAIActorPackTargetHeadTrackMod("fAIActorPackTargetHeadTrackMod", 2.0f);
}   // namespace f4m_142b71c90

// @f4 0x142b71cc0
// `dynamic atexit destructor for 'fAIAimBlockedHalfCircleRadius''
namespace f4m_142b71cd0 {
// src: PC_PDB_2019 0x1429dc480: fAIAimBlockedHalfCircleRadius. One definition, two functions: its dynamic initializer 0x1429dc480 and its atexit
// destructor 0x142b71cd0.
SettingT<GameSettingCollection> fAIAimBlockedHalfCircleRadius("fAIAimBlockedHalfCircleRadius", 250.0f);
}   // namespace f4m_142b71cd0

// @f4 0x142b71d00
// `dynamic atexit destructor for 'fAIAimBlockedToleranceDegrees''
namespace f4m_142b71d10 {
// src: PC_PDB_2019 0x1429dc4f0: fAIAimBlockedToleranceDegrees. One definition, two functions: its dynamic initializer 0x1429dc4f0 and its atexit
// destructor 0x142b71d10.
SettingT<GameSettingCollection> fAIAimBlockedToleranceDegrees("fAIAimBlockedToleranceDegrees", 10.0f);
}   // namespace f4m_142b71d10

// @f4 0x142b71d40
// `dynamic atexit destructor for 'fAIAwareofPlayerTimer''
namespace f4m_142b71d50 {
// src: PC_PDB_2019 0x1429dc560: fAIAwareofPlayerTimer. One definition, two functions: its dynamic initializer 0x1429dc560 and its atexit
// destructor 0x142b71d50.
SettingT<GameSettingCollection> fAIAwareofPlayerTimer("fAIAwareofPlayerTimer", 5.0f);
}   // namespace f4m_142b71d50

// @f4 0x142b71d80
// `dynamic atexit destructor for 'fAIBestHeadTrackDistance''
namespace f4m_142b71d90 {
// src: PC_PDB_2019 0x1429dc5d0: fAIBestHeadTrackDistance. One definition, two functions: its dynamic initializer 0x1429dc5d0 and its atexit
// destructor 0x142b71d90.
SettingT<GameSettingCollection> fAIBestHeadTrackDistance("fAIBestHeadTrackDistance", 500.0f);
}   // namespace f4m_142b71d90

// @f4 0x142b71dc0
// `dynamic atexit destructor for 'fAIButtonDelayOnInterrupt''
namespace f4m_142b71dd0 {
// src: PC_PDB_2019 0x1429dc640: fAIButtonDelayOnInterrupt. One definition, two functions: its dynamic initializer 0x1429dc640 and its atexit
// destructor 0x142b71dd0.
SettingT<GameSettingCollection> fAIButtonDelayOnInterrupt("fAIButtonDelayOnInterrupt", 0.08f);
}   // namespace f4m_142b71dd0

// @f4 0x142b71e00
// `dynamic atexit destructor for 'fAICallCommandDistance''
namespace f4m_142b71e10 {
// src: PC_PDB_2019 0x1429dc6b0: fAICallCommandDistance. One definition, two functions: its dynamic initializer 0x1429dc6b0 and its atexit
// destructor 0x142b71e10.
SettingT<GameSettingCollection> fAICallCommandDistance("fAICallCommandDistance", 1500.0f);
}   // namespace f4m_142b71e10

// @f4 0x142b71e40
// `dynamic atexit destructor for 'fAICanInterruptGreetingTimer''
namespace f4m_142b71e50 {
// src: PC_PDB_2019 0x1429dc720: fAICanInterruptGreetingTimer. One definition, two functions: its dynamic initializer 0x1429dc720 and its atexit
// destructor 0x142b71e50.
SettingT<GameSettingCollection> fAICanInterruptGreetingTimer("fAICanInterruptGreetingTimer", 2.0f);
}   // namespace f4m_142b71e50

// @f4 0x142b71e80
// `dynamic atexit destructor for 'fAICommentTimeWindow''
namespace f4m_142b71e90 {
// src: PC_PDB_2019 0x1429dc790: fAICommentTimeWindow. One definition, two functions: its dynamic initializer 0x1429dc790 and its atexit
// destructor 0x142b71e90.
SettingT<GameSettingCollection> fAICommentTimeWindow("fAICommentTimeWindow", 1.0f);
}   // namespace f4m_142b71e90

// @f4 0x142b71ec0
// `dynamic atexit destructor for 'fAICommentWaitingForPlayerInput''
namespace f4m_142b71ed0 {
// src: PC_PDB_2019 0x1429dc800: fAICommentWaitingForPlayerInput. One definition, two functions: its dynamic initializer 0x1429dc800 and its atexit
// destructor 0x142b71ed0.
SettingT<GameSettingCollection> fAICommentWaitingForPlayerInput("fAICommentWaitingForPlayerInput", 10.0f);
}   // namespace f4m_142b71ed0

// @f4 0x142b71f00
// `dynamic atexit destructor for 'fAIConversationExploreTime''
namespace f4m_142b71f10 {
// src: PC_PDB_2019 0x1429dc870: fAIConversationExploreTime. One definition, two functions: its dynamic initializer 0x1429dc870 and its atexit
// destructor 0x142b71f10.
SettingT<GameSettingCollection> fAIConversationExploreTime("fAIConversationExploreTime", 0.25f);
}   // namespace f4m_142b71f10

// @f4 0x142b71f40
// `dynamic atexit destructor for 'fAIDefaultSpeechMult''
namespace f4m_142b71f50 {
// src: PC_PDB_2019 0x1429dc8e0: fAIDefaultSpeechMult. One definition, two functions: its dynamic initializer 0x1429dc8e0 and its atexit
// destructor 0x142b71f50.
SettingT<GameSettingCollection> fAIDefaultSpeechMult("fAIDefaultSpeechMult", 0.05f);
}   // namespace f4m_142b71f50

// @f4 0x142b71f80
// `dynamic atexit destructor for 'fAIDelayShowDialogueMenuonFocus''
namespace f4m_142b71f90 {
// src: PC_PDB_2019 0x1429dc950: fAIDelayShowDialogueMenuonFocus. One definition, two functions: its dynamic initializer 0x1429dc950 and its atexit
// destructor 0x142b71f90.
SettingT<GameSettingCollection> fAIDelayShowDialogueMenuonFocus("fAIDelayShowDialogueMenuonFocus", 1.0f);
}   // namespace f4m_142b71f90

// @f4 0x142b71fc0
// `dynamic atexit destructor for 'fAIDialogueDistance''
namespace f4m_142b71fd0 {
// src: PC_PDB_2019 0x1429dc9c0: fAIDialogueDistance. One definition, two functions: its dynamic initializer 0x1429dc9c0 and its atexit
// destructor 0x142b71fd0.
SettingT<GameSettingCollection> fAIDialogueDistance("fAIDialogueDistance", 170.0f);
}   // namespace f4m_142b71fd0

// @f4 0x142b72000
// `dynamic atexit destructor for 'fAIDialogueGunDownTimer''
namespace f4m_142b72010 {
// src: PC_PDB_2019 0x1429dca30: fAIDialogueGunDownTimer. One definition, two functions: its dynamic initializer 0x1429dca30 and its atexit
// destructor 0x142b72010.
SettingT<GameSettingCollection> fAIDialogueGunDownTimer("fAIDialogueGunDownTimer", 0.5f);
}   // namespace f4m_142b72010

// @f4 0x142b72040
// `dynamic atexit destructor for 'fAIDistanceRadiusForceToMinLocation''
namespace f4m_142b72050 {
// src: PC_PDB_2019 0x1429dcaa0: fAIDistanceRadiusForceToMinLocation. One definition, two functions: its dynamic initializer 0x1429dcaa0 and its atexit
// destructor 0x142b72050.
SettingT<GameSettingCollection> fAIDistanceRadiusForceToMinLocation("fAIDistanceRadiusForceToMinLocation", 25.0f);
}   // namespace f4m_142b72050

// @f4 0x142b72080
// `dynamic atexit destructor for 'fAIDistanceRadiusMinLocation''
namespace f4m_142b72090 {
// src: PC_PDB_2019 0x1429dcb10: fAIDistanceRadiusMinLocation. One definition, two functions: its dynamic initializer 0x1429dcb10 and its atexit
// destructor 0x142b72090.
SettingT<GameSettingCollection> fAIDistanceRadiusMinLocation("fAIDistanceRadiusMinLocation", 100.0f);
}   // namespace f4m_142b72090

// @f4 0x142b720c0
// `dynamic atexit destructor for 'fAIDistanceTeammateDrawWeapon''
namespace f4m_142b720d0 {
// src: PC_PDB_2019 0x1429dcb80: fAIDistanceTeammateDrawWeapon. One definition, two functions: its dynamic initializer 0x1429dcb80 and its atexit
// destructor 0x142b720d0.
SettingT<GameSettingCollection> fAIDistanceTeammateDrawWeapon("fAIDistanceTeammateDrawWeapon", 2000.0f);
}   // namespace f4m_142b720d0

// @f4 0x142b72100
// `dynamic atexit destructor for 'fAIEnergyLevelBase''
namespace f4m_142b72110 {
// src: PC_PDB_2019 0x1429dcbf0: fAIEnergyLevelBase. One definition, two functions: its dynamic initializer 0x1429dcbf0 and its atexit
// destructor 0x142b72110.
SettingT<GameSettingCollection> fAIEnergyLevelBase("fAIEnergyLevelBase", 0.0f);
}   // namespace f4m_142b72110

// @f4 0x142b72140
// `dynamic atexit destructor for 'fAIEnergyLevelMult''
namespace f4m_142b72150 {
// src: PC_PDB_2019 0x1429dcc60: fAIEnergyLevelMult. One definition, two functions: its dynamic initializer 0x1429dcc60 and its atexit
// destructor 0x142b72150.
SettingT<GameSettingCollection> fAIEnergyLevelMult("fAIEngergyLevelMult", 1.0f);
}   // namespace f4m_142b72150

// @f4 0x142b72180
// `dynamic atexit destructor for 'fAIEscortFastTravelMaxDistFromPath''
namespace f4m_142b72190 {
// src: PC_PDB_2019 0x1429dccd0: fAIEscortFastTravelMaxDistFromPath. One definition, two functions: its dynamic initializer 0x1429dccd0 and its atexit
// destructor 0x142b72190.
SettingT<GameSettingCollection> fAIEscortFastTravelMaxDistFromPath("fAIEscortFastTravelMaxDistFromPath", 5000.0f);
}   // namespace f4m_142b72190

// @f4 0x142b721c0
// `dynamic atexit destructor for 'fAIEscortHysteresisWidth''
namespace f4m_142b721d0 {
// src: PC_PDB_2019 0x1429dcd40: fAIEscortHysteresisWidth. One definition, two functions: its dynamic initializer 0x1429dcd40 and its atexit
// destructor 0x142b721d0.
SettingT<GameSettingCollection> fAIEscortHysteresisWidth("fAIEscortHysteresisWidth", 50.0f);
}   // namespace f4m_142b721d0

// @f4 0x142b72200
// `dynamic atexit destructor for 'fAIEscortStartStopDelayTime''
namespace f4m_142b72210 {
// src: PC_PDB_2019 0x1429dcdb0: fAIEscortStartStopDelayTime. One definition, two functions: its dynamic initializer 0x1429dcdb0 and its atexit
// destructor 0x142b72210.
SettingT<GameSettingCollection> fAIEscortStartStopDelayTime("fAIEscortStartStopDelayTime", 1.0f);
}   // namespace f4m_142b72210

// @f4 0x142b72240
// `dynamic atexit destructor for 'fAIEscortWaitDistanceExterior''
namespace f4m_142b72250 {
// src: PC_PDB_2019 0x1429dce20: fAIEscortWaitDistanceExterior. One definition, two functions: its dynamic initializer 0x1429dce20 and its atexit
// destructor 0x142b72250.
SettingT<GameSettingCollection> fAIEscortWaitDistanceExterior("fAIEscortWaitDistanceExterior", 2.0f);
}   // namespace f4m_142b72250

// @f4 0x142b72280
// `dynamic atexit destructor for 'fAIEscortWaitDistanceInterior''
namespace f4m_142b72290 {
// src: PC_PDB_2019 0x1429dce90: fAIEscortWaitDistanceInterior. One definition, two functions: its dynamic initializer 0x1429dce90 and its atexit
// destructor 0x142b72290.
SettingT<GameSettingCollection> fAIEscortWaitDistanceInterior("fAIEscortWaitDistanceInterior", 512.0f);
}   // namespace f4m_142b72290

// @f4 0x142b722c0
// `dynamic atexit destructor for 'fAIExclusiveGreetingTimer''
namespace f4m_142b722d0 {
// src: PC_PDB_2019 0x1429dcf00: fAIExclusiveGreetingTimer. One definition, two functions: its dynamic initializer 0x1429dcf00 and its atexit
// destructor 0x142b722d0.
SettingT<GameSettingCollection> fAIExclusiveGreetingTimer("fAIExclusiveGreetingTimer", 2.0f);
}   // namespace f4m_142b722d0

// @f4 0x142b72300
// `dynamic atexit destructor for 'fAIExteriorSpectatorDetection''
namespace f4m_142b72310 {
// src: PC_PDB_2019 0x1429dcf70: fAIExteriorSpectatorDetection. One definition, two functions: its dynamic initializer 0x1429dcf70 and its atexit
// destructor 0x142b72310.
SettingT<GameSettingCollection> fAIExteriorSpectatorDetection("fAIExteriorSpectatorDetection", 1000.0f);
}   // namespace f4m_142b72310

// @f4 0x142b72340
// `dynamic atexit destructor for 'fAIExteriorSpectatorDistance''
namespace f4m_142b72350 {
// src: PC_PDB_2019 0x1429dcfe0: fAIExteriorSpectatorDistance. One definition, two functions: its dynamic initializer 0x1429dcfe0 and its atexit
// destructor 0x142b72350.
SettingT<GameSettingCollection> fAIExteriorSpectatorDistance("fAIExteriorSpectatorDistance", 450.0f);
}   // namespace f4m_142b72350

// @f4 0x142b72380
// `dynamic atexit destructor for 'fAIFindBedChairsDistance''
namespace f4m_142b72390 {
// src: PC_PDB_2019 0x1429dd050: fAIFindBedChairsDistance. One definition, two functions: its dynamic initializer 0x1429dd050 and its atexit
// destructor 0x142b72390.
SettingT<GameSettingCollection> fAIFindBedChairsDistance("fAIFindBedChairsDistance", 8000.0f);
}   // namespace f4m_142b72390

// @f4 0x142b723c0
// `dynamic atexit destructor for 'fAIForceGreetingTimer''
namespace f4m_142b723d0 {
// src: PC_PDB_2019 0x1429dd0c0: fAIForceGreetingTimer. One definition, two functions: its dynamic initializer 0x1429dd0c0 and its atexit
// destructor 0x142b723d0.
SettingT<GameSettingCollection> fAIForceGreetingTimer("fAIForceGreetingTimer", 3.0f);
}   // namespace f4m_142b723d0

// @f4 0x142b72400
// `dynamic atexit destructor for 'fAIFurnitureDestinationRadius''
namespace f4m_142b72410 {
// src: PC_PDB_2019 0x1429dd130: fAIFurnitureDestinationRadius. One definition, two functions: its dynamic initializer 0x1429dd130 and its atexit
// destructor 0x142b72410.
SettingT<GameSettingCollection> fAIFurnitureDestinationRadius("fAIFurnitureDestinationRadius", 25.0f);
}   // namespace f4m_142b72410

// @f4 0x142b72440
// `dynamic atexit destructor for 'fAIGreetingTimer''
namespace f4m_142b72450 {
// src: PC_PDB_2019 0x1429dd1a0: fAIGreetingTimer. One definition, two functions: its dynamic initializer 0x1429dd1a0 and its atexit
// destructor 0x142b72450.
SettingT<GameSettingCollection> fAIGreetingTimer("fAIGreetingTimer", 20.0f);
}   // namespace f4m_142b72450

// @f4 0x142b72480
// `dynamic atexit destructor for 'fAIHeadTrackDialogueOffsetRandomValue''
namespace f4m_142b72490 {
// src: PC_PDB_2019 0x1429dd210: fAIHeadTrackDialogueOffsetRandomValue. One definition, two functions: its dynamic initializer 0x1429dd210 and its atexit
// destructor 0x142b72490.
SettingT<GameSettingCollection> fAIHeadTrackDialogueOffsetRandomValue("fAIHeadTrackDialogueOffsetRandomValue", 30.0f);
}   // namespace f4m_142b72490

// @f4 0x142b724c0
// `dynamic atexit destructor for 'fAIHeadTrackDialoguePickNewOffsetTimer''
namespace f4m_142b724d0 {
// src: PC_PDB_2019 0x1429dd280: fAIHeadTrackDialoguePickNewOffsetTimer. One definition, two functions: its dynamic initializer 0x1429dd280 and its atexit
// destructor 0x142b724d0.
SettingT<GameSettingCollection> fAIHeadTrackDialoguePickNewOffsetTimer("fAIHeadTrackDialoguePickNewOffsetTimer", 5.0f);
}   // namespace f4m_142b724d0

// @f4 0x142b72500
// `dynamic atexit destructor for 'fAIHeadTrackDialogueResetPositionTimer''
namespace f4m_142b72510 {
// src: PC_PDB_2019 0x1429dd2f0: fAIHeadTrackDialogueResetPositionTimer. One definition, two functions: its dynamic initializer 0x1429dd2f0 and its atexit
// destructor 0x142b72510.
SettingT<GameSettingCollection> fAIHeadTrackDialogueResetPositionTimer("fAIHeadTrackDialogueResetPositionTimer", 10.0f);
}   // namespace f4m_142b72510

// @f4 0x142b72540
// `dynamic atexit destructor for 'fAIHeadTrackDialogueStayInOffsetMax''
namespace f4m_142b72550 {
// src: PC_PDB_2019 0x1429dd360: fAIHeadTrackDialogueStayInOffsetMax. One definition, two functions: its dynamic initializer 0x1429dd360 and its atexit
// destructor 0x142b72550.
SettingT<GameSettingCollection> fAIHeadTrackDialogueStayInOffsetMax("fAIHeadTrackDialogueStayInOffsetMax", 4.0f);
}   // namespace f4m_142b72550

// @f4 0x142b72580
// `dynamic atexit destructor for 'fAIHeadTrackDialogueStayInOffsetMin''
namespace f4m_142b72590 {
// src: PC_PDB_2019 0x1429dd3d0: fAIHeadTrackDialogueStayInOffsetMin. One definition, two functions: its dynamic initializer 0x1429dd3d0 and its atexit
// destructor 0x142b72590.
SettingT<GameSettingCollection> fAIHeadTrackDialogueStayInOffsetMin("fAIHeadTrackDialogueStayInOffsetMin", 1.0f);
}   // namespace f4m_142b72590

// @f4 0x142b725c0
// `dynamic atexit destructor for 'fAIHeadTrackOffsetRandomValueMax''
namespace f4m_142b725d0 {
// src: PC_PDB_2019 0x1429dd440: fAIHeadTrackOffsetRandomValueMax. One definition, two functions: its dynamic initializer 0x1429dd440 and its atexit
// destructor 0x142b725d0.
SettingT<GameSettingCollection> fAIHeadTrackOffsetRandomValueMax("fAIHeadTrackOffsetRandomValueMax", 60.0f);
}   // namespace f4m_142b725d0

// @f4 0x142b72600
// `dynamic atexit destructor for 'fAIHeadTrackOffsetRandomValueMin''
namespace f4m_142b72610 {
// src: PC_PDB_2019 0x1429dd4b0: fAIHeadTrackOffsetRandomValueMin. One definition, two functions: its dynamic initializer 0x1429dd4b0 and its atexit
// destructor 0x142b72610.
SettingT<GameSettingCollection> fAIHeadTrackOffsetRandomValueMin("fAIHeadTrackOffsetRandomValueMin", 30.0f);
}   // namespace f4m_142b72610

// @f4 0x142b72640
// `dynamic atexit destructor for 'fAIHeadTrackPickNewOffsetTimer''
namespace f4m_142b72650 {
// src: PC_PDB_2019 0x1429dd520: fAIHeadTrackPickNewOffsetTimer. One definition, two functions: its dynamic initializer 0x1429dd520 and its atexit
// destructor 0x142b72650.
SettingT<GameSettingCollection> fAIHeadTrackPickNewOffsetTimer("fAIHeadTrackPickNewOffsetTimer", 2.0f);
}   // namespace f4m_142b72650

// @f4 0x142b72680
// `dynamic atexit destructor for 'fAIHeadTrackResetPositionTimer''
namespace f4m_142b72690 {
// src: PC_PDB_2019 0x1429dd590: fAIHeadTrackResetPositionTimer. One definition, two functions: its dynamic initializer 0x1429dd590 and its atexit
// destructor 0x142b72690.
SettingT<GameSettingCollection> fAIHeadTrackResetPositionTimer("fAIHeadTrackResetPositionTimer", 10.0f);
}   // namespace f4m_142b72690

// @f4 0x142b726c0
// `dynamic atexit destructor for 'fAIHeadTrackStayInOffsetMax''
namespace f4m_142b726d0 {
// src: PC_PDB_2019 0x1429dd600: fAIHeadTrackStayInOffsetMax. One definition, two functions: its dynamic initializer 0x1429dd600 and its atexit
// destructor 0x142b726d0.
SettingT<GameSettingCollection> fAIHeadTrackStayInOffsetMax("fAIHeadTrackStayInOffsetMax", 6.0f);
}   // namespace f4m_142b726d0

// @f4 0x142b72700
// `dynamic atexit destructor for 'fAIHeadTrackStayInOffsetMin''
namespace f4m_142b72710 {
// src: PC_PDB_2019 0x1429dd670: fAIHeadTrackStayInOffsetMin. One definition, two functions: its dynamic initializer 0x1429dd670 and its atexit
// destructor 0x142b72710.
SettingT<GameSettingCollection> fAIHeadTrackStayInOffsetMin("fAIHeadTrackStayInOffsetMin", 3.0f);
}   // namespace f4m_142b72710

// @f4 0x142b72740
// `dynamic atexit destructor for 'fAIHelloTimer''
namespace f4m_142b72750 {
// src: PC_PDB_2019 0x1429dd6e0: fAIHelloTimer. One definition, two functions: its dynamic initializer 0x1429dd6e0 and its atexit
// destructor 0x142b72750.
SettingT<GameSettingCollection> fAIHelloTimer("fAIHelloTimer", 5.0f);
}   // namespace f4m_142b72750

// @f4 0x142b72780
// `dynamic atexit destructor for 'fAIHoldDefaultHeadTrackTimer''
namespace f4m_142b72790 {
// src: PC_PDB_2019 0x1429dd750: fAIHoldDefaultHeadTrackTimer. One definition, two functions: its dynamic initializer 0x1429dd750 and its atexit
// destructor 0x142b72790.
SettingT<GameSettingCollection> fAIHoldDefaultHeadTrackTimer("fAIHoldDefaultHeadTrackTimer", 5.0f);
}   // namespace f4m_142b72790

// @f4 0x142b727c0
// `dynamic atexit destructor for 'fAIHorseSearchDistance''
namespace f4m_142b727d0 {
// src: PC_PDB_2019 0x1429dd7c0: fAIHorseSearchDistance. One definition, two functions: its dynamic initializer 0x1429dd7c0 and its atexit
// destructor 0x142b727d0.
SettingT<GameSettingCollection> fAIHorseSearchDistance("fAIHorseSearchDistance", 3000.0f);
}   // namespace f4m_142b727d0

// @f4 0x142b72800
// `dynamic atexit destructor for 'fAIIdleAnimationDistance''
namespace f4m_142b72810 {
// src: PC_PDB_2019 0x1429dd830: fAIIdleAnimationDistance. One definition, two functions: its dynamic initializer 0x1429dd830 and its atexit
// destructor 0x142b72810.
SettingT<GameSettingCollection> fAIIdleAnimationDistance("fAIIdleAnimationDistance", 2000.0f);
}   // namespace f4m_142b72810

// @f4 0x142b72840
// `dynamic atexit destructor for 'fAIIdleAnimationLargeCreatureDistanceMult''
namespace f4m_142b72850 {
// src: PC_PDB_2019 0x1429dd8a0: fAIIdleAnimationLargeCreatureDistanceMult. One definition, two functions: its dynamic initializer 0x1429dd8a0 and its atexit
// destructor 0x142b72850.
SettingT<GameSettingCollection> fAIIdleAnimationLargeCreatureDistanceMult("fAIIdleAnimationLargeCreatureDistanceMult", 3.0f);
}   // namespace f4m_142b72850

// @f4 0x142b72880
// `dynamic atexit destructor for 'fAIIdleChatterDistance''
namespace f4m_142b72890 {
// src: PC_PDB_2019 0x1429dd910: fAIIdleChatterDistance. One definition, two functions: its dynamic initializer 0x1429dd910 and its atexit
// destructor 0x142b72890.
SettingT<GameSettingCollection> fAIIdleChatterDistance("fAIIdleChatterDistance", 1000.0f);
}   // namespace f4m_142b72890

// @f4 0x142b728c0
// `dynamic atexit destructor for 'fAIIdleWaitTime''
namespace f4m_142b728d0 {
// src: PC_PDB_2019 0x1429dd980: fAIIdleWaitTime. One definition, two functions: its dynamic initializer 0x1429dd980 and its atexit
// destructor 0x142b728d0.
SettingT<GameSettingCollection> fAIIdleWaitTime("fAIIdleWaitTime", 1.0f);
}   // namespace f4m_142b728d0

// @f4 0x142b72900
// `dynamic atexit destructor for 'fAIIdleWaitTimeComplexScene''
namespace f4m_142b72910 {
// src: PC_PDB_2019 0x1429dd9f0: fAIIdleWaitTimeComplexScene. One definition, two functions: its dynamic initializer 0x1429dd9f0 and its atexit
// destructor 0x142b72910.
SettingT<GameSettingCollection> fAIIdleWaitTimeComplexScene("fAIIdleWaitTimeComplexScene", 3.0f);
}   // namespace f4m_142b72910

// @f4 0x142b72940
// `dynamic atexit destructor for 'fAIInDialogueCameraPlayerDistanceEntry''
namespace f4m_142b72950 {
// src: PC_PDB_2019 0x1429dda60: fAIInDialogueCameraPlayerDistanceEntry. One definition, two functions: its dynamic initializer 0x1429dda60 and its atexit
// destructor 0x142b72950.
SettingT<GameSettingCollection> fAIInDialogueCameraPlayerDistanceEntry("fAIInDialogueCameraPlayerDistanceEntry", 250.0f);
}   // namespace f4m_142b72950

// @f4 0x142b72980
// `dynamic atexit destructor for 'fAIInDialogueCameraPlayerDistanceExit''
namespace f4m_142b72990 {
// src: PC_PDB_2019 0x1429ddad0: fAIInDialogueCameraPlayerDistanceExit. One definition, two functions: its dynamic initializer 0x1429ddad0 and its atexit
// destructor 0x142b72990.
SettingT<GameSettingCollection> fAIInDialogueCameraPlayerDistanceExit("fAIInDialogueCameraPlayerDistanceExit", 300.0f);
}   // namespace f4m_142b72990

// @f4 0x142b729c0
// `dynamic atexit destructor for 'fAIInDialogueModeSlowDownPlayerDistance''
namespace f4m_142b729d0 {
// src: PC_PDB_2019 0x1429ddb40: fAIInDialogueModeSlowDownPlayerDistance. One definition, two functions: its dynamic initializer 0x1429ddb40 and its atexit
// destructor 0x142b729d0.
SettingT<GameSettingCollection> fAIInDialogueModeSlowDownPlayerDistance("fAIInDialogueModeSlowDownPlayerDistance", 190.0f);
}   // namespace f4m_142b729d0

// @f4 0x142b72a00
// `dynamic atexit destructor for 'fAIInDialogueModeWithPlayerDistance''
namespace f4m_142b72a10 {
// src: PC_PDB_2019 0x1429ddbb0: fAIInDialogueModeWithPlayerDistance. One definition, two functions: its dynamic initializer 0x1429ddbb0 and its atexit
// destructor 0x142b72a10.
SettingT<GameSettingCollection> fAIInDialogueModeWithPlayerDistance("fAIInDialogueModeWithPlayerDistance", 250.0f);
}   // namespace f4m_142b72a10

// @f4 0x142b72a40
// `dynamic atexit destructor for 'fAIInDialogueModewithPlayerTimer''
namespace f4m_142b72a50 {
// src: PC_PDB_2019 0x1429ddc20: fAIInDialogueModewithPlayerTimer. One definition, two functions: its dynamic initializer 0x1429ddc20 and its atexit
// destructor 0x142b72a50.
SettingT<GameSettingCollection> fAIInDialogueModewithPlayerTimer("fAIInDialogueModewithPlayerTimer", 30.0f);
}   // namespace f4m_142b72a50

// @f4 0x142b72a80
// `dynamic atexit destructor for 'fAIInspectCommandTimer''
namespace f4m_142b72a90 {
// src: PC_PDB_2019 0x1429ddc90: fAIInspectCommandTimer. One definition, two functions: its dynamic initializer 0x1429ddc90 and its atexit
// destructor 0x142b72a90.
SettingT<GameSettingCollection> fAIInspectCommandTimer("fAIInspectCommandTimer", 5.0f);
}   // namespace f4m_142b72a90

// @f4 0x142b72ac0
// `dynamic atexit destructor for 'fAIInteriorHeadTrackMult''
namespace f4m_142b72ad0 {
// src: PC_PDB_2019 0x1429ddd00: fAIInteriorHeadTrackMult. One definition, two functions: its dynamic initializer 0x1429ddd00 and its atexit
// destructor 0x142b72ad0.
SettingT<GameSettingCollection> fAIInteriorHeadTrackMult("fAIInteriorHeadTrackMult", 0.5f);
}   // namespace f4m_142b72ad0

// @f4 0x142b72b00
// `dynamic atexit destructor for 'fAIInteriorSpectatorDetection''
namespace f4m_142b72b10 {
// src: PC_PDB_2019 0x1429ddd70: fAIInteriorSpectatorDetection. One definition, two functions: its dynamic initializer 0x1429ddd70 and its atexit
// destructor 0x142b72b10.
SettingT<GameSettingCollection> fAIInteriorSpectatorDetection("fAIInteriorSpectatorDetection", 600.0f);
}   // namespace f4m_142b72b10

// @f4 0x142b72b40
// `dynamic atexit destructor for 'fAIInteriorSpectatorDistance''
namespace f4m_142b72b50 {
// src: PC_PDB_2019 0x1429ddde0: fAIInteriorSpectatorDistance. One definition, two functions: its dynamic initializer 0x1429ddde0 and its atexit
// destructor 0x142b72b50.
SettingT<GameSettingCollection> fAIInteriorSpectatorDistance("fAIInteriorSpectatorDistance", 200.0f);
}   // namespace f4m_142b72b50

// @f4 0x142b72b80
// `dynamic atexit destructor for 'fAILockDoorsSeenRecentlySeconds''
namespace f4m_142b72b90 {
// src: PC_PDB_2019 0x1429dde50: fAILockDoorsSeenRecentlySeconds. One definition, two functions: its dynamic initializer 0x1429dde50 and its atexit
// destructor 0x142b72b90.
SettingT<GameSettingCollection> fAILockDoorsSeenRecentlySeconds("fAILockDoorsSeenRecentlySeconds", 5.0f);
}   // namespace f4m_142b72b90

// @f4 0x142b72bc0
// `dynamic atexit destructor for 'fAIMarkerDestinationRadius''
namespace f4m_142b72bd0 {
// src: PC_PDB_2019 0x1429ddec0: fAIMarkerDestinationRadius. One definition, two functions: its dynamic initializer 0x1429ddec0 and its atexit
// destructor 0x142b72bd0.
SettingT<GameSettingCollection> fAIMarkerDestinationRadius("fAIMarkerDestinationRadius", 25.0f);
}   // namespace f4m_142b72bd0

// @f4 0x142b72c00
// `dynamic atexit destructor for 'fAIMaxAngleRangeMovingToStartSceneDialogue''
namespace f4m_142b72c10 {
// src: PC_PDB_2019 0x1429ddf30: fAIMaxAngleRangeMovingToStartSceneDialogue. One definition, two functions: its dynamic initializer 0x1429ddf30 and its atexit
// destructor 0x142b72c10.
SettingT<GameSettingCollection> fAIMaxAngleRangeMovingToStartSceneDialogue("fAIMaxAngleRangeMovingToStartSceneDialogue", 80.0f);
}   // namespace f4m_142b72c10

// @f4 0x142b72c40
// `dynamic atexit destructor for 'fAIMaxAngleRangeToStartSceneDialogue''
namespace f4m_142b72c50 {
// src: PC_PDB_2019 0x1429ddfa0: fAIMaxAngleRangeToStartSceneDialogue. One definition, two functions: its dynamic initializer 0x1429ddfa0 and its atexit
// destructor 0x142b72c50.
SettingT<GameSettingCollection> fAIMaxAngleRangeToStartSceneDialogue("fAIMinAngleRangeToStartSceneDialogue", 10.0f);
}   // namespace f4m_142b72c50

// @f4 0x142b72c80
// `dynamic atexit destructor for 'fAIMaxHeadTrackDistance''
namespace f4m_142b72c90 {
// src: PC_PDB_2019 0x1429de010: fAIMaxHeadTrackDistance. One definition, two functions: its dynamic initializer 0x1429de010 and its atexit
// destructor 0x142b72c90.
SettingT<GameSettingCollection> fAIMaxHeadTrackDistance("fAIMaxHeadTrackDistance", 400.0f);
}   // namespace f4m_142b72c90

// @f4 0x142b72cc0
// `dynamic atexit destructor for 'fAIMaxHeadTrackDistanceFar''
namespace f4m_142b72cd0 {
// src: PC_PDB_2019 0x1429de080: fAIMaxHeadTrackDistanceFar. One definition, two functions: its dynamic initializer 0x1429de080 and its atexit
// destructor 0x142b72cd0.
SettingT<GameSettingCollection> fAIMaxHeadTrackDistanceFar("fAIMaxHeadTrackDistanceFar", 3000.0f);
}   // namespace f4m_142b72cd0

// @f4 0x142b72d00
// `dynamic atexit destructor for 'fAIMaxHeadTrackDistanceFromPC''
namespace f4m_142b72d10 {
// src: PC_PDB_2019 0x1429de0f0: fAIMaxHeadTrackDistanceFromPC. One definition, two functions: its dynamic initializer 0x1429de0f0 and its atexit
// destructor 0x142b72d10.
SettingT<GameSettingCollection> fAIMaxHeadTrackDistanceFromPC("fAIMaxHeadTrackDistanceFromPC", 2000.0f);
}   // namespace f4m_142b72d10

// @f4 0x142b72d40
// `dynamic atexit destructor for 'fAIMaxHeadTrackDistanceWhileMoving''
namespace f4m_142b72d50 {
// src: PC_PDB_2019 0x1429de160: fAIMaxHeadTrackDistanceWhileMoving. One definition, two functions: its dynamic initializer 0x1429de160 and its atexit
// destructor 0x142b72d50.
SettingT<GameSettingCollection> fAIMaxHeadTrackDistanceWhileMoving("fAIMaxHeadTrackDistanceWhileMoving", 250.0f);
}   // namespace f4m_142b72d50

// @f4 0x142b72d80
// `dynamic atexit destructor for 'fAIMaxLargeCreatureHeadTrackDistance''
namespace f4m_142b72d90 {
// src: PC_PDB_2019 0x1429de1d0: fAIMaxLargeCreatureHeadTrackDistance. One definition, two functions: its dynamic initializer 0x1429de1d0 and its atexit
// destructor 0x142b72d90.
SettingT<GameSettingCollection> fAIMaxLargeCreatureHeadTrackDistance("fAIMaxLargeCreatureHeadTrackDistance", 12000.0f);
}   // namespace f4m_142b72d90

// @f4 0x142b72dc0
// `dynamic atexit destructor for 'fAIMaxRangeOverrideMod''
namespace f4m_142b72dd0 {
// src: PC_PDB_2019 0x1429de240: fAIMaxRangeOverrideMod. One definition, two functions: its dynamic initializer 0x1429de240 and its atexit
// destructor 0x142b72dd0.
SettingT<GameSettingCollection> fAIMaxRangeOverrideMod("fAIMaxRangeOverrideMod", 2.0f);
}   // namespace f4m_142b72dd0

// @f4 0x142b72e00
// `dynamic atexit destructor for 'fAIMaxWanderTime''
namespace f4m_142b72e10 {
// src: PC_PDB_2019 0x1429de2b0: fAIMaxWanderTime. One definition, two functions: its dynamic initializer 0x1429de2b0 and its atexit
// destructor 0x142b72e10.
SettingT<GameSettingCollection> fAIMaxWanderTime("fAIMaxWanderTime", 100.0f);
}   // namespace f4m_142b72e10

// @f4 0x142b72e40
// `dynamic atexit destructor for 'fAIMinGreetingDistance''
namespace f4m_142b72e50 {
// src: PC_PDB_2019 0x1429de320: fAIMinGreetingDistance. One definition, two functions: its dynamic initializer 0x1429de320 and its atexit
// destructor 0x142b72e50.
SettingT<GameSettingCollection> fAIMinGreetingDistance("fAIMinGreetingDistance", 150.0f);
}   // namespace f4m_142b72e50

// @f4 0x142b72e80
// `dynamic atexit destructor for 'fAIMinLocationHeight''
namespace f4m_142b72e90 {
// src: PC_PDB_2019 0x1429de390: fAIMinLocationHeight. One definition, two functions: its dynamic initializer 0x1429de390 and its atexit
// destructor 0x142b72e90.
SettingT<GameSettingCollection> fAIMinLocationHeight("fAIMinLocationHeight", 100.0f);
}   // namespace f4m_142b72e90

// @f4 0x142b72ec0
// `dynamic atexit destructor for 'fAIMinRangeOverrideMod''
namespace f4m_142b72ed0 {
// src: PC_PDB_2019 0x1429de400: fAIMinRangeOverrideMod. One definition, two functions: its dynamic initializer 0x1429de400 and its atexit
// destructor 0x142b72ed0.
SettingT<GameSettingCollection> fAIMinRangeOverrideMod("fAIMinRangeOverrideMod", 0.5f);
}   // namespace f4m_142b72ed0

// @f4 0x142b72f00
// `dynamic atexit destructor for 'fAIMoveCommandTimer''
namespace f4m_142b72f10 {
// src: PC_PDB_2019 0x1429de470: fAIMoveCommandTimer. One definition, two functions: its dynamic initializer 0x1429de470 and its atexit
// destructor 0x142b72f10.
SettingT<GameSettingCollection> fAIMoveCommandTimer("fAIMoveCommandTimer", 20.0f);
}   // namespace f4m_142b72f10

// @f4 0x142b72f40
// `dynamic atexit destructor for 'fAIMoveDistanceToRecalcFollowPath''
namespace f4m_142b72f50 {
// src: PC_PDB_2019 0x1429de4e0: fAIMoveDistanceToRecalcFollowPath. One definition, two functions: its dynamic initializer 0x1429de4e0 and its atexit
// destructor 0x142b72f50.
SettingT<GameSettingCollection> fAIMoveDistanceToRecalcFollowPath("fAIMoveDistanceToRecalcFollowPath", 300.0f);
}   // namespace f4m_142b72f50

// @f4 0x142b72f80
// `dynamic atexit destructor for 'fAIMoveDistanceToRecalcTravelPath''
namespace f4m_142b72f90 {
// src: PC_PDB_2019 0x1429de550: fAIMoveDistanceToRecalcTravelPath. One definition, two functions: its dynamic initializer 0x1429de550 and its atexit
// destructor 0x142b72f90.
SettingT<GameSettingCollection> fAIMoveDistanceToRecalcTravelPath("fAIMoveDistanceToRecalcTravelPath", 300.0f);
}   // namespace f4m_142b72f90

// @f4 0x142b72fc0
// `dynamic atexit destructor for 'fAIMoveDistanceToRecalcTravelToActor''
namespace f4m_142b72fd0 {
// src: PC_PDB_2019 0x1429de5c0: fAIMoveDistanceToRecalcTravelToActor. One definition, two functions: its dynamic initializer 0x1429de5c0 and its atexit
// destructor 0x142b72fd0.
SettingT<GameSettingCollection> fAIMoveDistanceToRecalcTravelToActor("fAIMoveDistanceToRecalcTravelToActor", 100.0f);
}   // namespace f4m_142b72fd0

// @f4 0x142b73000
// `dynamic atexit destructor for 'fAIPatrolHysteresisWidth''
namespace f4m_142b73010 {
// src: PC_PDB_2019 0x1429de630: fAIPatrolHysteresisWidth. One definition, two functions: its dynamic initializer 0x1429de630 and its atexit
// destructor 0x142b73010.
SettingT<GameSettingCollection> fAIPatrolHysteresisWidth("fAIPatrolHysteresisWidth", 25.0f);
}   // namespace f4m_142b73010

// @f4 0x142b73040
// `dynamic atexit destructor for 'fAIPatrolMinSecondsAtNormalFurniture''
namespace f4m_142b73050 {
// src: PC_PDB_2019 0x1429de6a0: fAIPatrolMinSecondsAtNormalFurniture. One definition, two functions: its dynamic initializer 0x1429de6a0 and its atexit
// destructor 0x142b73050.
SettingT<GameSettingCollection> fAIPatrolMinSecondsAtNormalFurniture("fAIPatrolMinSecondsAtNormalFurniture", 0.0f);
}   // namespace f4m_142b73050

// @f4 0x142b73080
// `dynamic atexit destructor for 'fAIPercentPCapSpokenRunEndResult''
namespace f4m_142b73090 {
// src: PC_PDB_2019 0x1429de710: fAIPercentPCapSpokenRunEndResult. One definition, two functions: its dynamic initializer 0x1429de710 and its atexit
// destructor 0x142b73090.
SettingT<GameSettingCollection> fAIPercentPCapSpokenRunEndResult("fAIPercentPCapSpokenRunEndResult", 0.3f);
}   // namespace f4m_142b73090

// @f4 0x142b730c0
// `dynamic atexit destructor for 'fAIPercentSpokenRunEndResult''
namespace f4m_142b730d0 {
// src: PC_PDB_2019 0x1429de780: fAIPercentSpokenRunEndResult. One definition, two functions: its dynamic initializer 0x1429de780 and its atexit
// destructor 0x142b730d0.
SettingT<GameSettingCollection> fAIPercentSpokenRunEndResult("fAIPercentSpokenRunEndResult", 0.3f);
}   // namespace f4m_142b730d0

// @f4 0x142b73100
// `dynamic atexit destructor for 'fAIPercentSpokenRunStartSceneEnd''
namespace f4m_142b73110 {
// src: PC_PDB_2019 0x1429de7f0: fAIPercentSpokenRunStartSceneEnd. One definition, two functions: its dynamic initializer 0x1429de7f0 and its atexit
// destructor 0x142b73110.
SettingT<GameSettingCollection> fAIPercentSpokenRunStartSceneEnd("fAIPercentSpokenRunStartSceneEnd", 0.5f);
}   // namespace f4m_142b73110

// @f4 0x142b73140
// `dynamic atexit destructor for 'fAIPercentVoicePlayListenIdle''
namespace f4m_142b73150 {
// src: PC_PDB_2019 0x1429de860: fAIPercentVoicePlayListenIdle. One definition, two functions: its dynamic initializer 0x1429de860 and its atexit
// destructor 0x142b73150.
SettingT<GameSettingCollection> fAIPercentVoicePlayListenIdle("fAIPercentVoicePlayListenIdle", 70.0f);
}   // namespace f4m_142b73150

// @f4 0x142b73180
// `dynamic atexit destructor for 'fAIPursueDistanceLineOfSight''
namespace f4m_142b73190 {
// src: PC_PDB_2019 0x1429de8d0: fAIPursueDistanceLineOfSight. One definition, two functions: its dynamic initializer 0x1429de8d0 and its atexit
// destructor 0x142b73190.
SettingT<GameSettingCollection> fAIPursueDistanceLineOfSight("fAIPursueDistanceLineOfSight", 2500.0f);
}   // namespace f4m_142b73190

// @f4 0x142b731c0
// `dynamic atexit destructor for 'fAIRandomChancePlayerInterrupt''
namespace f4m_142b731d0 {
// src: PC_PDB_2019 0x1429de940: fAIRandomChancePlayerInterrupt. One definition, two functions: its dynamic initializer 0x1429de940 and its atexit
// destructor 0x142b731d0.
SettingT<GameSettingCollection> fAIRandomChancePlayerInterrupt("fAIRandomChancePlayerInterrupt", 100.0f);
}   // namespace f4m_142b731d0

// @f4 0x142b73200
// `dynamic atexit destructor for 'fAIRandomizeInitialLocationMinRadius''
namespace f4m_142b73210 {
// src: PC_PDB_2019 0x1429de9b0: fAIRandomizeInitialLocationMinRadius. One definition, two functions: its dynamic initializer 0x1429de9b0 and its atexit
// destructor 0x142b73210.
SettingT<GameSettingCollection> fAIRandomizeInitialLocationMinRadius("fAIRandomizeInitialLocationMinRadius", 200.0f);
}   // namespace f4m_142b73210

// @f4 0x142b73240
// `dynamic atexit destructor for 'fAIRangeLineFormationSpacing''
namespace f4m_142b73250 {
// src: PC_PDB_2019 0x1429dea20: fAIRangeLineFormationSpacing. One definition, two functions: its dynamic initializer 0x1429dea20 and its atexit
// destructor 0x142b73250.
SettingT<GameSettingCollection> fAIRangeLineFormationSpacing("fAIRangeLineFormationSpacing", 50.0f);
}   // namespace f4m_142b73250

// @f4 0x142b73280
// `dynamic atexit destructor for 'fAIRangeMinOffScreenRangingSpeed''
namespace f4m_142b73290 {
// src: PC_PDB_2019 0x1429dea90: fAIRangeMinOffScreenRangingSpeed. One definition, two functions: its dynamic initializer 0x1429dea90 and its atexit
// destructor 0x142b73290.
SettingT<GameSettingCollection> fAIRangeMinOffScreenRangingSpeed("fAIRangeMinOffScreenRangingSpeed", 2.5f);
}   // namespace f4m_142b73290

// @f4 0x142b732c0
// `dynamic atexit destructor for 'fAIRangeSideSwitchCooldown''
namespace f4m_142b732d0 {
// src: PC_PDB_2019 0x1429deb00: fAIRangeSideSwitchCooldown. One definition, two functions: its dynamic initializer 0x1429deb00 and its atexit
// destructor 0x142b732d0.
SettingT<GameSettingCollection> fAIRangeSideSwitchCooldown("fAIRangeSideSwitchCooldown", 5.0f);
}   // namespace f4m_142b732d0

// @f4 0x142b73300
// `dynamic atexit destructor for 'fAIRangeStartIdlingCooldown''
namespace f4m_142b73310 {
// src: PC_PDB_2019 0x1429deb70: fAIRangeStartIdlingCooldown. One definition, two functions: its dynamic initializer 0x1429deb70 and its atexit
// destructor 0x142b73310.
SettingT<GameSettingCollection> fAIRangeStartIdlingCooldown("fAIRangeStartIdlingCooldown", 15.0f);
}   // namespace f4m_142b73310

// @f4 0x142b73340
// `dynamic atexit destructor for 'fAIRangeWaypointVelocityFactor''
namespace f4m_142b73350 {
// src: PC_PDB_2019 0x1429debe0: fAIRangeWaypointVelocityFactor. One definition, two functions: its dynamic initializer 0x1429debe0 and its atexit
// destructor 0x142b73350.
SettingT<GameSettingCollection> fAIRangeWaypointVelocityFactor("fAIRangeWaypointVelocityFactor", 2.0f);
}   // namespace f4m_142b73350

// @f4 0x142b73380
// `dynamic atexit destructor for 'fAIReturnFaceTimer''
namespace f4m_142b73390 {
// src: PC_PDB_2019 0x1429dec50: fAIReturnFaceTimer. One definition, two functions: its dynamic initializer 0x1429dec50 and its atexit
// destructor 0x142b73390.
SettingT<GameSettingCollection> fAIReturnFaceTimer("fAIReturnFaceTimer", 20.0f);
}   // namespace f4m_142b73390

// @f4 0x142b733c0
// `dynamic atexit destructor for 'fAIRevertToScriptTracking''
namespace f4m_142b733d0 {
// src: PC_PDB_2019 0x1429decc0: fAIRevertToScriptTracking. One definition, two functions: its dynamic initializer 0x1429decc0 and its atexit
// destructor 0x142b733d0.
SettingT<GameSettingCollection> fAIRevertToScriptTracking("fAIRevertToScriptTracking", -3.0f);
}   // namespace f4m_142b733d0

// @f4 0x142b73400
// `dynamic atexit destructor for 'fAIShoutMinAimSeconds''
namespace f4m_142b73410 {
// src: PC_PDB_2019 0x1429ded30: fAIShoutMinAimSeconds. One definition, two functions: its dynamic initializer 0x1429ded30 and its atexit
// destructor 0x142b73410.
SettingT<GameSettingCollection> fAIShoutMinAimSeconds("fAIShoutMinAimSeconds", 2.0f);
}   // namespace f4m_142b73410

// @f4 0x142b73440
// `dynamic atexit destructor for 'fAIShoutRetryDelaySeconds''
namespace f4m_142b73450 {
// src: PC_PDB_2019 0x1429deda0: fAIShoutRetryDelaySeconds. One definition, two functions: its dynamic initializer 0x1429deda0 and its atexit
// destructor 0x142b73450.
SettingT<GameSettingCollection> fAIShoutRetryDelaySeconds("fAIShoutRetryDelaySeconds", 4.0f);
}   // namespace f4m_142b73450

// @f4 0x142b73480
// `dynamic atexit destructor for 'fAIShoutToleranceDegrees''
namespace f4m_142b73490 {
// src: PC_PDB_2019 0x1429dee10: fAIShoutToleranceDegrees. One definition, two functions: its dynamic initializer 0x1429dee10 and its atexit
// destructor 0x142b73490.
SettingT<GameSettingCollection> fAIShoutToleranceDegrees("fAIShoutToleranceDegrees", 5.0f);
}   // namespace f4m_142b73490

// @f4 0x142b734c0
// `dynamic atexit destructor for 'fAISocialRadiusToTriggerConversation''
namespace f4m_142b734d0 {
// src: PC_PDB_2019 0x1429dee80: fAISocialRadiusToTriggerConversation. One definition, two functions: its dynamic initializer 0x1429dee80 and its atexit
// destructor 0x142b734d0.
SettingT<GameSettingCollection> fAISocialRadiusToTriggerConversation("fAISocialRadiusToTriggerConversation", 900.0f);
}   // namespace f4m_142b734d0

// @f4 0x142b73500
// `dynamic atexit destructor for 'fAISocialRadiusToTriggerConversationInterior''
namespace f4m_142b73510 {
// src: PC_PDB_2019 0x1429deef0: fAISocialRadiusToTriggerConversationInterior. One definition, two functions: its dynamic initializer 0x1429deef0 and its atexit
// destructor 0x142b73510.
SettingT<GameSettingCollection> fAISocialRadiusToTriggerConversationInterior("fAISocialRadiusToTriggerConversationInterior", 500.0f);
}   // namespace f4m_142b73510

// @f4 0x142b73540
// `dynamic atexit destructor for 'fAISocialTimerForConversationsMax''
namespace f4m_142b73550 {
// src: PC_PDB_2019 0x1429def60: fAISocialTimerForConversationsMax. One definition, two functions: its dynamic initializer 0x1429def60 and its atexit
// destructor 0x142b73550.
SettingT<GameSettingCollection> fAISocialTimerForConversationsMax("fAISocialTimerForConversationsMax", 30.0f);
}   // namespace f4m_142b73550

// @f4 0x142b73580
// `dynamic atexit destructor for 'fAISocialTimerForConversationsMin''
namespace f4m_142b73590 {
// src: PC_PDB_2019 0x1429defd0: fAISocialTimerForConversationsMin. One definition, two functions: its dynamic initializer 0x1429defd0 and its atexit
// destructor 0x142b73590.
SettingT<GameSettingCollection> fAISocialTimerForConversationsMin("fAISocialTimerForConversationsMin", 5.0f);
}   // namespace f4m_142b73590

// @f4 0x142b735c0
// `dynamic atexit destructor for 'fAISocialTimerToWaitForEvent''
namespace f4m_142b735d0 {
// src: PC_PDB_2019 0x1429df040: fAISocialTimerToWaitForEvent. One definition, two functions: its dynamic initializer 0x1429df040 and its atexit
// destructor 0x142b735d0.
SettingT<GameSettingCollection> fAISocialTimerToWaitForEvent("fAISocialTimerToWaitForEvent", 20.0f);
}   // namespace f4m_142b735d0

// @f4 0x142b73600
// `dynamic atexit destructor for 'fAISocialchanceForConversation''
namespace f4m_142b73610 {
// src: PC_PDB_2019 0x1429df0b0: fAISocialchanceForConversation. One definition, two functions: its dynamic initializer 0x1429df0b0 and its atexit
// destructor 0x142b73610.
SettingT<GameSettingCollection> fAISocialchanceForConversation("fAISocialchanceForConversation", 60.0f);
}   // namespace f4m_142b73610

// @f4 0x142b73640
// `dynamic atexit destructor for 'fAISocialchanceForConversationInterior''
namespace f4m_142b73650 {
// src: PC_PDB_2019 0x1429df120: fAISocialchanceForConversationInterior. One definition, two functions: its dynamic initializer 0x1429df120 and its atexit
// destructor 0x142b73650.
SettingT<GameSettingCollection> fAISocialchanceForConversationInterior("fAISocialchanceForConversationInterior", 25.0f);
}   // namespace f4m_142b73650

// @f4 0x142b73680
// `dynamic atexit destructor for 'fAISpectatorCommentTimer''
namespace f4m_142b73690 {
// src: PC_PDB_2019 0x1429df190: fAISpectatorCommentTimer. One definition, two functions: its dynamic initializer 0x1429df190 and its atexit
// destructor 0x142b73690.
SettingT<GameSettingCollection> fAISpectatorCommentTimer("fAISpectatorCommentTimer", 20.0f);
}   // namespace f4m_142b73690

// @f4 0x142b736c0
// `dynamic atexit destructor for 'fAISpectatorRememberThreatTimer''
namespace f4m_142b736d0 {
// src: PC_PDB_2019 0x1429df200: fAISpectatorRememberThreatTimer. One definition, two functions: its dynamic initializer 0x1429df200 and its atexit
// destructor 0x142b736d0.
SettingT<GameSettingCollection> fAISpectatorRememberThreatTimer("fAISpectatorRememberThreatTimer", 20.0f);
}   // namespace f4m_142b736d0

// @f4 0x142b73700
// `dynamic atexit destructor for 'fAISpectatorShutdownDistance''
namespace f4m_142b73710 {
// src: PC_PDB_2019 0x1429df270: fAISpectatorShutdownDistance. One definition, two functions: its dynamic initializer 0x1429df270 and its atexit
// destructor 0x142b73710.
SettingT<GameSettingCollection> fAISpectatorShutdownDistance("fAISpectatorShutdownDistance", 1000.0f);
}   // namespace f4m_142b73710

// @f4 0x142b73740
// `dynamic atexit destructor for 'fAISpectatorThreatDistExplosion''
namespace f4m_142b73750 {
// src: PC_PDB_2019 0x1429df2e0: fAISpectatorThreatDistExplosion. One definition, two functions: its dynamic initializer 0x1429df2e0 and its atexit
// destructor 0x142b73750.
SettingT<GameSettingCollection> fAISpectatorThreatDistExplosion("fAISpectatorThreatDistExplosion", 512.0f);
}   // namespace f4m_142b73750

// @f4 0x142b73780
// `dynamic atexit destructor for 'fAISpectatorThreatDistMelee''
namespace f4m_142b73790 {
// src: PC_PDB_2019 0x1429df350: fAISpectatorThreatDistMelee. One definition, two functions: its dynamic initializer 0x1429df350 and its atexit
// destructor 0x142b73790.
SettingT<GameSettingCollection> fAISpectatorThreatDistMelee("fAISpectatorThreatDistMelee", 512.0f);
}   // namespace f4m_142b73790

// @f4 0x142b737c0
// `dynamic atexit destructor for 'fAISpectatorThreatDistMine''
namespace f4m_142b737d0 {
// src: PC_PDB_2019 0x1429df3c0: fAISpectatorThreatDistMine. One definition, two functions: its dynamic initializer 0x1429df3c0 and its atexit
// destructor 0x142b737d0.
SettingT<GameSettingCollection> fAISpectatorThreatDistMine("fAISpectatorThreatDistMine", 256.0f);
}   // namespace f4m_142b737d0

// @f4 0x142b73800
// `dynamic atexit destructor for 'fAISpectatorThreatDistRanged''
namespace f4m_142b73810 {
// src: PC_PDB_2019 0x1429df430: fAISpectatorThreatDistRanged. One definition, two functions: its dynamic initializer 0x1429df430 and its atexit
// destructor 0x142b73810.
SettingT<GameSettingCollection> fAISpectatorThreatDistRanged("fAISpectatorThreatDistRanged", 256.0f);
}   // namespace f4m_142b73810

// @f4 0x142b73840
// `dynamic atexit destructor for 'fAISpeechChallengeRewardDelay''
namespace f4m_142b73850 {
// src: PC_PDB_2019 0x1429df4a0: fAISpeechChallengeRewardDelay. One definition, two functions: its dynamic initializer 0x1429df4a0 and its atexit
// destructor 0x142b73850.
SettingT<GameSettingCollection> fAISpeechChallengeRewardDelay("fAISpeechChallengeRewardDelay", 1.0f);
}   // namespace f4m_142b73850

// @f4 0x142b73880
// `dynamic atexit destructor for 'fAIStayAwayHysteresis''
namespace f4m_142b73890 {
// src: PC_PDB_2019 0x1429df510: fAIStayAwayHysteresis. One definition, two functions: its dynamic initializer 0x1429df510 and its atexit
// destructor 0x142b73890.
SettingT<GameSettingCollection> fAIStayAwayHysteresis("fAIStayAwayHysteresis", 25.0f);
}   // namespace f4m_142b73890

// @f4 0x142b738c0
// `dynamic atexit destructor for 'fAIStayonScriptHeadtrack''
namespace f4m_142b738d0 {
// src: PC_PDB_2019 0x1429df580: fAIStayonScriptHeadtrack. One definition, two functions: its dynamic initializer 0x1429df580 and its atexit
// destructor 0x142b738d0.
SettingT<GameSettingCollection> fAIStayonScriptHeadtrack("fAIStayonScriptHeadtrack", 20.0f);
}   // namespace f4m_142b738d0

// @f4 0x142b73900
// `dynamic atexit destructor for 'fAISwitchHeadtrackTargetTimerMax''
namespace f4m_142b73910 {
// src: PC_PDB_2019 0x1429df5f0: fAISwitchHeadtrackTargetTimerMax. One definition, two functions: its dynamic initializer 0x1429df5f0 and its atexit
// destructor 0x142b73910.
SettingT<GameSettingCollection> fAISwitchHeadtrackTargetTimerMax("fAISwitchHeadtrackTargetTimerMax", 10.0f);
}   // namespace f4m_142b73910

// @f4 0x142b73940
// `dynamic atexit destructor for 'fAISwitchHeadtrackTargetTimerMin''
namespace f4m_142b73950 {
// src: PC_PDB_2019 0x1429df660: fAISwitchHeadtrackTargetTimerMin. One definition, two functions: its dynamic initializer 0x1429df660 and its atexit
// destructor 0x142b73950.
SettingT<GameSettingCollection> fAISwitchHeadtrackTargetTimerMin("fAISwitchHeadtrackTargetTimerMin", 2.0f);
}   // namespace f4m_142b73950

// @f4 0x142b73980
// `dynamic atexit destructor for 'fAITeammateKeepWeaponDrawnAfterCombatTimer''
namespace f4m_142b73990 {
// src: PC_PDB_2019 0x1429df6d0: fAITeammateKeepWeaponDrawnAfterCombatTimer. One definition, two functions: its dynamic initializer 0x1429df6d0 and its atexit
// destructor 0x142b73990.
SettingT<GameSettingCollection> fAITeammateKeepWeaponDrawnAfterCombatTimer("fAITeammateKeepWeaponDrawnAfterCombatTimer", 20.0f);
}   // namespace f4m_142b73990

// @f4 0x142b739c0
// `dynamic atexit destructor for 'fAITrespassWarningTimer''
namespace f4m_142b739d0 {
// src: PC_PDB_2019 0x1429df740: fAITrespassWarningTimer. One definition, two functions: its dynamic initializer 0x1429df740 and its atexit
// destructor 0x142b739d0.
SettingT<GameSettingCollection> fAITrespassWarningTimer("fAITrespassWarningTimer", 10.0f);
}   // namespace f4m_142b739d0

// @f4 0x142b73a00
// `dynamic atexit destructor for 'fAIUseMagicToleranceDegrees''
namespace f4m_142b73a10 {
// src: PC_PDB_2019 0x1429df7b0: fAIUseMagicToleranceDegrees. One definition, two functions: its dynamic initializer 0x1429df7b0 and its atexit
// destructor 0x142b73a10.
SettingT<GameSettingCollection> fAIUseMagicToleranceDegrees("fAIUseMagicToleranceDegrees", 5.0f);
}   // namespace f4m_142b73a10

// @f4 0x142b73a40
// `dynamic atexit destructor for 'fAIUseWeaponAnimationTimeoutSeconds''
namespace f4m_142b73a50 {
// src: PC_PDB_2019 0x1429df820: fAIUseWeaponAnimationTimeoutSeconds. One definition, two functions: its dynamic initializer 0x1429df820 and its atexit
// destructor 0x142b73a50.
SettingT<GameSettingCollection> fAIUseWeaponAnimationTimeoutSeconds("fAIUseWeaponAnimationTimeoutSeconds", 10.0f);
}   // namespace f4m_142b73a50

// @f4 0x142b73a80
// `dynamic atexit destructor for 'fAIUseWeaponDistance''
namespace f4m_142b73a90 {
// src: PC_PDB_2019 0x1429df890: fAIUseWeaponDistance. One definition, two functions: its dynamic initializer 0x1429df890 and its atexit
// destructor 0x142b73a90.
SettingT<GameSettingCollection> fAIUseWeaponDistance("fAIUseWeaponDistance", 5000.0f);
}   // namespace f4m_142b73a90

// @f4 0x142b73ac0
// `dynamic atexit destructor for 'fAIUseWeaponToleranceDegrees''
namespace f4m_142b73ad0 {
// src: PC_PDB_2019 0x1429df900: fAIUseWeaponToleranceDegrees. One definition, two functions: its dynamic initializer 0x1429df900 and its atexit
// destructor 0x142b73ad0.
SettingT<GameSettingCollection> fAIUseWeaponToleranceDegrees("fAIUseWeaponToleranceDegrees", 20.0f);
}   // namespace f4m_142b73ad0

// @f4 0x142b73b00
// `dynamic atexit destructor for 'fAIWaitingforScriptCallback''
namespace f4m_142b73b10 {
// src: PC_PDB_2019 0x1429df970: fAIWaitingforScriptCallback. One definition, two functions: its dynamic initializer 0x1429df970 and its atexit
// destructor 0x142b73b10.
SettingT<GameSettingCollection> fAIWaitingforScriptCallback("fAIWaitingforScriptCallback", 5.0f);
}   // namespace f4m_142b73b10

// @f4 0x142b73b40
// `dynamic atexit destructor for 'fAIWalkAwayTimerForConversation''
namespace f4m_142b73b50 {
// src: PC_PDB_2019 0x1429df9e0: fAIWalkAwayTimerForConversation. One definition, two functions: its dynamic initializer 0x1429df9e0 and its atexit
// destructor 0x142b73b50.
SettingT<GameSettingCollection> fAIWalkAwayTimerForConversation("fAIWalkAwayTimerForConversation", 2.0f);
}   // namespace f4m_142b73b50

// @f4 0x142b73b80
// `dynamic atexit destructor for 'fAIWanderDefaultMinDist''
namespace f4m_142b73b90 {
// src: PC_PDB_2019 0x1429dfa50: fAIWanderDefaultMinDist. One definition, two functions: its dynamic initializer 0x1429dfa50 and its atexit
// destructor 0x142b73b90.
SettingT<GameSettingCollection> fAIWanderDefaultMinDist("fAIWanderDefaultMinDist", 200.0f);
}   // namespace f4m_142b73b90

// @f4 0x142b73bc0
// `dynamic atexit destructor for 'fAItalktoNPCtimer''
namespace f4m_142b73bd0 {
// src: PC_PDB_2019 0x1429dfac0: fAItalktoNPCtimer. One definition, two functions: its dynamic initializer 0x1429dfac0 and its atexit
// destructor 0x142b73bd0.
SettingT<GameSettingCollection> fAItalktoNPCtimer("fAItalktoNPCtimer", 60.0f);
}   // namespace f4m_142b73bd0

// @f4 0x142b73c00
// `dynamic atexit destructor for 'fAItalktosameNPCtimer''
namespace f4m_142b73c10 {
// src: PC_PDB_2019 0x1429dfb30: fAItalktosameNPCtimer. One definition, two functions: its dynamic initializer 0x1429dfb30 and its atexit
// destructor 0x142b73c10.
SettingT<GameSettingCollection> fAItalktosameNPCtimer("fAItalktosameNPCtimer", 120.0f);
}   // namespace f4m_142b73c10

// @f4 0x142b73c40
// `dynamic atexit destructor for 'fAVDActionPointsBase''
namespace f4m_142b73c50 {
// src: PC_PDB_2019 0x1429dfba0: fAVDActionPointsBase. One definition, two functions: its dynamic initializer 0x1429dfba0 and its atexit
// destructor 0x142b73c50.
SettingT<GameSettingCollection> fAVDActionPointsBase("fAVDActionPointsBase", 65.0f);
}   // namespace f4m_142b73c50

// @f4 0x142b73c80
// `dynamic atexit destructor for 'fAVDActionPointsMult''
namespace f4m_142b73c90 {
// src: PC_PDB_2019 0x1429dfc10: fAVDActionPointsMult. One definition, two functions: its dynamic initializer 0x1429dfc10 and its atexit
// destructor 0x142b73c90.
SettingT<GameSettingCollection> fAVDActionPointsMult("fAVDActionPointsMult", 2.0f);
}   // namespace f4m_142b73c90

// @f4 0x142b73cc0
// `dynamic atexit destructor for 'fAVDCarryWeightBase''
namespace f4m_142b73cd0 {
// src: PC_PDB_2019 0x1429dfc80: fAVDCarryWeightBase. One definition, two functions: its dynamic initializer 0x1429dfc80 and its atexit
// destructor 0x142b73cd0.
SettingT<GameSettingCollection> fAVDCarryWeightBase("fAVDCarryWeightBase", 150.0f);
}   // namespace f4m_142b73cd0

// @f4 0x142b73d00
// `dynamic atexit destructor for 'fAVDCarryWeightMult''
namespace f4m_142b73d10 {
// src: PC_PDB_2019 0x1429dfcf0: fAVDCarryWeightMult. One definition, two functions: its dynamic initializer 0x1429dfcf0 and its atexit
// destructor 0x142b73d10.
SettingT<GameSettingCollection> fAVDCarryWeightMult("fAVDCarryWeightMult", 25.0f);
}   // namespace f4m_142b73d10

// @f4 0x142b73d40
// `dynamic atexit destructor for 'fAVDCharismaBaseEasy''
namespace f4m_142b73d50 {
// src: PC_PDB_2019 0x1429dfd60: fAVDCharismaBaseEasy. One definition, two functions: its dynamic initializer 0x1429dfd60 and its atexit
// destructor 0x142b73d50.
SettingT<GameSettingCollection> fAVDCharismaBaseEasy("fAVDCharismaBaseEasy", 50.0f);
}   // namespace f4m_142b73d50

// @f4 0x142b73d80
// `dynamic atexit destructor for 'fAVDCharismaBaseHard''
namespace f4m_142b73d90 {
// src: PC_PDB_2019 0x1429dfdd0: fAVDCharismaBaseHard. One definition, two functions: its dynamic initializer 0x1429dfdd0 and its atexit
// destructor 0x142b73d90.
SettingT<GameSettingCollection> fAVDCharismaBaseHard("fAVDCharismaBaseHard", 0.0f);
}   // namespace f4m_142b73d90

// @f4 0x142b73dc0
// `dynamic atexit destructor for 'fAVDCharismaBaseMedium''
namespace f4m_142b73dd0 {
// src: PC_PDB_2019 0x1429dfe40: fAVDCharismaBaseMedium. One definition, two functions: its dynamic initializer 0x1429dfe40 and its atexit
// destructor 0x142b73dd0.
SettingT<GameSettingCollection> fAVDCharismaBaseMedium("fAVDCharismaBaseMedium", 25.0f);
}   // namespace f4m_142b73dd0

// @f4 0x142b73e00
// `dynamic atexit destructor for 'fAVDCharismaMax''
namespace f4m_142b73e10 {
// src: PC_PDB_2019 0x1429dfeb0: fAVDCharismaMax. One definition, two functions: its dynamic initializer 0x1429dfeb0 and its atexit
// destructor 0x142b73e10.
SettingT<GameSettingCollection> fAVDCharismaMax("fAVDCharismaMax", 95.0f);
}   // namespace f4m_142b73e10

// @f4 0x142b73e40
// `dynamic atexit destructor for 'fAVDCharismaMin''
namespace f4m_142b73e50 {
// src: PC_PDB_2019 0x1429dff20: fAVDCharismaMin. One definition, two functions: its dynamic initializer 0x1429dff20 and its atexit
// destructor 0x142b73e50.
SettingT<GameSettingCollection> fAVDCharismaMin("fAVDCharismaMin", 5.0f);
}   // namespace f4m_142b73e50

// @f4 0x142b73e80
// `dynamic atexit destructor for 'fAVDCharismaMultEasy''
namespace f4m_142b73e90 {
// src: PC_PDB_2019 0x1429dff90: fAVDCharismaMultEasy. One definition, two functions: its dynamic initializer 0x1429dff90 and its atexit
// destructor 0x142b73e90.
SettingT<GameSettingCollection> fAVDCharismaMultEasy("fAVDCharismaMultEasy", 5.0f);
}   // namespace f4m_142b73e90

// @f4 0x142b73ec0
// `dynamic atexit destructor for 'fAVDCharismaMultHard''
namespace f4m_142b73ed0 {
// src: PC_PDB_2019 0x1429e0000: fAVDCharismaMultHard. One definition, two functions: its dynamic initializer 0x1429e0000 and its atexit
// destructor 0x142b73ed0.
SettingT<GameSettingCollection> fAVDCharismaMultHard("fAVDCharismaMultHard", 3.0f);
}   // namespace f4m_142b73ed0

// @f4 0x142b73f00
// `dynamic atexit destructor for 'fAVDCharismaMultMedium''
namespace f4m_142b73f10 {
// src: PC_PDB_2019 0x1429e0070: fAVDCharismaMultMedium. One definition, two functions: its dynamic initializer 0x1429e0070 and its atexit
// destructor 0x142b73f10.
SettingT<GameSettingCollection> fAVDCharismaMultMedium("fAVDCharismaMultMedium", 4.0f);
}   // namespace f4m_142b73f10

// @f4 0x142b73f40
// `dynamic atexit destructor for 'fAVDCharismaXPEasy''
namespace f4m_142b73f50 {
// src: PC_PDB_2019 0x1429e00e0: fAVDCharismaXPEasy. One definition, two functions: its dynamic initializer 0x1429e00e0 and its atexit
// destructor 0x142b73f50.
SettingT<GameSettingCollection> fAVDCharismaXPEasy("fAVDCharismaXPEasy", 5.0f);
}   // namespace f4m_142b73f50

// @f4 0x142b73f80
// `dynamic atexit destructor for 'fAVDCharismaXPHard''
namespace f4m_142b73f90 {
// src: PC_PDB_2019 0x1429e0150: fAVDCharismaXPHard. One definition, two functions: its dynamic initializer 0x1429e0150 and its atexit
// destructor 0x142b73f90.
SettingT<GameSettingCollection> fAVDCharismaXPHard("fAVDCharismaXPHard", 15.0f);
}   // namespace f4m_142b73f90

// @f4 0x142b73fc0
// `dynamic atexit destructor for 'fAVDCharismaXPMedium''
namespace f4m_142b73fd0 {
// src: PC_PDB_2019 0x1429e01c0: fAVDCharismaXPMedium. One definition, two functions: its dynamic initializer 0x1429e01c0 and its atexit
// destructor 0x142b73fd0.
SettingT<GameSettingCollection> fAVDCharismaXPMedium("fAVDCharismaXPMedium", 10.0f);
}   // namespace f4m_142b73fd0

// @f4 0x142b74000
// `dynamic atexit destructor for 'fAVDHealthStartEndMult''
namespace f4m_142b74010 {
// src: PC_PDB_2019 0x1429e0230: fAVDHealthStartEndMult. One definition, two functions: its dynamic initializer 0x1429e0230 and its atexit
// destructor 0x142b74010.
SettingT<GameSettingCollection> fAVDHealthStartEndMult("fAVDHealthStartEndMult", 10.0f);
}   // namespace f4m_142b74010

// @f4 0x142b74040
// `dynamic atexit destructor for 'fAVDMeleeDamageMult''
namespace f4m_142b74050 {
// src: PC_PDB_2019 0x1429e02a0: fAVDMeleeDamageMult. One definition, two functions: its dynamic initializer 0x1429e02a0 and its atexit
// destructor 0x142b74050.
SettingT<GameSettingCollection> fAVDMeleeDamageMult("fAVDMeleeDamageMult", 0.01f);
}   // namespace f4m_142b74050

// @f4 0x142b74080
// `dynamic atexit destructor for 'fAVDUnarmedDamageMult''
namespace f4m_142b74090 {
// src: PC_PDB_2019 0x1429e0310: fAVDUnarmedDamageMult. One definition, two functions: its dynamic initializer 0x1429e0310 and its atexit
// destructor 0x142b74090.
SettingT<GameSettingCollection> fAVDUnarmedDamageMult("fAVDUnarmedDamageMult", 0.5f);
}   // namespace f4m_142b74090

// @f4 0x142b740c0
// `dynamic atexit destructor for 'fActionPointsRegenDelayMax''
namespace f4m_142b740d0 {
// src: PC_PDB_2019 0x1429e0380: fActionPointsRegenDelayMax. One definition, two functions: its dynamic initializer 0x1429e0380 and its atexit
// destructor 0x142b740d0.
SettingT<GameSettingCollection> fActionPointsRegenDelayMax("fActionPointsRegenDelayMax", 5.0f);
}   // namespace f4m_142b740d0

// @f4 0x142b74100
// `dynamic atexit destructor for 'fActorAlertSoundTimer''
namespace f4m_142b74110 {
// src: PC_PDB_2019 0x1429e03f0: fActorAlertSoundTimer. One definition, two functions: its dynamic initializer 0x1429e03f0 and its atexit
// destructor 0x142b74110.
SettingT<GameSettingCollection> fActorAlertSoundTimer("fActorAlertSoundTimer", 2.0f);
}   // namespace f4m_142b74110

// @f4 0x142b74140
// `dynamic atexit destructor for 'fActorAlphaFadeSeconds''
namespace f4m_142b74150 {
// src: PC_PDB_2019 0x1429e0460: fActorAlphaFadeSeconds. One definition, two functions: its dynamic initializer 0x1429e0460 and its atexit
// destructor 0x142b74150.
SettingT<GameSettingCollection> fActorAlphaFadeSeconds("fActorAlphaFadeSeconds", 1.0f);
}   // namespace f4m_142b74150

// @f4 0x142b74180
// `dynamic atexit destructor for 'fActorDefaultTurningSpeed''
namespace f4m_142b74190 {
// src: PC_PDB_2019 0x1429e04d0: fActorDefaultTurningSpeed. One definition, two functions: its dynamic initializer 0x1429e04d0 and its atexit
// destructor 0x142b74190.
SettingT<GameSettingCollection> fActorDefaultTurningSpeed("fActorDefaultTurningSpeed", 6.2831855f);
}   // namespace f4m_142b74190

// @f4 0x142b741c0
// `dynamic atexit destructor for 'fActorLookingHeightMult''
namespace f4m_142b741d0 {
// src: PC_PDB_2019 0x1429e0540: fActorLookingHeightMult. One definition, two functions: its dynamic initializer 0x1429e0540 and its atexit
// destructor 0x142b741d0.
SettingT<GameSettingCollection> fActorLookingHeightMult("fActorLookingHeightMult", 0.75f);
}   // namespace f4m_142b741d0

// @f4 0x142b74200
// `dynamic atexit destructor for 'fActorTeleportFadeSeconds''
namespace f4m_142b74210 {
// src: PC_PDB_2019 0x1429e05b0: fActorTeleportFadeSeconds. One definition, two functions: its dynamic initializer 0x1429e05b0 and its atexit
// destructor 0x142b74210.
SettingT<GameSettingCollection> fActorTeleportFadeSeconds("fActorTeleportFadeSeconds", 0.5f);
}   // namespace f4m_142b74210

// @f4 0x142b74240
// `dynamic atexit destructor for 'fAggroRadiusViolatedAttackRadiusMult''
namespace f4m_142b74250 {
// src: PC_PDB_2019 0x1429e0620: fAggroRadiusViolatedAttackRadiusMult. One definition, two functions: its dynamic initializer 0x1429e0620 and its atexit
// destructor 0x142b74250.
SettingT<GameSettingCollection> fAggroRadiusViolatedAttackRadiusMult("fAggroRadiusViolatedAttackRadiusMult", 0.67f);
}   // namespace f4m_142b74250

// @f4 0x142b74280
// `dynamic atexit destructor for 'fAggroRadiusViolatedCheckProjectileDistance''
namespace f4m_142b74290 {
// src: PC_PDB_2019 0x1429e0690: fAggroRadiusViolatedCheckProjectileDistance. One definition, two functions: its dynamic initializer 0x1429e0690 and its atexit
// destructor 0x142b74290.
SettingT<GameSettingCollection> fAggroRadiusViolatedCheckProjectileDistance("fAggroRadiusViolatedCheckProjectileDistance", 384.0f);
}   // namespace f4m_142b74290

// @f4 0x142b742c0
// `dynamic atexit destructor for 'fAggroRadiusViolatedCheckProjectileTime''
namespace f4m_142b742d0 {
// src: PC_PDB_2019 0x1429e0700: fAggroRadiusViolatedCheckProjectileTime. One definition, two functions: its dynamic initializer 0x1429e0700 and its atexit
// destructor 0x142b742d0.
SettingT<GameSettingCollection> fAggroRadiusViolatedCheckProjectileTime("fAggroRadiusViolatedCheckProjectileTime", 0.1f);
}   // namespace f4m_142b742d0

// @f4 0x142b74300
// `dynamic atexit destructor for 'fAggroRadiusViolatedWarnAttackRadiusMult''
namespace f4m_142b74310 {
// src: PC_PDB_2019 0x1429e0770: fAggroRadiusViolatedWarnAttackRadiusMult. One definition, two functions: its dynamic initializer 0x1429e0770 and its atexit
// destructor 0x142b74310.
SettingT<GameSettingCollection> fAggroRadiusViolatedWarnAttackRadiusMult("fAggroRadiusViolatedWarnAttackRadiusMult", 0.33f);
}   // namespace f4m_142b74310

// @f4 0x142b74340
// `dynamic atexit destructor for 'fAiAcquireKillBase''
namespace f4m_142b74350 {
// src: PC_PDB_2019 0x1429e07e0: fAiAcquireKillBase. One definition, two functions: its dynamic initializer 0x1429e07e0 and its atexit
// destructor 0x142b74350.
SettingT<GameSettingCollection> fAiAcquireKillBase("fAiAcquireKillBase", 50.0f);
}   // namespace f4m_142b74350

// @f4 0x142b74380
// `dynamic atexit destructor for 'fAiAcquireKillMult''
namespace f4m_142b74390 {
// src: PC_PDB_2019 0x1429e0850: fAiAcquireKillMult. One definition, two functions: its dynamic initializer 0x1429e0850 and its atexit
// destructor 0x142b74390.
SettingT<GameSettingCollection> fAiAcquireKillMult("fAiAcquireKillMult", -1.0f);
}   // namespace f4m_142b74390

// @f4 0x142b743c0
// `dynamic atexit destructor for 'fAiAcquirePickBase''
namespace f4m_142b743d0 {
// src: PC_PDB_2019 0x1429e08c0: fAiAcquirePickBase. One definition, two functions: its dynamic initializer 0x1429e08c0 and its atexit
// destructor 0x142b743d0.
SettingT<GameSettingCollection> fAiAcquirePickBase("fAiAcquirePickBase", 0.0f);
}   // namespace f4m_142b743d0

// @f4 0x142b74400
// `dynamic atexit destructor for 'fAiAcquirePickMult''
namespace f4m_142b74410 {
// src: PC_PDB_2019 0x1429e0930: fAiAcquirePickMult. One definition, two functions: its dynamic initializer 0x1429e0930 and its atexit
// destructor 0x142b74410.
SettingT<GameSettingCollection> fAiAcquirePickMult("fAiAcquirePickMult", -1.0f);
}   // namespace f4m_142b74410

// @f4 0x142b74440
// `dynamic atexit destructor for 'fAiAcquireStealBase''
namespace f4m_142b74450 {
// src: PC_PDB_2019 0x1429e09a0: fAiAcquireStealBase. One definition, two functions: its dynamic initializer 0x1429e09a0 and its atexit
// destructor 0x142b74450.
SettingT<GameSettingCollection> fAiAcquireStealBase("fAiAcquireStealBase", 0.0f);
}   // namespace f4m_142b74450

// @f4 0x142b74480
// `dynamic atexit destructor for 'fAiAcquireStealMult''
namespace f4m_142b74490 {
// src: PC_PDB_2019 0x1429e0a10: fAiAcquireStealMult. One definition, two functions: its dynamic initializer 0x1429e0a10 and its atexit
// destructor 0x142b74490.
SettingT<GameSettingCollection> fAiAcquireStealMult("fAiAcquireStealMult", -1.0f);
}   // namespace f4m_142b74490

// @f4 0x142b744c0
// `dynamic atexit destructor for 'fAmbushOverRideRadiusforPlayerDetection''
namespace f4m_142b744d0 {
// src: PC_PDB_2019 0x1429e0a80: fAmbushOverRideRadiusforPlayerDetection. One definition, two functions: its dynamic initializer 0x1429e0a80 and its atexit
// destructor 0x142b744d0.
SettingT<GameSettingCollection> fAmbushOverRideRadiusforPlayerDetection("fAmbushOverRideRadiusforPlayerDetection", 1000.0f);
}   // namespace f4m_142b744d0

// @f4 0x142b74500
// `dynamic atexit destructor for 'fAttractionObjectRememberOccluded''
namespace f4m_142b74510 {
// src: PC_PDB_2019 0x1429e0af0: fAttractionObjectRememberOccluded. One definition, two functions: its dynamic initializer 0x1429e0af0 and its atexit
// destructor 0x142b74510.
SettingT<GameSettingCollection> fAttractionObjectRememberOccluded("fAttractionObjectRememberOccluded", 1.0f);
}   // namespace f4m_142b74510

// @f4 0x142b74540
// `dynamic atexit destructor for 'fAttractionObjectRememberVisible''
namespace f4m_142b74550 {
// src: PC_PDB_2019 0x1429e0b60: fAttractionObjectRememberVisible. One definition, two functions: its dynamic initializer 0x1429e0b60 and its atexit
// destructor 0x142b74550.
SettingT<GameSettingCollection> fAttractionObjectRememberVisible("fAttractionObjectRememberVisible", 10.0f);
}   // namespace f4m_142b74550

// @f4 0x142b74580
// `dynamic atexit destructor for 'fAvoidPlayerDistance''
namespace f4m_142b74590 {
// src: PC_PDB_2019 0x1429e0bd0: fAvoidPlayerDistance. One definition, two functions: its dynamic initializer 0x1429e0bd0 and its atexit
// destructor 0x142b74590.
SettingT<GameSettingCollection> fAvoidPlayerDistance("fAvoidPlayerDistance", 100.0f);
}   // namespace f4m_142b74590

// @f4 0x142b745c0
// `dynamic atexit destructor for 'fBarterBuyMax''
namespace f4m_142b745d0 {
// src: PC_PDB_2019 0x1429e0c60: fBarterBuyMax. One definition, two functions: its dynamic initializer 0x1429e0c60 and its atexit
// destructor 0x142b745d0.
SettingT<GameSettingCollection> fBarterBuyMax("fBarterBuyMax", 1.05f);
}   // namespace f4m_142b745d0

// @f4 0x142b74600
// `dynamic atexit destructor for 'fBarterMax''
namespace f4m_142b74610 {
// src: PC_PDB_2019 0x1429e0cd0: fBarterMax. One definition, two functions: its dynamic initializer 0x1429e0cd0 and its atexit
// destructor 0x142b74610.
SettingT<GameSettingCollection> fBarterMax("fBarterMax", 2.5f);
}   // namespace f4m_142b74610

// @f4 0x142b74640
// `dynamic atexit destructor for 'fBarterMin''
namespace f4m_142b74650 {
// src: PC_PDB_2019 0x1429e0d40: fBarterMin. One definition, two functions: its dynamic initializer 0x1429e0d40 and its atexit
// destructor 0x142b74650.
SettingT<GameSettingCollection> fBarterMin("fBarterMin", 1.5f);
}   // namespace f4m_142b74650

// @f4 0x142b74680
// `dynamic atexit destructor for 'fBarterSellMax''
namespace f4m_142b74690 {
// src: PC_PDB_2019 0x1429e0db0: fBarterSellMax. One definition, two functions: its dynamic initializer 0x1429e0db0 and its atexit
// destructor 0x142b74690.
SettingT<GameSettingCollection> fBarterSellMax("fBarterSellMax", 0.95f);
}   // namespace f4m_142b74690

// @f4 0x142b746c0
// `dynamic atexit destructor for 'fBigBumpSpeed''
namespace f4m_142b746d0 {
// src: PC_PDB_2019 0x1429e0e20: fBigBumpSpeed. One definition, two functions: its dynamic initializer 0x1429e0e20 and its atexit
// destructor 0x142b746d0.
SettingT<GameSettingCollection> fBigBumpSpeed("fBigBumpSpeed", 600.0f);
}   // namespace f4m_142b746d0

// @f4 0x142b74700
// `dynamic atexit destructor for 'fBleedoutCheck''
namespace f4m_142b74710 {
// src: PC_PDB_2019 0x1429e0e90: fBleedoutCheck. One definition, two functions: its dynamic initializer 0x1429e0e90 and its atexit
// destructor 0x142b74710.
SettingT<GameSettingCollection> fBleedoutCheck("fBleedoutCheck", 1.0f);
}   // namespace f4m_142b74710

// @f4 0x142b74740
// `dynamic atexit destructor for 'fBleedoutDefault''
namespace f4m_142b74750 {
// src: PC_PDB_2019 0x1429e0f00: fBleedoutDefault. One definition, two functions: its dynamic initializer 0x1429e0f00 and its atexit
// destructor 0x142b74750.
SettingT<GameSettingCollection> fBleedoutDefault("fBleedoutDefault", 0.2f);
}   // namespace f4m_142b74750

// @f4 0x142b74780
// `dynamic atexit destructor for 'fBleedoutMin''
namespace f4m_142b74790 {
// src: PC_PDB_2019 0x1429e0f70: fBleedoutMin. One definition, two functions: its dynamic initializer 0x1429e0f70 and its atexit
// destructor 0x142b74790.
SettingT<GameSettingCollection> fBleedoutMin("fBleedoutMin", 5.0f);
}   // namespace f4m_142b74790

// @f4 0x142b747c0
// `dynamic atexit destructor for 'fBleedoutRate''
namespace f4m_142b747d0 {
// src: PC_PDB_2019 0x1429e0fe0: fBleedoutRate. One definition, two functions: its dynamic initializer 0x1429e0fe0 and its atexit
// destructor 0x142b747d0.
SettingT<GameSettingCollection> fBleedoutRate("fBleedoutRate", 15.0f);
}   // namespace f4m_142b747d0

// @f4 0x142b74800
// `dynamic atexit destructor for 'fBleedoutRecover''
namespace f4m_142b74810 {
// src: PC_PDB_2019 0x1429e1050: fBleedoutRecover. One definition, two functions: its dynamic initializer 0x1429e1050 and its atexit
// destructor 0x142b74810.
SettingT<GameSettingCollection> fBleedoutRecover("fBleedoutRecover", 0.0f);
}   // namespace f4m_142b74810

// @f4 0x142b74840
// `dynamic atexit destructor for 'fBowHoldTimer''
namespace f4m_142b74850 {
// src: PC_PDB_2019 0x1429e10c0: fBowHoldTimer. One definition, two functions: its dynamic initializer 0x1429e10c0 and its atexit
// destructor 0x142b74850.
SettingT<GameSettingCollection> fBowHoldTimer("fBowHoldTimer", 0.8f);
}   // namespace f4m_142b74850

// @f4 0x142b74880
// `dynamic atexit destructor for 'fBribeCostCurve''
namespace f4m_142b74890 {
// src: PC_PDB_2019 0x1429e1130: fBribeCostCurve. One definition, two functions: its dynamic initializer 0x1429e1130 and its atexit
// destructor 0x142b74890.
SettingT<GameSettingCollection> fBribeCostCurve("fBribeCostCurve", 1.5f);
}   // namespace f4m_142b74890

// @f4 0x142b748c0
// `dynamic atexit destructor for 'fBribeMoralityMult''
namespace f4m_142b748d0 {
// src: PC_PDB_2019 0x1429e11a0: fBribeMoralityMult. One definition, two functions: its dynamic initializer 0x1429e11a0 and its atexit
// destructor 0x142b748d0.
SettingT<GameSettingCollection> fBribeMoralityMult("fBribeMoralityMult", 1.0f);
}   // namespace f4m_142b748d0

// @f4 0x142b74900
// `dynamic atexit destructor for 'fBribeNPCLevelMult''
namespace f4m_142b74910 {
// src: PC_PDB_2019 0x1429e1210: fBribeNPCLevelMult. One definition, two functions: its dynamic initializer 0x1429e1210 and its atexit
// destructor 0x142b74910.
SettingT<GameSettingCollection> fBribeNPCLevelMult("fBribeNPCLevelMult", 0.1f);
}   // namespace f4m_142b74910

// @f4 0x142b74940
// `dynamic atexit destructor for 'fBribeScale''
namespace f4m_142b74950 {
// src: PC_PDB_2019 0x1429e1280: fBribeScale. One definition, two functions: its dynamic initializer 0x1429e1280 and its atexit
// destructor 0x142b74950.
SettingT<GameSettingCollection> fBribeScale("fBribeScale", 1.0f);
}   // namespace f4m_142b74950

// @f4 0x142b74980
// `dynamic atexit destructor for 'fBribeSpeechcraftMult''
namespace f4m_142b74990 {
// src: PC_PDB_2019 0x1429e12f0: fBribeSpeechcraftMult. One definition, two functions: its dynamic initializer 0x1429e12f0 and its atexit
// destructor 0x142b74990.
SettingT<GameSettingCollection> fBribeSpeechcraftMult("fBribeSpeechcraftMult", 0.03f);
}   // namespace f4m_142b74990

// @f4 0x142b749c0
// `dynamic atexit destructor for 'fBumpReactionIdealMoveDist''
namespace f4m_142b749d0 {
// src: PC_PDB_2019 0x1429e1360: fBumpReactionIdealMoveDist. One definition, two functions: its dynamic initializer 0x1429e1360 and its atexit
// destructor 0x142b749d0.
SettingT<GameSettingCollection> fBumpReactionIdealMoveDist("fBumpReactionIdealMoveDist", 150.0f);
}   // namespace f4m_142b749d0

// @f4 0x142b74a00
// `dynamic atexit destructor for 'fBumpReactionMaxMoveDist''
namespace f4m_142b74a10 {
// src: PC_PDB_2019 0x1429e13d0: fBumpReactionMaxMoveDist. One definition, two functions: its dynamic initializer 0x1429e13d0 and its atexit
// destructor 0x142b74a10.
SettingT<GameSettingCollection> fBumpReactionMaxMoveDist("fBumpReactionMaxMoveDist", 500.0f);
}   // namespace f4m_142b74a10

// @f4 0x142b74a40
// `dynamic atexit destructor for 'fBumpReactionMinMoveDist''
namespace f4m_142b74a50 {
// src: PC_PDB_2019 0x1429e1440: fBumpReactionMinMoveDist. One definition, two functions: its dynamic initializer 0x1429e1440 and its atexit
// destructor 0x142b74a50.
SettingT<GameSettingCollection> fBumpReactionMinMoveDist("fBumpReactionMinMoveDist", 50.0f);
}   // namespace f4m_142b74a50

// @f4 0x142b74a80
// `dynamic atexit destructor for 'fBumpReactionSmallDelayTime''
namespace f4m_142b74a90 {
// src: PC_PDB_2019 0x1429e14b0: fBumpReactionSmallDelayTime. One definition, two functions: its dynamic initializer 0x1429e14b0 and its atexit
// destructor 0x142b74a90.
SettingT<GameSettingCollection> fBumpReactionSmallDelayTime("fBumpReactionSmallDelayTime", 5.0f);
}   // namespace f4m_142b74a90

// @f4 0x142b74ac0
// `dynamic atexit destructor for 'fBumpReactionSmallWaitTimer''
namespace f4m_142b74ad0 {
// src: PC_PDB_2019 0x1429e1520: fBumpReactionSmallWaitTimer. One definition, two functions: its dynamic initializer 0x1429e1520 and its atexit
// destructor 0x142b74ad0.
SettingT<GameSettingCollection> fBumpReactionSmallWaitTimer("fBumpReactionSmallWaitTimer", 5.0f);
}   // namespace f4m_142b74ad0

// @f4 0x142b74b00
// `dynamic atexit destructor for 'fCheckDeadBodyTimer''
namespace f4m_142b74b10 {
// src: PC_PDB_2019 0x1429e1590: fCheckDeadBodyTimer. One definition, two functions: its dynamic initializer 0x1429e1590 and its atexit
// destructor 0x142b74b10.
SettingT<GameSettingCollection> fCheckDeadBodyTimer("fCheckDeadBodyTimer", 20.0f);
}   // namespace f4m_142b74b10

// @f4 0x142b74b40
// `dynamic atexit destructor for 'fClosetoPlayerDistance''
namespace f4m_142b74b50 {
// src: PC_PDB_2019 0x1429e1600: fClosetoPlayerDistance. One definition, two functions: its dynamic initializer 0x1429e1600 and its atexit
// destructor 0x142b74b50.
SettingT<GameSettingCollection> fClosetoPlayerDistance("fClosetoPlayerDistance", 800.0f);
}   // namespace f4m_142b74b50

// @f4 0x142b74b80
// `dynamic atexit destructor for 'fCombatActionPointsRegenRateMult''
namespace f4m_142b74b90 {
// src: PC_PDB_2019 0x1429e1670: fCombatActionPointsRegenRateMult. One definition, two functions: its dynamic initializer 0x1429e1670 and its atexit
// destructor 0x142b74b90.
SettingT<GameSettingCollection> fCombatActionPointsRegenRateMult("fCombatActionPointsRegenRateMult", 0.75f);
}   // namespace f4m_142b74b90

// @f4 0x142b74bc0
// `dynamic atexit destructor for 'fCombatAngleTolerance''
namespace f4m_142b74bd0 {
// src: PC_PDB_2019 0x1429e16e0: fCombatAngleTolerance. One definition, two functions: its dynamic initializer 0x1429e16e0 and its atexit
// destructor 0x142b74bd0.
SettingT<GameSettingCollection> fCombatAngleTolerance("fCombatAngleTolerance", 1.0f);
}   // namespace f4m_142b74bd0

// @f4 0x142b74c00
// `dynamic atexit destructor for 'fCombatConditionRegenRateMult''
namespace f4m_142b74c10 {
// src: PC_PDB_2019 0x1429e1750: fCombatConditionRegenRateMult. One definition, two functions: its dynamic initializer 0x1429e1750 and its atexit
// destructor 0x142b74c10.
SettingT<GameSettingCollection> fCombatConditionRegenRateMult("fCombatConditionRegenRateMult", 0.2f);
}   // namespace f4m_142b74c10

// @f4 0x142b74c40
// `dynamic atexit destructor for 'fCombatHealthRegenRateMult''
namespace f4m_142b74c50 {
// src: PC_PDB_2019 0x1429e17c0: fCombatHealthRegenRateMult. One definition, two functions: its dynamic initializer 0x1429e17c0 and its atexit
// destructor 0x142b74c50.
SettingT<GameSettingCollection> fCombatHealthRegenRateMult("fCombatHealthRegenRateMult", 0.75f);
}   // namespace f4m_142b74c50

// @f4 0x142b74c80
// `dynamic atexit destructor for 'fCombatRoundAmount''
namespace f4m_142b74c90 {
// src: PC_PDB_2019 0x1429e1830: fCombatRoundAmount. One definition, two functions: its dynamic initializer 0x1429e1830 and its atexit
// destructor 0x142b74c90.
SettingT<GameSettingCollection> fCombatRoundAmount("fCombatRoundAmount", 3.0f);
}   // namespace f4m_142b74c90

// @f4 0x142b74cc0
// `dynamic atexit destructor for 'fCommandRequestPickDistance''
namespace f4m_142b74cd0 {
// src: PC_PDB_2019 0x1429e18a0: fCommandRequestPickDistance. One definition, two functions: its dynamic initializer 0x1429e18a0 and its atexit
// destructor 0x142b74cd0.
SettingT<GameSettingCollection> fCommandRequestPickDistance("fCommandRequestPickDistance", 2000.0f);
}   // namespace f4m_142b74cd0

// @f4 0x142b74d00
// `dynamic atexit destructor for 'fCommandRunDistance''
namespace f4m_142b74d10 {
// src: PC_PDB_2019 0x1429e1910: fCommandRunDistance. One definition, two functions: its dynamic initializer 0x1429e1910 and its atexit
// destructor 0x142b74d10.
SettingT<GameSettingCollection> fCommandRunDistance("fCommandRunDistance", 500.0f);
}   // namespace f4m_142b74d10

// @f4 0x142b74d40
// `dynamic atexit destructor for 'fConditionRegenDelayMax''
namespace f4m_142b74d50 {
// src: PC_PDB_2019 0x1429e1980: fConditionRegenDelayMax. One definition, two functions: its dynamic initializer 0x1429e1980 and its atexit
// destructor 0x142b74d50.
SettingT<GameSettingCollection> fConditionRegenDelayMax("fConditionRegenDelayMax", 15.0f);
}   // namespace f4m_142b74d50

// @f4 0x142b74d80
// `dynamic atexit destructor for 'fCrimeAlarmRespMult''
namespace f4m_142b74d90 {
// src: PC_PDB_2019 0x1429e19f0: fCrimeAlarmRespMult. One definition, two functions: its dynamic initializer 0x1429e19f0 and its atexit
// destructor 0x142b74d90.
SettingT<GameSettingCollection> fCrimeAlarmRespMult("fCrimeAlarmRespMult", 1.7f);
}   // namespace f4m_142b74d90

// @f4 0x142b74dc0
// `dynamic atexit destructor for 'fCrimeFavorMult''
namespace f4m_142b74dd0 {
// src: PC_PDB_2019 0x1429e1a60: fCrimeFavorMult. One definition, two functions: its dynamic initializer 0x1429e1a60 and its atexit
// destructor 0x142b74dd0.
SettingT<GameSettingCollection> fCrimeFavorMult("fCrimeFavorMult", 1.0f);
}   // namespace f4m_142b74dd0

// @f4 0x142b74e00
// `dynamic atexit destructor for 'fCrimePersonalRegardMult''
namespace f4m_142b74e10 {
// src: PC_PDB_2019 0x1429e1ad0: fCrimePersonalRegardMult. One definition, two functions: its dynamic initializer 0x1429e1ad0 and its atexit
// destructor 0x142b74e10.
SettingT<GameSettingCollection> fCrimePersonalRegardMult("fCrimePersonalRegardMult", 1.0f);
}   // namespace f4m_142b74e10

// @f4 0x142b74e40
// `dynamic atexit destructor for 'fCrimeRegardMult''
namespace f4m_142b74e50 {
// src: PC_PDB_2019 0x1429e1b40: fCrimeRegardMult. One definition, two functions: its dynamic initializer 0x1429e1b40 and its atexit
// destructor 0x142b74e50.
SettingT<GameSettingCollection> fCrimeRegardMult("fCrimeRegardMult", 0.25f);
}   // namespace f4m_142b74e50

// @f4 0x142b74e80
// `dynamic atexit destructor for 'fCrimeSoundBase''
namespace f4m_142b74e90 {
// src: PC_PDB_2019 0x1429e1bb0: fCrimeSoundBase. One definition, two functions: its dynamic initializer 0x1429e1bb0 and its atexit
// destructor 0x142b74e90.
SettingT<GameSettingCollection> fCrimeSoundBase("fCrimeSoundBase", 1.0f);
}   // namespace f4m_142b74e90

// @f4 0x142b74ec0
// `dynamic atexit destructor for 'fCrimeSoundMult''
namespace f4m_142b74ed0 {
// src: PC_PDB_2019 0x1429e1c20: fCrimeSoundMult. One definition, two functions: its dynamic initializer 0x1429e1c20 and its atexit
// destructor 0x142b74ed0.
SettingT<GameSettingCollection> fCrimeSoundMult("fCrimeSoundMult", 1.0f);
}   // namespace f4m_142b74ed0

// @f4 0x142b74f00
// `dynamic atexit destructor for 'fCrimeWitnessRegardMult''
namespace f4m_142b74f10 {
// src: PC_PDB_2019 0x1429e1c90: fCrimeWitnessRegardMult. One definition, two functions: its dynamic initializer 0x1429e1c90 and its atexit
// destructor 0x142b74f10.
SettingT<GameSettingCollection> fCrimeWitnessRegardMult("fCrimeWitnessRegardMult", 0.25f);
}   // namespace f4m_142b74f10

// @f4 0x142b74f40
// `dynamic atexit destructor for 'fDeadReactionDistance''
namespace f4m_142b74f50 {
// src: PC_PDB_2019 0x1429e1d00: fDeadReactionDistance. One definition, two functions: its dynamic initializer 0x1429e1d00 and its atexit
// destructor 0x142b74f50.
SettingT<GameSettingCollection> fDeadReactionDistance("fDeadReactionDistance", 400.0f);
}   // namespace f4m_142b74f50

// @f4 0x142b74f80
// `dynamic atexit destructor for 'fDefaultAngleTolerance''
namespace f4m_142b74f90 {
// src: PC_PDB_2019 0x1429e1d70: fDefaultAngleTolerance. One definition, two functions: its dynamic initializer 0x1429e1d70 and its atexit
// destructor 0x142b74f90.
SettingT<GameSettingCollection> fDefaultAngleTolerance("fDefaultAngleTolerance", 5.0f);
}   // namespace f4m_142b74f90

// @f4 0x142b74fc0
// `dynamic atexit destructor for 'fDefaultBowSpeedBonus''
namespace f4m_142b74fd0 {
// src: PC_PDB_2019 0x1429e1de0: fDefaultBowSpeedBonus. One definition, two functions: its dynamic initializer 0x1429e1de0 and its atexit
// destructor 0x142b74fd0.
SettingT<GameSettingCollection> fDefaultBowSpeedBonus("fDefaultBowSpeedBonus", 0.5f);
}   // namespace f4m_142b74fd0

// @f4 0x142b75000
// `dynamic atexit destructor for 'fDetectEventDistanceNPC''
namespace f4m_142b75010 {
// src: PC_PDB_2019 0x1429e1e50: fDetectEventDistanceNPC. One definition, two functions: its dynamic initializer 0x1429e1e50 and its atexit
// destructor 0x142b75010.
SettingT<GameSettingCollection> fDetectEventDistanceNPC("fDetectEventDistanceNPC", 512.0f);
}   // namespace f4m_142b75010

// @f4 0x142b75040
// `dynamic atexit destructor for 'fDetectEventDistancePlayer''
namespace f4m_142b75050 {
// src: PC_PDB_2019 0x1429e1ec0: fDetectEventDistancePlayer. One definition, two functions: its dynamic initializer 0x1429e1ec0 and its atexit
// destructor 0x142b75050.
SettingT<GameSettingCollection> fDetectEventDistancePlayer("fDetectEventDistancePlayer", 2048.0f);
}   // namespace f4m_142b75050

// @f4 0x142b75080
// `dynamic atexit destructor for 'fDetectEventDistanceVeryLoudMult''
namespace f4m_142b75090 {
// src: PC_PDB_2019 0x1429e1f30: fDetectEventDistanceVeryLoudMult. One definition, two functions: its dynamic initializer 0x1429e1f30 and its atexit
// destructor 0x142b75090.
SettingT<GameSettingCollection> fDetectEventDistanceVeryLoudMult("fDetectEventDistanceVeryLoudMult", 2.0f);
}   // namespace f4m_142b75090

// @f4 0x142b750c0
// `dynamic atexit destructor for 'fDetectEventMaxDistanceMult''
namespace f4m_142b750d0 {
// src: PC_PDB_2019 0x1429e1fa0: fDetectEventMaxDistanceMult. One definition, two functions: its dynamic initializer 0x1429e1fa0 and its atexit
// destructor 0x142b750d0.
SettingT<GameSettingCollection> fDetectEventMaxDistanceMult("fDetectEventMaxDistanceMult", 2.0f);
}   // namespace f4m_142b750d0

// @f4 0x142b75100
// `dynamic atexit destructor for 'fDetectProjectileDistanceNPC''
namespace f4m_142b75110 {
// src: PC_PDB_2019 0x1429e2010: fDetectProjectileDistanceNPC. One definition, two functions: its dynamic initializer 0x1429e2010 and its atexit
// destructor 0x142b75110.
SettingT<GameSettingCollection> fDetectProjectileDistanceNPC("fDetectProjectileDistanceNPC", 256.0f);
}   // namespace f4m_142b75110

// @f4 0x142b75140
// `dynamic atexit destructor for 'fDetectProjectileDistancePlayer''
namespace f4m_142b75150 {
// src: PC_PDB_2019 0x1429e2080: fDetectProjectileDistancePlayer. One definition, two functions: its dynamic initializer 0x1429e2080 and its atexit
// destructor 0x142b75150.
SettingT<GameSettingCollection> fDetectProjectileDistancePlayer("fDetectProjectileDistancePlayer", 512.0f);
}   // namespace f4m_142b75150

// @f4 0x142b75180
// `dynamic atexit destructor for 'fDetectProjectileTime''
namespace f4m_142b75190 {
// src: PC_PDB_2019 0x1429e20f0: fDetectProjectileTime. One definition, two functions: its dynamic initializer 0x1429e20f0 and its atexit
// destructor 0x142b75190.
SettingT<GameSettingCollection> fDetectProjectileTime("fDetectProjectileTime", 0.33f);
}   // namespace f4m_142b75190

// @f4 0x142b751c0
// `dynamic atexit destructor for 'fDetectionActionTimer''
namespace f4m_142b751d0 {
// src: PC_PDB_2019 0x1429e2160: fDetectionActionTimer. One definition, two functions: its dynamic initializer 0x1429e2160 and its atexit
// destructor 0x142b751d0.
SettingT<GameSettingCollection> fDetectionActionTimer("fDetectionActionTimer", 1.2f);
}   // namespace f4m_142b751d0

// @f4 0x142b75200
// `dynamic atexit destructor for 'fDetectionCheckShouldHelpDeadAllyTime''
namespace f4m_142b75210 {
// src: PC_PDB_2019 0x1429e21d0: fDetectionCheckShouldHelpDeadAllyTime. One definition, two functions: its dynamic initializer 0x1429e21d0 and its atexit
// destructor 0x142b75210.
SettingT<GameSettingCollection> fDetectionCheckShouldHelpDeadAllyTime("fDetectionCheckShouldHelpDeadAllyTime", 5.0f);
}   // namespace f4m_142b75210

// @f4 0x142b75240
// `dynamic atexit destructor for 'fDetectionCheckShouldHelpTargetDistance''
namespace f4m_142b75250 {
// src: PC_PDB_2019 0x1429e2240: fDetectionCheckShouldHelpTargetDistance. One definition, two functions: its dynamic initializer 0x1429e2240 and its atexit
// destructor 0x142b75250.
SettingT<GameSettingCollection> fDetectionCheckShouldHelpTargetDistance("fDetectionCheckShouldHelpTargetDistance", 8192.0f);
}   // namespace f4m_142b75250

// @f4 0x142b75280
// `dynamic atexit destructor for 'fDetectionCombatNonTargetDistanceMult''
namespace f4m_142b75290 {
// src: PC_PDB_2019 0x1429e22b0: fDetectionCombatNonTargetDistanceMult. One definition, two functions: its dynamic initializer 0x1429e22b0 and its atexit
// destructor 0x142b75290.
SettingT<GameSettingCollection> fDetectionCombatNonTargetDistanceMult("fDetectionCombatNonTargetDistanceMult", 0.75f);
}   // namespace f4m_142b75290

// @f4 0x142b752c0
// `dynamic atexit destructor for 'fDetectionCommentTimer''
namespace f4m_142b752d0 {
// src: PC_PDB_2019 0x1429e2320: fDetectionCommentTimer. One definition, two functions: its dynamic initializer 0x1429e2320 and its atexit
// destructor 0x142b752d0.
SettingT<GameSettingCollection> fDetectionCommentTimer("fDetectionCommentTimer", 20.0f);
}   // namespace f4m_142b752d0

// @f4 0x142b75300
// `dynamic atexit destructor for 'fDetectionCoverDistance''
namespace f4m_142b75310 {
// src: PC_PDB_2019 0x1429e2390: fDetectionCoverDistance. One definition, two functions: its dynamic initializer 0x1429e2390 and its atexit
// destructor 0x142b75310.
SettingT<GameSettingCollection> fDetectionCoverDistance("fDetectionCoverDistance", 192.0f);
}   // namespace f4m_142b75310

// @f4 0x142b75340
// `dynamic atexit destructor for 'fDetectionCoverOffset''
namespace f4m_142b75350 {
// src: PC_PDB_2019 0x1429e2400: fDetectionCoverOffset. One definition, two functions: its dynamic initializer 0x1429e2400 and its atexit
// destructor 0x142b75350.
SettingT<GameSettingCollection> fDetectionCoverOffset("fDetectionCoverOffset", 12.0f);
}   // namespace f4m_142b75350

// @f4 0x142b75380
// `dynamic atexit destructor for 'fDetectionCoverVerticalDistanceMult''
namespace f4m_142b75390 {
// src: PC_PDB_2019 0x1429e2470: fDetectionCoverVerticalDistanceMult. One definition, two functions: its dynamic initializer 0x1429e2470 and its atexit
// destructor 0x142b75390.
SettingT<GameSettingCollection> fDetectionCoverVerticalDistanceMult("fDetectionCoverVerticalDistanceMult", 2.0f);
}   // namespace f4m_142b75390

// @f4 0x142b753c0
// `dynamic atexit destructor for 'fDetectionCoverVerticalHeight''
namespace f4m_142b753d0 {
// src: PC_PDB_2019 0x1429e24e0: fDetectionCoverVerticalHeight. One definition, two functions: its dynamic initializer 0x1429e24e0 and its atexit
// destructor 0x142b753d0.
SettingT<GameSettingCollection> fDetectionCoverVerticalHeight("fDetectionCoverVerticalHeight", 256.0f);
}   // namespace f4m_142b753d0

// @f4 0x142b75400
// `dynamic atexit destructor for 'fDetectionCoverVerticalOffset''
namespace f4m_142b75410 {
// src: PC_PDB_2019 0x1429e2550: fDetectionCoverVerticalOffset. One definition, two functions: its dynamic initializer 0x1429e2550 and its atexit
// destructor 0x142b75410.
SettingT<GameSettingCollection> fDetectionCoverVerticalOffset("fDetectionCoverVerticalOffset", 18.0f);
}   // namespace f4m_142b75410

// @f4 0x142b75440
// `dynamic atexit destructor for 'fDetectionDistanceHeightMult''
namespace f4m_142b75450 {
// src: PC_PDB_2019 0x1429e25c0: fDetectionDistanceHeightMult. One definition, two functions: its dynamic initializer 0x1429e25c0 and its atexit
// destructor 0x142b75450.
SettingT<GameSettingCollection> fDetectionDistanceHeightMult("fDetectionDistanceHeightMult", 0.25f);
}   // namespace f4m_142b75450

// @f4 0x142b75480
// `dynamic atexit destructor for 'fDetectionForceDetectTime''
namespace f4m_142b75490 {
// src: PC_PDB_2019 0x1429e2630: fDetectionForceDetectTime. One definition, two functions: its dynamic initializer 0x1429e2630 and its atexit
// destructor 0x142b75490.
SettingT<GameSettingCollection> fDetectionForceDetectTime("fDetectionForceDetectTime", 1.0f);
}   // namespace f4m_142b75490

// @f4 0x142b754c0
// `dynamic atexit destructor for 'fDetectionLOSDistanceAngle''
namespace f4m_142b754d0 {
// src: PC_PDB_2019 0x1429e26a0: fDetectionLOSDistanceAngle. One definition, two functions: its dynamic initializer 0x1429e26a0 and its atexit
// destructor 0x142b754d0.
SettingT<GameSettingCollection> fDetectionLOSDistanceAngle("fDetectionLOSDistanceAngle", 45.0f);
}   // namespace f4m_142b754d0

// @f4 0x142b75500
// `dynamic atexit destructor for 'fDetectionLOSDistanceMultExterior''
namespace f4m_142b75510 {
// src: PC_PDB_2019 0x1429e2710: fDetectionLOSDistanceMultExterior. One definition, two functions: its dynamic initializer 0x1429e2710 and its atexit
// destructor 0x142b75510.
SettingT<GameSettingCollection> fDetectionLOSDistanceMultExterior("fDetectionLOSDistanceMultExterior", 0.5f);
}   // namespace f4m_142b75510

// @f4 0x142b75540
// `dynamic atexit destructor for 'fDetectionLOSDistanceMultInterior''
namespace f4m_142b75550 {
// src: PC_PDB_2019 0x1429e2780: fDetectionLOSDistanceMultInterior. One definition, two functions: its dynamic initializer 0x1429e2780 and its atexit
// destructor 0x142b75550.
SettingT<GameSettingCollection> fDetectionLOSDistanceMultInterior("fDetectionLOSDistanceMultInterior", 0.5f);
}   // namespace f4m_142b75550

// @f4 0x142b75580
// `dynamic atexit destructor for 'fDetectionMaxDistance''
namespace f4m_142b75590 {
// src: PC_PDB_2019 0x1429e27f0: fDetectionMaxDistance. One definition, two functions: its dynamic initializer 0x1429e27f0 and its atexit
// destructor 0x142b75590.
SettingT<GameSettingCollection> fDetectionMaxDistance("fDetectionMaxDistance", 4096.0f);
}   // namespace f4m_142b75590

// @f4 0x142b755c0
// `dynamic atexit destructor for 'fDetectionMaxDistancePlayer''
namespace f4m_142b755d0 {
// src: PC_PDB_2019 0x1429e2860: fDetectionMaxDistancePlayer. One definition, two functions: its dynamic initializer 0x1429e2860 and its atexit
// destructor 0x142b755d0.
SettingT<GameSettingCollection> fDetectionMaxDistancePlayer("fDetectionMaxDistancePlayer", 8192.0f);
}   // namespace f4m_142b755d0

// @f4 0x142b75600
// `dynamic atexit destructor for 'fDetectionMaxDistanceVisible''
namespace f4m_142b75610 {
// src: PC_PDB_2019 0x1429e28d0: fDetectionMaxDistanceVisible. One definition, two functions: its dynamic initializer 0x1429e28d0 and its atexit
// destructor 0x142b75610.
SettingT<GameSettingCollection> fDetectionMaxDistanceVisible("fDetectionMaxDistanceVisible", 6144.0f);
}   // namespace f4m_142b75610

// @f4 0x142b75640
// `dynamic atexit destructor for 'fDetectionMaxDistanceVisiblePlayer''
namespace f4m_142b75650 {
// src: PC_PDB_2019 0x1429e2940: fDetectionMaxDistanceVisiblePlayer. One definition, two functions: its dynamic initializer 0x1429e2940 and its atexit
// destructor 0x142b75650.
SettingT<GameSettingCollection> fDetectionMaxDistanceVisiblePlayer("fDetectionMaxDistanceVisiblePlayer", 16384.0f);
}   // namespace f4m_142b75650

// @f4 0x142b75680
// `dynamic atexit destructor for 'fDetectionObjectVisibilityMult''
namespace f4m_142b75690 {
// src: PC_PDB_2019 0x1429e29b0: fDetectionObjectVisibilityMult. One definition, two functions: its dynamic initializer 0x1429e29b0 and its atexit
// destructor 0x142b75690.
SettingT<GameSettingCollection> fDetectionObjectVisibilityMult("fDetectionObjectVisibilityMult", 0.4f);
}   // namespace f4m_142b75690

// @f4 0x142b756c0
// `dynamic atexit destructor for 'fDetectionObjectVisibilityMultMin''
namespace f4m_142b756d0 {
// src: PC_PDB_2019 0x1429e2a20: fDetectionObjectVisibilityMultMin. One definition, two functions: its dynamic initializer 0x1429e2a20 and its atexit
// destructor 0x142b756d0.
SettingT<GameSettingCollection> fDetectionObjectVisibilityMultMin("fDetectionObjectVisibilityMultMin", 0.15f);
}   // namespace f4m_142b756d0

// @f4 0x142b75700
// `dynamic atexit destructor for 'fDetectionObjectVisibilityMultOffset''
namespace f4m_142b75710 {
// src: PC_PDB_2019 0x1429e2a90: fDetectionObjectVisibilityMultOffset. One definition, two functions: its dynamic initializer 0x1429e2a90 and its atexit
// destructor 0x142b75710.
SettingT<GameSettingCollection> fDetectionObjectVisibilityMultOffset("fDetectionObjectVisibilityMultOffset", 0.15f);
}   // namespace f4m_142b75710

// @f4 0x142b75740
// `dynamic atexit destructor for 'fDetectionSneakLightMod''
namespace f4m_142b75750 {
// src: PC_PDB_2019 0x1429e2b00: fDetectionSneakLightMod. One definition, two functions: its dynamic initializer 0x1429e2b00 and its atexit
// destructor 0x142b75750.
SettingT<GameSettingCollection> fDetectionSneakLightMod("fDetectionSneakLightMod", 15.0f);
}   // namespace f4m_142b75750

// @f4 0x142b75780
// `dynamic atexit destructor for 'fDetectionStateExpireTime''
namespace f4m_142b75790 {
// src: PC_PDB_2019 0x1429e2b70: fDetectionStateExpireTime. One definition, two functions: its dynamic initializer 0x1429e2b70 and its atexit
// destructor 0x142b75790.
SettingT<GameSettingCollection> fDetectionStateExpireTime("fDetectionStateExpireTime", 30.0f);
}   // namespace f4m_142b75790

// @f4 0x142b757c0
// `dynamic atexit destructor for 'fDetectionUpdateTimeMax''
namespace f4m_142b757d0 {
// src: PC_PDB_2019 0x1429e2be0: fDetectionUpdateTimeMax. One definition, two functions: its dynamic initializer 0x1429e2be0 and its atexit
// destructor 0x142b757d0.
SettingT<GameSettingCollection> fDetectionUpdateTimeMax("fDetectionUpdateTimeMax", 2.0f);
}   // namespace f4m_142b757d0

// @f4 0x142b75800
// `dynamic atexit destructor for 'fDetectionUpdateTimeMaxComplex''
namespace f4m_142b75810 {
// src: PC_PDB_2019 0x1429e2c50: fDetectionUpdateTimeMaxComplex. One definition, two functions: its dynamic initializer 0x1429e2c50 and its atexit
// destructor 0x142b75810.
SettingT<GameSettingCollection> fDetectionUpdateTimeMaxComplex("fDetectionUpdateTimeMaxComplex", 5.0f);
}   // namespace f4m_142b75810

// @f4 0x142b75840
// `dynamic atexit destructor for 'fDetectionUpdateTimeMin''
namespace f4m_142b75850 {
// src: PC_PDB_2019 0x1429e2cc0: fDetectionUpdateTimeMin. One definition, two functions: its dynamic initializer 0x1429e2cc0 and its atexit
// destructor 0x142b75850.
SettingT<GameSettingCollection> fDetectionUpdateTimeMin("fDetectionUpdateTimeMin", 1.0f);
}   // namespace f4m_142b75850

// @f4 0x142b75880
// `dynamic atexit destructor for 'fDetectionUpdateTimeMinComplex''
namespace f4m_142b75890 {
// src: PC_PDB_2019 0x1429e2d30: fDetectionUpdateTimeMinComplex. One definition, two functions: its dynamic initializer 0x1429e2d30 and its atexit
// destructor 0x142b75890.
SettingT<GameSettingCollection> fDetectionUpdateTimeMinComplex("fDetectionUpdateTimeMinComplex", 2.5f);
}   // namespace f4m_142b75890

// @f4 0x142b758c0
// `dynamic atexit destructor for 'fDetectionViewCone''
namespace f4m_142b758d0 {
// src: PC_PDB_2019 0x1429e2da0: fDetectionViewCone. One definition, two functions: its dynamic initializer 0x1429e2da0 and its atexit
// destructor 0x142b758d0.
SettingT<GameSettingCollection> fDetectionViewCone("fDetectionViewCone", 190.0f);
}   // namespace f4m_142b758d0

// @f4 0x142b75900
// `dynamic atexit destructor for 'fDetectionVisualDistanceAngle''
namespace f4m_142b75910 {
// src: PC_PDB_2019 0x1429e2e10: fDetectionVisualDistanceAngle. One definition, two functions: its dynamic initializer 0x1429e2e10 and its atexit
// destructor 0x142b75910.
SettingT<GameSettingCollection> fDetectionVisualDistanceAngle("fDetectionVisualDistanceAngle", 30.0f);
}   // namespace f4m_142b75910

// @f4 0x142b75940
// `dynamic atexit destructor for 'fDetectionVisualDistanceAngleDownMax''
namespace f4m_142b75950 {
// src: PC_PDB_2019 0x1429e2e80: fDetectionVisualDistanceAngleDownMax. One definition, two functions: its dynamic initializer 0x1429e2e80 and its atexit
// destructor 0x142b75950.
SettingT<GameSettingCollection> fDetectionVisualDistanceAngleDownMax("fDetectionVisualDistanceAngleDownMax", 60.0f);
}   // namespace f4m_142b75950

// @f4 0x142b75980
// `dynamic atexit destructor for 'fDetectionVisualDistanceAngleDownMin''
namespace f4m_142b75990 {
// src: PC_PDB_2019 0x1429e2ef0: fDetectionVisualDistanceAngleDownMin. One definition, two functions: its dynamic initializer 0x1429e2ef0 and its atexit
// destructor 0x142b75990.
SettingT<GameSettingCollection> fDetectionVisualDistanceAngleDownMin("fDetectionVisualDistanceAngleDownMin", 15.0f);
}   // namespace f4m_142b75990

// @f4 0x142b759c0
// `dynamic atexit destructor for 'fDetectionVisualDistanceAngleUpMax''
namespace f4m_142b759d0 {
// src: PC_PDB_2019 0x1429e2f60: fDetectionVisualDistanceAngleUpMax. One definition, two functions: its dynamic initializer 0x1429e2f60 and its atexit
// destructor 0x142b759d0.
SettingT<GameSettingCollection> fDetectionVisualDistanceAngleUpMax("fDetectionVisualDistanceAngleUpMax", 45.0f);
}   // namespace f4m_142b759d0

// @f4 0x142b75a00
// `dynamic atexit destructor for 'fDetectionVisualDistanceAngleUpMin''
namespace f4m_142b75a10 {
// src: PC_PDB_2019 0x1429e2fd0: fDetectionVisualDistanceAngleUpMin. One definition, two functions: its dynamic initializer 0x1429e2fd0 and its atexit
// destructor 0x142b75a10.
SettingT<GameSettingCollection> fDetectionVisualDistanceAngleUpMin("fDetectionVisualDistanceAngleUpMin", 15.0f);
}   // namespace f4m_142b75a10

// @f4 0x142b75a40
// `dynamic atexit destructor for 'fDetectionVisualDistanceDownMult''
namespace f4m_142b75a50 {
// src: PC_PDB_2019 0x1429e3040: fDetectionVisualDistanceDownMult. One definition, two functions: its dynamic initializer 0x1429e3040 and its atexit
// destructor 0x142b75a50.
SettingT<GameSettingCollection> fDetectionVisualDistanceDownMult("fDetectionVisualDistanceDownMult", 0.1f);
}   // namespace f4m_142b75a50

// @f4 0x142b75a80
// `dynamic atexit destructor for 'fDetectionVisualDistanceMultExterior''
namespace f4m_142b75a90 {
// src: PC_PDB_2019 0x1429e30b0: fDetectionVisualDistanceMultExterior. One definition, two functions: its dynamic initializer 0x1429e30b0 and its atexit
// destructor 0x142b75a90.
SettingT<GameSettingCollection> fDetectionVisualDistanceMultExterior("fDetectionVisualDistanceMultExterior", 0.33f);
}   // namespace f4m_142b75a90

// @f4 0x142b75ac0
// `dynamic atexit destructor for 'fDetectionVisualDistanceMultInterior''
namespace f4m_142b75ad0 {
// src: PC_PDB_2019 0x1429e3120: fDetectionVisualDistanceMultInterior. One definition, two functions: its dynamic initializer 0x1429e3120 and its atexit
// destructor 0x142b75ad0.
SettingT<GameSettingCollection> fDetectionVisualDistanceMultInterior("fDetectionVisualDistanceMultInterior", 0.33f);
}   // namespace f4m_142b75ad0

// @f4 0x142b75b00
// `dynamic atexit destructor for 'fDetectionVisualDistanceUpMult''
namespace f4m_142b75b10 {
// src: PC_PDB_2019 0x1429e3190: fDetectionVisualDistanceUpMult. One definition, two functions: its dynamic initializer 0x1429e3190 and its atexit
// destructor 0x142b75b10.
SettingT<GameSettingCollection> fDetectionVisualDistanceUpMult("fDetectionVisualDistanceUpMult", 0.1f);
}   // namespace f4m_142b75b10

// @f4 0x142b75b40
// `dynamic atexit destructor for 'fDialogueCameraPlayerAngleTolerance''
namespace f4m_142b75b50 {
// src: PC_PDB_2019 0x1429e3200: fDialogueCameraPlayerAngleTolerance. One definition, two functions: its dynamic initializer 0x1429e3200 and its atexit
// destructor 0x142b75b50.
SettingT<GameSettingCollection> fDialogueCameraPlayerAngleTolerance("fDialogueCameraPlayerAngleTolerance", 10.0f);
}   // namespace f4m_142b75b50

// @f4 0x142b75b80
// `dynamic atexit destructor for 'fDirectionalFogPower''
namespace f4m_142b75b90 {
// src: PC_PDB_2019 0x1429e3270: fDirectionalFogPower. One definition, two functions: its dynamic initializer 0x1429e3270 and its atexit
// destructor 0x142b75b90.
SettingT<GameSettingCollection> fDirectionalFogPower("fDirectionalFogPower", 8.0f);
}   // namespace f4m_142b75b90

// @f4 0x142b75bc0
// `dynamic atexit destructor for 'fDistanceExteriorReactCombat''
namespace f4m_142b75bd0 {
// src: PC_PDB_2019 0x1429e32e0: fDistanceExteriorReactCombat. One definition, two functions: its dynamic initializer 0x1429e32e0 and its atexit
// destructor 0x142b75bd0.
SettingT<GameSettingCollection> fDistanceExteriorReactCombat("fDistanceExteriorReactCombat", 600.0f);
}   // namespace f4m_142b75bd0

// @f4 0x142b75c00
// `dynamic atexit destructor for 'fDistanceInteriorReactCombat''
namespace f4m_142b75c10 {
// src: PC_PDB_2019 0x1429e3350: fDistanceInteriorReactCombat. One definition, two functions: its dynamic initializer 0x1429e3350 and its atexit
// destructor 0x142b75c10.
SettingT<GameSettingCollection> fDistanceInteriorReactCombat("fDistanceInteriorReactCombat", 300.0f);
}   // namespace f4m_142b75c10

// @f4 0x142b75c40
// `dynamic atexit destructor for 'fDistanceProjectileExplosionDetection''
namespace f4m_142b75c50 {
// src: PC_PDB_2019 0x1429e33c0: fDistanceProjectileExplosionDetection. One definition, two functions: its dynamic initializer 0x1429e33c0 and its atexit
// destructor 0x142b75c50.
SettingT<GameSettingCollection> fDistanceProjectileExplosionDetection("fDistanceProjectileExplosionDetection", 400.0f);
}   // namespace f4m_142b75c50

// @f4 0x142b75c80
// `dynamic atexit destructor for 'fDistanceforAttractionObject''
namespace f4m_142b75c90 {
// src: PC_PDB_2019 0x1429e3430: fDistanceforAttractionObject. One definition, two functions: its dynamic initializer 0x1429e3430 and its atexit
// destructor 0x142b75c90.
SettingT<GameSettingCollection> fDistanceforAttractionObject("fDistanceforAttractionObject", 600.0f);
}   // namespace f4m_142b75c90

// @f4 0x142b75cc0
// `dynamic atexit destructor for 'fDistancetoPlayerforConversations''
namespace f4m_142b75cd0 {
// src: PC_PDB_2019 0x1429e34a0: fDistancetoPlayerforConversations. One definition, two functions: its dynamic initializer 0x1429e34a0 and its atexit
// destructor 0x142b75cd0.
SettingT<GameSettingCollection> fDistancetoPlayerforConversations("fDistancetoPlayerforConversations", 3000.0f);
}   // namespace f4m_142b75cd0

// @f4 0x142b75d00
// `dynamic atexit destructor for 'fDrinkRepeatRate''
namespace f4m_142b75d10 {
// src: PC_PDB_2019 0x1429e3510: fDrinkRepeatRate. One definition, two functions: its dynamic initializer 0x1429e3510 and its atexit
// destructor 0x142b75d10.
SettingT<GameSettingCollection> fDrinkRepeatRate("fDrinkRepeatRate", 1.0f);
}   // namespace f4m_142b75d10

// @f4 0x142b75d40
// `dynamic atexit destructor for 'fDyingTimer''
namespace f4m_142b75d50 {
// src: PC_PDB_2019 0x1429e3580: fDyingTimer. One definition, two functions: its dynamic initializer 0x1429e3580 and its atexit
// destructor 0x142b75d50.
SettingT<GameSettingCollection> fDyingTimer("fDyingTimer", 3.0f);
}   // namespace f4m_142b75d50

// @f4 0x142b75d80
// `dynamic atexit destructor for 'fEssentialDownCombatHealthRegenMult''
namespace f4m_142b75d90 {
// src: PC_PDB_2019 0x1429e35f0: fEssentialDownCombatHealthRegenMult. One definition, two functions: its dynamic initializer 0x1429e35f0 and its atexit
// destructor 0x142b75d90.
SettingT<GameSettingCollection> fEssentialDownCombatHealthRegenMult("fEssentialDownCombatHealthRegenMult", 0.75f);
}   // namespace f4m_142b75d90

// @f4 0x142b75dc0
// `dynamic atexit destructor for 'fEssentialNPCMinimumHealth''
namespace f4m_142b75dd0 {
// src: PC_PDB_2019 0x1429e3660: fEssentialNPCMinimumHealth. One definition, two functions: its dynamic initializer 0x1429e3660 and its atexit
// destructor 0x142b75dd0.
SettingT<GameSettingCollection> fEssentialNPCMinimumHealth("fEssentialNPCMinimumHealth", -30.0f);
}   // namespace f4m_142b75dd0

// @f4 0x142b75e00
// `dynamic atexit destructor for 'fEssentialNonCombatFatigueRate''
namespace f4m_142b75e10 {
// src: PC_PDB_2019 0x1429e36d0: fEssentialNonCombatFatigueRate. One definition, two functions: its dynamic initializer 0x1429e36d0 and its atexit
// destructor 0x142b75e10.
SettingT<GameSettingCollection> fEssentialNonCombatFatigueRate("fEssentialNonCombatFatigueRate", 10.0f);
}   // namespace f4m_142b75e10

// @f4 0x142b75e40
// `dynamic atexit destructor for 'fEssentialNonCombatHealRateBonus''
namespace f4m_142b75e50 {
// src: PC_PDB_2019 0x1429e3740: fEssentialNonCombatHealRateBonus. One definition, two functions: its dynamic initializer 0x1429e3740 and its atexit
// destructor 0x142b75e50.
SettingT<GameSettingCollection> fEssentialNonCombatHealRateBonus("fEssentialNonCombatHealRateBonus", 5.0f);
}   // namespace f4m_142b75e50

// @f4 0x142b75e80
// `dynamic atexit destructor for 'fEssentialNonCombatRadsRate''
namespace f4m_142b75e90 {
// src: PC_PDB_2019 0x1429e37b0: fEssentialNonCombatRadsRate. One definition, two functions: its dynamic initializer 0x1429e37b0 and its atexit
// destructor 0x142b75e90.
SettingT<GameSettingCollection> fEssentialNonCombatRadsRate("fEssentialNonCombatRadsRate", 10.0f);
}   // namespace f4m_142b75e90

// @f4 0x142b75ec0
// `dynamic atexit destructor for 'fEvaluatePackageTimer''
namespace f4m_142b75ed0 {
// src: PC_PDB_2019 0x1429e3820: fEvaluatePackageTimer. One definition, two functions: its dynamic initializer 0x1429e3820 and its atexit
// destructor 0x142b75ed0.
SettingT<GameSettingCollection> fEvaluatePackageTimer("fEvaluatePackageTimer", 15.0f);
}   // namespace f4m_142b75ed0

// @f4 0x142b75f00
// `dynamic atexit destructor for 'fEvaluateProcedureTimer''
namespace f4m_142b75f10 {
// src: PC_PDB_2019 0x1429e3890: fEvaluateProcedureTimer. One definition, two functions: its dynamic initializer 0x1429e3890 and its atexit
// destructor 0x142b75f10.
SettingT<GameSettingCollection> fEvaluateProcedureTimer("fEvaluateProcedureTimer", 3.0f);
}   // namespace f4m_142b75f10

// @f4 0x142b75f40
// `dynamic atexit destructor for 'fFastWalkInterpolationBetweenWalkAndRun''
namespace f4m_142b75f50 {
// src: PC_PDB_2019 0x1429e3900: fFastWalkInterpolationBetweenWalkAndRun. One definition, two functions: its dynamic initializer 0x1429e3900 and its atexit
// destructor 0x142b75f50.
SettingT<GameSettingCollection> fFastWalkInterpolationBetweenWalkAndRun("fFastWalkInterpolationBetweenWalkAndRun", 0.25f);
}   // namespace f4m_142b75f50

// @f4 0x142b75f80
// `dynamic atexit destructor for 'fFatigueAPCurve''
namespace f4m_142b75f90 {
// src: PC_PDB_2019 0x1429e3970: fFatigueAPCurve. One definition, two functions: its dynamic initializer 0x1429e3970 and its atexit
// destructor 0x142b75f90.
SettingT<GameSettingCollection> fFatigueAPCurve("fFatigueAPCurve", 1.0f);
}   // namespace f4m_142b75f90

// @f4 0x142b75fc0
// `dynamic atexit destructor for 'fFatigueAPMin''
namespace f4m_142b75fd0 {
// src: PC_PDB_2019 0x1429e39e0: fFatigueAPMin. One definition, two functions: its dynamic initializer 0x1429e39e0 and its atexit
// destructor 0x142b75fd0.
SettingT<GameSettingCollection> fFatigueAPMin("fFatigueAPMin", 0.0f);
}   // namespace f4m_142b75fd0

// @f4 0x142b76000
// `dynamic atexit destructor for 'fFavorCostActivator''
namespace f4m_142b76010 {
// src: PC_PDB_2019 0x1429e3a50: fFavorCostActivator. One definition, two functions: its dynamic initializer 0x1429e3a50 and its atexit
// destructor 0x142b76010.
SettingT<GameSettingCollection> fFavorCostActivator("fFavorCostActivator", 5.0f);
}   // namespace f4m_142b76010

// @f4 0x142b76040
// `dynamic atexit destructor for 'fFavorCostAttack''
namespace f4m_142b76050 {
// src: PC_PDB_2019 0x1429e3ac0: fFavorCostAttack. One definition, two functions: its dynamic initializer 0x1429e3ac0 and its atexit
// destructor 0x142b76050.
SettingT<GameSettingCollection> fFavorCostAttack("fFavorCostAttack", 50.0f);
}   // namespace f4m_142b76050

// @f4 0x142b76080
// `dynamic atexit destructor for 'fFavorCostAttackCrimeMult''
namespace f4m_142b76090 {
// src: PC_PDB_2019 0x1429e3b30: fFavorCostAttackCrimeMult. One definition, two functions: its dynamic initializer 0x1429e3b30 and its atexit
// destructor 0x142b76090.
SettingT<GameSettingCollection> fFavorCostAttackCrimeMult("fFavorCostAttackCrimeMult", 3.0f);
}   // namespace f4m_142b76090

// @f4 0x142b760c0
// `dynamic atexit destructor for 'fFavorCostLoadDoor''
namespace f4m_142b760d0 {
// src: PC_PDB_2019 0x1429e3ba0: fFavorCostLoadDoor. One definition, two functions: its dynamic initializer 0x1429e3ba0 and its atexit
// destructor 0x142b760d0.
SettingT<GameSettingCollection> fFavorCostLoadDoor("fFavorCostLoadDoor", 10.0f);
}   // namespace f4m_142b760d0

// @f4 0x142b76100
// `dynamic atexit destructor for 'fFavorCostNonLoadDoor''
namespace f4m_142b76110 {
// src: PC_PDB_2019 0x1429e3c10: fFavorCostNonLoadDoor. One definition, two functions: its dynamic initializer 0x1429e3c10 and its atexit
// destructor 0x142b76110.
SettingT<GameSettingCollection> fFavorCostNonLoadDoor("fFavorCostNonLoadDoor", 0.0f);
}   // namespace f4m_142b76110

// @f4 0x142b76140
// `dynamic atexit destructor for 'fFavorCostOwnedDoorMult''
namespace f4m_142b76150 {
// src: PC_PDB_2019 0x1429e3c80: fFavorCostOwnedDoorMult. One definition, two functions: its dynamic initializer 0x1429e3c80 and its atexit
// destructor 0x142b76150.
SettingT<GameSettingCollection> fFavorCostOwnedDoorMult("fFavorCostOwnedDoorMult", 2.0f);
}   // namespace f4m_142b76150

// @f4 0x142b76180
// `dynamic atexit destructor for 'fFavorCostStealContainerCrime''
namespace f4m_142b76190 {
// src: PC_PDB_2019 0x1429e3cf0: fFavorCostStealContainerCrime. One definition, two functions: its dynamic initializer 0x1429e3cf0 and its atexit
// destructor 0x142b76190.
SettingT<GameSettingCollection> fFavorCostStealContainerCrime("fFavorCostStealContainerCrime", 25.0f);
}   // namespace f4m_142b76190

// @f4 0x142b761c0
// `dynamic atexit destructor for 'fFavorCostStealContainerMult''
namespace f4m_142b761d0 {
// src: PC_PDB_2019 0x1429e3d60: fFavorCostStealContainerMult. One definition, two functions: its dynamic initializer 0x1429e3d60 and its atexit
// destructor 0x142b761d0.
SettingT<GameSettingCollection> fFavorCostStealContainerMult("fFavorCostStealContainerMult", 1.0f);
}   // namespace f4m_142b761d0

// @f4 0x142b76200
// `dynamic atexit destructor for 'fFavorCostStealObjectMult''
namespace f4m_142b76210 {
// src: PC_PDB_2019 0x1429e3dd0: fFavorCostStealObjectMult. One definition, two functions: its dynamic initializer 0x1429e3dd0 and its atexit
// destructor 0x142b76210.
SettingT<GameSettingCollection> fFavorCostStealObjectMult("fFavorCostStealObjectMult", 1.0f);
}   // namespace f4m_142b76210

// @f4 0x142b76240
// `dynamic atexit destructor for 'fFavorCostTakeObject''
namespace f4m_142b76250 {
// src: PC_PDB_2019 0x1429e3e40: fFavorCostTakeObject. One definition, two functions: its dynamic initializer 0x1429e3e40 and its atexit
// destructor 0x142b76250.
SettingT<GameSettingCollection> fFavorCostTakeObject("fFavorCostTakeObject", 5.0f);
}   // namespace f4m_142b76250

// @f4 0x142b76280
// `dynamic atexit destructor for 'fFavorCostUnlockContainer''
namespace f4m_142b76290 {
// src: PC_PDB_2019 0x1429e3eb0: fFavorCostUnlockContainer. One definition, two functions: its dynamic initializer 0x1429e3eb0 and its atexit
// destructor 0x142b76290.
SettingT<GameSettingCollection> fFavorCostUnlockContainer("fFavorCostUnlockContainer", 25.0f);
}   // namespace f4m_142b76290

// @f4 0x142b762c0
// `dynamic atexit destructor for 'fFavorCostUnlockDoor''
namespace f4m_142b762d0 {
// src: PC_PDB_2019 0x1429e3f20: fFavorCostUnlockDoor. One definition, two functions: its dynamic initializer 0x1429e3f20 and its atexit
// destructor 0x142b762d0.
SettingT<GameSettingCollection> fFavorCostUnlockDoor("fFavorCostUnlockDoor", 25.0f);
}   // namespace f4m_142b762d0

// @f4 0x142b76300
// `dynamic atexit destructor for 'fFavorEventStopDistance''
namespace f4m_142b76310 {
// src: PC_PDB_2019 0x1429e3f90: fFavorEventStopDistance. One definition, two functions: its dynamic initializer 0x1429e3f90 and its atexit
// destructor 0x142b76310.
SettingT<GameSettingCollection> fFavorEventStopDistance("fFavorEventStopDistance", 650.0f);
}   // namespace f4m_142b76310

// @f4 0x142b76340
// `dynamic atexit destructor for 'fFavorEventTriggerDistance''
namespace f4m_142b76350 {
// src: PC_PDB_2019 0x1429e4000: fFavorEventTriggerDistance. One definition, two functions: its dynamic initializer 0x1429e4000 and its atexit
// destructor 0x142b76350.
SettingT<GameSettingCollection> fFavorEventTriggerDistance("fFavorEventTriggerDistance", 220.0f);
}   // namespace f4m_142b76350

// @f4 0x142b76380
// `dynamic atexit destructor for 'fFavorRequestRadius''
namespace f4m_142b76390 {
// src: PC_PDB_2019 0x1429e4070: fFavorRequestRadius. One definition, two functions: its dynamic initializer 0x1429e4070 and its atexit
// destructor 0x142b76390.
SettingT<GameSettingCollection> fFavorRequestRadius("fFavorRequestRadius", 1000.0f);
}   // namespace f4m_142b76390

// @f4 0x142b763c0
// `dynamic atexit destructor for 'fFavorRequestWaitTimer''
namespace f4m_142b763d0 {
// src: PC_PDB_2019 0x1429e40e0: fFavorRequestWaitTimer. One definition, two functions: its dynamic initializer 0x1429e40e0 and its atexit
// destructor 0x142b763d0.
SettingT<GameSettingCollection> fFavorRequestWaitTimer("fFavorRequestWaitTimer", 20.0f);
}   // namespace f4m_142b763d0

// @f4 0x142b76400
// `dynamic atexit destructor for 'fFleeIsSafeTimer''
namespace f4m_142b76410 {
// src: PC_PDB_2019 0x1429e4150: fFleeIsSafeTimer. One definition, two functions: its dynamic initializer 0x1429e4150 and its atexit
// destructor 0x142b76410.
SettingT<GameSettingCollection> fFleeIsSafeTimer("fFleeIsSafeTimer", 30.0f);
}   // namespace f4m_142b76410

// @f4 0x142b76440
// `dynamic atexit destructor for 'fFlyingActorDefaultTurningSpeed''
namespace f4m_142b76450 {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_InitCollection_2();
void Setting_dtor(Setting* setting);

extern const unsigned char DAT_142c4a918[];  // the setting type's vtable
extern Setting fFlyingActorDefaultTurningSpeed_f;
extern SettingCollection* SettingT_pCollection_2;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void destroy_fFlyingActorDefaultTurningSpeed()
{
    fFlyingActorDefaultTurningSpeed_f.vtable = DAT_142c4a918;
    SettingT_InitCollection_2();
    SettingT_pCollection_2->Remove(&fFlyingActorDefaultTurningSpeed_f);
    Setting_dtor(&fFlyingActorDefaultTurningSpeed_f);
}
}   // namespace f4m_142b76450

// @f4 0x142b76480
// `dynamic atexit destructor for 'fFollowExtraCatchUpSpeedMult''
namespace f4m_142b76490 {
// src: PC_PDB_2019 0x1429e4240: fFollowExtraCatchUpSpeedMult. One definition, two functions: its dynamic initializer 0x1429e4240 and its atexit
// destructor 0x142b76490.
SettingT<GameSettingCollection> fFollowExtraCatchUpSpeedMult("fFollowExtraCatchUpSpeedMult", 0.2f);
}   // namespace f4m_142b76490

// @f4 0x142b764c0
// `dynamic atexit destructor for 'fFollowMatchSpeedZoneWidth''
namespace f4m_142b764d0 {
// src: PC_PDB_2019 0x1429e42b0: fFollowMatchSpeedZoneWidth. One definition, two functions: its dynamic initializer 0x1429e42b0 and its atexit
// destructor 0x142b764d0.
SettingT<GameSettingCollection> fFollowMatchSpeedZoneWidth("fFollowMatchSpeedZoneWidth", 128.0f);
}   // namespace f4m_142b764d0

// @f4 0x142b76500
// `dynamic atexit destructor for 'fFollowMaxRadiusPadding''
namespace f4m_142b76510 {
// src: PC_PDB_2019 0x1429e4320: fFollowMaxRadiusPadding. One definition, two functions: its dynamic initializer 0x1429e4320 and its atexit
// destructor 0x142b76510.
SettingT<GameSettingCollection> fFollowMaxRadiusPadding("fFollowMaxRadiusPadding", 50.0f);
}   // namespace f4m_142b76510

// @f4 0x142b76540
// `dynamic atexit destructor for 'fFollowMinRadiusPadding''
namespace f4m_142b76550 {
// src: PC_PDB_2019 0x1429e4390: fFollowMinRadiusPadding. One definition, two functions: its dynamic initializer 0x1429e4390 and its atexit
// destructor 0x142b76550.
SettingT<GameSettingCollection> fFollowMinRadiusPadding("fFollowMinRadiusPadding", 50.0f);
}   // namespace f4m_142b76550

// @f4 0x142b76580
// `dynamic atexit destructor for 'fFollowRunMaxSpeedupMultiplier''
namespace f4m_142b76590 {
// src: PC_PDB_2019 0x1429e4400: fFollowRunMaxSpeedupMultiplier. One definition, two functions: its dynamic initializer 0x1429e4400 and its atexit
// destructor 0x142b76590.
SettingT<GameSettingCollection> fFollowRunMaxSpeedupMultiplier("fFollowRunMaxSpeedupMultiplier", 1.25f);
}   // namespace f4m_142b76590

// @f4 0x142b765c0
// `dynamic atexit destructor for 'fFollowRunMinSlowdownMultiplier''
namespace f4m_142b765d0 {
// src: PC_PDB_2019 0x1429e4470: fFollowRunMinSlowdownMultiplier. One definition, two functions: its dynamic initializer 0x1429e4470 and its atexit
// destructor 0x142b765d0.
SettingT<GameSettingCollection> fFollowRunMinSlowdownMultiplier("fFollowRunMinSlowdownMultiplier", 0.9f);
}   // namespace f4m_142b765d0

// @f4 0x142b76600
// `dynamic atexit destructor for 'fFollowSlowdownZoneWidth''
namespace f4m_142b76610 {
// src: PC_PDB_2019 0x1429e44e0: fFollowSlowdownZoneWidth. One definition, two functions: its dynamic initializer 0x1429e44e0 and its atexit
// destructor 0x142b76610.
SettingT<GameSettingCollection> fFollowSlowdownZoneWidth("fFollowSlowdownZoneWidth", 150.0f);
}   // namespace f4m_142b76610

// @f4 0x142b76640
// `dynamic atexit destructor for 'fFollowSpaceBetweenFollowers''
namespace f4m_142b76650 {
// src: PC_PDB_2019 0x1429e4550: fFollowSpaceBetweenFollowers. One definition, two functions: its dynamic initializer 0x1429e4550 and its atexit
// destructor 0x142b76650.
SettingT<GameSettingCollection> fFollowSpaceBetweenFollowers("fFollowSpaceBetweenFollowers", 100.0f);
}   // namespace f4m_142b76650

// @f4 0x142b76680
// `dynamic atexit destructor for 'fFollowStartSprintDistance''
namespace f4m_142b76690 {
// src: PC_PDB_2019 0x1429e45c0: fFollowStartSprintDistance. One definition, two functions: its dynamic initializer 0x1429e45c0 and its atexit
// destructor 0x142b76690.
SettingT<GameSettingCollection> fFollowStartSprintDistance("fFollowStartSprintDistance", 500.0f);
}   // namespace f4m_142b76690

// @f4 0x142b766c0
// `dynamic atexit destructor for 'fFollowStopZoneMinMult''
namespace f4m_142b766d0 {
// src: PC_PDB_2019 0x1429e4630: fFollowStopZoneMinMult. One definition, two functions: its dynamic initializer 0x1429e4630 and its atexit
// destructor 0x142b766d0.
SettingT<GameSettingCollection> fFollowStopZoneMinMult("fFollowStopZoneMinMult", 0.5f);
}   // namespace f4m_142b766d0

// @f4 0x142b76700
// `dynamic atexit destructor for 'fFollowWalkMaxPlayerinDialogueDistance''
namespace f4m_142b76710 {
// src: PC_PDB_2019 0x1429e46a0: fFollowWalkMaxPlayerinDialogueDistance. One definition, two functions: its dynamic initializer 0x1429e46a0 and its atexit
// destructor 0x142b76710.
SettingT<GameSettingCollection> fFollowWalkMaxPlayerinDialogueDistance("fFollowWalkMaxPlayerinDialogueDistance", 400.0f);
}   // namespace f4m_142b76710

// @f4 0x142b76740
// `dynamic atexit destructor for 'fFollowWalkMaxSpeedupMultiplier''
namespace f4m_142b76750 {
// src: PC_PDB_2019 0x1429e4710: fFollowWalkMaxSpeedupMultiplier. One definition, two functions: its dynamic initializer 0x1429e4710 and its atexit
// destructor 0x142b76750.
SettingT<GameSettingCollection> fFollowWalkMaxSpeedupMultiplier("fFollowWalkMaxSpeedupMultiplier", 1.5f);
}   // namespace f4m_142b76750

// @f4 0x142b76780
// `dynamic atexit destructor for 'fFollowWalkMinPlayerinDialogueDistance''
namespace f4m_142b76790 {
// src: PC_PDB_2019 0x1429e4780: fFollowWalkMinPlayerinDialogueDistance. One definition, two functions: its dynamic initializer 0x1429e4780 and its atexit
// destructor 0x142b76790.
SettingT<GameSettingCollection> fFollowWalkMinPlayerinDialogueDistance("fFollowWalkMinPlayerinDialogueDistance", 300.0f);
}   // namespace f4m_142b76790

// @f4 0x142b767c0
// `dynamic atexit destructor for 'fFollowWalkMinSlowdownMultiplier''
namespace f4m_142b767d0 {
// src: PC_PDB_2019 0x1429e47f0: fFollowWalkMinSlowdownMultiplier. One definition, two functions: its dynamic initializer 0x1429e47f0 and its atexit
// destructor 0x142b767d0.
SettingT<GameSettingCollection> fFollowWalkMinSlowdownMultiplier("fFollowWalkMinSlowdownMultiplier", 0.75f);
}   // namespace f4m_142b767d0

// @f4 0x142b76800
// `dynamic atexit destructor for 'fFollowWalkZoneMult''
namespace f4m_142b76810 {
// src: PC_PDB_2019 0x1429e4860: fFollowWalkZoneMult. One definition, two functions: its dynamic initializer 0x1429e4860 and its atexit
// destructor 0x142b76810.
SettingT<GameSettingCollection> fFollowWalkZoneMult("fFollowWalkZoneMult", 1.0f);
}   // namespace f4m_142b76810

// @f4 0x142b76840
// `dynamic atexit destructor for 'fFollowerSpacingAtTeleportDoors''
namespace f4m_142b76850 {
// src: PC_PDB_2019 0x1429e48d0: fFollowerSpacingAtTeleportDoors. One definition, two functions: its dynamic initializer 0x1429e48d0 and its atexit
// destructor 0x142b76850.
SettingT<GameSettingCollection> fFollowerSpacingAtTeleportDoors("fFollowerSpacingAtDoors", 200.0f);
}   // namespace f4m_142b76850

// @f4 0x142b76880
// `dynamic atexit destructor for 'fFriendHitTimer''
namespace f4m_142b76890 {
// src: PC_PDB_2019 0x1429e4940: fFriendHitTimer. One definition, two functions: its dynamic initializer 0x1429e4940 and its atexit
// destructor 0x142b76890.
SettingT<GameSettingCollection> fFriendHitTimer("fFriendHitTimer", 10.0f);
}   // namespace f4m_142b76890

// @f4 0x142b768c0
// `dynamic atexit destructor for 'fFriendMinimumLastHitTime''
namespace f4m_142b768d0 {
// src: PC_PDB_2019 0x1429e49b0: fFriendMinimumLastHitTime. One definition, two functions: its dynamic initializer 0x1429e49b0 and its atexit
// destructor 0x142b768d0.
SettingT<GameSettingCollection> fFriendMinimumLastHitTime("fFriendMinimumLastHitTime", 0.5f);
}   // namespace f4m_142b768d0

// @f4 0x142b76900
// `dynamic atexit destructor for 'fFurnitureEntryHolsterDistance''
namespace f4m_142b76910 {
// src: PC_PDB_2019 0x1429e4a20: fFurnitureEntryHolsterDistance. One definition, two functions: its dynamic initializer 0x1429e4a20 and its atexit
// destructor 0x142b76910.
SettingT<GameSettingCollection> fFurnitureEntryHolsterDistance("fFurnitureEntryHolsterDistance", 275.0f);
}   // namespace f4m_142b76910

// @f4 0x142b76940
// `dynamic atexit destructor for 'fFurnitureMarkerAngleTolerance''
namespace f4m_142b76950 {
// src: PC_PDB_2019 0x1429e4a90: fFurnitureMarkerAngleTolerance. One definition, two functions: its dynamic initializer 0x1429e4a90 and its atexit
// destructor 0x142b76950.
SettingT<GameSettingCollection> fFurnitureMarkerAngleTolerance("fFurnitureMarkerAngleTolerance", 1.0f);
}   // namespace f4m_142b76950

// @f4 0x142b76980
// `dynamic atexit destructor for 'fFurnitureScaleAnimDurationNPC''
namespace f4m_142b76990 {
// src: PC_PDB_2019 0x1429e4b00: fFurnitureScaleAnimDurationNPC. One definition, two functions: its dynamic initializer 0x1429e4b00 and its atexit
// destructor 0x142b76990.
SettingT<GameSettingCollection> fFurnitureScaleAnimDurationNPC("fFurnitureScaleAnimDurationNPC", 0.5f);
}   // namespace f4m_142b76990

// @f4 0x142b769c0
// `dynamic atexit destructor for 'fFurnitureScaleAnimDurationPlayer''
namespace f4m_142b769d0 {
// src: PC_PDB_2019 0x1429e4b70: fFurnitureScaleAnimDurationPlayer. One definition, two functions: its dynamic initializer 0x1429e4b70 and its atexit
// destructor 0x142b769d0.
SettingT<GameSettingCollection> fFurnitureScaleAnimDurationPlayer("fFurnitureScaleAnimDurationPlayer", 0.01f);
}   // namespace f4m_142b769d0

// @f4 0x142b76a00
// `dynamic atexit destructor for 'fGuardPackageAttackRadiusMult''
namespace f4m_142b76a10 {
// src: PC_PDB_2019 0x1429e4be0: fGuardPackageAttackRadiusMult. One definition, two functions: its dynamic initializer 0x1429e4be0 and its atexit
// destructor 0x142b76a10.
SettingT<GameSettingCollection> fGuardPackageAttackRadiusMult("fGuardPackageAttackRadiusMult", 0.25f);
}   // namespace f4m_142b76a10

// @f4 0x142b76a40
// `dynamic atexit destructor for 'fGuardWarnApproachDistance''
namespace f4m_142b76a50 {
// src: PC_PDB_2019 0x1429e4c50: fGuardWarnApproachDistance. One definition, two functions: its dynamic initializer 0x1429e4c50 and its atexit
// destructor 0x142b76a50.
SettingT<GameSettingCollection> fGuardWarnApproachDistance("fGuardWarnApproachDistance", 450.0f);
}   // namespace f4m_142b76a50

// @f4 0x142b76a80
// `dynamic atexit destructor for 'fGuardWarnStartApproachDistance''
namespace f4m_142b76a90 {
// src: PC_PDB_2019 0x1429e4cc0: fGuardWarnStartApproachDistance. One definition, two functions: its dynamic initializer 0x1429e4cc0 and its atexit
// destructor 0x142b76a90.
SettingT<GameSettingCollection> fGuardWarnStartApproachDistance("fGuardWarnStartApproachDistance", 950.0f);
}   // namespace f4m_142b76a90

// @f4 0x142b76ac0
// `dynamic atexit destructor for 'fHeadTrackSpeedMax''
namespace f4m_142b76ad0 {
// src: PC_PDB_2019 0x1429e4d30: fHeadTrackSpeedMax. One definition, two functions: its dynamic initializer 0x1429e4d30 and its atexit
// destructor 0x142b76ad0.
SettingT<GameSettingCollection> fHeadTrackSpeedMax("fHeadTrackSpeedMax", 150.0f);
}   // namespace f4m_142b76ad0

// @f4 0x142b76b00
// `dynamic atexit destructor for 'fHeadTrackSpeedMaxAngle''
namespace f4m_142b76b10 {
// src: PC_PDB_2019 0x1429e4da0: fHeadTrackSpeedMaxAngle. One definition, two functions: its dynamic initializer 0x1429e4da0 and its atexit
// destructor 0x142b76b10.
SettingT<GameSettingCollection> fHeadTrackSpeedMaxAngle("fHeadTrackSpeedMaxAngle", 40.0f);
}   // namespace f4m_142b76b10

// @f4 0x142b76b40
// `dynamic atexit destructor for 'fHeadTrackSpeedMin''
namespace f4m_142b76b50 {
// src: PC_PDB_2019 0x1429e4e10: fHeadTrackSpeedMin. One definition, two functions: its dynamic initializer 0x1429e4e10 and its atexit
// destructor 0x142b76b50.
SettingT<GameSettingCollection> fHeadTrackSpeedMin("fHeadTrackSpeedMin", 50.0f);
}   // namespace f4m_142b76b50

// @f4 0x142b76b80
// `dynamic atexit destructor for 'fHeadTrackSpeedMinAngle''
namespace f4m_142b76b90 {
// src: PC_PDB_2019 0x1429e4e80: fHeadTrackSpeedMinAngle. One definition, two functions: its dynamic initializer 0x1429e4e80 and its atexit
// destructor 0x142b76b90.
SettingT<GameSettingCollection> fHeadTrackSpeedMinAngle("fHeadTrackSpeedMinAngle", 5.0f);
}   // namespace f4m_142b76b90

// @f4 0x142b76bc0
// `dynamic atexit destructor for 'fHeadingMarkerAngleTolerance''
namespace f4m_142b76bd0 {
// src: PC_PDB_2019 0x1429e4ef0: fHeadingMarkerAngleTolerance. One definition, two functions: its dynamic initializer 0x1429e4ef0 and its atexit
// destructor 0x142b76bd0.
SettingT<GameSettingCollection> fHeadingMarkerAngleTolerance("fHeadingMarkerAngleTolerance", 5.0f);
}   // namespace f4m_142b76bd0

// @f4 0x142b76c00
// `dynamic atexit destructor for 'fHealthEnduranceMult''
namespace f4m_142b76c10 {
// src: PC_PDB_2019 0x1429e4f60: fHealthEnduranceMult. One definition, two functions: its dynamic initializer 0x1429e4f60 and its atexit
// destructor 0x142b76c10.
SettingT<GameSettingCollection> fHealthEnduranceMult("fHealthEnduranceMult", 0.5f);
}   // namespace f4m_142b76c10

// @f4 0x142b76c40
// `dynamic atexit destructor for 'fHealthEnduranceOffset''
namespace f4m_142b76c50 {
// src: PC_PDB_2019 0x1429e4fd0: fHealthEnduranceOffset. One definition, two functions: its dynamic initializer 0x1429e4fd0 and its atexit
// destructor 0x142b76c50.
SettingT<GameSettingCollection> fHealthEnduranceOffset("fHealthEnduranceOffset", 5.0f);
}   // namespace f4m_142b76c50

// @f4 0x142b76c80
// `dynamic atexit destructor for 'fHealthRegenDelayMax''
namespace f4m_142b76c90 {
// src: PC_PDB_2019 0x1429e5040: fHealthRegenDelayMax. One definition, two functions: its dynamic initializer 0x1429e5040 and its atexit
// destructor 0x142b76c90.
SettingT<GameSettingCollection> fHealthRegenDelayMax("fHealthRegenDelayMax", 5.0f);
}   // namespace f4m_142b76c90

// @f4 0x142b76cc0
// `dynamic atexit destructor for 'fIdleMarkerAngleTolerance''
namespace f4m_142b76cd0 {
// src: PC_PDB_2019 0x1429e50b0: fIdleMarkerAngleTolerance. One definition, two functions: its dynamic initializer 0x1429e50b0 and its atexit
// destructor 0x142b76cd0.
SettingT<GameSettingCollection> fIdleMarkerAngleTolerance("fIdleMarkerAngleTolerance", 1.0f);
}   // namespace f4m_142b76cd0

// @f4 0x142b76d00
// `dynamic atexit destructor for 'fIntimidateConfidenceMultAverage''
namespace f4m_142b76d10 {
// src: PC_PDB_2019 0x1429e5120: fIntimidateConfidenceMultAverage. One definition, two functions: its dynamic initializer 0x1429e5120 and its atexit
// destructor 0x142b76d10.
SettingT<GameSettingCollection> fIntimidateConfidenceMultAverage("fIntimidateConfidenceMultAverage", 1.0f);
}   // namespace f4m_142b76d10

// @f4 0x142b76d40
// `dynamic atexit destructor for 'fIntimidateConfidenceMultBrave''
namespace f4m_142b76d50 {
// src: PC_PDB_2019 0x1429e5190: fIntimidateConfidenceMultBrave. One definition, two functions: its dynamic initializer 0x1429e5190 and its atexit
// destructor 0x142b76d50.
SettingT<GameSettingCollection> fIntimidateConfidenceMultBrave("fIntimidateConfidenceMultBrave", 1.5f);
}   // namespace f4m_142b76d50

// @f4 0x142b76d80
// `dynamic atexit destructor for 'fIntimidateConfidenceMultCautious''
namespace f4m_142b76d90 {
// src: PC_PDB_2019 0x1429e5200: fIntimidateConfidenceMultCautious. One definition, two functions: its dynamic initializer 0x1429e5200 and its atexit
// destructor 0x142b76d90.
SettingT<GameSettingCollection> fIntimidateConfidenceMultCautious("fIntimidateConfidenceMultCautious", 0.5f);
}   // namespace f4m_142b76d90

// @f4 0x142b76dc0
// `dynamic atexit destructor for 'fIntimidateConfidenceMultCowardly''
namespace f4m_142b76dd0 {
// src: PC_PDB_2019 0x1429e5270: fIntimidateConfidenceMultCowardly. One definition, two functions: its dynamic initializer 0x1429e5270 and its atexit
// destructor 0x142b76dd0.
SettingT<GameSettingCollection> fIntimidateConfidenceMultCowardly("fIntimidateConfidenceMultCowardly", 0.0f);
}   // namespace f4m_142b76dd0

// @f4 0x142b76e00
// `dynamic atexit destructor for 'fIntimidateConfidenceMultFoolhardy''
namespace f4m_142b76e10 {
// src: PC_PDB_2019 0x1429e52e0: fIntimidateConfidenceMultFoolhardy. One definition, two functions: its dynamic initializer 0x1429e52e0 and its atexit
// destructor 0x142b76e10.
SettingT<GameSettingCollection> fIntimidateConfidenceMultFoolhardy("fIntimidateConfidenceMultFoolhardy", 100.0f);
}   // namespace f4m_142b76e10

// @f4 0x142b76e40
// `dynamic atexit destructor for 'fIntimidateSpeechcraftCurve''
namespace f4m_142b76e50 {
// src: PC_PDB_2019 0x1429e5350: fIntimidateSpeechcraftCurve. One definition, two functions: its dynamic initializer 0x1429e5350 and its atexit
// destructor 0x142b76e50.
SettingT<GameSettingCollection> fIntimidateSpeechcraftCurve("fIntimidateSpeechcraftCurve", 1.5f);
}   // namespace f4m_142b76e50

// @f4 0x142b76e80
// `dynamic atexit destructor for 'fJogInterpolationBetweenWalkAndRun''
namespace f4m_142b76e90 {
// src: PC_PDB_2019 0x1429e53c0: fJogInterpolationBetweenWalkAndRun. One definition, two functions: its dynamic initializer 0x1429e53c0 and its atexit
// destructor 0x142b76e90.
SettingT<GameSettingCollection> fJogInterpolationBetweenWalkAndRun("fJogInterpolationBetweenWalkAndRun", 0.5f);
}   // namespace f4m_142b76e90

// @f4 0x142b76ec0
// `dynamic atexit destructor for 'fKarmaModKillingEvilActor''
namespace f4m_142b76ed0 {
// src: PC_PDB_2019 0x1429e5430: fKarmaModKillingEvilActor. One definition, two functions: its dynamic initializer 0x1429e5430 and its atexit
// destructor 0x142b76ed0.
SettingT<GameSettingCollection> fKarmaModKillingEvilActor("fKarmaModKillingEvilActor", 1.0f);
}   // namespace f4m_142b76ed0

// @f4 0x142b76f00
// `dynamic atexit destructor for 'fKarmaModMurderingNonEvilCreature''
namespace f4m_142b76f10 {
// src: PC_PDB_2019 0x1429e54a0: fKarmaModMurderingNonEvilCreature. One definition, two functions: its dynamic initializer 0x1429e54a0 and its atexit
// destructor 0x142b76f10.
SettingT<GameSettingCollection> fKarmaModMurderingNonEvilCreature("fKarmaModMurderingNonEvilCreature", -25.0f);
}   // namespace f4m_142b76f10

// @f4 0x142b76f40
// `dynamic atexit destructor for 'fKarmaModMurderingNonEvilNPC''
namespace f4m_142b76f50 {
// src: PC_PDB_2019 0x1429e5510: fKarmaModMurderingNonEvilNPC. One definition, two functions: its dynamic initializer 0x1429e5510 and its atexit
// destructor 0x142b76f50.
SettingT<GameSettingCollection> fKarmaModMurderingNonEvilNPC("fKarmaModMurderingNonEvilNPC", -100.0f);
}   // namespace f4m_142b76f50

// @f4 0x142b76f80
// `dynamic atexit destructor for 'fKarmaModStealing''
namespace f4m_142b76f90 {
// src: PC_PDB_2019 0x1429e5580: fKarmaModStealing. One definition, two functions: its dynamic initializer 0x1429e5580 and its atexit
// destructor 0x142b76f90.
SettingT<GameSettingCollection> fKarmaModStealing("fKarmaModStealing", -5.0f);
}   // namespace f4m_142b76f90

// @f4 0x142b76fc0
// `dynamic atexit destructor for 'fKillWitnessesTimerSetting''
namespace f4m_142b76fd0 {
// src: PC_PDB_2019 0x1429e55f0: fKillWitnessesTimerSetting. One definition, two functions: its dynamic initializer 0x1429e55f0 and its atexit
// destructor 0x142b76fd0.
SettingT<GameSettingCollection> fKillWitnessesTimerSetting("fKillWitnessesTimerSetting", 30.0f);
}   // namespace f4m_142b76fd0

// @f4 0x142b77000
// `dynamic atexit destructor for 'fLightLevelMuzzleFlashRadiusMax''
namespace f4m_142b77010 {
// src: PC_PDB_2019 0x1429e5660: fLightLevelMuzzleFlashRadiusMax. One definition, two functions: its dynamic initializer 0x1429e5660 and its atexit
// destructor 0x142b77010.
SettingT<GameSettingCollection> fLightLevelMuzzleFlashRadiusMax("fLightLevelMuzzleFlashRadiusMax", 512.0f);
}   // namespace f4m_142b77010

// @f4 0x142b77040
// `dynamic atexit destructor for 'fLightLevelMuzzleFlashRadiusMin''
namespace f4m_142b77050 {
// src: PC_PDB_2019 0x1429e56d0: fLightLevelMuzzleFlashRadiusMin. One definition, two functions: its dynamic initializer 0x1429e56d0 and its atexit
// destructor 0x142b77050.
SettingT<GameSettingCollection> fLightLevelMuzzleFlashRadiusMin("fLightLevelMuzzleFlashRadiusMin", 0.0f);
}   // namespace f4m_142b77050

// @f4 0x142b77080
// `dynamic atexit destructor for 'fLightLevelMuzzleFlashRadiusMultMax''
namespace f4m_142b77090 {
// src: PC_PDB_2019 0x1429e5740: fLightLevelMuzzleFlashRadiusMultMax. One definition, two functions: its dynamic initializer 0x1429e5740 and its atexit
// destructor 0x142b77090.
SettingT<GameSettingCollection> fLightLevelMuzzleFlashRadiusMultMax("fLightLevelMuzzleFlashRadiusMultMax", 1.0f);
}   // namespace f4m_142b77090

// @f4 0x142b770c0
// `dynamic atexit destructor for 'fLightLevelMuzzleFlashRadiusMultMin''
namespace f4m_142b770d0 {
// src: PC_PDB_2019 0x1429e57b0: fLightLevelMuzzleFlashRadiusMultMin. One definition, two functions: its dynamic initializer 0x1429e57b0 and its atexit
// destructor 0x142b770d0.
SettingT<GameSettingCollection> fLightLevelMuzzleFlashRadiusMultMin("fLightLevelMuzzleFlashRadiusMultMin", 0.0f);
}   // namespace f4m_142b770d0

// @f4 0x142b77100
// `dynamic atexit destructor for 'fLightLevelMuzzleFlashTimeThreshold''
namespace f4m_142b77110 {
// src: PC_PDB_2019 0x1429e5820: fLightLevelMuzzleFlashTimeThreshold. One definition, two functions: its dynamic initializer 0x1429e5820 and its atexit
// destructor 0x142b77110.
SettingT<GameSettingCollection> fLightLevelMuzzleFlashTimeThreshold("fLightLevelMuzzleFlashTimeThreshold", 1.5f);
}   // namespace f4m_142b77110

// @f4 0x142b77140
// `dynamic atexit destructor for 'fLightRecalcTimer''
namespace f4m_142b77150 {
// src: PC_PDB_2019 0x1429e5890: fLightRecalcTimer. One definition, two functions: its dynamic initializer 0x1429e5890 and its atexit
// destructor 0x142b77150.
SettingT<GameSettingCollection> fLightRecalcTimer("fLightRecalcTimer", 2.0f);
}   // namespace f4m_142b77150

// @f4 0x142b77180
// `dynamic atexit destructor for 'fLightRecalcTimerPlayer''
namespace f4m_142b77190 {
// src: PC_PDB_2019 0x1429e5900: fLightRecalcTimerPlayer. One definition, two functions: its dynamic initializer 0x1429e5900 and its atexit
// destructor 0x142b77190.
SettingT<GameSettingCollection> fLightRecalcTimerPlayer("fLightRecalcTimerPlayer", 0.5f);
}   // namespace f4m_142b77190

// @f4 0x142b771c0
// `dynamic atexit destructor for 'fLockLevelBase''
namespace f4m_142b771d0 {
// src: PC_PDB_2019 0x1429e5970: fLockLevelBase. One definition, two functions: its dynamic initializer 0x1429e5970 and its atexit
// destructor 0x142b771d0.
SettingT<GameSettingCollection> fLockLevelBase("fLockLevelBase", 0.0f);
}   // namespace f4m_142b771d0

// @f4 0x142b77200
// `dynamic atexit destructor for 'fLockLevelMult''
namespace f4m_142b77210 {
// src: PC_PDB_2019 0x1429e59e0: fLockLevelMult. One definition, two functions: its dynamic initializer 0x1429e59e0 and its atexit
// destructor 0x142b77210.
SettingT<GameSettingCollection> fLockLevelMult("fLockLevelMult", -1.0f);
}   // namespace f4m_142b77210

// @f4 0x142b77240
// `dynamic atexit destructor for 'fLockPickBreakBase''
namespace f4m_142b77250 {
// src: PC_PDB_2019 0x1429e5a50: fLockPickBreakBase. One definition, two functions: its dynamic initializer 0x1429e5a50 and its atexit
// destructor 0x142b77250.
SettingT<GameSettingCollection> fLockPickBreakBase("fLockPickBreakBase", 0.05f);
}   // namespace f4m_142b77250

// @f4 0x142b77280
// `dynamic atexit destructor for 'fLockPickBreakMult''
namespace f4m_142b77290 {
// src: PC_PDB_2019 0x1429e5ac0: fLockPickBreakMult. One definition, two functions: its dynamic initializer 0x1429e5ac0 and its atexit
// destructor 0x142b77290.
SettingT<GameSettingCollection> fLockPickBreakMult("fLockPickBreakMult", -0.001f);
}   // namespace f4m_142b77290

// @f4 0x142b772c0
// `dynamic atexit destructor for 'fLockPickQualityBase''
namespace f4m_142b772d0 {
// src: PC_PDB_2019 0x1429e5b30: fLockPickQualityBase. One definition, two functions: its dynamic initializer 0x1429e5b30 and its atexit
// destructor 0x142b772d0.
SettingT<GameSettingCollection> fLockPickQualityBase("fLockPickQualityBase", 1.0f);
}   // namespace f4m_142b772d0

// @f4 0x142b77300
// `dynamic atexit destructor for 'fLockPickQualityMult''
namespace f4m_142b77310 {
// src: PC_PDB_2019 0x1429e5ba0: fLockPickQualityMult. One definition, two functions: its dynamic initializer 0x1429e5ba0 and its atexit
// destructor 0x142b77310.
SettingT<GameSettingCollection> fLockPickQualityMult("fLockPickQualityMult", 0.02f);
}   // namespace f4m_142b77310

// @f4 0x142b77340
// `dynamic atexit destructor for 'fLockTrapGoOffBase''
namespace f4m_142b77350 {
// src: PC_PDB_2019 0x1429e5c10: fLockTrapGoOffBase. One definition, two functions: its dynamic initializer 0x1429e5c10 and its atexit
// destructor 0x142b77350.
SettingT<GameSettingCollection> fLockTrapGoOffBase("fLockTrapGoOffBase", 0.02f);
}   // namespace f4m_142b77350

// @f4 0x142b77380
// `dynamic atexit destructor for 'fLockTrapGoOffMult''
namespace f4m_142b77390 {
// src: PC_PDB_2019 0x1429e5c80: fLockTrapGoOffMult. One definition, two functions: its dynamic initializer 0x1429e5c80 and its atexit
// destructor 0x142b77390.
SettingT<GameSettingCollection> fLockTrapGoOffMult("fLockTrapGoOffMult", -0.002f);
}   // namespace f4m_142b77390

// @f4 0x142b773c0
// `dynamic atexit destructor for 'fMaxFurnitureApproachAngleToMaintainSpeed''
namespace f4m_142b773d0 {
// src: PC_PDB_2019 0x1429e5d10: fMaxFurnitureApproachAngleToMaintainSpeed. One definition, two functions: its dynamic initializer 0x1429e5d10 and its atexit
// destructor 0x142b773d0.
SettingT<GameSettingCollection> fMaxFurnitureApproachAngleToMaintainSpeed("fMaxFurnitureApproachAngleToMaintainSpeed", 0.18f);
}   // namespace f4m_142b773d0

// @f4 0x142b77400
// `dynamic atexit destructor for 'fMaxFurnitureExitAngleToConsiderSmooth''
namespace f4m_142b77410 {
// src: PC_PDB_2019 0x1429e5d80: fMaxFurnitureExitAngleToConsiderSmooth. One definition, two functions: its dynamic initializer 0x1429e5d80 and its atexit
// destructor 0x142b77410.
SettingT<GameSettingCollection> fMaxFurnitureExitAngleToConsiderSmooth("fMaxFurnitureExitAngleToConsiderSmooth", 0.7f);
}   // namespace f4m_142b77410

// @f4 0x142b77440
// `dynamic atexit destructor for 'fMaxSandboxRescanSeconds''
namespace f4m_142b77450 {
// src: PC_PDB_2019 0x1429e5df0: fMaxSandboxRescanSeconds. One definition, two functions: its dynamic initializer 0x1429e5df0 and its atexit
// destructor 0x142b77450.
SettingT<GameSettingCollection> fMaxSandboxRescanSeconds("fMaxSandboxRescanSeconds", 6.0f);
}   // namespace f4m_142b77450

// @f4 0x142b77480
// `dynamic atexit destructor for 'fMinSandboxRescanSeconds''
namespace f4m_142b77490 {
// src: PC_PDB_2019 0x1429e5e60: fMinSandboxRescanSeconds. One definition, two functions: its dynamic initializer 0x1429e5e60 and its atexit
// destructor 0x142b77490.
SettingT<GameSettingCollection> fMinSandboxRescanSeconds("fMinSandboxRescanSeconds", 3.0f);
}   // namespace f4m_142b77490

// @f4 0x142b774c0
// `dynamic atexit destructor for 'fMotionBlurIntensity''
namespace f4m_142b774d0 {
// src: PC_PDB_2019 0x1429e5ed0: fMotionBlurIntensity. One definition, two functions: its dynamic initializer 0x1429e5ed0 and its atexit
// destructor 0x142b774d0.
SettingT<GameSettingCollection> fMotionBlurIntensity("fMotionBlurIntensity", 50.0f);
}   // namespace f4m_142b774d0

// @f4 0x142b77500
// `dynamic atexit destructor for 'fMotionBlurMaxBlur''
namespace f4m_142b77510 {
// src: PC_PDB_2019 0x1429e5f40: fMotionBlurMaxBlur. One definition, two functions: its dynamic initializer 0x1429e5f40 and its atexit
// destructor 0x142b77510.
SettingT<GameSettingCollection> fMotionBlurMaxBlur("fMotionBlurMaxBlur", 0.01f);
}   // namespace f4m_142b77510

// @f4 0x142b77540
// `dynamic atexit destructor for 'fMountedMaxLookingDown''
namespace f4m_142b77550 {
// src: PC_PDB_2019 0x1429e5fb0: fMountedMaxLookingDown. One definition, two functions: its dynamic initializer 0x1429e5fb0 and its atexit
// destructor 0x142b77550.
SettingT<GameSettingCollection> fMountedMaxLookingDown("fMountedMaxLookingDown", 40.0f);
}   // namespace f4m_142b77550

// @f4 0x142b77580
// `dynamic atexit destructor for 'fNormalizedSpeedForPlayerToPathToFurnitureS''
namespace f4m_142b77590 {
// src: PC_PDB_2019 0x1429e6020: fNormalizedSpeedForPlayerToPathToFurnitureS. One definition, two functions: its dynamic initializer 0x1429e6020 and its atexit
// destructor 0x142b77590.
SettingT<GameSettingCollection> fNormalizedSpeedForPlayerToPathToFurnitureS("fNormalizedSpeedForPlayerToPathToFurniture", 1.5f);
}   // namespace f4m_142b77590

// @f4 0x142b775c0
// `dynamic atexit destructor for 'fObjectVisibilityExtentsOffset''
namespace f4m_142b775d0 {
// src: PC_PDB_2019 0x1429e6090: fObjectVisibilityExtentsOffset. One definition, two functions: its dynamic initializer 0x1429e6090 and its atexit
// destructor 0x142b775d0.
SettingT<GameSettingCollection> fObjectVisibilityExtentsOffset("fObjectVisibilityExtentsOffset", 16.0f);
}   // namespace f4m_142b775d0

// @f4 0x142b77600
// `dynamic atexit destructor for 'fObjectWeightPickupDetectionMult''
namespace f4m_142b77610 {
// src: PC_PDB_2019 0x1429e6100: fObjectWeightPickupDetectionMult. One definition, two functions: its dynamic initializer 0x1429e6100 and its atexit
// destructor 0x142b77610.
SettingT<GameSettingCollection> fObjectWeightPickupDetectionMult("fObjectWeightPickupDetectionMult", 1.0f);
}   // namespace f4m_142b77610

// @f4 0x142b77640
// `dynamic atexit destructor for 'fPerceptionMult''
namespace f4m_142b77650 {
// src: PC_PDB_2019 0x1429e6170: fPerceptionMult. One definition, two functions: its dynamic initializer 0x1429e6170 and its atexit
// destructor 0x142b77650.
SettingT<GameSettingCollection> fPerceptionMult("fPerceptionMult", 400.0f);
}   // namespace f4m_142b77650

// @f4 0x142b77680
// `dynamic atexit destructor for 'fPickLevelBase''
namespace f4m_142b77690 {
// src: PC_PDB_2019 0x1429e61e0: fPickLevelBase. One definition, two functions: its dynamic initializer 0x1429e61e0 and its atexit
// destructor 0x142b77690.
SettingT<GameSettingCollection> fPickLevelBase("fPickLevelBase", 0.0f);
}   // namespace f4m_142b77690

// @f4 0x142b776c0
// `dynamic atexit destructor for 'fPickLevelMult''
namespace f4m_142b776d0 {
// src: PC_PDB_2019 0x1429e6250: fPickLevelMult. One definition, two functions: its dynamic initializer 0x1429e6250 and its atexit
// destructor 0x142b776d0.
SettingT<GameSettingCollection> fPickLevelMult("fPickLevelMult", 0.0f);
}   // namespace f4m_142b776d0

// @f4 0x142b77700
// `dynamic atexit destructor for 'fPickNumBase''
namespace f4m_142b77710 {
// src: PC_PDB_2019 0x1429e62c0: fPickNumBase. One definition, two functions: its dynamic initializer 0x1429e62c0 and its atexit
// destructor 0x142b77710.
SettingT<GameSettingCollection> fPickNumBase("fPickNumBase", 1.0f);
}   // namespace f4m_142b77710

// @f4 0x142b77740
// `dynamic atexit destructor for 'fPickNumMult''
namespace f4m_142b77750 {
// src: PC_PDB_2019 0x1429e6330: fPickNumMult. One definition, two functions: its dynamic initializer 0x1429e6330 and its atexit
// destructor 0x142b77750.
SettingT<GameSettingCollection> fPickNumMult("fPickNumMult", 0.1f);
}   // namespace f4m_142b77750

// @f4 0x142b77780
// `dynamic atexit destructor for 'fPickPocketActorSkillBase''
namespace f4m_142b77790 {
// src: PC_PDB_2019 0x1429e63a0: fPickPocketActorSkillBase. One definition, two functions: its dynamic initializer 0x1429e63a0 and its atexit
// destructor 0x142b77790.
SettingT<GameSettingCollection> fPickPocketActorSkillBase("fPickPocketActorSkillBase", 50.0f);
}   // namespace f4m_142b77790

// @f4 0x142b777c0
// `dynamic atexit destructor for 'fPickPocketActorSkillMult''
namespace f4m_142b777d0 {
// src: PC_PDB_2019 0x1429e6410: fPickPocketActorSkillMult. One definition, two functions: its dynamic initializer 0x1429e6410 and its atexit
// destructor 0x142b777d0.
SettingT<GameSettingCollection> fPickPocketActorSkillMult("fPickPocketActorSkillMult", 5.0f);
}   // namespace f4m_142b777d0

// @f4 0x142b77800
// `dynamic atexit destructor for 'fPickPocketAmountBase''
namespace f4m_142b77810 {
// src: PC_PDB_2019 0x1429e6480: fPickPocketAmountBase. One definition, two functions: its dynamic initializer 0x1429e6480 and its atexit
// destructor 0x142b77810.
SettingT<GameSettingCollection> fPickPocketAmountBase("fPickPocketAmountBase", 0.0f);
}   // namespace f4m_142b77810

// @f4 0x142b77840
// `dynamic atexit destructor for 'fPickPocketAmountMult''
namespace f4m_142b77850 {
// src: PC_PDB_2019 0x1429e64f0: fPickPocketAmountMult. One definition, two functions: its dynamic initializer 0x1429e64f0 and its atexit
// destructor 0x142b77850.
SettingT<GameSettingCollection> fPickPocketAmountMult("fPickPocketAmountMult", -0.25f);
}   // namespace f4m_142b77850

// @f4 0x142b77880
// `dynamic atexit destructor for 'fPickPocketDetected''
namespace f4m_142b77890 {
// src: PC_PDB_2019 0x1429e6560: fPickPocketDetected. One definition, two functions: its dynamic initializer 0x1429e6560 and its atexit
// destructor 0x142b77890.
SettingT<GameSettingCollection> fPickPocketDetected("fPickPocketDetected", 25.0f);
}   // namespace f4m_142b77890

// @f4 0x142b778c0
// `dynamic atexit destructor for 'fPickPocketMaxChance''
namespace f4m_142b778d0 {
// src: PC_PDB_2019 0x1429e65d0: fPickPocketMaxChance. One definition, two functions: its dynamic initializer 0x1429e65d0 and its atexit
// destructor 0x142b778d0.
SettingT<GameSettingCollection> fPickPocketMaxChance("fPickPocketMaxChance", 95.0f);
}   // namespace f4m_142b778d0

// @f4 0x142b77900
// `dynamic atexit destructor for 'fPickPocketMinChance''
namespace f4m_142b77910 {
// src: PC_PDB_2019 0x1429e6640: fPickPocketMinChance. One definition, two functions: its dynamic initializer 0x1429e6640 and its atexit
// destructor 0x142b77910.
SettingT<GameSettingCollection> fPickPocketMinChance("fPickPocketMinChance", 5.0f);
}   // namespace f4m_142b77910

// @f4 0x142b77940
// `dynamic atexit destructor for 'fPickPocketPlaceChanceMult''
namespace f4m_142b77950 {
// src: PC_PDB_2019 0x1429e66b0: fPickPocketPlaceChanceMult. One definition, two functions: its dynamic initializer 0x1429e66b0 and its atexit
// destructor 0x142b77950.
SettingT<GameSettingCollection> fPickPocketPlaceChanceMult("fPickPocketPlantChanceMult", 1.0f);
}   // namespace f4m_142b77950

// @f4 0x142b77980
// `dynamic atexit destructor for 'fPickPocketTargetSkillBase''
namespace f4m_142b77990 {
// src: PC_PDB_2019 0x1429e6720: fPickPocketTargetSkillBase. One definition, two functions: its dynamic initializer 0x1429e6720 and its atexit
// destructor 0x142b77990.
SettingT<GameSettingCollection> fPickPocketTargetSkillBase("fPickPocketTargetSkillBase", 0.0f);
}   // namespace f4m_142b77990

// @f4 0x142b779c0
// `dynamic atexit destructor for 'fPickPocketTargetSkillMult''
namespace f4m_142b779d0 {
// src: PC_PDB_2019 0x1429e6790: fPickPocketTargetSkillMult. One definition, two functions: its dynamic initializer 0x1429e6790 and its atexit
// destructor 0x142b779d0.
SettingT<GameSettingCollection> fPickPocketTargetSkillMult("fPickPocketTargetSkillMult", -5.0f);
}   // namespace f4m_142b779d0

// @f4 0x142b77a00
// `dynamic atexit destructor for 'fPickPocketWeightBase''
namespace f4m_142b77a10 {
// src: PC_PDB_2019 0x1429e6800: fPickPocketWeightBase. One definition, two functions: its dynamic initializer 0x1429e6800 and its atexit
// destructor 0x142b77a10.
SettingT<GameSettingCollection> fPickPocketWeightBase("fPickPocketWeightBase", 0.0f);
}   // namespace f4m_142b77a10

// @f4 0x142b77a40
// `dynamic atexit destructor for 'fPickPocketWeightMult''
namespace f4m_142b77a50 {
// src: PC_PDB_2019 0x1429e6870: fPickPocketWeightMult. One definition, two functions: its dynamic initializer 0x1429e6870 and its atexit
// destructor 0x142b77a50.
SettingT<GameSettingCollection> fPickPocketWeightMult("fPickPocketWeightMult", -0.5f);
}   // namespace f4m_142b77a50

// @f4 0x142b77a80
// `dynamic atexit destructor for 'fPickSpring1''
namespace f4m_142b77a90 {
// src: PC_PDB_2019 0x1429e68e0: fPickSpring1. One definition, two functions: its dynamic initializer 0x1429e68e0 and its atexit
// destructor 0x142b77a90.
SettingT<GameSettingCollection> fPickSpring1("fPickSpring1", 5.0f);
}   // namespace f4m_142b77a90

// @f4 0x142b77ac0
// `dynamic atexit destructor for 'fPickSpring2''
namespace f4m_142b77ad0 {
// src: PC_PDB_2019 0x1429e6950: fPickSpring2. One definition, two functions: its dynamic initializer 0x1429e6950 and its atexit
// destructor 0x142b77ad0.
SettingT<GameSettingCollection> fPickSpring2("fPickSpring2", 4.0f);
}   // namespace f4m_142b77ad0

// @f4 0x142b77b00
// `dynamic atexit destructor for 'fPickSpring3''
namespace f4m_142b77b10 {
// src: PC_PDB_2019 0x1429e69c0: fPickSpring3. One definition, two functions: its dynamic initializer 0x1429e69c0 and its atexit
// destructor 0x142b77b10.
SettingT<GameSettingCollection> fPickSpring3("fPickSpring3", 3.0f);
}   // namespace f4m_142b77b10

// @f4 0x142b77b40
// `dynamic atexit destructor for 'fPickSpring4''
namespace f4m_142b77b50 {
// src: PC_PDB_2019 0x1429e6a30: fPickSpring4. One definition, two functions: its dynamic initializer 0x1429e6a30 and its atexit
// destructor 0x142b77b50.
SettingT<GameSettingCollection> fPickSpring4("fPickSpring4", 2.0f);
}   // namespace f4m_142b77b50

// @f4 0x142b77b80
// `dynamic atexit destructor for 'fPickSpring5''
namespace f4m_142b77b90 {
// src: PC_PDB_2019 0x1429e6aa0: fPickSpring5. One definition, two functions: its dynamic initializer 0x1429e6aa0 and its atexit
// destructor 0x142b77b90.
SettingT<GameSettingCollection> fPickSpring5("fPickSpring5", 1.0f);
}   // namespace f4m_142b77b90

// @f4 0x142b77bc0
// `dynamic atexit destructor for 'fPickUpWeaponDelay''
namespace f4m_142b77bd0 {
// src: PC_PDB_2019 0x1429e6b10: fPickUpWeaponDelay. One definition, two functions: its dynamic initializer 0x1429e6b10 and its atexit
// destructor 0x142b77bd0.
SettingT<GameSettingCollection> fPickUpWeaponDelay("fPickUpWeaponDelay", 0.8f);
}   // namespace f4m_142b77bd0

// @f4 0x142b77c00
// `dynamic atexit destructor for 'fPlayerBaseSneakPerkMult''
namespace f4m_142b77c10 {
// src: PC_PDB_2019 0x1429e6b80: fPlayerBaseSneakPerkMult. One definition, two functions: its dynamic initializer 0x1429e6b80 and its atexit
// destructor 0x142b77c10.
SettingT<GameSettingCollection> fPlayerBaseSneakPerkMult("fPlayerBaseSneakPerkMult", 10.0f);
}   // namespace f4m_142b77c10

// @f4 0x142b77c40
// `dynamic atexit destructor for 'fPlayerDeathReloadTime''
namespace f4m_142b77c50 {
// src: PC_PDB_2019 0x1429e6bf0: fPlayerDeathReloadTime. One definition, two functions: its dynamic initializer 0x1429e6bf0 and its atexit
// destructor 0x142b77c50.
SettingT<GameSettingCollection> fPlayerDeathReloadTime("fPlayerDeathReloadTime", 5.0f);
}   // namespace f4m_142b77c50

// @f4 0x142b77c80
// `dynamic atexit destructor for 'fPlayerDetectionSkillMult''
namespace f4m_142b77c90 {
// src: PC_PDB_2019 0x1429e6c60: fPlayerDetectionSkillMult. One definition, two functions: its dynamic initializer 0x1429e6c60 and its atexit
// destructor 0x142b77c90.
SettingT<GameSettingCollection> fPlayerDetectionSkillMult("fPlayerDetectionSkillMult", 0.4f);
}   // namespace f4m_142b77c90

// @f4 0x142b77cc0
// `dynamic atexit destructor for 'fPlayerDetectionSneakBase''
namespace f4m_142b77cd0 {
// src: PC_PDB_2019 0x1429e6cd0: fPlayerDetectionSneakBase. One definition, two functions: its dynamic initializer 0x1429e6cd0 and its atexit
// destructor 0x142b77cd0.
SettingT<GameSettingCollection> fPlayerDetectionSneakBase("fPlayerDetectionSneakBase", 0.0f);
}   // namespace f4m_142b77cd0

// @f4 0x142b77d00
// `dynamic atexit destructor for 'fPlayerDetectionSneakMult''
namespace f4m_142b77d10 {
// src: PC_PDB_2019 0x1429e6d40: fPlayerDetectionSneakMult. One definition, two functions: its dynamic initializer 0x1429e6d40 and its atexit
// destructor 0x142b77d10.
SettingT<GameSettingCollection> fPlayerDetectionSneakMult("fPlayerDetectionSneakMult", 1.0f);
}   // namespace f4m_142b77d10

// @f4 0x142b77d40
// `dynamic atexit destructor for 'fPlayerGreetingSameActorTimer''
namespace f4m_142b77d50 {
// src: PC_PDB_2019 0x1429e6db0: fPlayerGreetingSameActorTimer. One definition, two functions: its dynamic initializer 0x1429e6db0 and its atexit
// destructor 0x142b77d50.
SettingT<GameSettingCollection> fPlayerGreetingSameActorTimer("fPlayerGreetingSameActorTimer", 2.0f);
}   // namespace f4m_142b77d50

// @f4 0x142b77d80
// `dynamic atexit destructor for 'fPlayerMobilityBothLegsCrippledSpeedMult''
namespace f4m_142b77d90 {
// src: PC_PDB_2019 0x1429e6e20: fPlayerMobilityBothLegsCrippledSpeedMult. One definition, two functions: its dynamic initializer 0x1429e6e20 and its atexit
// destructor 0x142b77d90.
SettingT<GameSettingCollection> fPlayerMobilityBothLegsCrippledSpeedMult("fPlayerMobilityBothLegsCrippledSpeedMult", 0.4f);
}   // namespace f4m_142b77d90

// @f4 0x142b77dc0
// `dynamic atexit destructor for 'fPlayerMobilityOneLegCrippledSpeedMult''
namespace f4m_142b77dd0 {
// src: PC_PDB_2019 0x1429e6e90: fPlayerMobilityOneLegCrippledSpeedMult. One definition, two functions: its dynamic initializer 0x1429e6e90 and its atexit
// destructor 0x142b77dd0.
SettingT<GameSettingCollection> fPlayerMobilityOneLegCrippledSpeedMult("fPlayerMobilityOneLegCrippledSpeedMult", 0.5f);
}   // namespace f4m_142b77dd0

// @f4 0x142b77e00
// `dynamic atexit destructor for 'fPlayerTeleportFadeSeconds''
namespace f4m_142b77e10 {
// src: PC_PDB_2019 0x1429e6f00: fPlayerTeleportFadeSeconds. One definition, two functions: its dynamic initializer 0x1429e6f00 and its atexit
// destructor 0x142b77e10.
SettingT<GameSettingCollection> fPlayerTeleportFadeSeconds("fPlayerTeleportFadeSeconds", 0.001f);
}   // namespace f4m_142b77e10

// @f4 0x142b77e40
// `dynamic atexit destructor for 'fRadiationHealthCurve''
namespace f4m_142b77e50 {
// src: PC_PDB_2019 0x1429e6f70: fRadiationHealthCurve. One definition, two functions: its dynamic initializer 0x1429e6f70 and its atexit
// destructor 0x142b77e50.
SettingT<GameSettingCollection> fRadiationHealthCurve("fRadiationHealthCurve", 1.0f);
}   // namespace f4m_142b77e50

// @f4 0x142b77e80
// `dynamic atexit destructor for 'fRadiationHealthMin''
namespace f4m_142b77e90 {
// src: PC_PDB_2019 0x1429e6fe0: fRadiationHealthMin. One definition, two functions: its dynamic initializer 0x1429e6fe0 and its atexit
// destructor 0x142b77e90.
SettingT<GameSettingCollection> fRadiationHealthMin("fRadiationHealthMin", 0.0f);
}   // namespace f4m_142b77e90

// @f4 0x142b77ec0
// `dynamic atexit destructor for 'fRadsRegenDelayMax''
namespace f4m_142b77ed0 {
// src: PC_PDB_2019 0x1429e7050: fRadsRegenDelayMax. One definition, two functions: its dynamic initializer 0x1429e7050 and its atexit
// destructor 0x142b77ed0.
SettingT<GameSettingCollection> fRadsRegenDelayMax("fRadsRegenDelayMax", 5.0f);
}   // namespace f4m_142b77ed0

// @f4 0x142b77f00
// `dynamic atexit destructor for 'fRandomSceneAgainMaxTime''
namespace f4m_142b77f10 {
// src: PC_PDB_2019 0x1429e70c0: fRandomSceneAgainMaxTime. One definition, two functions: its dynamic initializer 0x1429e70c0 and its atexit
// destructor 0x142b77f10.
SettingT<GameSettingCollection> fRandomSceneAgainMaxTime("fRandomSceneAgainMaxTime", 10.0f);
}   // namespace f4m_142b77f10

// @f4 0x142b77f40
// `dynamic atexit destructor for 'fRandomSceneAgainMinTime''
namespace f4m_142b77f50 {
// src: PC_PDB_2019 0x1429e7130: fRandomSceneAgainMinTime. One definition, two functions: its dynamic initializer 0x1429e7130 and its atexit
// destructor 0x142b77f50.
SettingT<GameSettingCollection> fRandomSceneAgainMinTime("fRandomSceneAgainMinTime", 5.0f);
}   // namespace f4m_142b77f50

// @f4 0x142b77f80
// `dynamic atexit destructor for 'fReEquipArmorTime''
namespace f4m_142b77f90 {
// src: PC_PDB_2019 0x1429e71a0: fReEquipArmorTime. One definition, two functions: its dynamic initializer 0x1429e71a0 and its atexit
// destructor 0x142b77f90.
SettingT<GameSettingCollection> fReEquipArmorTime("fReEquipArmorTime", 1.0f);
}   // namespace f4m_142b77f90

// @f4 0x142b77fc0
// `dynamic atexit destructor for 'fRelationshipBase''
namespace f4m_142b77fd0 {
// src: PC_PDB_2019 0x1429e7210: fRelationshipBase. One definition, two functions: its dynamic initializer 0x1429e7210 and its atexit
// destructor 0x142b77fd0.
SettingT<GameSettingCollection> fRelationshipBase("fRelationshipBase", 15.0f);
}   // namespace f4m_142b77fd0

// @f4 0x142b78000
// `dynamic atexit destructor for 'fRelationshipMult''
namespace f4m_142b78010 {
// src: PC_PDB_2019 0x1429e7280: fRelationshipMult. One definition, two functions: its dynamic initializer 0x1429e7280 and its atexit
// destructor 0x142b78010.
SettingT<GameSettingCollection> fRelationshipMult("fRelationshipMult", 0.05f);
}   // namespace f4m_142b78010

// @f4 0x142b78040
// `dynamic atexit destructor for 'fRemoteCombatMissedAttack''
namespace f4m_142b78050 {
// src: PC_PDB_2019 0x1429e72f0: fRemoteCombatMissedAttack. One definition, two functions: its dynamic initializer 0x1429e72f0 and its atexit
// destructor 0x142b78050.
SettingT<GameSettingCollection> fRemoteCombatMissedAttack("fRemoteCombatMissedAttack", 4.0f);
}   // namespace f4m_142b78050

// @f4 0x142b78080
// `dynamic atexit destructor for 'fReservationExpirationSeconds''
namespace f4m_142b78090 {
// src: PC_PDB_2019 0x1429e7360: fReservationExpirationSeconds. One definition, two functions: its dynamic initializer 0x1429e7360 and its atexit
// destructor 0x142b78090.
SettingT<GameSettingCollection> fReservationExpirationSeconds("fReservationExpirationSeconds", 5.0f);
}   // namespace f4m_142b78090

// @f4 0x142b780c0
// `dynamic atexit destructor for 'fResistArrestTimer''
namespace f4m_142b780d0 {
// src: PC_PDB_2019 0x1429e73d0: fResistArrestTimer. One definition, two functions: its dynamic initializer 0x1429e73d0 and its atexit
// destructor 0x142b780d0.
SettingT<GameSettingCollection> fResistArrestTimer("fResistArrestTimer", 300.0f);
}   // namespace f4m_142b780d0

// @f4 0x142b78100
// `dynamic atexit destructor for 'fSandBoxDelayEvalSeconds''
namespace f4m_142b78110 {
// src: PC_PDB_2019 0x1429e7440: fSandBoxDelayEvalSeconds. One definition, two functions: its dynamic initializer 0x1429e7440 and its atexit
// destructor 0x142b78110.
SettingT<GameSettingCollection> fSandBoxDelayEvalSeconds("fSandBoxDelayEvalSeconds", 5.0f);
}   // namespace f4m_142b78110

// @f4 0x142b78140
// `dynamic atexit destructor for 'fSandBoxExtraDialogueRange''
namespace f4m_142b78150 {
// src: PC_PDB_2019 0x1429e74b0: fSandBoxExtraDialogueRange. One definition, two functions: its dynamic initializer 0x1429e74b0 and its atexit
// destructor 0x142b78150.
SettingT<GameSettingCollection> fSandBoxExtraDialogueRange("fSandBoxExtraDialogueRange", 384.0f);
}   // namespace f4m_142b78150

// @f4 0x142b78180
// `dynamic atexit destructor for 'fSandBoxInterMarkerMinDist''
namespace f4m_142b78190 {
// src: PC_PDB_2019 0x1429e7520: fSandBoxInterMarkerMinDist. One definition, two functions: its dynamic initializer 0x1429e7520 and its atexit
// destructor 0x142b78190.
SettingT<GameSettingCollection> fSandBoxInterMarkerMinDist("fSandBoxInterMarkerMinDist", 100.0f);
}   // namespace f4m_142b78190

// @f4 0x142b781c0
// `dynamic atexit destructor for 'fSandBoxRadiusHysteresis''
namespace f4m_142b781d0 {
// src: PC_PDB_2019 0x1429e7590: fSandBoxRadiusHysteresis. One definition, two functions: its dynamic initializer 0x1429e7590 and its atexit
// destructor 0x142b781d0.
SettingT<GameSettingCollection> fSandBoxRadiusHysteresis("fSandBoxRadiusHysteresis", 250.0f);
}   // namespace f4m_142b781d0

// @f4 0x142b78200
// `dynamic atexit destructor for 'fSandBoxSearchRadius''
namespace f4m_142b78210 {
// src: PC_PDB_2019 0x1429e7600: fSandBoxSearchRadius. One definition, two functions: its dynamic initializer 0x1429e7600 and its atexit
// destructor 0x142b78210.
SettingT<GameSettingCollection> fSandBoxSearchRadius("fSandBoxSearchRadius", 6000.0f);
}   // namespace f4m_142b78210

// @f4 0x142b78240
// `dynamic atexit destructor for 'fSandboxBreakfastMax''
namespace f4m_142b78250 {
// src: PC_PDB_2019 0x1429e7670: fSandboxBreakfastMax. One definition, two functions: its dynamic initializer 0x1429e7670 and its atexit
// destructor 0x142b78250.
SettingT<GameSettingCollection> fSandboxBreakfastMax("fSandboxBreakfastMax", 9.0f);
}   // namespace f4m_142b78250

// @f4 0x142b78280
// `dynamic atexit destructor for 'fSandboxBreakfastMin''
namespace f4m_142b78290 {
// src: PC_PDB_2019 0x1429e76e0: fSandboxBreakfastMin. One definition, two functions: its dynamic initializer 0x1429e76e0 and its atexit
// destructor 0x142b78290.
SettingT<GameSettingCollection> fSandboxBreakfastMin("fSandboxBreakfastMin", 6.0f);
}   // namespace f4m_142b78290

// @f4 0x142b782c0
// `dynamic atexit destructor for 'fSandboxCylinderBottom''
namespace f4m_142b782d0 {
// src: PC_PDB_2019 0x1429e7750: fSandboxCylinderBottom. One definition, two functions: its dynamic initializer 0x1429e7750 and its atexit
// destructor 0x142b782d0.
SettingT<GameSettingCollection> fSandboxCylinderBottom("fSandboxCylinderBottom", -50.0f);
}   // namespace f4m_142b782d0

// @f4 0x142b78300
// `dynamic atexit destructor for 'fSandboxCylinderTop''
namespace f4m_142b78310 {
// src: PC_PDB_2019 0x1429e77c0: fSandboxCylinderTop. One definition, two functions: its dynamic initializer 0x1429e77c0 and its atexit
// destructor 0x142b78310.
SettingT<GameSettingCollection> fSandboxCylinderTop("fSandboxCylinderTop", 150.0f);
}   // namespace f4m_142b78310

// @f4 0x142b78340
// `dynamic atexit destructor for 'fSandboxDinnerMax''
namespace f4m_142b78350 {
// src: PC_PDB_2019 0x1429e7830: fSandboxDinnerMax. One definition, two functions: its dynamic initializer 0x1429e7830 and its atexit
// destructor 0x142b78350.
SettingT<GameSettingCollection> fSandboxDinnerMax("fSandboxDinnerMax", 19.0f);
}   // namespace f4m_142b78350

// @f4 0x142b78380
// `dynamic atexit destructor for 'fSandboxDinnerMin''
namespace f4m_142b78390 {
// src: PC_PDB_2019 0x1429e78a0: fSandboxDinnerMin. One definition, two functions: its dynamic initializer 0x1429e78a0 and its atexit
// destructor 0x142b78390.
SettingT<GameSettingCollection> fSandboxDinnerMin("fSandboxDinnerMin", 18.0f);
}   // namespace f4m_142b78390

// @f4 0x142b783c0
// `dynamic atexit destructor for 'fSandboxDurationBase''
namespace f4m_142b783d0 {
// src: PC_PDB_2019 0x1429e7910: fSandboxDurationBase. One definition, two functions: its dynamic initializer 0x1429e7910 and its atexit
// destructor 0x142b783d0.
SettingT<GameSettingCollection> fSandboxDurationBase("fSandboxDurationBase", 0.02f);
}   // namespace f4m_142b783d0

// @f4 0x142b78400
// `dynamic atexit destructor for 'fSandboxDurationMultEatSitting''
namespace f4m_142b78410 {
// src: PC_PDB_2019 0x1429e7980: fSandboxDurationMultEatSitting. One definition, two functions: its dynamic initializer 0x1429e7980 and its atexit
// destructor 0x142b78410.
SettingT<GameSettingCollection> fSandboxDurationMultEatSitting("fSandboxDurationMultEatSitting", 0.75f);
}   // namespace f4m_142b78410

// @f4 0x142b78440
// `dynamic atexit destructor for 'fSandboxDurationMultEatStanding''
namespace f4m_142b78450 {
// src: PC_PDB_2019 0x1429e79f0: fSandboxDurationMultEatStanding. One definition, two functions: its dynamic initializer 0x1429e79f0 and its atexit
// destructor 0x142b78450.
SettingT<GameSettingCollection> fSandboxDurationMultEatStanding("fSandboxDurationMultEatStanding", 0.75f);
}   // namespace f4m_142b78450

// @f4 0x142b78480
// `dynamic atexit destructor for 'fSandboxDurationMultFurniture''
namespace f4m_142b78490 {
// src: PC_PDB_2019 0x1429e7a60: fSandboxDurationMultFurniture. One definition, two functions: its dynamic initializer 0x1429e7a60 and its atexit
// destructor 0x142b78490.
SettingT<GameSettingCollection> fSandboxDurationMultFurniture("fSandboxDurationMultFurniture", 2.0f);
}   // namespace f4m_142b78490

// @f4 0x142b784c0
// `dynamic atexit destructor for 'fSandboxDurationMultIdleMarker''
namespace f4m_142b784d0 {
// src: PC_PDB_2019 0x1429e7ad0: fSandboxDurationMultIdleMarker. One definition, two functions: its dynamic initializer 0x1429e7ad0 and its atexit
// destructor 0x142b784d0.
SettingT<GameSettingCollection> fSandboxDurationMultIdleMarker("fSandboxDurationMultIdleMarker", 1.0f);
}   // namespace f4m_142b784d0

// @f4 0x142b78500
// `dynamic atexit destructor for 'fSandboxDurationMultSitting''
namespace f4m_142b78510 {
// src: PC_PDB_2019 0x1429e7b40: fSandboxDurationMultSitting. One definition, two functions: its dynamic initializer 0x1429e7b40 and its atexit
// destructor 0x142b78510.
SettingT<GameSettingCollection> fSandboxDurationMultSitting("fSandboxDurationMultSitting", 2.0f);
}   // namespace f4m_142b78510

// @f4 0x142b78540
// `dynamic atexit destructor for 'fSandboxDurationMultSleeping''
namespace f4m_142b78550 {
// src: PC_PDB_2019 0x1429e7bb0: fSandboxDurationMultSleeping. One definition, two functions: its dynamic initializer 0x1429e7bb0 and its atexit
// destructor 0x142b78550.
SettingT<GameSettingCollection> fSandboxDurationMultSleeping("fSandboxDurationMultSleeping", 2.0f);
}   // namespace f4m_142b78550

// @f4 0x142b78580
// `dynamic atexit destructor for 'fSandboxDurationMultWandering''
namespace f4m_142b78590 {
// src: PC_PDB_2019 0x1429e7c20: fSandboxDurationMultWandering. One definition, two functions: its dynamic initializer 0x1429e7c20 and its atexit
// destructor 0x142b78590.
SettingT<GameSettingCollection> fSandboxDurationMultWandering("fSandboxDurationMultWandering", 0.5f);
}   // namespace f4m_142b78590

// @f4 0x142b785c0
// `dynamic atexit destructor for 'fSandboxDurationRangeMult''
namespace f4m_142b785d0 {
// src: PC_PDB_2019 0x1429e7c90: fSandboxDurationRangeMult. One definition, two functions: its dynamic initializer 0x1429e7c90 and its atexit
// destructor 0x142b785d0.
SettingT<GameSettingCollection> fSandboxDurationRangeMult("fSandboxDurationRangeMult", 0.25f);
}   // namespace f4m_142b785d0

// @f4 0x142b78600
// `dynamic atexit destructor for 'fSandboxEnergyMult''
namespace f4m_142b78610 {
// src: PC_PDB_2019 0x1429e7d00: fSandboxEnergyMult. One definition, two functions: its dynamic initializer 0x1429e7d00 and its atexit
// destructor 0x142b78610.
SettingT<GameSettingCollection> fSandboxEnergyMult("fSandboxEnergyMult", 0.05f);
}   // namespace f4m_142b78610

// @f4 0x142b78640
// `dynamic atexit destructor for 'fSandboxEnergyMultEatSitting''
namespace f4m_142b78650 {
// src: PC_PDB_2019 0x1429e7d70: fSandboxEnergyMultEatSitting. One definition, two functions: its dynamic initializer 0x1429e7d70 and its atexit
// destructor 0x142b78650.
SettingT<GameSettingCollection> fSandboxEnergyMultEatSitting("fSandboxEnergyMultEatSitting", -0.05f);
}   // namespace f4m_142b78650

// @f4 0x142b78680
// `dynamic atexit destructor for 'fSandboxEnergyMultEatStanding''
namespace f4m_142b78690 {
// src: PC_PDB_2019 0x1429e7de0: fSandboxEnergyMultEatStanding. One definition, two functions: its dynamic initializer 0x1429e7de0 and its atexit
// destructor 0x142b78690.
SettingT<GameSettingCollection> fSandboxEnergyMultEatStanding("fSandboxEnergyMultEatStanding", -0.05f);
}   // namespace f4m_142b78690

// @f4 0x142b786c0
// `dynamic atexit destructor for 'fSandboxEnergyMultFurniture''
namespace f4m_142b786d0 {
// src: PC_PDB_2019 0x1429e7e50: fSandboxEnergyMultFurniture. One definition, two functions: its dynamic initializer 0x1429e7e50 and its atexit
// destructor 0x142b786d0.
SettingT<GameSettingCollection> fSandboxEnergyMultFurniture("fSandboxEnergyMultFurniture", -0.1f);
}   // namespace f4m_142b786d0

// @f4 0x142b78700
// `dynamic atexit destructor for 'fSandboxEnergyMultIdleMarker''
namespace f4m_142b78710 {
// src: PC_PDB_2019 0x1429e7ec0: fSandboxEnergyMultIdleMarker. One definition, two functions: its dynamic initializer 0x1429e7ec0 and its atexit
// destructor 0x142b78710.
SettingT<GameSettingCollection> fSandboxEnergyMultIdleMarker("fSandboxEnergyMultIdleMarker", 0.05f);
}   // namespace f4m_142b78710

// @f4 0x142b78740
// `dynamic atexit destructor for 'fSandboxEnergyMultSitting''
namespace f4m_142b78750 {
// src: PC_PDB_2019 0x1429e7f30: fSandboxEnergyMultSitting. One definition, two functions: its dynamic initializer 0x1429e7f30 and its atexit
// destructor 0x142b78750.
SettingT<GameSettingCollection> fSandboxEnergyMultSitting("fSandboxEnergyMultSitting", -0.1f);
}   // namespace f4m_142b78750

// @f4 0x142b78780
// `dynamic atexit destructor for 'fSandboxEnergyMultSleeping''
namespace f4m_142b78790 {
// src: PC_PDB_2019 0x1429e7fa0: fSandboxEnergyMultSleeping. One definition, two functions: its dynamic initializer 0x1429e7fa0 and its atexit
// destructor 0x142b78790.
SettingT<GameSettingCollection> fSandboxEnergyMultSleeping("fSandboxEnergyMultSleeping", -0.1f);
}   // namespace f4m_142b78790

// @f4 0x142b787c0
// `dynamic atexit destructor for 'fSandboxEnergyMultWandering''
namespace f4m_142b787d0 {
// src: PC_PDB_2019 0x1429e8010: fSandboxEnergyMultWandering. One definition, two functions: its dynamic initializer 0x1429e8010 and its atexit
// destructor 0x142b787d0.
SettingT<GameSettingCollection> fSandboxEnergyMultWandering("fSandboxEnergyMultWandering", 0.2f);
}   // namespace f4m_142b787d0

// @f4 0x142b78800
// `dynamic atexit destructor for 'fSandboxGoalTooCloseToPlayer''
namespace f4m_142b78810 {
// src: PC_PDB_2019 0x1429e8080: fSandboxGoalTooCloseToPlayer. One definition, two functions: its dynamic initializer 0x1429e8080 and its atexit
// destructor 0x142b78810.
SettingT<GameSettingCollection> fSandboxGoalTooCloseToPlayer("fSandboxGoalTooCloseToPlayer", 50.0f);
}   // namespace f4m_142b78810

// @f4 0x142b78840
// `dynamic atexit destructor for 'fSandboxLunchMax''
namespace f4m_142b78850 {
// src: PC_PDB_2019 0x1429e80f0: fSandboxLunchMax. One definition, two functions: its dynamic initializer 0x1429e80f0 and its atexit
// destructor 0x142b78850.
SettingT<GameSettingCollection> fSandboxLunchMax("fSandboxLunchMax", 12.5f);
}   // namespace f4m_142b78850

// @f4 0x142b78880
// `dynamic atexit destructor for 'fSandboxLunchMin''
namespace f4m_142b78890 {
// src: PC_PDB_2019 0x1429e8160: fSandboxLunchMin. One definition, two functions: its dynamic initializer 0x1429e8160 and its atexit
// destructor 0x142b78890.
SettingT<GameSettingCollection> fSandboxLunchMin("fSandboxLunchMin", 11.5f);
}   // namespace f4m_142b78890

// @f4 0x142b788c0
// `dynamic atexit destructor for 'fSandboxMealDurationMax''
namespace f4m_142b788d0 {
// src: PC_PDB_2019 0x1429e81d0: fSandboxMealDurationMax. One definition, two functions: its dynamic initializer 0x1429e81d0 and its atexit
// destructor 0x142b788d0.
SettingT<GameSettingCollection> fSandboxMealDurationMax("fSandboxMealDurationMax", 0.25f);
}   // namespace f4m_142b788d0

// @f4 0x142b78900
// `dynamic atexit destructor for 'fSandboxMealDurationMin''
namespace f4m_142b78910 {
// src: PC_PDB_2019 0x1429e8240: fSandboxMealDurationMin. One definition, two functions: its dynamic initializer 0x1429e8240 and its atexit
// destructor 0x142b78910.
SettingT<GameSettingCollection> fSandboxMealDurationMin("fSandboxMealDurationMin", 0.1f);
}   // namespace f4m_142b78910

// @f4 0x142b78940
// `dynamic atexit destructor for 'fSandboxSleepDurationMax''
namespace f4m_142b78950 {
// src: PC_PDB_2019 0x1429e82b0: fSandboxSleepDurationMax. One definition, two functions: its dynamic initializer 0x1429e82b0 and its atexit
// destructor 0x142b78950.
SettingT<GameSettingCollection> fSandboxSleepDurationMax("fSandboxSleepDurationMax", 10.0f);
}   // namespace f4m_142b78950

// @f4 0x142b78980
// `dynamic atexit destructor for 'fSandboxSleepDurationMin''
namespace f4m_142b78990 {
// src: PC_PDB_2019 0x1429e8320: fSandboxSleepDurationMin. One definition, two functions: its dynamic initializer 0x1429e8320 and its atexit
// destructor 0x142b78990.
SettingT<GameSettingCollection> fSandboxSleepDurationMin("fSandboxSleepDurationMin", 6.0f);
}   // namespace f4m_142b78990

// @f4 0x142b789c0
// `dynamic atexit destructor for 'fSandboxSleepStartMax''
namespace f4m_142b789d0 {
// src: PC_PDB_2019 0x1429e8390: fSandboxSleepStartMax. One definition, two functions: its dynamic initializer 0x1429e8390 and its atexit
// destructor 0x142b789d0.
SettingT<GameSettingCollection> fSandboxSleepStartMax("fSandboxSleepStartMax", 1.0f);
}   // namespace f4m_142b789d0

// @f4 0x142b78a00
// `dynamic atexit destructor for 'fSandboxSleepStartMin''
namespace f4m_142b78a10 {
// src: PC_PDB_2019 0x1429e8400: fSandboxSleepStartMin. One definition, two functions: its dynamic initializer 0x1429e8400 and its atexit
// destructor 0x142b78a10.
SettingT<GameSettingCollection> fSandboxSleepStartMin("fSandboxSleepStartMin", 19.0f);
}   // namespace f4m_142b78a10

// @f4 0x142b78a40
// `dynamic atexit destructor for 'fSceneFillerMaxDistFromPlayer''
namespace f4m_142b78a50 {
// src: PC_PDB_2019 0x1429e8470: fSceneFillerMaxDistFromPlayer. One definition, two functions: its dynamic initializer 0x1429e8470 and its atexit
// destructor 0x142b78a50.
SettingT<GameSettingCollection> fSceneFillerMaxDistFromPlayer("fSceneFillerMaxDistFromPlayer", 1000.0f);
}   // namespace f4m_142b78a50

// @f4 0x142b78a80
// `dynamic atexit destructor for 'fSceneFillerMinDistFromPlayer''
namespace f4m_142b78a90 {
// src: PC_PDB_2019 0x1429e84e0: fSceneFillerMinDistFromPlayer. One definition, two functions: its dynamic initializer 0x1429e84e0 and its atexit
// destructor 0x142b78a90.
SettingT<GameSettingCollection> fSceneFillerMinDistFromPlayer("fSceneFillerMinDistFromPlayer", 100.0f);
}   // namespace f4m_142b78a90

// @f4 0x142b78ac0
// `dynamic atexit destructor for 'fSceneFillerSecondsAfterRepositionBeforeNextReposition''
namespace f4m_142b78ad0 {
// src: PC_PDB_2019 0x1429e8550: fSceneFillerSecondsAfterRepositionBeforeNextReposition. One definition, two functions: its dynamic initializer 0x1429e8550 and its atexit
// destructor 0x142b78ad0.
SettingT<GameSettingCollection> fSceneFillerSecondsAfterRepositionBeforeNextReposition("fSceneFillerSecondsAfterRepositionBeforeNextReposition", 2.0f);
}   // namespace f4m_142b78ad0

// @f4 0x142b78b00
// `dynamic atexit destructor for 'fSceneFillerSecondsOffscreenBeforeReposition''
namespace f4m_142b78b10 {
// src: PC_PDB_2019 0x1429e85c0: fSceneFillerSecondsOffscreenBeforeReposition. One definition, two functions: its dynamic initializer 0x1429e85c0 and its atexit
// destructor 0x142b78b10.
SettingT<GameSettingCollection> fSceneFillerSecondsOffscreenBeforeReposition("fSceneFillerTimeOffscreenBeforeReposition", 4.0f);
}   // namespace f4m_142b78b10

// @f4 0x142b78b40
// `dynamic atexit destructor for 'fSittingMaxLookingDown''
namespace f4m_142b78b50 {
// src: PC_PDB_2019 0x1429e8630: fSittingMaxLookingDown. One definition, two functions: its dynamic initializer 0x1429e8630 and its atexit
// destructor 0x142b78b50.
SettingT<GameSettingCollection> fSittingMaxLookingDown("fSittingMaxLookingDown", 40.0f);
}   // namespace f4m_142b78b50

// @f4 0x142b78b80
// `dynamic atexit destructor for 'fSmallBumpSpeed''
namespace f4m_142b78b90 {
// src: PC_PDB_2019 0x1429e86e0: fSmallBumpSpeed. One definition, two functions: its dynamic initializer 0x1429e86e0 and its atexit
// destructor 0x142b78b90.
SettingT<GameSettingCollection> fSmallBumpSpeed("fSmallBumpSpeed", 300.0f);
}   // namespace f4m_142b78b90

// @f4 0x142b78bc0
// `dynamic atexit destructor for 'fSneakActionMult''
namespace f4m_142b78bd0 {
// src: PC_PDB_2019 0x1429e8750: fSneakActionMult. One definition, two functions: its dynamic initializer 0x1429e8750 and its atexit
// destructor 0x142b78bd0.
SettingT<GameSettingCollection> fSneakActionMult("fSneakActionMult", 1.0f);
}   // namespace f4m_142b78bd0

// @f4 0x142b78c00
// `dynamic atexit destructor for 'fSneakAgilitySkillMax''
namespace f4m_142b78c10 {
// src: PC_PDB_2019 0x1429e87c0: fSneakAgilitySkillMax. One definition, two functions: its dynamic initializer 0x1429e87c0 and its atexit
// destructor 0x142b78c10.
SettingT<GameSettingCollection> fSneakAgilitySkillMax("fSneakAgilitySkillMax", 50.0f);
}   // namespace f4m_142b78c10

// @f4 0x142b78c40
// `dynamic atexit destructor for 'fSneakAgilitySkillMin''
namespace f4m_142b78c50 {
// src: PC_PDB_2019 0x1429e8830: fSneakAgilitySkillMin. One definition, two functions: its dynamic initializer 0x1429e8830 and its atexit
// destructor 0x142b78c50.
SettingT<GameSettingCollection> fSneakAgilitySkillMin("fSneakAgilitySkillMin", 0.0f);
}   // namespace f4m_142b78c50

// @f4 0x142b78c80
// `dynamic atexit destructor for 'fSneakAlertMod''
namespace f4m_142b78c90 {
// src: PC_PDB_2019 0x1429e88a0: fSneakAlertMod. One definition, two functions: its dynamic initializer 0x1429e88a0 and its atexit
// destructor 0x142b78c90.
SettingT<GameSettingCollection> fSneakAlertMod("fSneakAlertMod", 0.0f);
}   // namespace f4m_142b78c90

// @f4 0x142b78cc0
// `dynamic atexit destructor for 'fSneakAmbushNonTargetMod''
namespace f4m_142b78cd0 {
// src: PC_PDB_2019 0x1429e8910: fSneakAmbushNonTargetMod. One definition, two functions: its dynamic initializer 0x1429e8910 and its atexit
// destructor 0x142b78cd0.
SettingT<GameSettingCollection> fSneakAmbushNonTargetMod("fSneakAmbushNonTargetMod", -0.25f);
}   // namespace f4m_142b78cd0

// @f4 0x142b78d00
// `dynamic atexit destructor for 'fSneakAmbushTargetMod''
namespace f4m_142b78d10 {
// src: PC_PDB_2019 0x1429e8980: fSneakAmbushTargetMod. One definition, two functions: its dynamic initializer 0x1429e8980 and its atexit
// destructor 0x142b78d10.
SettingT<GameSettingCollection> fSneakAmbushTargetMod("fSneakAmbushTargetMod", 0.5f);
}   // namespace f4m_142b78d10

// @f4 0x142b78d40
// `dynamic atexit destructor for 'fSneakCombatMod''
namespace f4m_142b78d50 {
// src: PC_PDB_2019 0x1429e89f0: fSneakCombatMod. One definition, two functions: its dynamic initializer 0x1429e89f0 and its atexit
// destructor 0x142b78d50.
SettingT<GameSettingCollection> fSneakCombatMod("fSneakCombatMod", -0.4f);
}   // namespace f4m_142b78d50

// @f4 0x142b78d80
// `dynamic atexit destructor for 'fSneakDetectionSizeLarge''
namespace f4m_142b78d90 {
// src: PC_PDB_2019 0x1429e8a60: fSneakDetectionSizeLarge. One definition, two functions: its dynamic initializer 0x1429e8a60 and its atexit
// destructor 0x142b78d90.
SettingT<GameSettingCollection> fSneakDetectionSizeLarge("fSneakDetectionSizeLarge", 1.5f);
}   // namespace f4m_142b78d90

// @f4 0x142b78dc0
// `dynamic atexit destructor for 'fSneakDetectionSizeNormal''
namespace f4m_142b78dd0 {
// src: PC_PDB_2019 0x1429e8ad0: fSneakDetectionSizeNormal. One definition, two functions: its dynamic initializer 0x1429e8ad0 and its atexit
// destructor 0x142b78dd0.
SettingT<GameSettingCollection> fSneakDetectionSizeNormal("fSneakDetectionSizeNormal", 1.0f);
}   // namespace f4m_142b78dd0

// @f4 0x142b78e00
// `dynamic atexit destructor for 'fSneakDetectionSizeSmall''
namespace f4m_142b78e10 {
// src: PC_PDB_2019 0x1429e8b40: fSneakDetectionSizeSmall. One definition, two functions: its dynamic initializer 0x1429e8b40 and its atexit
// destructor 0x142b78e10.
SettingT<GameSettingCollection> fSneakDetectionSizeSmall("fSneakDetectionSizeSmall", 0.5f);
}   // namespace f4m_142b78e10

// @f4 0x142b78e40
// `dynamic atexit destructor for 'fSneakDetectionSizeVeryLarge''
namespace f4m_142b78e50 {
// src: PC_PDB_2019 0x1429e8bb0: fSneakDetectionSizeVeryLarge. One definition, two functions: its dynamic initializer 0x1429e8bb0 and its atexit
// destructor 0x142b78e50.
SettingT<GameSettingCollection> fSneakDetectionSizeVeryLarge("fSneakDetectionSizeVeryLarge", 2.0f);
}   // namespace f4m_142b78e50

// @f4 0x142b78e80
// `dynamic atexit destructor for 'fSneakDistanceAttenuationExponent''
namespace f4m_142b78e90 {
// src: PC_PDB_2019 0x1429e8c20: fSneakDistanceAttenuationExponent. One definition, two functions: its dynamic initializer 0x1429e8c20 and its atexit
// destructor 0x142b78e90.
SettingT<GameSettingCollection> fSneakDistanceAttenuationExponent("fSneakDistanceAttenuationExponent", 2.0f);
}   // namespace f4m_142b78e90

// @f4 0x142b78ec0
// `dynamic atexit destructor for 'fSneakEquippedWeightBase''
namespace f4m_142b78ed0 {
// src: PC_PDB_2019 0x1429e8c90: fSneakEquippedWeightBase. One definition, two functions: its dynamic initializer 0x1429e8c90 and its atexit
// destructor 0x142b78ed0.
SettingT<GameSettingCollection> fSneakEquippedWeightBase("fSneakEquippedWeightBase", 12.0f);
}   // namespace f4m_142b78ed0

// @f4 0x142b78f00
// `dynamic atexit destructor for 'fSneakEquippedWeightMult''
namespace f4m_142b78f10 {
// src: PC_PDB_2019 0x1429e8d00: fSneakEquippedWeightMult. One definition, two functions: its dynamic initializer 0x1429e8d00 and its atexit
// destructor 0x142b78f10.
SettingT<GameSettingCollection> fSneakEquippedWeightMult("fSneakEquippedWeightMult", 0.5f);
}   // namespace f4m_142b78f10

// @f4 0x142b78f40
// `dynamic atexit destructor for 'fSneakExteriorDistanceMult''
namespace f4m_142b78f50 {
// src: PC_PDB_2019 0x1429e8d70: fSneakExteriorDistanceMult. One definition, two functions: its dynamic initializer 0x1429e8d70 and its atexit
// destructor 0x142b78f50.
SettingT<GameSettingCollection> fSneakExteriorDistanceMult("fSneakExteriorDistanceMult", 1.25f);
}   // namespace f4m_142b78f50

// @f4 0x142b78f80
// `dynamic atexit destructor for 'fSneakFlyingDistanceMult''
namespace f4m_142b78f90 {
// src: PC_PDB_2019 0x1429e8de0: fSneakFlyingDistanceMult. One definition, two functions: its dynamic initializer 0x1429e8de0 and its atexit
// destructor 0x142b78f90.
SettingT<GameSettingCollection> fSneakFlyingDistanceMult("fSneakFlyingDistanceMult", 3.0f);
}   // namespace f4m_142b78f90

// @f4 0x142b78fc0
// `dynamic atexit destructor for 'fSneakLargeActorDistanceMult''
namespace f4m_142b78fd0 {
// src: PC_PDB_2019 0x1429e8e50: fSneakLargeActorDistanceMult. One definition, two functions: its dynamic initializer 0x1429e8e50 and its atexit
// destructor 0x142b78fd0.
SettingT<GameSettingCollection> fSneakLargeActorDistanceMult("fSneakLargeActorDistanceMult", 1.0f);
}   // namespace f4m_142b78fd0

// @f4 0x142b79000
// `dynamic atexit destructor for 'fSneakLightExteriorMult''
namespace f4m_142b79010 {
// src: PC_PDB_2019 0x1429e8ec0: fSneakLightExteriorMult. One definition, two functions: its dynamic initializer 0x1429e8ec0 and its atexit
// destructor 0x142b79010.
SettingT<GameSettingCollection> fSneakLightExteriorMult("fSneakLightExteriorMult", 0.5f);
}   // namespace f4m_142b79010

// @f4 0x142b79040
// `dynamic atexit destructor for 'fSneakLightMoveMult''
namespace f4m_142b79050 {
// src: PC_PDB_2019 0x1429e8f30: fSneakLightMoveMult. One definition, two functions: its dynamic initializer 0x1429e8f30 and its atexit
// destructor 0x142b79050.
SettingT<GameSettingCollection> fSneakLightMoveMult("fSneakLightMoveMult", 0.2f);
}   // namespace f4m_142b79050

// @f4 0x142b79080
// `dynamic atexit destructor for 'fSneakLightMult''
namespace f4m_142b79090 {
// src: PC_PDB_2019 0x1429e8fa0: fSneakLightMult. One definition, two functions: its dynamic initializer 0x1429e8fa0 and its atexit
// destructor 0x142b79090.
SettingT<GameSettingCollection> fSneakLightMult("fSneakLightMult", 0.33f);
}   // namespace f4m_142b79090

// @f4 0x142b790c0
// `dynamic atexit destructor for 'fSneakLightRunMult''
namespace f4m_142b790d0 {
// src: PC_PDB_2019 0x1429e9010: fSneakLightRunMult. One definition, two functions: its dynamic initializer 0x1429e9010 and its atexit
// destructor 0x142b790d0.
SettingT<GameSettingCollection> fSneakLightRunMult("fSneakLightRunMult", 0.4f);
}   // namespace f4m_142b790d0

// @f4 0x142b79100
// `dynamic atexit destructor for 'fSneakMaxDistance''
namespace f4m_142b79110 {
// src: PC_PDB_2019 0x1429e9080: fSneakMaxDistance. One definition, two functions: its dynamic initializer 0x1429e9080 and its atexit
// destructor 0x142b79110.
SettingT<GameSettingCollection> fSneakMaxDistance("fSneakMaxDistance", 4096.0f);
}   // namespace f4m_142b79110

// @f4 0x142b79140
// `dynamic atexit destructor for 'fSneakNoticedMin''
namespace f4m_142b79150 {
// src: PC_PDB_2019 0x1429e90f0: fSneakNoticedMin. One definition, two functions: its dynamic initializer 0x1429e90f0 and its atexit
// destructor 0x142b79150.
SettingT<GameSettingCollection> fSneakNoticedMin("fSneakNoticedMin", 0.0f);
}   // namespace f4m_142b79150

// @f4 0x142b79180
// `dynamic atexit destructor for 'fSneakPerceptionSkillMax''
namespace f4m_142b79190 {
// src: PC_PDB_2019 0x1429e9160: fSneakPerceptionSkillMax. One definition, two functions: its dynamic initializer 0x1429e9160 and its atexit
// destructor 0x142b79190.
SettingT<GameSettingCollection> fSneakPerceptionSkillMax("fSneakPerceptionSkillMax", 90.0f);
}   // namespace f4m_142b79190

// @f4 0x142b791c0
// `dynamic atexit destructor for 'fSneakPerceptionSkillMin''
namespace f4m_142b791d0 {
// src: PC_PDB_2019 0x1429e91d0: fSneakPerceptionSkillMin. One definition, two functions: its dynamic initializer 0x1429e91d0 and its atexit
// destructor 0x142b791d0.
SettingT<GameSettingCollection> fSneakPerceptionSkillMin("fSneakPerceptionSkillMin", 10.0f);
}   // namespace f4m_142b791d0

// @f4 0x142b79200
// `dynamic atexit destructor for 'fSneakRunningMult''
namespace f4m_142b79210 {
// src: PC_PDB_2019 0x1429e9240: fSneakRunningMult. One definition, two functions: its dynamic initializer 0x1429e9240 and its atexit
// destructor 0x142b79210.
SettingT<GameSettingCollection> fSneakRunningMult("fSneakRunningMult", 2.0f);
}   // namespace f4m_142b79210

// @f4 0x142b79240
// `dynamic atexit destructor for 'fSneakSizeBase''
namespace f4m_142b79250 {
// src: PC_PDB_2019 0x1429e92b0: fSneakSizeBase. One definition, two functions: its dynamic initializer 0x1429e92b0 and its atexit
// destructor 0x142b79250.
SettingT<GameSettingCollection> fSneakSizeBase("fSneakSizeBase", 20.0f);
}   // namespace f4m_142b79250

// @f4 0x142b79280
// `dynamic atexit destructor for 'fSneakSkillMovementMult''
namespace f4m_142b79290 {
// src: PC_PDB_2019 0x1429e9320: fSneakSkillMovementMult. One definition, two functions: its dynamic initializer 0x1429e9320 and its atexit
// destructor 0x142b79290.
SettingT<GameSettingCollection> fSneakSkillMovementMult("fSneakSkillMovementMult", 0.25f);
}   // namespace f4m_142b79290

// @f4 0x142b792c0
// `dynamic atexit destructor for 'fSneakSkillMult''
namespace f4m_142b792d0 {
// src: PC_PDB_2019 0x1429e9390: fSneakSkillMult. One definition, two functions: its dynamic initializer 0x1429e9390 and its atexit
// destructor 0x142b792d0.
SettingT<GameSettingCollection> fSneakSkillMult("fSneakSkillMult", 0.5f);
}   // namespace f4m_142b792d0

// @f4 0x142b79300
// `dynamic atexit destructor for 'fSneakSleepBonus''
namespace f4m_142b79310 {
// src: PC_PDB_2019 0x1429e9400: fSneakSleepBonus. One definition, two functions: its dynamic initializer 0x1429e9400 and its atexit
// destructor 0x142b79310.
SettingT<GameSettingCollection> fSneakSleepBonus("fSneakSleepBonus", 0.0f);
}   // namespace f4m_142b79310

// @f4 0x142b79340
// `dynamic atexit destructor for 'fSneakSleepMod''
namespace f4m_142b79350 {
// src: PC_PDB_2019 0x1429e9470: fSneakSleepMod. One definition, two functions: its dynamic initializer 0x1429e9470 and its atexit
// destructor 0x142b79350.
SettingT<GameSettingCollection> fSneakSleepMod("fSneakSleepMod", 0.0f);
}   // namespace f4m_142b79350

// @f4 0x142b79380
// `dynamic atexit destructor for 'fSneakSoundBaseValue''
namespace f4m_142b79390 {
// src: PC_PDB_2019 0x1429e94e0: fSneakSoundBaseValue. One definition, two functions: its dynamic initializer 0x1429e94e0 and its atexit
// destructor 0x142b79390.
SettingT<GameSettingCollection> fSneakSoundBaseValue("fSneakSoundBaseValue", -20.0f);
}   // namespace f4m_142b79390

// @f4 0x142b793c0
// `dynamic atexit destructor for 'fSneakSoundLosMult''
namespace f4m_142b793d0 {
// src: PC_PDB_2019 0x1429e9550: fSneakSoundLosMult. One definition, two functions: its dynamic initializer 0x1429e9550 and its atexit
// destructor 0x142b793d0.
SettingT<GameSettingCollection> fSneakSoundLosMult("fSneakSoundLosMult", 0.3f);
}   // namespace f4m_142b793d0

// @f4 0x142b79400
// `dynamic atexit destructor for 'fSneakSoundRatingMult''
namespace f4m_142b79410 {
// src: PC_PDB_2019 0x1429e95c0: fSneakSoundRatingMult. One definition, two functions: its dynamic initializer 0x1429e95c0 and its atexit
// destructor 0x142b79410.
SettingT<GameSettingCollection> fSneakSoundRatingMult("fSneakSoundRatingMult", 0.025f);
}   // namespace f4m_142b79410

// @f4 0x142b79440
// `dynamic atexit destructor for 'fSneakSoundsMult''
namespace f4m_142b79450 {
// src: PC_PDB_2019 0x1429e9630: fSneakSoundsMult. One definition, two functions: its dynamic initializer 0x1429e9630 and its atexit
// destructor 0x142b79450.
SettingT<GameSettingCollection> fSneakSoundsMult("fSneakSoundsMult", 1.0f);
}   // namespace f4m_142b79450

// @f4 0x142b79480
// `dynamic atexit destructor for 'fSneakStealthBoyMult''
namespace f4m_142b79490 {
// src: PC_PDB_2019 0x1429e96a0: fSneakStealthBoyMult. One definition, two functions: its dynamic initializer 0x1429e96a0 and its atexit
// destructor 0x142b79490.
SettingT<GameSettingCollection> fSneakStealthBoyMult("fSneakStealthBoyMult", 0.0f);
}   // namespace f4m_142b79490

// @f4 0x142b794c0
// `dynamic atexit destructor for 'fSneakTargetObservedDistanceMult''
namespace f4m_142b794d0 {
// src: PC_PDB_2019 0x1429e9710: fSneakTargetObservedDistanceMult. One definition, two functions: its dynamic initializer 0x1429e9710 and its atexit
// destructor 0x142b794d0.
SettingT<GameSettingCollection> fSneakTargetObservedDistanceMult("fSneakTargetObservedDistanceMult", 1.25f);
}   // namespace f4m_142b794d0

// @f4 0x142b79500
// `dynamic atexit destructor for 'fSneakVisualBaseValue''
namespace f4m_142b79510 {
// src: PC_PDB_2019 0x1429e9780: fSneakVisualBaseValue. One definition, two functions: its dynamic initializer 0x1429e9780 and its atexit
// destructor 0x142b79510.
SettingT<GameSettingCollection> fSneakVisualBaseValue("fSneakVisualBaseValue", -20.0f);
}   // namespace f4m_142b79510

// @f4 0x142b79540
// `dynamic atexit destructor for 'fSneakVisualCoverMod''
namespace f4m_142b79550 {
// src: PC_PDB_2019 0x1429e97f0: fSneakVisualCoverMod. One definition, two functions: its dynamic initializer 0x1429e97f0 and its atexit
// destructor 0x142b79550.
SettingT<GameSettingCollection> fSneakVisualCoverMod("fSneakVisualCoverMod", 0.5f);
}   // namespace f4m_142b79550

// @f4 0x142b79580
// `dynamic atexit destructor for 'fSneakVisualMinAngle''
namespace f4m_142b79590 {
// src: PC_PDB_2019 0x1429e9860: fSneakVisualMinAngle. One definition, two functions: its dynamic initializer 0x1429e9860 and its atexit
// destructor 0x142b79590.
SettingT<GameSettingCollection> fSneakVisualMinAngle("fSneakVisualMinAngle", 45.0f);
}   // namespace f4m_142b79590

// @f4 0x142b795c0
// `dynamic atexit destructor for 'fSneakVisualMinDistanceMax''
namespace f4m_142b795d0 {
// src: PC_PDB_2019 0x1429e98d0: fSneakVisualMinDistanceMax. One definition, two functions: its dynamic initializer 0x1429e98d0 and its atexit
// destructor 0x142b795d0.
SettingT<GameSettingCollection> fSneakVisualMinDistanceMax("fSneakVisualMinDistanceMax", 300.0f);
}   // namespace f4m_142b795d0

// @f4 0x142b79600
// `dynamic atexit destructor for 'fSneakVisualMinDistanceMin''
namespace f4m_142b79610 {
// src: PC_PDB_2019 0x1429e9940: fSneakVisualMinDistanceMin. One definition, two functions: its dynamic initializer 0x1429e9940 and its atexit
// destructor 0x142b79610.
SettingT<GameSettingCollection> fSneakVisualMinDistanceMin("fSneakVisualMinDistanceMin", 150.0f);
}   // namespace f4m_142b79610

// @f4 0x142b79640
// `dynamic atexit destructor for 'fSneakVisualMinValue''
namespace f4m_142b79650 {
// src: PC_PDB_2019 0x1429e99b0: fSneakVisualMinValue. One definition, two functions: its dynamic initializer 0x1429e99b0 and its atexit
// destructor 0x142b79650.
SettingT<GameSettingCollection> fSneakVisualMinValue("fSneakVisualMinValue", 25.0f);
}   // namespace f4m_142b79650

// @f4 0x142b79680
// `dynamic atexit destructor for 'fSneakVisualRatingMult''
namespace f4m_142b79690 {
// src: PC_PDB_2019 0x1429e9a20: fSneakVisualRatingMult. One definition, two functions: its dynamic initializer 0x1429e9a20 and its atexit
// destructor 0x142b79690.
SettingT<GameSettingCollection> fSneakVisualRatingMult("fSneakVisualRatingMult", 0.025f);
}   // namespace f4m_142b79690

// @f4 0x142b796c0
// `dynamic atexit destructor for 'fSortActorDistanceListTimer''
namespace f4m_142b796d0 {
// src: PC_PDB_2019 0x1429e9a90: fSortActorDistanceListTimer. One definition, two functions: its dynamic initializer 0x1429e9a90 and its atexit
// destructor 0x142b796d0.
SettingT<GameSettingCollection> fSortActorDistanceListTimer("fSortActorDistanceListTimer", 3.0f);
}   // namespace f4m_142b796d0

// @f4 0x142b79700
// `dynamic atexit destructor for 'fSpeechcraftFavorMax''
namespace f4m_142b79710 {
// src: PC_PDB_2019 0x1429e9b00: fSpeechcraftFavorMax. One definition, two functions: its dynamic initializer 0x1429e9b00 and its atexit
// destructor 0x142b79710.
SettingT<GameSettingCollection> fSpeechcraftFavorMax("fSpeechcraftFavorMax", 1.0f);
}   // namespace f4m_142b79710

// @f4 0x142b79740
// `dynamic atexit destructor for 'fSpeechcraftFavorMin''
namespace f4m_142b79750 {
// src: PC_PDB_2019 0x1429e9b70: fSpeechcraftFavorMin. One definition, two functions: its dynamic initializer 0x1429e9b70 and its atexit
// destructor 0x142b79750.
SettingT<GameSettingCollection> fSpeechcraftFavorMin("fSpeechcraftFavorMin", 0.5f);
}   // namespace f4m_142b79750

// @f4 0x142b79780
// `dynamic atexit destructor for 'fSpellCastingDetectionHitActorMod''
namespace f4m_142b79790 {
// src: PC_PDB_2019 0x1429e9be0: fSpellCastingDetectionHitActorMod. One definition, two functions: its dynamic initializer 0x1429e9be0 and its atexit
// destructor 0x142b79790.
SettingT<GameSettingCollection> fSpellCastingDetectionHitActorMod("fSpellCastingDetectionHitActorMod", 40.0f);
}   // namespace f4m_142b79790

// @f4 0x142b797c0
// `dynamic atexit destructor for 'fSpellCastingDetectionMod''
namespace f4m_142b797d0 {
// src: PC_PDB_2019 0x1429e9c50: fSpellCastingDetectionMod. One definition, two functions: its dynamic initializer 0x1429e9c50 and its atexit
// destructor 0x142b797d0.
SettingT<GameSettingCollection> fSpellCastingDetectionMod("fSpellCastingDetectionMod", 10.0f);
}   // namespace f4m_142b797d0

// @f4 0x142b79800
// `dynamic atexit destructor for 'fStaminaRegenDelayMax''
namespace f4m_142b79810 {
// src: PC_PDB_2019 0x1429e9cc0: fStaminaRegenDelayMax. One definition, two functions: its dynamic initializer 0x1429e9cc0 and its atexit
// destructor 0x142b79810.
SettingT<GameSettingCollection> fStaminaRegenDelayMax("fStaminaRegenDelayMax", 5.0f);
}   // namespace f4m_142b79810

// @f4 0x142b79840
// `dynamic atexit destructor for 'fSummonedCreatureFadeOutSeconds''
namespace f4m_142b79850 {
// src: PC_PDB_2019 0x1429e9d30: fSummonedCreatureFadeOutSeconds. One definition, two functions: its dynamic initializer 0x1429e9d30 and its atexit
// destructor 0x142b79850.
SettingT<GameSettingCollection> fSummonedCreatureFadeOutSeconds("fSummonedCreatureFadeOutSeconds", 3.0f);
}   // namespace f4m_142b79850

// @f4 0x142b79880
// `dynamic atexit destructor for 'fSummonedCreatureMaxFollowDist''
namespace f4m_142b79890 {
// src: PC_PDB_2019 0x1429e9da0: fSummonedCreatureMaxFollowDist. One definition, two functions: its dynamic initializer 0x1429e9da0 and its atexit
// destructor 0x142b79890.
SettingT<GameSettingCollection> fSummonedCreatureMaxFollowDist("fSummonedCreatureMaxFollowDist", 400.0f);
}   // namespace f4m_142b79890

// @f4 0x142b798c0
// `dynamic atexit destructor for 'fSummonedCreatureMinFollowDist''
namespace f4m_142b798d0 {
// src: PC_PDB_2019 0x1429e9e10: fSummonedCreatureMinFollowDist. One definition, two functions: its dynamic initializer 0x1429e9e10 and its atexit
// destructor 0x142b798d0.
SettingT<GameSettingCollection> fSummonedCreatureMinFollowDist("fSummonedCreatureMinFollowDist", 200.0f);
}   // namespace f4m_142b798d0

// @f4 0x142b79900
// `dynamic atexit destructor for 'fTakeBackTimerSetting''
namespace f4m_142b79910 {
// src: PC_PDB_2019 0x1429e9e80: fTakeBackTimerSetting. One definition, two functions: its dynamic initializer 0x1429e9e80 and its atexit
// destructor 0x142b79910.
SettingT<GameSettingCollection> fTakeBackTimerSetting("fTakeBackTimerSetting", 20.0f);
}   // namespace f4m_142b79910

// @f4 0x142b79940
// `dynamic atexit destructor for 'fTeammateAggroOnDistancefromPlayer''
namespace f4m_142b79950 {
// src: PC_PDB_2019 0x1429e9ef0: fTeammateAggroOnDistancefromPlayer. One definition, two functions: its dynamic initializer 0x1429e9ef0 and its atexit
// destructor 0x142b79950.
SettingT<GameSettingCollection> fTeammateAggroOnDistancefromPlayer("fTeammateAggroOnDistancefromPlayer", 4000.0f);
}   // namespace f4m_142b79950

// @f4 0x142b79980
// `dynamic atexit destructor for 'fTeleportDoorActivateDelayTimer''
namespace f4m_142b79990 {
// src: PC_PDB_2019 0x1429e9f60: fTeleportDoorActivateDelayTimer. One definition, two functions: its dynamic initializer 0x1429e9f60 and its atexit
// destructor 0x142b79990.
SettingT<GameSettingCollection> fTeleportDoorActivateDelayTimer("fTeleportDoorActivateDelayTimer", 0.0f);
}   // namespace f4m_142b79990

// @f4 0x142b799c0
// `dynamic atexit destructor for 'fTeleportDoorActivatePlayerBusyTimer''
namespace f4m_142b799d0 {
// src: PC_PDB_2019 0x1429e9fd0: fTeleportDoorActivatePlayerBusyTimer. One definition, two functions: its dynamic initializer 0x1429e9fd0 and its atexit
// destructor 0x142b799d0.
SettingT<GameSettingCollection> fTeleportDoorActivatePlayerBusyTimer("fTeleportDoorActivatePlayerBusyTimer", 7.0f);
}   // namespace f4m_142b799d0

// @f4 0x142b79a00
// `dynamic atexit destructor for 'fTimeBetweenIdleChatter''
namespace f4m_142b79a10 {
// src: PC_PDB_2019 0x1429ea040: fTimeBetweenIdleChatter. One definition, two functions: its dynamic initializer 0x1429ea040 and its atexit
// destructor 0x142b79a10.
SettingT<GameSettingCollection> fTimeBetweenIdleChatter("fTimeBetweenIdleChatter", 4.0f);
}   // namespace f4m_142b79a10

// @f4 0x142b79a40
// `dynamic atexit destructor for 'fTriggerAvoidPlayerDistance''
namespace f4m_142b79a50 {
// src: PC_PDB_2019 0x1429ea0b0: fTriggerAvoidPlayerDistance. One definition, two functions: its dynamic initializer 0x1429ea0b0 and its atexit
// destructor 0x142b79a50.
SettingT<GameSettingCollection> fTriggerAvoidPlayerDistance("fTriggerAvoidPlayerDistance", 400.0f);
}   // namespace f4m_142b79a50

// @f4 0x142b79a80
// `dynamic atexit destructor for 'fVoiceRateBase''
namespace f4m_142b79a90 {
// src: PC_PDB_2019 0x1429ea120: fVoiceRateBase. One definition, two functions: its dynamic initializer 0x1429ea120 and its atexit
// destructor 0x142b79a90.
SettingT<GameSettingCollection> fVoiceRateBase("fVoiceRateBase", 5.0f);
}   // namespace f4m_142b79a90

// @f4 0x142b79ac0
// `dynamic atexit destructor for 'fWarningTimer''
namespace f4m_142b79ad0 {
// src: PC_PDB_2019 0x1429ea190: fWarningTimer. One definition, two functions: its dynamic initializer 0x1429ea190 and its atexit
// destructor 0x142b79ad0.
SettingT<GameSettingCollection> fWarningTimer("fWarningTimer", 5.0f);
}   // namespace f4m_142b79ad0

// @f4 0x142b79b00
// `dynamic atexit destructor for 'fWarningWarnTimer''
namespace f4m_142b79b10 {
// src: PC_PDB_2019 0x1429ea200: fWarningWarnTimer. One definition, two functions: its dynamic initializer 0x1429ea200 and its atexit
// destructor 0x142b79b10.
SettingT<GameSettingCollection> fWarningWarnTimer("fWarningWarnTimer", 1.0f);
}   // namespace f4m_142b79b10

// @f4 0x142b79b40
// `dynamic atexit destructor for 'fWaterKnockdownSizeLarge''
namespace f4m_142b79b50 {
// src: PC_PDB_2019 0x1429ea270: fWaterKnockdownSizeLarge. One definition, two functions: its dynamic initializer 0x1429ea270 and its atexit
// destructor 0x142b79b50.
SettingT<GameSettingCollection> fWaterKnockdownSizeLarge("fWaterKnockdownSizeLarge", 0.75f);
}   // namespace f4m_142b79b50

// @f4 0x142b79b80
// `dynamic atexit destructor for 'fWaterKnockdownSizeNormal''
namespace f4m_142b79b90 {
// src: PC_PDB_2019 0x1429ea2e0: fWaterKnockdownSizeNormal. One definition, two functions: its dynamic initializer 0x1429ea2e0 and its atexit
// destructor 0x142b79b90.
SettingT<GameSettingCollection> fWaterKnockdownSizeNormal("fWaterKnockdownSizeNormal", 0.5f);
}   // namespace f4m_142b79b90

// @f4 0x142b79bc0
// `dynamic atexit destructor for 'fWaterKnockdownSizeSmall''
namespace f4m_142b79bd0 {
// src: PC_PDB_2019 0x1429ea350: fWaterKnockdownSizeSmall. One definition, two functions: its dynamic initializer 0x1429ea350 and its atexit
// destructor 0x142b79bd0.
SettingT<GameSettingCollection> fWaterKnockdownSizeSmall("fWaterKnockdownSizeSmall", 0.25f);
}   // namespace f4m_142b79bd0

// @f4 0x142b79c00
// `dynamic atexit destructor for 'fWaterKnockdownSizeVeryLarge''
namespace f4m_142b79c10 {
// src: PC_PDB_2019 0x1429ea3c0: fWaterKnockdownSizeVeryLarge. One definition, two functions: its dynamic initializer 0x1429ea3c0 and its atexit
// destructor 0x142b79c10.
SettingT<GameSettingCollection> fWaterKnockdownSizeVeryLarge("fWaterKnockdownSizeVeryLarge", 1.0f);
}   // namespace f4m_142b79c10

// @f4 0x142b79c40
// `dynamic atexit destructor for 'fWaterKnockdownVelocity''
namespace f4m_142b79c50 {
// src: PC_PDB_2019 0x1429ea430: fWaterKnockdownVelocity. One definition, two functions: its dynamic initializer 0x1429ea430 and its atexit
// destructor 0x142b79c50.
SettingT<GameSettingCollection> fWaterKnockdownVelocity("fWaterKnockdownVelocity", 10.0f);
}   // namespace f4m_142b79c50

// @f4 0x142b79c80
// `dynamic atexit destructor for 'fXPModBase''
namespace f4m_142b79c90 {
// src: PC_PDB_2019 0x1429ea4a0: fXPModBase. One definition, two functions: its dynamic initializer 0x1429ea4a0 and its atexit
// destructor 0x142b79c90.
SettingT<GameSettingCollection> fXPModBase("fXPModBase", 0.5f);
}   // namespace f4m_142b79c90

// @f4 0x142b79cc0
// `dynamic atexit destructor for 'fXPModMult''
namespace f4m_142b79cd0 {
// src: PC_PDB_2019 0x1429ea510: fXPModMult. One definition, two functions: its dynamic initializer 0x1429ea510 and its atexit
// destructor 0x142b79cd0.
SettingT<GameSettingCollection> fXPModMult("fXPModMult", 0.1f);
}   // namespace f4m_142b79cd0

// @f4 0x142b79d00
// `dynamic atexit destructor for 'iAIMaxSocialDistanceToTriggerEvent''
namespace f4m_142b79d10 {
// src: PC_PDB_2019 0x1429ea580: iAIMaxSocialDistanceToTriggerEvent. One definition, two functions: its dynamic initializer 0x1429ea580 and its atexit
// destructor 0x142b79d10.
SettingT<GameSettingCollection> iAIMaxSocialDistanceToTriggerEvent("iAIMaxSocialDistanceToTriggerEvent", 500);
}   // namespace f4m_142b79d10

// @f4 0x142b79d40
// `dynamic atexit destructor for 'iAINumberActorsComplexScene''
namespace f4m_142b79d50 {
// src: PC_PDB_2019 0x1429ea5e0: iAINumberActorsComplexScene. One definition, two functions: its dynamic initializer 0x1429ea5e0 and its atexit
// destructor 0x142b79d50.
SettingT<GameSettingCollection> iAINumberActorsComplexScene("iAINumberActorsComplexScene", 20);
}   // namespace f4m_142b79d50

// @f4 0x142b79d80
// `dynamic atexit destructor for 'iAINumberDaysToStayAngryforCrime''
namespace f4m_142b79d90 {
// src: PC_PDB_2019 0x1429ea640: iAINumberDaysToStayAngryforCrime. One definition, two functions: its dynamic initializer 0x1429ea640 and its atexit
// destructor 0x142b79d90.
SettingT<GameSettingCollection> iAINumberDaysToStayAngryforCrime("iAINumberDaysToStayAngryforCrime", 1);
}   // namespace f4m_142b79d90

// @f4 0x142b79dc0
// `dynamic atexit destructor for 'iAINumberDaysToStayBribed''
namespace f4m_142b79dd0 {
// src: PC_PDB_2019 0x1429ea6a0: iAINumberDaysToStayBribed. One definition, two functions: its dynamic initializer 0x1429ea6a0 and its atexit
// destructor 0x142b79dd0.
SettingT<GameSettingCollection> iAINumberDaysToStayBribed("iAINumberDaysToStayBribed", 1);
}   // namespace f4m_142b79dd0

// @f4 0x142b79e00
// `dynamic atexit destructor for 'iAINumberDaysToStayIntimidated''
namespace f4m_142b79e10 {
// src: PC_PDB_2019 0x1429ea700: iAINumberDaysToStayIntimidated. One definition, two functions: its dynamic initializer 0x1429ea700 and its atexit
// destructor 0x142b79e10.
SettingT<GameSettingCollection> iAINumberDaysToStayIntimidated("iAINumberDaysToStayIntimidated", 1);
}   // namespace f4m_142b79e10

// @f4 0x142b79e40
// `dynamic atexit destructor for 'iAISocialDistanceToTriggerEvent''
namespace f4m_142b79e50 {
// src: PC_PDB_2019 0x1429ea760: iAISocialDistanceToTriggerEvent. One definition, two functions: its dynamic initializer 0x1429ea760 and its atexit
// destructor 0x142b79e50.
SettingT<GameSettingCollection> iAISocialDistanceToTriggerEvent("iAISocialDistanceToTriggerEvent", 90);
}   // namespace f4m_142b79e50

// @f4 0x142b79e80
// `dynamic atexit destructor for 'iAIVoicefileFadeOut''
namespace f4m_142b79e90 {
// src: PC_PDB_2019 0x1429ea7c0: iAIVoicefileFadeOut. One definition, two functions: its dynamic initializer 0x1429ea7c0 and its atexit
// destructor 0x142b79e90.
SettingT<GameSettingCollection> iAIVoicefileFadeOut("iAIVoicefileFadeOut", 1000);
}   // namespace f4m_142b79e90

// @f4 0x142b79ec0
// `dynamic atexit destructor for 'iActorIntelligenceHigh''
namespace f4m_142b79ed0 {
// src: PC_PDB_2019 0x1429ea820: iActorIntelligenceHigh. One definition, two functions: its dynamic initializer 0x1429ea820 and its atexit
// destructor 0x142b79ed0.
SettingT<GameSettingCollection> iActorIntelligenceHigh("iActorIntelligenceHigh", 7);
}   // namespace f4m_142b79ed0

// @f4 0x142b79f00
// `dynamic atexit destructor for 'iActorIntelligenceModerate''
namespace f4m_142b79f10 {
// src: PC_PDB_2019 0x1429ea880: iActorIntelligenceModerate. One definition, two functions: its dynamic initializer 0x1429ea880 and its atexit
// destructor 0x142b79f10.
SettingT<GameSettingCollection> iActorIntelligenceModerate("iActorIntelligenceModerate", 3);
}   // namespace f4m_142b79f10

// @f4 0x142b79f40
// `dynamic atexit destructor for 'iActorIntelligenceNone''
namespace f4m_142b79f50 {
// src: PC_PDB_2019 0x1429ea8e0: iActorIntelligenceNone. One definition, two functions: its dynamic initializer 0x1429ea8e0 and its atexit
// destructor 0x142b79f50.
SettingT<GameSettingCollection> iActorIntelligenceNone("iActorIntelligenceNone", 0);
}   // namespace f4m_142b79f50

// @f4 0x142b79f80
// `dynamic atexit destructor for 'iActorIntelligenceNormal''
namespace f4m_142b79f90 {
// src: PC_PDB_2019 0x1429ea940: iActorIntelligenceNormal. One definition, two functions: its dynamic initializer 0x1429ea940 and its atexit
// destructor 0x142b79f90.
SettingT<GameSettingCollection> iActorIntelligenceNormal("iActorIntelligenceNormal", 5);
}   // namespace f4m_142b79f90

// @f4 0x142b79fc0
// `dynamic atexit destructor for 'iActorKeepTurnDegree''
namespace f4m_142b79fd0 {
// src: PC_PDB_2019 0x1429ea9a0: iActorKeepTurnDegree. One definition, two functions: its dynamic initializer 0x1429ea9a0 and its atexit
// destructor 0x142b79fd0.
SettingT<GameSettingCollection> iActorKeepTurnDegree("iActorKeepTurnDegree", 10);
}   // namespace f4m_142b79fd0

// @f4 0x142b7a000
// `dynamic atexit destructor for 'iActorTorsoMaxRotation''
namespace f4m_142b7a010 {
// src: PC_PDB_2019 0x1429eaa00: iActorTorsoMaxRotation. One definition, two functions: its dynamic initializer 0x1429eaa00 and its atexit
// destructor 0x142b7a010.
SettingT<GameSettingCollection> iActorTorsoMaxRotation("iActorTorsoMaxRotation", 45);
}   // namespace f4m_142b7a010

// @f4 0x142b7a040
// `dynamic atexit destructor for 'iAlertAgressionMin''
namespace f4m_142b7a050 {
// src: PC_PDB_2019 0x1429eaa60: iAlertAgressionMin. One definition, two functions: its dynamic initializer 0x1429eaa60 and its atexit
// destructor 0x142b7a050.
SettingT<GameSettingCollection> iAlertAgressionMin("iAlertAgressionMin", 50);
}   // namespace f4m_142b7a050

// @f4 0x142b7a080
// `dynamic atexit destructor for 'iAllyHitCombatAllowed''
namespace f4m_142b7a090 {
// src: PC_PDB_2019 0x1429eaac0: iAllyHitCombatAllowed. One definition, two functions: its dynamic initializer 0x1429eaac0 and its atexit
// destructor 0x142b7a090.
SettingT<GameSettingCollection> iAllyHitCombatAllowed("iAllyHitCombatAllowed", 1000);
}   // namespace f4m_142b7a090

// @f4 0x142b7a0c0
// `dynamic atexit destructor for 'iAllyHitNonCombatAllowed''
namespace f4m_142b7a0d0 {
// src: PC_PDB_2019 0x1429eab20: iAllyHitNonCombatAllowed. One definition, two functions: its dynamic initializer 0x1429eab20 and its atexit
// destructor 0x142b7a0d0.
SettingT<GameSettingCollection> iAllyHitNonCombatAllowed("iAllyHitNonCombatAllowed", 3);
}   // namespace f4m_142b7a0d0

// @f4 0x142b7a100
// `dynamic atexit destructor for 'iArrestOnSightNonViolent''
namespace f4m_142b7a110 {
// src: PC_PDB_2019 0x1429eab80: iArrestOnSightNonViolent. One definition, two functions: its dynamic initializer 0x1429eab80 and its atexit
// destructor 0x142b7a110.
SettingT<GameSettingCollection> iArrestOnSightNonViolent("iArrestOnSightNonViolent", 1000);
}   // namespace f4m_142b7a110

// @f4 0x142b7a140
// `dynamic atexit destructor for 'iArrestOnSightViolent''
namespace f4m_142b7a150 {
// src: PC_PDB_2019 0x1429eabe0: iArrestOnSightViolent. One definition, two functions: its dynamic initializer 0x1429eabe0 and its atexit
// destructor 0x142b7a150.
SettingT<GameSettingCollection> iArrestOnSightViolent("iArrestOnSightViolent", 999);
}   // namespace f4m_142b7a150

// @f4 0x142b7a180
// `dynamic atexit destructor for 'iAttackOnSightNonViolent''
namespace f4m_142b7a190 {
// src: PC_PDB_2019 0x1429eac40: iAttackOnSightNonViolent. One definition, two functions: its dynamic initializer 0x1429eac40 and its atexit
// destructor 0x142b7a190.
SettingT<GameSettingCollection> iAttackOnSightNonViolent("iAttackOnSightNonViolent", 0);
}   // namespace f4m_142b7a190

// @f4 0x142b7a1c0
// `dynamic atexit destructor for 'iAttackOnSightViolent''
namespace f4m_142b7a1d0 {
// src: PC_PDB_2019 0x1429eaca0: iAttackOnSightViolent. One definition, two functions: its dynamic initializer 0x1429eaca0 and its atexit
// destructor 0x142b7a1d0.
SettingT<GameSettingCollection> iAttackOnSightViolent("iAttackOnSightViolent", 2999);
}   // namespace f4m_142b7a1d0

// @f4 0x142b7a200
// `dynamic atexit destructor for 'iBoneLODDistMult''
namespace f4m_142b7a210 {
// src: PC_PDB_2019 0x1429ead00: iBoneLODDistMult. One definition, two functions: its dynamic initializer 0x1429ead00 and its atexit
// destructor 0x142b7a210.
SettingT<GameSettingCollection> iBoneLODDistMult("iBoneLODDistMult", 1000);
}   // namespace f4m_142b7a210

// @f4 0x142b7a240
// `dynamic atexit destructor for 'iCombatCurrentTargetBonus''
namespace f4m_142b7a250 {
// src: PC_PDB_2019 0x1429ead60: iCombatCurrentTargetBonus. One definition, two functions: its dynamic initializer 0x1429ead60 and its atexit
// destructor 0x142b7a250.
SettingT<GameSettingCollection> iCombatCurrentTargetBonus("iCurrentTargetBonus", 50);
}   // namespace f4m_142b7a250

// @f4 0x142b7a280
// `dynamic atexit destructor for 'iCrimeAlarmLowRecDistance''
namespace f4m_142b7a290 {
// src: PC_PDB_2019 0x1429eadc0: iCrimeAlarmLowRecDistance. One definition, two functions: its dynamic initializer 0x1429eadc0 and its atexit
// destructor 0x142b7a290.
SettingT<GameSettingCollection> iCrimeAlarmLowRecDistance("iCrimeAlarmLowRecDistance", 2000);
}   // namespace f4m_142b7a290

// @f4 0x142b7a2c0
// `dynamic atexit destructor for 'iCrimeAlarmRecDistance''
namespace f4m_142b7a2d0 {
// src: PC_PDB_2019 0x1429eae20: iCrimeAlarmRecDistance. One definition, two functions: its dynamic initializer 0x1429eae20 and its atexit
// destructor 0x142b7a2d0.
SettingT<GameSettingCollection> iCrimeAlarmRecDistance("iCrimeAlarmRecDistance", 4000);
}   // namespace f4m_142b7a2d0

// @f4 0x142b7a300
// `dynamic atexit destructor for 'iCrimeCommentNumber''
namespace f4m_142b7a310 {
// src: PC_PDB_2019 0x1429eae80: iCrimeCommentNumber. One definition, two functions: its dynamic initializer 0x1429eae80 and its atexit
// destructor 0x142b7a310.
SettingT<GameSettingCollection> iCrimeCommentNumber("iCrimeCommentNumber", 2);
}   // namespace f4m_142b7a310

// @f4 0x142b7a340
// `dynamic atexit destructor for 'iCrimeEnemyCoolDownTimer''
namespace f4m_142b7a350 {
// src: PC_PDB_2019 0x1429eaee0: iCrimeEnemyCoolDownTimer. One definition, two functions: its dynamic initializer 0x1429eaee0 and its atexit
// destructor 0x142b7a350.
SettingT<GameSettingCollection> iCrimeEnemyCoolDownTimer("iCrimeEnemyCoolDownTimer", 24);
}   // namespace f4m_142b7a350

// @f4 0x142b7a380
// `dynamic atexit destructor for 'iCrimeFavorBaseValue''
namespace f4m_142b7a390 {
// src: PC_PDB_2019 0x1429eaf40: iCrimeFavorBaseValue. One definition, two functions: its dynamic initializer 0x1429eaf40 and its atexit
// destructor 0x142b7a390.
SettingT<GameSettingCollection> iCrimeFavorBaseValue("iCrimeFavorBaseValue", 0);
}   // namespace f4m_142b7a390

// @f4 0x142b7a3c0
// `dynamic atexit destructor for 'iCrimeRegardBaseValue''
namespace f4m_142b7a3d0 {
// src: PC_PDB_2019 0x1429eafa0: iCrimeRegardBaseValue. One definition, two functions: its dynamic initializer 0x1429eafa0 and its atexit
// destructor 0x142b7a3d0.
SettingT<GameSettingCollection> iCrimeRegardBaseValue("iCrimeRegardBaseValue", 0);
}   // namespace f4m_142b7a3d0

// @f4 0x142b7a400
// `dynamic atexit destructor for 'iCrimeStealDontCareValue''
namespace f4m_142b7a410 {
// src: PC_PDB_2019 0x1429eb000: iCrimeStealDontCareValue. One definition, two functions: its dynamic initializer 0x1429eb000 and its atexit
// destructor 0x142b7a410.
SettingT<GameSettingCollection> iCrimeStealDontCareValue("iCrimeStealDontCareValue", 3);
}   // namespace f4m_142b7a410

// @f4 0x142b7a440
// `dynamic atexit destructor for 'iDetectEventLightLevelExterior''
namespace f4m_142b7a450 {
// src: PC_PDB_2019 0x1429eb060: iDetectEventLightLevelExterior. One definition, two functions: its dynamic initializer 0x1429eb060 and its atexit
// destructor 0x142b7a450.
SettingT<GameSettingCollection> iDetectEventLightLevelExterior("iDetectEventLightLevelExterior", 100);
}   // namespace f4m_142b7a450

// @f4 0x142b7a480
// `dynamic atexit destructor for 'iDetectEventLightLevelInterior''
namespace f4m_142b7a490 {
// src: PC_PDB_2019 0x1429eb0c0: iDetectEventLightLevelInterior. One definition, two functions: its dynamic initializer 0x1429eb0c0 and its atexit
// destructor 0x142b7a490.
SettingT<GameSettingCollection> iDetectEventLightLevelInterior("iDetectEventLightLevelInterior", 100);
}   // namespace f4m_142b7a490

// @f4 0x142b7a4c0
// `dynamic atexit destructor for 'iDetectionObjectVisibilityMax''
namespace f4m_142b7a4d0 {
// src: PC_PDB_2019 0x1429eb120: iDetectionObjectVisibilityMax. One definition, two functions: its dynamic initializer 0x1429eb120 and its atexit
// destructor 0x142b7a4d0.
SettingT<GameSettingCollection> iDetectionObjectVisibilityMax("iDetectionObjectVisibilityMax", 3);
}   // namespace f4m_142b7a4d0

// @f4 0x142b7a500
// `dynamic atexit destructor for 'iDispKaramMax''
namespace f4m_142b7a510 {
// src: PC_PDB_2019 0x1429eb180: iDispKaramMax. One definition, two functions: its dynamic initializer 0x1429eb180 and its atexit
// destructor 0x142b7a510.
SettingT<GameSettingCollection> iDispKaramMax("iDispKaramMax", 20);
}   // namespace f4m_142b7a510

// @f4 0x142b7a540
// `dynamic atexit destructor for 'iDistancetoAttackedTarget''
namespace f4m_142b7a550 {
// src: PC_PDB_2019 0x1429eb1e0: iDistancetoAttackedTarget. One definition, two functions: its dynamic initializer 0x1429eb1e0 and its atexit
// destructor 0x142b7a550.
SettingT<GameSettingCollection> iDistancetoAttackedTarget("iDistancetoAttackedTarget", 384);
}   // namespace f4m_142b7a550

// @f4 0x142b7a580
// `dynamic atexit destructor for 'iFavorAcquaintanceValue''
namespace f4m_142b7a590 {
// src: PC_PDB_2019 0x1429eb240: iFavorAcquaintanceValue. One definition, two functions: its dynamic initializer 0x1429eb240 and its atexit
// destructor 0x142b7a590.
SettingT<GameSettingCollection> iFavorAcquaintanceValue("iFavorAcquaintanceValue", 0);
}   // namespace f4m_142b7a590

// @f4 0x142b7a5c0
// `dynamic atexit destructor for 'iFavorAllyValue''
namespace f4m_142b7a5d0 {
// src: PC_PDB_2019 0x1429eb2a0: iFavorAllyValue. One definition, two functions: its dynamic initializer 0x1429eb2a0 and its atexit
// destructor 0x142b7a5d0.
SettingT<GameSettingCollection> iFavorAllyValue("iFavorAllyValue", 300);
}   // namespace f4m_142b7a5d0

// @f4 0x142b7a600
// `dynamic atexit destructor for 'iFavorArchnemesisValue''
namespace f4m_142b7a610 {
// src: PC_PDB_2019 0x1429eb300: iFavorArchnemesisValue. One definition, two functions: its dynamic initializer 0x1429eb300 and its atexit
// destructor 0x142b7a610.
SettingT<GameSettingCollection> iFavorArchnemesisValue("iFavorArchnemesisValue", 0);
}   // namespace f4m_142b7a610

// @f4 0x142b7a640
// `dynamic atexit destructor for 'iFavorConfidantValue''
namespace f4m_142b7a650 {
// src: PC_PDB_2019 0x1429eb360: iFavorConfidantValue. One definition, two functions: its dynamic initializer 0x1429eb360 and its atexit
// destructor 0x142b7a650.
SettingT<GameSettingCollection> iFavorConfidantValue("iFavorConfidantValue", 200);
}   // namespace f4m_142b7a650

// @f4 0x142b7a680
// `dynamic atexit destructor for 'iFavorEnemyValue''
namespace f4m_142b7a690 {
// src: PC_PDB_2019 0x1429eb3c0: iFavorEnemyValue. One definition, two functions: its dynamic initializer 0x1429eb3c0 and its atexit
// destructor 0x142b7a690.
SettingT<GameSettingCollection> iFavorEnemyValue("iFavorEnemyValue", 0);
}   // namespace f4m_142b7a690

// @f4 0x142b7a6c0
// `dynamic atexit destructor for 'iFavorFoeValue''
namespace f4m_142b7a6d0 {
// src: PC_PDB_2019 0x1429eb420: iFavorFoeValue. One definition, two functions: its dynamic initializer 0x1429eb420 and its atexit
// destructor 0x142b7a6d0.
SettingT<GameSettingCollection> iFavorFoeValue("iFavorFoeValue", 0);
}   // namespace f4m_142b7a6d0

// @f4 0x142b7a700
// `dynamic atexit destructor for 'iFavorFriendValue''
namespace f4m_142b7a710 {
// src: PC_PDB_2019 0x1429eb480: iFavorFriendValue. One definition, two functions: its dynamic initializer 0x1429eb480 and its atexit
// destructor 0x142b7a710.
SettingT<GameSettingCollection> iFavorFriendValue("iFavorFriendValue", 100);
}   // namespace f4m_142b7a710

// @f4 0x142b7a740
// `dynamic atexit destructor for 'iFavorLoverValue''
namespace f4m_142b7a750 {
// src: PC_PDB_2019 0x1429eb4e0: iFavorLoverValue. One definition, two functions: its dynamic initializer 0x1429eb4e0 and its atexit
// destructor 0x142b7a750.
SettingT<GameSettingCollection> iFavorLoverValue("iFavorLoverValue", 400);
}   // namespace f4m_142b7a750

// @f4 0x142b7a780
// `dynamic atexit destructor for 'iFavorPointsRestore''
namespace f4m_142b7a790 {
// src: PC_PDB_2019 0x1429eb540: iFavorPointsRestore. One definition, two functions: its dynamic initializer 0x1429eb540 and its atexit
// destructor 0x142b7a790.
SettingT<GameSettingCollection> iFavorPointsRestore("iFavorPointsRestore", 4);
}   // namespace f4m_142b7a790

// @f4 0x142b7a7c0
// `dynamic atexit destructor for 'iFavorRivalValue''
namespace f4m_142b7a7d0 {
// src: PC_PDB_2019 0x1429eb5a0: iFavorRivalValue. One definition, two functions: its dynamic initializer 0x1429eb5a0 and its atexit
// destructor 0x142b7a7d0.
SettingT<GameSettingCollection> iFavorRivalValue("iFavorRivalValue", 0);
}   // namespace f4m_142b7a7d0

// @f4 0x142b7a800
// `dynamic atexit destructor for 'iFriendHitCombatAllowed''
namespace f4m_142b7a810 {
// src: PC_PDB_2019 0x1429eb600: iFriendHitCombatAllowed. One definition, two functions: its dynamic initializer 0x1429eb600 and its atexit
// destructor 0x142b7a810.
SettingT<GameSettingCollection> iFriendHitCombatAllowed("iFriendHitCombatAllowed", 3);
}   // namespace f4m_142b7a810

// @f4 0x142b7a840
// `dynamic atexit destructor for 'iFriendHitNonCombatAllowed''
namespace f4m_142b7a850 {
// src: PC_PDB_2019 0x1429eb660: iFriendHitNonCombatAllowed. One definition, two functions: its dynamic initializer 0x1429eb660 and its atexit
// destructor 0x142b7a850.
SettingT<GameSettingCollection> iFriendHitNonCombatAllowed("iFriendHitNonCombatAllowed", 0);
}   // namespace f4m_142b7a850

// @f4 0x142b7a880
// `dynamic atexit destructor for 'iGuardWarnings''
namespace f4m_142b7a890 {
// src: PC_PDB_2019 0x1429eb6c0: iGuardWarnings. One definition, two functions: its dynamic initializer 0x1429eb6c0 and its atexit
// destructor 0x142b7a890.
SettingT<GameSettingCollection> iGuardWarnings("iGuardWarnings", 2);
}   // namespace f4m_142b7a890

// @f4 0x142b7a8c0
// `dynamic atexit destructor for 'iKarmaMax''
namespace f4m_142b7a8d0 {
// src: PC_PDB_2019 0x1429eb720: iKarmaMax. One definition, two functions: its dynamic initializer 0x1429eb720 and its atexit
// destructor 0x142b7a8d0.
SettingT<GameSettingCollection> iKarmaMax("iKarmaMax", 1000);
}   // namespace f4m_142b7a8d0

// @f4 0x142b7a900
// `dynamic atexit destructor for 'iKarmaMin''
namespace f4m_142b7a910 {
// src: PC_PDB_2019 0x1429eb780: iKarmaMin. One definition, two functions: its dynamic initializer 0x1429eb780 and its atexit
// destructor 0x142b7a910.
SettingT<GameSettingCollection> iKarmaMin("iKarmaMin", -1000);
}   // namespace f4m_142b7a910

// @f4 0x142b7a940
// `dynamic atexit destructor for 'iLightLevelExteriorMod''
namespace f4m_142b7a950 {
// src: PC_PDB_2019 0x1429eb7e0: iLightLevelExteriorMod. One definition, two functions: its dynamic initializer 0x1429eb7e0 and its atexit
// destructor 0x142b7a950.
SettingT<GameSettingCollection> iLightLevelExteriorMod("iLightLevelExteriorMod", 0);
}   // namespace f4m_142b7a950

// @f4 0x142b7a980
// `dynamic atexit destructor for 'iLightLevelInteriorMod''
namespace f4m_142b7a990 {
// src: PC_PDB_2019 0x1429eb840: iLightLevelInteriorMod. One definition, two functions: its dynamic initializer 0x1429eb840 and its atexit
// destructor 0x142b7a990.
SettingT<GameSettingCollection> iLightLevelInteriorMod("iLightLevelInteriorMod", 50);
}   // namespace f4m_142b7a990

// @f4 0x142b7a9c0
// `dynamic atexit destructor for 'iLightLevelMax''
namespace f4m_142b7a9d0 {
// src: PC_PDB_2019 0x1429eb8a0: iLightLevelMax. One definition, two functions: its dynamic initializer 0x1429eb8a0 and its atexit
// destructor 0x142b7a9d0.
SettingT<GameSettingCollection> iLightLevelMax("iLightLevelMax", 300);
}   // namespace f4m_142b7a9d0

// @f4 0x142b7aa00
// `dynamic atexit destructor for 'iMoodFaceValue''
namespace f4m_142b7aa10 {
// src: PC_PDB_2019 0x1429eb900: iMoodFaceValue. One definition, two functions: its dynamic initializer 0x1429eb900 and its atexit
// destructor 0x142b7aa10.
SettingT<GameSettingCollection> iMoodFaceValue("iMoodFaceValue", 50);
}   // namespace f4m_142b7aa10

// @f4 0x142b7aa40
// `dynamic atexit destructor for 'iNumberActorsAllowedToFollowPlayer''
namespace f4m_142b7aa50 {
// src: PC_PDB_2019 0x1429eb960: iNumberActorsAllowedToFollowPlayer. One definition, two functions: its dynamic initializer 0x1429eb960 and its atexit
// destructor 0x142b7aa50.
SettingT<GameSettingCollection> iNumberActorsAllowedToFollowPlayer("iNumberActorsAllowedToFollowPlayer", 6);
}   // namespace f4m_142b7aa50

// @f4 0x142b7aa80
// `dynamic atexit destructor for 'iNumberActorsInCombatPlayer''
namespace f4m_142b7aa90 {
// src: PC_PDB_2019 0x1429eb9c0: iNumberActorsInCombatPlayer. One definition, two functions: its dynamic initializer 0x1429eb9c0 and its atexit
// destructor 0x142b7aa90.
SettingT<GameSettingCollection> iNumberActorsInCombatPlayer("iNumberActorsInCombatPlayer", 20);
}   // namespace f4m_142b7aa90

// @f4 0x142b7aac0
// `dynamic atexit destructor for 'iNumberGuardsCrimeResponse''
namespace f4m_142b7aad0 {
// src: PC_PDB_2019 0x1429eba20: iNumberGuardsCrimeResponse. One definition, two functions: its dynamic initializer 0x1429eba20 and its atexit
// destructor 0x142b7aad0.
SettingT<GameSettingCollection> iNumberGuardsCrimeResponse("iNumberGuardsCrimeResponse", 4);
}   // namespace f4m_142b7aad0

// @f4 0x142b7ab00
// `dynamic atexit destructor for 'iPickPocketWarnings''
namespace f4m_142b7ab10 {
// src: PC_PDB_2019 0x1429eba80: iPickPocketWarnings. One definition, two functions: its dynamic initializer 0x1429eba80 and its atexit
// destructor 0x142b7ab10.
SettingT<GameSettingCollection> iPickPocketWarnings("iPickPocketWarnings", 2);
}   // namespace f4m_142b7ab10

// @f4 0x142b7ab40
// `dynamic atexit destructor for 'iRelationshipAcquaintanceValue''
namespace f4m_142b7ab50 {
// src: PC_PDB_2019 0x1429ebae0: iRelationshipAcquaintanceValue. One definition, two functions: its dynamic initializer 0x1429ebae0 and its atexit
// destructor 0x142b7ab50.
SettingT<GameSettingCollection> iRelationshipAcquaintanceValue("iRelationshipAcquaintanceValue", 0);
}   // namespace f4m_142b7ab50

// @f4 0x142b7ab80
// `dynamic atexit destructor for 'iRelationshipAllyValue''
namespace f4m_142b7ab90 {
// src: PC_PDB_2019 0x1429ebb40: iRelationshipAllyValue. One definition, two functions: its dynamic initializer 0x1429ebb40 and its atexit
// destructor 0x142b7ab90.
SettingT<GameSettingCollection> iRelationshipAllyValue("iRelationshipAllyValue", 300);
}   // namespace f4m_142b7ab90

// @f4 0x142b7abc0
// `dynamic atexit destructor for 'iRelationshipArchnemesisValue''
namespace f4m_142b7abd0 {
// src: PC_PDB_2019 0x1429ebba0: iRelationshipArchnemesisValue. One definition, two functions: its dynamic initializer 0x1429ebba0 and its atexit
// destructor 0x142b7abd0.
SettingT<GameSettingCollection> iRelationshipArchnemesisValue("iRelationshipArchnemesisValue", -400);
}   // namespace f4m_142b7abd0

// @f4 0x142b7ac00
// `dynamic atexit destructor for 'iRelationshipConfidantValue''
namespace f4m_142b7ac10 {
// src: PC_PDB_2019 0x1429ebc00: iRelationshipConfidantValue. One definition, two functions: its dynamic initializer 0x1429ebc00 and its atexit
// destructor 0x142b7ac10.
SettingT<GameSettingCollection> iRelationshipConfidantValue("iRelationshipConfidantValue", 200);
}   // namespace f4m_142b7ac10

// @f4 0x142b7ac40
// `dynamic atexit destructor for 'iRelationshipEnemyValue''
namespace f4m_142b7ac50 {
// src: PC_PDB_2019 0x1429ebc60: iRelationshipEnemyValue. One definition, two functions: its dynamic initializer 0x1429ebc60 and its atexit
// destructor 0x142b7ac50.
SettingT<GameSettingCollection> iRelationshipEnemyValue("iRelationshipEnemyValue", -300);
}   // namespace f4m_142b7ac50

// @f4 0x142b7ac80
// `dynamic atexit destructor for 'iRelationshipFoeValue''
namespace f4m_142b7ac90 {
// src: PC_PDB_2019 0x1429ebcc0: iRelationshipFoeValue. One definition, two functions: its dynamic initializer 0x1429ebcc0 and its atexit
// destructor 0x142b7ac90.
SettingT<GameSettingCollection> iRelationshipFoeValue("iRelationshipFoeValue", -200);
}   // namespace f4m_142b7ac90

// @f4 0x142b7acc0
// `dynamic atexit destructor for 'iRelationshipFriendValue''
namespace f4m_142b7acd0 {
// src: PC_PDB_2019 0x1429ebd20: iRelationshipFriendValue. One definition, two functions: its dynamic initializer 0x1429ebd20 and its atexit
// destructor 0x142b7acd0.
SettingT<GameSettingCollection> iRelationshipFriendValue("iRelationshipFriendValue", 100);
}   // namespace f4m_142b7acd0

// @f4 0x142b7ad00
// `dynamic atexit destructor for 'iRelationshipLoverValue''
namespace f4m_142b7ad10 {
// src: PC_PDB_2019 0x1429ebd80: iRelationshipLoverValue. One definition, two functions: its dynamic initializer 0x1429ebd80 and its atexit
// destructor 0x142b7ad10.
SettingT<GameSettingCollection> iRelationshipLoverValue("iRelationshipLoverValue", 400);
}   // namespace f4m_142b7ad10

// @f4 0x142b7ad40
// `dynamic atexit destructor for 'iRelationshipRivalValue''
namespace f4m_142b7ad50 {
// src: PC_PDB_2019 0x1429ebde0: iRelationshipRivalValue. One definition, two functions: its dynamic initializer 0x1429ebde0 and its atexit
// destructor 0x142b7ad50.
SettingT<GameSettingCollection> iRelationshipRivalValue("iRelationshipRivalValue", -100);
}   // namespace f4m_142b7ad50

// @f4 0x142b7ad80
// `dynamic atexit destructor for 'iSecondsToSleepPerUpdate''
namespace f4m_142b7ad90 {
// src: PC_PDB_2019 0x1429ebe40: iSecondsToSleepPerUpdate. One definition, two functions: its dynamic initializer 0x1429ebe40 and its atexit
// destructor 0x142b7ad90.
SettingT<GameSettingCollection> iSecondsToSleepPerUpdate("iSecondsToSleepPerUpdate", 900);
}   // namespace f4m_142b7ad90

// @f4 0x142b7adc0
// `dynamic atexit destructor for 'iSkillPointsTagSkillMult''
namespace f4m_142b7add0 {
// src: PC_PDB_2019 0x1429ebea0: iSkillPointsTagSkillMult. One definition, two functions: its dynamic initializer 0x1429ebea0 and its atexit
// destructor 0x142b7add0.
SettingT<GameSettingCollection> iSkillPointsTagSkillMult("iSkillPointsTagSkillMult", 1);
}   // namespace f4m_142b7add0

// @f4 0x142b7ae00
// `dynamic atexit destructor for 'iSneakSkillUseDistance''
namespace f4m_142b7ae10 {
// src: PC_PDB_2019 0x1429ebf00: iSneakSkillUseDistance. One definition, two functions: its dynamic initializer 0x1429ebf00 and its atexit
// destructor 0x142b7ae10.
SettingT<GameSettingCollection> iSneakSkillUseDistance("iSneakSkillUseDistance", 1000);
}   // namespace f4m_142b7ae10

// @f4 0x142b7ae40
// `dynamic atexit destructor for 'iSoundLevelLoud''
namespace f4m_142b7ae50 {
// src: PC_PDB_2019 0x1429ebf60: iSoundLevelLoud. One definition, two functions: its dynamic initializer 0x1429ebf60 and its atexit
// destructor 0x142b7ae50.
SettingT<GameSettingCollection> iSoundLevelLoud("iSoundLevelLoud", 100);
}   // namespace f4m_142b7ae50

// @f4 0x142b7ae80
// `dynamic atexit destructor for 'iSoundLevelNormal''
namespace f4m_142b7ae90 {
// src: PC_PDB_2019 0x1429ebfc0: iSoundLevelNormal. One definition, two functions: its dynamic initializer 0x1429ebfc0 and its atexit
// destructor 0x142b7ae90.
SettingT<GameSettingCollection> iSoundLevelNormal("iSoundLevelNormal", 50);
}   // namespace f4m_142b7ae90

// @f4 0x142b7aec0
// `dynamic atexit destructor for 'iSoundLevelQuiet''
namespace f4m_142b7aed0 {
// src: PC_PDB_2019 0x1429ec020: iSoundLevelQuiet. One definition, two functions: its dynamic initializer 0x1429ec020 and its atexit
// destructor 0x142b7aed0.
SettingT<GameSettingCollection> iSoundLevelQuiet("iSoundLevelQuiet", 25);
}   // namespace f4m_142b7aed0

// @f4 0x142b7af00
// `dynamic atexit destructor for 'iSoundLevelSilent''
namespace f4m_142b7af10 {
// src: PC_PDB_2019 0x1429ec080: iSoundLevelSilent. One definition, two functions: its dynamic initializer 0x1429ec080 and its atexit
// destructor 0x142b7af10.
SettingT<GameSettingCollection> iSoundLevelSilent("iSoundLevelSilent", 10);
}   // namespace f4m_142b7af10

// @f4 0x142b7af40
// `dynamic atexit destructor for 'iSoundLevelVeryLoud''
namespace f4m_142b7af50 {
// src: PC_PDB_2019 0x1429ec0e0: iSoundLevelVeryLoud. One definition, two functions: its dynamic initializer 0x1429ec0e0 and its atexit
// destructor 0x142b7af50.
SettingT<GameSettingCollection> iSoundLevelVeryLoud("iSoundLevelVeryLoud", 200);
}   // namespace f4m_142b7af50

// @f4 0x142b7af80
// `dynamic atexit destructor for 'iStealWarnings''
namespace f4m_142b7af90 {
// src: PC_PDB_2019 0x1429ec140: iStealWarnings. One definition, two functions: its dynamic initializer 0x1429ec140 and its atexit
// destructor 0x142b7af90.
SettingT<GameSettingCollection> iStealWarnings("iStealWarnings", 2);
}   // namespace f4m_142b7af90

// @f4 0x142b7afc0
// `dynamic atexit destructor for 'iTrespassWarnings''
namespace f4m_142b7afd0 {
// src: PC_PDB_2019 0x1429ec1a0: iTrespassWarnings. One definition, two functions: its dynamic initializer 0x1429ec1a0 and its atexit
// destructor 0x142b7afd0.
SettingT<GameSettingCollection> iTrespassWarnings("iTrespassWarnings", 2);
}   // namespace f4m_142b7afd0

// @f4 0x142b7b000
// `dynamic atexit destructor for 'iVoicePointsDefault''
namespace f4m_142b7b010 {
// src: PC_PDB_2019 0x1429ec200: iVoicePointsDefault. One definition, two functions: its dynamic initializer 0x1429ec200 and its atexit
// destructor 0x142b7b010.
SettingT<GameSettingCollection> iVoicePointsDefault("iVoicePointsDefault", 50);
}   // namespace f4m_142b7b010
