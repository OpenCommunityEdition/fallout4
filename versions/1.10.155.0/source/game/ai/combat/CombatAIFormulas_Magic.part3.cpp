#include "f4_common.h"
#include <intrin.h>

// @f4 0x14123d810
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14123d820 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14123d820

// @f4 0x14123d860
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14123d870 {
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
}   // namespace f4m_14123d870

// @f4 0x14123d8b0
// CombatAIFormulas::CalcCastOffensiveImmediateMagicChance   combataiformulas_magic.cpp:39
namespace f4m_14123d8c0 {
extern float DAT_143721e18;
extern float DAT_143721e30;

float LerpByFactor(float, float, float);
float CombatAIFormulas_CalcModifiedOffensiveMult();

float CombatAIFormulas_CalcCastOffensiveImmediateMagicChance()
{
    return LerpByFactor(CombatAIFormulas_CalcModifiedOffensiveMult(), DAT_143721e18, DAT_143721e30);
}
}   // namespace f4m_14123d8c0

// @f4 0x14123d990
// CombatAIFormulas::CalcCastOffensiveConcentrationMagicChance   combataiformulas_magic.cpp:65
namespace f4m_14123d9a0 {
extern float DAT_143721ea8;
extern float DAT_143721ec0;

float LerpByFactor(float, float, float);
float CombatAIFormulas_CalcModifiedOffensiveMult();

float CombatAIFormulas_CalcCastOffensiveConcentrationMagicChance()
{
    return LerpByFactor(CombatAIFormulas_CalcModifiedOffensiveMult(), DAT_143721ea8, DAT_143721ec0);
}
}   // namespace f4m_14123d9a0

// @f4 0x14123d9c0
// CombatAIFormulas::CalcCastOffensiveConcentrationMagicCastTime   combataiformulas_magic.cpp:76
namespace f4m_14123d9d0 {
struct Actor;
struct MagicItem;

extern float DAT_143721ed8;
extern float DAT_143721ef0;

float CombatAIFormulas_CalcModifiedOffensiveMult(Actor* apActor, MagicItem const* apMagic);
float BSRandom_Float(float lo, float hi);
float LerpByFactor(float a, float b, float t);

// src: PC_PDB_2019 0x14123d9d0
struct CombatAIFormulas {
    static float CalcCastOffensiveConcentrationMagicCastTime(Actor* apActor, MagicItem const* apMagic);
};

float CombatAIFormulas::CalcCastOffensiveConcentrationMagicCastTime(Actor* apActor, MagicItem const* apMagic)
{
    float base = CombatAIFormulas_CalcModifiedOffensiveMult(apActor, apMagic);
    float lerped = LerpByFactor(base, DAT_143721ed8, DAT_143721ef0);
    float rnd = BSRandom_Float(DAT_143721ed8, lerped);
    void const* const* vtable = *reinterpret_cast<void const* const* const*>(apMagic);
    float extra = reinterpret_cast<float (*)(void const*)>(vtable[120])(apMagic);
    return rnd + extra;
}
}   // namespace f4m_14123d9d0

// @f4 0x14123da20
// CombatAIFormulas::CalcCastOffensiveConcentrationMagicWaitTime   combataiformulas_magic.cpp:88
namespace f4m_14123da30 {
extern float DAT_143721f08;
extern float DAT_143721f20;

float CombatAIFormulas_CalcModifiedOffensiveMult();
float LerpByFactor(float a, float b, float factor);
float BSRandom_Float(float a, float b);

struct AnimData_14123da30 {
    void* vtable;
};

struct VTable_14123da30 {
    void* unk00[0x3c0 / 8];
    float (*getFloat)(AnimData_14123da30* obj);
};

float CombatAIFormulas_CalcCastOffensiveConcentrationMagicWaitTime(float unused, AnimData_14123da30* anim)
{
    float start = CombatAIFormulas_CalcModifiedOffensiveMult();
    float blended = LerpByFactor(start, DAT_143721f20, DAT_143721f08);
    float target = BSRandom_Float(DAT_143721f08, blended);
    VTable_14123da30* vtable = (VTable_14123da30*)anim->vtable;
    float current = vtable->getFloat(anim);
    float diff = target - current;
    if (diff > DAT_143721f08)
        return diff;
    return DAT_143721f08;
}
}   // namespace f4m_14123da30

// @f4 0x14123da90
// CombatAIFormulas::CalcRestorePercentage   combataiformulas_magic.cpp:101
namespace f4m_14123daa0 {
// src: PC_PDB_2019 0x14123daa0
// CombatAIFormulas::CalcRestorePercentage

struct Actor;
struct ActorValueInfo;

// Minimal view of the actor-value singleton: only the field this function reads.
struct ActorValueSingleton {
    char reserved[0xd8];
    const ActorValueInfo* currentValue;
};

extern "C" {
    float CombatAIFormulas_CalcDefensiveMult(Actor* apActor, const ActorValueInfo* apActorValue);
    ActorValueSingleton* BSTSingletonImplicit_QInstance(void);
    float CombatAIFormulas_Interpolate(float a, float b, float c);
    extern float DAT_143722028;
    extern float DAT_143722040;
}

float CombatAIFormulas_CalcRestorePercentage(Actor* apActor, const ActorValueInfo* apActorValue)
{
    float defensiveMult = CombatAIFormulas_CalcDefensiveMult(apActor, apActorValue);
    ActorValueSingleton* values = BSTSingletonImplicit_QInstance();
    if (values->currentValue == apActorValue) {
        return CombatAIFormulas_Interpolate(defensiveMult, DAT_143722028, DAT_143722040);
    }
    return 0.0f;
}
}   // namespace f4m_14123daa0

// @f4 0x14123daf0
// CombatAIFormulas::CalcRestoreRestrictTime   combataiformulas_magic.cpp:115
namespace f4m_14123db00 {
char* BSTSingletonImplicit_QInstance();
extern float DAT_143722058;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
float CombatAIFormulas_CalcRestoreRestrictTime(char* arg0)
{
    char* result1 = BSTSingletonImplicit_QInstance();
    char* value2 = *reinterpret_cast<char**>((result1 + 0xD8));
    if (value2 == arg0) {
        float value3 = DAT_143722058;
        return value3;
    }
    return 0.0f;
}
}   // namespace f4m_14123db00

// @f4 0x14123db40
// <lambda_bfb18f1b55bf932b9425407d81736181>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14123db50 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_bfb18f1b_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14123db50

// @f4 0x14123dbc0
// <lambda_3fd05033ac5335c546362ec826ef2892>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14123dbd0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3fd05033_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14123dbd0

// @f4 0x14123dc40
// <lambda_983eea82e688d12f44674424816a91aa>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14123dc50 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_983eea82_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14123dc50

// @f4 0x14123dcd0
// <lambda_d44312be6e8b08718f4ac8bbcf020eef>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14123dce0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_d44312be_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14123dce0

// @f4 0x14123dcf0
// <lambda_d44312be6e8b08718f4ac8bbcf020eef>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14123dd00 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_d44312be(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14123dd00

// @f4 0x14123dd40
// <lambda_6e4da15c6c8bdc9c5aba3c7e03f4c376>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14123dd50 {
// State word of an animation database entry. // src: PDB 1.10.155
struct AnimDBEntry
{
    char Reserved[0xC];
    volatile uint32_t Ctrl;
};

extern unsigned __int64 DAT_1438ccfd0;

extern "C" void BSResource_EntryDBBase_ForceLoadEntry_2(void* aDatabase, AnimDBEntry* aEntry);

// Force-loads the animation entry when its control word is in the pending state.
// src: PDB 1.10.155 (lambda_6e4da15c6c8bdc9c5aba3c7e03f4c376::operator())
char lambda_6e4da15c_op_call(void* aHandle, AnimDBEntry** aEntryPtr)
{
    (void)aHandle;
    AnimDBEntry* entry = *aEntryPtr;
    unsigned __int64 databasePtr = DAT_1438ccfd0;
    uint32_t state = entry->Ctrl & 0x70000000u;
    state += 0xF0000000u;
    if ((state & 0xEFFFFFFFu) == 0)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2((void*)(databasePtr + 0x100), entry);
        (void)entry->Ctrl;
    }
    return 1;
}
}   // namespace f4m_14123dd50

// @f4 0x14123dd90
// <lambda_6e4da15c6c8bdc9c5aba3c7e03f4c376>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14123dda0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_6e4da15c(ManagedObject* const& object)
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
}   // namespace f4m_14123dda0

// @f4 0x14123ddf0
// <lambda_7d922c54b7d37600b5bd54444085277f>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14123de00 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry14123de00 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager14123de00 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager14123de00* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry14123de00* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_7d922c54_op_call(void* context, Entry14123de00** item)
{
    EntryManager14123de00* manager = DAT_1458cd0a0;
    Entry14123de00* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_14123de00

// @f4 0x14123de40
// <lambda_7d922c54b7d37600b5bd54444085277f>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14123de50 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_7d922c54(ManagedObject* const& object)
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
}   // namespace f4m_14123de50

// @f4 0x142ac1dd0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142ac1de0 {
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
}   // namespace f4m_142ac1de0

// @f4 0x142ac1e00
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142ac1e10 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142ac1e10

// @f4 0x142ac1e10
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142ac1e20 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142ac1e20

// @f4 0x142ac1e20
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142ac1e30 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142ac1e30

// @f4 0x142ac1e30
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142ac1e40 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142ac1e40

// @f4 0x142ac1e40
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ac1e50 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142ac1e50

// @f4 0x142ac1e60
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ac1e70 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ac1e70

// @f4 0x142ac1e80
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ac1e90 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ac1e90

// @f4 0x142ac1e90
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ac1ea0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ac1ea0

// @f4 0x142ac1eb0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ac1ec0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ac1ec0

// @f4 0x142ac1ed0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ac1ee0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ac1ee0

// @f4 0x142ac1ef0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ac1f00 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ac1f00

// @f4 0x142ac1f10
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ac1f20 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145adad34;
extern float DAT_145adad38;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145adad34 = fBS2HkScaleSC_f;
	DAT_145adad38 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ac1f20

// @f4 0x142ac1f40
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ac1f50 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145adad24;
extern float DAT_145adad28;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145adad24 = fHk2BSScaleSC;
	DAT_145adad28 = fHk2BSScaleSC;
}
}   // namespace f4m_142ac1f50

// @f4 0x142bee160
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bee170 {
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
void DestroyNiPtrArray_142bee170() {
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
}   // namespace f4m_142bee170

// @f4 0x142bee1c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bee1d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bee1d0

// @f4 0x142bee1d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bee1e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bee1e0

// @f4 0x142bee1e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bee1f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bee1f0
