#include "f4_common.h"
#include "TESObjectREFR.h"
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x14123df10
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14123df20 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14123df20

// @f4 0x14123df60
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14123df70 {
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
}   // namespace f4m_14123df70

// @f4 0x14123e150
// CombatAIFormulas::CalcAttackChance   combataiformulas_melee.cpp:152
namespace f4m_14123e160 {
extern float DAT_142c48d60;

class BGSAttackData
{
public:
    char pad00[0x1c];
    float fAttackChance;        // 0x1c
    char pad20[0x8];
    uint32_t uiFlags;           // 0x28
    bool IsBlockable() const { return (uiFlags >> 2) & 1; }
};

class TESCombatStyle
{
public:
    char pad00[0x50];
    float fMultA;               // 0x50
    float fMultB;               // 0x54
    float fMultC;               // 0x58
};

class Actor : public TESObjectREFR
{
public:
    bool GetBlocking() const;
    TESCombatStyle* GetCombatStyle() const;
};

class CombatUtilities
{
public:
    static bool IsTargetWithinStrikeAngle(Actor* apActor, TESObjectREFR* apTarget, BGSAttackData* apAttackData, float afAngle, float* apOut, bool abFlag);
    static bool IsTargetIncapacitated(Actor* apActor);
};

class CombatAIFormulas
{
public:
    static float CalcAttackChance(Actor* apActor, Actor* apTarget, BGSAttackData* apAttackData);
};

// src: PC_PDB_2019 0x14123e160
float CombatAIFormulas::CalcAttackChance(Actor* apActor, Actor* apTarget, BGSAttackData* apAttackData)
{
    float fChance = apAttackData->fAttackChance;
    if (CombatUtilities::IsTargetIncapacitated(apTarget))
    {
        TESCombatStyle* pStyle = apActor->GetCombatStyle();
        fChance *= apAttackData->IsBlockable() ? pStyle->fMultB : pStyle->fMultA;
    }
    else if (apAttackData->IsBlockable())
    {
        if (apTarget->GetBlocking() && CombatUtilities::IsTargetWithinStrikeAngle(apTarget, apActor, 0, DAT_142c48d60, 0, false))
            fChance *= apActor->GetCombatStyle()->fMultC;
    }
    return fChance;
}
}   // namespace f4m_14123e160

// @f4 0x14123e220
// CombatAIFormulas::CalcMeleeRetargetAttackChance   combataiformulas_melee.cpp:118
namespace f4m_14123e230 {
extern const float DAT_142c48d60;
extern float DAT_14371d5b8;
extern float DAT_14371d5a0;
extern float DAT_14371d4c8;
extern float DAT_14371d4b0;
extern float AITimer_fTimer;
extern float DAT_14371d360;
extern float DAT_14371d348;

struct AITimeStamp {
    float fTimeStamp;

    float GetElapsedTime() const {
        return AITimer_fTimer - fTimeStamp;
    }
};

struct Block64 {
    uint64_t m_q0;
    uint64_t m_q1;
    uint64_t m_q2;
    uint64_t m_q3;
    uint64_t m_q4;
    uint64_t m_q5;
    uint64_t m_q6;
    uint64_t m_q7;
};

class TESCombatStyle {
public:
    Block64 m_blk0;
    Block64 m_blk1;
    Block64 m_blk2;
    uint64_t m_fieldC0;
    uint64_t m_fieldC8;
    uint64_t m_fieldD0;
    uint64_t m_fieldD8;
    uint32_t uiFlags;

    bool AllowMeleeRetarget() const {
        return (static_cast<uint8_t>(uiFlags >> 4) & 1) != 0;
    }
};

class TESRace {
public:
    Block64 m_blk0;
    Block64 m_blk1;
    Block64 m_blk2;
    Block64 m_blk3;
    Block64 m_blk4;
    Block64 m_blk5;
    Block64 m_blk6;
    uint64_t m_field1C0;
    uint64_t m_field1C8;
    uint64_t m_field1D0;
    uint32_t uiFlags;

    bool CanCripple() const {
        return (static_cast<uint8_t>(uiFlags >> 19) & 1) != 0;
    }
};

class CombatState {
public:
    Block64 m_blk0;
    uint64_t m_field40;
    uint64_t m_field48;
    uint64_t m_field50;
    AITimeStamp kLastAttackTime;

    AITimeStamp GetLastAttackTime() const {
        return kLastAttackTime;
    }
};

class CombatController {
public:
    Block64 m_blk0;
    uint64_t m_field40;
    CombatState* pCombatState;
};

class Actor {
public:
    Block64 m_blk0;
    Block64 m_blk1;
    Block64 m_blk2;
    Block64 m_blk3;
    Block64 m_blk4;
    Block64 m_blk5;
    Block64 m_blk6;
    Block64 m_blk7;
    Block64 m_blk8;
    Block64 m_blk9;
    Block64 m_blk10;
    Block64 m_blk11;
    uint64_t m_field300;
    uint64_t m_field308;
    uint64_t m_field310;
    uint64_t m_field318;
    uint64_t m_field320;
    CombatController* pCombatController;
    Block64 m_blk12;
    Block64 m_blk13;
    Block64 m_blk14;
    uint64_t m_field3F0;
    uint64_t m_field3F8;
    uint64_t m_field400;
    uint64_t m_field408;
    uint64_t m_field410;
    TESRace* pRace;

    TESCombatStyle* GetCombatStyle() const;
};

class CombatFormulas {
public:
    static unsigned int GetNumCrippledAttackConditions(const Actor& arActor);
};

class CombatAIFormulas {
public:
    static float CalcModifiedOffensiveMult(Actor* apActor);
    static float CalcMeleeRetargetAttackChance(Actor* apActor);
};

float LerpByFactor(float afFactor, float afMin, float afMax);
float MapRangeClamped(float afValue, float afInMin, float afInMax, float afOutMin, float afOutMax);

inline float GetCrippleAttackChanceMult(const Actor* apActor) {
    if (apActor->pRace->CanCripple()) {
        unsigned int uiCrippled = CombatFormulas::GetNumCrippledAttackConditions(*apActor);
        if (uiCrippled > 1) {
            return DAT_14371d4c8;
        }
        if (uiCrippled != 0) {
            return DAT_14371d4b0;
        }
    }
    return DAT_142c48d60;
}

// src: PC_PDB_2019 0x14123e230
float CombatAIFormulas::CalcMeleeRetargetAttackChance(Actor* apActor) {
    float fChance = 0.0f;
    if (apActor->GetCombatStyle()->AllowMeleeRetarget()) {
        fChance = LerpByFactor(CalcModifiedOffensiveMult(apActor), DAT_14371d5a0, DAT_14371d5b8);
        fChance *= GetCrippleAttackChanceMult(apActor);

        CombatController* pController = apActor->pCombatController;
        if (pController) {
            float fMaxTime = DAT_14371d360;
            float fElapsed = pController->pCombatState->GetLastAttackTime().GetElapsedTime();
            if (fElapsed >= fMaxTime) {
                fElapsed = fMaxTime;
            }
            fChance *= MapRangeClamped(fElapsed, 0.0f, fMaxTime, DAT_142c48d60, DAT_14371d348);
        }
    }
    return fChance;
}
}   // namespace f4m_14123e230

// @f4 0x14123e330
// CombatAIFormulas::CalcSpecialAttackChance   combataiformulas_melee.cpp:173
namespace f4m_14123e340 {
char* Actor_GetCombatStyle(void* object);
float CombatAIFormulas_Interpolate(float value, float low, float high);
extern float DAT_14371d5e8;
extern float DAT_14371d600;

// src: reasoned name (passes the float at offset 0x6C of the object Actor_GetCombatStyle returns, with the two global limits
// DAT_14371d5e8 and DAT_14371d600, on to CombatAIFormulas_Interpolate).
float CombatAIFormulas_CalcSpecialAttackChance(void* object)
{
    return CombatAIFormulas_Interpolate(*reinterpret_cast<float*>(Actor_GetCombatStyle(object) + 0x6C), DAT_14371d5e8, DAT_14371d600);
}
}   // namespace f4m_14123e340

// @f4 0x14123e3e0
// CombatAIFormulas::CalcBlockThreatChance   combataiformulas_melee.cpp:200
namespace f4m_14123e3f0 {
extern float DAT_14371d6d8;
extern float DAT_14371d6c0;

float LerpByFactor(float a, float b, float c);

struct Obj_14123e3f0
{
    float CombatAIFormulas_CalcBlockThreatChance();
};

float CombatAIFormulas_CalcDefensiveMult(Obj_14123e3f0* self);

float Obj_14123e3f0::CombatAIFormulas_CalcBlockThreatChance()
{
    return LerpByFactor(CombatAIFormulas_CalcDefensiveMult(this), DAT_14371d6c0, DAT_14371d6d8);
}
}   // namespace f4m_14123e3f0

// @f4 0x14123e4d0
// CombatAIFormulas::CalcBlockStartDistance   combataiformulas_melee.cpp:230
namespace f4m_14123e4e0 {
struct CombatPath;
struct CombatActor;

extern const float DAT_14371d7f8;
extern const float DAT_14371d7e0;

float CombatAIFormulas_CalcDefensiveMult(CombatPath* path);
bool CombatUtilities_IsActorUsingMagic(CombatActor* actor);
float CombatAIFormulas_Interpolate(float score, float threshold, float scale);
float CombatUtilities_CalculateMeleeAttackRange(CombatActor* actor, CombatPath* path);

float CombatAIFormulas_CalcBlockStartDistance(CombatPath* path, CombatActor* actor)
{
    float score = CombatAIFormulas_CalcDefensiveMult(path);
    if (CombatUtilities_IsActorUsingMagic(actor))
        score = 0.0f;
    const float adjustedScore = CombatAIFormulas_Interpolate(score, DAT_14371d7e0, DAT_14371d7f8);
    return CombatUtilities_CalculateMeleeAttackRange(actor, path) + adjustedScore;
}
}   // namespace f4m_14123e4e0

// @f4 0x14123e540
// CombatAIFormulas::CalcBlockStopDistance   combataiformulas_melee.cpp:248
namespace f4m_14123e550 {
extern "C" float CombatAIFormulas_CalcDefensiveMult(void* self);
extern "C" bool CombatUtilities_IsActorUsingMagic(void* self);
extern "C" float CombatAIFormulas_Interpolate(float a, float b, float c);
extern "C" float CombatUtilities_CalculateMeleeAttackRange(void* self, void* other);
extern "C" float DAT_14371d828;
extern "C" float DAT_14371d810;

extern "C" float CombatAIFormulas_CalcBlockStopDistance(void* self, void* other)
{
    float f = CombatAIFormulas_CalcDefensiveMult(self);
    if (CombatUtilities_IsActorUsingMagic(other)) {
        f = 0.0f;
    }
    float lerped = CombatAIFormulas_Interpolate(f, DAT_14371d810, DAT_14371d828);
    float result = CombatUtilities_CalculateMeleeAttackRange(other, self);
    return result + lerped;
}
}   // namespace f4m_14123e550

// @f4 0x14123e5b0
// CombatAIFormulas::CalcBlockTime   combataiformulas_melee.cpp:265
namespace f4m_14123e5c0 {
extern float DAT_14371d798;
extern float DAT_14371d7b0;
extern float DAT_14371d7c8;

float CombatAIFormulas_CalcDefensiveMult();
void CombatAIFormulas_Interpolate_2(float, float, float, float);

void CombatAIFormulas_CalcBlockTime()
{
    CombatAIFormulas_Interpolate_2(CombatAIFormulas_CalcDefensiveMult() * 2.0f - 1.0f, DAT_14371d798, DAT_14371d7b0, DAT_14371d7c8);
}
}   // namespace f4m_14123e5c0

// @f4 0x14123e5f0
// CombatAIFormulas::CalcBashChance   combataiformulas_melee.cpp:278
namespace f4m_14123e600 {
struct Actor;

extern float DAT_14371d2d0;
extern float DAT_14371d2e8;

float CombatAIFormulas_CalcDefensiveMult(Actor* apActor);                                   // src: PDB 1.10.155 (CalcDefensiveMult)
float CombatAIFormulas_Interpolate(float aValue, float aMin, float aMax);            // src: PDB 1.10.155 (Interpolate)
float CombatAIFormulas_CalcBashChanceMult(Actor* apActor, Actor* apTarget);                 // src: PDB 1.10.155 (CalcBashChanceMult)

// src: PDB 1.10.155
namespace CombatAIFormulas
{
    float CalcBashChance(Actor* apActor, Actor* apTarget);
}

float CombatAIFormulas::CalcBashChance(Actor* apActor, Actor* apTarget)
{
    float defensiveMult = CombatAIFormulas_CalcDefensiveMult(apActor);
    float interpolated = CombatAIFormulas_Interpolate(defensiveMult, DAT_14371d2d0, DAT_14371d2e8);
    float bashChanceMult = CombatAIFormulas_CalcBashChanceMult(apActor, apTarget);
    return bashChanceMult * interpolated;
}
}   // namespace f4m_14123e600

// @f4 0x14123e650
// CombatAIFormulas::CalcOffensiveBashChance   combataiformulas_melee.cpp:292
namespace f4m_14123e660 {
// CombatAIFormulas_CalcOffensiveBashChance: multiplies the target's base factor by its clamped modifier.

extern float DAT_14371d318;
extern float DAT_14371d330;

float CombatAIFormulas_Interpolate(float a_value, float a_min, float a_max);

struct FactorSource
{
    float CombatAIFormulas_CalcOffensiveBashChance(void* a_target);
    float CombatAIFormulas_CalcModifiedOffensiveMult(void* a_target);
    float CombatAIFormulas_CalcBashChanceMult(void* a_target);
};

float FactorSource::CombatAIFormulas_CalcOffensiveBashChance(void* a_target)
{
    float modifier = CombatAIFormulas_Interpolate(CombatAIFormulas_CalcModifiedOffensiveMult(a_target), DAT_14371d318, DAT_14371d330);
    return CombatAIFormulas_CalcBashChanceMult(a_target) * modifier;
}
}   // namespace f4m_14123e660

// @f4 0x14123e6b0
// CombatAIFormulas::CalcBashChanceMult   combataiformulas_melee.cpp:307
namespace f4m_14123e6c0 {
struct Result_14123e6c0
{
    uint8_t unk00[0x5c];    
    float unk5c;            
    float unk60;            
    float unk64;            
    float unk68;            
};

struct Subject_14123e6c0
{
    uint8_t unk00[0x134];   
    uint8_t unk134;         
};

extern int BGSEquipIndex_INVALID;
extern float DAT_142c48d60;
extern float DAT_14371d300;

Result_14123e6c0* Actor_GetCombatStyle(void* first, Subject_14123e6c0* second);
bool Actor_IsPowerAttacking(Subject_14123e6c0* subject);
bool Actor_IsAttacking(Subject_14123e6c0* subject, int value);
bool Actor_GetBlocking(Subject_14123e6c0* subject);
bool CombatUtilities_IsTargetWithinStrikeAngle(Subject_14123e6c0* subject, void* first, int mode, float scale, void* unused, bool flag);

float CombatAIFormulas_CalcBashChanceMult(void* first, Subject_14123e6c0* second)
{
    Result_14123e6c0* result = Actor_GetCombatStyle(first, second);
    float value = result->unk5c;

    if (second->unk134 & 0xc0)
        value *= result->unk60;
    else if (Actor_IsPowerAttacking(second))
        value *= result->unk68;
    else if (Actor_IsAttacking(second, BGSEquipIndex_INVALID))
        value *= result->unk64;
    else if (Actor_GetBlocking(second))
        if (CombatUtilities_IsTargetWithinStrikeAngle(second, first, 0, DAT_142c48d60, 0, false))
            value *= DAT_14371d300;

    return value;
}
}   // namespace f4m_14123e6c0

// @f4 0x14123e800
// <lambda_184be67cd1a52a9851c4af688e22b229>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14123e810 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_184be67c_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14123e810

// @f4 0x14123e880
// <lambda_e931915ba6c3c183eecc487c5ea5eece>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14123e890 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_e931915b_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14123e890

// @f4 0x14123e910
// <lambda_c82bbf1d7c29d49fd774810277463911>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14123e920 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_c82bbf1d_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14123e920

// @f4 0x14123e930
// <lambda_c82bbf1d7c29d49fd774810277463911>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14123e940 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_c82bbf1d(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14123e940

// @f4 0x14123e980
// <lambda_d1e88cbc3d4e8aad10f3d3b26165c3bf>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14123e990 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_d1e88cbc_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14123e990

// @f4 0x14123e9d0
// <lambda_d1e88cbc3d4e8aad10f3d3b26165c3bf>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14123e9e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_d1e88cbc(ManagedObject* const& object)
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
}   // namespace f4m_14123e9e0

// @f4 0x142ac1f70
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142ac1f80 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142ac1f80

// @f4 0x142ac1fa0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142ac1fb0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142ac1fb0

// @f4 0x142ac1fb0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142ac1fc0 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142ac1fc0

// @f4 0x142ac1fc0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142ac1fd0 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142ac1fd0

// @f4 0x142ac1fd0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142ac1fe0 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142ac1fe0

// @f4 0x142ac1fe0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ac1ff0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142ac1ff0

// @f4 0x142ac2000
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ac2010 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ac2010

// @f4 0x142ac2020
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ac2030 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ac2030

// @f4 0x142ac2030
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ac2040 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ac2040

// @f4 0x142ac2050
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ac2060 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ac2060

// @f4 0x142ac2070
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ac2080 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ac2080

// @f4 0x142ac2090
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ac20a0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ac20a0

// @f4 0x142ac20b0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ac20c0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145adad74;
extern float DAT_145adad78;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145adad74 = fBS2HkScaleSC_f;
	DAT_145adad78 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ac20c0

// @f4 0x142ac20e0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ac20f0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145adad64;
extern float DAT_145adad68;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145adad64 = fHk2BSScaleSC;
	DAT_145adad68 = fHk2BSScaleSC;
}
}   // namespace f4m_142ac20f0

// @f4 0x142bee1f0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bee200 {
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
}   // namespace f4m_142bee200

// @f4 0x142bee250
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bee260 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bee260

// @f4 0x142bee260
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bee270 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bee270

// @f4 0x142bee270
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bee280 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bee280
