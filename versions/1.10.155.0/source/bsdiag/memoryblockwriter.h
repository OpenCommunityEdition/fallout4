#pragma once
#include "bscore/bscriticalsection.h"
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "bscore/imemorystore.h"
#include "bscore/memorydefs.h"

#ifdef BETAVERSION
class MemoryBlockWriterEventSink;
namespace MemoryTrashing { struct TrashEvent; }

class MemoryBlockWriter : public IMemoryStoreBase::IBlockWalker {
public:
    struct BlockRecord {
        const void *pBlock;
        unsigned __int64 uiSize;
        unsigned int uiContext : 8;
        unsigned int uiStackTrace : 18;
        unsigned int uiCheckPoint : 6;
    };
    MemoryBlockWriter(const char *apFilename, MEM_CONTEXT aeContext, unsigned int auiFirstCheckPoint, unsigned int auiLastCheckPoint, bool abOnlyDamaged, bool abWriteFree, bool abWriteFreeAllocations);
    virtual ~MemoryBlockWriter();
    virtual void OnWalkBegin();
    virtual void WalkingRange(unsigned __int64, unsigned __int64);
    virtual void WalkAllocated(IMemoryStoreBase *apStore, const void *apBlock, unsigned __int64 auiHeaderSize, unsigned __int64 auiSize, bool abUndamaged, MEM_CONTEXT aeContext, unsigned int auiStackTrace, unsigned int auiCheckPoint);
    virtual void WalkFree(IMemoryStoreBase *apStore, const void *apBlock, unsigned __int64 auiHeaderSize, unsigned __int64 auiSize, bool abUndamaged, MEM_CONTEXT aeLastAllocContext, unsigned int auiLastAllocStackTrace, unsigned int auiLastAlocCheckPoint, MEM_CONTEXT aeFreeContext, unsigned int auiFreeStackTrace, unsigned int auiFreeCheckPoint);
    virtual void OnWalkEnd();
    void WriteToFile(const char *);
    unsigned int QBlockCount() const;
private:
    MemoryBlockWriter::BlockRecord &ReserveRecord();
    void FlushRecords();
    MEM_CONTEXT eContext;
    unsigned int uiFirstCheckPoint;
    unsigned int uiLastCheckPoint;
    bool bOnlyDamaged;
    bool bWriteFree;
    bool bWriteFreeAllocations;
    MemoryBlockWriter::BlockRecord RecordsA[256];
    unsigned int uiRecordsInUse;
    unsigned int uiRecordCount;
};

class MemoryBlockWriterEventSink : public BSTSingletonImplicit<MemoryBlockWriterEventSink>, public BSTEventSink<MemoryTrashing::TrashEvent> {
public:
    MemoryBlockWriterEventSink();
    unsigned int WalkAndWrite(const char *, bool, MEM_CONTEXT, unsigned int, unsigned int);
    virtual BSEventNotifyControl ProcessEvent(const MemoryTrashing::TrashEvent &, BSTEventSource<MemoryTrashing::TrashEvent> *);
private:
    BSCriticalSection Lock;
};
#endif
