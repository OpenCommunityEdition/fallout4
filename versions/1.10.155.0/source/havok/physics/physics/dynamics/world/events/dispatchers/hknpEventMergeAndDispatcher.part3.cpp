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
