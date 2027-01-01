#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/dynamics/collide/filter/pair/hkppaircollisionfilter.h"
#include "havok/physics2012/dynamics/constraint/hkpconstraintlistener.h"

class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkpCollisionFilter;
class hkpConstraintInstance;
class hkpWorld;
struct hkInternalClassMember;
struct hkpConstraintBrokenEvent;
struct hkpConstraintRepairedEvent;

class hkpConstraintCollisionFilter : public hkpPairCollisionFilter, public hkpConstraintListener {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpConstraintCollisionFilter);
    static const hkClass &staticClass();
    hkpConstraintCollisionFilter(hkFinishLoadedObjectFlag);
    hkpConstraintCollisionFilter(const hkpCollisionFilter *);
    virtual ~hkpConstraintCollisionFilter();
    void updateFromWorld(hkpWorld *);
    virtual void init(hkpWorld *);
    virtual void constraintAddedCallback(hkpConstraintInstance *);
    virtual void constraintRemovedCallback(hkpConstraintInstance *);
    virtual void constraintBreakingCallback(const hkpConstraintBrokenEvent &);
    virtual void constraintRepairedCallback(const hkpConstraintRepairedEvent &);
    void _constraintBreakingCallbackImmediate(hkpConstraintInstance *, hkBool);
    static const hkInternalClassMember Members[];
};
