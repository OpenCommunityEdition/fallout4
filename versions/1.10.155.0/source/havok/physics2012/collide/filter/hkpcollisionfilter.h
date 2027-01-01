#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics2012/collide/filter/hkpcollidablecollidablefilter.h"
#include "havok/physics2012/collide/filter/hkpraycollidablefilter.h"
#include "havok/physics2012/collide/filter/hkpshapecollectionfilter.h"
#include "havok/physics2012/collide/shape/query/hkprayshapecollectionfilter.h"

class hkAabb;
class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkpBvTreeShape;
class hkpCdBody;
class hkpCollidable;
class hkpShapeContainer;
class hkpWorld;
struct hkInternalClassMember;
struct hkpCollisionInput;
struct hkpShapeRayCastInput;
struct hkpWorldRayCastInput;

class hkpCollisionFilter : public hkReferencedObject, public hkpCollidableCollidableFilter, public hkpShapeCollectionFilter, public hkpRayShapeCollectionFilter, public hkpRayCollidableFilter {
public:
    enum hkpFilterType {
        HK_FILTER_UNKNOWN,
        HK_FILTER_NULL,
        HK_FILTER_GROUP,
        HK_FILTER_LIST,
        HK_FILTER_CUSTOM,
        HK_FILTER_PAIR,
        HK_FILTER_CONSTRAINT,
    };
    virtual void init(hkpWorld *) {}
    static const hkClass &staticClass();
    HK_DECLARE_CLASS_ALLOCATOR(hkpCollisionFilter);
    hkpCollisionFilter(hkFinishLoadedObjectFlag);
    hkpCollisionFilter();
    virtual hkBool isCollisionEnabled(const hkpWorldRayCastInput &, const hkpCollidable &) const = 0;
    virtual hkBool isCollisionEnabled(const hkpShapeRayCastInput &, const hkpShapeContainer &, unsigned int) const = 0;
    virtual hkBool isCollisionEnabled(const hkpCollisionInput &, const hkpCdBody &, const hkpCdBody &, const hkpShapeContainer &, const hkpShapeContainer &, unsigned int, unsigned int) const = 0;
    virtual hkBool isCollisionEnabled(const hkpCollisionInput &, const hkpCdBody &, const hkpCdBody &, const hkpShapeContainer &, unsigned int) const = 0;
    virtual hkBool isCollisionEnabled(const hkpCollidable &, const hkpCollidable &) const = 0;
    virtual int numShapeKeyHitsLimitBreached(const hkpCollisionInput &, const hkpCdBody &, const hkpCdBody &, const hkpBvTreeShape *, hkAabb &, unsigned int *, int) const;
    static const hkInternalClassMember Members[];
    unsigned int m_prepad[2];
    hkEnum<hkpFilterType, unsigned int> m_type;
    unsigned int m_postpad[3];
};
