#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <cstdint>
#include "BSTArray.h"

// @f4 0x1417745a0
// hknpEventMergeAndDispatcher::hknpEventMergeAndDispatcher   hknpeventmergeanddispatcher.cpp:16
namespace f4m_1417745b0 {
void hknpEventDispatcher_ctor(void* object);

extern const char DAT_142dc5138;

struct EventDispatcher_1417745b0 {
    const void* vtable;
    uint8_t unk08[0x50];
    uint64_t* slot58;
    uint32_t words[2];
    uint32_t unk68;
};

EventDispatcher_1417745b0* hknpEventMergeAndDispatcher_ctor(EventDispatcher_1417745b0* object)
{
    hknpEventDispatcher_ctor(object);
    object->vtable = (const void*)&DAT_142dc5138;
    object->words[1] = 0x80000000u;
    object->slot58 = 0;
    object->words[0] = 0;
    return object;
}
}   // namespace f4m_1417745b0

// @f4 0x1417745e0
// hknpEventMergeAndDispatcher::exec   hknpeventmergeanddispatcher.cpp:20
namespace f4m_1417745f0 {
class hkCommand {
public:
  unsigned short m_sizePaddedTo16;
  unsigned char m_filterBits, m_primaryType;
  unsigned short m_secondaryType;
};
struct hknpEvent : hkCommand {};
struct hknpBinaryBodyEvent : hknpEvent {
  int m_bodyIds[2];
};
struct hknpUnaryBodyEvent : hknpEvent {
  int m_bodyId;
};
struct hknpTriggerEvent : hknpBinaryBodyEvent {
  unsigned char m_source, m_status;
  unsigned m_shapeKeys[2];
};
struct hknpEventHandlerInput {
  void *m_world;
  void *m_solverData;
  void *m_commandWriter;
  void *m_simulationThreadContext;
  int m_bodiesAreReversed;
};
extern void hkSignal2_fire(void *, const hknpEventHandlerInput &,
                          const hknpEvent &);

class hknpEventDispatcher : public hkReferencedObject {
protected:
  struct Entry {
    unsigned short m_nextEntry, m_eventType;
    void *m_signal;
  };
  void *m_world;
  void *m_solverData;
  void *m_commandWriter;
  void *m_simulationThreadContext;
  int m_firstFreeElement;
  hkArray<Entry> m_entryPool;
  hkArray<unsigned short> m_bodyToEntryMap;
  void fire(unsigned short first, const hknpEventHandlerInput &input,
            const hknpEvent &event) {
    for (unsigned short idx = first; idx != 0xffff;
         idx = m_entryPool[idx].m_nextEntry) {
      Entry &entry = m_entryPool[idx];
      if (event.m_secondaryType == entry.m_eventType)
        hkSignal2_fire(&entry.m_signal, input, event);
    }
  }
  void dispatchBody(int body, int reversed, hknpEventHandlerInput &input,
                    const hknpEvent &event) {
    if (static_cast<unsigned>(body) <
        static_cast<unsigned>(m_bodyToEntryMap.getSize())) {
      input.m_bodiesAreReversed = reversed;
      fire(m_bodyToEntryMap[body], input, event);
    }
  }

public:
  virtual void exec(const hkCommand &);
};
class hknpEventMergeAndDispatcher : public hknpEventDispatcher {
  struct TriggerEventWithCount {
    hknpTriggerEvent m_event;
    int m_count;
  };
  hkArray<TriggerEventWithCount> m_triggerEvents;

public:
  virtual void exec(const hkCommand &);
};

// src: PC_PDB_2019 0x1417745f0
void hknpEventMergeAndDispatcher::exec(const hkCommand &command) {
  const hknpEvent &event = static_cast<const hknpEvent &>(command);
  if (event.m_secondaryType != 0) {
    hknpEventHandlerInput input = {m_world, m_solverData, m_commandWriter,
                                   m_simulationThreadContext, 0};
    fire(m_bodyToEntryMap[0], input, event);
    if (event.m_secondaryType < 10) {
      const hknpBinaryBodyEvent &pair =
          static_cast<const hknpBinaryBodyEvent &>(event);
      for (int i = 0; i < 2; ++i)
        dispatchBody(pair.m_bodyIds[i], i, input, event);
    } else if (event.m_secondaryType >= 11 && event.m_secondaryType <= 19) {
      dispatchBody(static_cast<const hknpUnaryBodyEvent &>(event).m_bodyId, 0,
                   input, event);
    }
  } else {
    const hknpTriggerEvent &trigger =
        static_cast<const hknpTriggerEvent &>(event);
    int delta = trigger.m_status == 0 ? 1 : -1;
    for (int i = 0; i < m_triggerEvents.getSize(); ++i) {
      const hknpTriggerEvent &previous = m_triggerEvents[i].m_event;
      if (previous.m_bodyIds[0] == trigger.m_bodyIds[0] &&
          previous.m_bodyIds[1] == trigger.m_bodyIds[1] &&
          previous.m_shapeKeys[0] == trigger.m_shapeKeys[0] &&
          previous.m_shapeKeys[1] == trigger.m_shapeKeys[1]) {
        m_triggerEvents[i].m_count += delta;
        return;
      }
    }
    TriggerEventWithCount newEvent = {trigger, delta};
    m_triggerEvents.pushBack(newEvent);
  }
}
}   // namespace f4m_1417745f0

// @f4 0x141774870
// hknpEventMergeAndDispatcher::flushRemainingEvents   hknpeventmergeanddispatcher.cpp:57
namespace f4m_141774880 {
// src: PC_PDB_2019 0x141774880
struct hknpEvent {
    unsigned short m_sizePaddedTo16;
    unsigned short m_filterBits;
    unsigned short m_type;
    unsigned short m_reserved6;
    unsigned int m_bodyIds[2];
};

struct hkCommand : public hknpEvent {};

struct hknpPendingEvent : public hkCommand {
    unsigned char m_reserved10;
    unsigned char m_state;
    unsigned char m_reserved12[10];
    int m_counter;
};

struct hknpEventHandlerInput {
    void* m_a;
    void* m_b;
    void* m_c;
    void* m_d;
    int m_bodyIndex;
};

template <typename A, typename B>
class hkSignal2 {
public:
    void fire(A a, B b);
    void* m_slots;
};

template <>
void hkSignal2<const hknpEventHandlerInput&, const hknpEvent&>::fire(const hknpEventHandlerInput& a, const hknpEvent& b);

struct hknpEventMergeAndDispatcher {
    struct Entry {
        unsigned short m_next;
        unsigned short m_eventType;
        unsigned int m_reserved4;
        hkSignal2<const hknpEventHandlerInput&, const hknpEvent&> m_signal;
    };

    virtual void flushRemainingEvents();

    void* m_memSizeAndFlags;
    void* m_a;
    void* m_b;
    void* m_c;
    void* m_d;
    void* m_reserved30;
    Entry* m_entries;
    unsigned int m_entriesSize;
    unsigned int m_entriesCap;
    unsigned short* m_bodyHeads;
    unsigned int m_bodyHeadsSize;
    hknpPendingEvent* m_pendingEventsData;
    int m_pendingEventsSize;
    int m_pendingEventsCap;
};

void hknpEventMergeAndDispatcher::flushRemainingEvents() {
    for (int i = 0; i < m_pendingEventsSize; ++i) {
        hknpPendingEvent& cmd = m_pendingEventsData[i];
        int c = cmd.m_counter;
        cmd.m_state = (c < 0) ? 1 : ((c == 0) ? 2 : 0);

        hknpEventHandlerInput input;
        input.m_a = m_a;
        input.m_b = m_b;
        input.m_c = m_c;
        input.m_d = m_d;
        input.m_bodyIndex = 0;

        const hkCommand& command = m_pendingEventsData[i];
        unsigned short idx = m_bodyHeads[0];
        while (idx != 0xffff) {
            Entry& e = m_entries[idx];
            if (command.m_type == e.m_eventType) {
                e.m_signal.fire(input, command);
            }
            idx = m_entries[idx].m_next;
        }

        unsigned short type = command.m_type;
        if (type < 10) {
            for (int j = 0; j < 2; ++j) {
                int bodyId = static_cast<int>(command.m_bodyIds[j]);
                if (static_cast<unsigned int>(bodyId) < m_bodyHeadsSize) {
                    input.m_bodyIndex = j;
                    unsigned short bidx = m_bodyHeads[bodyId];
                    while (bidx != 0xffff) {
                        Entry& e = m_entries[bidx];
                        if (command.m_type == e.m_eventType) {
                            e.m_signal.fire(input, command);
                        }
                        bidx = m_entries[bidx].m_next;
                    }
                }
            }
        } else if ((unsigned short)(type - 11) <= 8) {
            int bodyId = static_cast<int>(command.m_bodyIds[0]);
            if (static_cast<unsigned int>(bodyId) < m_bodyHeadsSize) {
                input.m_bodyIndex = 0;
                unsigned short bidx = m_bodyHeads[bodyId];
                while (bidx != 0xffff) {
                    Entry& e = m_entries[bidx];
                    if (command.m_type == e.m_eventType) {
                        e.m_signal.fire(input, command);
                    }
                    bidx = m_entries[bidx].m_next;
                }
            }
        }
    }
    m_pendingEventsSize = 0;
}
}   // namespace f4m_141774880

// @f4 0x141774b50
// hkArray<hknpEventMergeAndDispatcher::TriggerEventWithCount,hkContainerHeapAllocator>::~hkArray<hknpEventMergeAndDispatcher::TriggerEventWithCount,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141774b60 {
// src: PC_PDB_2019 0x140060630 (twin 0x141774b60)

struct hkMemoryAllocator_141774b60 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141774b60 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141774b60 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141774b60*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141774b60<Elem_141774b60>;
}   // namespace f4m_141774b60

// @f4 0x141774bc0
// hknpEventMergeAndDispatcher::~hknpEventMergeAndDispatcher
namespace f4m_141774bd0 {
class Allocator_141774bd0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

struct ValueBufferOwner_141774bd0 {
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
    void* data;
    uint32_t unk60;
    int32_t count;
};

void hknpEventDispatcher_dtor(ValueBufferOwner_141774bd0* buffer);

void hknpEventMergeAndDispatcher_dtor(ValueBufferOwner_141774bd0* buffer)
{
    int32_t count = buffer->count;
    buffer->unk60 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 32;
        Allocator_141774bd0* allocator = reinterpret_cast<Allocator_141774bd0*>(&hkContainerHeapAllocator_s_alloc);
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
    hknpEventDispatcher_dtor(buffer);
}
}   // namespace f4m_141774bd0

// @f4 0x141774c20
// hknpEventMergeAndDispatcher::operator delete   hknpeventmergeanddispatcher.h:23
namespace f4m_141774c30 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hknpEventMergeAndDispatcher_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141774c30

// @f4 0x141774d30
// hkArrayBase<hknpEventMergeAndDispatcher::TriggerEventWithCount>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141774d40 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141774d40)

struct hkMemoryAllocator_141774d40 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141774d40 {
    uint64_t f[4];
};

template <typename T>
struct hkArrayBase_141774d40 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141774d40& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141774d40<Elem_141774d40>;
}   // namespace f4m_141774d40

// @f4 0x141774d90
// hkArrayBase<hknpEventMergeAndDispatcher::TriggerEventWithCount>::_pushBack   hkarray.inl:274
namespace f4m_141774da0 {
struct IntArray_14177dfd0;

struct Object_141774da0
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

struct EntryArray_141774da0
{
    Object_141774da0* data;
    int32_t size;
    uint32_t capacityBits;
};
void hkArrayUtil_reserveMore(void*,IntArray_14177dfd0*,uint32_t);

void hkArrayBase_pushBack(EntryArray_141774da0* array, void* lock, const Object_141774da0* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, (IntArray_14177dfd0*)array, 0x20);

    Object_141774da0* slot = array->data + array->size;
    if (slot != 0)
        *slot = *entry;

    array->size++;
}
}   // namespace f4m_141774da0

// @f4 0x141774e20
// hkArray<hknpEventMergeAndDispatcher::TriggerEventWithCount,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141774e30 {
// src: PC_PDB_2019 0x140060630 (twin 0x141774e30)

struct hkMemoryAllocator_141774e30 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141774e30 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141774e30 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141774e30*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141774e30<Elem_141774e30>;
}   // namespace f4m_141774e30

// @f4 0x141774ea0
// hkArray<hknpEventMergeAndDispatcher::TriggerEventWithCount,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141774eb0 {
struct IntArray_14177dfd0;

struct Object_141774eb0
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

struct EntryArray_141774eb0
{
    Object_141774eb0* data;
    int32_t size;
    uint32_t capacityBits;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,IntArray_14177dfd0*,uint32_t);

void hkArray_pushBack(EntryArray_141774eb0* array, const Object_141774eb0* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (IntArray_14177dfd0*)array, 0x20);

    Object_141774eb0* slot = array->data + array->size;
    if (slot != 0)
        *slot = *entry;

    array->size++;
}
}   // namespace f4m_141774eb0
