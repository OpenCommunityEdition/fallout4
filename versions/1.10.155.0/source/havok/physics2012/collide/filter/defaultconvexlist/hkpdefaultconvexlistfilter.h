#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/collide/filter/hkpconvexlistfilter.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkpCdBody;
struct hkInternalClassMember;
struct hkpCollisionInput;

class hkpDefaultConvexListFilter : public hkpConvexListFilter {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpDefaultConvexListFilter);
    static const hkClass &staticClass();
    hkpDefaultConvexListFilter(hkFinishLoadedObjectFlag);
    hkpDefaultConvexListFilter() {}
    virtual hkpConvexListFilter::ConvexListCollisionType getConvexListCollisionType(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &) const;
    static const hkInternalClassMember Members[];
};
