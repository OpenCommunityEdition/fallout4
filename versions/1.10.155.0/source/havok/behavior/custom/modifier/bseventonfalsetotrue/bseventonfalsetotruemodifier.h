#pragma once
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/event/hkbevent.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"

class BSEventOnFalseToTrueModifier;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkStringPtr;
class hkbBehaviorGraph;
class hkbCharacter;
class hkbContext;
class hkbNode;
struct hkInternalClassMember;

class BSEventOnFalseToTrueModifier : public hkbModifier {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
private:
    BSEventOnFalseToTrueModifier(const BSEventOnFalseToTrueModifier &);
public:
    BSEventOnFalseToTrueModifier(hkFinishLoadedObjectFlag);
    BSEventOnFalseToTrueModifier();
    virtual void update(const hkbContext &, float);
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    static const hkInternalClassMember Members[0];
    hkBool m_bEnableEvent1;  // 0x58
    hkBool m_bVariableToTest1;  // 0x59
    hkbEventProperty m_EventToSend1;  // 0x60
    hkBool m_bEnableEvent2;  // 0x70
    hkBool m_bVariableToTest2;  // 0x71
    hkbEventProperty m_EventToSend2;  // 0x78
    hkBool m_bEnableEvent3;  // 0x88
    hkBool m_bVariableToTest3;  // 0x89
    hkbEventProperty m_EventToSend3;  // 0x90
private:
    bool m_bSlot1ActivatedLastFrame;  // 0xa0
    bool m_bSlot2ActivatedLastFrame;  // 0xa1
    bool m_bSlot3ActivatedLastFrame;  // 0xa2
};
