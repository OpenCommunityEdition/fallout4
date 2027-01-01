#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/physics/collide/shape/hknpshapetype.h"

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
        void setFunction(const BaseType queryType, const BaseType targetType, T func, unsigned int shapeMask);
        T getFunction(const BaseType queryType, const BaseType targetType) const;
        T m_dispatchTable[11][11];
    };
    typedef unsigned int ShapeMask;
    typedef void (*ShapeCastFunc)(hknpCollisionQueryContext *, const hknpShapeCastQuery &, const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *, hknpCollisionQueryCollector *);
    typedef void (*ClosestPointsFunc)(hknpCollisionQueryContext *, const hknpClosestPointsQuery &, const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *);
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpCollisionQueryDispatcherBase);
    hknpCollisionQueryDispatcherBase();
    ~hknpCollisionQueryDispatcherBase();
    void setBaseShapeType(hknpShapeType::Enum shapeType, BaseType dispatchType);
    BaseType getBaseShapeType(hknpShapeType::Enum shapeType) const;
    void castShape(hknpCollisionQueryContext *, const hknpShapeCastQuery &, const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *, hknpCollisionQueryCollector *) const;
    void getClosestPoints(hknpCollisionQueryContext *, const hknpClosestPointsQuery &, const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *) const;
    static const unsigned int defaultShapeMask;
protected:
    BaseType m_baseTypeMap[20];
public:
    DispatchTable<void (*)(hknpCollisionQueryContext *, const hknpClosestPointsQuery &, const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *)> m_closestPointsDispatchTable;
    DispatchTable<void (*)(hknpCollisionQueryContext *, const hknpShapeCastQuery &, const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *, hknpCollisionQueryCollector *)> m_shapeCastDispatchTable;
};

class hknpCollisionQueryDispatcher : public hknpCollisionQueryDispatcherBase {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpCollisionQueryDispatcher);
    hknpCollisionQueryDispatcher(unsigned int shapeMask);
};

class hknpShapeCastQueryDispatcher : public hknpCollisionQueryDispatcherBase {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpShapeCastQueryDispatcher);
    hknpShapeCastQueryDispatcher(unsigned int);
};

class hknpGetClosestPointsQueryDispatcher : public hknpCollisionQueryDispatcherBase {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpGetClosestPointsQueryDispatcher);
    hknpGetClosestPointsQueryDispatcher(unsigned int);
};

#include "havok/physics/physics/collide/query/dispatcher/hknpcollisionquerydispatcher.inl"
