#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/behavior/behavior/event/hkbevent.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"

class BSPassByTargetTriggerModifier;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkStringPtr;
class hkbBehaviorGraph;
class hkbCharacter;
class hkbContext;
class hkbGeneratorOutput;
class hkbNode;
struct hkInternalClassMember;

class BSPassByTargetTriggerModifier : public hkbModifier {
public:
    HK_DECLARE_CLASS_ALLOCATOR(BSPassByTargetTriggerModifier);
    static const hkClass & staticClass();
protected:
    BSPassByTargetTriggerModifier(const BSPassByTargetTriggerModifier &);
public:
    BSPassByTargetTriggerModifier(hkFinishLoadedObjectFlag flag) : hkbModifier(flag), m_triggerEvent(flag) {}
    BSPassByTargetTriggerModifier();
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void activate(const hkbContext &);
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);
    static const hkInternalClassMember Members[0];
    hkVector4f m_targetPosition;  // 0x60
    float m_radius;  // 0x70
    hkVector4f m_movementDirection;  // 0x80
    hkbEventProperty m_triggerEvent;  // 0x90
    bool m_targetPassed;  // 0xa0
};
