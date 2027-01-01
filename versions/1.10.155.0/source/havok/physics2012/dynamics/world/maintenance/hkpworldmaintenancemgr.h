#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hkStepInfo;
class hkpWorld;

class hkpWorldMaintenanceMgr : public hkReferencedObject {
public:
    virtual void init(hkpWorld *) = 0;
    virtual void performMaintenance(hkpWorld *, hkStepInfo &) = 0;
    virtual void performMaintenanceNoSplit(hkpWorld *, hkStepInfo &) = 0;
    HK_DECLARE_CLASS_ALLOCATOR(hkpWorldMaintenanceMgr);
};
