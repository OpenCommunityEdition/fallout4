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
