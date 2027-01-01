#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkpCdBody;
struct hkInternalClassMember;
struct hkpCollisionInput;

class hkpConvexListFilter : public hkReferencedObject {
public:
    enum ConvexListCollisionType {
        TREAT_CONVEX_LIST_AS_NORMAL,
        TREAT_CONVEX_LIST_AS_LIST,
        TREAT_CONVEX_LIST_AS_CONVEX,
    };
    virtual ConvexListCollisionType getConvexListCollisionType(const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &) const = 0;
    static const hkClass &staticClass();
    HK_DECLARE_CLASS_ALLOCATOR(hkpConvexListFilter);
protected:
    hkpConvexListFilter() {}
public:
    hkpConvexListFilter(hkFinishLoadedObjectFlag);
    static const hkInternalClassMember Members[];
};
