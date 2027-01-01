#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/dynamics/motion/hknpmotionid.h"

class hknpBodyManager;
class hknpMotion;
class hknpMotionManager;
class hknpSpaceSplitter;
struct hkContainerHeapAllocator;
struct hknpIdxRange;
struct hknpMotionCinfo;
template <class TYPE> class hknpGrid;

class hknpMotionManager {
    friend class hknpWorld;
public:
    class MotionIterator {
    public:
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(MotionIterator);
        MotionIterator(const hknpMotionManager &);
        void next();
        bool isValid() const { return m_index != 0x7FFFFFFF; }
        hknpMotionId getMotionId() const;
        const hknpMotion &getMotion() const;
    private:
        const hknpMotionManager &m_motionManager;
        unsigned int m_index;
    };
    struct CellData {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(CellData);
        CellData(const CellData &);
        CellData();
        hkArray<hknpMotionId, hkContainerHeapAllocator> m_solverIdToMotionId;
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpMotionManager);
    hknpMotionManager();
    ~hknpMotionManager();
    void initialize(hknpMotion *, int, hknpBodyManager *, hknpSpaceSplitter &);
    unsigned int getCapacity() const;
    const hknpMotion *getMotionBuffer() const;
    const hknpMotion &getMotion(hknpMotionId id) const { return m_motions[id.value()]; }
    hknpMotion *accessMotionBuffer();
    bool isFull() const;
    hkBool relocateMotionBuffer(hknpMotion *, unsigned int);
    hknpMotionId allocateMotion();
    void initializeMotion(hknpMotion *, const hknpMotionCinfo &, const hknpSpaceSplitter &) const;
    void markMotionForDeletion(hknpMotionId);
    int deleteMarkedMotions();
    unsigned int getNumAllocatedMotions() const { return m_numAllocatedMotions; }
    hknpMotionId getPeakMotionId() const;
    MotionIterator getMotionIterator() const;
    unsigned int isMotionValid(hknpMotionId id) const;
    void rebuildFreeList();
    void getMotionCinfo(hknpMotionId, hknpMotionCinfo &) const;
    int getNumCells() const;
    const hkArray<hknpMotionId, hkContainerHeapAllocator> &getSolverIdToMotionIdForCell(int cellIndex) const;
    void updateCellIdx(hknpMotion &motion, hknpMotionId motionId, unsigned char newCellIndex);
    int calcNumActiveMotions() const;
    void buildSolverIdToMotionIdMap(hknpGrid<hknpIdxRange> &, hkArray<hknpMotionId, hkContainerHeapAllocator> &);
    void rebuildMotionHistogram(const hknpSpaceSplitter &);
    void addActiveMotion(hknpMotion &, hknpMotionId);
    void removeActiveMotion(hknpMotion &, hknpMotionId);
    void lockMotionTables();
    void unlockMotionTables();
    void checkConsistency() const;
protected:
    static void overrideCellIndexInternal(hknpMotion &motion, unsigned char cellIndex);
    hknpBodyManager *m_bodyManager;
    hkArray<hknpMotion, hkContainerHeapAllocator> m_motions;
    hkBool m_motionBufferIsUserOwned;
    hknpMotionId m_firstFreeMotionId;
    hknpMotionId m_firstMarkedMotionId;
    unsigned int m_numAllocatedMotions;
    unsigned int m_numMarkedMotions;
    unsigned int m_peakMotionIndex;
    hkArray<CellData, hkContainerHeapAllocator> m_activeMotionGrid;
    hkBool m_isLocked;
};

#include "havok/physics/physics/dynamics/motion/hknpmotionmanager.inl"
