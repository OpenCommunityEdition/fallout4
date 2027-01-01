#pragma once
#include "bssystem/bstmessagequeue.h"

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
    BSPackedTask();
    void NullDataArray();
    PackedTaskVariantData pTaskDataA[16];
};

class BSPackedTaskQueue {
public:
    typedef void (*UNPACKFUNC)(const BSPackedTask &);
private:
    BSPackedTaskQueue(const BSPackedTaskQueue &);
public:
    BSPackedTaskQueue(ScrapHeap *apScrapHeap, void (*apUnpackFunc)(const BSPackedTask &));
    ~BSPackedTaskQueue() {}
    bool Enqueue(const BSPackedTask &arTask);
    bool Process();
    void Kill();
    bool QEmpty() const;
private:
    const BSPackedTaskQueue &operator=(const BSPackedTaskQueue &);
    BSTCommonScrapHeapMessageQueue<BSPackedTask> Queue;
    void (*pUnpackFunc)(const BSPackedTask &);
};
