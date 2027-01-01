#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/physics/collide/filter/pair/hknppaircollisionfilter.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hknpCollisionFilter;
class hknpWorld;
struct hkInternalClassMember;
struct hknpConstraintIdDiscriminant;
template <class T, int U, class V> struct hkHandle;

class hknpConstraintCollisionFilter : public hknpPairCollisionFilter {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hknpConstraintCollisionFilter);
    static const hkClass &staticClass();
    hknpConstraintCollisionFilter(hkFinishLoadedObjectFlag);
    hknpConstraintCollisionFilter(const hknpCollisionFilter *);
    virtual ~hknpConstraintCollisionFilter();
    void updateFromWorld(hknpWorld *);
    void subscribeToWorld(hknpWorld *);
    void unsubscribeFromWorld();
    void onConstraintEnabledSignal(hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>);
    void onConstraintDisabledSignal(hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>);
    static const hkInternalClassMember Members[];
protected:
    hknpWorld *m_subscribedWorld;
};
