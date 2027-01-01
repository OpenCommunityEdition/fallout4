#pragma once
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/event/hkbevent.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"

class BSTimerModifier;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkbBehaviorGraph;
class hkbContext;
class hkbNode;
struct hkInternalClassMember;

class BSTimerModifier : public hkbModifier {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
protected:
    BSTimerModifier(const BSTimerModifier &);
public:
    BSTimerModifier(hkFinishLoadedObjectFlag);
    BSTimerModifier();
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void activate(const hkbContext &);
    virtual void update(const hkbContext &, float);
    static const hkInternalClassMember Members[0];
    float m_alarmTimeSeconds;  // 0x58
    hkbEventProperty m_alarmEvent;  // 0x60
    hkBool m_resetAlarm;  // 0x70
    float m_secondsElapsed;  // 0x74
};
