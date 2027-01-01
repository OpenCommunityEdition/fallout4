#pragma once
#include "bssystem/bstmessagequeue.h"
#include <string.h>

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
    BSPackedTaskQueue(ScrapHeap *apScrapHeap, UNPACKFUNC apUnpackFunc) : Queue(apScrapHeap), pUnpackFunc(apUnpackFunc) {}
    ~BSPackedTaskQueue() { Kill(); }

    bool Enqueue(const BSPackedTask &arTask) { return Queue.Push(arTask); }

    // Runs all tasks. The unpack function knows what their data means.
    bool Process() {
        BSPackedTask task;
        while (Queue.TryPop(task))
            pUnpackFunc(task);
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
