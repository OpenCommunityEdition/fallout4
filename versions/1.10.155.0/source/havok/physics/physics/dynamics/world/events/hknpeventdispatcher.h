#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/blockstream/hkblockstream.h"
#include "havok/common/base/container/commandstream/hkcommandstream.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hksignalslots.hxx"
#include "havok/physics/physics/dynamics/world/events/hknpeventtype.h"

class hkCommand;
class hkOstream;
class hknpSimulationThreadContext;
class hknpSolverData;
class hknpWorld;
struct hkContainerHeapAllocator;
struct hknpBinaryBodyEvent;
struct hknpBodyId;
struct hknpEvent;
struct hknpEventHandlerInput;
struct hknpEventSignal;

struct hknpEventHandlerInput {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpEventHandlerInput);
    hknpBodyId getThisBody(const hknpBinaryBodyEvent &event) const;
    hknpBodyId getOtherBody(const hknpBinaryBodyEvent &event) const;
    hknpBodyId getBodyA(const hknpBinaryBodyEvent &event) const;
    hknpBodyId getBodyB(const hknpBinaryBodyEvent &event) const;
    hknpWorld *m_world;
    hknpSolverData *m_solverData;
    hkBlockStream<hkCommand>::Writer *m_commandWriter;
    hknpSimulationThreadContext *m_simulationThreadContext;
    unsigned int m_bodiesAreReversed;
};

struct hknpEventSignal : public hkSignal2<const hknpEventHandlerInput &, const hknpEvent &> {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpEventSignal);
    hknpEventSignal(const hknpEventSignal &);
    hknpEventSignal();
};

class hknpEventDispatcher : public hkSecondaryCommandDispatcher {
public:
    struct Entry {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Entry);
        void execEntry(const hknpEventHandlerInput &, const hknpEvent &);
        unsigned short m_nextEntry;
        hkEnum<hknpEventType::Enum, unsigned short> m_eventType;
        hknpEventSignal m_signal;
    };
    typedef unsigned short EntryIdx;
    virtual void flushRemainingEvents() {}
    HK_DECLARE_CLASS_ALLOCATOR(hknpEventDispatcher);
    hknpEventDispatcher(hknpWorld *);
    hknpEventSignal &getSignal(hknpEventType::Enum, hknpBodyId);
    hknpEventSignal &getSignal(hknpEventType::Enum);
    void unsubscribeAllSignals(hknpBodyId);
    void beginDispatch(hknpSolverData *solverData, hknpSimulationThreadContext *simulationThreadContext) {
        m_solverData = solverData;
        m_simulationThreadContext = simulationThreadContext;
    }
    void endDispatch() {
        m_solverData = 0;
        m_simulationThreadContext = 0;
    }
    virtual void exec(const hkCommand &);
    virtual void print(const hkCommand &, hkOstream &) const;
protected:
    Entry *allocateEntry(hknpBodyId);
    void freeEntry(hknpBodyId, Entry &);
public:
    hknpWorld *m_world;
    hknpSolverData *m_solverData;
    hkBlockStream<hkCommand>::Writer *m_commandWriter;
    hknpSimulationThreadContext *m_simulationThreadContext;
    unsigned short m_firstFreeElement;
    hkArray<Entry, hkContainerHeapAllocator> m_entryPool;
    hkArray<unsigned short, hkContainerHeapAllocator> m_bodyToEntryMap;
};
