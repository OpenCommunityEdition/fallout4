#include "f4_common.h"
#include "BSTArray.h"
#include <memory>
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include <emmintrin.h>

// @f4 0x140a074e0
// BSGFxDisplayObject::AddChild<BSTArray<std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >,BSTArrayHeapAllocator>,BSGFxDisplayObject::DisplayObjectInit>   bsgfxdisplayobject.h:72
namespace f4m_140a074f0 {
// Creates a shader-effect child for a display object and appends it to the given array of children.

// The engine heap.  src: PC_PDB_2019 (MemoryManager)
class MemoryManager {
public:
    // src: PC_PDB_2019 0x1400048a0
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::Instance()
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// An array of T whose block comes from Allocator.
template <class T, class Allocator>
class BSTArray
{
public:
    template <class Arg>
    uint32_t Emplace(Arg&& arg)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(allocator.data) + index) T(std::forward<Arg>(arg));
        }
        return index;
    }

    T& back() { return static_cast<T*>(allocator.data)[base.size - 1]; }

    Allocator allocator;
    BSTArrayBase base;
};

class BSGFxShaderFXTarget;

class BSGFxDisplayObject
{
public:
    struct DisplayObjectInit;

    template <class Container, class Init>
    BSGFxShaderFXTarget& AddChild(Container& children, const Init& init);
};

// A display object that drives a shader effect.  src: PC_PDB_2019 (class name)
class BSGFxShaderFXTarget
{
public:
    // src: PC_PDB_2019 0x1420f1ad0
    BSGFxShaderFXTarget(BSGFxDisplayObject& parent, const BSGFxDisplayObject::DisplayObjectInit& init);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
};

// src: PC_PDB_2019 0x140a074f0
template <class Container, class Init>
BSGFxShaderFXTarget& BSGFxDisplayObject::AddChild(Container& children, const Init& init)
{
    children.Emplace(new (MemoryManager::Instance().Allocate(sizeof(BSGFxShaderFXTarget), 0, false)) BSGFxShaderFXTarget(*this, init));
    return *children.back();
}

template BSGFxShaderFXTarget& BSGFxDisplayObject::AddChild(BSTArray<std::unique_ptr<BSGFxShaderFXTarget>, BSTArrayHeapAllocator>& children, const BSGFxDisplayObject::DisplayObjectInit& init);
}   // namespace f4m_140a074f0

// @f4 0x140a08570
// HUDActiveEffectsDisplay::~HUDActiveEffectsDisplay
namespace f4m_140a08580 {
class BSFixedStringCS {
public:
    ~BSFixedStringCS();

    const char* data;
};

class BSGFxShaderFXTarget {
public:
    virtual ~BSGFxShaderFXTarget();

    uint8_t pad08[0xA8];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray {
public:
    ~BSTArray();

    Allocator allocator;
    BSTArrayBase base;
};

struct PlayerActiveEffectIconsEvent;

template <class EventT>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
};

template <class EventT>
class BSTEventSource {
public:
    void UnregisterSink(BSTEventSink<EventT>* apSink);
};

struct GlobalPlayerActiveEffectIconsEventSource {
    uint8_t pad00[0x10];
    BSTEventSource<PlayerActiveEffectIconsEvent> source;
};

extern GlobalPlayerActiveEffectIconsEventSource* DAT_145a60368;

template <class EventT>
class BSTValueEventSink : public BSTEventSink<EventT> {
public:
    virtual ~BSTValueEventSink() {
        if (DAT_145a60368) {
            DAT_145a60368->source.UnregisterSink(this);
        }
        if (bValid) {
            bValid = false;
        }
    }

    uint8_t pad08[0x20];
    bool bValid;
    uint8_t pad29[0x17];
};

class HUDComponentBase {
public:
    virtual ~HUDComponentBase();

    uint8_t pad08[0xF0];
};

class __declspec(novtable) HUDActiveEffectsDisplay : public HUDComponentBase {
public:
    virtual ~HUDActiveEffectsDisplay();

    BSTValueEventSink<PlayerActiveEffectIconsEvent> CurrentActiveEffectIcons;
    BSGFxShaderFXTarget ClipHolderInternal_mc;
    BSTArray<std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget> >, BSTArrayHeapAllocator> ActiveEffectClipsA;
    const BSFixedStringCS ClipFlashClass;
    const unsigned int MaxNumClips;
    const float ClipHeight;
    const float ClipSpacer;
    bool bInPowerArmorMode;
};

// src: PC_PDB_2019 0x140a08580
HUDActiveEffectsDisplay::~HUDActiveEffectsDisplay() {}
}   // namespace f4m_140a08580

// @f4 0x140a08d90
// BSTValueEventSink<PlayerActiveEffectIconsEvent>::CopyEventData   bstvalueevent.h:238
namespace f4m_140a08da0 {
inline void* operator new(size_t, void* a_where) { return a_where; }
inline void operator delete(void*, void*) {}

enum CopyEventDataAction { kCopyOnly = 0, kClearEventReceived = 1, kClearValue = 2 };

// True when the masked action still carries the flag's bit.
inline bool IsActionSet(CopyEventDataAction eActionFlag, CopyEventDataAction eFlag)
{
    const CopyEventDataAction eMasked = static_cast<CopyEventDataAction>(eActionFlag & eFlag);
    return (static_cast<uint8_t>(eMasked) & static_cast<uint8_t>(eMasked)) != 0;
}

struct PlayerActiveEffectIcons {
    PlayerActiveEffectIcons(const PlayerActiveEffectIcons& a_other);

    uint64_t pEffectIconA[4];
};

template <class T>
class BSTOptional {
public:
    BSTOptional() : hasValue(false) {}
    BSTOptional(const BSTOptional& a_other) : hasValue(false)
    {
        if (a_other.hasValue) {
            new (&AlignedBuffer) T(a_other.Value());
            hasValue = true;
        }
    }
    ~BSTOptional() { Reset(); }
    const T& Value() const { return *reinterpret_cast<const T*>(&AlignedBuffer); }
    T& Value() { return *reinterpret_cast<T*>(&AlignedBuffer); }
    void Reset()
    {
        if (hasValue) {
            Value().~T();
            hasValue = false;
        }
    }

    union {
        double alignment;
        char bytes[32];
    } AlignedBuffer;     // +0x00
    bool hasValue;       // +0x20
};

template <class T>
class BSTValueEvent {
public:
    BSTOptional<T> OptionalValue;
};

struct PlayerActiveEffectIconsEvent : public BSTValueEvent<PlayerActiveEffectIcons> {};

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
        BSTOptional<PlayerActiveEffectIcons> OptionalValue;     // +0x00
        bool EventReceived;     // +0x28
    };

    BSTEventValueData CopyEventData(CopyEventDataAction eActionFlag);

    BSTEventValueData EventDataStruct;     // +0x08
    BSSpinLock DataLock;                   // +0x38
};

// src: PC_PDB_2019 0x140a08da0
// Returns a copy of the sink's value and received flag, taken under the lock; the action can clear either afterwards.
template <>
BSTValueEventSink<PlayerActiveEffectIconsEvent>::BSTEventValueData
BSTValueEventSink<PlayerActiveEffectIconsEvent>::CopyEventData(CopyEventDataAction eActionFlag)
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
}   // namespace f4m_140a08da0
