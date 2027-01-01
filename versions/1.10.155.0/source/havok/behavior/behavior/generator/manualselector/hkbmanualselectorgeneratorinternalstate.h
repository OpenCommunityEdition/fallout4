#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/behavior/behavior/statemachine/hkbstatemachine.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkbManualSelectorGeneratorInternalState : public hkReferencedObject {
public:
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkbManualSelectorGeneratorInternalState(hkFinishLoadedObjectFlag);
    hkbManualSelectorGeneratorInternalState();
    static const hkInternalClassMember Members[0];
    short m_currentGeneratorIndex;  // 0x10
    short m_generatorIndexAtActivate;  // 0x12
    hkArray<hkbStateMachine::ActiveTransitionInfo, hkContainerHeapAllocator> m_activeTransitions;  // 0x18
};
