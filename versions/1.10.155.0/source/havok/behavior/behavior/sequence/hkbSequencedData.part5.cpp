#include "f4_common.h"
#include <cstdint>
#include <stdint.h>
#include <new>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>

// @f4 0x141a789d0
// hkbEventSequencedData::hkbEventSequencedData   hkbsequenceddata.cpp:18
namespace f4m_141a789e0 {
class hkBaseObject
{
public:
    virtual ~hkBaseObject();
};

class hkReferencedObject : public hkBaseObject
{
public:
    hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}
    virtual ~hkReferencedObject();

    uint32_t m_memSizeAndRefCount;
};

struct hkContainerHeapAllocator;

template <class T, class Allocator>
class hkArray
{
public:
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkbSequencedData : public hkReferencedObject
{
public:
    hkbSequencedData() {}
    virtual ~hkbSequencedData();
};

class hkbEventSequencedData : public hkbSequencedData
{
public:
    struct SequencedEvent;

    hkbEventSequencedData();
    virtual ~hkbEventSequencedData();

    hkArray<SequencedEvent, hkContainerHeapAllocator> m_events;
};

// src: PC_PDB_2019 0x141a789e0
hkbEventSequencedData::hkbEventSequencedData()
{
}
}   // namespace f4m_141a789e0

// @f4 0x141a78c20
// hkbEventSequencedData::update   hkbsequenceddata.cpp:28
namespace f4m_141a78c30 {
class hkbContext;
class hkbEventPayload;
class hkbNode : public hkReferencedObject {};
class hkbSequence : public hkbNode {};

class hkbEventBase {
public:
    explicit hkbEventBase(int id, hkbEventPayload* payload = 0) : m_id(id), m_payload(payload) {}
    int getId() const { return m_id; }
    void setId(int id) { m_id = id; }

private:
    int m_id;
    hkbEventPayload* m_payload;
};

class hkbEvent : public hkbEventBase {
public:
    hkbEvent(int id, hkbEventPayload* payload, hkbNode* sender) : hkbEventBase(id, payload), m_sender(sender) {}

private:
    hkbNode* m_sender;
};

template <class T> class hkQueue {
public:
    void enqueue(const T& value)
    {
        if (m_size >= m_capacity) {
            if (m_capacity == 0)
                setCapacity(8);
            else
                setCapacity(m_capacity * 2);
        }
        if (m_tail == m_capacity)
            m_tail = 0;
        m_data[m_tail] = value;
        ++m_tail;
        ++m_size;
    }

    void setCapacity(int capacity);
private:

    T* m_data;
    int m_capacity;
    int m_head;
    int m_tail;
    int m_size;
};

class hkbEventQueue : public hkQueue<hkbEvent> {};

class hkbSymbolIdMap : public hkReferencedObject {
public:
    virtual int getExternal(int internalId) const;
};

class hkbEventSequencedData : public hkReferencedObject {
public:
    // nextEvent is a nonnegative cursor into the time-ordered sequence.
    virtual void update(hkbSequence* sequence, const hkbContext& context, float time,
                        hkbEventQueue& eventQueue, hkbSymbolIdMap* variableIdMap,
                        hkbSymbolIdMap* eventIdMap, int& nextEvent);

private:
    struct SequencedEvent {
        hkbEvent m_event;
        float m_time;
    };

    hkArray<SequencedEvent> m_events;
};

// src: PC_PDB_2019 0x141a78c30
void hkbEventSequencedData::update(hkbSequence* sequence, const hkbContext&, float time,
                                   hkbEventQueue& eventQueue, hkbSymbolIdMap*,
                                   hkbSymbolIdMap* eventIdMap, int& nextEvent)
{
    const int eventCount = m_events.getSize();
    if (!eventCount)
        return;

    while (nextEvent < eventCount && time >= m_events[nextEvent].m_time) {
        hkbEvent event(m_events[nextEvent].m_event.getId(), 0, sequence);
        if (eventIdMap)
            event.setId(eventIdMap->getExternal(event.getId()));
        eventQueue.enqueue(event);
        ++nextEvent;
    }
}
}   // namespace f4m_141a78c30

// @f4 0x141a78e70
// hkbRealVariableSequencedData::update   hkbsequenceddata.cpp:65
namespace f4m_141a78e80 {
class hkbSequence;
class hkbEventQueue;

class hkbSymbolIdMap : public hkReferencedObject
{
public:
    virtual int getExternal(int internalId) const;
    virtual int getInternal(int externalId) const;

    static int remap(int index, const hkbSymbolIdMap* source, const hkbSymbolIdMap* destination)
    {
        if (source == destination) {
            return index;
        }
        const int externalIndex = source ? source->getExternal(index) : index;
        return destination ? destination->getInternal(externalIndex) : externalIndex;
    }
};

struct hkbVariableValue
{
    int m_value;

    void setReal(float value)
    {
        memcpy(&m_value, &value, sizeof(value));
    }
};

class hkbVariableValueSet : public hkReferencedObject
{
public:
    hkArray<hkbVariableValue, hkContainerHeapAllocator> m_wordVariableValues;
};

class hkbBehaviorGraph
{
public:
    unsigned char unknownGraphData[0x100];
    hkRefPtr<hkbSymbolIdMap> m_variableIdMap;
    unsigned char unknownPropertyIdMap[8];
    hkRefPtr<hkbVariableValueSet> m_variableValueSet;
};

class hkbCharacter
{
public:
    unsigned char unknownCharacterData[0x80];
    hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;
};

class hkbContext
{
public:
    hkbBehaviorGraph* getBehaviorGraph() const
    {
        return m_behaviorGraph ? m_behaviorGraph : m_character->m_behaviorGraph.val();
    }

    hkbCharacter* m_character;
    hkbBehaviorGraph* m_behaviorGraph;
};

class hkbRealVariableSequencedData : public hkReferencedObject
{
public:
    struct Sample
    {
        float m_time;
        float m_value;
    };

    virtual void update(hkbSequence* sequence, const hkbContext& context, float time, hkbEventQueue& eventQueue,
        hkbSymbolIdMap* variableIdMap, hkbSymbolIdMap* eventIdMap, int& nextSample);

private:
    hkArray<Sample, hkContainerHeapAllocator> m_samples;
    int m_variableIndex;
};

// src: PC_PDB_2019 0x141a78e80
void hkbRealVariableSequencedData::update(hkbSequence*, const hkbContext& context, float time, hkbEventQueue&,
    hkbSymbolIdMap* variableIdMap, hkbSymbolIdMap*, int& nextSample)
{
    const int sampleCount = m_samples.getSize();
    if (sampleCount == 0) {
        return;
    }

    while (nextSample < sampleCount && time >= m_samples[nextSample].m_time) {
        ++nextSample;
    }

    float value;
    if (nextSample == 0) {
        value = m_samples[0].m_value;
    } else if (nextSample == sampleCount) {
        value = m_samples[sampleCount - 1].m_value;
    } else {
        const Sample& before = m_samples[nextSample - 1];
        const Sample& after = m_samples[nextSample];
        const float fraction = (time - before.m_time) / (after.m_time - before.m_time);
        value = (1.0f - fraction) * before.m_value + fraction * after.m_value;
    }

    const hkbSymbolIdMap* graphIdMap = context.getBehaviorGraph()->m_variableIdMap.val();
    const int variableIndex = hkbSymbolIdMap::remap(m_variableIndex, variableIdMap, graphIdMap);
    if (variableIndex != -1) {
        context.getBehaviorGraph()->m_variableValueSet->m_wordVariableValues[variableIndex].setReal(value);
    }
}
}   // namespace f4m_141a78e80

// @f4 0x141a79100
// hkbBoolVariableSequencedData::update   hkbsequenceddata.cpp:136
namespace f4m_141a79110 {
class hkbEventQueue;
class hkbSequence;

// src: PC_PDB_2019 0x141a79110 (layout)
class hkbSymbolIdMap : public hkReferencedObject
{
public:
    virtual int getExternal(int internalId) const; // src: PC_PDB_2019
    virtual int getInternal(int externalId) const; // src: PC_PDB_2019

    // src: reasoned name for translating between two internal ID spaces
    static int remap(int id, const hkbSymbolIdMap* source, const hkbSymbolIdMap* destination)
    {
        if (source == destination) {
            return id;
        }

        const int externalId = source ? source->getExternal(id) : id;
        return destination ? destination->getInternal(externalId) : externalId;
    }

private:
    hkArray<int> m_internalToExternalMap;
    hkPointerMap<int, int> m_externalToInternalMap;
};

// src: reasoned name for a word-sized behavior variable
struct hkbVariableValue
{
    int m_value;
};

// src: RTTI
class hkbVariableValueSet : public hkReferencedObject
{
public:
    hkArray<hkbVariableValue> m_wordVariableValues; // src: reasoned from the indexed word store
};

// src: RTTI
class hkbBehaviorGraph : public hkReferencedObject
{
    // The preceding graph state is outside this partial layout.
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64;

public:
    hkRefPtr<hkbSymbolIdMap> m_variableIdMap; // src: reasoned from the variable ID conversion
private:
    uint64_t : 64;

public:
    hkRefPtr<hkbVariableValueSet> m_variableValueSet; // src: reasoned from the word variable store
};

// src: RTTI
class hkbCharacter : public hkReferencedObject
{
    // The preceding character state is outside this partial layout.
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64;

public:
    hkRefPtr<hkbBehaviorGraph> m_behaviorGraph; // src: reasoned from the root behavior fallback
};

// src: PC_PDB_2019 0x141a79110 (layout)
class hkbContext
{
public:
    hkbBehaviorGraph* getRootBehavior() const // src: reasoned from the root behavior fallback
    {
        return m_rootBehavior ? m_rootBehavior : m_character->m_behaviorGraph.val();
    }

private:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_rootBehavior;
};

// src: PC_PDB_2019 0x141a79110 (base class)
class hkbSequencedData : public hkReferencedObject
{
};

// src: PC_PDB_2019 0x141a79110 (layout)
class hkbBoolVariableSequencedData : public hkbSequencedData
{
public:
    virtual void update(hkbSequence* sequence, const hkbContext& context, float time, hkbEventQueue& eventQueue,
                        hkbSymbolIdMap* variableIdMap, hkbSymbolIdMap* eventIdMap, int& nextSampleInOut);

private:
    // src: PC_PDB_2019 0x141a79110 (sample type)
    struct Sample
    {
        float m_time; // src: reasoned from the sample time comparison
        hkBool m_value; // src: reasoned from the boolean variable assignment
    };

    hkArray<Sample> m_samples;
    int m_variableIndex;
};

// src: PC_PDB_2019 0x141a79110
void hkbBoolVariableSequencedData::update(hkbSequence*, const hkbContext& context, float time, hkbEventQueue&,
                                         hkbSymbolIdMap* variableIdMap, hkbSymbolIdMap*, int& nextSampleInOut)
{
    const int numSamples = m_samples.getSize();
    if (numSamples == 0) {
        return;
    }

    while (nextSampleInOut < numSamples && time >= m_samples[nextSampleInOut].m_time) {
        ++nextSampleInOut;
    }

    hkBool value;
    if (nextSampleInOut == 0) {
        value = m_samples[0].m_value;
    } else if (nextSampleInOut == numSamples) {
        value = m_samples[numSamples - 1].m_value;
    } else {
        const Sample& previous = m_samples[nextSampleInOut - 1];
        const Sample& next = m_samples[nextSampleInOut];
        const float fraction = (time - previous.m_time) / (next.m_time - previous.m_time);
        if (!(fraction >= 0.5f)) {
            value = previous.m_value;
        } else {
            value = next.m_value;
        }
    }

    const int variableIndex =
        hkbSymbolIdMap::remap(m_variableIndex, variableIdMap, context.getRootBehavior()->m_variableIdMap.val());

    if (variableIndex != -1) {
        context.getRootBehavior()->m_variableValueSet->m_wordVariableValues[variableIndex].m_value =
            static_cast<bool>(value);
    }
}
}   // namespace f4m_141a79110
