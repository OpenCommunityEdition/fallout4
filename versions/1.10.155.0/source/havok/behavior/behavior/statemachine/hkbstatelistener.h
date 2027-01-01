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
    virtual void onEnterImplementation(const hkbContext &, hkbStateMachine &) {}
    virtual void onUpdateImplementation(const hkbContext &, float, hkbStateMachine &) {}
    virtual void onExitImplementation(const hkbContext &, hkbStateMachine &) {}
    virtual hkbStateListener * clone();
    HK_DECLARE_CLASS_ALLOCATOR(hkbStateListener);
    static const hkClass & staticClass();
    hkbStateListener(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag) {}
    hkbStateListener() {}
    void onEnter(const hkbContext &arHkbContext, hkbStateMachine &arHkbStateMachine) {
        onEnterImplementation(arHkbContext, arHkbStateMachine);
    }
    void onUpdate(const hkbContext &arHkbContext, float afValue, hkbStateMachine &arHkbStateMachine) {
        onUpdateImplementation(arHkbContext, afValue, arHkbStateMachine);
    }
    void onExit(const hkbContext &arHkbContext, hkbStateMachine &arHkbStateMachine) {
        onExitImplementation(arHkbContext, arHkbStateMachine);
    }
    static const hkInternalClassMember Members[0];
};
