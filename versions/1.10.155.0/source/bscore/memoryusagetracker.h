#pragma once
#include "bscore/bsspinlock.h"
#include "bscore/memorydefs.h"

class IMemoryManagerFile;

class MemoryUsageTracker {
public:
    MemoryUsageTracker();
    void ModMemUsage(MEM_CONTEXT aeContext, MEM_CATEGORY aeCategory, __int64 aiAmount, bool abHasSavedContext);
    void ModMemUsage(unsigned int aiMemContext, __int64 aiAmount);
    unsigned __int64 GetMemUsedByContext(MEM_CONTEXT aiMemContext) const;
    unsigned __int64 GetMaxMemUsedByContext(MEM_CONTEXT aiMemContext) const;
    unsigned __int64 GetMemUsedByCategory(MEM_CATEGORY aiMemCategory) const;
    unsigned __int64 GetMaxMemUsedByCategory(MEM_CATEGORY aiMemCategory) const;
    unsigned __int64 GetMemUsedByContextAndCategory(MEM_CONTEXT aiMemContext, MEM_CATEGORY aiMemCategory) const;
    unsigned __int64 GetMaxMemUsedByContextAndCategory(MEM_CONTEXT aiMemContext, MEM_CATEGORY aiMemCategory) const;
    void ResetMaxMemContexts();
    int OutputInfoToFile(IMemoryManagerFile *apFile);
    static const char *GetMemCategoryName(MEM_CATEGORY aeCategory);
    static const char *GetMemContextName(MEM_CONTEXT aeContext);
    static MEM_CONTEXT GetMemContextByName(const char *apName);
    static MEM_CATEGORY GetMemCategoryByName(const char *apName);
    static const char *GetMemGroupName(MEM_GROUP aeGroup);
    static MEM_GROUP GetMemGroupByName(const char *apName);
    static MEM_GROUP GetMemGroupFromContext(MEM_CONTEXT aiIndex);
private:
    static const char *const s_pMemContextNames[127];
    static const char *const s_pMemCategoryNames[4];
    static const char *const s_pMemGroupNames[21];
    static const MEM_GROUP s_MemContextGroup[127];
    __int64 iMemUsedByContextAndCategory[127][4];
    __int64 iMaxMemUsedByContextAndCategory[127][4];
    BSSpinLock Lock;
};
