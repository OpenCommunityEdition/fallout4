#pragma once
#include "bscore/bscoremessage.h"
#include "bssystem/bstmessagequeue.h"
#include <string.h>

#undef BS_FILE
#define BS_FILE "g:\\_F4\\Code\\GameSln\\BSSystem/BSPackedTaskQueue.h"

class BSPackedTaskQueue;
class ScrapHeap;
struct BSPackedTask;

struct BSPackedTask {
    union PackedTaskVariantData {
        union {
            bool bData;
            char pcDataA[4];
            short psDataA[2];
            int iData;
            float fData;
            void *pData;
            unsigned int uiData;
        };
    };
    BSPackedTask() { NullDataArray(); }
    void NullDataArray() { memset(pTaskDataA, 0, sizeof(pTaskDataA)); }

    PackedTaskVariantData pTaskDataA[16];
};

class BSPackedTaskQueue {
public:
    typedef void (*UNPACKFUNC)(const BSPackedTask &);
private:
    BSPackedTaskQueue(const BSPackedTaskQueue &);
public:
    BSPackedTaskQueue(ScrapHeap *apScrapHeap, UNPACKFUNC apUnpackFunc)
        : Queue(apScrapHeap), pUnpackFunc(apUnpackFunc)
#ifdef BETAVERSION
          , bProcessing(false)
#endif
    {}
    ~BSPackedTaskQueue() { Kill(); }

    bool Enqueue(const BSPackedTask &arTask) {
#ifdef BETAVERSION
        if (bProcessing) {
            BSWARNING(WARN_DEFAULT, "Adding task to processing queue: %p", this);
            BSASSERT(151, false, "TaskQueue: Trying to add a task while processing");
        }
#endif
        return Queue.Push(arTask);
    }

    // Runs all tasks. The unpack function knows what their data means.
    bool Process() {
#ifdef BETAVERSION
        bProcessing = true;
#endif
        BSPackedTask task;
        bool bMore = true;
        while (bMore) {
            bMore = Queue.TryPop(task);
            if (bMore)
                pUnpackFunc(task);
        }
#ifdef BETAVERSION
        bProcessing = false;
#endif
        return false;
    }

    // Throws all tasks away.
    void Kill() {
        BSPackedTask task;
        while (Queue.TryPop(task))
            ;
    }

    bool QEmpty() const { return Queue.QEmpty(); }

private:
    const BSPackedTaskQueue &operator=(const BSPackedTaskQueue &);
    BSTCommonScrapHeapMessageQueue<BSPackedTask> Queue;
    UNPACKFUNC pUnpackFunc;
#ifdef BETAVERSION
    bool bProcessing;
#endif
};
