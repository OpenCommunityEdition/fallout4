#include "f4_common.h"
#include "TESObjectREFR.h"
#include <emmintrin.h>
#include "Setting.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x14123eab0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14123eac0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14123eac0

// @f4 0x14123eb00
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14123eb10 {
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
}   // namespace f4m_14123eb10

// @f4 0x14123ec30
// CombatAIFormulas::CalcOptimalRangeMult   combataiformulas_misc.cpp:114
#pragma push_macro("VPAD10")
#pragma push_macro("VPAD50")
namespace f4m_14123ec40 {
// src: PC_PDB_2019 0x14123ec40

extern const float DAT_14371cc70;
extern const float DAT_14371cc88;
extern const float DAT_14371cca0;
extern const float DAT_14371ccb8;
extern const float DAT_14371ccd0;
extern const float DAT_14371cce8;
extern const float DAT_14371cd00;
extern const float DAT_14371cd18;
extern const float DAT_14371cd30;
extern const float DAT_14371cd48;
extern const unsigned int DAT_14371cd60;

class Actor;
float MapRangeClamped(float afValue, float afInMin, float afInMax, float afOutMin, float afOutMax);
float CombatAIFormulas_CalcDefensiveMultOffset(Actor* apActor);

class TESCombatStyle {
public:
    uint64_t f00[0xb8 / 8];
    float fB8;
};

struct Slot790Ret {
    uint64_t f00[0x30 / 8];
    unsigned int ui30;
};

struct Actor328Sub48 {
    uint64_t f00[0x54 / 8];
    uint32_t f50;
    float f54;
};

struct Actor328 {
    uint64_t f00[0x48 / 8];
    Actor328Sub48* p48;
};

#define VPAD10(n) virtual void v##n##_0(); virtual void v##n##_1(); virtual void v##n##_2(); virtual void v##n##_3(); virtual void v##n##_4(); virtual void v##n##_5(); virtual void v##n##_6(); virtual void v##n##_7(); virtual void v##n##_8(); virtual void v##n##_9()
#define VPAD50(n) VPAD10(n##0); VPAD10(n##1); VPAD10(n##2); VPAD10(n##3); VPAD10(n##4)

class Actor {
public:
    virtual ~Actor();
    VPAD50(a); VPAD50(b); VPAD50(c); VPAD50(d);
    VPAD10(e); VPAD10(f); VPAD10(g); VPAD10(h);
    virtual void v_last();
    virtual Slot790Ret* GetSlot790();

    uint64_t f08[(0x328 - 0x08) / 8];
    Actor328* p328;

    TESCombatStyle* GetCombatStyle() const;
};

class CombatAIFormulas {
public:
    static float CalcDefensiveMultOffset(Actor* apActor);
    static float Interpolate(float afT, float afMin, float afMid, float afMax);
    static float CalcOptimalRangeMult(Actor* apActor);
};

// src: PC_PDB_2019 0x14123ec40
float CombatAIFormulas::CalcOptimalRangeMult(Actor* apActor)
{
    TESCombatStyle* pStyle = apActor->GetCombatStyle();
    float fDefMult = Interpolate(
        CombatAIFormulas_CalcDefensiveMultOffset(apActor),
        DAT_14371cc70,
        DAT_14371cc88,
        DAT_14371cca0);
    float fStyleMult = Interpolate(
        pStyle->fB8 * 2.0f - 1.0f,
        DAT_14371ccb8,
        DAT_14371ccd0,
        DAT_14371cce8);
    float fExtraMult = 1.0f;
    if (apActor->p328 && apActor->GetSlot790()->ui30 >= DAT_14371cd60) {
        fExtraMult = MapRangeClamped(
            apActor->p328->p48->f54,
            DAT_14371cd00,
            DAT_14371cd18,
            DAT_14371cd30,
            DAT_14371cd48);
    }
    return fStyleMult * fDefMult * fExtraMult;
}
}   // namespace f4m_14123ec40
#pragma pop_macro("VPAD10")
#pragma pop_macro("VPAD50")

// @f4 0x14123eea0
// CombatAIFormulas::CalcDesiredRangeScoreMult   combataiformulas_misc.cpp:163
namespace f4m_14123eeb0 {
extern "C" float CombatAIFormulas_CalcDefensiveMultOffset();
extern "C" void CombatAIFormulas_Interpolate(float, float, float, float);

extern float DAT_143722aa8;
extern float DAT_143722ac0;
extern float DAT_143722ad8;

void CombatAIFormulas_CalcDesiredRangeScoreMult()
{
    CombatAIFormulas_Interpolate(CombatAIFormulas_CalcDefensiveMultOffset(), DAT_143722aa8, DAT_143722ac0, DAT_143722ad8);
}
}   // namespace f4m_14123eeb0

// @f4 0x14123f080
// CombatAIFormulas::CalcPathRefLocationUpdateTime   combataiformulas_misc.cpp:206
namespace f4m_14123f090 {
extern float DAT_143724278;
extern float DAT_1437242a8;
extern float DAT_143724290;
extern float DAT_143724260;

float CombatUtilities_CalculateDistanceSquared(void* self);
float CombatAIFormulas_Interpolate_2(float a, float b, float c, float d, float e);

float CombatAIFormulas_CalcPathRefLocationUpdateTime(void* self)
{
    float a = CombatUtilities_CalculateDistanceSquared(self);
    return CombatAIFormulas_Interpolate_2(a, DAT_143724290 * DAT_143724290, DAT_1437242a8 * DAT_1437242a8, DAT_143724260, DAT_143724278);
}
}   // namespace f4m_14123f090

// @f4 0x14123f0d0
// CombatAIFormulas::CalcAvoidThreatChance   combataiformulas_misc.cpp:216
namespace f4m_14123f0e0 {
char* Actor_GetCombatStyle(void* object);
float CombatAIFormulas_Interpolate_3(float value, float low, float high);
extern float DAT_143722e68;
extern float DAT_143722e80;

// src: reasoned name (passes the float at offset 0x44 of the object Actor_GetCombatStyle returns, with the two global limits
// DAT_143722e68 and DAT_143722e80, on to CombatAIFormulas_Interpolate_3).
float CombatAIFormulas_CalcAvoidThreatChance(void* object)
{
    return CombatAIFormulas_Interpolate_3(*reinterpret_cast<float*>(Actor_GetCombatStyle(object) + 0x44), DAT_143722e68, DAT_143722e80);
}
}   // namespace f4m_14123f0e0

// @f4 0x14123f100
// CombatAIFormulas::CalcDodgeChance   combataiformulas_misc.cpp:227
namespace f4m_14123f110 {
char* Actor_GetCombatStyle(void* object);
float CombatAIFormulas_Interpolate_3(float value, float low, float high);
extern float DAT_143723060;
extern float DAT_143723078;

// src: reasoned name (passes the float at offset 0x48 of the object Actor_GetCombatStyle returns, with the two global limits
// DAT_143723060 and DAT_143723078, on to CombatAIFormulas_Interpolate_3).
float CombatAIFormulas_CalcDodgeChance(void* object)
{
    return CombatAIFormulas_Interpolate_3(*reinterpret_cast<float*>(Actor_GetCombatStyle(object) + 0x48), DAT_143723060, DAT_143723078);
}
}   // namespace f4m_14123f110

// @f4 0x14123f130
// CombatAIFormulas::CalcEvadeChance   combataiformulas_misc.cpp:238
namespace f4m_14123f140 {
char* Actor_GetCombatStyle(void* object);
float CombatAIFormulas_Interpolate_3(float value, float low, float high);
extern float DAT_143723198;
extern float DAT_1437231b0;

// src: reasoned name (passes the float at offset 0x4C of the object Actor_GetCombatStyle returns, with the two global limits
// DAT_143723198 and DAT_1437231b0, on to CombatAIFormulas_Interpolate_3).
float CombatAIFormulas_CalcEvadeChance(void* object)
{
    return CombatAIFormulas_Interpolate_3(*reinterpret_cast<float*>(Actor_GetCombatStyle(object) + 0x4C), DAT_143723198, DAT_1437231b0);
}
}   // namespace f4m_14123f140

// @f4 0x14123f160
// CombatAIFormulas::CalcSearchStartWaitTime   combataiformulas_misc.cpp:250
namespace f4m_14123f170 {
float MapRangeClamped(float value, float inMin, float inMax, float outMin, float outMax);

extern const float DAT_143723ac8;
extern const float DAT_143723ae0;
extern const float DAT_143723af8;
extern const float DAT_143723b10;

struct Object_14123f170;
float CombatUtilities_CalculateDistanceSquared(Object_14123f170* object); // squared distance

struct Object_14123f170
{
    float CombatAIFormulas_CalcSearchStartWaitTime();
};

float Object_14123f170::CombatAIFormulas_CalcSearchStartWaitTime()
{
    float value = CombatUtilities_CalculateDistanceSquared(this);
    return MapRangeClamped(value, DAT_143723ac8 * DAT_143723ac8, DAT_143723ae0 * DAT_143723ae0, DAT_143723af8, DAT_143723b10);
}
}   // namespace f4m_14123f170

// @f4 0x14123f1f0
// <lambda_2f5d21ae820d15764b66b59b3ce62bc1>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14123f200 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_2f5d21ae_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14123f200

// @f4 0x14123f270
// <lambda_df16fad0404cf94ce733e6663532f697>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14123f280 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_df16fad0_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14123f280

// @f4 0x14123f300
// <lambda_29825a74904b3763d83b57fdd06216de>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14123f310 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_29825a74_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14123f310

// @f4 0x14123f320
// <lambda_29825a74904b3763d83b57fdd06216de>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14123f330 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_29825a74(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14123f330

// @f4 0x14123f370
// <lambda_1485f60dad95f0e59855a2fd3b1fc1c1>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14123f380 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_1485f60d_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14123f380

// @f4 0x14123f3c0
// <lambda_1485f60dad95f0e59855a2fd3b1fc1c1>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14123f3d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_1485f60d(ManagedObject* const& object)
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
}   // namespace f4m_14123f3d0

// @f4 0x142ac2110
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142ac2120 {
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
}   // namespace f4m_142ac2120

// @f4 0x142ac2140
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142ac2150 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142ac2150

// @f4 0x142ac2150
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142ac2160 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142ac2160

// @f4 0x142ac2160
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142ac2170 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142ac2170

// @f4 0x142ac2170
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142ac2180 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142ac2180

// @f4 0x142ac2180
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ac2190 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142ac2190

// @f4 0x142ac21a0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ac21b0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ac21b0

// @f4 0x142ac21c0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ac21d0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ac21d0

// @f4 0x142ac21d0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ac21e0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ac21e0

// @f4 0x142ac21f0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ac2200 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ac2200

// @f4 0x142ac2210
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ac2220 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ac2220

// @f4 0x142ac2230
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ac2240 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ac2240

// @f4 0x142ac2250
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ac2260 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145adadb4;
extern float DAT_145adadb8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145adadb4 = fBS2HkScaleSC_f;
	DAT_145adadb8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ac2260

// @f4 0x142ac2280
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ac2290 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145adada4;
extern float DAT_145adada8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145adada4 = fHk2BSScaleSC;
	DAT_145adada8 = fHk2BSScaleSC;
}
}   // namespace f4m_142ac2290

// @f4 0x142bee280
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bee290 {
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
}   // namespace f4m_142bee290

// @f4 0x142bee2e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bee2f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bee2f0

// @f4 0x142bee2f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bee300 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bee300

// @f4 0x142bee300
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bee310 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bee310
