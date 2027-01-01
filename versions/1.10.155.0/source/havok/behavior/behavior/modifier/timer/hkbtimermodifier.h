#pragma once
#include "havok/source/behavior/behavior/event/hkbevent.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkReferencedObject;
class hkbBehaviorGraph;
class hkbContext;
class hkbNode;
class hkbTimerModifier;
struct hkInternalClassMember;

class hkbTimerModifier : public hkbModifier {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbTimerModifier(hkFinishLoadedObjectFlag);
    hkbTimerModifier(const hkbTimerModifier &);
    hkbTimerModifier();
    virtual void activate(const hkbContext &);
    virtual void update(const hkbContext &, float);
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual hkReferencedObject * createInternalState();
    virtual void getInternalState(hkReferencedObject &) const;
    virtual void setInternalState(const hkReferencedObject &);
    static const hkInternalClassMember Members[0];
    float m_alarmTimeSeconds;  // 0x58
    hkbEventProperty m_alarmEvent;  // 0x60
protected:
    float m_secondsElapsed;  // 0x70
};
