#pragma once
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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpConstraintCollisionFilter(hkFinishLoadedObjectFlag);
    hknpConstraintCollisionFilter(const hknpCollisionFilter *);
    virtual ~hknpConstraintCollisionFilter();
    void updateFromWorld(hknpWorld *);
    void subscribeToWorld(hknpWorld *);
    void unsubscribeFromWorld();
    void onConstraintEnabledSignal(hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>);
    void onConstraintDisabledSignal(hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>);
    static const hkInternalClassMember Members[0];
protected:
    hknpWorld * m_subscribedWorld;  // 0x30
};
