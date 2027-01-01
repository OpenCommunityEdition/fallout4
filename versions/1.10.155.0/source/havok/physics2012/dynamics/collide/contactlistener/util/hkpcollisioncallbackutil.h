#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/dynamics/collide/contactlistener/util/hkpendofstepcallbackutil.h"
#include "havok/physics2012/dynamics/constraint/hkpconstraintlistener.h"
#include "havok/physics2012/dynamics/world/extensions/hkpworldextension.h"

class hkpConstraintInstance;
class hkpWorld;

class hkpCollisionCallbackUtil : public hkpWorldExtension, public hkpConstraintListener {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpCollisionCallbackUtil);
    hkpCollisionCallbackUtil() : hkpWorldExtension(1001) {}
    static void requireCollisionCallbackUtil(hkpWorld *);
    static void releaseCollisionCallbackUtil(hkpWorld *);
    static hkpCollisionCallbackUtil *findCollisionCallbackUtil(const hkpWorld *);
    virtual void performAttachments(hkpWorld *);
    virtual void performDetachments(hkpWorld *);
    virtual void constraintAddedCallback(hkpConstraintInstance *);
    virtual void constraintRemovedCallback(hkpConstraintInstance *);
    static const int s_id;
    hkpEndOfStepCallbackUtil m_endOfStepCallbackUtil;
};
