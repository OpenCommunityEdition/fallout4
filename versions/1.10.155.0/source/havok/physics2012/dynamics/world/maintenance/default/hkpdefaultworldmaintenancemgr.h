#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/dynamics/world/maintenance/hkpworldmaintenancemgr.h"

class hkStepInfo;
class hkpWorld;

class hkpDefaultWorldMaintenanceMgr : public hkpWorldMaintenanceMgr {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpDefaultWorldMaintenanceMgr);
    hkpDefaultWorldMaintenanceMgr();
    virtual void init(hkpWorld *);
    virtual void performMaintenance(hkpWorld *, hkStepInfo &);
    virtual void performMaintenanceNoSplit(hkpWorld *, hkStepInfo &);
private:
    void resetWorldTime(hkpWorld *, hkStepInfo &);
    void markIslandsForDeactivationDeprecated(hkpWorld *, hkStepInfo &);
protected:
    float m_minAllowedTimeValue;
    float m_maxAllowedTimeValue;
};
