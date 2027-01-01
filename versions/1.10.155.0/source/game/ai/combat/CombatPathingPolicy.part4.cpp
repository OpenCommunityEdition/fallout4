#include "f4_common.h"
#include "BSTArray.h"
#include <float.h>
#include <stdint.h>
#include <stddef.h>
#include <intrin.h>
#include "BSTSmartPointer_BSPathingCell_BSTSmartPointerIntrusiveRefCount.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include <cstdint>
#include <type_traits>
#include "MemoryManager.h"

// @f4 0x1411ec740
// CombatPathingGoalPolicyLocation::SetupGoal   combatpathingpolicy.cpp:35
namespace f4m_1411ec750 {
extern float DAT_142c4b1c4;

extern "C" void FindTriangleForLocationTraversableFilter_ctor(void* filter, uint8_t flags, float height, float radius);
extern "C" bool BSPathingLocation_ResolveNavMeshInfo(void* location, void* filter);
extern "C" bool BSPathingLocation_GetFastNavMeshTriLocation(const void* location, void* result);

struct BSFastNavmeshTriLocation {
    uint64_t tri;
    uint16_t flags;
    uint8_t pad0A[6];
    float position[3];
};

struct FindTriangleForLocationTraversableFilter {
    uint8_t data[0x20];
};

struct CombatPathingRequest {
    uint8_t data[0xdc];
    uint8_t flagsByte;
    uint8_t padDD[0x23];
};

struct CombatPathingGoalPolicy {
    uint8_t data[8];
};

class CombatPathingGoalPolicyLocation : public CombatPathingGoalPolicy {
public:
    void SetupGoal(CombatPathingRequest* apRequest);
    BSFastNavmeshTriLocation Goal;
};

// src: PC_PDB_2019 0x1411ec750
void CombatPathingGoalPolicyLocation::SetupGoal(CombatPathingRequest* apRequest)
{
    FindTriangleForLocationTraversableFilter filter;
    FindTriangleForLocationTraversableFilter_ctor(&filter, apRequest->flagsByte, 0.0f, DAT_142c4b1c4);

    void* location = reinterpret_cast<uint8_t*>(apRequest) + 0x58;
    if (!BSPathingLocation_ResolveNavMeshInfo(location, &filter) || !BSPathingLocation_GetFastNavMeshTriLocation(location, &Goal)) {
        float x = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(location) + 0);
        float y = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(location) + 4);
        float z = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(location) + 8);
        Goal.tri = 0;
        Goal.flags = 0xffff;
        Goal.position[0] = x;
        Goal.position[1] = y;
        Goal.position[2] = z;
    }
}
}   // namespace f4m_1411ec750

// @f4 0x1411ec7d0
// CombatPathingGoalPolicyStandard::Setup   combatpathingpolicy.cpp:49
namespace f4m_1411ec7e0 {
struct FUN_1411ec7e0_Part
{
    uint8_t data[8];
};

void BSPathingLocation_GetFastNavMeshTriLocation(FUN_1411ec7e0_Part* source, void* destination);

struct FUN_1411ec7e0_Shared
{
    uint8_t            unk00[0x80];
    FUN_1411ec7e0_Part part; // 0x80
};

struct FUN_1411ec7e0_Owner
{
    uint8_t               unk000[0x168];
    FUN_1411ec7e0_Shared* shared; // 0x168
};

// Reasoned: a view bound to an owner; copies the owner's shared part into itself.
struct FUN_1411ec7e0_View
{
    void CombatPathingGoalPolicyStandard_Setup(FUN_1411ec7e0_Owner* owner);

    FUN_1411ec7e0_Owner* owner; // 0x00
    uint8_t              data[8]; // 0x08
};

void FUN_1411ec7e0_View::CombatPathingGoalPolicyStandard_Setup(FUN_1411ec7e0_Owner* o)
{
    owner = o;
    BSPathingLocation_GetFastNavMeshTriLocation(&o->shared->part, data);
}
}   // namespace f4m_1411ec7e0

// @f4 0x1411ec7f0
// CombatPathingSearchPolicyStandard::CanCrossEdge   combatpathingpolicy.cpp:187
namespace f4m_1411ec800 {
class BSNavmesh;
class BSPathingLockData;
class CombatPathingRequest;
class CombatNavmeshSearch;

// The kind of record an edge's extra information entry carries.
// 1 and 2 are the two directions of a one-way ledge edge: a backward search blocks the other direction.
enum EDGE_EXTRA_INFO_TYPE
{
    EDGE_EXTRA_INFO_NONE = -1,
    EDGE_EXTRA_INFO_PORTAL = 0,
    EDGE_EXTRA_INFO_LEDGE_UP = 1,
    EDGE_EXTRA_INFO_LEDGE_DOWN = 2,
};

// The flags of a navmesh triangle (BSNavmeshTriangle::usTriangleFlags).
enum BSNavmeshTriangleFlags
{
    NAVMESH_TRIANGLE_NO_LARGE_ACTOR = 0x01,
    NAVMESH_TRIANGLE_SWIM_WATER = 0x04,
    NAVMESH_TRIANGLE_DOOR = 0x08,
    NAVMESH_TRIANGLE_FLOAT_WATER = 0x10,
};

struct BSNavmeshTriangle
{
    unsigned short usVertex[3];        // 0x00
    unsigned short usEdgeExtraInfo[3]; // 0x06
    unsigned int unk0C;                // 0x0c
    unsigned int uiDoorEdges;          // 0x10
    unsigned short usTriangleFlags;    // 0x14
    unsigned short unk16;              // 0x16
};

struct BSFastNavmeshTriHandle
{
    BSNavmesh* pNavMesh;       // 0x00
    unsigned short usTriangle; // 0x08
    unsigned short unk0A;      // 0x0a
    unsigned int unk0C;        // 0x0c
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle
{
    int iEdgeIndex; // 0x10
};

class BSNavmesh
{
public:
    static EDGE_EXTRA_INFO_TYPE GetEdgeType(const BSFastNavmeshEdgeHandle& arEdge);

    void* unk00;                   // 0x00
    void* unk08;                   // 0x08
    void* unk10;                   // 0x10
    void* unk18;                   // 0x18
    void* unk20;                   // 0x20
    BSNavmeshTriangle* pTriangles; // 0x28
};

namespace BSPathingLockDataUtils
{
    bool CanActorOpenClosedDoorsOnNavmeshTriangle(BSNavmesh& arNavmesh, unsigned short ausTriangle,
                                                  const BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount>& arspLockData,
                                                  float& arfCost);
}

template<> class BSTSmartPointer<BSPathingLockData, ::BSTSmartPointerIntrusiveRefCount>
{
public:
    BSPathingLockData* pPtr; // 0x0
};

class CombatPathingRequest
{
public:
    void* unk00;     // 0x00
    void* unk08;     // 0x08
    void* unk10;     // 0x10
    void* unk18;     // 0x18
    void* unk20;     // 0x20
    void* unk28;     // 0x28
    void* unk30;     // 0x30
    void* unk38;     // 0x38
    void* unk40;     // 0x40
    void* unk48;     // 0x48
    void* unk50;     // 0x50
    void* unk58;     // 0x58
    void* unk60;     // 0x60
    void* unk68;     // 0x68
    void* unk70;     // 0x70
    void* unk78;     // 0x78
    void* unk80;     // 0x80
    void* unk88;     // 0x88
    void* unk90;     // 0x90
    void* unk98;     // 0x98
    void* unkA0;     // 0xa0
    void* unkA8;     // 0xa8
    void* unkB0;     // 0xb0
    void* unkB8;     // 0xb8
    void* unkC0;     // 0xc0
    void* unkC8;     // 0xc8
    BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount> spLockData; // 0xd0
};

class CombatPathingSearchPolicy
{
public:
    CombatNavmeshSearch* pSearch; // 0x00
};

class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy
{
public:
    bool CanCrossEdge(const BSFastNavmeshEdgeHandle& arStartEdge, const BSFastNavmeshEdgeHandle& arEndEdge) const;

    CombatPathingRequest* pRequest; // 0x08
    bool bBackwardSearch;           // 0x10
    bool bLargeActor;               // 0x11
    bool bCanWalk;                  // 0x12
    bool bCanSwim;                  // 0x13
    bool bCanFloat;                 // 0x14
};

// Checks the destination triangle's traversal flags and, for a door triangle, whether the actor can open it.
// Q14: an inlined static helper with the four flag checks in a single `||` chain places the shared `return false`
// block after the walk check and lets the edge check jump forward to it.
static inline bool CanCrossTriangle(const CombatPathingSearchPolicyStandard& arPolicy, const BSFastNavmeshEdgeHandle& arEndEdge, float& arfIgnore)
{
    const BSNavmeshTriangle& rTriangle = arEndEdge.pNavMesh->pTriangles[arEndEdge.usTriangle];
    if ((arPolicy.bLargeActor && (rTriangle.usTriangleFlags & NAVMESH_TRIANGLE_NO_LARGE_ACTOR)) ||
        (!arPolicy.bCanSwim && !arPolicy.bCanFloat && (rTriangle.usTriangleFlags & NAVMESH_TRIANGLE_SWIM_WATER)) ||
        (!arPolicy.bCanFloat && (rTriangle.usTriangleFlags & NAVMESH_TRIANGLE_FLOAT_WATER)) ||
        (!arPolicy.bCanWalk && !(rTriangle.usTriangleFlags & (NAVMESH_TRIANGLE_SWIM_WATER | NAVMESH_TRIANGLE_FLOAT_WATER))))
        return false;
    if (rTriangle.usTriangleFlags & NAVMESH_TRIANGLE_DOOR)
    {
        if (!arPolicy.pRequest)
            return false;
        return BSPathingLockDataUtils::CanActorOpenClosedDoorsOnNavmeshTriangle(*arEndEdge.pNavMesh, arEndEdge.usTriangle, arPolicy.pRequest->spLockData, arfIgnore);
    }
    return true;
}

// src: PC_PDB_2019 0x1411ec800
bool CombatPathingSearchPolicyStandard::CanCrossEdge(const BSFastNavmeshEdgeHandle& arStartEdge, const BSFastNavmeshEdgeHandle& arEndEdge) const
{
    float fignore = 0.0f;
    // A one-way edge may only be crossed in the direction of the search.
    // Q14: widening GetEdgeType's return value through a 64-bit integer keeps the call result in edx
    // and allocates eax to the ternary expression (`mov edx, eax; xor eax, eax; ...; cmp edx, eax`).
    const long long iEdgeType = static_cast<long long>(BSNavmesh::GetEdgeType(arStartEdge));
    if (static_cast<EDGE_EXTRA_INFO_TYPE>(iEdgeType) == (bBackwardSearch ? EDGE_EXTRA_INFO_LEDGE_DOWN : EDGE_EXTRA_INFO_LEDGE_UP))
        return false;
    return CanCrossTriangle(*this, arEndEdge, fignore);
}
}   // namespace f4m_1411ec800

// @f4 0x1411ecd50
// CombatPathingSearchPolicyStandard::Setup   combatpathingpolicy.cpp:63
namespace f4m_1411ecd60 {
// src: reasoned (flags at 0xDC)
struct Data_1411ecd60
{
    uint8_t unk000[0xDC];
    bool    flag0 : 1; // 0xDC
    bool    flag1 : 1;
    bool    flag2 : 1;
    bool    flag3 : 1;
};

// src: reasoned
struct Source_1411ecd60
{
    uint8_t         unk000[0x170];
    Data_1411ecd60* data; // 0x170
};

bool BSPathingRequest_GetLargeCreature(Data_1411ecd60* data);

// src: reasoned
struct State_1411ecd60
{
    void CombatPathingSearchPolicyStandard_Setup(Source_1411ecd60* source);

    Source_1411ecd60* source; // 0x00
    Data_1411ecd60*   data;   // 0x08
    uint8_t           unk10;
    bool              valid;  // 0x11
    bool              flag0;  // 0x12
    bool              flag1;  // 0x13
    bool              flag3;  // 0x14
};

// Captures the source, its data and the data's flags.
void State_1411ecd60::CombatPathingSearchPolicyStandard_Setup(Source_1411ecd60* s)
{
    source = s;
    data = s->data;
    valid = BSPathingRequest_GetLargeCreature(data);
    flag0 = data->flag0;
    flag1 = data->flag1;
    flag3 = data->flag3;
}
}   // namespace f4m_1411ecd60

// @f4 0x1411ecdb0
// CombatPathingSearchPolicyStandard::Setup   combatpathingpolicy.cpp:72
namespace f4m_1411ecdc0 {
uint64_t BSPathingRequest_GetLargeCreature(uint64_t);

void CombatPathingSearchPolicyStandard_Setup_2(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg2;
    const uint64_t callResult1 = BSPathingRequest_GetLargeCreature(arg2);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    *reinterpret_cast<uint8_t*>(arg1 + 0x11) = static_cast<uint8_t>(callResult1);
    const uint8_t value5 = *reinterpret_cast<const uint8_t*>(value3 + 0xdc);
    *reinterpret_cast<uint8_t*>(arg1 + 0x12) = (static_cast<uint8_t>(static_cast<uint32_t>(value5)) & 1);
    const uint8_t value7 = *reinterpret_cast<const uint8_t*>(value3 + 0xdc);
    *reinterpret_cast<uint8_t*>(arg1 + 0x13) = ((static_cast<uint8_t>(static_cast<uint32_t>(value7)) >> 1) & 1);
    const uint8_t value9 = *reinterpret_cast<const uint8_t*>(value3 + 0xdc);
    *reinterpret_cast<uint8_t*>(arg1 + 0x14) = ((static_cast<uint8_t>(static_cast<uint32_t>(value9)) >> 3) & 1);
}
}   // namespace f4m_1411ecdc0

// @f4 0x1411ece10
// CombatPathingSearchPolicyStandard::Setup   combatpathingpolicy.cpp:83
namespace f4m_1411ece20 {
// Actor queried for its combat state; the ninety-first virtual function is one of the queries.
class Actor
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void Slot68();
    virtual void Slot69();
    virtual void Slot70();
    virtual void Slot71();
    virtual void Slot72();
    virtual void Slot73();
    virtual void Slot74();
    virtual void Slot75();
    virtual void Slot76();
    virtual void Slot77();
    virtual void Slot78();
    virtual void Slot79();
    virtual void Slot80();
    virtual void Slot81();
    virtual void Slot82();
    virtual void Slot83();
    virtual void Slot84();
    virtual void Slot85();
    virtual void Slot86();
    virtual void Slot87();
    virtual void Slot88();
    virtual void Slot89();
    virtual bool IsInCombatState();
};

bool Actor_UsesLargeActorPathing(Actor* actor);
bool Actor_DoesWalk(Actor* actor);
bool Actor_FightsInWater(Actor* actor);

// Cached state flags of an actor.
struct ActorStateSnapshot
{
    uint8_t pad00[0x11];
    bool flag11;  // 0x11
    bool flag12;  // 0x12
    bool flag13;  // 0x13
    bool flag14;  // 0x14

    void CombatPathingSearchPolicyStandard_Setup_3(Actor* actor);
};

// Records the actor's state flags, if there is an actor.
void ActorStateSnapshot::CombatPathingSearchPolicyStandard_Setup_3(Actor* actor)
{
    if (actor)
    {
        flag11 = Actor_UsesLargeActorPathing(actor);
        flag12 = Actor_DoesWalk(actor);
        flag13 = Actor_FightsInWater(actor);
        flag14 = actor->IsInCombatState();
    }
}
}   // namespace f4m_1411ece20

// @f4 0x1411ecfb0
// CombatPathingSearchPolicyStandard::LoadGame   combatpathingpolicy.cpp:231
namespace f4m_1411ecfc0 {
// Stand-in types for the objects this routine touches.  It takes a ref-counted
// resource from a local resolver object, records it on the owner and streams a
// fixed identifier from the owner to a sink.
struct ResultObj;

// vtable of the ref-counted value returned by the local resolver
struct ResultVtbl {
    void (*destroy)(ResultObj* self, int flag);
};

struct ResultObj {
    ResultVtbl* vtbl;
    volatile long refCount;
};

struct ResolverObj;

struct ResolverVtbl {
    void (*slot0)();
    void (*slot1)();
    void (*slot2)();
    void (*slot3)();
    void (*slot4)();
    void (*slot5)();
    void (*slot6)();
    void (*slot7)();
    void (*slot8)();
    void (*slot9)();
    void (*slot10)();
    void (*slot11)();
    void (*slot12)();
    void (*get)(ResolverObj* self, ResultObj** out);
};

struct ResolverObj {
    ResolverVtbl* vtbl;
    char reserved[8];
};

// owner object passed in rcx
struct OwnerObj {
    void* unused0;
    ResultObj* result;
    char identifier[5];
};

struct SinkObj;

void PathingStreamLoadGame_ctor(ResolverObj* resolver);
void PathingStreamLoadGame_dtor(ResolverObj* resolver);
void BGSLoadGameBuffer_LoadDataEndian(SinkObj* sink, const char* data, int length, int flags);

// CombatPathingSearchPolicyStandard_LoadGame
void CombatPathingSearchPolicyStandard_LoadGame(OwnerObj* owner, SinkObj* sink)
{
    ResolverObj resolver;
    PathingStreamLoadGame_ctor(&resolver);

    ResultObj* result = nullptr;
    resolver.vtbl->get(&resolver, &result);
    owner->result = result;

    BGSLoadGameBuffer_LoadDataEndian(sink, &owner->identifier[0], 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(sink, &owner->identifier[1], 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(sink, &owner->identifier[2], 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(sink, &owner->identifier[3], 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(sink, &owner->identifier[4], 1, 1);

    ResultObj* held = result;
    if (held != nullptr) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            held->vtbl->destroy(held, 1);
    }

    PathingStreamLoadGame_dtor(&resolver);
}
}   // namespace f4m_1411ecfc0

// @f4 0x1411ed0a0
// <lambda_9da8b514ce57ab758c4a439af4649d0a>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1411ed0b0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_9da8b514_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1411ed0b0

// @f4 0x1411ed1b0
// <lambda_05016cf5479337f5df176f8493b68876>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1411ed1c0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_05016cf5_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1411ed1c0

// @f4 0x1411ed1d0
// <lambda_05016cf5479337f5df176f8493b68876>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1411ed1e0 {
// The engine-wide object the registration is sent to.
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool lambda_05016cf5(void* item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1411ed1e0

// @f4 0x142ac05d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142ac05e0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142ac05e0

// @f4 0x142ac0630
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ac0640 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ac0640

// @f4 0x142ac06b0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ac06c0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ada5b4;
extern float DAT_145ada5b8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145ada5b4 = fBS2HkScaleSC_f;
	DAT_145ada5b8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ac06c0

// @f4 0x142ac06e0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ac06f0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ada5a4;
extern float DAT_145ada5a8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145ada5a4 = fHk2BSScaleSC;
	DAT_145ada5a8 = fHk2BSScaleSC;
}
}   // namespace f4m_142ac06f0

// @f4 0x142bed980
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bed990 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bed990
