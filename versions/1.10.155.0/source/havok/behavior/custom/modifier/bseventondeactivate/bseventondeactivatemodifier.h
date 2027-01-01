#pragma once
#include "havok/source/behavior/behavior/event/hkbevent.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"

class BSEventOnDeactivateModifier;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkStringPtr;
class hkbBehaviorGraph;
class hkbCharacter;
class hkbContext;
class hkbNode;
struct hkInternalClassMember;

class BSEventOnDeactivateModifier : public hkbModifier {
public:
    HK_DECLARE_CLASS_ALLOCATOR(BSEventOnDeactivateModifier);
    static const hkClass & staticClass();
protected:
    BSEventOnDeactivateModifier(const BSEventOnDeactivateModifier &);
public:
    BSEventOnDeactivateModifier(hkFinishLoadedObjectFlag flag) : hkbModifier(flag), m_event(flag) {}
    BSEventOnDeactivateModifier();
    virtual void deactivate(const hkbContext &);
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    static const hkInternalClassMember Members[0];
    hkbEventProperty m_event;  // 0x58
};
