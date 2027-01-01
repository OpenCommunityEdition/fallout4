#pragma once
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/modifier/wrapper/hkbmodifierwrapper.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkReferencedObject;
class hkbBehaviorGraph;
class hkbContext;
class hkbEvent;
class hkbEventDrivenModifier;
class hkbGeneratorOutput;
class hkbGeneratorSyncInfo;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
template <class T, class U, class V> class hkPointerMap;

class hkbEventDrivenModifier : public hkbModifierWrapper {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbEventDrivenModifier(hkFinishLoadedObjectFlag);
protected:
    hkbEventDrivenModifier(const hkbEventDrivenModifier &);
public:
    hkbEventDrivenModifier();
    virtual void activate(const hkbContext &);
    virtual void getChildren(int, hkbNode::ChildrenInfo &);
    virtual void handleEvent(const hkbContext &, const hkbEvent);
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void getActiveEvents(hkPointerMap<int, bool, hkContainerHeapAllocator> &) const;
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);
    virtual void predictiveModify(const hkbContext &, hkbGeneratorOutput &, float);
    virtual void modifySyncInfo(const hkbContext &, hkbGeneratorSyncInfo &);
    hkBool QIsActive() const;
    void SetIsActive(hkBool abIsActive);
    virtual hkReferencedObject * createInternalState();
    virtual void getInternalState(hkReferencedObject &) const;
    virtual void setInternalState(const hkReferencedObject &);
    static const hkInternalClassMember Members[0];
    int m_activateEventId;  // 0x60
    int m_deactivateEventId;  // 0x64
    hkBool m_activeByDefault;  // 0x68
protected:
    hkBool m_isActive;  // 0x69
};
