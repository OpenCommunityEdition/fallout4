#pragma once
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/event/hkbevent.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"

class BSRandomAlarmModifier;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkStringPtr;
class hkbBehaviorGraph;
class hkbCharacter;
class hkbContext;
class hkbNode;
struct hkInternalClassMember;

class BSRandomAlarmModifier : public hkbModifier {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
protected:
    BSRandomAlarmModifier(const BSRandomAlarmModifier &);
public:
    BSRandomAlarmModifier(hkFinishLoadedObjectFlag);
    BSRandomAlarmModifier();
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void activate(const hkbContext &);
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual void update(const hkbContext &, float);
protected:
    float ChooseNewRandomNumber(const hkbContext &);
public:
    static const hkInternalClassMember Members[0];
    float m_alarmTimeSecondsMin;  // 0x58
    float m_alarmTimeSecondsMax;  // 0x5c
    hkbEventProperty m_alarmEvent;  // 0x60
    hkBool m_resetAlarm;  // 0x70
protected:
    float m_secondsRemaining;  // 0x74
};
