#pragma once
#include "havok/source/physics/physics/collide/shape/hknpshapetype.h"

class hkTransformf;
class hknpCollisionQueryCollector;
class hknpShape;
struct hknpClosestPointsQuery;
struct hknpCollisionQueryContext;
struct hknpQueryFilterData;
struct hknpShapeCastQuery;
struct hknpShapeQueryInfo;

class hknpCollisionQueryDispatcherBase {
public:
    enum BaseType {
        NONE,
        CONVEX,
        COMPRESSED_MESH,
        EXTERN_MESH,
        STATIC_COMPOUND,
        DYNAMIC_COMPOUND,
        HEIGHT_FIELD,
        LOD,
        MASKED,
        SCALED_CONVEX,
        USER,
        NUM_BASE_TYPES,
    };
    template <class T>
    struct DispatchTable {
        void setFunction(const hknpCollisionQueryDispatcherBase::BaseType queryType, const hknpCollisionQueryDispatcherBase::BaseType targetType, T func, unsigned int shapeMask);
        T getFunction(const hknpCollisionQueryDispatcherBase::BaseType queryType, const hknpCollisionQueryDispatcherBase::BaseType targetType) const;
        T m_dispatchTable[11][11];
    };
    typedef unsigned int ShapeMask;
    typedef void (*ShapeCastFunc)(hknpCollisionQueryContext *, const hknpShapeCastQuery &, const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *, hknpCollisionQueryCollector *);
    typedef void (*ClosestPointsFunc)(hknpCollisionQueryContext *, const hknpClosestPointsQuery &, const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *);
    typedef hknpCollisionQueryDispatcherBase::DispatchTable<void (*)(hknpCollisionQueryContext *, const hknpClosestPointsQuery &, const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *)> ?$DispatchTable@P6AXPEAUhknpCollisionQueryContext@@AEBUhknpClosestPointsQuery@@AEBUhknpShapeQueryInfo@@PEBVhknpShape@@AEBUhknpQueryFilterData@@2AEBVhkTransformf@@_NPEAVhknpCollisionQueryCollector@@@Z;
    typedef hknpCollisionQueryDispatcherBase::DispatchTable<void (*)(hknpCollisionQueryContext *, const hknpShapeCastQuery &, const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *, hknpCollisionQueryCollector *)> ?$DispatchTable@P6AXPEAUhknpCollisionQueryContext@@AEBUhknpShapeCastQuery@@AEBUhknpShapeQueryInfo@@PEBVhknpShape@@AEBUhknpQueryFilterData@@2AEBVhkTransformf@@_NPEAVhknpCollisionQueryCollector@@7@Z;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpCollisionQueryDispatcherBase();
    ~hknpCollisionQueryDispatcherBase();
    void setBaseShapeType(hknpShapeType::Enum shapeType, hknpCollisionQueryDispatcherBase::BaseType dispatchType);
    hknpCollisionQueryDispatcherBase::BaseType getBaseShapeType(hknpShapeType::Enum shapeType) const;
    void castShape(hknpCollisionQueryContext *, const hknpShapeCastQuery &, const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *, hknpCollisionQueryCollector *) const;
    void getClosestPoints(hknpCollisionQueryContext *, const hknpClosestPointsQuery &, const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *) const;
    static const unsigned int defaultShapeMask;
protected:
    hknpCollisionQueryDispatcherBase::BaseType m_baseTypeMap[20];  // 0x0
public:
    hknpCollisionQueryDispatcherBase::DispatchTable<void (*)(hknpCollisionQueryContext *, const hknpClosestPointsQuery &, const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *)> m_closestPointsDispatchTable;  // 0x50
    hknpCollisionQueryDispatcherBase::DispatchTable<void (*)(hknpCollisionQueryContext *, const hknpShapeCastQuery &, const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *, hknpCollisionQueryCollector *)> m_shapeCastDispatchTable;  // 0x418
};

class hknpCollisionQueryDispatcher : public hknpCollisionQueryDispatcherBase {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpCollisionQueryDispatcher(unsigned int shapeMask);
};

class hknpShapeCastQueryDispatcher : public hknpCollisionQueryDispatcherBase {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpShapeCastQueryDispatcher(unsigned int);
};

class hknpGetClosestPointsQueryDispatcher : public hknpCollisionQueryDispatcherBase {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpGetClosestPointsQueryDispatcher(unsigned int);
};
