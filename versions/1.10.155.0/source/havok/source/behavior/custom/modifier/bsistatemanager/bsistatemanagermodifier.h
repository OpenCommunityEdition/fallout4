#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/behavior/behavior/statemachine/hkbstatelistener.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"
#include "havok/source/common/base/container/array/hkarray.h"

class BSIStateManagerModifier;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkStringPtr;
class hkbBehaviorGraph;
class hkbCharacter;
class hkbContext;
class hkbGenerator;
class hkbNode;
class hkbStateMachine;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class BSIStateManagerModifier : public hkbModifier {
public:
    class BSiStateData {
    public:
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(BSiStateData);
        static const hkClass & staticClass();
        static const hkInternalClassMember Members[0];
        hkbGenerator * m_pStateMachine;  // 0x0
        int m_StateID;  // 0x8
        int m_iStateToSetAs;  // 0xc
    };
    class BSIStateManagerStateListener : public hkbStateListener {
    public:
        HK_DECLARE_CLASS_ALLOCATOR(BSIStateManagerStateListener);
        static const hkClass & staticClass();
        BSIStateManagerStateListener(hkFinishLoadedObjectFlag flag) : hkbStateListener(flag) {}
        BSIStateManagerStateListener() : m_pStateManager(0) {}
        virtual hkbStateListener * clone();
        virtual void onEnterImplementation(const hkbContext &, hkbStateMachine &);
        void SetStateManager(BSIStateManagerModifier &);
        static const hkInternalClassMember Members[0];
    protected:
        BSIStateManagerModifier * m_pStateManager;  // 0x10
    };
    HK_DECLARE_CLASS_ALLOCATOR(BSIStateManagerModifier);
    static const hkClass & staticClass();
protected:
    BSIStateManagerModifier(const BSIStateManagerModifier &);
public:
    BSIStateManagerModifier(hkFinishLoadedObjectFlag flag) : hkbModifier(flag), m_stateData(flag), m_myStateListener(flag) {}
    BSIStateManagerModifier();
    virtual ~BSIStateManagerModifier();
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    hkbStateListener * QStateListener();
protected:
    void OnStateEntry(const hkbContext &, hkbStateMachine &);
public:
    static const hkInternalClassMember Members[0];
    int m_iStateVar;  // 0x58
    hkArray<BSIStateManagerModifier::BSiStateData, hkContainerHeapAllocator> m_stateData;  // 0x60
protected:
    BSIStateManagerModifier::BSIStateManagerStateListener m_myStateListener;  // 0x70
};
