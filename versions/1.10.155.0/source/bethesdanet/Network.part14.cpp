#include "f4_common.h"
#include <intrin.h>
#include <winsock2.h>
#include <new>
#include <memory>
#include <vector>
#include <string.h>

// @f4 0x1425f22a0
// ??1Network@bnet@@UEAA@XZ
namespace f4m_1425f22b0 {
// bnet_Network_dtor: destructor of bnet::Network.
// src: RTTI ??_R0?AVNetwork@bnet@@@8 0x1438b66b0 (vtables bound in the symbol map)

extern void (*DAT_1465a34c0)(void*);

void Network_ThreadContainer_Join(void* pObj);
void impl_Mutex_dtor(void* pCriticalSection);
void ConnectionInfo_Server_dtor(void* pItem);
void ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor(void* pItem);
void ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor_2(void* pItem);
void impl_Array_dtor(void* pObj);
void eh_vector_destructor_iterator(void* pArray, size_t uiSize, int iCount, void (*pDtor)(void*));

struct Holder_1425f1c60
{
    uint8_t data[0xa0];
    ~Holder_1425f1c60();
};

struct HolderOwner : Holder_1425f1c60
{
    ~HolderOwner() { Network_ThreadContainer_Join(this); }
};

struct CriticalSectionBox
{
    CRITICAL_SECTION cs;
    ~CriticalSectionBox() { impl_Mutex_dtor(this); }
};

struct RefCountedObject
{
    virtual void Unk0();
    virtual void DeleteThis();
    uint32_t uiUnk08;
    long lRefCount;

    long DecRefCount()
    {
        long lNew = _InterlockedDecrement(&lRefCount);
        if (lNew == 0)
            DeleteThis();
        return lNew;
    }
};

struct RefPtr
{
    void* pObject;
    RefCountedObject* p;
    ~RefPtr()
    {
        if (p)
            p->DecRefCount();
    }
};

struct CallbackSlot
{
    void* pArg;
    void (*pFunc)(void*);
    ~CallbackSlot()
    {
        if (pFunc)
            pFunc(pArg);
        pArg = 0;
    }
};

struct PtrVector
{
    void* pBegin;
    void* pEnd;
    void* pCap;
    uint64_t uiUnk30;
    ~PtrVector()
    {
        if (pBegin != pEnd)
            pEnd = pBegin;
        uiUnk30 = 0;
        if (pBegin) {
            DAT_1465a34c0(pBegin);
            pBegin = 0;
            pEnd = 0;
            pCap = 0;
        }
    }
};

struct WsaGuard
{
    uint8_t bInitialized;
    ~WsaGuard()
    {
        if (bInitialized) {
            WSACleanup();
            bInitialized = 0;
        }
    }
};

struct Flag448
{
    uint64_t uiValue;
    uint8_t bFlag;
    ~Flag448()
    {
        if (bFlag)
            bFlag = 0;
    }
};

namespace bnet
{
    namespace _impl
    {
        template <class T> struct OneToManyObserver
        {
            virtual ~OneToManyObserver();
            uint8_t data[0x178];
        };
    }
    class ConfigurationEntry;
    class Job;
    class BaseCallback;
    template <class T> class UniquePtr { };

    struct IHeap { virtual void unk0(); ~IHeap() {} };
    struct FreeLessHeap : IHeap { virtual ~FreeLessHeap(); uint8_t data[0x20]; };

    struct HeapOwner : IHeap
    {
        FreeLessHeap m_heap;
    };

    template <class T> struct IDispenser { virtual void unk0(); ~IDispenser() {} };
    struct IHttpConnectionProvider { virtual void unk0(); ~IHttpConnectionProvider() {} };
    struct IJobCollection { virtual void unk0(); ~IJobCollection() {} };

    template <class T> struct IProducerConsumerQueue
    {
        virtual void unk0();
        uint64_t uiUnk08;
        ~IProducerConsumerQueue() {}
    };

    struct JobSlots
    {
        uint8_t data[0x80];
        ~JobSlots() { eh_vector_destructor_iterator(data, 0x40, 2, ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor); }
    };

    struct CallbackSlots
    {
        uint8_t data[0x80];
        ~CallbackSlots() { eh_vector_destructor_iterator(data, 0x40, 2, ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor_2); }
    };

    struct JobQueue : IProducerConsumerQueue<UniquePtr<Job> >
    {
        JobSlots m_slots;
        uint64_t uiUnk90;
    };

    struct CallbackQueue : IProducerConsumerQueue<UniquePtr<BaseCallback> >
    {
        CallbackSlots m_slots;
    };

    struct ItemArray
    {
        uint8_t data[0xd020];
        ~ItemArray() { eh_vector_destructor_iterator(data, 0xa68, 20, ConnectionInfo_Server_dtor); }
    };

    struct UnkD558
    {
        uint8_t data[0xd058];
        ~UnkD558() { impl_Array_dtor(this); }
    };

    // The observer of the configuration.
    struct ConfigurationObserver
    {
        _impl::OneToManyObserver<ConfigurationEntry> m_base;
        ~ConfigurationObserver() {}
    };

    struct Network : IDispenser<Job>, IHttpConnectionProvider, IJobCollection
    {
        ~Network();
        PtrVector m_vec;                          // 0x18
        uint8_t unk38[0x348];                     // 0x38
        CriticalSectionBox m_cs380;               // 0x380
        WsaGuard m_wsa;                           // 0x3a8
        uint8_t pad3a9[7];
        CallbackQueue m_callbackQueue;            // 0x3b0
        Flag448 m_flag448;                        // 0x448
        JobQueue m_jobQueue;                      // 0x450
        CriticalSectionBox m_cs4e8;               // 0x4e8
        ItemArray m_items;                        // 0x510
        uint8_t unkD530[0x28];
        UnkD558 m_unkD558;                        // 0xd558
        CallbackSlot m_callback;                  // 0x1a5b0
        uint8_t unk1a5c0[0x10];
        HolderOwner m_holder;                     // 0x1a5d0
        HeapOwner m_heap;                         // 0x1a670
        ConfigurationObserver m_observer; // 0x1a6a0
        RefPtr m_ref;                             // 0x1a828
        uint8_t unk1a830[0xf0];
        CriticalSectionBox m_cs1a920;             // 0x1a920
    };
    Network::~Network() { Network_ThreadContainer_Join(&m_holder); }
}
}   // namespace f4m_1425f22b0
