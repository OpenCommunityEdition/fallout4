#pragma once
#include "bscore/bsspinlock.h"
#include "bscore/memorydefs.h"

class IMemoryManagerFile;
struct LogItem;

struct LogItem {
    void Endian();
    static const int MAX_STACK_WALK;
    int iLine;  // 0x0
    const char * pFullPath;  // 0x8
    MEM_CONTEXT eMemContext;  // 0x10
    int iNumStackTraces;  // 0x14
    void * piStackTrace[8];  // 0x18
    unsigned int AllocCounter;  // 0x58
    unsigned int FreeCounter;  // 0x5c
    unsigned int AllocTotal;  // 0x60
    unsigned int FreeTotal;  // 0x64
    unsigned int LargestAllocation;  // 0x68
    unsigned __int64 iLastTimeMS;  // 0x70
    LogItem * pNext;  // 0x78
    LogItem * pPrev;  // 0x80
    BSSpinLock Lock;  // 0x88
};

class MemoryAllocationLog {
public:
    MemoryAllocationLog();
    ~MemoryAllocationLog();
    static bool CallStackIsEqual(LogItem *, LogItem *);
    LogItem * LogAllocaiton(unsigned __int64, const char *, const int, MEM_CONTEXT);
    void LogDeallocation(LogItem *, unsigned __int64);
    bool GetCallerFromStack(LogItem *);
    int OutputInfoToFile(IMemoryManagerFile *);
private:
    void Initialize();
    LogItem * AllocateLogItemBlock();
    void AllocLogItem(LogItem *, unsigned __int64);
    bool LogItemsAreEqual(LogItem *, LogItem *);
    static const int LOG_ITEMS_BLOCK_SIZE;
    bool bCaptureStack;  // 0x0
    int iNumLogItems;  // 0x4
    LogItem * pLogHead;  // 0x8
    LogItem * pLogTail;  // 0x10
    BSSpinLock Lock;  // 0x18
};
