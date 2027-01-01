#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14173ca40
// hkbBehaviorGraph::handleEvents   hkbbehaviorgraph.cpp:414
namespace f4m_14173ca50 {
extern unsigned long hkMonitorStream_m_instance;
extern const char DAT_142c630d0[];
struct hkMonitorStream {
    struct TimerCommand {
        const char *name;
        unsigned ticks;
    };
    char *m_start;
    TimerCommand *m_end;
    char *m_capacity;
    TimerCommand *m_capacityMinus16;
    void timer(const char *name) {
        TimerCommand *entry = m_end;
        if (entry < m_capacityMinus16) {
            entry->name = name;
            entry->ticks = static_cast<unsigned>(__rdtsc());
            m_end = entry + 1;
        }
    }
    static hkMonitorStream &getInstance() {
        return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
    }
};

class hkbNode;
class hkbEventPayload;
class hkbContext;

class hkbEvent {
public:
  int m_id;
  hkbEventPayload *m_payload;
  hkbNode *m_sender;
  hkbEvent() {}
  hkbEvent(const hkbEvent &o) : m_id(o.m_id), m_payload(o.m_payload), m_sender(o.m_sender) {}
};

template <typename T>
class hkQueue {
public:
  __forceinline void dequeue(T &element) {
    element = m_data[m_head];
    if (++m_head == m_capacity) {
      m_head = 0;
    }
    m_elementsInUse--;
  }
  __forceinline int getSize() const { return m_elementsInUse; }

  T *m_data;
  int m_capacity;
  int m_head;
  int m_tail;
  int m_elementsInUse;
};

class hkbEventQueue {
public:
  __forceinline const hkbEvent dequeue() {
    hkbEvent e;
    m_queue.dequeue(e);
    return e;
  }
  __forceinline int getSize() const { return m_queue.getSize(); }

private:
  hkQueue<hkbEvent> m_queue;
};

class hkbBehaviorGraph {
public:
  void handleEvents(const hkbContext &context, hkbEventQueue &eventQueue);

private:
  void handleEventInternal(const hkbContext &context, hkbEvent e);
};

// src: PC_PDB_2019 0x14173ca50
void hkbBehaviorGraph::handleEvents(const hkbContext &context, hkbEventQueue &eventQueue)
{
  hkMonitorStream::getInstance().timer("TtHandleEvents");
  const int numEvents = eventQueue.getSize();
  for (int i = 0; i < numEvents; ++i) {
    const hkbEvent e = eventQueue.dequeue();
    handleEventInternal(context, e);
  }
  hkMonitorStream::getInstance().timer(DAT_142c630d0);
}
}   // namespace f4m_14173ca50

// @f4 0x14173cf50
// hkbBehaviorGraph::getMirroredExternalEventId   hkbbehaviorgraph.cpp:1666
namespace f4m_14173cf60 {
// hkbBehaviorGraph stand-in: only the three offsets used by this getter are
// named; everything before the mirrored-id array is opaque padding.
struct hkbBehaviorGraph {
    unsigned char pad00[0xa8];    // +0x00 .. +0xa7
    int* m_mirroredExternalIdMap; // +0xa8
    int m_mirroredExternalIdCount; // +0xb0
    unsigned char padB4[0x1c];    // +0xb4 .. +0xcf
    hkbBehaviorGraph* m_template; // +0xd0
};

// src: PC_PDB_2019 0x14173cf60
int hkbBehaviorGraph_getMirroredExternalEventId(const hkbBehaviorGraph* self, int externalEventId)
{
    const hkbBehaviorGraph* graph = self->m_template != 0 ? self->m_template : self;
    if (graph->m_mirroredExternalIdCount != 0) {
        return graph->m_mirroredExternalIdMap[externalEventId];
    }
    return externalEventId;
}
}   // namespace f4m_14173cf60
