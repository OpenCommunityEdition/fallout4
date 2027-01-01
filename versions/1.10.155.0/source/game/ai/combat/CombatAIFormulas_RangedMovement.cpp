#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x1412411c0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1412411d0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412411d0

// @f4 0x141241210
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141241220 {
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
}   // namespace f4m_141241220

// @f4 0x141241260
// CombatAIFormulas::CalcRangedMovementWaitTime   combataiformulas_rangedmovement.cpp:66
namespace f4m_141241270 {
extern "C" void* Actor_GetCombatStyle();
extern "C" float CombatAIFormulas_Interpolate(float a, float b, float c);
extern "C" void BSRandom_Float(float a, float b);
extern "C" float DAT_14371eab8;
extern "C" float DAT_14371eaa0;
extern "C" float DAT_14371eae8;
extern "C" float DAT_14371ead0;

struct Cls_141241270 {
    uint8_t unk00[0xb4];
    float unk_b4;
};

extern "C" void CombatAIFormulas_CalcRangedMovementWaitTime()
{
    Cls_141241270* obj = static_cast<Cls_141241270*>(Actor_GetCombatStyle());
    float a = CombatAIFormulas_Interpolate(obj->unk_b4, DAT_14371eaa0, DAT_14371eab8);
    float b = CombatAIFormulas_Interpolate(obj->unk_b4, DAT_14371ead0, DAT_14371eae8);
    BSRandom_Float(a, b);
}
}   // namespace f4m_141241270

// @f4 0x1412412d0
// CombatAIFormulas::CalcStrafeDistance   combataiformulas_rangedmovement.cpp:79
namespace f4m_1412412e0 {
extern "C" float DAT_14371ece0;
extern "C" float DAT_14371ecc8;
extern "C" float DAT_14371edb8;
extern "C" float BSRandom_Float(float a, float b);
extern "C" float Actor_GetRadius(void* self);

extern "C" float CombatAIFormulas_CalcStrafeDistance(void* self)
{
    float xmm7 = BSRandom_Float(DAT_14371ecc8, DAT_14371ece0);
    float xmm6 = DAT_14371edb8;
    float xmm0 = Actor_GetRadius(self);
    xmm0 = xmm0 * xmm6;
    if (xmm7 > xmm0) {
        xmm0 = xmm7;
    }
    return xmm0;
}
}   // namespace f4m_1412412e0

// @f4 0x141241330
// CombatAIFormulas::CalcStrafeChance   combataiformulas_rangedmovement.cpp:90
namespace f4m_141241340 {
extern float DEG_90_f;
extern float DEG_1_f;
extern float DAT_14371ed40;
extern float DAT_14371ed28;
extern float DAT_14371ed70;
extern float DAT_14371ed58;

float LerpByFactor(float t, float a, float b);

struct Stats_141241340
{
    char pad00[0xa8];
    float value;                // 0xa8
};

struct Target_141241340;

struct Subsystem_141241340
{
    char pad00[0x128];
    char field128[0x10];        // 0x128
};

struct Owner_141241340
{
    char pad00[0xd0];
    char position[0x10];        // 0xd0
    char pad_e0[0x128 - 0xe0];
    char field128[0x10];        // 0x128

    float CombatAIFormulas_CalcStrafeChance(Target_141241340* target);
};

bool IMovementState_CanStrafe(void* field) throw();
bool Actor_GetMaximumAimHeadingAngles(Owner_141241340* owner, float* a, float* b) throw();
Stats_141241340* Actor_GetCombatStyle(Owner_141241340* owner) throw();
bool Actor_IsPointInAimCone(Target_141241340* target, void* position, float radius) throw();

float Owner_141241340::CombatAIFormulas_CalcStrafeChance(Target_141241340* target)
{
    float a = 0.0f;
    float b = 0.0f;
    float result = 0.0f;
    if (IMovementState_CanStrafe(&field128) || (Actor_GetMaximumAimHeadingAngles(this, &a, &b) && a >= DEG_90_f && b >= DEG_90_f))
    {
        result = LerpByFactor(Actor_GetCombatStyle(this)->value, DAT_14371ed28, DAT_14371ed40);
        if (Actor_IsPointInAimCone(target, position, DEG_1_f * DAT_14371ed70))
            result += DAT_14371ed58;
    }
    return result;
}
}   // namespace f4m_141241340

// @f4 0x141241420
// CombatAIFormulas::CalcStrafeDelayTime   combataiformulas_rangedmovement.cpp:112
namespace f4m_141241430 {
char* Actor_GetCombatStyle(void* object);
float CombatAIFormulas_Interpolate(float value, float low, float high);
extern float DAT_14371ede8;
extern float DAT_14371edd0;

// src: reasoned name (passes the float at offset 0xA8 of the object Actor_GetCombatStyle returns, with the two global limits
// DAT_14371ede8 and DAT_14371edd0, on to CombatAIFormulas_Interpolate).
float CombatAIFormulas_CalcStrafeDelayTime(void* object)
{
    return CombatAIFormulas_Interpolate(*reinterpret_cast<float*>(Actor_GetCombatStyle(object) + 0xA8), DAT_14371ede8, DAT_14371edd0);
}
}   // namespace f4m_141241430

// @f4 0x141241450
// CombatAIFormulas::CalcAdjustRangeChance   combataiformulas_rangedmovement.cpp:123
namespace f4m_141241460 {
char* Actor_GetCombatStyle(void* object);
float CombatAIFormulas_Interpolate(float value, float low, float high);
extern float DAT_14371f238;
extern float DAT_14371f250;

// src: reasoned name (passes the float at offset 0xAC of the object Actor_GetCombatStyle returns, with the two global limits
// DAT_14371f238 and DAT_14371f250, on to CombatAIFormulas_Interpolate).
float CombatAIFormulas_CalcAdjustRangeChance(void* object)
{
    return CombatAIFormulas_Interpolate(*reinterpret_cast<float*>(Actor_GetCombatStyle(object) + 0xAC), DAT_14371f238, DAT_14371f250);
}
}   // namespace f4m_141241460

// @f4 0x141241480
// CombatAIFormulas::CalcAdjustRangeDelayTime   combataiformulas_rangedmovement.cpp:133
namespace f4m_141241490 {
char* Actor_GetCombatStyle(void* object);
float CombatAIFormulas_Interpolate(float value, float low, float high);
extern float DAT_14371f3e8;
extern float DAT_14371f3d0;

// src: reasoned name (passes the float at offset 0xAC of the object Actor_GetCombatStyle returns, with the two global limits
// DAT_14371f3e8 and DAT_14371f3d0, on to CombatAIFormulas_Interpolate).
float CombatAIFormulas_CalcAdjustRangeDelayTime(void* object)
{
    return CombatAIFormulas_Interpolate(*reinterpret_cast<float*>(Actor_GetCombatStyle(object) + 0xAC), DAT_14371f3e8, DAT_14371f3d0);
}
}   // namespace f4m_141241490

// @f4 0x1412414b0
// CombatAIFormulas::CalcCrouchChance   combataiformulas_rangedmovement.cpp:144
namespace f4m_1412414c0 {
extern "C" void* Actor_GetCombatStyle(void* self);
extern "C" float DAT_14371ee60;
extern "C" float DAT_14371ee48;
extern "C" float DAT_14371ee78;
extern "C" float DAT_142c48d60;

extern "C" float CombatAIFormulas_Interpolate(float, float, float);

struct Cls_1412414c0 {
    uint8_t unk00[0x134];
    uint32_t flags;
};

extern "C" float CombatAIFormulas_CalcCrouchChance(Cls_1412414c0* self)
{
    void* rax = Actor_GetCombatStyle(self);
    float f = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(rax) + 0xb0);
    float lerped = CombatAIFormulas_Interpolate(f, DAT_14371ee48, DAT_14371ee60);
    if ((self->flags & 0x3800U) == 0x800U) {
        return DAT_14371ee78 * lerped;
    }
    return DAT_142c48d60 * lerped;
}
}   // namespace f4m_1412414c0

// @f4 0x141241520
// CombatAIFormulas::CalcCrouchTime   combataiformulas_rangedmovement.cpp:155
namespace f4m_141241530 {
extern "C" {
    void* Actor_GetCombatStyle();
    float CombatAIFormulas_Interpolate(float a, float b, float c);
    float BSRandom_Float(float a, float b);
}

extern "C" float DAT_14371eea8;
extern "C" float DAT_14371ee90;

struct FUN_140dfcb30_Result {
    uint8_t unk00[0xb0];
    float val;
};

float CombatAIFormulas_CalcCrouchTime() {
    FUN_140dfcb30_Result* res = static_cast<FUN_140dfcb30_Result*>(Actor_GetCombatStyle());
    float lerp_res = CombatAIFormulas_Interpolate(res->val, DAT_14371ee90, DAT_14371eea8);
    return BSRandom_Float(DAT_14371ee90, lerp_res);
}
}   // namespace f4m_141241530

// @f4 0x141241820
// CombatAIFormulas::CalcOptimalMaxRange   combataiformulas_rangedmovement.cpp:208
namespace f4m_141241830 {
struct Pair141241830 {
    Pair141241830() : first(0.0f), second(0.0f) {}
    float first;
    float second;
};
void CombatAIFormulas_CalcOptimalRanges(void* a, void* b, Pair141241830* out);

float CombatAIFormulas_CalcOptimalMaxRange(void* a, void* b)
{
    Pair141241830 pair;
    CombatAIFormulas_CalcOptimalRanges(a, b, &pair);
    return pair.second;
}
}   // namespace f4m_141241830

// @f4 0x141241850
// CombatAIFormulas::CalcFindAttackLocationSearchDistance   combataiformulas_rangedmovement.cpp:218
namespace f4m_141241860 {
extern "C" float CombatAIFormulas_CalcOffensiveMultOffset();
extern "C" void CombatAIFormulas_Interpolate_2(float, float, float, float);

extern float DAT_1437227f0;
extern float DAT_143722808;
extern float DAT_143722820;

void CombatAIFormulas_CalcFindAttackLocationSearchDistance()
{
    CombatAIFormulas_Interpolate_2(CombatAIFormulas_CalcOffensiveMultOffset(), DAT_1437227f0, DAT_143722808, DAT_143722820);
}
}   // namespace f4m_141241860

// @f4 0x141241890
// <lambda_5395fde5cc107df1dec257706582f5a5>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1412418a0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_5395fde5_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412418a0

// @f4 0x141241910
// <lambda_d4dae2761ba736f8888b4f58103a7e79>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141241920 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_d4dae276_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141241920

// @f4 0x1412419a0
// <lambda_81ede71d88813530f8baeec002fdab32>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1412419b0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_81ede71d_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1412419b0

// @f4 0x1412419c0
// <lambda_81ede71d88813530f8baeec002fdab32>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1412419d0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_81ede71d(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1412419d0

// @f4 0x141241a10
// <lambda_3de0ea8dfc578f7880a8dbfdd256ec34>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141241a20 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry141241a20 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager141241a20 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager141241a20* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry141241a20* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_3de0ea8d_op_call(void* context, Entry141241a20** item)
{
    EntryManager141241a20* manager = DAT_1438ccfd0;
    Entry141241a20* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_141241a20

// @f4 0x141241a60
// <lambda_3de0ea8dfc578f7880a8dbfdd256ec34>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141241a70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_3de0ea8d(ManagedObject* const& object)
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
}   // namespace f4m_141241a70

// @f4 0x142ac2480
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142ac2490 {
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
}   // namespace f4m_142ac2490

// @f4 0x142ac24b0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142ac24c0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142ac24c0

// @f4 0x142ac24c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142ac24d0 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142ac24d0

// @f4 0x142ac24d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142ac24e0 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142ac24e0

// @f4 0x142ac24e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142ac24f0 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142ac24f0

// @f4 0x142ac24f0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ac2500 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142ac2500

// @f4 0x142ac2510
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ac2520 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ac2520

// @f4 0x142ac2530
// `dynamic initializer for 'DEG_90''   bscoremath.h:52
namespace f4m_142ac2540 {
extern float DEG_1_f;
extern float DAT_142c4cd98;
extern float DEG_90_f;

void init_DEG_90()
{
	DEG_90_f = DAT_142c4cd98 * DEG_1_f;
}
}   // namespace f4m_142ac2540

// @f4 0x142ac2550
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ac2560 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ac2560

// @f4 0x142ac2560
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ac2570 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ac2570

// @f4 0x142ac2580
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ac2590 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ac2590

// @f4 0x142ac25a0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ac25b0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ac25b0

// @f4 0x142ac25c0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ac25d0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ac25d0

// @f4 0x142ac25e0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ac25f0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145adae54;
extern float DAT_145adae58;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145adae54 = fBS2HkScaleSC_f;
	DAT_145adae58 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ac25f0

// @f4 0x142ac2610
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ac2620 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145adae44;
extern float DAT_145adae48;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145adae44 = fHk2BSScaleSC;
	DAT_145adae48 = fHk2BSScaleSC;
}
}   // namespace f4m_142ac2620

// @f4 0x142bee3b0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bee3c0 {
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
void DestroyNiPtrArray_142bee3c0() {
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
}   // namespace f4m_142bee3c0

// @f4 0x142bee410
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bee420 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bee420

// @f4 0x142bee420
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bee430 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bee430

// @f4 0x142bee430
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bee440 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bee440
