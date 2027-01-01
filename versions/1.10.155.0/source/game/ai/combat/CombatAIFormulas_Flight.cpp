#include "f4_common.h"
#include <intrin.h>

// @f4 0x14123d290
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14123d2a0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14123d2a0

// @f4 0x14123d2e0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14123d2f0 {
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
}   // namespace f4m_14123d2f0

// @f4 0x14123d330
// CombatAIFormulas::CalcOrbitTime   combataiformulas_flight.cpp:40
namespace f4m_14123d340 {
// Returns the current time factor.  src: traced callee
extern "C" float CombatAIFormulas_CalcModifiedOffensiveMult();

// Blends the two factors.  src: symbol (?LerpByFactor@@YAMMMM@Z)
float LerpByFactor(float fFrom, float fTo, float fFactor);

// Applies the blended factor.  src: traced callee
extern "C" float BSRandom_Float(float fTarget, float fValue);

// The end factor.  src: data in the executable (3.0f)
extern "C" const float DAT_1437219e0;
// The start factor.  src: data in the executable (12.0f)
extern "C" const float DAT_1437219f8;

// Blends the time factor and applies it.  src: reasoned name
float CombatAIFormulas_CalcOrbitTime()
{
    float fTime = CombatAIFormulas_CalcModifiedOffensiveMult();
    float fBlended = LerpByFactor(fTime, DAT_1437219f8, DAT_1437219e0);

    return BSRandom_Float(DAT_1437219e0, fBlended);
}
}   // namespace f4m_14123d340

// @f4 0x14123d370
// CombatAIFormulas::CalcDiveBombChance   combataiformulas_flight.cpp:51
namespace f4m_14123d380 {
char* Actor_GetCombatStyle(void* object);
float CombatAIFormulas_Interpolate(float value, float low, float high);
extern float DAT_143721a10;
extern float DAT_143721a28;

// src: reasoned name (passes the float at offset 0xC4 of the object Actor_GetCombatStyle returns, with the two global limits
// DAT_143721a10 and DAT_143721a28, on to CombatAIFormulas_Interpolate).
float CombatAIFormulas_CalcDiveBombChance(void* object)
{
    return CombatAIFormulas_Interpolate(*reinterpret_cast<float*>(Actor_GetCombatStyle(object) + 0xC4), DAT_143721a10, DAT_143721a28);
}
}   // namespace f4m_14123d380

// @f4 0x14123d3a0
// CombatAIFormulas::CalcHoverChance   combataiformulas_flight.cpp:62
namespace f4m_14123d3b0 {
char* Actor_GetCombatStyle(void* object);
float CombatAIFormulas_Interpolate(float value, float low, float high);
extern float DAT_143721a70;
extern float DAT_143721a88;

// src: reasoned name (passes the float at offset 0xC0 of the object Actor_GetCombatStyle returns, with the two global limits
// DAT_143721a70 and DAT_143721a88, on to CombatAIFormulas_Interpolate).
float CombatAIFormulas_CalcHoverChance(void* object)
{
    return CombatAIFormulas_Interpolate(*reinterpret_cast<float*>(Actor_GetCombatStyle(object) + 0xC0), DAT_143721a70, DAT_143721a88);
}
}   // namespace f4m_14123d3b0

// @f4 0x14123d3d0
// CombatAIFormulas::CalcHoverTime   combataiformulas_flight.cpp:73
namespace f4m_14123d3e0 {
extern "C" void* Actor_GetCombatStyle();
extern "C" float CombatAIFormulas_Interpolate(float a, float b, float t);
extern "C" float BSRandom_Float(float a, float b);
extern "C" float DAT_143721a58;
extern "C" float DAT_143721a40;

extern "C" float CombatAIFormulas_CalcHoverTime()
{
    void* obj = Actor_GetCombatStyle();
    float t = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(obj) + 0xCC);
    float v = CombatAIFormulas_Interpolate(t, DAT_143721a40, DAT_143721a58);
    return BSRandom_Float(DAT_143721a40, v);
}
}   // namespace f4m_14123d3e0

// @f4 0x14123d410
// CombatAIFormulas::CalcHoverStrafeTime   combataiformulas_flight.cpp:85
namespace f4m_14123d420 {
extern "C" void* Actor_GetCombatStyle();
extern "C" float CombatAIFormulas_Interpolate(float a, float b, float t);
extern "C" float BSRandom_Float(float a, float b);
extern "C" float DAT_143721b30;
extern "C" float DAT_143721b18;

extern "C" float CombatAIFormulas_CalcHoverStrafeTime()
{
    void* obj = Actor_GetCombatStyle();
    float t = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(obj) + 0xCC);
    float v = CombatAIFormulas_Interpolate(t, DAT_143721b18, DAT_143721b30);
    return BSRandom_Float(DAT_143721b18, v);
}
}   // namespace f4m_14123d420

// @f4 0x14123d450
// CombatAIFormulas::CalcGroundAttackChance   combataiformulas_flight.cpp:97
namespace f4m_14123d460 {
char* Actor_GetCombatStyle(void* object);
float CombatAIFormulas_Interpolate(float value, float low, float high);
extern float DAT_143721b78;
extern float DAT_143721b90;

// src: reasoned name (passes the float at offset 0xC8 of the object Actor_GetCombatStyle returns, with the two global limits
// DAT_143721b78 and DAT_143721b90, on to CombatAIFormulas_Interpolate).
float CombatAIFormulas_CalcGroundAttackChance(void* object)
{
    return CombatAIFormulas_Interpolate(*reinterpret_cast<float*>(Actor_GetCombatStyle(object) + 0xC8), DAT_143721b78, DAT_143721b90);
}
}   // namespace f4m_14123d460

// @f4 0x14123d480
// CombatAIFormulas::CalcGroundAttackTime   combataiformulas_flight.cpp:108
namespace f4m_14123d490 {
extern "C" void* Actor_GetCombatStyle();
extern "C" float CombatAIFormulas_Interpolate(float a, float b, float c);
extern "C" float BSRandom_Float(float a, float b);
extern "C" float DAT_143721bc0;
extern "C" float DAT_143721ba8;

extern "C" float CombatAIFormulas_CalcGroundAttackTime()
{
    void* obj = Actor_GetCombatStyle();
    float xmm0 = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(obj) + 0xd0);
    float result = CombatAIFormulas_Interpolate(xmm0, DAT_143721ba8, DAT_143721bc0);
    return BSRandom_Float(DAT_143721ba8, result);
}
}   // namespace f4m_14123d490

// @f4 0x14123d4c0
// CombatAIFormulas::CalcPerchAttackChance   combataiformulas_flight.cpp:120
namespace f4m_14123d4d0 {
char* Actor_GetCombatStyle(void* object);
float CombatAIFormulas_Interpolate(float value, float low, float high);
extern float DAT_143721bd8;
extern float DAT_143721bf0;

// src: reasoned name (passes the float at offset 0xD4 of the object Actor_GetCombatStyle returns, with the two global limits
// DAT_143721bd8 and DAT_143721bf0, on to CombatAIFormulas_Interpolate).
float CombatAIFormulas_CalcPerchAttackChance(void* object)
{
    return CombatAIFormulas_Interpolate(*reinterpret_cast<float*>(Actor_GetCombatStyle(object) + 0xD4), DAT_143721bd8, DAT_143721bf0);
}
}   // namespace f4m_14123d4d0

// @f4 0x14123d4f0
// CombatAIFormulas::CalcPerchAttackTime   combataiformulas_flight.cpp:131
namespace f4m_14123d500 {
float LerpByFactor(float value, float from, float factor);

extern const float DAT_143721c08;
extern const float DAT_143721c20;

struct Settings_14123d500
{
    uint8_t unk00[0xd8];
    float   unkD8; // 0xd8
};

Settings_14123d500* Actor_GetCombatStyle();
float BSRandom_Float(float a, float b);

float CombatAIFormulas_CalcPerchAttackTime()
{
    Settings_14123d500* settings = Actor_GetCombatStyle();
    return BSRandom_Float(DAT_143721c08, LerpByFactor(settings->unkD8, DAT_143721c08, DAT_143721c20));
}
}   // namespace f4m_14123d500

// @f4 0x14123d530
// CombatAIFormulas::CalcFlyingAttackChance   combataiformulas_flight.cpp:143
namespace f4m_14123d540 {
char* Actor_GetCombatStyle(void* object);
float CombatAIFormulas_Interpolate(float value, float low, float high);
extern float DAT_143721c98;
extern float DAT_143721cb0;

// src: reasoned name (passes the float at offset 0xDC of the object Actor_GetCombatStyle returns, with the two global limits
// DAT_143721c98 and DAT_143721cb0, on to CombatAIFormulas_Interpolate).
float CombatAIFormulas_CalcFlyingAttackChance(void* object)
{
    return CombatAIFormulas_Interpolate(*reinterpret_cast<float*>(Actor_GetCombatStyle(object) + 0xDC), DAT_143721c98, DAT_143721cb0);
}
}   // namespace f4m_14123d540

// @f4 0x14123d570
// <lambda_166e4d1ccd1802fea9ac02b8a31daee5>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14123d580 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_166e4d1c_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14123d580

// @f4 0x14123d5f0
// <lambda_a982ae81963250291f09f9540996c3dc>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14123d600 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_a982ae81_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14123d600

// @f4 0x14123d680
// <lambda_1cc41df1663c0a88833b644c8d113fb5>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14123d690 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_1cc41df1_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14123d690

// @f4 0x14123d6a0
// <lambda_1cc41df1663c0a88833b644c8d113fb5>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14123d6b0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_1cc41df1(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14123d6b0

// @f4 0x14123d6f0
// <lambda_5ca2b285b03b77b14dcdd9dd3edb6a1e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14123d700 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry14123d700 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager14123d700 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager14123d700* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry14123d700* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_5ca2b285_op_call(void* context, Entry14123d700** item)
{
    EntryManager14123d700* manager = DAT_1438ccfd0;
    Entry14123d700* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_14123d700

// @f4 0x14123d740
// <lambda_5ca2b285b03b77b14dcdd9dd3edb6a1e>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14123d750 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_5ca2b285(ManagedObject* const& object)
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
}   // namespace f4m_14123d750

// @f4 0x142ac1c30
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142ac1c40 {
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
}   // namespace f4m_142ac1c40

// @f4 0x142ac1c60
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142ac1c70 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142ac1c70

// @f4 0x142ac1c70
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142ac1c80 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142ac1c80

// @f4 0x142ac1c80
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142ac1c90 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142ac1c90

// @f4 0x142ac1c90
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142ac1ca0 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142ac1ca0

// @f4 0x142ac1ca0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ac1cb0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142ac1cb0

// @f4 0x142ac1cc0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ac1cd0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ac1cd0

// @f4 0x142ac1ce0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ac1cf0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ac1cf0

// @f4 0x142ac1cf0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ac1d00 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ac1d00

// @f4 0x142ac1d10
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ac1d20 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ac1d20

// @f4 0x142ac1d30
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ac1d40 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ac1d40

// @f4 0x142ac1d50
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ac1d60 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ac1d60

// @f4 0x142ac1d70
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ac1d80 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145adacf4;
extern float DAT_145adacf8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145adacf4 = fBS2HkScaleSC_f;
	DAT_145adacf8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ac1d80

// @f4 0x142ac1da0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ac1db0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145adace4;
extern float DAT_145adace8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145adace4 = fHk2BSScaleSC;
	DAT_145adace8 = fHk2BSScaleSC;
}
}   // namespace f4m_142ac1db0

// @f4 0x142bee0d0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bee0e0 {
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
void DestroyNiPtrArray_142bee0e0() {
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
}   // namespace f4m_142bee0e0

// @f4 0x142bee130
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bee140 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bee140

// @f4 0x142bee140
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bee150 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bee150

// @f4 0x142bee150
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bee160 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bee160
