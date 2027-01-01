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

// @f4 0x14123ca90
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14123caa0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14123caa0

// @f4 0x14123cae0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14123caf0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14123caf0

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

// @f4 0x14123ccc0
// CombatAIFormulas::CalcCoverSearchDistance   combataiformulas_cover.cpp:101
namespace f4m_14123ccd0 {
uint64_t Actor_GetCombatStyle();
uint64_t CombatAIFormulas_Interpolate(float, float, float);

extern float DAT_143720780;
extern float DAT_143720768;

uint64_t CombatAIFormulas_CalcCoverSearchDistance()
{
    const uint64_t callResult41 = Actor_GetCombatStyle();
    const float value121 = *reinterpret_cast<const float*>(callResult41 + 0xbc);
    if (!(value121 > _mm_cvtss_f32(_mm_setzero_ps()))) {
        return callResult41;
    } else {
        const float value251 = DAT_143720780;
        const float value331 = DAT_143720768;
        return CombatAIFormulas_Interpolate(value121, value331, value251);
    }
}
}   // namespace f4m_14123ccd0

// @f4 0x14123cd00
// CombatAIFormulas::CalcCoverWaitTime   combataiformulas_cover.cpp:112
namespace f4m_14123cd10 {
float CombatAIFormulas_CalcModifiedDefensiveMultOffset(void* subject) throw();
float CombatAIFormulas_Interpolate_2(float value, float first, float second, float third) throw();
// A random number between the two bounds.
float BSRandom_Float(float low, float high) throw();

extern float DAT_1437208a0;
extern float DAT_1437208b8;
extern float DAT_1437208d0;
extern float DAT_1437208e8;

// The subject's value shaped by three settings and then varied at random by up to the fourth setting.
float CombatAIFormulas_CalcCoverWaitTime(void* subject)
{
    float shaped = CombatAIFormulas_Interpolate_2(CombatAIFormulas_CalcModifiedDefensiveMultOffset(subject), DAT_1437208a0, DAT_1437208b8, DAT_1437208d0);
    return (BSRandom_Float(-DAT_1437208e8, DAT_1437208e8) + 1.0f) * shaped;
}
}   // namespace f4m_14123cd10

// @f4 0x14123cd70
// CombatAIFormulas::CalcCoverAttackTime   combataiformulas_cover.cpp:127
namespace f4m_14123cd80 {
extern float CombatAIFormulas_CalcModifiedOffensiveMultOffset();
extern float CombatAIFormulas_Interpolate_2(float a, float b, float c, float d);
extern float BSRandom_Float(float lo, float hi);

extern float DAT_1437209d8;
extern float DAT_1437209c0;
extern float DAT_1437209a8;
extern float DAT_1437209f0;
extern float DAT_142c48d60;

// Scales a value drawn from the symmetric range [-r, r] (plus an offset)
// by a factor computed from the current state.
float CombatAIFormulas_CalcCoverAttackTime()
{
    float scale = CombatAIFormulas_Interpolate_2(CombatAIFormulas_CalcModifiedOffensiveMultOffset(), DAT_1437209a8, DAT_1437209c0, DAT_1437209d8);
    return (BSRandom_Float(-DAT_1437209f0, DAT_1437209f0) + DAT_142c48d60) * scale;
}
}   // namespace f4m_14123cd80

// @f4 0x14123cde0
// CombatAIFormulas::CalcCoverAttackStopChance   combataiformulas_cover.cpp:141
namespace f4m_14123cdf0 {
extern float DAT_143720ab0;
extern float DAT_143720ac8;
extern float DAT_143720ae0;
extern float DAT_143720af8;

float LerpByFactor(float a, float b, float c);
float MapRangeClamped(float value, float inLow, float inHigh, float outLow, float outHigh);

struct Inner_14123cdf0
{
    char pad00[0x48];
    void* field48;              // 0x48
};

struct Obj_14123cdf0
{
    char pad00[0x328];
    Inner_14123cdf0* inner;     // 0x328

    float CombatAIFormulas_CalcCoverAttackStopChance();
};

float CombatState_GetContinuousDamageTaken(void* arg);
float Actor_GetHealthPercentage(Obj_14123cdf0* self, float arg);
float CombatAIFormulas_CalcDefensiveMult(Obj_14123cdf0* self);

float Obj_14123cdf0::CombatAIFormulas_CalcCoverAttackStopChance()
{
    if (inner)
    {
        float current = Actor_GetHealthPercentage(this, CombatState_GetContinuousDamageTaken(inner->field48));
        float threshold = LerpByFactor(CombatAIFormulas_CalcDefensiveMult(this), DAT_143720ac8, DAT_143720ab0);
        if (current > threshold)
            return MapRangeClamped(current, threshold, DAT_143720ac8, DAT_143720ae0, DAT_143720af8);
        return 0.0f;
    }
    return 0.0f;
}
}   // namespace f4m_14123cdf0

// @f4 0x14123cf00
// CombatAIFormulas::CalcCoverBlindFireTime   combataiformulas_cover.cpp:182
namespace f4m_14123cf10 {
extern float DAT_143720c48;
extern float DAT_143720c60;
void BSRandom_Float(float, float);

void CombatAIFormulas_CalcCoverBlindFireTime()
{
    BSRandom_Float(DAT_143720c48, DAT_143720c60);
}
}   // namespace f4m_14123cf10

// @f4 0x14123cf20
// CombatAIFormulas::CalcCoverChangeStanceChance   combataiformulas_cover.cpp:190
namespace f4m_14123cf30 {
extern "C" const float DAT_143720d80;

// src: reasoned - return the float constant at DAT_143720d80
float CombatAIFormulas_CalcCoverChangeStanceChance()
{
    return DAT_143720d80;
}
}   // namespace f4m_14123cf30

// @f4 0x14123cf30
// CombatAIFormulas::CalcCoverChangePositionChance   combataiformulas_cover.cpp:197
namespace f4m_14123cf40 {
extern float DAT_143720e28;

float CombatAIFormulas_CalcCoverChangePositionChance()
{
    return DAT_143720e28;
}
}   // namespace f4m_14123cf40

// @f4 0x14123cf40
// CombatAIFormulas::CalcCoverAdvanceChance   combataiformulas_cover.cpp:205
namespace f4m_14123cf50 {
extern "C" float CombatAIFormulas_CalcOffensiveMultOffset();
extern "C" void CombatAIFormulas_Interpolate_2(float, float, float, float);

extern float DAT_143720f48;
extern float DAT_143720f60;
extern float DAT_143720f78;

void CombatAIFormulas_CalcCoverAdvanceChance()
{
    CombatAIFormulas_Interpolate_2(CombatAIFormulas_CalcOffensiveMultOffset(), DAT_143720f48, DAT_143720f60, DAT_143720f78);
}
}   // namespace f4m_14123cf50

// @f4 0x14123cf70
// CombatAIFormulas::CalcCoverFlankChance   combataiformulas_cover.cpp:215
namespace f4m_14123cf80 {
extern "C" float CombatAIFormulas_CalcOffensiveMultOffset();
extern "C" void CombatAIFormulas_Interpolate_2(float, float, float, float);

extern float DAT_143721158;
extern float DAT_143721170;
extern float DAT_143721188;

void CombatAIFormulas_CalcCoverFlankChance()
{
    CombatAIFormulas_Interpolate_2(CombatAIFormulas_CalcOffensiveMultOffset(), DAT_143721158, DAT_143721170, DAT_143721188);
}
}   // namespace f4m_14123cf80

// @f4 0x14123cfa0
// CombatAIFormulas::CalcCoverChangeCoverChance   combataiformulas_cover.cpp:225
namespace f4m_14123cfb0 {
extern float DAT_143721290;

float CombatAIFormulas_CalcCoverChangeCoverChance()
{
    return DAT_143721290;
}
}   // namespace f4m_14123cfb0

// @f4 0x14123cfb0
// CombatAIFormulas::CalcCoverPairedRushChance   combataiformulas_cover.cpp:233
namespace f4m_14123cfc0 {
extern "C" float CombatAIFormulas_CalcOffensiveMultOffset();
extern "C" void CombatAIFormulas_Interpolate_2(float, float, float, float);

extern float DAT_1437212d8;
extern float DAT_1437212f0;
extern float DAT_143721308;

void CombatAIFormulas_CalcCoverPairedRushChance()
{
    CombatAIFormulas_Interpolate_2(CombatAIFormulas_CalcOffensiveMultOffset(), DAT_1437212d8, DAT_1437212f0, DAT_143721308);
}
}   // namespace f4m_14123cfc0

// @f4 0x14123cff0
// <lambda_d96f07e377463028a64e88414c260be1>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14123d000 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_d96f07e3_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14123d000

// @f4 0x14123d070
// <lambda_a893821c4f4a4d54593bbd0e25765935>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14123d080 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_a893821c_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14123d080

// @f4 0x14123d100
// <lambda_4b3ea0d1277f6a075b2f13a6e23a7a4b>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14123d110 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_4b3ea0d1_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14123d110

// @f4 0x14123d120
// <lambda_4b3ea0d1277f6a075b2f13a6e23a7a4b>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14123d130 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_4b3ea0d1(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14123d130

// @f4 0x14123d170
// <lambda_a3476d1b04713a593c5d6c47c7d7113d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14123d180 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry14123d180 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager14123d180 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager14123d180* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry14123d180* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_a3476d1b_op_call(void* context, Entry14123d180** item)
{
    EntryManager14123d180* manager = DAT_1438ccfd0;
    Entry14123d180* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_14123d180

// @f4 0x14123d1c0
// <lambda_a3476d1b04713a593c5d6c47c7d7113d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14123d1d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_a3476d1b(ManagedObject* const& object)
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
}   // namespace f4m_14123d1d0

// @f4 0x142ac1a90
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142ac1aa0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void destroy_HandleEntries();
void atexit_f(void (*function)());

struct Entry
{
    uint64_t value;
    uint8_t unknown008[0x8];
};

extern Entry DAT_1438cd038[];

void init_HandleEntries()
{
    int count = 0x1fffff;
    Entry* entry = DAT_1438cd038;
    do
    {
        --count;
        entry->value = 0;
        ++entry;
    } while (count >= 0);
    atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142ac1aa0

// @f4 0x142ac1ac0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142ac1ad0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142ac1ad0

// @f4 0x142ac1ad0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142ac1ae0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142ac1ae0

// @f4 0x142ac1ae0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142ac1af0 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142ac1af0

// @f4 0x142ac1af0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142ac1b00 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142ac1b00

// @f4 0x142ac1b00
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ac1b10 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142ac1b10

// @f4 0x142ac1b20
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ac1b30 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ac1b30

// @f4 0x142ac1b40
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ac1b50 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ac1b50

// @f4 0x142ac1b50
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ac1b60 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ac1b60

// @f4 0x142ac1b70
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ac1b80 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ac1b80

// @f4 0x142ac1b90
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ac1ba0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ac1ba0

// @f4 0x142ac1bb0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ac1bc0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ac1bc0

// @f4 0x142ac1bd0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ac1be0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145adacb4;
extern float DAT_145adacb8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145adacb4 = fBS2HkScaleSC_f;
	DAT_145adacb8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ac1be0

// @f4 0x142ac1c00
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ac1c10 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145adaca4;
extern float DAT_145adaca8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145adaca4 = fHk2BSScaleSC;
	DAT_145adaca8 = fHk2BSScaleSC;
}
}   // namespace f4m_142ac1c10

// @f4 0x142bee040
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bee050 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void destroy_HandleEntries()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bee050

// @f4 0x142bee0a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bee0b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bee0b0

// @f4 0x142bee0b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bee0c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bee0c0

// @f4 0x142bee0c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bee0d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bee0d0
