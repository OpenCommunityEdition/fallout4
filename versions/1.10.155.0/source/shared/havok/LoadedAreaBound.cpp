#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>
#include <stdint.h>
#include "NiRefObject.h"
#include "hknpCollisionTypes.h"
#include "hkPlanarPrelude.h"
#include <string.h>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <xmmintrin.h>

// @f4 0x1406364a0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406364b0 {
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
}   // namespace f4m_1406364b0

// @f4 0x1406364f0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140636500 {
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
}   // namespace f4m_140636500

// @f4 0x140636540
// LoadedAreaBound::LoadedAreaBound   loadedareabound.cpp:87
namespace f4m_140636550 {
// LoadedAreaBound default constructor.

// src: PDB 1.10.155
extern long NiRefObject_ms_uiObjects;
extern __m128 DAT_143828660;
extern uint64_t LoadedAreaBound_pBoundCollisionsAS;
extern uint64_t DAT_1459db708;
extern uint64_t DAT_1459db710;
extern uint64_t DAT_1459db718;
extern uint64_t DAT_1459db720;
extern uint64_t DAT_1459db728;

class NiRefObject
{
public:
    NiRefObject() : refCount(0)
    {
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    }
    virtual ~NiRefObject();

    uint32_t refCount;
};

class LoadedAreaBound : public NiRefObject
{
public:
    LoadedAreaBound();
    virtual ~LoadedAreaBound();

private:
    __m128 m_bound;
    __m128 m_negatedBound;
    void* m_unk30;
    void* m_unk38;
    uint8_t m_unk40;
};

// src: PDB 1.10.155
LoadedAreaBound::LoadedAreaBound()
    : m_unk30(0)
    , m_unk38(0)
    , m_unk40(0)
{
    LoadedAreaBound_pBoundCollisionsAS = 0;
    DAT_1459db708 = 0;
    DAT_1459db710 = 0;
    DAT_1459db718 = 0;
    DAT_1459db720 = 0;
    DAT_1459db728 = 0;

    m_bound = DAT_143828660;

    __m128i sign = _mm_setzero_si128();
    sign = _mm_insert_epi16(sign, 0x8000, 1);
    __m128 mask = _mm_castsi128_ps(_mm_shuffle_epi32(sign, 0));

    m_negatedBound = _mm_xor_ps(m_bound, mask);
}
}   // namespace f4m_140636550

// @f4 0x1406365d0
// LoadedAreaBound::~LoadedAreaBound   loadedareabound.cpp:95
namespace f4m_1406365e0 {
class LoadedAreaBound;
void LoadedAreaBound_dtor(uint8_t *self);
class LoadedAreaBound {
    friend void LoadedAreaBound_dtor(uint8_t *self);
protected:
    void ClearBound(unsigned int);
};

extern uint8_t DAT_142c4cc38;
extern uint8_t DAT_142cbef10;
extern uint64_t LoadedAreaBound_HitListS;
extern uint32_t DAT_1459db778;
extern uint8_t NiRefObject_ms_uiObjects;
extern __declspec(thread) uint32_t etMemContextS;

void BSTArrayHeapAllocator_Deallocate(uint8_t *);

void LoadedAreaBound_dtor(uint8_t *self)
{
    struct { uint32_t v; } w_v1;
    uint32_t v3;

    *(uint8_t ***)self = (uint8_t **)(&DAT_142cbef10);
    w_v1.v = etMemContextS;
    v3 = 0;
    etMemContextS = 0x32;
    do {
        ((LoadedAreaBound *)(self))->ClearBound(v3);
        v3 = v3 + 1;
    } while (v3 < 6);
    if (LoadedAreaBound_HitListS != 0) {
        BSTArrayHeapAllocator_Deallocate((uint8_t *)&LoadedAreaBound_HitListS);
        DAT_1459db778 = 0;
    }
    etMemContextS = w_v1.v;
    *(uint8_t ***)self = (uint8_t **)(&DAT_142c4cc38);
    _InterlockedDecrement((long *)&NiRefObject_ms_uiObjects);
    return;
}
}   // namespace f4m_1406365e0

// @f4 0x140637130
// LoadedAreaBound::Clear   loadedareabound.cpp:594
namespace f4m_140637140 {
extern uint64_t LoadedAreaBound_HitListS;
extern uint32_t DAT_1459db778;
extern float LoadedAreaBound_MaxExtent;
extern float DAT_1459db784;
extern float DAT_1459db788;
extern float LoadedAreaBound_MinExtent;
extern float DAT_1459db794;
extern float DAT_1459db798;
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
void LoadedAreaBound_ClearBound(uint64_t, uint32_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);

void LoadedAreaBound_Clear(int64_t argument1)

{
  uint32_t value1;
  
  *(uint64_t *)(argument1 + 0x30) = 0;
  value1 = 0;
  do {
    LoadedAreaBound_ClearBound((uint64_t)(argument1),(uint32_t)(value1));
    value1 = value1 + 1;
  } while (value1 < 6);
  LoadedAreaBound_MaxExtent = NiPoint3_ZERO;
  DAT_1459db784 = DAT_145c08da4;
  DAT_1459db788 = DAT_145c08da8;
  LoadedAreaBound_MinExtent = NiPoint3_ZERO;
  DAT_1459db794 = DAT_145c08da4;
  DAT_1459db798 = DAT_145c08da8;
  if (LoadedAreaBound_HitListS != 0) {
    BSTArrayHeapAllocator_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(&LoadedAreaBound_HitListS)));
    DAT_1459db778 = 0;
  }
  return;
}
}   // namespace f4m_140637140

// @f4 0x1406371e0
// LoadedAreaBound::InitSDM   loadedareabound.cpp:435
namespace f4m_1406371f0 {
// addr: 0x1406371f0
// src: reasoned, PC_PDB_2019 0x1406371f0 (LoadedAreaBound::InitSDM, local shapeBuildConfig)

extern __declspec(thread) int etMemContextS;

struct MemContextScope_1406371f0
{
    int saved;
    MemContextScope_1406371f0(int ctx) throw() : saved(etMemContextS) { etMemContextS = ctx; }
    ~MemContextScope_1406371f0() throw() { etMemContextS = saved; }
};

struct hkVector4f_1406371f0
{
    float v[4];
};

struct hkReferencedObject_1406371f0
{
    virtual void unk00() throw();
    virtual void unk08() throw();
    virtual void unk10() throw();
    virtual void deleteThis() throw();

    union
    {
        struct
        {
            uint16_t m_refCount;
            uint16_t m_memSize;
        };
        volatile long m_raw;
    };

    void removeReference() throw()
    {
        if (m_memSize == 0)
            return;
        long count;
        long next;
        do
        {
            count = m_raw;
            next = (((count - 1) ^ count) & 0xFFFF) ^ count;
        } while (_InterlockedCompareExchange(&m_raw, next, count) != count);
        if ((uint16_t)next == 0)
            deleteThis();
    }
};

struct hknpConvexShape_1406371f0 : hkReferencedObject_1406371f0
{
};

struct BuildConfig_1406371f0
{
    char pad00[0xc];
    bool m_buildFaces;
    bool m_buildMassProperties;
    char pad0e[0x32];
};

// hknpConvexShape::BuildConfig constructor
BuildConfig_1406371f0* hknpConvexShape_BuildConfig_ctor(BuildConfig_1406371f0* config) throw();
// hknpConvexShape::createFromHalfExtents
hknpConvexShape_1406371f0* hknpConvexShape_createFromHalfExtents(const hkVector4f_1406371f0& halfExtents, float radius, const BuildConfig_1406371f0& config) throw();

struct hkRefPtr_1406371f0
{
    hknpConvexShape_1406371f0* m_pntr;

    void operator=(hknpConvexShape_1406371f0* e) throw()
    {
        if (m_pntr && m_pntr != e)
            m_pntr->removeReference();
        m_pntr = e;
    }
};

extern const float DAT_142c4b198;
extern hkVector4f_1406371f0 DAT_143828480;
extern hkRefPtr_1406371f0 DAT_1459db760;

struct LoadedAreaBound_1406371f0
{
    static void LoadedAreaBound_InitSDM();
};

void LoadedAreaBound_1406371f0::LoadedAreaBound_InitSDM()
{
    MemContextScope_1406371f0 scope(0x32);
    BuildConfig_1406371f0 shapeBuildConfig;
    hknpConvexShape_BuildConfig_ctor(&shapeBuildConfig);
    shapeBuildConfig.m_buildFaces = true;
    shapeBuildConfig.m_buildMassProperties = false;
    DAT_1459db760 = hknpConvexShape_createFromHalfExtents(DAT_143828480, DAT_142c4b198, shapeBuildConfig);
}
}   // namespace f4m_1406371f0

// @f4 0x140637b70
// LoadedAreaBound::CheckForDynamicBodiesOutsideBound   loadedareabound.cpp:553
namespace f4m_140637b80 {
struct ResolvedSource {
    char pad0[0x60];
    void* target;
};

struct DeferredTargetLink {
    char pad0[0x10];
    char payload[0x20];
    void* sourceKey;
    void* target;
};

ResolvedSource* TESObjectCELL_GetbhkWorld(void* key);
void LoadedAreaBound_WarpBodiesNotOverlappingBound(DeferredTargetLink* link, void* payload);

// Resolves the target on first use and applies the payload to it
// src: reasoned name
void LoadedAreaBound_CheckForDynamicBodiesOutsideBound(DeferredTargetLink* link)
{
    if (!link->target) {
        ResolvedSource* source = TESObjectCELL_GetbhkWorld(link->sourceKey);
        link->target = source ? source->target : 0;
    }
    if (link->target) {
        LoadedAreaBound_WarpBodiesNotOverlappingBound(link, link->payload);
    }
}
}   // namespace f4m_140637b80

// @f4 0x140638890
// LoadedAreaBound::WarpActor   loadedareabound.cpp:724
namespace f4m_1406388a0 {
struct Target {
    void** vtbl;
};
void LoadedAreaBound_FindWarpLocation(void* self, Target* target, void* field, void* output, void* value);
void* Actor_GetCharController(Target* target);
void LoadedAreaBound_WarpActor(void* self, Target* target, void* value)
{
    void* output[2];
    LoadedAreaBound_FindWarpLocation(self, target, reinterpret_cast<char*>(target) + 0xd0, output, value);
    typedef void (__fastcall *Function)(Target*, void*, bool);
    reinterpret_cast<Function>(target->vtbl[202])(target, output, true);
    void* result = Actor_GetCharController(target);
    if (result)
        *reinterpret_cast<int*>(reinterpret_cast<char*>(Actor_GetCharController(target)) + 0x300) &= ~0x20;
}
}   // namespace f4m_1406388a0

// @f4 0x140638ff0
// LoadedAreaBound::ClearBound   loadedareabound.cpp:854
namespace f4m_140639000 {
struct hknpBodyId
{
    hknpBodyId() throw() {}
    unsigned int m_serialAndIndex;
};

struct hknpEventHandlerInput;
struct hknpEvent;

class hkBool
{
public:
    hkBool() throw() {}
    char m_bool;
};

struct hkSignal
{
    hkBool unsubscribeInternal(void* object, const void* f, int size);

    template <typename F>
    hkBool unsubscribe(void* object, F f)
    {
        return unsubscribeInternal(object, &f, sizeof(f));
    }
};

struct hknpEventSignal : public hkSignal {};

struct hknpEventType
{
    enum Enum { TYPE_0 = 0, TYPE_12 = 12 };
};

class hknpWorld
{
public:
    hknpEventSignal& getEventSignal(hknpEventType::Enum type);
    hknpEventSignal& getEventSignal(hknpEventType::Enum type, hknpBodyId id);
};

class bhkNPCollisionObject
{
public:
    virtual ~bhkNPCollisionObject();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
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
    hknpBodyId GetBodyId() const;
};

class TESObjectCELL;
class hknpBSWorld : public hknpWorld {};

extern bhkNPCollisionObject* LoadedAreaBound_pBoundCollisionsAS[6];
void LoadedAreaBound_BroadphaseExit(const hknpEventHandlerInput&, const hknpEvent&);

class LoadedAreaBound : public NiRefObject
{
public:
protected:
    void ClearBound(unsigned int aiIndex);
    static void ContactEvent(const hknpEventHandlerInput&, const hknpEvent&);

public:
    char pad[0x20];
    TESObjectCELL* pCurrentCell;
    hknpBSWorld* pWorld;
    bool bRecomputeBounds;
};

// src: PC_PDB_2019 0x140639000
void LoadedAreaBound::ClearBound(unsigned int aiIndex)
{
    if (aiIndex >= 6)
        return;
    bhkNPCollisionObject*& slot = LoadedAreaBound_pBoundCollisionsAS[aiIndex];
    if (slot)
    {
        hknpEventSignal& contact = pWorld->getEventSignal(hknpEventType::TYPE_0, slot->GetBodyId());
        contact.unsubscribe(0, &LoadedAreaBound::ContactEvent);
        hknpEventSignal& other = pWorld->getEventSignal(hknpEventType::TYPE_12);
        other.unsubscribe(0, &LoadedAreaBound_BroadphaseExit);
        slot->Slot47();
        delete slot;
        slot = 0;
    }
}
}   // namespace f4m_140639000

// @f4 0x140639220
// LoadedAreaBound::BroadphaseExit   loadedareabound.cpp:894
namespace f4m_140639230 {
struct hknpEventHandlerInput;

struct hknpEvent
{
    uint64_t unk00;
};

struct hknpUnaryBodyEvent : public hknpEvent
{
    hknpBodyId bodyId;   // 0x08
};

struct BSTSetKeyValuePolicy;
template <class Key> struct BSTScatterTableDefaultHashPolicy;
template <class Key, class Value, class KeyValuePolicy, class HashPolicy, class Allocator, unsigned int MinimumSize> struct BSTScatterTableTraits;
template <class Key, class Value, class KeyValuePolicy> struct BSTScatterTableEntry;
template <class Entry> struct BSTScatterTableHeapAllocator;

template <class Traits>
class BSTScatterTableBase
{
protected:
    bool SetAtImpl(const hknpBodyId& key, const hknpBodyId& value);
};

class BodyIdSet :
    public BSTScatterTableBase<
        BSTScatterTableTraits<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>,
            BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy> >, 8> >
{
public:
    bool Insert(const hknpBodyId& bodyId) { return SetAtImpl(bodyId, bodyId); }
};

extern BodyIdSet DAT_143718758;   // the bodies that left the loaded area

class LoadedAreaBound
{
protected:
    static void BroadphaseExit(const hknpEventHandlerInput& input, const hknpEvent& event);
};

// src: STRING "LoadedAreaBound::BroadphaseExit" (the name under which LoadedAreaBound::Create subscribes it to the physics event)
// Remembers a body that has left the bounds of the loaded area.
void LoadedAreaBound::BroadphaseExit(const hknpEventHandlerInput& input, const hknpEvent& event)
{
    DAT_143718758.Insert(static_cast<const hknpUnaryBodyEvent&>(event).bodyId);
}
}   // namespace f4m_140639230

// @f4 0x140639240
// LoadedAreaBound::ComputeSpeedReflector   loadedareabound.cpp:905
namespace f4m_140639250 {
// src: PC_PDB_2019 0x140639250
// LoadedAreaBound::ComputeSpeedReflector: speed scale to apply to a body hitting one of the bound walls.

struct hknpBodyId
{
	unsigned int m_serialAndIndex;
	bool operator==(const hknpBodyId& arOther) const { return m_serialAndIndex == arOther.m_serialAndIndex; }
};

class hknpBody
{
public:
	char m_transform[0x60];
	hknpBodyId m_id;
};

class bhkNPCollisionObject
{
public:
	hknpBody* AccessBody();
};

class LoadedAreaBound
{
protected:
	hkVector4f ComputeSpeedReflector(const hknpBodyId& arBoundId) const;
};

extern __m128 DAT_142c5b760;                       // (1,1,1,1)
extern bhkNPCollisionObject* LoadedAreaBound_pBoundCollisionsAS[6];     // the six bound walls

hkVector4f LoadedAreaBound::ComputeSpeedReflector(const hknpBodyId& arBoundId) const
{
	hkVector4f reflector;
	reflector.m_quad = DAT_142c5b760;
	hknpBodyId id = arBoundId;
	bhkNPCollisionObject** ppWall = LoadedAreaBound_pBoundCollisionsAS;
	for (; ppWall != LoadedAreaBound_pBoundCollisionsAS + 6; ++ppWall)
	{
		if (*ppWall && (*ppWall)->AccessBody()->m_id == id)
			break;
	}
	switch (ppWall - LoadedAreaBound_pBoundCollisionsAS)
	{
	case 0:
	case 1:
		reflector.m_quad.m128_f32[2] = -0.3f;
		break;
	case 2:
	case 5:
		reflector.m_quad.m128_f32[1] = -0.3f;
		break;
	case 3:
	case 4:
		reflector.m_quad.m128_f32[0] = -0.3f;
		break;
	}
	return reflector;
}
}   // namespace f4m_140639250

// @f4 0x140639340
// <lambda_74d2640f1ebcc8a34744af3d496ebbc5>::operator()   loadedareabound.cpp:282
namespace f4m_140639350 {
struct hknpBodyIdBaseDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> hknpBodyIdBase;

// The handle of a physics body.
struct hknpBodyId : public hknpBodyIdBase {
};

// A physics body.
class hknpBody {
public:
    enum FlagsEnum {
        IS_STATIC = 1,
        IS_DYNAMIC = 2
    };

    __forceinline hkBool32 isValid() const { return m_flags.anyIsSet(IS_STATIC | IS_DYNAMIC); }

    char unk00[0x40];
    hkFlags<FlagsEnum, hkUint32> m_flags;
    char unk44[0x4C];
};

class hknpWorld;
class hknpMotionManager;

// Owns the bodies of a physics world.
class hknpBodyManager {
public:
    hknpWorld* m_world;
    hknpMotionManager* m_motionManager;
    hkArray<hknpBody> m_bodies;
};

// A physics world.
class hknpWorld : public hkReferencedObject {
public:
    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        return bodyId.isValid() && bodyId.value() < static_cast<hkUint32>(m_bodyManager.m_bodies.getCapacity())
            && m_bodyManager.m_bodies[bodyId.value()].isValid();
    }

    hknpBodyManager m_bodyManager;
};

// Guards a world against access from two threads at once.
class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

// The game's physics world.
class hknpBSWorld : public hknpWorld {
public:
    // Holds read access to a world for the length of a scope.
    struct ReadAccessScope {
        ReadAccessScope(hknpThreadSafetyCheck& arCheck) : rCheck(arCheck) { rCheck.acquireReadAccess(); }
        ~ReadAccessScope() { rCheck.releaseReadAccess(); }
        hknpThreadSafetyCheck& rCheck;
    };

    // True when the id names a body that is in the world; the test is made with read access held.
    __forceinline hkBool32 IsBodyValid(hknpBodyId aBodyId) const
    {
        ReadAccessScope lock(worldLock);
        return isBodyValid(aBodyId);
    }

    char unk30[0x660];
    mutable hknpThreadSafetyCheck worldLock;
};

template <class T>
class hkLocalArray : public hkArray<T> {
};

namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

// The invisible walls around the loaded area.
class LoadedAreaBound {
public:
    struct WarpBodyFunctor;

protected:
    bool WarpPhysicsBody(const hknpBSWorld& arWorld, hknpBodyId aBodyId, hkLocalArray<hknpBodyId>& arWarpedBodies);

    char unk00[0x38];
    hknpBSWorld* pWorld;
};

// Warps one body, unless it was warped already or is no longer in the world.
struct LoadedAreaBound::WarpBodyFunctor {
    BSContainer::ForEachResult operator()(hknpBodyId aBodyId) const;

    hkLocalArray<hknpBodyId>& rWarpedBodies;
    LoadedAreaBound* pBound;
};

// src: PC_PDB_2019 0x140639350
BSContainer::ForEachResult LoadedAreaBound::WarpBodyFunctor::operator()(hknpBodyId aBodyId) const
{
    if (rWarpedBodies.indexOf(aBodyId) == -1) {
        if (pBound->pWorld->IsBodyValid(aBodyId)) {
            pBound->WarpPhysicsBody(*pBound->pWorld, aBodyId, rWarpedBodies);
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140639350

// @f4 0x140639420
// <lambda_218a6d9379bfe02cfffb36f7743b6d57>::operator()   loadedareabound.cpp:496
namespace f4m_140639430 {
struct Target;

struct Item;

// The state the visitor fills in: the largest scaled value seen so far is kept at +0x18.
struct VisitState {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    float maxValue;
};

Target* ExtraDataList_GetCellHfCollision(void* handle);
void CellHfCollision_CalcAabb(Target* target, VisitState* state);
bool TESObjectCELL_GetMaxHeight(Item* item, float* value);

extern float fBS2HkScaleSC_f;

struct ItemVisitor {
    VisitState* state;

    int lambda_218a6d93_op_call(Item* const& entry);
};

// Visits one item: passes its target to the state, then raises the state's maximum to the item's scaled value.
int ItemVisitor::lambda_218a6d93_op_call(Item* const& entry)
{
    Item* item = entry;
    if (item) {
        void* handle = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(item) + 0x48);
        Target* target = ExtraDataList_GetCellHfCollision(handle);
        if (target)
            CellHfCollision_CalcAabb(target, state);
        float value = 0.0f;
        if (TESObjectCELL_GetMaxHeight(item, &value)) {
            float scaled = fBS2HkScaleSC_f * value;
            state->maxValue = (scaled > state->maxValue) ? scaled : state->maxValue;
        }
    }
    return 1;
}
}   // namespace f4m_140639430

// @f4 0x1406394c0
// <lambda_87f288ee1450bea46e38d26ca8fbbb53>::operator()   loadedareabound.cpp:909
namespace f4m_1406394d0 {
struct Object;
struct Result0;

struct Object
{
	unsigned int u0;
};

struct Result0
{
	char pad00[0x60];
	unsigned int u60;
};

Result0* bhkNPCollisionObject_AccessBody(unsigned __int64);

unsigned char lambda_87f288ee_op_call(Object* apThis, unsigned __int64 auiArg1)
{
	if (auiArg1)
	{
	unsigned int v0 = apThis->u0;
	Result0* r0 = bhkNPCollisionObject_AccessBody(auiArg1);
	Result0* v1 = r0;
	if (r0->u60 == v0)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_1406394d0

// @f4 0x140639510
// <lambda_84b57a48a4ef1a761bb373f513148cd0>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140639520 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_84b57a48_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140639520

// @f4 0x140639590
// <lambda_726b8d50cbf9a32e196d73085faec415>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406395a0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_726b8d50_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1406395a0

// @f4 0x140639660
// <lambda_bd01d0ca3595f01ece321920d2d73c1d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140639670 {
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

bool lambda_bd01d0ca_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140639670

// @f4 0x1406396b0
// <lambda_bd01d0ca3595f01ece321920d2d73c1d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1406396c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_bd01d0ca(ManagedObject* const& object)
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
}   // namespace f4m_1406396c0

// @f4 0x140639730
// <lambda_130d5f11fa4f947c104d4e9d7de915dc>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140639740 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_130d5f11_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140639740

// @f4 0x140639750
// <lambda_130d5f11fa4f947c104d4e9d7de915dc>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140639760 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_130d5f11(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140639760

// @f4 0x140639780
// BSTArray<GridCellArray::QueuedDetach,BSTArrayHeapAllocator>::ForEach<<lambda_218a6d9379bfe02cfffb36f7743b6d57> >   bstarray.h:700
namespace f4m_140639790 {
extern "C" void* ExtraDataList_GetCellHfCollision(void* value);
extern "C" void CellHfCollision_CalcAabb(void* component, void* state);
extern "C" bool TESObjectCELL_GetMaxHeight(void* object, float* value);

extern "C" float fBS2HkScaleSC_f;

// A reference-counted object in the array.  src: reasoned name
struct ElementObject
{
    uint8_t m_auGap00[0x48];
    void* m_pField48;  // 0x48
};

// One 16-byte array element.  src: reasoned name
#pragma pack(push, 1)
union Element
{
    struct Fields
    {
        ElementObject* m_pObject;  // 0x00
        uint64_t m_uField08;       // 0x08
    } m_kFields;
    __m128 m_v;
};
#pragma pack(pop)

// The shared state the values are written to.  src: reasoned name
struct SharedState
{
    uint8_t m_auGap00[0x18];
    float m_fField18;  // 0x18
};

// The holder of the shared state.  src: reasoned name
struct StateHolder
{
    SharedState* m_pState;  // 0x00
};

// The array of elements.  src: reasoned name
struct ElementArray
{
    Element* m_pData;     // 0x00
    uint32_t m_uCapacity; // 0x08
    uint32_t m_uPad0c;    // 0x0c
    uint32_t m_uCount;    // 0x10
};

// src: reasoned name — updates the shared state from the array elements.
int32_t BSTArray_ForEach(ElementArray* self, StateHolder* holder)
{
    Element* end = NULL;
    Element* begin = end;
    if (self->m_uCount)
        begin = self->m_pData;
    if (self->m_uCount)
        end = self->m_pData + self->m_uCount;

    if (begin == end)
        return 1;

    for (Element* position = begin; position != end; ++position)
    {
        __m128 raw = _mm_loadu_ps((const float*)position);
        ElementObject* object = (ElementObject*)(uintptr_t)_mm_cvtsi128_si64(_mm_castps_si128(raw));
        if (object)
        {
            void* component = ExtraDataList_GetCellHfCollision(object->m_pField48);
            if (component)
                CellHfCollision_CalcAabb(component, holder->m_pState);

            float value = 0.0f;
            if (TESObjectCELL_GetMaxHeight(object, &value))
            {
                SharedState* state = holder->m_pState;
                float scaled = value * fBS2HkScaleSC_f;
                float current = state->m_fField18;
                state->m_fField18 = (scaled > current) ? scaled : current;
            }
        }
    }

    return 1;
}
}   // namespace f4m_140639790

// @f4 0x140639850
// BSTSetBase<BSTSetTraits<hknpBodyId,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::ForEach<<lambda_74d2640f1ebcc8a34744af3d496ebbc5> >   bstset.h:102
namespace f4m_140639860 {
extern "C" uint32_t lambda_74d2640f_op_call(void* visitor, uint32_t key);

struct _140639860_Entry {
    uint32_t key;
    uint32_t padKey;
    _140639860_Entry* next;
};

struct _140639860_Iter {
    _140639860_Entry* cur;
    _140639860_Entry* end;

    _140639860_Iter(_140639860_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _140639860_Table {
    uint8_t pad0[0xC];
    uint32_t cap;
    uint8_t pad1[0x18];
    _140639860_Entry* entries;

    _140639860_Iter Begin() const {
        return _140639860_Iter(entries, cap);
    }

    _140639860_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries until visitor returns 0.
// src: reasoned name
void _140639860_TraverseEntries(_140639860_Table* table, void* visitor) {
    _140639860_Iter it = table->Begin();
    _140639860_Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = lambda_74d2640f_op_call(visitor, it.cur->key);
        it.Advance();
    }
}
}   // namespace f4m_140639860

// @f4 0x1406398f0
// BSTScatterTableBase<BSTScatterTableTraits<hknpBodyId,hknpBodyId,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<hknpBodyId>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId,hknpBodyI   bstscattertable.h:1505
namespace f4m_140639900 {
extern "C" uint32_t lambda_74d2640f_op_call(void* visitor, uint32_t key);

struct _140639900_Entry {
    uint32_t key;
    uint32_t padKey;
    _140639900_Entry* next;
};

struct _140639900_Iter {
    _140639900_Entry* cur;
    _140639900_Entry* end;

    _140639900_Iter(_140639900_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _140639900_Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    _140639900_Entry* entries;

    _140639900_Iter Begin() const {
        return _140639900_Iter(entries, cap);
    }

    _140639900_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries until indirect visitor returns 0.
// src: reasoned name
void _140639900_TraverseEntries(_140639900_Table* table, void** visitorPtr) {
    _140639900_Iter it = table->Begin();
    _140639900_Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = lambda_74d2640f_op_call(*visitorPtr, it.cur->key);
        it.Advance();
    }
}
}   // namespace f4m_140639900

// @f4 0x1406399a0
// BSTScatterTableBase<BSTScatterTableTraits<hknpBodyId,hknpBodyId,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<hknpBodyId>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId,hknpBodyI   bstscattertable.h:962
namespace f4m_1406399b0 {
struct Entry {
    void* field_00;
    void* payload;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback on every occupied entry, clears it, and optionally frees the storage.
void BSTScatterTableBase_KillTable(EntryTable* table, void (*callback)(Entry*, Entry*), bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->payload) {
                    callback(entry, entry);
                    entry->payload = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            void* memory = table->entries;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_1406399b0

// @f4 0x140639a60
// BSTScatterTableKernel<BSTScatterTableTraits<hknpBodyId,hknpBodyId,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<hknpBodyId>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId,hknpBod   bstscattertable.h:438
namespace f4m_140639a70 {
struct ScatterEntry_140639a70 {
    uint32_t key;
    ScatterEntry_140639a70* next;

    ScatterEntry_140639a70(const uint32_t& newKey, ScatterEntry_140639a70* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable_140639a70;
extern ScatterEntry_140639a70* BSTScatterTableKernel_GetNewEntry(ScatterTable_140639a70* table, ScatterEntry_140639a70* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_140639a70 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140639a70* sentinel;

    bool SetAt(ScatterEntry_140639a70* entries, uint32_t hash, const uint32_t* key, const uint32_t* unusedVal);
};

// src: PC_PDB_2019 0x140639a70
bool ScatterTable_140639a70::SetAt(ScatterEntry_140639a70* entries, uint32_t hash, const uint32_t* key, const uint32_t* unusedVal) {
    bool result = false;
    if (entries) {
        ScatterEntry_140639a70* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140639a70(*key, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140639a70* cur = entry;
            do {
                if (cur->key == *key) {
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_140639a70* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_140639a70* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_140639a70(*key, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140639a70), entry, sizeof(ScatterEntry_140639a70));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_140639a70(*key, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140639a70

// @f4 0x140639b90
// BSTScatterTableBase<BSTScatterTableTraits<hknpBodyId,hknpBodyId,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<hknpBodyId>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId,hknpBodyI   bstscattertable.h:1058
namespace f4m_140639ba0 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash(object);
}
}   // namespace f4m_140639ba0

// @f4 0x140639c20
// std::_Find_if<bhkNPCollisionObject * *,<lambda_87f288ee1450bea46e38d26ca8fbbb53> >   algorithm:42
namespace f4m_140639c30 {
struct Info_140639c30 {
    char pad[0x60];
    uint32_t id;
};

struct Elem_140639c30;
Info_140639c30* bhkNPCollisionObject_AccessBody(Elem_140639c30* e);

struct Pred_140639c30 {
    uint32_t key;
    bool operator()(Elem_140639c30* e) const
    {
        return e && bhkNPCollisionObject_AccessBody(e)->id == key;
    }
};

static inline bool Test_140639c30(Pred_140639c30 p, Elem_140639c30* e) { return p(e); }
Elem_140639c30** std_Find_if(Elem_140639c30** first, Elem_140639c30** last, Pred_140639c30 pred)
{
    for (; first != last; ++first) {
        if (Test_140639c30(pred, *first))
            break;
    }
    return first;
}
}   // namespace f4m_140639c30

// @f4 0x140639cf0
// std::find_if<bhkNPCollisionObject * *,<lambda_87f288ee1450bea46e38d26ca8fbbb53> >   algorithm:52
namespace f4m_140639d00 {
struct Object_140639d00
{
    char pad00[0x60];
    uint32_t id;    // 0x60
};

Object_140639d00* bhkNPCollisionObject_AccessBody(void* item);

struct MatchId_140639d00
{
    uint32_t id;
    bool operator()(void* item) const { return item && bhkNPCollisionObject_AccessBody(item)->id == id; }
};

// std::find_if-style search.
template <class It, class Pred>
It FindIf_140639d00(It first, It last, Pred pred)
{
    for (; first != last; ++first)
        if (pred(*first))
            break;
    return first;
}

void** std_find_if(void** first, void** last, MatchId_140639d00 pred)
{
    return FindIf_140639d00(first, last, pred);
}
}   // namespace f4m_140639d00

// @f4 0x140639d50
// BSTArray<BSTTuple<hknpBodyId,hknpBodyId>,BSTArrayHeapAllocator>::BSTArray<BSTTuple<hknpBodyId,hknpBodyId>,BSTArrayHeapAllocator>   bstarray.inl:56
namespace f4m_140639d60 {
// One element of the pointer array: a single word.  src: reasoned name
struct PointerEntry
{
    void* value;
};

// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* count);
bool BSTArrayBase_InitialReserve(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* BSTArray_ctor(PointerEntryArray* array, uint32_t capacity)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, capacity, sizeof(PointerEntry));
    return array;
}
}   // namespace f4m_140639d60

// @f4 0x140639ef0
// BSTArray<BSTTuple<hknpBodyId,hknpBodyId>,BSTArrayHeapAllocator>::~BSTArray<BSTTuple<hknpBodyId,hknpBodyId>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140639f00 {
struct BSTTupleHknpBodyIdHknpBodyId;  // BSTTuple<hknpBodyId,hknpBodyId>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<hknpBodyId,hknpBodyId>, BSTArrayHeapAllocator>
struct BSTTupleHknpBodyIdHknpBodyIdArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleHknpBodyIdHknpBodyIdArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140639f00

// @f4 0x140639f40
// BSTScatterTableBase<BSTScatterTableTraits<hknpBodyId,hknpBodyId,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<hknpBodyId>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId,hknpBodyI   bstscattertable.h:1024
namespace f4m_140639f50 {
struct Entry {
    uint64_t field_00;
    void* resource;
};

struct Counts {
    uint32_t count;
    uint32_t field_08;
};

struct Container {
    uint32_t field_00;
    Counts counts;
    uint32_t field_0c;
    uint8_t field_10[16];
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor(Entry* entry, Entry* source);
void MemoryManager_UpdateInitState(void* heap, void* guard);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);
extern char DAT_1438cc980;
extern int DAT_1438cce00;

// Releases every entry's resource, frees the entry block and clears the counts.
void BSTScatterTableBase_dtor(Container* container)
{
    Entry* entries = container->entries;
    if (entries) {
        Entry* entry = entries;
        uint32_t remaining = container->counts.count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->resource) {
                    BSTScatterTableKernel_NoOpFunctor(entry, entry);
                    entry->resource = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        void* block = container->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->entries = 0;
        container->field_0c = 0;
    } else {
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->field_0c = 0;
    }
}
}   // namespace f4m_140639f50

// @f4 0x14063a060
// hkRefPtr<hknpConvexShape const >::~hkRefPtr<hknpConvexShape const >   hkrefptr.inl:61
namespace f4m_14063a070 {
class hkClass;

class hkReferencedObject14063a070 {
public:
    virtual ~hkReferencedObject14063a070();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields14063a070 {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields14063a070 fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot_14063a070(hkReferencedObject14063a070*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject14063a070* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace f4m_14063a070

// @f4 0x14063a0d0
// hknpScaledConvexShape::operator new   hknpscaledconvexshape.h:147
namespace f4m_14063a0e0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hknpScaledConvexShape_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_14063a0e0

// @f4 0x14063a100
// LoadedAreaBound::operator delete   loadedareabound.h:55
namespace f4m_14063a110 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void LoadedAreaBound_op_delete(void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, true);
}
}   // namespace f4m_14063a110

// @f4 0x14063a140
// hkRefPtr<hknpConvexShape const >::operator=   hkrefptr.inl:109
namespace f4m_14063a150 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

void hkRefPtr_op_assign(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}
}   // namespace f4m_14063a150

// @f4 0x14063a270
// BSTScatterTableEntry<hknpBodyId,hknpBodyId,BSTSetKeyValuePolicy>::`scalar deleting destructor'
namespace f4m_14063a280 {
// MemoryManager globals // src: PDB 1.10.155
struct MemoryManagerBuffer; // src: PDB 1.10.155

extern unsigned char DAT_1438cc980[]; // MemoryManager::Instance::`2'::cbuffer // src: PDB 1.10.155
extern unsigned int DAT_1438cce00;    // MemoryManager::Instance::`2'::uiinitFence // src: PDB 1.10.155

void MemoryManager_UpdateInitState(unsigned char* pInitialized, unsigned int* puiinitFence); // MemoryManager::UpdateInitState // src: PDB 1.10.155
void MemoryManager_Deallocate(void* pBuffer, void* pObject, bool bUnknown); // MemoryManager::Deallocate // src: PDB 1.10.155

struct BSTScatterTableEntry // src: PDB 1.10.155
{
    void* pPrev;       // offset 0
    void* pNext;       // offset 8
};

BSTScatterTableEntry* BSTScatterTableEntry_scalar_deleting_destructor(BSTScatterTableEntry* thisptr, char a2) // src: PDB 1.10.155
{
    thisptr->pNext = nullptr;
    if (a2 & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, thisptr, false);
    }
    return thisptr;
}
}   // namespace f4m_14063a280

// @f4 0x14063a2c0
// LoadedAreaBound::`scalar deleting destructor'
namespace f4m_14063a2d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void LoadedAreaBound_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);

void* LoadedAreaBound_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    LoadedAreaBound_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_14063a2d0

// @f4 0x14063a320
// BSTArray<BSTTuple<hknpBodyId,hknpBodyId>,BSTArrayHeapAllocator>::Add   bstarray.inl:602
namespace f4m_14063a330 {
// BSTTuple<hknpBodyId,hknpBodyId>
struct BSTTupleHknpBodyIdHknpBodyId {
    BSTTupleHknpBodyIdHknpBodyId(const BSTTupleHknpBodyIdHknpBodyId& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint32_t value0;
    uint32_t value1;
};

// BSTArray<BSTTuple<hknpBodyId,hknpBodyId>, BSTArrayHeapAllocator>
struct BSTTupleHknpBodyIdHknpBodyIdArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTTupleHknpBodyIdHknpBodyId&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t BSTTupleHknpBodyIdHknpBodyIdArray::Add(BSTTupleHknpBodyIdHknpBodyId&& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleHknpBodyIdHknpBodyId));
    new (&static_cast<BSTTupleHknpBodyIdHknpBodyId*>(data)[index]) BSTTupleHknpBodyIdHknpBodyId(static_cast<BSTTupleHknpBodyIdHknpBodyId&&>(item));
    return index;
}
}   // namespace f4m_14063a330

// @f4 0x14063a390
// BSTArray<BSTTuple<hknpBodyId,hknpBodyId>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14063a3a0 {
struct BSTTupleHknpBodyIdHknpBodyId;  // BSTTuple<hknpBodyId,hknpBodyId>

// BSTArray<BSTTuple<hknpBodyId,hknpBodyId>, BSTArrayHeapAllocator>
struct BSTTupleHknpBodyIdHknpBodyIdArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleHknpBodyIdHknpBodyIdArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTTuple<hknpBodyId,hknpBodyId>) */);
}
}   // namespace f4m_14063a3a0

// @f4 0x14063a3d0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId,hknpBodyId,BSTSetKeyValuePolicy> >::Allocate   bstscattertable.h:1665
namespace f4m_14063a3e0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_14063a3e0

// @f4 0x14063a460
// BSTArray<BSTTuple<hknpBodyId,hknpBodyId>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_14063a470 {
struct BSTTupleHknpBodyIdHknpBodyId;  // BSTTuple<hknpBodyId,hknpBodyId>

// BSTArray<BSTTuple<hknpBodyId,hknpBodyId>, BSTArrayHeapAllocator>
struct BSTTupleHknpBodyIdHknpBodyIdArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleHknpBodyIdHknpBodyIdArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14063a470

// @f4 0x14063a4e0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId,hknpBodyId,BSTSetKeyValuePolicy> >::Deallocate   bstscattertable.h:1666
namespace f4m_14063a4f0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14063a4f0

// @f4 0x14063a530
// BSTArray<BSTTuple<hknpBodyId,hknpBodyId>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_14063a540 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_14063a540

// @f4 0x14063a540
// BSTScatterTableBase<BSTScatterTableTraits<hknpBodyId,hknpBodyId,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<hknpBodyId>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId,hknpBodyI   bstscattertable.h:1340
namespace f4m_14063a550 {
struct Item
{
    uint8_t unknown000[0x10];
};

struct Object
{
    uint8_t unknown000[0x4];
    uint32_t index;
    uint8_t unknown008[0x18];
    Item* items;
};

struct OutputRange
{
    void* begin;
    void* end;
};

OutputRange* BSTScatterTableBase_EndImpl(Object* object, OutputRange* result)
{
    if (object->items != nullptr)
    {
        Item* item = &object->items[object->index];
        result->begin = item;
        result->end = item;
        return result;
    }
    result->begin = nullptr;
    result->end = nullptr;
    return result;
}
}   // namespace f4m_14063a550

// @f4 0x14063a570
// Actor::GetEditorLocationCoord   actor.h:846
namespace f4m_14063a580 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x2d8];
	unsigned int u2d8;
	unsigned int u2dc;
	unsigned int u2e0;
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};



Arg1* Actor_GetEditorLocationCoord(Object* apThis, Arg1* apArg1)
{
	apArg1->u0 = apThis->u2d8;
	apArg1->u4 = apThis->u2dc;
	apArg1->u8 = apThis->u2e0;
	return apArg1;
}
}   // namespace f4m_14063a580

// @f4 0x14063a590
// BSTScatterTableKernel<BSTScatterTableTraits<hknpBodyId,hknpBodyId,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<hknpBodyId>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId,hknpBod   bstscattertable.h:236
namespace f4m_14063a5a0 {
struct HashEntry_14063a5a0
{
    uint64_t value;     // 00
    HashEntry_14063a5a0* next;    // 08
};

struct HashTable_14063a5a0
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_14063a5a0* BSTScatterTableKernel_GetNewEntry(HashTable_14063a5a0* table, HashEntry_14063a5a0* entries)
{
    HashEntry_14063a5a0* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_14063a5a0* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_14063a5a0

// @f4 0x14063a5e0
// BSTScatterTableKernel<BSTScatterTableTraits<hknpBodyId,hknpBodyId,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<hknpBodyId>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId,hknpBod   bstscattertable.h:171
namespace f4m_14063a5f0 {
// One entry of the array.  src: reasoned name
struct Entry
{
    uint8_t m_auGap00[8];
    void* m_pField08;    // 0x08
};

// src: reasoned name — skips the entries whose 0x08 field is set.
Entry* BSTScatterTableKernel_GetOccupied(Entry* position, Entry* end)
{
    for (;;)
    {
        bool stop = position >= end || position->m_pField08 != NULL;
        if (stop)
            break;

        ++position;
    }

    return position;
}
}   // namespace f4m_14063a5f0

// @f4 0x14063a600
// BSTScatterTableKernel<BSTScatterTableTraits<hknpBodyId,hknpBodyId,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<hknpBodyId>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId,hknpBod   bstscattertable.h:217
namespace f4m_14063a610 {
uint64_t BSTScatterTableKernel_HashToEntry(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x4);
    return (((static_cast<uint64_t>((value1 - 1)) & static_cast<uint64_t>(static_cast<uint32_t>(arg3))) << 4) + arg2);
}
}   // namespace f4m_14063a610

// @f4 0x14063a620
// BSTScatterTableKernel<BSTScatterTableTraits<hknpBodyId,hknpBodyId,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<hknpBodyId>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId,hknpBod   bstscattertable.h:213
namespace f4m_14063a630 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_14063a630

// @f4 0x14063a630
// BSTArray<BSTTuple<hknpBodyId,hknpBodyId>,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_14063a640 {
// BSTArray_InitialReserve: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 8-byte items, with a functor
// that lets it grow or free the array's BSTArrayHeapAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array_14063a640 {
    void BSTArray_InitialReserve(uint32_t a_count);

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;  // 10
};

void Array_14063a640::BSTArray_InitialReserve(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, a_count, 8);
}
}   // namespace f4m_14063a640

// @f4 0x14063a690
// BSTScatterTableKernel<BSTScatterTableTraits<hknpBodyId,hknpBodyId,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<hknpBodyId>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId,hknpBod   bstscattertable.h:148
namespace f4m_14063a6a0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_14063a6a0

// @f4 0x14063a6a0
// BSTScatterTableEntry<hknpBodyId,hknpBodyId,BSTSetKeyValuePolicy>::QKey   bstscattertable.h:77
namespace f4m_14063a6b0 {
// Returns the object itself.
void* BSTScatterTableEntry_QKey(void* self) { return self; }
}   // namespace f4m_14063a6b0

// @f4 0x14063a6b0
// BSTSetKeyValuePolicy<hknpBodyId,hknpBodyId>::QKey   bstset.h:32
namespace f4m_14063a6c0 {
// Returns the object itself.
void* BSTSetKeyValuePolicy_QKey(void* self) { return self; }
}   // namespace f4m_14063a6c0

// @f4 0x14063a6c0
// BSTSetBase<BSTSetTraits<hknpBodyId,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::QSize   bstset.h:91
namespace f4m_14063a6d0 {
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int BSTSetBase_QSize(const int* bounds)
{
    return bounds[3] - bounds[4];
}
}   // namespace f4m_14063a6d0

// @f4 0x14063a6d0
// BSTScatterTableBase<BSTScatterTableTraits<hknpBodyId,hknpBodyId,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<hknpBodyId>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId,hknpBodyI   bstscattertable.h:1243
namespace f4m_14063a6e0 {
struct Record_14063a6e0
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl(const Record_14063a6e0* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_14063a6e0

// @f4 0x14063a6e0
// BSTScatterTableKernel<BSTScatterTableTraits<hknpBodyId,hknpBodyId,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<hknpBodyId>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId,hknpBod   bstscattertable.h:163
namespace f4m_14063a6f0 {
extern void* DAT_1437187b8;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1437187b8.
void* BSTScatterTableKernel_QTerminatorAddr()
{
    return &DAT_1437187b8;
}
}   // namespace f4m_14063a6f0

// @f4 0x14063a6f0
// BSTScatterTableEntry<hknpBodyId,hknpBodyId,BSTSetKeyValuePolicy>::QValue   bstscattertable.h:78
namespace f4m_14063a700 {
// Returns the object itself.
void* BSTScatterTableEntry_QValue(void* self) { return self; }
}   // namespace f4m_14063a700

// @f4 0x14063a700
// BSTSetKeyValuePolicy<hknpBodyId,hknpBodyId>::QValue   bstset.h:33
namespace f4m_14063a710 {
// Returns the object itself.
void* BSTSetKeyValuePolicy_QValue(void* self) { return self; }
}   // namespace f4m_14063a710

// @f4 0x14063a710
// BSTScatterTableBase<BSTScatterTableTraits<hknpBodyId,hknpBodyId,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<hknpBodyId>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId,hknpBodyI   bstscattertable.h:916
namespace f4m_14063a720 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_FUN_14063a720
{
    unsigned int key;
    unsigned int pad04;
    Entry_FUN_14063a720* next;
};

struct Table_FUN_14063a720
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_14063a720* entries;
};

void BSTScatterTableKernel_SetAt_2(Table_FUN_14063a720* table, Entry_FUN_14063a720* entries, unsigned int hash, Entry_FUN_14063a720* source);

void BSTScatterTableBase_Rehash(Table_FUN_14063a720* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_14063a720* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_14063a720* entries = (Entry_FUN_14063a720*)MemoryManager_Allocate(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_14063a720), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_14063a720* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_2(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_14063a720

// @f4 0x14063a830
// BSTScatterTableKernel<BSTScatterTableTraits<hknpBodyId,hknpBodyId,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<hknpBodyId>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId,hknpBod   bstscattertable.h:370
namespace f4m_14063a840 {
struct SetEntry
{
    uint32_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_2(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_14063a840

// @f4 0x14063a9c0
// BSTScatterTableBase<BSTScatterTableTraits<hknpBodyId,hknpBodyId,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<hknpBodyId>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId,hknpBodyI   bstscattertable.h:1077
namespace f4m_14063a9d0 {
// A hash map whose entry table sits at +0x20.
struct HashMap_14063a9d0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_14063a9d0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash(HashMap_14063a9d0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_2(HashMap_14063a9d0* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash(map);
    }
}
}   // namespace f4m_14063a9d0

// @f4 0x14063aa80
// hkArrayBase<hknpBodyId>::_append   hkarray.inl:406
namespace f4m_14063aa90 {
// src: PDB 1.10.155

struct hkResult {
    int m_enum;
    hkResult(int e) : m_enum(e) {}
};

class hkMemoryAllocator;

struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};

struct hknpBodyId {
    uint32_t m_serialAndIndex;
};

template <class T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    __forceinline void _reserve(hkMemoryAllocator& alloc, int n) {
        int cap = getCapacity();
        if (cap < n) {
            int cap2 = 2 * cap;
            int req = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, req, sizeof(T));
        }
    }
    void _append_14063aa90(hkMemoryAllocator& alloc, const T* t, int numtoinsert);
};

template <>
void hkArrayBase<hknpBodyId>::_append_14063aa90(hkMemoryAllocator& alloc, const hknpBodyId* t, int numtoinsert) {
    int newSize = m_size + numtoinsert;
    if (newSize > getCapacity()) {
        _reserve(alloc, newSize);
    }
    hknpBodyId* dst = m_data + m_size;
    for (int i = 0; i < numtoinsert; ++i) {
        ::new (dst + i) hknpBodyId(t[i]);
    }
    m_size = newSize;
}
}   // namespace f4m_14063aa90

// @f4 0x14063ab20
// hkArrayBase<hknpBodyId>::_reserve   hkarray.inl:76
namespace f4m_14063ab30 {
struct ArrayAllocator;

struct ReserveResult
{
    int32_t code;
};

struct IndexArray
{
    int32_t* entries;
    int32_t count;
    uint32_t capacityAndFlags;
};

ReserveResult* hkArrayUtil_reserve(ReserveResult* result, ArrayAllocator* allocator,
                           IndexArray* array, int32_t capacity, int32_t elementSize);

ReserveResult* hkArrayBase_reserve(IndexArray* array, ReserveResult* result,
                            ArrayAllocator* allocator, int32_t requested)
{
    const int32_t capacity = array->capacityAndFlags & 0x3fffffffu;
    if (capacity < requested)
    {
        const int32_t doubled = capacity * 2;
        const int32_t grown = requested < doubled ? doubled : requested;
        hkArrayUtil_reserve(result, allocator, array, grown, sizeof(*array->entries));
    }
    else
    {
        result->code = 0;
    }
    return result;
}
}   // namespace f4m_14063ab30

// @f4 0x14063ab80
// hknpWorld::accessBody   hknpworld.inl:137
namespace f4m_14063ab90 {
// addr: 0x14005b500
// src: PC_PDB_2019 0x14005b500
// src: public symbol name, PC_PDB_2019 0x14005b500
// hknpWorld::getBodyUnchecked(bodyId): read-locked body lookup by body id

struct hknpBody_14005b500 {
    char pad[0x90];
};

struct hknpBodyId_14005b500 {
    int32_t value;
};

struct hknpThreadSafetyCheck_14005b500 {
    char pad[1];
};

extern "C" {
// acquireReadAccess
void hknpThreadSafetyCheck_acquireWriteAccess(hknpThreadSafetyCheck_14005b500* check) throw();
// releaseReadAccess
void hknpThreadSafetyCheck_releaseWriteAccess(hknpThreadSafetyCheck_14005b500* check) throw();
}

struct ReadAccessGuard_14005b500 {
    hknpThreadSafetyCheck_14005b500& check;

    ReadAccessGuard_14005b500(hknpThreadSafetyCheck_14005b500& c) : check(c)
    {
        hknpThreadSafetyCheck_acquireWriteAccess(&check);
    }

    ~ReadAccessGuard_14005b500()
    {
        hknpThreadSafetyCheck_releaseWriteAccess(&check);
    }

private:
    ReadAccessGuard_14005b500& operator=(const ReadAccessGuard_14005b500&);
};

struct hknpWorld_14005b500 {
    char pad000[0x20];
    hknpBody_14005b500* bodies;
    char pad028[0x690 - 0x28];
    mutable hknpThreadSafetyCheck_14005b500 safetyCheck;

    const hknpBody_14005b500& hknpWorld_accessBody(hknpBodyId_14005b500 bodyId) const;
};

const hknpBody_14005b500& hknpWorld_14005b500::hknpWorld_accessBody(hknpBodyId_14005b500 bodyId) const
{
    ReadAccessGuard_14005b500 guard(safetyCheck);
    return bodies[bodyId.value];
}
}   // namespace f4m_14063ab90

// @f4 0x14063ae70
// hkRefPtr<hknpConvexShape const >::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_14063ae80 {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_setAndDontIncrementRefCount(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace f4m_14063ae80

// @f4 0x1429d9760
// `dynamic initializer for 'LoadedAreaBound::BroadphaseExitSet''   loadedareabound.cpp:78
namespace f4m_1429d9770 {
extern uint8_t destroy_BroadphaseExitSet;
void* atexit_f(void*);

void* init_BroadphaseExitSet(void) {
    return atexit_f(&destroy_BroadphaseExitSet);
}
}   // namespace f4m_1429d9770

// @f4 0x1429d9770
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429d9780 {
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
}   // namespace f4m_1429d9780

// @f4 0x1429d97a0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429d97b0 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429d97b0

// @f4 0x1429d97b0
// `dynamic initializer for 'LoadedAreaBound::HitListS''   loadedareabound.cpp:77
namespace f4m_1429d97c0 {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142c4a948[];
extern unsigned char LoadedAreaBound_HitListS[];
extern unsigned char DAT_1459db778[];
void BSTArrayBase_ctor(void*);
void BSTArrayBase_InitialReserve(void*, void*, int, int);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_HitListS();

void init_HitListS()
{
    BSTArrayHeapAllocator_ctor(LoadedAreaBound_HitListS);
    BSTArrayBase_ctor(DAT_1459db778);
    {
        StackObj20 tmp;
        tmp.m0 = DAT_142c4a948;
        tmp.m8 = LoadedAreaBound_HitListS;
        BSTArrayBase_InitialReserve(DAT_1459db778, &tmp, 8 + 2, 8);
    }
    atexit_f(destroy_HitListS);
}
}   // namespace f4m_1429d97c0

// @f4 0x1429d9810
// `dynamic initializer for 'LoadedAreaBound::MaxExtent''   loadedareabound.cpp:80
namespace f4m_1429d9820 {
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern float LoadedAreaBound_MaxExtent;
extern float DAT_1459db784;
extern float DAT_1459db788;

void init_MaxExtent()
{
    LoadedAreaBound_MaxExtent = NiPoint3_ZERO;
    DAT_1459db784 = DAT_145c08da4;
    DAT_1459db788 = DAT_145c08da8;
}
}   // namespace f4m_1429d9820

// @f4 0x1429d9850
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429d9860 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429d9860

// @f4 0x1429d9860
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_1429d9870 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429d9870

// @f4 0x1429d9870
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429d9880 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429d9880

// @f4 0x1429d9880
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_1429d9890 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_1429d9890

// @f4 0x1429d9890
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429d98a0 {
extern uint8_t destroy_MaxKeyValue_5;
void* atexit_f(void*);

void* init_MaxKeyValue_5(void) {
    return atexit_f(&destroy_MaxKeyValue_5);
}
}   // namespace f4m_1429d98a0

// @f4 0x1429d98a0
// `dynamic initializer for 'LoadedAreaBound::MinExtent''   loadedareabound.cpp:81
namespace f4m_1429d98b0 {
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern float LoadedAreaBound_MinExtent;
extern float DAT_1459db794;
extern float DAT_1459db798;

void init_MinExtent()
{
    LoadedAreaBound_MinExtent = NiPoint3_ZERO;
    DAT_1459db794 = DAT_145c08da4;
    DAT_1459db798 = DAT_145c08da8;
}
}   // namespace f4m_1429d98b0

// @f4 0x1429d98e0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429d98f0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_1429d98f0

// @f4 0x1429d9900
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429d9910 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429d9910

// @f4 0x1429d9920
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429d9930 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429d9930

// @f4 0x1429d9930
// `anonymous namespace'::`dynamic initializer for 'activateVelC''   loadedareabound.cpp:52
namespace f4m_1429d9940 {
extern __m128 DAT_142cbef60;
extern __m128 activateVelC_f;

// src: REASONED; Copies the static scalar value.
void init_activateVelC() {
    activateVelC_f = DAT_142cbef60;
}
}   // namespace f4m_1429d9940

// @f4 0x1429d9940
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429d9950 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429d9950

// @f4 0x1429d9960
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429d9970 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429d9970

// @f4 0x1429d9980
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429d9990 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429d9990

// @f4 0x1429d99a0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429d99b0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429d99b0

// @f4 0x1429d99c0
// `anonymous namespace'::`dynamic initializer for 'spUnitBoxShapeS''   loadedareabound.cpp:73
namespace f4m_1429d99d0 {
void destroy_spUnitBoxShapeS();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_spUnitBoxShapeS()
{
    atexit_f(destroy_spUnitBoxShapeS);
}
}   // namespace f4m_1429d99d0

// @f4 0x1429d99d0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429d99e0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_1459db7b4;
extern float DAT_1459db7b8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_1459db7b4 = fBS2HkScaleSC_f;
	DAT_1459db7b8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_1429d99e0

// @f4 0x1429d9a00
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429d9a10 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_1459db7a4;
extern float DAT_1459db7a8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_1459db7a4 = fHk2BSScaleSC;
	DAT_1459db7a8 = fHk2BSScaleSC;
}
}   // namespace f4m_1429d9a10

// @f4 0x142b703e0
// `dynamic atexit destructor for 'LoadedAreaBound::BroadphaseExitSet''
namespace f4m_142b703f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143718758;
void BSTScatterTableBase_dtor(void *object);

void destroy_BroadphaseExitSet_2() { BSTScatterTableBase_dtor(&DAT_143718758); }
}   // namespace f4m_142b703f0

// @f4 0x142b703f0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b70400 {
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
void DestroyNiPtrArray_142b70400() {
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
}   // namespace f4m_142b70400

// @f4 0x142b70450
// `dynamic atexit destructor for 'LoadedAreaBound::HitListS''
namespace f4m_142b70460 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray LoadedAreaBound_HitListS;
void BSTArray_DestructItems(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void destroy_HitListS()
{
    if (LoadedAreaBound_HitListS.heap.data) {
        BSTArray_DestructItems(&LoadedAreaBound_HitListS, 0, LoadedAreaBound_HitListS.base.size);
        LoadedAreaBound_HitListS.heap.Deallocate();
        LoadedAreaBound_HitListS.base.size = 0;
    }
    BSTArrayBase_dtor(&LoadedAreaBound_HitListS.base);
    BSTArrayHeapAllocator_dtor(&LoadedAreaBound_HitListS.heap);
}
}   // namespace f4m_142b70460

// @f4 0x142b704b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b704c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142b704c0

// @f4 0x142b704c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142b704d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142b704d0

// @f4 0x142b704d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b704e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142b704e0

// @f4 0x142b704e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142b704f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_9()
{
}
}   // namespace f4m_142b704f0

// @f4 0x142b704f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b70500 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_10()
{
}
}   // namespace f4m_142b70500

// @f4 0x142b70500
// `anonymous namespace'::`dynamic atexit destructor for 'spUnitBoxShapeS''
namespace f4m_142b70510 {
class RefObject_142b70510 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void DeleteThis();  // slot 3

    // Drops one reference (the low 16 bits at +8), deleting the object on the last one; nothing when its size is 0.
    void RemoveReference()
    {
        if (size != 0) {
            long* word = reinterpret_cast<long*>(&references);
            uint32_t old;
            uint32_t next;
            do {
                old = *word;
                next = (((old - 1) ^ old) & 0xFFFF) ^ old;
            } while (static_cast<uint32_t>(_InterlockedCompareExchange(word, next, old)) != old);
            if (!static_cast<uint16_t>(next)) {
                DeleteThis();
            }
        }
    }

    uint16_t references;  // 08
    uint16_t size;        // 0A
};
extern RefObject_142b70510* DAT_1459db760;

// Releases the reference held at 0x1459db760 and clears it.
void destroy_spUnitBoxShapeS()
{
    if (DAT_1459db760) {
        DAT_1459db760->RemoveReference();
    }
    DAT_1459db760 = 0;
}
}   // namespace f4m_142b70510
