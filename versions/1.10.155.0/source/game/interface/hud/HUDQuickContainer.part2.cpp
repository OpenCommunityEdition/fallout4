#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <type_traits>
#include <memory>
#include <intrin.h>
#include "Setting.h"

// @f4 0x140a8a660
// HUDQuickContainer::UpdateDisplayObject   hudquickcontainer.cpp:65
namespace f4m_140a8a670 {
class BSFixedString {
public:
    ~BSFixedString();
private:
    const char* data;
};

class BSFixedStringCS {
public:
    ~BSFixedStringCS();
private:
    const char* data;
};

class InventoryItemDisplayData;
class _SmallArr_140a8c770 {
public:
    ~_SmallArr_140a8c770() { Clear_140a8c770(); }
    void Clear_140a8c770();
private:
    unsigned int capacity;
    void* inlineStorage[15];
    unsigned int size;
};

// src: reasoned layout of the quick-container snapshot
struct QuickContainerStateData {
    _SmallArr_140a8c770 items;
    unsigned int itemListState[2];
    BSFixedStringCS activateButtonText;
    BSFixedString containerName;
    BSFixedStringCS transferButtonText;
    unsigned int selectedIndex;
    unsigned int interactionMode;
    bool interactionFlags[8];
};

struct CopyObject : QuickContainerStateData {
    CopyObject(const CopyObject&);
};

template <class T>
class BSTOptional {
public:
    BSTOptional(const BSTOptional& other) : hasValue(false) {
        if (other.hasValue) {
            new (&storage) T(other.Get());
            hasValue = true;
        }
    }

    ~BSTOptional() {
        if (hasValue) {
            reinterpret_cast<T*>(&storage)->~T();
        }
    }

    bool HasValue() const { return hasValue; }
    const T& Get() const { return *reinterpret_cast<const T*>(&storage); }

private:
    typename std::aligned_storage<sizeof(T), __alignof(T)>::type storage;
    bool hasValue;
};

class QuickContainerEventState {
public:
    struct Snapshot {
        BSTOptional<CopyObject> value;
        bool eventReceived;
    };

    Snapshot Consume() {
        BSAutoLock<BSSpinLock> guard(lock);
        Snapshot result = data;
        data.eventReceived = false;
        return result;
    }

private:
    virtual void ReceiveEvent();
    Snapshot data;
    BSSpinLock lock;
};

class RolloverMappingsEventState {
public:
    struct Snapshot {
        BSTOptional<bool> value;
        bool eventReceived;
    };

    Snapshot Consume() {
        BSAutoLock<BSSpinLock> guard(lock);
        Snapshot result = data;
        data.eventReceived = false;
        return result;
    }

private:
    virtual void ReceiveEvent();
    Snapshot data;
    BSSpinLock lock;
};

class HUDComponentBase {
public:
    virtual void UpdateDisplayObject();
private:
    unsigned char componentState[0x2B8];
};

class HUDQuickContainer : public HUDComponentBase {
private:
    virtual void UpdateDisplayObject();
    void PopulateItemList(const QuickContainerStateData&);
    void RefreshRolloverIconsFromMappings();
    unsigned char quickContainerState[0x448];
    QuickContainerEventState containerEvents;
    RolloverMappingsEventState rolloverEvents;
};

void HUDComponentBase_EnableWidgetDisplay(HUDComponentBase*); // Request the component be shown.
void HUDComponentBase_DisableWidgetDisplay(HUDComponentBase*); // Request the component be hidden.

// src: PC_PDB_2019 0x140a8a670
void HUDQuickContainer::UpdateDisplayObject() {
    const auto snapshot = containerEvents.Consume();
    if (snapshot.eventReceived) {
        if (snapshot.value.HasValue()) {
            const CopyObject state(snapshot.value.Get());
            HUDComponentBase_EnableWidgetDisplay(this);
            PopulateItemList(state);
        } else {
            HUDComponentBase_DisableWidgetDisplay(this);
        }
    }
    const auto mappings = rolloverEvents.Consume();
    if (mappings.eventReceived) {
        RefreshRolloverIconsFromMappings();
    }
    HUDComponentBase::UpdateDisplayObject();
}
}   // namespace f4m_140a8a670

// @f4 0x140a8a820
// HUDQuickContainer::SetColor   hudquickcontainer.cpp:137
namespace f4m_140a8a830 {
class BSFixedString {
public:
    ~BSFixedString();

private:
    const char* data;
};

class BSFixedStringCS {
public:
    ~BSFixedStringCS();

private:
    const char* data;
};

class InventoryItemDisplayData;

template <unsigned int Bytes>
class BSTSmallArrayHeapAllocator {
    unsigned int capacity;
    void* inlineStorage[Bytes / sizeof(void*)];
};

template <class T, class Allocator>
class BSTArray : public Allocator {
public:
    ~BSTArray();

private:
    unsigned int size;
};

struct QuickContainerStateData {
    QuickContainerStateData(const QuickContainerStateData&);
    bool IsStealingMode() const;

    BSTArray<InventoryItemDisplayData, BSTSmallArrayHeapAllocator<120> > items;
    unsigned int itemListState[2];
    BSFixedStringCS activateButtonText;
    BSFixedString containerName;
    BSFixedStringCS transferButtonText;
    unsigned int selectedIndex;
    unsigned int interactionMode;
    bool interactionFlags[8];
};

template <class T>
class BSTOptional {
public:
    BSTOptional() : hasValue(false) {}

    BSTOptional(const BSTOptional& other) : hasValue(false) {
        if (other.hasValue) {
            new (&storage) T(other.Get());
            hasValue = true;
        }
    }

    ~BSTOptional() {
        if (hasValue) {
            reinterpret_cast<T*>(&storage)->~T();
        }
    }

    bool HasValue() const { return hasValue; }
    const T& Get() const { return *reinterpret_cast<const T*>(&storage); }

private:
    typename std::aligned_storage<sizeof(T), __alignof(T)>::type storage;
    bool hasValue;
};

class QuickContainerStateEvent {
public:
    typedef QuickContainerStateData ValueType;
};

template <class Event>
class BSTValueEventSink {
public:
    class BSTEventValueData {
    public:
        BSTOptional<typename Event::ValueType> value;
        bool eventReceived;
    };

    BSTEventValueData CopyEventData() const {
        BSAutoLock<BSSpinLock> guard(lock);
        return eventData;
    }

private:
    void* vtable;
    BSTEventValueData eventData;
    mutable BSSpinLock lock;
};

class BSGFxShaderFXTarget {
public:
    void SetToHUDColor(bool warning);

private:
    void* state[0xB0 / sizeof(void*)];
};

class ButtonHintBar : public BSGFxShaderFXTarget {
    void* buttonBarState[5];
};

class HUDQuickContainer {
    virtual void SetColor();

    unsigned char hudBase[0xF8 - sizeof(void*)];
    BSGFxShaderFXTarget ListHeaderAndBracket_mc;
    BSGFxShaderFXTarget BracketPairHolder_mc;
    BSGFxShaderFXTarget ListItems_mc;
    ButtonHintBar ButtonHintbar_mc;
    unsigned char ItemDataA[0x38];
    unsigned char AButton[0x98];
    unsigned char XButton[0x98];
    unsigned char YButton[0x98];
    unsigned char ItemDataPoolA[0x128];
    BSTValueEventSink<QuickContainerStateEvent> QuickContainerState;
};

// src: PC_PDB_2019 0x140a8a830
void HUDQuickContainer::SetColor() {
    bool stealing = false;
    const auto copyEvent = QuickContainerState.CopyEventData();
    if (copyEvent.value.HasValue()) {
        stealing = copyEvent.value.Get().IsStealingMode();
    }

    ListHeaderAndBracket_mc.SetToHUDColor(false);
    ListItems_mc.SetToHUDColor(stealing);
    ButtonHintbar_mc.SetToHUDColor(false);
}
}   // namespace f4m_140a8a830
