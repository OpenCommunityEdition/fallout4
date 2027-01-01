#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/physics/constraint/data/hkpconstraintinfo.h"

class hkpConstraintInstance;

class hkpConstraintOwner : public hkReferencedObject {
public:
    virtual void addConstraintToCriticalLockedIsland(hkpConstraintInstance *) {}
    virtual void removeConstraintFromCriticalLockedIsland(hkpConstraintInstance *) {}
    virtual void addCallbackRequest(hkpConstraintInstance *, int) {}
    virtual void checkAccessRw() {}
    HK_DECLARE_CLASS_ALLOCATOR(hkpConstraintOwner);
    void addConstraintInfo(hkpConstraintInstance *, hkpConstraintInfo &);
    void subConstraintInfo(hkpConstraintInstance *, hkpConstraintInfo &);
    hkpConstraintInfo m_constraintInfo;
};
