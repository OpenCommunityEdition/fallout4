#include "f4_common.h"
#include <string.h>
#include "MemoryManager.h"
#include <d3d11.h>

// @f4 0x141d4c9f0
// BSTLocklessQueue::ObjMultiProdCons<BSD3DResourceCreator::Request,4096,1>::ObjMultiProdCons<BSD3DResourceCreator::Request,4096,1>
namespace f4m_141d4ca00 {
void BSTLocklessQueue_ObjQueueBase_ctor(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor(apThis);
	return apThis;
}
}   // namespace f4m_141d4ca00

// @f4 0x141d4ca10
// BSTLocklessQueue::ObjMultiProdCons<BSD3DResourceCreator::ResourceToEscalatePriority,32,1>::ObjMultiProdCons<BSD3DResourceCreator::ResourceToEscalatePriority,32,1>
namespace f4m_141d4ca20 {
void BSTLocklessQueue_ObjQueueBase_ctor_2(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor_2(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_2(apThis);
	return apThis;
}
}   // namespace f4m_141d4ca20

// @f4 0x141d4ca30
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSD3DResourceCreator::Request,8192,1>,BSD3DResourceCreator::Request,4096,1>::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSD3DReso   bstlocklessqueue.h:386
namespace f4m_141d4ca40 {
class BSEventFlag;
namespace BSD3DResourceCreator {
struct CreationRequestPayload {
    uint64_t uiPayload[4];
};
struct Request {
    int32_t RequestId;
    BSEventFlag* pEventToSignal;
    Request* pNext;
    CreationRequestPayload Payload;
};
}  // namespace BSD3DResourceCreator
namespace BSTLocklessQueue {

template <class T, uint32_t CAPACITY, uint32_t UNKNOWN>
class PtrMultiProdCons {
public:
    PtrMultiProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
        uiQueueFetched = 0;
        uiQueueAlloced = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueFetched;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
    __declspec(align(128)) volatile uint32_t uiQueueAlloced;
};

template <class T, uint32_t CAPACITY>
class PtrSingleProdCons {
public:
    PtrSingleProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
};

template <class QueueContainer, class T, uint32_t COUNT, uint32_t UNKNOWN>
class ObjQueueBase {
private:
    ObjQueueBase();

public:
    T ObjectA[COUNT];
    QueueContainer Queued;
    QueueContainer Free;
};

// src: PC_PDB_2019 0x141d4ca40
template <>
ObjQueueBase<
    PtrMultiProdCons<BSD3DResourceCreator::Request, 8192, 1>,
    BSD3DResourceCreator::Request,
    4096,
    1>::ObjQueueBase() {
    for (uint32_t i = 0; i < 4096; ++i) {
        Free.Add(&ObjectA[i]);
    }
}

}  // namespace BSTLocklessQueue
}   // namespace f4m_141d4ca40

// @f4 0x141d4cbd0
// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSD3DResourceCreator::ResourceToEscalatePriority,64,1>,BSD3DResourceCreator::ResourceToEscalatePriority,32,1>::ObjQueueBase<BSTLockles   bstlocklessqueue.h:386
namespace f4m_141d4cbe0 {
namespace BSD3DResourceCreator {
struct ResourceToEscalatePriority {
    int32_t ResourceId;
    const void* pBuffer;
};
}  // namespace BSD3DResourceCreator
namespace BSTLocklessQueue {

template <class T, uint32_t CAPACITY, uint32_t UNKNOWN>
class PtrMultiProdCons {
public:
    PtrMultiProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
        uiQueueFetched = 0;
        uiQueueAlloced = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueFetched;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
    __declspec(align(128)) volatile uint32_t uiQueueAlloced;
};

template <class T, uint32_t CAPACITY>
class PtrSingleProdCons {
public:
    PtrSingleProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
};

template <class QueueContainer, class T, uint32_t COUNT, uint32_t UNKNOWN>
class ObjQueueBase {
private:
    ObjQueueBase();

public:
    T ObjectA[COUNT];
    QueueContainer Queued;
    QueueContainer Free;
};

// src: PC_PDB_2019 0x141d4cbe0
template <>
ObjQueueBase<
    PtrMultiProdCons<BSD3DResourceCreator::ResourceToEscalatePriority, 64, 1>,
    BSD3DResourceCreator::ResourceToEscalatePriority,
    32,
    1>::ObjQueueBase() {
    for (uint32_t i = 0; i < 32; ++i) {
        Free.Add(&ObjectA[i]);
    }
}

}  // namespace BSTLocklessQueue
}   // namespace f4m_141d4cbe0

// @f4 0x141d4cdb0
// BSTLocklessQueue::PtrMultiProdCons<BSD3DResourceCreator::Request,8192,1>::PtrMultiProdCons<BSD3DResourceCreator::Request,8192,1>   bstlocklessqueue.h:193
namespace f4m_141d4cdc0 {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x10000];
    uint32_t count10000;
    char unknown10004[0x7c];
    uint32_t count10080;
    char unknown10084[0x7c];
    uint32_t count10100;
    char unknown10104[0x7c];
    uint32_t count10180;

    Buffers* BSTLocklessQueue_PtrMultiProdCons_ctor();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::BSTLocklessQueue_PtrMultiProdCons_ctor()
{
    memset(data, 0, sizeof(data));
    count10000 = 0;
    count10100 = 0;
    count10080 = 0;
    count10180 = 0;
    return this;
}
}   // namespace f4m_141d4cdc0
