#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include "NiPoint3.h"

// @f4 0x140a2fc30
// BSTValueEventSink<ExperienceMeterDisplayEvent>::CopyEventData   bstvalueevent.h:238
namespace f4m_140a2fc40 {
inline void* operator new(size_t, void* a_where) { return a_where; }
inline void operator delete(void*, void*) {}

enum CopyEventDataAction { kCopyOnly = 0, kClearEventReceived = 1, kClearValue = 2 };

// True when the masked action still carries the flag's bit.
inline bool IsActionSet(CopyEventDataAction eActionFlag, CopyEventDataAction eFlag)
{
    const CopyEventDataAction eMasked = static_cast<CopyEventDataAction>(eActionFlag & eFlag);
    return (static_cast<uint8_t>(eMasked) & static_cast<uint8_t>(eMasked)) != 0;
}

struct ExperienceMeterDisplayData {
    uint32_t XPAmount;
    float ProgressPercent;
    bool ShowLevelUp;
    bool SyncedXP;
};

template <class T>
class BSTOptional {
public:
    BSTOptional() : hasValue(false) {}
    BSTOptional(const BSTOptional& a_other) : hasValue(false)
    {
        if (a_other.hasValue) {
            new (&AlignedBuffer) T(a_other.AlignedBuffer);
            hasValue = true;
        }
    }
    void Reset()
    {
        if (hasValue) {
            hasValue = false;
        }
    }

    T AlignedBuffer;     // +0x00
    bool hasValue;       // +0x0c
};

template <class T>
class BSTValueEvent {
public:
    BSTOptional<T> OptionalValue;
};

class ExperienceMeterDisplayEvent : public BSTValueEvent<ExperienceMeterDisplayData> {};

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    class BSTEventValueData {
    public:
        BSTOptional<ExperienceMeterDisplayData> OptionalValue;     // +0x00
        bool EventReceived;     // +0x10
    };

    BSTEventValueData CopyEventData(CopyEventDataAction eActionFlag);

    BSTEventValueData EventDataStruct;     // +0x08
    BSSpinLock DataLock;                   // +0x1c
};

// src: PC_PDB_2019 0x140a2fc40
// Returns a copy of the sink's value and received flag, taken under the lock; the action can clear either afterwards.
template <>
BSTValueEventSink<ExperienceMeterDisplayEvent>::BSTEventValueData
BSTValueEventSink<ExperienceMeterDisplayEvent>::CopyEventData(CopyEventDataAction eActionFlag)
{
    BSAutoLock<BSSpinLock> lock(DataLock);
    BSTEventValueData result(EventDataStruct);
    if (IsActionSet(eActionFlag, kClearEventReceived)) {
        EventDataStruct.EventReceived = false;
    }
    if (IsActionSet(eActionFlag, kClearValue)) {
        EventDataStruct.OptionalValue.Reset();
    }
    return result;
}
}   // namespace f4m_140a2fc40

// @f4 0x142bc89e0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc89f0 {
struct HandleReference
{
    virtual ~HandleReference();
    virtual void DeleteThis();
    volatile long references;
};

struct HandleSlot
{
    HandleReference* object;
    uint32_t generation;
    uint32_t state;
};

extern HandleSlot DAT_1438cd038[0x200000];

void destroy_HandleEntries()
{
    int32_t index = 0x1fffff;
    HandleSlot* slot = DAT_1438cd038 + 0x200000;
    do {
        HandleReference* object = (--slot)->object;
        if (object && !(_InterlockedDecrement(&object->references) & 0x3ff))
            object->DeleteThis();
    } while (--index >= 0);
}
}   // namespace f4m_142bc89f0
