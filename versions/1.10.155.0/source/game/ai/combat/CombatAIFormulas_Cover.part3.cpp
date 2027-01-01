#include "f4_common.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include <type_traits>
#include <emmintrin.h>
#include <stdint.h>
#include <intrin.h>

// @f4 0x14123cb30
// CombatAIFormulas::CalcCoverRanges   combataiformulas_cover.cpp:67
namespace f4m_14123cb40 {
class AIProcess;
class ActorMover;
class BGSKeyword;
class BGSLocation;
class MovementControllerNPC;
class TESForm;
class TESPackage;

// src: reasoned layout for the cover distance limits
class CombatRangeData
{
public:
    std::aligned_storage<0x1B0, 8>::type precedingData;
    float maxRange;
    std::aligned_storage<0x28, 4>::type interveningData;
    float activeMaxRange;
};

// src: reasoned layout from the actor's combat controller access
class CombatController
{
public:
    std::aligned_storage<0x50, 8>::type controllerState;
    CombatRangeData* rangeData;
};

// src: PC_PDB_2019 0x14123cb40
class Actor
{
public:
    std::aligned_storage<0x2D0, 8>::type baseSubobjects;
    unsigned int m_uFlags;
    float fUpdateTargetTimer;
    NiPoint3 EditorLocCoord;
    NiPoint3 EditorLocRot;
    TESForm* pEditorLocForm;
    BGSLocation* pEditorLocation;
    AIProcess* pCurrentProcess;
    ActorMover* pActorMover;
    BGSKeyword* pSpeakingAnimArchType;
    MovementControllerNPC* spMovementController;
    TESPackage* pInitialPackage;
    CombatController* pCombatController;
};

// src: PC_PDB_2019 0x14123cb40
class CombatRange
{
public:
    CombatRange() : fMinRange(0.0f), fMaxRange(0.0f) {}

    float fMinRange;
    float fMaxRange;
};

// src: PC_PDB_2019 0x14123cb40
class CombatAIFormulas
{
public:
    static void CalcCoverRanges(Actor* apActor, const NiPoint3& arTargetLocation, CombatRange& arCoverRange);

    // src: PC_PDB_2019 0x1412416b0
    static void CalcActiveOptimalRanges(Actor* apActor, const NiPoint3& arTargetLocation, CombatRange& arOptimalRange);
};

// src: PC_PDB_2019 0x143720658
extern SettingT<GameSettingCollection> fCombatCoverRangeMultMax;
// src: PC_PDB_2019 0x143720688
extern SettingT<GameSettingCollection> fCombatCoverRangeOffsetMax;
// src: PC_PDB_2019 0x143720640
extern SettingT<GameSettingCollection> fCombatCoverRangeMultMin;
// src: PC_PDB_2019 0x143720718
extern SettingT<GameSettingCollection> fCombatCoverMinimumRange;
// src: PC_PDB_2019 0x143720670
extern SettingT<GameSettingCollection> fCombatCoverRangeOffsetMin;

// src: PC_PDB_2019 0x14123cb40
void CombatAIFormulas::CalcCoverRanges(Actor* apActor, const NiPoint3& arTargetLocation, CombatRange& arCoverRange)
{
    if (!apActor->pCombatController)
        return;

    CombatRange optimalRange;
    CalcActiveOptimalRanges(apActor, arTargetLocation, optimalRange);

    const CombatRangeData* rangeData = apActor->pCombatController->rangeData;
    // Q14: Read the secondary limit before the primary limit.
    const float activeMaxRange = rangeData->activeMaxRange;
    float maxAllowed = rangeData->maxRange;
    if (maxAllowed >= activeMaxRange)
        maxAllowed = activeMaxRange;

    const float scaledMax = fCombatCoverRangeMultMax.uValue.f * optimalRange.fMaxRange + fCombatCoverRangeOffsetMax.uValue.f;
    const float nonnegativeMax = scaledMax > 0.0f ? scaledMax : 0.0f;
    const float coverMax = !(nonnegativeMax >= maxAllowed) ? nonnegativeMax : maxAllowed;
    arCoverRange.fMaxRange = coverMax;

    const float scaledMin = fCombatCoverRangeMultMin.uValue.f * optimalRange.fMinRange + fCombatCoverRangeOffsetMin.uValue.f;
    const float clampedMin = scaledMin > fCombatCoverMinimumRange.uValue.f ? scaledMin : fCombatCoverMinimumRange.uValue.f;
    arCoverRange.fMinRange = !(clampedMin >= coverMax) ? clampedMin : coverMax;
}
}   // namespace f4m_14123cb40
