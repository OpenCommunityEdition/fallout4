#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTSmartPointer_ActiveEffect_BSTSmartPointerIntrusiveRefCount.h"
#include <string.h>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140a0a890
// HUDActiveEffectsModel::RemoveActiveEffect   hudactiveeffectsmodel.cpp:459
namespace f4m_140a0a8a0 {
// src: PC_PDB_2019 (class name)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const Event& arEvent, BSTEventSource<Event>* apSource) = 0;
};

// src: RTTI
struct PlayerActiveEffectChanged {
    struct Event;
};

// src: RTTI
struct EndLoadGameEvent;

namespace nsUIDebug {
    // src: RTTI
    class UIDebugLogger_NoOp {
    };
}

// src: PC_PDB_2019 (class name)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    const void* QBuffer() const { return (capacity & 0x80000000) ? localBuffer : heapBuffer; }

    uint32_t capacity;   // bit 31: the local buffer is in use
    union {
        void* heapBuffer;
        char localBuffer[N];
    };
};

// src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t index) const { return static_cast<const T*>(this->QBuffer())[index]; }

    void RemoveFast(uint32_t index, uint32_t count);
};

// src: PC_PDB_2019 (struct name)
template <class T, class U>
struct ArrayEqualFunctor {
    bool operator()(const T& a, const U& b) const { return a == b; }
};

// Returns the index of the first element at or after aiStartIndex that the functor matches with arValue, or
// 0xFFFFFFFF.  src: PC_PDB_2019 0x140a0b360
template <class T, class Functor, class Allocator, class Value>
uint32_t Find(const BSTArray<T, Allocator>& arArray, const Value& arValue, uint32_t aiStartIndex, const Functor& arFunctor)
{
    uint32_t result = 0xFFFFFFFF;
    for (uint32_t i = aiStartIndex; i < arArray.size && result == 0xFFFFFFFF; ++i) {
        if (arFunctor(arArray[i], arValue)) {
            result = i;
        }
    }
    return result;
}

// src: PC_PDB_2019 (struct name)
struct PlayerActiveEffectData {
    bool operator==(const PlayerActiveEffectData& other) const { return effect == other.effect; }

    void* effect;
    uint64_t unk08;
};

// src: RTTI
class HUDActiveEffectsModel : public BSTEventSink<PlayerActiveEffectChanged::Event>,
                              public BSTEventSink<EndLoadGameEvent>,
                              public nsUIDebug::UIDebugLogger_NoOp {
public:
    void RemoveActiveEffect(const PlayerActiveEffectData& arEffectData);

    BSTArray<PlayerActiveEffectData, BSTSmallArrayHeapAllocator<0x400> > ActiveEffects;
    BSSpinLock ActiveEffectsLock;
};

// Removes an effect from the HUD's list of active effects.
// src: PC_PDB_2019 0x140a0a8a0
void HUDActiveEffectsModel::RemoveActiveEffect(const PlayerActiveEffectData& arEffectData)
{
    BSAutoLock<BSSpinLock> locker(ActiveEffectsLock);
    uint32_t index = Find(ActiveEffects, arEffectData, 0, ArrayEqualFunctor<PlayerActiveEffectData, PlayerActiveEffectData>());
    if (index != 0xFFFFFFFF) {
        ActiveEffects.RemoveFast(index, 1);
    }
}
}   // namespace f4m_140a0a8a0

// @f4 0x140a0abf0
// <lambda_7136aa7daa797b028adedcd7ff014b98>::operator()   hudactiveeffectsmodel.cpp:428
namespace f4m_140a0ac00 {
class RefCountedBase
{
public:
	virtual void DeletingDestructor(uint32_t a_flags);  // 00

	void IncRef() { _InterlockedIncrement(&refCount); }
	void DecRef()
	{
		if (_InterlockedDecrement(&refCount) == 0)
			DeletingDestructor(1);
	}

	long refCount;  // 08
};

struct ValueBase
{
	uint8_t  unk00[0x70];
	uint32_t flags;  // 70
	uint8_t  unk74[0x54];
	float    value;  // C8
};

struct ValueHolder
{
	int32_t EffectItem_GetDuration();

	uint8_t    unk00[0x10];
	ValueBase* base;  // 10
};

class Entity : public RefCountedBase
{
public:
	uint8_t      unk10[0x40];
	ValueHolder* holder;  // 50
};

template <class T>
class BSTSmartPointer
{
public:
	BSTSmartPointer(const BSTSmartPointer& a_rhs) : ptr(a_rhs.ptr)
	{
		if (ptr)
			ptr->IncRef();
	}
	~BSTSmartPointer()
	{
		if (ptr)
			ptr->DecRef();
	}

	T* ptr;
};

struct EntityRecord
{
	explicit EntityRecord(const BSTSmartPointer<Entity>& a_entity) : entity(a_entity) {}

	uint32_t nsPipboyStatsData_GetEffectIconID();
	bool nsPipboyStatsData_ShouldStoreEffectData(uint32_t a_value);
	bool nsPipboyStatsData_ShouldDisplayEffect(float a_value);

	BSTSmartPointer<Entity> entity;  // 00
	uint32_t                first;   // 08
	uint32_t                second;  // 0C
};

uint32_t nsHUDActiveEffects_CalculateIconColor(const BSTSmartPointer<Entity>& a_entity);

struct RecordSink
{
	void HUDActiveEffectsModel_AddActiveEffect(EntityRecord& a_record);
};

struct RecordVisitor
{
	uint32_t lambda_7136aa7d_op_call(const BSTSmartPointer<Entity>& a_entity);

	RecordSink* sink;  // 00
};

uint32_t RecordVisitor::lambda_7136aa7d_op_call(const BSTSmartPointer<Entity>& a_entity)
{
	EntityRecord record(a_entity);
	record.first = record.nsPipboyStatsData_GetEffectIconID();
	record.second = nsHUDActiveEffects_CalculateIconColor(a_entity);
	if (record.nsPipboyStatsData_ShouldStoreEffectData(record.first)) {
		float total = 0.0f;
		if (record.entity.ptr && record.entity.ptr->holder) {
			ValueHolder* holder = record.entity.ptr->holder;
			float base = (holder->base->flags & 0x600) == 0 ? holder->base->value : 0.0f;
			total = static_cast<float>(holder->EffectItem_GetDuration()) + base;
		}
		if (record.nsPipboyStatsData_ShouldDisplayEffect(total))
			sink->HUDActiveEffectsModel_AddActiveEffect(record);
	}
	return 1;
}
}   // namespace f4m_140a0ac00
