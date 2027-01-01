#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/statemachine/hkbstatemachine.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkbStateMachineInternalState : public hkReferencedObject {
public:
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkbStateMachineInternalState(hkFinishLoadedObjectFlag);
    hkbStateMachineInternalState();
    static const hkInternalClassMember Members[0];
    hkArray<hkbStateMachine::ActiveTransitionInfo, hkContainerHeapAllocator> m_activeTransitions;  // 0x10
    hkArray<unsigned char, hkContainerHeapAllocator> m_transitionFlags;  // 0x20
    hkArray<unsigned char, hkContainerHeapAllocator> m_wildcardTransitionFlags;  // 0x30
    hkArray<hkbStateMachine::DelayedTransitionInfo, hkContainerHeapAllocator> m_delayedTransitions;  // 0x40
    float m_timeInState;  // 0x50
    float m_lastLocalTime;  // 0x54
    int m_currentStateId;  // 0x58
    int m_previousStateId;  // 0x5c
    int m_nextStartStateIndexOverride;  // 0x60
    hkBool m_stateOrTransitionChanged;  // 0x64
    hkBool m_echoNextUpdate;  // 0x65
    hkBool m_hasEventlessWildcardTransitions;  // 0x66
};
