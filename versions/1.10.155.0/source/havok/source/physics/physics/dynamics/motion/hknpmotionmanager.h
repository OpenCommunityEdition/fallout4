#pragma once
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/physics/physics/dynamics/motion/hknpmotionid.h"

class hknpBodyManager;
class hknpMotion;
class hknpMotionManager;
class hknpSpaceSplitter;
struct hkContainerHeapAllocator;
struct hknpIdxRange;
struct hknpMotionCinfo;
template <class T> class hknpGrid;

class hknpMotionManager {
public:
    class MotionIterator {
    public:
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        MotionIterator(const hknpMotionManager &);
        void next();
        bool isValid() const;
        hknpMotionId getMotionId() const;
        const hknpMotion & getMotion() const;
    private:
        const hknpMotionManager & m_motionManager;  // 0x0
        unsigned int m_index;  // 0x8
    };
    struct CellData {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        CellData(const hknpMotionManager::CellData &);
        CellData();
        hkArray<hknpMotionId, hkContainerHeapAllocator> m_solverIdToMotionId;  // 0x0
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpMotionManager();
    ~hknpMotionManager();
    void initialize(hknpMotion *, int, hknpBodyManager *, hknpSpaceSplitter &);
    unsigned int getCapacity() const;
    const hknpMotion * getMotionBuffer() const;
    hknpMotion * accessMotionBuffer();
    bool isFull() const;
    hkBool relocateMotionBuffer(hknpMotion *, unsigned int);
    hknpMotionId allocateMotion();
    void initializeMotion(hknpMotion *, const hknpMotionCinfo &, const hknpSpaceSplitter &) const;
    void markMotionForDeletion(hknpMotionId);
    int deleteMarkedMotions();
    unsigned int getNumAllocatedMotions() const;
    hknpMotionId getPeakMotionId() const;
    hknpMotionManager::MotionIterator getMotionIterator() const;
    unsigned int isMotionValid(hknpMotionId) const;
    void rebuildFreeList();
    void getMotionCinfo(hknpMotionId, hknpMotionCinfo &) const;
    int getNumCells() const;
    const hkArray<hknpMotionId, hkContainerHeapAllocator> & getSolverIdToMotionIdForCell(int) const;
    void updateCellIdx(hknpMotion & motion, hknpMotionId motionId, unsigned char newCellIndex);
    int calcNumActiveMotions() const;
    void buildSolverIdToMotionIdMap(hknpGrid<hknpIdxRange> &, hkArray<hknpMotionId, hkContainerHeapAllocator> &);
    void rebuildMotionHistogram(const hknpSpaceSplitter &);
    void addActiveMotion(hknpMotion &, hknpMotionId);
    void removeActiveMotion(hknpMotion &, hknpMotionId);
    void lockMotionTables();
    void unlockMotionTables();
    void checkConsistency() const;
protected:
    static void overrideCellIndexInternal(hknpMotion &, unsigned char);
    hknpBodyManager * m_bodyManager;  // 0x0
    hkArray<hknpMotion, hkContainerHeapAllocator> m_motions;  // 0x8
    hkBool m_motionBufferIsUserOwned;  // 0x18
    hknpMotionId m_firstFreeMotionId;  // 0x1c
    hknpMotionId m_firstMarkedMotionId;  // 0x20
    unsigned int m_numAllocatedMotions;  // 0x24
    unsigned int m_numMarkedMotions;  // 0x28
    unsigned int m_peakMotionIndex;  // 0x2c
    hkArray<hknpMotionManager::CellData, hkContainerHeapAllocator> m_activeMotionGrid;  // 0x30
    hkBool m_isLocked;  // 0x40
};
