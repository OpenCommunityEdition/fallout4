#pragma once
#include "havok/behavior/behavior/utils/hkbcustomidselector.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/event/hkbevent.h"
#include "havok/source/behavior/behavior/generator/hkbgenerator.h"
#include "havok/source/behavior/behavior/node/hkbbindable.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkbBindableCollector;
class hkbCharacter;
class hkbCondition;
class hkbContext;
class hkbCustomIdSelector;
class hkbEventPayload;
class hkbEventProperty;
class hkbGeneratorOutput;
class hkbGeneratorSyncInfo;
class hkbNodeInternalStateInfo;
class hkbStateListener;
class hkbStateMachine;
class hkbSymbolIdMap;
class hkbTransitionEffect;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
template <class T, class U, class V> class hkPointerMap;
template <class T> class hkLocalArray;

class hkbStateMachine : public hkbGenerator {
public:
    enum StateMachineSelfTransitionMode {
        SELF_TRANSITION_MODE_NO_TRANSITION,
        SELF_TRANSITION_MODE_TRANSITION_TO_START_STATE,
        SELF_TRANSITION_MODE_FORCE_TRANSITION_TO_START_STATE,
    };
    struct TimeInterval {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(TimeInterval);
        static const hkClass & staticClass();
        bool operator==(const hkbStateMachine::TimeInterval &);
        static const hkInternalClassMember Members[0];
        int m_enterEventId;  // 0x0
        int m_exitEventId;  // 0x4
        float m_enterTime;  // 0x8
        float m_exitTime;  // 0xc
    };
    class TransitionInfo {
    public:
        enum TransitionFlags {
            FLAG_USE_TRIGGER_INTERVAL = 1,
            FLAG_USE_INITIATE_INTERVAL,
            FLAG_UNINTERRUPTIBLE_WHILE_PLAYING = 4,
            FLAG_UNINTERRUPTIBLE_WHILE_DELAYED = 8,
            FLAG_DELAY_STATE_CHANGE = 16,
            FLAG_DISABLED = 32,
            FLAG_DISALLOW_RETURN_TO_PREVIOUS_STATE = 64,
            FLAG_DISALLOW_RANDOM_TRANSITION = 128,
            FLAG_DISABLE_CONDITION = 256,
            FLAG_ALLOW_SELF_TRANSITION_BY_TRANSITION_FROM_ANY_STATE = 512,
            FLAG_IS_GLOBAL_WILDCARD = 0x400,
            FLAG_IS_LOCAL_WILDCARD = 0x800,
            FLAG_FROM_NESTED_STATE_ID_IS_VALID = 0x1000,
            FLAG_TO_NESTED_STATE_ID_IS_VALID = 0x2000,
            FLAG_ABUT_AT_END_OF_FROM_GENERATOR = 0x4000,
        };
        enum InternalFlagBits {
            FLAG_INTERNAL_IN_TRIGGER_INTERVAL = 1,
            FLAG_INTERNAL_IN_INITIATE_INTERVAL,
        };
        typedef unsigned char InternalFlags;
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(TransitionInfo);
        static const hkClass & staticClass();

        TransitionInfo(int eventId, int toStateId, hkbTransitionEffect *transition, hkbCondition *condition)
            : m_transition(transition), m_condition(condition), m_eventId(eventId), m_toStateId(toStateId), m_fromNestedStateId(0),
              m_toNestedStateId(0), m_priority(0), m_flags(static_cast<hkbStateMachine::TransitionInfo::TransitionFlags>(0)) {}

        TransitionInfo();
        bool operator==(const hkbStateMachine::TransitionInfo &);
        bool isInitiateIntervalTimeBounded() const {
            return (m_flags.get() & 2) != 0 && m_initiateInterval.m_enterEventId == -1 && m_initiateInterval.m_exitEventId == -1;
        }
        bool isTriggerIntervalTimeBounded() const {
            return (m_flags.get() & 1) != 0 && m_triggerInterval.m_enterEventId == -1 && m_triggerInterval.m_exitEventId == -1;
        }
        static const hkInternalClassMember Members[0];
        hkbStateMachine::TimeInterval m_triggerInterval;  // 0x0
        hkbStateMachine::TimeInterval m_initiateInterval;  // 0x10
        hkbTransitionEffect * m_transition;  // 0x20
        hkbCondition * m_condition;  // 0x28
        int m_eventId;  // 0x30
        int m_toStateId;  // 0x34
        int m_fromNestedStateId;  // 0x38
        int m_toNestedStateId;  // 0x3c
        short m_priority;  // 0x40
        hkFlags<hkbStateMachine::TransitionInfo::TransitionFlags, short> m_flags;  // 0x42
    };
    struct TransitionInfoReference {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(TransitionInfoReference);
        static const hkClass & staticClass();
        TransitionInfoReference(hkFinishLoadedObjectFlag flag) {}
        TransitionInfoReference() : m_fromStateIndex(-2), m_transitionIndex(-1), m_stateMachineId(-1) {}
        bool isValid() const { return m_transitionIndex >= 0; }
        void clear() {
            m_fromStateIndex = -2;
            m_transitionIndex = -1;
            m_stateMachineId = -1;
        }
        static const hkInternalClassMember Members[0];
        static const short WILDCARD_STATE_INDEX;
        static const short SAME_STATE_MACHINE_ID;
        short m_fromStateIndex;  // 0x0
        short m_transitionIndex;  // 0x2
        short m_stateMachineId;  // 0x4
    };
    struct ActiveTransitionInfo {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ActiveTransitionInfo);
        static const hkClass & staticClass();
        ActiveTransitionInfo(hkFinishLoadedObjectFlag flag) : m_transitionInfoReference(flag), m_transitionInfoReferenceForTE(flag) {}
        ActiveTransitionInfo() : m_transitionEffectInternalStateInfo(0) {}
        ~ActiveTransitionInfo();
        static const hkInternalClassMember Members[0];
        hkbTransitionEffect * m_transitionEffect;  // 0x0
        hkbNodeInternalStateInfo * m_transitionEffectInternalStateInfo;  // 0x8
        hkbStateMachine::TransitionInfoReference m_transitionInfoReference;  // 0x10
        hkbStateMachine::TransitionInfoReference m_transitionInfoReferenceForTE;  // 0x16
        int m_fromStateId;  // 0x1c
        int m_toStateId;  // 0x20
        hkBool m_isReturnToPreviousState;  // 0x24
    };
    struct ProspectiveTransitionInfo {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ProspectiveTransitionInfo);
        static const hkClass & staticClass();
        ProspectiveTransitionInfo(hkFinishLoadedObjectFlag flag) : m_transitionInfoReference(flag), m_transitionInfoReferenceForTE(flag) {}
        ProspectiveTransitionInfo() {}
        void clear() {
            m_transitionInfoReference.m_fromStateIndex = -2;
            m_transitionInfoReference.m_transitionIndex = -1;
            m_transitionInfoReference.m_stateMachineId = -1;
            m_transitionInfoReferenceForTE.m_fromStateIndex = -2;
            m_transitionInfoReferenceForTE.m_transitionIndex = -1;
            m_transitionInfoReferenceForTE.m_stateMachineId = -1;
        }
        static const hkInternalClassMember Members[0];
        hkbStateMachine::TransitionInfoReference m_transitionInfoReference;  // 0x0
        hkbStateMachine::TransitionInfoReference m_transitionInfoReferenceForTE;  // 0x6
        int m_toStateId;  // 0xc
    };
    class TransitionInfoArray : public hkReferencedObject {
    public:
        HK_DECLARE_CLASS_ALLOCATOR(TransitionInfoArray);
        static const hkClass & staticClass();
        TransitionInfoArray(hkFinishLoadedObjectFlag flag);
        TransitionInfoArray();
        bool hasEventlessTransitions() const;
        virtual ~TransitionInfoArray();
        static const hkInternalClassMember Members[0];
        hkArray<hkbStateMachine::TransitionInfo, hkContainerHeapAllocator> m_transitions;  // 0x10
        hkBool m_hasEventlessTransitions;  // 0x20
        hkBool m_hasTimeBoundedTransitions;  // 0x21
    };
    class EventPropertyArray : public hkReferencedObject {
    public:
        HK_DECLARE_CLASS_ALLOCATOR(EventPropertyArray);
        static const hkClass & staticClass();
        EventPropertyArray(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag), m_events(flag) {}
        EventPropertyArray() {}
        static const hkInternalClassMember Members[0];
        hkArray<hkbEventProperty, hkContainerHeapAllocator> m_events;  // 0x10
    };
    class StateInfo : public hkbBindable {
    public:
        HK_DECLARE_CLASS_ALLOCATOR(StateInfo);
        static const hkClass & staticClass();

        StateInfo(hkFinishLoadedObjectFlag flag)
            : hkbBindable(flag), m_listeners(flag), m_enterNotifyEvents(flag), m_exitNotifyEvents(flag), m_transitions(flag),
              m_generator(flag), m_name(flag) {}

        StateInfo(int, hkbGenerator *, const char *);
    private:
        StateInfo(const hkbStateMachine::StateInfo &, const hkLocalArray<hkbStateListener *> &);
    public:
        StateInfo();
        virtual ~StateInfo();
        void setGenerator(hkbGenerator *);
        hkbGenerator * getGenerator() const { return m_generator; }
        int getNumTransitions() const { return !m_transitions ? 0 : m_transitions->m_transitions.getSize(); }
        hkbStateMachine::TransitionInfo & getTransitionInfo(int index) const { return m_transitions->m_transitions.begin()[index]; }
        hkbStateMachine::TransitionInfoArray * getTransitions() const { return m_transitions; }
        int getStateId() const { return m_stateId; }
        void addListener(hkbStateListener *);
        void removeListener(hkbStateListener *);
        void addEnterNotifyEvent(int, hkbEventPayload *);
        void addExitNotifyEvent(int, hkbEventPayload *);
        void onUpdate(const hkbContext &, float, hkbStateMachine &);
        void onEnter(const hkbContext &, hkbStateMachine &);
        void onExit(const hkbContext &, hkbStateMachine &);
        static const hkInternalClassMember Members[0];
        hkArray<hkbStateListener *, hkContainerHeapAllocator> m_listeners;  // 0x30
        hkRefPtr<hkbStateMachine::EventPropertyArray> m_enterNotifyEvents;  // 0x40
        hkRefPtr<hkbStateMachine::EventPropertyArray> m_exitNotifyEvents;  // 0x48
    private:
        hkRefPtr<hkbStateMachine::TransitionInfoArray> m_transitions;  // 0x50
        hkRefPtr<hkbGenerator> m_generator;  // 0x58
    public:
        hkStringPtr m_name;  // 0x60
    private:
        int m_stateId;  // 0x68
    public:
        float m_probability;  // 0x6c
        hkBool m_enable;  // 0x70
    private:
        hkBool m_hasEventlessTransitions;  // 0x71
    };
    enum StartStateMode {
        START_STATE_MODE_DEFAULT,
        START_STATE_MODE_SYNC,
        START_STATE_MODE_RANDOM,
        START_STATE_MODE_CHOOSER,
    };
    struct NestedStateMachineData {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(NestedStateMachineData);
        static const hkClass & staticClass();
        static const hkInternalClassMember Members[0];
        hkbStateMachine * m_nestedStateMachine;  // 0x0
        hkbSymbolIdMap * m_eventIdMap;  // 0x8
    };
    struct DelayedTransitionInfo {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(DelayedTransitionInfo);
        static const hkClass & staticClass();
        DelayedTransitionInfo(hkFinishLoadedObjectFlag flag) : m_delayedTransition(flag) {}
        DelayedTransitionInfo() {}
        static const hkInternalClassMember Members[0];
        hkbStateMachine::ProspectiveTransitionInfo m_delayedTransition;  // 0x0
        float m_timeDelayed;  // 0x10
        hkBool m_isDelayedTransitionReturnToPreviousState;  // 0x14
        hkBool m_wasInAbutRangeLastFrame;  // 0x15
    };
    typedef hkPointerMap<int, int, hkContainerHeapAllocator> StateIdToIndexMap;
    HK_DECLARE_CLASS_ALLOCATOR(hkbStateMachine);
    static const hkClass & staticClass();

    hkbStateMachine(hkFinishLoadedObjectFlag flag);

protected:
    hkbStateMachine(const hkbStateMachine &, hkbBehaviorGraph &);
public:
    hkbStateMachine();
    virtual ~hkbStateMachine();
    virtual void collectBindables(hkbBindableCollector &);
    virtual void activate(const hkbContext &);
    virtual void update(const hkbContext &, float);
    virtual void handleEvent(const hkbContext &, const hkbEvent);
    virtual void deactivate(const hkbContext &);
    virtual int getMaxNumChildren(int);
    virtual void getChildren(int, hkbNode::ChildrenInfo &);
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void getInternalStateUser(const hkbBehaviorGraph &, hkReferencedObject &) const;
    virtual void setInternalStateUser(const hkbContext &, const hkReferencedObject &, hkPointerMap<short, const hkbNodeInternalStateInfo *, hkContainerHeapAllocator> &);
    virtual void getActiveEvents(hkPointerMap<int, bool, hkContainerHeapAllocator> &) const;
    virtual void getActiveVariablesSpecial(hkPointerMap<int, bool, hkContainerHeapAllocator> &) const;
    virtual void generate(const hkbContext &, const hkbGeneratorOutput **, hkbGeneratorOutput &, float) const;
    virtual bool canRecycleOutput() const;
    virtual void updateSync(const hkbContext &);
    virtual void startEcho(float);
    hkbStateMachine::TransitionInfo * getTransitionInfo(const hkbBehaviorGraph &, const hkbStateMachine::TransitionInfoReference &) const;
    hkbTransitionEffect * createTransitionEffect(const hkbContext &, const hkbStateMachine::TransitionInfoReference &) const;
    const unsigned char *getInternalFlags(const hkbStateMachine::TransitionInfoReference &arTransitionInfoReference) const {
        if (arTransitionInfoReference.m_fromStateIndex == -1)
            return &m_wildcardTransitionFlags[arTransitionInfoReference.m_transitionIndex];
        return &m_transitionFlags[arTransitionInfoReference.m_transitionIndex];
    }
    void addState(int, hkbGenerator *, const char *);
    void removeState(int);
    void setState(int, const hkbContext &, bool, bool, bool);
    hkbStateMachine::TransitionInfo * addTransition(int, int, int, hkbTransitionEffect *, hkbCondition *);
    hkbStateMachine::TransitionInfo * addTransitionFromAnyState(int, int, hkbTransitionEffect *, hkbCondition *);
    void removeTransition(int, int, int, bool);
    void removeTransitionFromAnyState(int, int, bool);
    int getNumStates() const { return m_states.getSize(); }
    int getCurrentStateId(bool roundUp) const;
    int getCurrentStateId() const { return m_currentStateId; }
    const hkbStateMachine::StateInfo & getStateInfoByIndex(int stateIndex) const { return *m_states.begin()[stateIndex]; }
    hkbStateMachine::StateInfo & getStateInfoByIndex(int stateIndex) { return *m_states.begin()[stateIndex]; }
    const hkbStateMachine::StateInfo & getStateInfoById(int stateId) const { return *m_states[getStateIndex(stateId)]; }
    hkbStateMachine::StateInfo & getStateInfoById(int stateId) { return *m_states[getStateIndex(stateId)]; }
    bool isInTransition() const { return m_activeTransitions.getSize() > 0; }
    hkArray<hkbStateMachine::TransitionInfo, hkContainerHeapAllocator> * getTransitionsFromAnyState() const {
        if (!m_wildcardTransitions)
            return 0;
        return &m_wildcardTransitions->m_transitions;
    }
    bool isActive() { return m_isActive; }
    const hkbStateMachine::ActiveTransitionInfo * getCurrentTransitionInfo() const;
    const hkArray<hkbStateMachine::ActiveTransitionInfo, hkContainerHeapAllocator> & getActiveTransitionInfo() {
        return m_activeTransitions;
    }
    int getUnusedStateId() const;
    void changeStateId(int, int);
    int getStateIndex(int) const;
    void beginGlobalTransition(const hkbContext &, hkbStateMachine::ProspectiveTransitionInfo &);
    void setNextStartStateIndexOverride(int value) { m_nextStartStateIndexOverride = value; }
private:
    bool isReturnToPreviousStateTransition(hkbStateMachine::TransitionInfo &arTransitionInfo, int aiValue) {
        return aiValue != -1 && aiValue == m_returnToPreviousStateEventId && arTransitionInfo.m_toStateId == m_previousStateId &&
            m_previousStateId != m_currentStateId && (arTransitionInfo.m_flags.get() & 0x40) == 0;
    }
    bool isThereNextClosestStateId(const int, int, int &);
    bool shouldTransition(const hkbStateMachine *, hkbStateMachine::TransitionInfo &, int, int, bool, bool, bool, bool, const hkbContext &);
    bool canTransition(const hkbBehaviorGraph &) const;
    void findValidTransitions(const hkbStateMachine *, int, int, int, bool, bool, const hkbContext &, hkArray<hkbStateMachine::TransitionInfoReference, hkContainerHeapAllocator> &);
    void findValidTransitions(const hkbStateMachine *, short, int, int, bool, bool, bool, const hkbContext &, hkArray<hkbStateMachine::TransitionInfoReference, hkContainerHeapAllocator> &);
    void findBestTransitions(const hkbBehaviorGraph &, int, int, int, bool, bool, hkbSymbolIdMap *, const hkbContext &, hkArray<hkbStateMachine::ProspectiveTransitionInfo, hkContainerHeapAllocator> &);
    void findBestTransitions(const hkbStateMachine *, short, int, int, bool, bool, bool, const hkbContext &, hkArray<hkbStateMachine::TransitionInfoReference, hkContainerHeapAllocator> &);
    void requestTransitions(const hkbContext &, hkArray<hkbStateMachine::ProspectiveTransitionInfo, hkContainerHeapAllocator> &, int, bool, bool, bool);
    void beginTransition(const hkbContext &, hkbStateMachine::ProspectiveTransitionInfo &, bool, bool);
    void endTransition(int, const hkbContext &, bool);
    void processEvent(const hkbContext &, int);
    void updateTransitions(const hkbContext &, int, bool);
    static void removeTransitionsToState(int, hkbStateMachine::TransitionInfoArray *);
    void removeTransitionsToState(int);
    void setStateInternal(int, bool, const hkbContext &, bool);
    hkbStateMachine::TransitionInfo * addTransitionInternal(int, int, hkbTransitionEffect *, hkbCondition *, hkArray<hkbStateMachine::TransitionInfo, hkContainerHeapAllocator> &);
    void removeTransitionInternal(int, int, bool, hkArray<hkbStateMachine::TransitionInfo, hkContainerHeapAllocator> &);
    static void initTransitionInterval(const hkbStateMachine::TimeInterval &arTimeInterval, unsigned char aucValue, unsigned char &arValue) {
        arValue &= ~aucValue;
        if (arTimeInterval.m_enterEventId == -1 && (arTimeInterval.m_exitEventId != -1 || 0.0f >= arTimeInterval.m_enterTime))
            arValue |= aucValue;
    }
    void initTransitionIntervals(const hkbStateMachine::TransitionInfoArray *, hkArray<unsigned char, hkContainerHeapAllocator> &);
    static unsigned char initTransitionIntervals(const hkbStateMachine::TransitionInfo &);
    void updateTransitionIntervalForTime(float afValue, const hkbStateMachine::TimeInterval &arTimeInterval, unsigned char aucValue, unsigned char &arValue) {
        if (m_timeInState + afValue >= arTimeInterval.m_enterTime &&
            (arTimeInterval.m_exitTime <= 0.0f || m_timeInState <= arTimeInterval.m_exitTime))
            arValue |= aucValue;
        else
            arValue &= ~aucValue;
    }
    void updateTransitionIntervalsForTime(float);
    void updateTransitionIntervalsForTime(float, const hkbStateMachine::TransitionInfoArray *, hkArray<unsigned char, hkContainerHeapAllocator> &);
    void updateTransitionIntervalsForTime(float, const hkbStateMachine::TransitionInfo &, unsigned char &);
    void updateTransitionIntervalForEvent(int, const hkbStateMachine::TimeInterval &, unsigned char, unsigned char &);
    void updateTransitionIntervalsForEvent(int);
    void updateTransitionIntervalsForEvent(int, const hkbStateMachine::TransitionInfo &, unsigned char &);
    void updateTransitionIntervalsForEvent(int, const hkbStateMachine::TransitionInfoArray *, hkArray<unsigned char, hkContainerHeapAllocator> &);
    void updateActiveTransitions(const hkbContext &);
    void setSyncVariable(const hkbContext &, int);
    const hkbBehaviorGraph::StateMachineInfo * getNestedStateMachineInfo(const hkbBehaviorGraph &, int);
    void setCurrentStateID(int);
    hkbStateMachine * getNestedStateMachineTemplate(const hkbBehaviorGraph &, int);
    bool isCurrentNestedStateId(const hkbStateMachine *apHkbStateMachine, int aiValue) {
        return apHkbStateMachine && aiValue == apHkbStateMachine->m_currentStateId;
    }
    const hkbGenerator * getCurrentActiveChild() const;
    bool allowDelayedAbuttedTransition(const hkbBehaviorGraph &, float);
    bool isTransitionInAbutmentRange(const hkbGeneratorSyncInfo &, hkbTransitionEffect *) const;
    int getStartStateId(const hkbContext &);
    int getRandomState(const int * const, int, const hkbBehaviorGraph &);
    void finish();
    static void insertActiveEvents(const hkbStateMachine::TransitionInfoArray *, hkPointerMap<int, bool, hkContainerHeapAllocator> &);
    static void computeNestedStateMachine(hkbGenerator *, hkbStateMachine::NestedStateMachineData &);
public:
    virtual hkReferencedObject * createInternalState();
    virtual void getInternalState(hkReferencedObject &) const;
    virtual void setInternalState(const hkReferencedObject &);
    hkbStateMachine * getNestedStateMachine(const hkbBehaviorGraph &, int);
    void sendCurrentStateOnEnter(const hkbContext &);
    void sendCurrentStateOnExit(const hkbContext &);
    void publicFindBestTransitions(const hkbBehaviorGraph & behavior, int eventId, int fromStateId, int toStateId, bool arg4, bool arg5, hkbSymbolIdMap * eventIdMap, const hkbContext & context, hkArray<hkbStateMachine::ProspectiveTransitionInfo, hkContainerHeapAllocator> & transitions) {
        findBestTransitions(behavior, eventId, fromStateId, toStateId, arg4, arg5, eventIdMap, context, transitions);
    }
    void publicEndTransitions(const hkbContext & context) { endTransition(m_activeTransitions.getSize() - 1, context, false); }
    void publicBeginTransition(const hkbContext & context, hkbStateMachine::ProspectiveTransitionInfo & transition, int) {
        beginTransition(context, transition, false, false);
    }
    bool QEchoNextUpdate() const { return m_echoNextUpdate; }
    void setEchoNextUpdate(hkBool echoNextUpdate) { m_echoNextUpdate = echoNextUpdate; }
    const hkArray<unsigned char, hkContainerHeapAllocator> & getTransitionFlags() const { return m_transitionFlags; }
    const hkArray<unsigned char, hkContainerHeapAllocator> & getWildcardTransitionFlags() const { return m_wildcardTransitionFlags; }
    hkArray<unsigned char, hkContainerHeapAllocator> & accessTransitionFlags() { return m_transitionFlags; }
    hkArray<unsigned char, hkContainerHeapAllocator> & accessWildcardTransitionFlags() { return m_wildcardTransitionFlags; }
    int publicGetStartStateId(const hkbContext & context) { return getStartStateId(context); }
    static const hkInternalClassMember Members[0];
    hkbEvent m_eventToSendWhenStateOrTransitionChanges;  // 0x88
    hkRefPtr<hkbCustomIdSelector> m_startStateIdSelector;  // 0xa0
    int m_startStateId;  // 0xa8
    int m_returnToPreviousStateEventId;  // 0xac
    int m_randomTransitionEventId;  // 0xb0
    int m_transitionToNextHigherStateEventId;  // 0xb4
    int m_transitionToNextLowerStateEventId;  // 0xb8
    int m_syncVariableIndex;  // 0xbc
    int m_currentStateId;  // 0xc0
    hkBool m_wrapAroundStateId;  // 0xc4
    signed char m_maxSimultaneousTransitions;  // 0xc5
    hkEnum<hkbStateMachine::StartStateMode, signed char> m_startStateMode;  // 0xc6
    hkEnum<hkbStateMachine::StateMachineSelfTransitionMode, signed char> m_selfTransitionMode;  // 0xc7
    hkBool m_isActive;  // 0xc8
private:
    hkArray<hkbStateMachine::StateInfo *, hkContainerHeapAllocator> m_states;  // 0xd0
    hkbStateMachine::TransitionInfoArray * m_wildcardTransitions;  // 0xe0
    hkPointerMap<int, int, hkContainerHeapAllocator> * m_stateIdToIndexMap;  // 0xe8
protected:
    hkArray<hkbStateMachine::ActiveTransitionInfo, hkContainerHeapAllocator> m_activeTransitions;  // 0xf0
    hkArray<unsigned char, hkContainerHeapAllocator> m_transitionFlags;  // 0x100
    hkArray<unsigned char, hkContainerHeapAllocator> m_wildcardTransitionFlags;  // 0x110
    hkArray<hkbStateMachine::DelayedTransitionInfo, hkContainerHeapAllocator> m_delayedTransitions;  // 0x120
    float m_timeInState;  // 0x130
    float m_lastLocalTime;  // 0x134
    int m_previousStateId;  // 0x138
    int m_nextStartStateIndexOverride;  // 0x13c
    hkBool m_stateOrTransitionChanged;  // 0x140
    hkBool m_echoNextUpdate;  // 0x141
    hkBool m_hasEventlessWildcardTransitions;  // 0x142
#if HK_SOURCE_STATE != 1  // not in the older sources
    unsigned short m_sCurrentStateIndexAndEntered;  // 0x144
#endif
};
