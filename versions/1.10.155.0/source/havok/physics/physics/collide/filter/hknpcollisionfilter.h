#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/collide/query/hknpcollisionquery.h"
#include "havok/physics/physics/hknptypes.h"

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
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(FilterInput);
        hknpQueryFilterData m_filterData;
        const hknpBody *m_body;
        const hknpShape *m_rootShape;
        const hknpShape *m_parentShape;
        unsigned int m_shapeKey;
        const hknpShape *m_shape;
    };
    virtual int filterBodyPairs(const hknpWorld &, hknpBodyIdPair *, int) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, unsigned char) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, const hknpQueryFilterData &, const hknpBody &) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, hknpBodyId, hknpBodyId) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, bool, const FilterInput &, const FilterInput &) const = 0;
    static const FilterInput &getQueryShapeInput(bool, const FilterInput &, const FilterInput &);
    static const FilterInput &getTargetShapeInput(bool, const FilterInput &, const FilterInput &);
    HK_DECLARE_CLASS_ALLOCATOR(hknpCollisionFilter);
    static const hkClass &staticClass();
    hknpCollisionFilter(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag) {}
    hknpCollisionFilter(Type type) : m_type(type) {}
    virtual ~hknpCollisionFilter() {}
    static const hkInternalClassMember Members[];
    hkEnum<Type, unsigned char> m_type;
};
