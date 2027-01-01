#pragma once
#include "bssystem/bstmessagequeue.h"

class BSPackedTaskQueue;
class ScrapHeap;
struct BSPackedTask;

struct BSPackedTask {
    union PackedTaskVariantData {
        union {
            bool bData;  // 0x0
            char pcDataA[4];  // 0x0
            short psDataA[2];  // 0x0
            int iData;  // 0x0
            float fData;  // 0x0
            void * pData;  // 0x0
            unsigned int uiData;  // 0x0
        };
    };
    BSPackedTask();
    void NullDataArray();
    BSPackedTask::PackedTaskVariantData pTaskDataA[16];  // 0x0
};

class BSPackedTaskQueue {
public:
    typedef void (*UNPACKFUNC)(const BSPackedTask &);
private:
    BSPackedTaskQueue(const BSPackedTaskQueue &);
public:
    BSPackedTaskQueue(ScrapHeap * apScrapHeap, void (*apUnpackFunc)(const BSPackedTask &));
    ~BSPackedTaskQueue();
    bool Enqueue(const BSPackedTask & arTask);
    bool Process();
    void Kill();
    bool QEmpty() const;
private:
    const BSPackedTaskQueue & operator=(const BSPackedTaskQueue &);
    BSTCommonScrapHeapMessageQueue<BSPackedTask> Queue;  // 0x0
    void (*pUnpackFunc)(const BSPackedTask &);  // 0x28
};
