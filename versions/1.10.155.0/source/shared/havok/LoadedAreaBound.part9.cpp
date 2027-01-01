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
