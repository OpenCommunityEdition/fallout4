#pragma once
#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/physics2012/collide/broadphase/hkpbroadphase.h"

class hkBool;
class hkpBroadPhaseCastCollector;
class hkpBroadPhaseHandle;
class hkpBroadPhaseHandlePair;
class hkpCollidable;
struct hkAabbUint32;
struct hkContainerHeapAllocator;
template <class T> class hkArrayBase;

class hkp3AxisSweep : public hkpBroadPhase {
public:
    enum MarkerHandling {
        MARKERS_ADD_NEW_OVERLAPS,
        MARKERS_IGNORE,
        MARKERS_REMOVE_NEW_OVERLAPS,
    };
    enum hkpBpMarkerUse {
        HK_BP_NO_MARKER,
        HK_BP_USE_MARKER,
    };
    enum hkpBpQuerySingleType {
        HK_BP_REPORT_HANDLES,
        HK_BP_REPORT_NODES,
        HK_BP_COLLECTOR,
    };
    class hkpBpMarker {
    public:
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpBpMarker);
        unsigned short m_nodeIndex;
        unsigned short m_value;
        hkArray<unsigned short, hkContainerHeapAllocator> m_overlappingObjects;
    };
    class hkpBpNode {
    public:
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpBpNode);
        unsigned short &getMin(int);
        unsigned short &getMax(int);
        bool isMarker() const;
        bool isNotMarker() const;
        hkpBpMarker &getMarker(hkpBpMarker *) const;
        unsigned int xyDisjoint(const hkpBpNode &) const;
        unsigned int xzDisjoint(const hkpBpNode &) const;
        unsigned int yzDisjoint(const hkpBpNode &) const;
        static const int s_memberOffsets[0];
        unsigned short min_y;
        unsigned short min_z;
        unsigned short max_y;
        unsigned short max_z;
        unsigned short min_x;
        unsigned short max_x;
        hkpBroadPhaseHandle *m_handle;
    };
    class hkpBpEndPoint {
    public:
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpBpEndPoint);
        static unsigned int isMaxPoint(int);
        int isMaxPoint() const;
        hkBool operator<(const hkpBpEndPoint &) const;
        unsigned short m_value;
        unsigned short m_nodeIndex;
    };
    class hkpBpAxis {
    public:
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpBpAxis);
        hkpBpAxis(hkpBpEndPoint *, int);
        hkpBpAxis();
        void insert(hkpBpNode *, int, unsigned short, unsigned short, unsigned short &, unsigned short &);
        void remove(int, int);
        const hkpBpEndPoint *find(const hkpBpEndPoint *, const hkpBpEndPoint *, unsigned short) const;
        hkArray<hkpBpEndPoint, hkContainerHeapAllocator> m_endPoints;
    };
    typedef unsigned short BpInt;
    HK_DECLARE_CLASS_ALLOCATOR(hkp3AxisSweep);
    hkp3AxisSweep(const hkVector4f &, const hkVector4f &, int);
    virtual ~hkp3AxisSweep();
    void checkConsistency();
    virtual hkpBroadPhase::BroadPhaseType getType() const;
    virtual void addObject(hkpBroadPhaseHandle *, const hkAabb &, hkArray<hkpBroadPhaseHandlePair, hkContainerHeapAllocator> &, bool);
    virtual void addObject(hkpBroadPhaseHandle *, const hkAabbUint32 &, hkArray<hkpBroadPhaseHandlePair, hkContainerHeapAllocator> &, bool);
    virtual void addObjectBatch(const hkArrayBase<hkpBroadPhaseHandle *> &, const hkArrayBase<hkAabb> &, hkArray<hkpBroadPhaseHandlePair, hkContainerHeapAllocator> &);
    virtual void removeObject(hkpBroadPhaseHandle *, hkArray<hkpBroadPhaseHandlePair, hkContainerHeapAllocator> &);
    virtual void removeObjectBatch(const hkArrayBase<hkpBroadPhaseHandle *> &, hkArray<hkpBroadPhaseHandlePair, hkContainerHeapAllocator> &);
    virtual int getNumObjects() const;
    virtual void updateAabbs(hkpBroadPhaseHandle **, const hkAabb *, int, hkArray<hkpBroadPhaseHandlePair, hkContainerHeapAllocator> &, hkArray<hkpBroadPhaseHandlePair, hkContainerHeapAllocator> &);
    virtual void updateAabbsUint32(hkpBroadPhaseHandle **, const hkAabbUint32 *, int, hkArray<hkpBroadPhaseHandlePair, hkContainerHeapAllocator> &, hkArray<hkpBroadPhaseHandlePair, hkContainerHeapAllocator> &);
    virtual void defragment();
    virtual void querySingleAabb(const hkAabb &, hkArray<hkpBroadPhaseHandlePair, hkContainerHeapAllocator> &) const;
    virtual void querySingleAabbWithCollector(const hkAabb &, hkpBroadPhaseCastCollector *) const;
    virtual void reQuerySingleObject(const hkpBroadPhaseHandle *, hkArray<hkpBroadPhaseHandlePair, hkContainerHeapAllocator> &) const;
    virtual bool areAabbsOverlapping(const hkpBroadPhaseHandle *, const hkpBroadPhaseHandle *) const;
    virtual void getAllAabbs(hkArray<hkAabb, hkContainerHeapAllocator> &) const;
    virtual void getAabb(const hkpBroadPhaseHandle *, hkAabb &) const;
    virtual void getExtents(hkVector4f &, hkVector4f &) const;
    virtual void castRay(const hkpBroadPhase::hkpCastRayInput &, hkpBroadPhaseCastCollector *, int) const;
    virtual void castAabb(const hkpBroadPhase::hkpCastAabbInput &, hkpBroadPhaseCastCollector &) const;
    virtual int getAabbCacheSize() const;
    virtual void calcAabbCache(const hkArrayBase<hkpCollidable *> &, char *) const;
    virtual void calcAabbCache(const hkAabb &, char *) const;
protected:
    void calcAabbCacheInternal(const hkArrayBase<const hkpBpNode *> &, char *) const;
public:
    virtual void shiftAllObjects(const hkVector4f &, hkVector4f &, hkArray<hkpBroadPhaseHandlePair, hkContainerHeapAllocator> &);
    virtual void shiftBroadPhase(const hkVector4f &, hkVector4f &, hkArray<hkpBroadPhaseHandlePair, hkContainerHeapAllocator> &);
    const hkAabb &getOriginalAabb() const;
    virtual void set32BitOffsetAndScale(const hkVector4f &, const hkVector4f &, const hkVector4f &);
    void collide1Axis(const hkpBpNode *, int, hkArray<hkpBroadPhaseHandlePair, hkContainerHeapAllocator> &);
    void collide1Axis(const hkpBpNode *, int, const hkpBpNode *, int, MarkerHandling, hkArray<hkpBroadPhaseHandlePair, hkContainerHeapAllocator> &);
    static void beginOverlapCheckMarker(hkpBpMarker *, hkpBpNode &, int, hkpBpNode &, hkArray<hkpBroadPhaseHandlePair, hkContainerHeapAllocator> &);
    static void endOverlapCheckMarker(hkpBpMarker *, hkpBpNode &, int, hkpBpNode &, hkArray<hkpBroadPhaseHandlePair, hkContainerHeapAllocator> &);
    static void beginOverlap(hkpBpNode &, hkpBpNode &, hkArray<hkpBroadPhaseHandlePair, hkContainerHeapAllocator> &);
    static void endOverlap(hkpBpNode &, hkpBpNode &, hkArray<hkpBroadPhaseHandlePair, hkContainerHeapAllocator> &);
    static void _convertAabbToInt(const hkAabb &, const hkVector4f &, const hkVector4f &, const hkVector4f &, hkAabbUint32 &);
    void convertAabbToInt(const hkAabb &, hkAabbUint32 &) const;
    void convertVectorToInt(const hkVector4f &, unsigned int *) const;
    void convertAabbToBroadPhaseResolution(const hkAabbUint32 &, hkAabbUint32 &) const;
    int getNumMarkers() const;
    virtual void getOffsetLowHigh32bit(hkVector4f &, hkVector4f &) const;
    void _fixDeterministicOrderAfterNodeIdWasDecreased(int);
    void updateAabb(hkpBroadPhaseHandle *, const hkAabbUint32 &, hkArray<hkpBroadPhaseHandlePair, hkContainerHeapAllocator> &, hkArray<hkpBroadPhaseHandlePair, hkContainerHeapAllocator> &);
protected:
    void updateNodesAfterInsert(hkpBpNode *, int, hkpBpNode &);
    void updateNodesAfterDelete(hkpBpNode *, int, hkpBpNode &);
    void updateNodesAfterBatchTailInsert(hkpBpNode *, int, int, int *);
    void querySingleAabbAddObject(hkpBroadPhaseHandle *, int, const unsigned int *, hkpBpNode &, hkArray<hkpBroadPhaseHandlePair, hkContainerHeapAllocator> &) const;
    void querySingleAabbRemoveObject(hkpBroadPhaseHandle *, int, const unsigned int *, hkpBpNode &, hkArray<hkpBroadPhaseHandlePair, hkContainerHeapAllocator> &) const;
    void setBitsBasedOnXInterval(int, int, const hkpBpNode &, unsigned short, unsigned int *) const;
    void querySingleAabbSub(hkpBroadPhaseHandle *, const unsigned int *, hkpBpNode &, hkpBpQuerySingleType, hkArray<hkpBroadPhaseHandlePair, hkContainerHeapAllocator> *, hkArrayBase<const hkpBpNode *> *, hkpBroadPhaseCastCollector *) const;
    void _querySingleAabb(const hkAabb &, hkpBpQuerySingleType, hkArray<hkpBroadPhaseHandlePair, hkContainerHeapAllocator> *, hkArrayBase<const hkpBpNode *> *, hkpBroadPhaseCastCollector *) const;
    void getAabbFromNode(const hkpBpNode &, hkAabb &) const;
public:
    virtual void checkDeterminism();
    static __m128 s_MaxVal;
    hkAabb m_aabb;
    hkVector4f m_offsetLow;
    hkVector4f m_offsetHigh;
    hkVector4f m_scale;
    hkVector4f m_offsetLow32bit;
    hkVector4f m_offsetHigh32bit;
    hkVector4f m_scale32bit;
    hkArray<hkpBpNode, hkContainerHeapAllocator> m_nodes;
    hkpBpAxis m_axis[3];
    int m_numMarkers;
    int m_ld2NumMarkers;
    hkpBpMarker *m_markers;
    hkSimdFloat32 m_intToFloatFloorCorrection;
};
