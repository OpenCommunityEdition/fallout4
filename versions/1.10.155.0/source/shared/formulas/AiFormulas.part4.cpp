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
