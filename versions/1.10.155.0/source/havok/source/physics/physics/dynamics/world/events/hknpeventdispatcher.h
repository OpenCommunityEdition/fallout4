#pragma once
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/blockstream/hkblockstream.h"
#include "havok/source/common/base/container/commandstream/hkcommandstream.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hksignalslots.hxx"
#include "havok/source/physics/physics/dynamics/world/events/hknpeventtype.h"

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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpBodyId getThisBody(const hknpBinaryBodyEvent & event) const;
    hknpBodyId getOtherBody(const hknpBinaryBodyEvent & event) const;
    hknpBodyId getBodyA(const hknpBinaryBodyEvent & event) const;
    hknpBodyId getBodyB(const hknpBinaryBodyEvent & event) const;
    hknpWorld * m_world;  // 0x0
    hknpSolverData * m_solverData;  // 0x8
    hkBlockStream<hkCommand>::Writer * m_commandWriter;  // 0x10
    hknpSimulationThreadContext * m_simulationThreadContext;  // 0x18
    unsigned int m_bodiesAreReversed;  // 0x20
};

struct hknpEventSignal : public hkSignal2<const hknpEventHandlerInput &, const hknpEvent &> {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpEventSignal(const hknpEventSignal &);
    hknpEventSignal();
};

class hknpEventDispatcher : public hkSecondaryCommandDispatcher {
public:
    struct Entry {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        void execEntry(const hknpEventHandlerInput &, const hknpEvent &);
        unsigned short m_nextEntry;  // 0x0
        hkEnum<hknpEventType::Enum, unsigned short> m_eventType;  // 0x2
        hknpEventSignal m_signal;  // 0x8
    };
    typedef unsigned short EntryIdx;
    virtual void flushRemainingEvents();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpEventDispatcher(hknpWorld *);
    hknpEventSignal & getSignal(hknpEventType::Enum, hknpBodyId);
    hknpEventSignal & getSignal(hknpEventType::Enum);
    void unsubscribeAllSignals(hknpBodyId);
    void beginDispatch(hknpSolverData *, hknpSimulationThreadContext *);
    void endDispatch();
    virtual void exec(const hkCommand &);
    virtual void print(const hkCommand &, hkOstream &) const;
protected:
    hknpEventDispatcher::Entry * allocateEntry(hknpBodyId);
    void freeEntry(hknpBodyId, hknpEventDispatcher::Entry &);
public:
    hknpWorld * m_world;  // 0x10
    hknpSolverData * m_solverData;  // 0x18
    hkBlockStream<hkCommand>::Writer * m_commandWriter;  // 0x20
    hknpSimulationThreadContext * m_simulationThreadContext;  // 0x28
    unsigned short m_firstFreeElement;  // 0x30
    hkArray<hknpEventDispatcher::Entry, hkContainerHeapAllocator> m_entryPool;  // 0x38
    hkArray<unsigned short, hkContainerHeapAllocator> m_bodyToEntryMap;  // 0x48
};
