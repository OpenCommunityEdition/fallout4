#pragma once
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkbaseobject.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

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
        Link(unsigned char, unsigned char);
        Link();
        unsigned char m_cellA;  // 0x0
        unsigned char m_cellB;  // 0x1
    };
    virtual void onShiftWorld(const hkVector4f &) = 0;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpSpaceSplitter(hknpSpaceSplitter::SpaceSplitterType);
    virtual ~hknpSpaceSplitter();
    int getCellIdx(const hkVector4f & pos) const;
    int getNumCells() const;
    static int getLinkIdx(int cellIdx0, int cellIdx1);
    static int isLinkFlipped(int cellIdx0, int cellIdx1);
    static int getLinkIdxUnchecked(int, int);
    int getNumLinks() const;
    void islandActivated(int, const hkAabb &);
    void setNumCells(int);
    void applyThreadData(const hknpSpaceSplitterData *, int, const hkIntSpaceUtil *);
    void calcInitialCellPositions(hknpWorld *);
    void initSortedLinks(int);
    static void scheduleLinks(int, int, hknpSpaceSplitter::Link *, hknpSpaceSplitter::Link *);
    static unsigned char s_cellPairToLinkIdlookup[289];
    hkArray<hknpSpaceSplitter::Link, hkContainerHeapAllocator> m_linksSortedForMultithreadedSolving;  // 0x8
    hkPadSpu<unsigned int> m_type;  // 0x18
protected:
    hkPadSpu<int> m_numGridCells;  // 0x1c
    hkPadSpu<int> m_numLinks;  // 0x20
};

struct hknpSpaceSplitterData {
    class Int64Vector4 {
    public:
        void setZero();
        void add(const hkIntVector &);
        void add(const hknpSpaceSplitterData::Int64Vector4 &);
        void addMul(const hkIntVector & a, int b);
        void convertToF32(hkVector4f &) const;
        __int64 m_values[4];  // 0x0
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void reset();
    hknpSpaceSplitterData::Int64Vector4 m_cellCenter[16];  // 0x0
};

class hknpSingleCellSpaceSplitter : public hknpSpaceSplitter {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpSingleCellSpaceSplitter();
    void getCellIdxImpl(const hkVector4f & pos, int * cellOut) const;
    void islandActivatedImpl(int, const hkAabb &);
    void applyThreadDataImpl(const hknpSpaceSplitterData *, int, const hkIntSpaceUtil *);
    virtual void onShiftWorld(const hkVector4f &);
    void calcInitialCellPositionsImpl(hknpWorld *);
};

class hknpGridSpaceSplitter : public hknpSpaceSplitter {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpGridSpaceSplitter(float, int);
    void getCellIdxImpl(const hkVector4f &, int *) const;
    void islandActivatedImpl(int, const hkAabb &);
    void applyThreadDataImpl(const hknpSpaceSplitterData *, int, const hkIntSpaceUtil *);
    virtual void onShiftWorld(const hkVector4f &);
    void calcInitialCellPositionsImpl(hknpWorld *);
    hkVector4f m_origin;  // 0x30
    hkSimdFloat32 m_shiftAxis0;  // 0x40
    hkSimdFloat32 m_shiftAxis1;  // 0x50
    hkVector4f m_axis0;  // 0x60
    hkVector4f m_axis1;  // 0x70
    hkPadSpu<int> m_numSplits;  // 0x80
    hkPadSpu<int> m_splitMask;  // 0x84
};

class hknpDynamicSpaceSplitter : public hknpSpaceSplitter {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpDynamicSpaceSplitter(int);
    void getCellIdxImpl(const hkVector4f &, int *) const;
    void islandActivatedImpl(int, const hkAabb &);
    void applyThreadDataImpl(const hknpSpaceSplitterData *, int, const hkIntSpaceUtil *);
    virtual void onShiftWorld(const hkVector4f &);
    void calcInitialCellPositionsImpl(hknpWorld *);
    int m_totalPopulation;  // 0x28
    int m_populationCount[16];  // 0x2c
    hkVector4f m_clusterCenters[16];  // 0x70
};
