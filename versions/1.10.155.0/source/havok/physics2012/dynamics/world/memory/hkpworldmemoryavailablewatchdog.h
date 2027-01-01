#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkpSimulationIsland;
class hkpWorld;
struct hkInternalClassMember;

class hkWorldMemoryAvailableWatchDog : public hkReferencedObject {
public:
    struct MemUsageInfo {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(MemUsageInfo);
        int m_maxRuntimeBlockSize;
        int m_sumRuntimeBlockSize;
        hkpSimulationIsland *m_largestSimulationIsland;
    };
    virtual int getAmountOfFreeHeapMemoryRequested() = 0;
    virtual void freeHeapMemoryTillRequestedAmountIsAvailable(hkpWorld *) = 0;
    virtual void reduceConstraintsInIsland(const MemUsageInfo &, int) = 0;
    static const hkClass &staticClass();
    HK_DECLARE_CLASS_ALLOCATOR(hkWorldMemoryAvailableWatchDog);
    hkWorldMemoryAvailableWatchDog(hkFinishLoadedObjectFlag);
    hkWorldMemoryAvailableWatchDog();
    static const hkInternalClassMember Members[];
};
