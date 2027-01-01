#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <new>

// @f4 0x1419a34b0
// hkbStateMachine::createInternalState   hkbstatemachineinternalstate.cpp:16
namespace f4m_1419a34c0 {
// src: PC_PDB_2019 0x1419a34c0

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
};

struct hkMemoryRouter
{
    unsigned char m_pad[0x58];
    hkMemoryAllocator* m_heap;

    static hkMemoryRouter& getInstance()
    {
        return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    }

    hkMemoryAllocator& heap()
    {
        return *m_heap;
    }
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject();
};

class hkReferencedObject : public hkBaseObject
{
public:
    unsigned int m_memSizeAndRefCount;

    hkReferencedObject() : m_memSizeAndRefCount(0xffff0001u) {}
    virtual ~hkReferencedObject();

    static void* operator new(size_t nbytes)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
    }
};

template <typename T>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(static_cast<int>(0x80000000u)) {}
};

class hkbStateMachineInternalState : public hkReferencedObject
{
public:
    hkArray<unsigned char> m_transitionFlags;
    hkArray<unsigned char> m_wildcardTransitionFlags;
    hkArray<unsigned char> m_delayedTransitions;
    hkArray<unsigned char> m_activeTransitions;
    unsigned char m_pad[0x68 - 0x50];

    hkbStateMachineInternalState() {}
    virtual ~hkbStateMachineInternalState();
};

class hkbNode : public hkReferencedObject
{
};

class hkbGenerator : public hkbNode
{
};

class hkbStateMachine : public hkbGenerator
{
public:
    virtual hkReferencedObject* createInternalState();
};

hkReferencedObject* hkbStateMachine::createInternalState()
{
    return new hkbStateMachineInternalState();
}
}   // namespace f4m_1419a34c0

// @f4 0x1419a3540
// hkbStateMachine::getInternalState   hkbstatemachineinternalstate.cpp:21
namespace f4m_1419a3550 {
class hkbEventPayload;
class hkbNode;
class hkbNodeInternalStateInfo;
class hkbStateChooser;
class hkbTransitionEffect;

class hkbEventBase
{
    int m_id;
    hkbEventPayload* m_payload;
};

class hkbEvent : public hkbEventBase
{
    const hkbNode* m_sender;
};

class hkbGenerator : public hkReferencedObject
{
    // Inherited node and generator data is not used by state capture.
    hkUint8 m_generatorData[0x78];
};

class hkbStateMachine : public hkbGenerator
{
public:
    struct TransitionInfoReference
    {
        hkInt16 m_fromStateIndex;
        hkInt16 m_transitionIndex;
        hkInt16 m_stateMachineId;
    };

    struct ActiveTransitionInfo
    {
        ~ActiveTransitionInfo();

        hkbTransitionEffect* m_transitionEffect;
        hkbNodeInternalStateInfo* m_transitionEffectInternalStateInfo;
        TransitionInfoReference m_transitionInfoReference;
        TransitionInfoReference m_transitionInfoReferenceForTE;
        int m_fromStateId;
        int m_toStateId;
        hkBool m_isReturnToPreviousState;
    };

    struct ProspectiveTransitionInfo
    {
        TransitionInfoReference m_transitionInfoReference;
        TransitionInfoReference m_transitionInfoReferenceForTE;
        int m_toStateId;
    };

    struct DelayedTransitionInfo
    {
        ProspectiveTransitionInfo m_delayedTransition;
        hkReal m_timeDelayed;
        hkBool m_isDelayedTransitionReturnToPreviousState;
        hkBool m_wasInAbutRangeLastFrame;
    };

    virtual ~hkbStateMachine();
    virtual void getInternalState(hkReferencedObject& stateOut) const;

private:
    class StateInfo;
    class TransitionInfoArray;

    hkbEvent m_eventToSendWhenStateOrTransitionChanges;
    hkbStateChooser* m_startStateIdSelector;
    int m_startStateId;
    int m_returnToPreviousStateEventId;
    int m_randomTransitionEventId;
    int m_transitionToNextHigherStateEventId;
    int m_transitionToNextLowerStateEventId;
    int m_syncVariableIndex;
    int m_currentStateId;
    hkBool m_wrapAroundStateId;
    hkInt8 m_maxSimultaneousTransitions;
    hkInt8 m_startStateMode;
    hkInt8 m_selfTransitionMode;
    hkBool m_isActive;
    hkArray<StateInfo*> m_states;
    TransitionInfoArray* m_wildcardTransitions;
    hkPointerMap<int, int>* m_stateIdToIndexMap;
    hkArray<ActiveTransitionInfo> m_activeTransitions;
    hkArray<hkUint8> m_transitionFlags;
    hkArray<hkUint8> m_wildcardTransitionFlags;
    hkArray<DelayedTransitionInfo> m_delayedTransitions;
    hkReal m_timeInState;
    hkReal m_lastLocalTime;
    int m_previousStateId;
    int m_nextStartStateIndexOverride;
    hkBool m_stateOrTransitionChanged;
    hkBool m_echoNextUpdate;
    hkBool m_hasEventlessWildcardTransitions;
    hkUint16 m_sCurrentStateIndexAndEntered;
};

class hkbStateMachineInternalState : public hkReferencedObject
{
public:
    virtual ~hkbStateMachineInternalState();

    hkArray<hkbStateMachine::ActiveTransitionInfo> m_activeTransitions;
    hkArray<hkUint8> m_transitionFlags;
    hkArray<hkUint8> m_wildcardTransitionFlags;
    hkArray<hkbStateMachine::DelayedTransitionInfo> m_delayedTransitions;
    hkReal m_timeInState;
    hkReal m_lastLocalTime;
    int m_currentStateId;
    int m_previousStateId;
    int m_nextStartStateIndexOverride;
    hkBool m_stateOrTransitionChanged;
    hkBool m_echoNextUpdate;
    hkBool m_hasEventlessWildcardTransitions;
};

static_assert(sizeof(hkbStateMachine::ActiveTransitionInfo) == 0x28, "Active transition layout");
static_assert(sizeof(hkbStateMachine::DelayedTransitionInfo) == 0x18, "Delayed transition layout");
static_assert(sizeof(hkbStateMachine) == 0x148, "State machine layout");
static_assert(sizeof(hkbStateMachineInternalState) == 0x68, "Internal state layout");

// src: shared Havok behavior symbol
void hkbStateMachine::getInternalState(hkReferencedObject& stateOut) const
{
    hkbStateMachineInternalState& state = static_cast<hkbStateMachineInternalState&>(stateOut);
    state.m_activeTransitions = m_activeTransitions;
    state.m_transitionFlags = m_transitionFlags;
    state.m_wildcardTransitionFlags = m_wildcardTransitionFlags;
    state.m_delayedTransitions = m_delayedTransitions;
    state.m_timeInState = m_timeInState;
    state.m_lastLocalTime = m_lastLocalTime;
    state.m_currentStateId = m_currentStateId;
    state.m_previousStateId = m_previousStateId;
    state.m_nextStartStateIndexOverride = m_nextStartStateIndexOverride;
    state.m_stateOrTransitionChanged = m_stateOrTransitionChanged;
    state.m_echoNextUpdate = m_echoNextUpdate;
    state.m_hasEventlessWildcardTransitions = m_hasEventlessWildcardTransitions;
}
}   // namespace f4m_1419a3550

// @f4 0x1419a3910
// hkbStateMachine::setInternalState   hkbstatemachineinternalstate.cpp:41
namespace f4m_1419a3920 {
class hkbNodeInternalStateInfo;
class hkbTransitionEffect;

class hkbStateMachine : public hkReferencedObject
{
public:
    struct TransitionInfoReference
    {
        hkInt16 m_fromStateIndex;
        hkInt16 m_transitionIndex;
        hkInt16 m_stateMachineId;
    };

    struct ActiveTransitionInfo
    {
        ~ActiveTransitionInfo();

        hkbTransitionEffect* m_transitionEffect;
        hkbNodeInternalStateInfo* m_transitionEffectInternalStateInfo;
        TransitionInfoReference m_transitionInfoReference;
        TransitionInfoReference m_transitionInfoReferenceForTE;
        int m_fromStateId;
        int m_toStateId;
        hkBool m_isReturnToPreviousState;
    };

    struct ProspectiveTransitionInfo
    {
        TransitionInfoReference m_transitionInfoReference;
        TransitionInfoReference m_transitionInfoReferenceForTE;
        int m_toStateId;
    };

    struct DelayedTransitionInfo
    {
        ProspectiveTransitionInfo m_delayedTransition;
        hkReal m_timeDelayed;
        hkBool m_isDelayedTransitionReturnToPreviousState;
        hkBool m_wasInAbutRangeLastFrame;
    };

    virtual void setInternalState(const hkReferencedObject& internalState);

private:
    void setCurrentStateID(int stateId);

    // The generator and state-machine configuration precede the runtime state.
    hkUint8 m_generatorAndConfiguration[0xe0];
    hkArray<ActiveTransitionInfo> m_activeTransitions;
    hkArray<hkUint8> m_transitionFlags;
    hkArray<hkUint8> m_wildcardTransitionFlags;
    hkArray<DelayedTransitionInfo> m_delayedTransitions;
    hkReal m_timeInState;
    hkReal m_lastLocalTime;
    int m_previousStateId;
    int m_nextStartStateIndexOverride;
    hkBool m_stateOrTransitionChanged;
    hkBool m_echoNextUpdate;
    hkBool m_hasEventlessWildcardTransitions;
};

class hkbStateMachineInternalState : public hkReferencedObject
{
public:
    hkArray<hkbStateMachine::ActiveTransitionInfo> m_activeTransitions;
    hkArray<hkUint8> m_transitionFlags;
    hkArray<hkUint8> m_wildcardTransitionFlags;
    hkArray<hkbStateMachine::DelayedTransitionInfo> m_delayedTransitions;
    hkReal m_timeInState;
    hkReal m_lastLocalTime;
    int m_currentStateId;
    int m_previousStateId;
    int m_nextStartStateIndexOverride;
    hkBool m_stateOrTransitionChanged;
    hkBool m_echoNextUpdate;
    hkBool m_hasEventlessWildcardTransitions;
};

static_assert(sizeof(hkbStateMachine::ActiveTransitionInfo) == 0x28, "Active transition layout");
static_assert(sizeof(hkbStateMachine::DelayedTransitionInfo) == 0x18, "Delayed transition layout");

// src: PC_PDB_2019 0x1419a3920
void hkbStateMachine::setInternalState(const hkReferencedObject& internalState)
{
    const hkbStateMachineInternalState& state = static_cast<const hkbStateMachineInternalState&>(internalState);
    m_activeTransitions = state.m_activeTransitions;
    m_transitionFlags = state.m_transitionFlags;
    m_wildcardTransitionFlags = state.m_wildcardTransitionFlags;
    m_delayedTransitions = state.m_delayedTransitions;
    m_timeInState = state.m_timeInState;
    m_lastLocalTime = state.m_lastLocalTime;
    setCurrentStateID(state.m_currentStateId);
    m_previousStateId = state.m_previousStateId;
    m_nextStartStateIndexOverride = state.m_nextStartStateIndexOverride;
    m_stateOrTransitionChanged = state.m_stateOrTransitionChanged;
    m_echoNextUpdate = state.m_echoNextUpdate;
    m_hasEventlessWildcardTransitions = state.m_hasEventlessWildcardTransitions;
}
}   // namespace f4m_1419a3920

// @f4 0x1419a42d0
// hkbStateMachineInternalState::`scalar deleting destructor'
namespace f4m_1419a42e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbStateMachineInternalState_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_1419a42e0(hkObj* self, uint32_t flags) {
    hkbStateMachineInternalState_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x68 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1419a42e0
