#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSTArray_inst.h"
#include "NiRefObject.h"

// @f4 0x1406372b0
// LoadedAreaBound::KillSDM   loadedareabound.cpp:449
namespace f4m_1406372c0 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext_1406372c0
{
    explicit ScopedMemoryContext_1406372c0(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_1406372c0() throw() { etMemContextS = saved; }

    uint32_t saved;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Slot1();
    virtual void Slot2();
    virtual void deleteThisReferencedObject();   // 0x18

    void removeReference()
    {
        if (m_memSizeAndFlags)
        {
            long expected;
            long updated;
            do
            {
                expected = m_refAndSize;
                updated = (((expected - 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange(&m_refAndSize, updated, expected) != expected);
            if ((updated & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        volatile long m_refAndSize;
        struct
        {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

extern hkReferencedObject* DAT_1459db760;   // spUnitBoxShapeS

class LoadedAreaBound
{
public:
    static void KillSDM();
};

// src: PC_PDB_2019 0x1406372c0
void LoadedAreaBound::KillSDM()
{
    ScopedMemoryContext_1406372c0 context(0x32);
    if (DAT_1459db760)
        DAT_1459db760->removeReference();
    DAT_1459db760 = 0;
}
}   // namespace f4m_1406372c0

// @f4 0x140637350
// LoadedAreaBound::Create   loadedareabound.cpp:301
#pragma push_macro("g_vectorfConstants")
namespace f4m_140637360 {
#define g_vectorfConstants g_vectorfConstants_f

extern __declspec(thread) unsigned etMemContextS;   // thread memory context
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;       // thread is inside a physics step

struct MemoryContextScope {
    unsigned previous;
    MemoryContextScope(unsigned current) : previous(etMemContextS) { etMemContextS = current; }
    ~MemoryContextScope() { etMemContextS = previous; }
};

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* apInstanceBuffer, unsigned int* apuiInitFence);

static inline void* AllocateFromManager(unsigned __int64 size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
}

class bhkWorld;
class hknpBSWorld {
public:
    char worldState[0x6d0];
    bhkWorld* pOwner;
};
class bhkWorld {
public:
    char worldState[0x60];
    hknpBSWorld* world;
};

extern void hknpBSWorld_markForWrite(hknpBSWorld const* self);
extern void hknpBSWorld_unmarkForRead(hknpBSWorld const* self);
extern void hknpBSWorld_unmarkForWrite(hknpBSWorld const* self);

struct WorldLock {
    enum Mode { Read, Write, None };
    hknpBSWorld* world;
    Mode mode;
    WorldLock(bhkWorld* owner) : mode(Write)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks) {
            world = owner ? owner->world : 0;
            if (world)
                hknpBSWorld_markForWrite(world);
        } else {
            mode = None;
            world = 0;
        }
    }
    ~WorldLock()
    {
        if (world) {
            if (mode == Read)
                hknpBSWorld_unmarkForRead(world);
            else
                hknpBSWorld_unmarkForWrite(world);
        }
    }
};

class hknpShape : public hkReferencedObject {
public:
    enum ScaleMode { SCALE_SURFACE, SCALE_VERTICES };
};
class hknpConvexShape : public hknpShape {
};
class hknpScaledConvexShape : public hknpShape {
public:
    hknpScaledConvexShape(const hknpConvexShape* childShape, const hkVector4f& scale, ScaleMode mode);
    char shapeState[0x60];
};

struct hknpBodyQualityIdDiscriminant;
struct hknpBodyQualityId : hkHandle<hkUint8, 0xff, hknpBodyQualityIdDiscriminant> {
    hknpBodyQualityId() {}
    explicit hknpBodyQualityId(int value) : hkHandle<hkUint8, 0xff, hknpBodyQualityIdDiscriminant>(value) {}
};
struct hknpMaterialIdDiscriminant;
struct hknpMaterialId : hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> {
    hknpMaterialId() {}
    explicit hknpMaterialId(int value) : hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant>(value) {}
};
struct hknpMotionIdDiscriminant;
struct hknpMotionId : hkHandle<hkUint32, 0x7fffffff, hknpMotionIdDiscriminant> {
    hknpMotionId() {}
    explicit hknpMotionId(int value) : hkHandle<hkUint32, 0x7fffffff, hknpMotionIdDiscriminant>(value) {}
    static hknpMotionId invalid() { return hknpMotionId(InvalidValue); }
};

enum hknpBodyFlags { HKNP_BODY_FLAG_BOUND = 0x10 };

struct hknpBodyCinfo {
    hknpBodyCinfo();

    const hknpShape* m_shape;
    hkUint32 m_reservedBodyId;
    hknpMotionId m_motionId;
    hknpBodyQualityId m_qualityId;
    hknpMaterialId m_materialId;
    hkUint32 m_collisionFilterInfo;
    hkFlags<hknpBodyFlags, hkUint32> m_flags;
    hkReal m_collisionLookAheadDistance;
    const char* m_name;
    hkUlong m_userData;
    hkVector4f m_position;
    hkVector4f m_orientation;
    hkUlong m_spuFlags;
    hkReferencedObject* m_localFrame;
};

struct hknpMaterial {
    hknpMaterial();
    void synchronizeFlags();

    const char* m_name;
    hkUint32 m_isExclusive;
    hkInt32 m_flags;
    hkUint8 m_triggerType;
    char materialState[0x3f];
};

class hknpPhysicsSystemData : public hkReferencedObject {
public:
    hknpPhysicsSystemData();

    hkArray<hknpMaterial> m_materials;
    hkArray<char> m_motionProperties;
    hkArray<char> m_motionCinfos;
    hkArray<hknpBodyCinfo> m_bodyCinfos;
    hkArray<char> m_constraintCinfos;
    hkArray<hkRefPtr<const hkReferencedObject> > m_referencedObjects;
    const char* m_name;
};

class bhkPhysicsSystem {
public:
    void* operator new(size_t size) { return AllocateFromManager(size); }
    bhkPhysicsSystem(hknpPhysicsSystemData& data);
    char systemState[0x28];
};

struct hknpBodyId {
    hkUint32 m_value;
};

class bhkNPCollisionObject {
public:
    struct VTable {
        void* methods[0x170 / 8];
        void (*SetWorld)(bhkNPCollisionObject*, bhkWorld*);
    };
    void* operator new(size_t size) { return AllocateFromManager(size); }
    bhkNPCollisionObject(unsigned int systemBodyIndex, bhkPhysicsSystem& system);
    hknpBodyId GetBodyId() const;

    VTable* vtable;
    char objectState[0x28];
};

struct hknpEventHandlerInput;
struct hknpEvent;
struct hknpEventSignal;
typedef void (*hknpEventHandler)(const hknpEventHandlerInput&, const hknpEvent&);

extern hknpEventSignal& hknpWorld_getEventSignal(hknpBSWorld* self, int eventType, hknpBodyId id);
extern hknpEventSignal& hknpWorld_getEventSignal_2(hknpBSWorld* self, int eventType);
extern bool hkSignal2_hasSubscription(hknpEventSignal* self, void* object, hknpEventHandler method);
extern void* hkSignal2_subscribe(hknpEventSignal* self, hknpEventHandler method, char const* name);
extern void LoadedAreaBound_BroadphaseExit(const hknpEventHandlerInput&, const hknpEvent&);

class TESObjectCELL {
public:
    bhkWorld* GetHavokWorld();
    bool IsInterior() const { return (cellFlags & 1) != 0; }

    char formState[0x40];
    unsigned char cellFlags;
};

extern bhkNPCollisionObject* LoadedAreaBound_pBoundCollisionsAS[6];
extern const hknpConvexShape* DAT_1459db760;

class LoadedAreaBound {
public:
    void* vtable;
    unsigned refCount;
    hkAabb LoadedBounds;
    TESObjectCELL* pCurrentCell;
    hknpBSWorld* pWorld;
    bool bRecomputeBounds;

protected:
    void Create(TESObjectCELL& arCell, const hkAabb& arboundAABB);
    void ClearBound(unsigned int aiIndex);
    static void ContactEvent(const hknpEventHandlerInput&, const hknpEvent&);
};

static const float fBoundScale = 1.0f;
static const float fBoundThickness = 0.5f;
static const float fExteriorExtraHeight = 5.0f;

// src: PC_PDB_2019 0x140637360
void LoadedAreaBound::Create(TESObjectCELL& arCell, const hkAabb& arboundAABB)
{
    MemoryContextScope memoryContext(0x32);

    LoadedBounds.setEmpty();

    hkVector4f maxExtent;
    hkVector4f minExtent;
    const float boundScale = fBoundScale;
    maxExtent.set(arboundAABB.m_max(0) + boundScale, arboundAABB.m_max(1) + boundScale,
                  arboundAABB.m_max(2) + boundScale, 0.0f);
    minExtent.set(arboundAABB.m_min(0) - boundScale, arboundAABB.m_min(1) - boundScale,
                  arboundAABB.m_min(2) - boundScale, 0.0f);
    LoadedBounds.m_max = maxExtent;
    LoadedBounds.m_min = minExtent;

    bhkWorld* cellWorld = arCell.GetHavokWorld();
    if (!pWorld)
        pWorld = cellWorld ? cellWorld->world : 0;

    if (pWorld) {
        WorldLock lock(pWorld->pOwner);

        for (unsigned int i = 0; i < 6; ++i) {
            ClearBound(i);

            float extraHeight = arCell.IsInterior() ? 0.0f : fExteriorExtraHeight;
            hkVector4f wallMax;
            hkVector4f wallMin;
            switch (i) {
            case 0:
                wallMax.set(arboundAABB.m_max(0) + fBoundThickness, arboundAABB.m_max(1) + fBoundThickness,
                            arboundAABB.m_min(2) - fBoundScale, 0.0f);
                wallMin.set(arboundAABB.m_min(0) - fBoundThickness, arboundAABB.m_min(1) - fBoundThickness,
                            arboundAABB.m_min(2) - fBoundScale - fBoundThickness, 0.0f);
                break;
            case 1:
                wallMax.set(arboundAABB.m_max(0) + fBoundThickness, arboundAABB.m_max(1) + fBoundThickness,
                            arboundAABB.m_max(2) + fBoundScale + fBoundThickness + extraHeight, 0.0f);
                wallMin.set(arboundAABB.m_min(0) - fBoundThickness, arboundAABB.m_min(1) - fBoundThickness,
                            arboundAABB.m_max(2) + extraHeight + fBoundScale, 0.0f);
                break;
            case 2:
                wallMax.set(arboundAABB.m_max(0) + fBoundScale, arboundAABB.m_min(1) - fBoundScale,
                            arboundAABB.m_max(2) + extraHeight + fBoundScale, 0.0f);
                wallMin.set(arboundAABB.m_min(0) - fBoundScale, arboundAABB.m_min(1) - fBoundScale - fBoundThickness,
                            arboundAABB.m_min(2) - fBoundScale, 0.0f);
                break;
            case 3:
                wallMax.set(arboundAABB.m_min(0) - fBoundScale, arboundAABB.m_max(1) + fBoundThickness,
                            arboundAABB.m_max(2) + extraHeight + fBoundScale, 0.0f);
                wallMin.set(arboundAABB.m_min(0) - fBoundScale - fBoundThickness, arboundAABB.m_min(1) - fBoundThickness,
                            arboundAABB.m_min(2) - fBoundScale, 0.0f);
                break;
            case 4:
                wallMax.set(arboundAABB.m_max(0) + fBoundScale + fBoundThickness, arboundAABB.m_max(1) + fBoundThickness,
                            arboundAABB.m_max(2) + extraHeight + fBoundScale, 0.0f);
                wallMin.set(arboundAABB.m_max(0) + fBoundScale, arboundAABB.m_min(1) - fBoundThickness,
                            arboundAABB.m_min(2) - fBoundScale, 0.0f);
                break;
            case 5:
                wallMax.set(arboundAABB.m_max(0) + fBoundScale, arboundAABB.m_max(1) + fBoundScale + fBoundThickness,
                            arboundAABB.m_max(2) + extraHeight + fBoundScale, 0.0f);
                wallMin.set(arboundAABB.m_min(0) - fBoundScale, arboundAABB.m_max(1) + fBoundScale,
                            arboundAABB.m_min(2) - fBoundScale, 0.0f);
                break;
            }

            hknpPhysicsSystemData* data = new hknpPhysicsSystemData();

            hkVector4f halfExtents;
            halfExtents.setSub(wallMax, wallMin);
            halfExtents.mul(hkVector4f::getConstant<HK_QUADREAL_INV_2>());
            hkVector4f center;
            center.setAdd(wallMin, wallMax);
            center.mul(hkVector4f::getConstant<HK_QUADREAL_INV_2>());

            hknpScaledConvexShape* shape =
                new hknpScaledConvexShape(DAT_1459db760, halfExtents, hknpShape::SCALE_SURFACE);

            hknpBodyCinfo& bodyCinfo = data->m_bodyCinfos.expandOne();
            bodyCinfo.m_qualityId = hknpBodyQualityId(0);
            bodyCinfo.m_collisionFilterInfo = 0;
            bodyCinfo.m_shape = shape;
            bodyCinfo.m_position = center;
            bodyCinfo.m_flags.orWith(HKNP_BODY_FLAG_BOUND);
            bodyCinfo.m_motionId = hknpMotionId::invalid();
            bodyCinfo.m_materialId = hknpMaterialId(data->m_materials.getSize());

            hknpMaterial& material = data->m_materials.expandOne();
            material.m_triggerType = 1;
            material.synchronizeFlags();

            data->m_referencedObjects.pushBack(shape);
            shape->removeReference();

            bhkPhysicsSystem* system = new bhkPhysicsSystem(*data);
            data->removeReference();

            bhkNPCollisionObject* collisionObject = new bhkNPCollisionObject(0, *system);
            if (arCell.GetHavokWorld())
                collisionObject->vtable->SetWorld(collisionObject, arCell.GetHavokWorld());
            LoadedAreaBound_pBoundCollisionsAS[i] = collisionObject;

            hknpEventSignal& contactSignal = hknpWorld_getEventSignal(pWorld, 0, collisionObject->GetBodyId());
            if (!hkSignal2_hasSubscription(&contactSignal, 0, &LoadedAreaBound::ContactEvent))
                hkSignal2_subscribe(&contactSignal, &LoadedAreaBound::ContactEvent, "BoundListener");

            hknpEventSignal& exitSignal = hknpWorld_getEventSignal_2(pWorld, 0xc);
            if (!hkSignal2_hasSubscription(&exitSignal, 0, &LoadedAreaBound_BroadphaseExit))
                hkSignal2_subscribe(&exitSignal, &LoadedAreaBound_BroadphaseExit, "LoadedAreaBound::BroadphaseExit");
        }
    }
}
}   // namespace f4m_140637360
#pragma pop_macro("g_vectorfConstants")

// @f4 0x140638ce0
// LoadedAreaBound::GetBoundFromCell   loadedareabound.cpp:462
namespace f4m_140638cf0 {
class hknpBSWorld;
class bhkWorld {
  public:
    char worldState[0x60];
    hknpBSWorld *spWorldNP;
};
class CellHfCollision {
  public:
    void CalcAabb(hkAabb &) const;
};
class ExtraDataList {
  public:
    CellHfCollision *GetCellHfCollision() const;
};
class TESObjectCELL {
  public:
    char formAndLocks[0x40];
    unsigned short sCellFlags, sCellGameFlags;
    unsigned char cCellState;
    ExtraDataList *spExtraList;
    bhkWorld *GetbhkWorld() const;
    bool GetMaxHeight(float &) const;
};
struct GridCell {
    bool IsAttached() const { return pCell && pCell->cCellState == 8; }
    TESObjectCELL *pCell;
};
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}
class GridCellArray {
  public:
    char gridOrigin[0x10];
    unsigned int size;
    char gridAndAttachQueue[0x2c];
    class QueuedDetach {
      public:
        TESObjectCELL *pCell;
        unsigned long long detachData;
    };
    BSTArray<QueuedDetach, BSTArrayHeapAllocator> QueuedDetachA;
    GridCell *Get(unsigned int, unsigned int) const;
};

struct hknpBody {
    hkTransformf m_transform;
    unsigned m_flags;
    char bodyData[0x4c];
};
struct hknpBodyId {
    unsigned value;
};
class hknpThreadSafetyCheck {
  public:
    void acquireReadAccess();
    void releaseReadAccess();
};
struct hknpBodyManager {
    void *m_world;
    void *m_motionManager;
    hkArray<hknpBody> m_bodies;
    char bodyState[0x40];
    unsigned m_peakBodyIndex;
    struct BodyIterator {
        const hknpBodyManager &manager;
        int index;
        BodyIterator(const hknpBodyManager &m) : manager(m), index(0) { next(); }
        void next() {
            while (++index <= static_cast<int>(manager.m_peakBodyIndex)) {
                if (manager.m_bodies[index].m_flags & 3)
                    return;
            }
            index = -1;
        }
        const hknpBody &getBody() const { return manager.m_bodies[index]; }
    };
};
class hknpWorld : public hkReferencedObject {
  public:
    hknpBodyManager m_bodyManager;
    char worldState[0x690 - 0x10 - sizeof(hknpBodyManager)];
    hknpThreadSafetyCheck m_threadSafetyCheck;
    void getBodyAabb(hknpBodyId, hkAabb &) const;
    hknpBodyManager::BodyIterator getBodyIterator() {
        struct ReadAccess {
            hknpThreadSafetyCheck &check;
            ReadAccess(hknpThreadSafetyCheck &c) : check(c) { check.acquireReadAccess(); }
            ~ReadAccess() { check.releaseReadAccess(); }
        } access(m_threadSafetyCheck);
        return hknpBodyManager::BodyIterator(m_bodyManager);
    }
};
class hknpBSWorld : public hknpWorld {
  public:
    char worldTail[0x6d0 - sizeof(hknpWorld)];
    bhkWorld *m_userData;
};
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;
extern void hknpBSWorld_markForRead(const hknpBSWorld *);
extern void hknpBSWorld_unmarkForRead(const hknpBSWorld *);
extern void hknpBSWorld_unmarkForWrite(const hknpBSWorld *);
class bhkWorldReadLock {
    hknpBSWorld *world;
    int mode;

  public:
    bhkWorldReadLock(bhkWorld *owner) : mode(0) {
        if (!bhkAutoWorldMark_UseEmptyMarks) {
            world = owner ? owner->spWorldNP : 0;
            if (world)
                hknpBSWorld_markForRead(world);
        } else {
            world = 0;
            mode = 2;
        }
    }
    ~bhkWorldReadLock() {
        if (world) {
            if (mode == 0)
                hknpBSWorld_unmarkForRead(world);
            else
                hknpBSWorld_unmarkForWrite(world);
        }
    }
};
extern const float DAT_142c4b1cc, DAT_142cbef50;
extern float fBS2HkScaleSC;
struct CellBoundUpdate {
    hkAabb &worldAabb;
    CellBoundUpdate(hkAabb &aabb) : worldAabb(aabb) {}
    __forceinline void operator()(TESObjectCELL *cell) const {
        CellHfCollision *collision = cell->spExtraList->GetCellHfCollision();
        if (collision)
            collision->CalcAabb(worldAabb);
        float height = 0;
        if (cell->GetMaxHeight(height)) {
            const float converted = height * fBS2HkScaleSC;
            worldAabb.m_max(2) = converted > worldAabb.m_max(2) ? converted : worldAabb.m_max(2);
        }
    }
};
// The queued detach visitor receives the same bound by reference as the grid walk.
extern BSContainer::ForEachResult BSTArray_ForEach(BSTArray<GridCellArray::QueuedDetach, BSTArrayHeapAllocator> *,
                                                const CellBoundUpdate &);

class LoadedAreaBound : public NiRefObject {
    hkAabb LoadedBounds;
    TESObjectCELL *pCurrentCell;
    hknpBSWorld *pWorld;
    bool bRecomputeBounds;

  protected:
    bool GetBoundFromCell(TESObjectCELL *, GridCellArray *, hkAabb &);
};

// src: PC_PDB_2019 0x140638cf0
bool LoadedAreaBound::GetBoundFromCell(TESObjectCELL *apCell, GridCellArray *apCellGrid, hkAabb &arBound) {
    bhkWorld *world = apCell->GetbhkWorld();
    pWorld = world ? world->spWorldNP : 0;
    if (pWorld) {
        hkAabb worldAabb;
        worldAabb.setEmpty();
        if (apCell->sCellFlags & 1) {
            bhkWorldReadLock lock(pWorld->m_userData);
            hknpBodyManager::BodyIterator it = pWorld->getBodyIterator();
            for (; it.index != -1; it.next()) {
                unsigned flags = it.getBody().m_flags;
                if ((flags & 1) && !(flags & 16)) {
                    hkAabb bodyAabb;
                    hknpBodyId id = {static_cast<unsigned>(it.index)};
                    pWorld->getBodyAabb(id, bodyAabb);
                    worldAabb.includeAabb(bodyAabb);
                }
            }
        } else if (apCellGrid) {

            CellBoundUpdate cellBoundUpdate(worldAabb);
            CellBoundUpdate queuedUpdate = cellBoundUpdate;
            unsigned size = apCellGrid->size;
            for (unsigned x = 0; x < size; ++x) {
                for (unsigned y = 0; y < size; ++y) {
                    const GridCell &gridCell = *apCellGrid->Get(x, y);
                    TESObjectCELL *cell = gridCell.pCell;
                    if (gridCell.IsAttached()) {
                        cellBoundUpdate(cell);
                    }
                }
            }
            BSTArray_ForEach(&apCellGrid->QueuedDetachA, queuedUpdate);
            worldAabb.m_max(2) += DAT_142c4b1cc;
            worldAabb.m_min(2) += DAT_142cbef50;
        }
        arBound = worldAabb;
        return arBound.isValid();
    }
    return false;
}
}   // namespace f4m_140638cf0

// @f4 0x14063acb0
// hknpWorld::getBodyTransform   hknpworld.inl:238
namespace f4m_14063acc0 {
struct hknpBodyId
{
    int m_value;
};

struct hkVector4f
{
    float m_x;
    float m_y;
    float m_z;
    float m_w;
};

struct hkRotationf
{
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

struct hkTransformf
{
    hkRotationf m_rotation;
    hkVector4f m_translation;
};

struct hknpBody
{
    hkTransformf m_transform;
    unsigned char m_padding40_90[0x90 - 0x40];
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

    unsigned char m_padding00_40[0x40];
};

struct hknpReadAccessGuard
{
    hknpThreadSafetyCheck& m_check;

    hknpReadAccessGuard(hknpThreadSafetyCheck& check)
        : m_check(check)
    {
        m_check.acquireReadAccess();
    }

    ~hknpReadAccessGuard()
    {
        m_check.releaseReadAccess();
    }
};

class hknpBodyManager
{
public:
    unsigned char m_padding00_10[0x10];
    hknpBody* m_bodies;
};

class hknpWorld
{
public:
    unsigned char m_base[0x10];
    hknpBodyManager m_bodyManager;
    unsigned char m_mid[0x690 - 0x10 - sizeof(hknpBodyManager)];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

    hkTransformf const& getBodyTransform(hknpBodyId bodyId) const;
};

// src: PC_PDB_2019 0x14063acc0
hkTransformf const& hknpWorld::getBodyTransform(hknpBodyId bodyId) const
{
    hknpReadAccessGuard guard1(m_threadSafetyCheck);
    hknpReadAccessGuard guard2(m_threadSafetyCheck);
    return m_bodyManager.m_bodies[bodyId.m_value].m_transform;
}
}   // namespace f4m_14063acc0

// @f4 0x14063ad60
// hknpWorld::isBodyAdded   hknpworld.inl:97
namespace f4m_14063ad70 {
// src: PC_PDB_2019 0x14063ad70  hknpWorld::isBodyAdded (Havok 2014.1, hknpWorld.inl)

struct hknpBodyId
{
    hkUint32 m_serialAndIndex;
    __forceinline int value() const { return (int)m_serialAndIndex; }
    __forceinline bool isValid() const { return m_serialAndIndex != 0x7fffffff; }
};

class hknpBody
{
public:
    enum FlagsEnum { IS_STATIC = 1 << 0, IS_DYNAMIC = 1 << 1 };
    __forceinline hkBool32 isValid() const { return m_flags.anyIsSet(IS_STATIC | IS_DYNAMIC); }
    __forceinline hkBool32 isAddedToWorld() const { return m_broadPhaseId + 1 != 0; }

    hkUint8 m_pad0[0x40];
    hkFlags<FlagsEnum, hkUint32> m_flags;
    hkUint8 m_pad44[0x6c - 0x44];
    hkUint32 m_broadPhaseId;
    hkUint8 m_pad70[0x90 - 0x70];
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    hkUint8 m_state[0x10];
};

struct hknpReadScope
{
    __forceinline hknpReadScope(hknpThreadSafetyCheck& check) : m_check(&check) { m_check->acquireReadAccess(); }
    __forceinline ~hknpReadScope() { m_check->releaseReadAccess(); }
    hknpThreadSafetyCheck* m_check;
};

class hknpBodyManager
{
public:
    __forceinline hkBool32 isBodyValid(hknpBodyId id) const
    {
        return id.isValid() && (hkUint32)id.value() < (hkUint32)m_bodies.getCapacity() && m_bodies[id.value()].isValid();
    }
    __forceinline const hknpBody& getBody(hknpBodyId id) const { return m_bodies[id.value()]; }

    hkUint8 m_pad0[0x10];
    hkArray<hknpBody> m_bodies;
};

class hknpWorld
{
public:
    hkBool32 isBodyAdded(hknpBodyId bodyId) const;

    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        hknpBodyId id = bodyId;
        hknpReadScope scope(m_threadSafetyCheck);
        return m_bodyManager.isBodyValid(id);
    }

    hkUint8 m_pad0[0x10];
    hknpBodyManager m_bodyManager;
    hkUint8 m_pad1[0x690 - 0x10 - sizeof(hknpBodyManager)];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

hkBool32 hknpWorld::isBodyAdded(hknpBodyId bodyId) const
{
    hknpReadScope scope(m_threadSafetyCheck);
    return isBodyValid(bodyId) && m_bodyManager.getBody(bodyId).isAddedToWorld();
}
}   // namespace f4m_14063ad70
