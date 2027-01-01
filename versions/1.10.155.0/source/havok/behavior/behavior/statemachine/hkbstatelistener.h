#pragma once
#include "havok/common/base/object/hkreferencedobject.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkbContext;
class hkbStateListener;
class hkbStateMachine;
struct hkInternalClassMember;

class hkbStateListener : public hkReferencedObject {
public:
    virtual void onEnterImplementation(const hkbContext &, hkbStateMachine &);
    virtual void onUpdateImplementation(const hkbContext &, float, hkbStateMachine &);
    virtual void onExitImplementation(const hkbContext &, hkbStateMachine &);
    virtual hkbStateListener * clone();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbStateListener(hkFinishLoadedObjectFlag);
    hkbStateListener();
    void onEnter(const hkbContext &, hkbStateMachine &);
    void onUpdate(const hkbContext &, float, hkbStateMachine &);
    void onExit(const hkbContext &, hkbStateMachine &);
    static const hkInternalClassMember Members[0];
};
