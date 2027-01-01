#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/physics/collide/filter/hknpcollisionfilter.h"
#include "havok/physics/physics/collide/query/hknpcollisionquery.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hknpBody;
class hknpDisableCollisionFilter;
class hknpWorld;
struct hkInternalClassMember;
struct hknpBodyId;
struct hknpBodyIdPair;
struct hknpQueryFilterData;

class hknpDisableCollisionFilter : public hknpCollisionFilter {
public:
    static const hkClass &staticClass();
    HK_DECLARE_CLASS_ALLOCATOR(hknpDisableCollisionFilter);
    hknpDisableCollisionFilter(hkFinishLoadedObjectFlag flag) : hknpCollisionFilter(flag) {}
    hknpDisableCollisionFilter();
    virtual int filterBodyPairs(const hknpWorld &, hknpBodyIdPair *, int) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, bool, const hknpCollisionFilter::FilterInput &, const hknpCollisionFilter::FilterInput &) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, const hknpQueryFilterData &, const hknpBody &) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, hknpBodyId, hknpBodyId) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, unsigned char) const;
    static hknpDisableCollisionFilter *getInstancePtr();
    static const hkInternalClassMember Members[];
    static hknpDisableCollisionFilter g_instance;
};
