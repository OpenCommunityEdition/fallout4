#pragma once
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/event/hkbevent.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"

class BSEventEveryNEventsModifier;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkStringPtr;
class hkbBehaviorGraph;
class hkbCharacter;
class hkbContext;
class hkbEvent;
class hkbNode;
struct hkInternalClassMember;

class BSEventEveryNEventsModifier : public hkbModifier {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
protected:
    BSEventEveryNEventsModifier(const BSEventEveryNEventsModifier &);
public:
    BSEventEveryNEventsModifier(hkFinishLoadedObjectFlag);
    BSEventEveryNEventsModifier();
    virtual void activate(const hkbContext &);
    virtual void handleEvent(const hkbContext &, const hkbEvent);
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    void SetNumberOfEventsSeen(int);
    int QNumberOfEventsSeen() const;
    void SetCalculatedNumberOfEventsBeforeSend(signed char);
    signed char QCalculatedNumberOfEventsBeforeSend() const;
protected:
    void ChooseNewRandomNumber(const hkbContext &);
public:
    static const hkInternalClassMember Members[0];
    hkbEventProperty m_eventToCheckFor;  // 0x58
    hkbEventProperty m_eventToSend;  // 0x68
    signed char m_numberOfEventsBeforeSend;  // 0x78
    signed char m_minimumNumberOfEventsBeforeSend;  // 0x79
    hkBool m_randomizeNumberOfEvents;  // 0x7a
protected:
    int m_numberOfEventsSeen;  // 0x7c
    signed char m_calculatedNumberOfEventsBeforeSend;  // 0x80
};
