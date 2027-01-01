#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/behavior/behavior/event/hkbevent.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"

class BSDistTriggerModifier;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkStringPtr;
class hkbBehaviorGraph;
class hkbCharacter;
class hkbContext;
class hkbGeneratorOutput;
class hkbNode;
struct hkInternalClassMember;

class BSDistTriggerModifier : public hkbModifier {
public:
    HK_DECLARE_CLASS_ALLOCATOR(BSDistTriggerModifier);
    static const hkClass & staticClass();
protected:
    BSDistTriggerModifier(const BSDistTriggerModifier &);
public:
    BSDistTriggerModifier(hkFinishLoadedObjectFlag flag) : hkbModifier(flag), m_triggerEvent(flag) {}
    BSDistTriggerModifier();
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);
    static const hkInternalClassMember Members[0];
    hkVector4f m_targetPosition;  // 0x60
    float m_distance;  // 0x70
    float m_distanceTrigger;  // 0x74
    hkbEventProperty m_triggerEvent;  // 0x78
};
