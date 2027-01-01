#include "bscore/memorydefs.h"
#include "bscore/memoryusagetracker.h"

void MemoryUsageTracker::ModMemUsage(unsigned int aiMemContext, __int64 aiAmount) {
    ModMemUsage(static_cast<MEM_CONTEXT>(aiMemContext > 0xFFFFFF ? aiMemContext >> 24 : aiMemContext), MEM_CATEGORY_SYSTEM, aiAmount, true);
}

unsigned __int64 MemoryUsageTracker::GetMemUsedByContext(MEM_CONTEXT aiMemContext) const {
    if (aiMemContext <= MC_TOTAL)
        return iMemUsedByContextAndCategory[aiMemContext][3];
    return 0;
}

unsigned __int64 MemoryUsageTracker::GetMaxMemUsedByContext(MEM_CONTEXT aiMemContext) const {
    if (aiMemContext <= MC_TOTAL)
        return iMaxMemUsedByContextAndCategory[aiMemContext][3];
    return 0;
}

unsigned __int64 MemoryUsageTracker::GetMemUsedByContextAndCategory(MEM_CONTEXT aiMemContext, MEM_CATEGORY aiMemCategory) const {
    return iMemUsedByContextAndCategory[aiMemContext][aiMemCategory];
}

unsigned __int64 MemoryUsageTracker::GetMaxMemUsedByContextAndCategory(MEM_CONTEXT aiMemContext, MEM_CATEGORY aiMemCategory) const {
    return iMaxMemUsedByContextAndCategory[aiMemContext][aiMemCategory];
}

void MemoryUsageTracker::ResetMaxMemContexts() {
    Lock.Lock();
    for (unsigned int i = 0; i < 126; ++i) {
        iMaxMemUsedByContextAndCategory[i][0] = iMemUsedByContextAndCategory[i][0];
        iMaxMemUsedByContextAndCategory[i][1] = iMemUsedByContextAndCategory[i][1];
        iMaxMemUsedByContextAndCategory[i][2] = iMemUsedByContextAndCategory[i][2];
        iMaxMemUsedByContextAndCategory[i][3] = iMemUsedByContextAndCategory[i][3];
    }
    Lock.Unlock();
}

const char *MemoryUsageTracker::GetMemContextName(MEM_CONTEXT aeContext) {
    return s_pMemContextNames[aeContext];
}

const char *MemoryUsageTracker::GetMemCategoryName(MEM_CATEGORY aeCategory) {
    return s_pMemCategoryNames[aeCategory];
}

const char *MemoryUsageTracker::GetMemGroupName(MEM_GROUP aeGroup) {
    return s_pMemGroupNames[aeGroup];
}

MEM_GROUP MemoryUsageTracker::GetMemGroupFromContext(MEM_CONTEXT aiIndex) {
    return s_MemContextGroup[aiIndex];
}
