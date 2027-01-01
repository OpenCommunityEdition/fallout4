#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "NiRefObject.h"

// @f4 0x1401636c0
// BSTGlobalEvent::EventSource<PickRefStateChangedEvent>::EventSource<PickRefStateChangedEvent>   bstglobalevent.h:112
namespace f4m_1401636d0 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
struct PickRefStateChangedEvent;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual int ProcessEvent(const Event& event, void* source);
};

struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<PickRefStateChangedEvent>* DAT_1458d42c0;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<PickRefStateChangedEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<PickRefStateChangedEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    DAT_1458d42c0 = static_cast<BSTGlobalEvent::EventSource<PickRefStateChangedEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<PickRefStateChangedEvent>::EventSource(void* manager) {
    BSTEventSource_RegisterSink(manager, this);
}
}   // namespace f4m_1401636d0

// @f4 0x140163e70
// NiSwitchNode::GetActiveChild   niswitchnode.inl:18
namespace f4m_140163e80 {
// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPointer)
    {
        T* pObject = arPointer.m_pObject;
        if (pObject)
            pObject->IncRefCount();
        m_pObject = pObject;
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: Gamebryo (NiTArray: base pointer at 0x8, its size at 0x12)
template <class T>
class NiTArray
{
public:
    virtual ~NiTArray();

    unsigned short GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

// src: PC_PDB_2019 (NiAVObject, 288 bytes)
class NiAVObject : public NiRefObject
{
public:
    char cData[0x120 - 0x10];
};

// src: Gamebryo (NiNode: its children at 0x120)
class NiNode : public NiAVObject
{
public:
    NiTArray<NiPointer<NiAVObject> > m_kChildren;
    char cNodeData[0x8];
};

// src: PC_PDB_2019 (NiSwitchNode, 368 bytes: m_iIndex at 0x144)
class NiSwitchNode : public NiNode
{
public:
    NiAVObject* GetActiveChild() const;

    unsigned short m_uFlags;
    int m_iIndex;
};

// The child the switch shows, or null when the index is out of range.
// src: PC_PDB_2019 0x140163e80
NiAVObject* NiSwitchNode::GetActiveChild() const
{
    return m_iIndex >= 0 && m_iIndex < m_kChildren.GetSize() ? m_kChildren.GetAt(m_iIndex) : NiPointer<NiAVObject>();
}
}   // namespace f4m_140163e80
