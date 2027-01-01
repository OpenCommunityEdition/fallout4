#include "f4_common.h"
#include <emmintrin.h>
#include "NiPoint3.h"
#include <math.h>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x14123b640
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14123b650 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_3917b636_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry((char*)DAT_1458cd0a0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_14123b650

// @f4 0x14123b690
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14123b6a0 {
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
}   // namespace f4m_14123b6a0

// @f4 0x14123b6e0
// CombatAIFormulas::CalcOffensiveMult   combataiformulas.cpp:27
namespace f4m_14123b6f0 {
// The object passed in is forwarded unchanged to the helper; its result carries a
// float at offset 0x20 which is returned to the caller.
struct ResultWithFloatAt20 {
    char pad[0x20];
    float value;
};

extern "C" ResultWithFloatAt20* Actor_GetCombatStyle(void* object);

// CombatAIFormulas_CalcOffensiveMult: name unknown (flagged Q9).
float CombatAIFormulas_CalcOffensiveMult(void* object) {
    return Actor_GetCombatStyle(object)->value;
}
}   // namespace f4m_14123b6f0

// @f4 0x14123b700
// CombatAIFormulas::CalcDefensiveMult   combataiformulas.cpp:39
namespace f4m_14123b710 {
char* Actor_GetCombatStyle(void* object);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
float CombatAIFormulas_CalcDefensiveMult(void* p0)
{
    char* r1 = Actor_GetCombatStyle(p0);
    float v2 = *reinterpret_cast<float*>((r1 + 0x24));
    return v2;
}
}   // namespace f4m_14123b710

// @f4 0x14123b720
// CombatAIFormulas::CalcOffensiveMultOffset   combataiformulas.cpp:51
namespace f4m_14123b730 {
extern "C" void* Actor_GetCombatStyle(void* self);

extern "C" float CombatAIFormulas_CalcOffensiveMultOffset(void* self)
{
    void* a = Actor_GetCombatStyle(self);
    float value = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(a) + 0x20);
    void* b = Actor_GetCombatStyle(self);
    value -= *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(b) + 0x24);
    return value;
}
}   // namespace f4m_14123b730

// @f4 0x14123b760
// CombatAIFormulas::CalcDefensiveMultOffset   combataiformulas.cpp:59
namespace f4m_14123b770 {
extern "C" void* Actor_GetCombatStyle(void* self);

extern "C" float CombatAIFormulas_CalcDefensiveMultOffset(void* self)
{
    void* a = Actor_GetCombatStyle(self);
    float hi = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(a) + 0x24);
    void* b = Actor_GetCombatStyle(self);
    float lo = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(b) + 0x20);
    return hi - lo;
}
}   // namespace f4m_14123b770

// @f4 0x14123b7a0
// CombatAIFormulas::CalcModifiedOffensiveMult   combataiformulas.cpp:67
namespace f4m_14123b7b0 {
extern "C" void* Actor_GetCombatStyle(void* self);
extern "C" float CombatAIFormulas_CalcGroupOffensiveMult(void* self);
extern "C" float DAT_14371cbe0;

extern "C" float CombatAIFormulas_CalcModifiedOffensiveMult(void* self)
{
    void* obj = Actor_GetCombatStyle(self);
    float xmm6 = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(obj) + 0x20);
    float xmm0 = CombatAIFormulas_CalcGroupOffensiveMult(self);
    float xmm1 = DAT_14371cbe0;
    if (!(xmm0 > xmm1)) {
        xmm0 = xmm1;
    }
    return xmm0 * xmm6;
}
}   // namespace f4m_14123b7b0

// @f4 0x14123b7f0
// CombatAIFormulas::CalcModifiedOffensiveMultOffset   combataiformulas.cpp:80
namespace f4m_14123b800 {
struct Actor;
struct MovementType;

struct MovementTuning
{
    const void* vtable;
    uint32_t referenceCount;
    const char* name;
    MovementType* type;
    float scale;
    float offset;
};

extern float DAT_14371cbe0;
const MovementTuning* Actor_GetCombatStyle(const Actor* actor);
float CombatAIFormulas_CalcGroupOffensiveMult(const Actor* actor);

float CombatAIFormulas_CalcModifiedOffensiveMultOffset(const Actor* actor)
{
    const float scale = Actor_GetCombatStyle(actor)->scale;
    float movement = CombatAIFormulas_CalcGroupOffensiveMult(actor);
    const float minimum = DAT_14371cbe0;
    if (!(movement > minimum))
    {
        movement = minimum;
    }
    const MovementTuning* tuning = Actor_GetCombatStyle(actor);
    return movement * scale - tuning->offset;
}
}   // namespace f4m_14123b800

// @f4 0x14123b860
// CombatAIFormulas::CalcModifiedDefensiveMultOffset   combataiformulas.cpp:88
namespace f4m_14123b870 {
extern "C" void* Actor_GetCombatStyle(void* self);
extern "C" float CombatAIFormulas_CalcGroupOffensiveMult(void* self);
extern "C" float DAT_14371cbe0;

extern "C" float CombatAIFormulas_CalcModifiedDefensiveMultOffset(void* self)
{
    void* a = Actor_GetCombatStyle(self);
    float xmm6 = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(a) + 0x24);
    void* b = Actor_GetCombatStyle(self);
    float xmm7 = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(b) + 0x20);
    float xmm0 = CombatAIFormulas_CalcGroupOffensiveMult(self);
    float xmm1 = DAT_14371cbe0;
    if (!(xmm0 > xmm1)) {
        xmm0 = xmm1;
    }
    xmm0 = xmm0 * xmm7;
    xmm6 = xmm6 - xmm0;
    return xmm6;
}
}   // namespace f4m_14123b870

// @f4 0x14123b8d0
// CombatAIFormulas::CalcGroupOffensiveMult   combataiformulas.cpp:96
namespace f4m_14123b8e0 {
class TESCombatStyle {
public:
    uint8_t unk000[0x28];
    float fOffensiveMult;
};
class CombatTargetLocation;
bool CombatTargetLocation_CheckAngle(const CombatTargetLocation* pLoc, const NiPoint3& akOrigin, const NiPoint3& akTarget, float afAngle);
struct ActorHandle { uint32_t iBits; };
class Actor {
public:
    uint8_t unk000[0x14];
    uint32_t uiHandle;
    uint8_t unk018[0xd0 - 0x18];
    NiPoint3 kLocation;
    uint8_t unkdc[0x380 - 0xdc];
    uint32_t uiProcessStamp;
    uint8_t unk384[0x490 - 0x384];
};
class PlayerCharacter : public Actor {
public:
    uint8_t unk490[0xcc4 - 0x490];
    uint32_t uiGroupCount;
};
class CombatTargetMap;
CombatTargetLocation* CombatTargetMap_GetReservedTargetLocation(const CombatTargetMap* pMap, uint32_t auiID, const ActorHandle& arHandle);
ActorHandle* BSPointerHandleManagerInterface_GetCurrentHandle(ActorHandle* apOut, const Actor* apActor);
TESCombatStyle* Actor_GetCombatStyle(const Actor* apActor);
bool Actor_IsPointInAimCone(const Actor* pActor, const NiPoint3& akPoint, float afAngle);
extern uint32_t hPlayer;
extern PlayerCharacter* pPlayer;
extern CombatTargetMap* DAT_145ad8390;
extern const float DAT_142c48d60;
extern const float DAT_14371cbf8;
extern const float DEG_1_f;
extern const float DAT_142c49180;
class CombatAIFormulas {
public:
    static float CalcGroupOffensiveMult(const Actor* apActor);
};
// src: PC_PDB_2019 0x14123b8e0
float CombatAIFormulas::CalcGroupOffensiveMult(const Actor* apActor)
{
    float fMult = DAT_142c48d60;
    if (apActor->uiProcessStamp == hPlayer && pPlayer->uiGroupCount > 1) {
        TESCombatStyle* pStyle = Actor_GetCombatStyle(apActor);
        if (pStyle->fOffensiveMult < fMult) {
            float fCone = DEG_1_f * DAT_14371cbf8 * DAT_142c49180;
            if (Actor_IsPointInAimCone(pPlayer, apActor->kLocation, fCone)) {
                ActorHandle kHandle;
                uint32_t uiPlayerID = pPlayer->uiHandle;
                CombatTargetLocation* pLoc = CombatTargetMap_GetReservedTargetLocation(DAT_145ad8390, uiPlayerID, *BSPointerHandleManagerInterface_GetCurrentHandle(&kHandle, apActor));
                if (pLoc) {
                    if (!CombatTargetLocation_CheckAngle(pLoc, pPlayer->kLocation, apActor->kLocation, fMult))
                        return powf(pStyle->fOffensiveMult, (float)pPlayer->uiGroupCount - fMult);
                }
                return fMult;
            }
            return powf(pStyle->fOffensiveMult, (float)pPlayer->uiGroupCount - fMult);
        } else {
            return fMult;
        }
    }
    return fMult;
}
}   // namespace f4m_14123b8e0

// @f4 0x14123ba20
// CombatAIFormulas::Interpolate   combataiformulas.cpp:127
namespace f4m_14123ba30 {
// Linear interpolation from start to end by t, with t passed first.  src: reasoned name
float LerpByFactor(float t, float start, float end)
{
    return (end - start) * t + start;
}
}   // namespace f4m_14123ba30

// @f4 0x14123ba80
// CombatAIFormulas::Interpolate   combataiformulas.cpp:150
namespace f4m_14123ba90 {
// Blends between the two ranges depending on the factor.  src: reasoned name
float CombatAIFormulas_Interpolate(float fFactor, float fFrom, float fMiddle, float fTo)
{
    float fResult;

    if (fFactor > 0.0f)
        fResult = (fTo - fMiddle) * fFactor + fMiddle;
    else
        fResult = (fMiddle - fFrom) * (fFactor + 1.0f) + fFrom;

    return fResult;
}
}   // namespace f4m_14123ba90

// @f4 0x14123bb40
// CombatAIFormulas::Approach   combataiformulas.cpp:185
namespace f4m_14123bb50 {
// Linear interpolation from start to end by t.  src: reasoned name
float Lerp(float start, float end, float t)
{
    return (end - start) * t + start;
}
}   // namespace f4m_14123bb50

// @f4 0x14123bb60
// <lambda_b234320dd108571be0a9083bc9c196d4>::operator()   combatmathutilities.h:346
namespace f4m_14123bb70 {
// A comparer whose test is whether a 16-bit key equals the value it is given.
struct KeyComparer
{
	bool lambda_b234320d_op_call(const unsigned short& a_key, unsigned short a_value) const;
};

bool KeyComparer::lambda_b234320d_op_call(const unsigned short& a_key, unsigned short a_value) const
{
	return a_key == a_value;
}
}   // namespace f4m_14123bb70

// @f4 0x14123bb70
// <lambda_b234320dd108571be0a9083bc9c196d4>::<helper_func_cdecl>   combatmathutilities.h:346
namespace f4m_14123bb80 {
struct UnkObject_14123bb80 {
    uint16_t unk00;
};

// Compares the object's 16-bit value with a candidate.
bool lambda_b234320d(UnkObject_14123bb80* obj, uint16_t candidate)
{
    return obj->unk00 == candidate;
}
}   // namespace f4m_14123bb80

// @f4 0x14123bb80
// <lambda_b234320dd108571be0a9083bc9c196d4>::operator bool (__cdecl*)(CombatMathUtilities::GenericShape const &,unsigned short)   combatmathutilities.h:346
namespace f4m_14123bb90 {
// A global singleton instance.
extern char lambda_b234320d_2[];

// Returns the global instance at lambda_b234320d_2.
void* lambda_b234320d_operator_bool_cdecl_CombatMathUtilities_GenericShape_const_unsigned_short()
{
    return lambda_b234320d_2;
}
}   // namespace f4m_14123bb90

// @f4 0x14123bb90
// <lambda_463b270b6bccb2268be298d337ebecc4>::<lambda_463b270b6bccb2268be298d337ebecc4>   combatpathingrequest.h:70
namespace f4m_14123bba0 {
void* lambda_463b270b_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_14123bba0

// @f4 0x14123bba0
// <lambda_463b270b6bccb2268be298d337ebecc4>::operator()   combatpathingrequest.h:70
namespace f4m_14123bbb0 {
struct Node_14123bbb0
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_14123bbb0* a_node, Node_14123bbb0* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef_14123bbb0
{
    Node_14123bbb0* node;
};

uint32_t lambda_463b270b_op_call(NodeRef_14123bbb0* a_this, Node_14123bbb0* a_node)
{
    if ((a_node->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_14123bbb0

// @f4 0x14123bc10
// <lambda_5c6f8434d0df104b63c34ca2127bcaee>::operator()   combatpathingrequest.h:71
namespace f4m_14123bc20 {
struct Node_14123bc20
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_14123bc20* a_node, Node_14123bc20* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef_14123bc20
{
    Node_14123bc20* node;
};

uint32_t lambda_5c6f8434_op_call(NodeRef_14123bc20* a_this, Node_14123bc20* a_node)
{
    if ((a_node->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_14123bc20

// @f4 0x14123bc80
// <lambda_fca7c64524e15c5279c28a96c2171396>::operator()   combatpathingrequest.h:72
namespace f4m_14123bc90 {
struct Node_14123bc90 {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*PredFn_14123bc90)(Node_14123bc90*, Node_14123bc90*);
extern PredFn_14123bc90** CombatMathUtilities_pCheckIntersectionFunctionArray;

// src: reasoned name (evaluate node predicate via 2D dispatch table)
int lambda_fca7c645_op_call(Node_14123bc90** a, Node_14123bc90* b) {
    if ((b->flags & 0x80) != 0) {
        Node_14123bc90* n = *a;
        if (CombatMathUtilities_pCheckIntersectionFunctionArray[b->type][n->type](b, n) != ((b->flags & 1) != 0)) {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_14123bc90

// @f4 0x14123bcf0
// <lambda_e0b06ff4b4a2bfd20f1ab09989415214>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14123bd00 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_e0b06ff4_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14123bd00

// @f4 0x14123bd70
// <lambda_f7b691ae79584b5ae6ca4529a6885751>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14123bd80 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_f7b691ae_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14123bd80

// @f4 0x14123be00
// <lambda_133d217a216a0e37652e929fce09d15d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14123be10 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_133d217a_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14123be10

// @f4 0x14123be20
// <lambda_133d217a216a0e37652e929fce09d15d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14123be30 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_133d217a(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14123be30

// @f4 0x14123be70
// <lambda_e285622f8e1c70fbe72e52cdfc34155b>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14123be80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_e285622f_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14123be80

// @f4 0x14123bec0
// <lambda_e285622f8e1c70fbe72e52cdfc34155b>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14123bed0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_e285622f(ManagedObject* const& object)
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
}   // namespace f4m_14123bed0

// @f4 0x142ac1730
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142ac1740 {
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
}   // namespace f4m_142ac1740

// @f4 0x142ac1760
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142ac1770 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142ac1770

// @f4 0x142ac1770
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142ac1780 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142ac1780

// @f4 0x142ac1780
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142ac1790 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142ac1790

// @f4 0x142ac1790
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142ac17a0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142ac17a0

// @f4 0x142ac17a0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ac17b0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142ac17b0

// @f4 0x142ac17c0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ac17d0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ac17d0

// @f4 0x142ac17e0
// `dynamic initializer for 'DEG_360''   bscoremath.h:58
namespace f4m_142ac17f0 {
extern float DEG_1_f;
extern float DAT_142c66a6c;
extern float DEG_360_f;

void init_DEG_360()
{
	DEG_360_f = DAT_142c66a6c * DEG_1_f;
}
}   // namespace f4m_142ac17f0

// @f4 0x142ac1800
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ac1810 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ac1810

// @f4 0x142ac1810
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ac1820 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ac1820

// @f4 0x142ac1830
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ac1840 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ac1840

// @f4 0x142ac1850
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ac1860 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ac1860

// @f4 0x142ac1870
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ac1880 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ac1880

// @f4 0x142ac1890
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ac18a0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145adac34;
extern float DAT_145adac38;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145adac34 = fBS2HkScaleSC_f;
	DAT_145adac38 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ac18a0

// @f4 0x142ac18c0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ac18d0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145adac24;
extern float DAT_145adac28;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145adac24 = fHk2BSScaleSC;
	DAT_145adac28 = fHk2BSScaleSC;
}
}   // namespace f4m_142ac18d0

// @f4 0x142bedf20
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bedf30 {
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
}   // namespace f4m_142bedf30

// @f4 0x142bedf80
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bedf90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bedf90

// @f4 0x142bedf90
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bedfa0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bedfa0

// @f4 0x142bedfa0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bedfb0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bedfb0
