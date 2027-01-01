#pragma once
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
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        static const hkInternalClassMember Members[0];
        hkbGenerator * m_pStateMachine;  // 0x0
        int m_StateID;  // 0x8
        int m_iStateToSetAs;  // 0xc
    };
    class BSIStateManagerStateListener : public hkbStateListener {
    public:
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        BSIStateManagerStateListener(hkFinishLoadedObjectFlag);
        BSIStateManagerStateListener();
        virtual hkbStateListener * clone();
        virtual void onEnterImplementation(const hkbContext &, hkbStateMachine &);
        void SetStateManager(BSIStateManagerModifier &);
        static const hkInternalClassMember Members[0];
    protected:
        BSIStateManagerModifier * m_pStateManager;  // 0x10
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
protected:
    BSIStateManagerModifier(const BSIStateManagerModifier &);
public:
    BSIStateManagerModifier(hkFinishLoadedObjectFlag);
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
