#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkbaseobject.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkAabb;
class hkIntSpaceUtil;
class hkIntVector;
class hkVector4f;
class hknpWorld;
struct hkContainerHeapAllocator;
struct hknpSpaceSplitterData;

class hknpSpaceSplitter : public hkBaseObject {
public:
    enum SpaceSplitterType {
        TYPE_SINGLE,
        TYPE_DYNAMIC,
        TYPE_GRID,
    };
    struct Link {
        Link(unsigned char cellA, unsigned char cellB) : m_cellA(cellA), m_cellB(cellB) {}
        Link() {}
        unsigned char m_cellA;
        unsigned char m_cellB;
    };
    virtual void onShiftWorld(const hkVector4f &) = 0;
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpSpaceSplitter);
    hknpSpaceSplitter(SpaceSplitterType);
    virtual ~hknpSpaceSplitter() {}
    int getCellIdx(const hkVector4f &pos) const;
    int getNumCells() const { return m_numGridCells.val(); }
    static int getLinkIdx(int cellIdx0, int cellIdx1);
    static int isLinkFlipped(int cellIdx0, int cellIdx1) { return static_cast<unsigned int>(cellIdx1 - cellIdx0) >> 31; }
    static int getLinkIdxUnchecked(int cellIdx0, int cellIdx1);
    int getNumLinks() const { return m_numLinks.val(); }
    void islandActivated(int numBodies, const hkAabb &aabb);
    void setNumCells(int);
    void applyThreadData(const hknpSpaceSplitterData *threadData, int numThreadData, const hkIntSpaceUtil *intSpaceUtil);
    void calcInitialCellPositions(hknpWorld *);
    void initSortedLinks(int);
    static void scheduleLinks(int, int, Link *, Link *);
    static unsigned char s_cellPairToLinkIdlookup[289];
    hkArray<Link, hkContainerHeapAllocator> m_linksSortedForMultithreadedSolving;
    hkPadSpu<unsigned int> m_type;
protected:
    hkPadSpu<int> m_numGridCells;
    hkPadSpu<int> m_numLinks;
};

struct hknpSpaceSplitterData {
    class Int64Vector4 {
    public:
        template <int N>
        __int64 getComponent() const;
        void setZero() {
            m_values[0] = 0;
            m_values[1] = 0;
            m_values[2] = 0;
            m_values[3] = 0;
        }
        void add(const hkIntVector &);
        void add(const Int64Vector4 &v);
        void addMul(const hkIntVector &a, int b);
        void convertToF32(hkVector4f &vOut) const;
        __int64 m_values[4];
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpSpaceSplitterData);
    void reset() {
        for (unsigned int i = 0; i < 16; ++i) {
            m_cellCenter[i].m_values[0] = 0;
            m_cellCenter[i].m_values[1] = 0;
            m_cellCenter[i].m_values[2] = 0;
            m_cellCenter[i].m_values[3] = 0;
        }
    }
    Int64Vector4 m_cellCenter[16];
};

class hknpSingleCellSpaceSplitter : public hknpSpaceSplitter {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpSingleCellSpaceSplitter);
    hknpSingleCellSpaceSplitter();
    void getCellIdxImpl(const hkVector4f &pos, int *cellOut) const { *cellOut = 0; }
    void islandActivatedImpl(int, const hkAabb &) {}
    void applyThreadDataImpl(const hknpSpaceSplitterData *, int, const hkIntSpaceUtil *) {}
    virtual void onShiftWorld(const hkVector4f &) {}
    void calcInitialCellPositionsImpl(hknpWorld *);
};

class hknpGridSpaceSplitter : public hknpSpaceSplitter {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpGridSpaceSplitter);
    hknpGridSpaceSplitter(float, int);
    void getCellIdxImpl(const hkVector4f &, int *) const;
    void islandActivatedImpl(int, const hkAabb &) {}
    void applyThreadDataImpl(const hknpSpaceSplitterData *, int, const hkIntSpaceUtil *) {}
    virtual void onShiftWorld(const hkVector4f &);
    void calcInitialCellPositionsImpl(hknpWorld *);
    hkVector4f m_origin;
    hkSimdFloat32 m_shiftAxis0;
    hkSimdFloat32 m_shiftAxis1;
    hkVector4f m_axis0;
    hkVector4f m_axis1;
    hkPadSpu<int> m_numSplits;
    hkPadSpu<int> m_splitMask;
};

class hknpDynamicSpaceSplitter : public hknpSpaceSplitter {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpDynamicSpaceSplitter);
    hknpDynamicSpaceSplitter(int);
    void getCellIdxImpl(const hkVector4f &, int *) const;
    void islandActivatedImpl(int, const hkAabb &);
    void applyThreadDataImpl(const hknpSpaceSplitterData *, int, const hkIntSpaceUtil *);
    virtual void onShiftWorld(const hkVector4f &);
    void calcInitialCellPositionsImpl(hknpWorld *);
    int m_totalPopulation;
    int m_populationCount[16];
    hkVector4f m_clusterCenters[16];
};

#include "havok/physics/physics/dynamics/simulation/spacesplitter/hknpspacesplitter.inl"
