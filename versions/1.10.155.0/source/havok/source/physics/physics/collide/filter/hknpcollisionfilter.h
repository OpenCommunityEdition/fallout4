#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/collide/query/hknpcollisionquery.h"
#include "havok/source/physics/physics/hknptypes.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hknpBody;
class hknpShape;
class hknpWorld;
struct hkInternalClassMember;
struct hknpBodyId;
struct hknpBodyIdPair;

class hknpCollisionFilter : public hkReferencedObject {
public:
    enum Type {
        TYPE_UNKNOWN,
        TYPE_CONSTRAINT,
        TYPE_GROUP,
        TYPE_PAIR,
        TYPE_USER,
    };
    struct FilterInput {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hknpQueryFilterData m_filterData;  // 0x0
        const hknpBody * m_body;  // 0x10
        const hknpShape * m_rootShape;  // 0x18
        const hknpShape * m_parentShape;  // 0x20
        unsigned int m_shapeKey;  // 0x28
        const hknpShape * m_shape;  // 0x30
    };
    virtual int filterBodyPairs(const hknpWorld &, hknpBodyIdPair *, int) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, unsigned char) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, const hknpQueryFilterData &, const hknpBody &) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, hknpBodyId, hknpBodyId) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, bool, const hknpCollisionFilter::FilterInput &, const hknpCollisionFilter::FilterInput &) const = 0;
    static const hknpCollisionFilter::FilterInput & getQueryShapeInput(bool, const hknpCollisionFilter::FilterInput &, const hknpCollisionFilter::FilterInput &);
    static const hknpCollisionFilter::FilterInput & getTargetShapeInput(bool, const hknpCollisionFilter::FilterInput &, const hknpCollisionFilter::FilterInput &);
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 p);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpCollisionFilter(hkFinishLoadedObjectFlag type);
    hknpCollisionFilter(hknpCollisionFilter::Type type);
    virtual ~hknpCollisionFilter();
    static const hkInternalClassMember Members[0];
    hkEnum<hknpCollisionFilter::Type, unsigned char> m_type;  // 0x10
};
