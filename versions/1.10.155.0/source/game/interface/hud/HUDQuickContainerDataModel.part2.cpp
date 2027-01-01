#include "f4_common.h"
#include "BSSpinLock.h"
#include <memory>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSIntrusiveRefCounted.h"
#include "MemoryManager.h"
#include <type_traits>
#include <cstdint>
#include "Setting.h"

// @f4 0x140aa17b0
// BSTValueEventSink<ViewCasterUpdateEvent>::CopyEventData   bstvalueevent.h:238
namespace f4m_140aa17c0 {
template <class T>
class BSTOptional {
public:
    BSTOptional() : bHasValue(false) {}
    BSTOptional(const BSTOptional& arOther) : bHasValue(false)
    {
        if (arOther.bHasValue) {
            new (static_cast<void*>(acStorage)) T(arOther.Get());
            bHasValue = true;
        }
    }
    ~BSTOptional() { Reset(); }

    const T& Get() const { return *reinterpret_cast<const T*>(acStorage); }
    T& Get() { return *reinterpret_cast<T*>(acStorage); }
    void Reset()
    {
        if (bHasValue) {
            Get().~T();
            bHasValue = false;
        }
    }

    typename std::aligned_storage<sizeof(T), std::alignment_of<T>::value>::type acStorage[1];
    bool bHasValue;
};

class __declspec(align(8)) ViewCasterUpdateState {
public:
    bool bData28;
    BSTOptional<uint32_t> optData2C;
};

class ViewCasterUpdateEvent {
public:
    uint32_t uiData00;
    uint32_t uiData04;
    uint32_t uiData08;
    uint32_t uiData0C;
    uint64_t uiData10;
    uint64_t uiData18;
    uint32_t uiData20;
    ViewCasterUpdateState kState;
};

enum CopyEventDataAction {
    kCopyEventData_ClearChanged = 1,
    kCopyEventData_ClearEvent = 2
};

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    class BSTEventValueData {
    public:
        BSTEventValueData(const BSTOptional<Event>& arEvent, bool abChanged) : optEvent(arEvent), bChanged(abChanged) {}

        BSTOptional<Event> optEvent;
        bool bChanged;
    };

    BSTEventValueData CopyEventData(CopyEventDataAction aeAction);

    BSTEventValueData kEventData;  // +0x08
    BSSpinLock kLock;              // +0x50
};

// src: shared symbols (mangled name)
template <>
BSTValueEventSink<ViewCasterUpdateEvent>::BSTEventValueData BSTValueEventSink<ViewCasterUpdateEvent>::CopyEventData(CopyEventDataAction aeAction)
{
    BSAutoLock<BSSpinLock> kAutoLock(kLock);
    BSTEventValueData kData(kEventData);
    if (0 != (aeAction & kCopyEventData_ClearChanged))
        kEventData.bChanged = false;
    if (0 != (aeAction & kCopyEventData_ClearEvent) && kEventData.optEvent.bHasValue)
        kEventData.optEvent.Reset();
    return kData;
}
}   // namespace f4m_140aa17c0
