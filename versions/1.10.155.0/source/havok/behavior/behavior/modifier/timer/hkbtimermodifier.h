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
    HK_DECLARE_CLASS_ALLOCATOR(hkbTimerModifier);
    static const hkClass & staticClass();
    hkbTimerModifier(hkFinishLoadedObjectFlag flag) : hkbModifier(flag), m_alarmEvent(flag) {}
    hkbTimerModifier(const hkbTimerModifier &);
    hkbTimerModifier() : hkbModifier(HKB_NODE_TYPE_TIMER_MODIFIER), m_alarmTimeSeconds(0.0f), m_secondsElapsed(0.0f) {}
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
