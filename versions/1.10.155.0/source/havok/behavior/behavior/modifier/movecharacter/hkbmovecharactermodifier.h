#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkReferencedObject;
class hkbBehaviorGraph;
class hkbContext;
class hkbGeneratorOutput;
class hkbMoveCharacterModifier;
class hkbNode;
struct hkInternalClassMember;

class hkbMoveCharacterModifier : public hkbModifier {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkbMoveCharacterModifier);
    static const hkClass & staticClass();
    hkbMoveCharacterModifier(hkFinishLoadedObjectFlag flag) : hkbModifier(flag) {}
    hkbMoveCharacterModifier(const hkbMoveCharacterModifier &);
    hkbMoveCharacterModifier() : hkbModifier(HKB_NODE_TYPE_MOVE_CHARACTER_MODIFIER), m_timeSinceLastModify(0.0f) {}
    virtual void activate(const hkbContext &);
    virtual void update(const hkbContext &, float);
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);
    virtual void predictiveModify(const hkbContext &, hkbGeneratorOutput &, float);
    virtual hkReferencedObject * createInternalState();
    virtual void getInternalState(hkReferencedObject &) const;
    virtual void setInternalState(const hkReferencedObject &);
    static const hkInternalClassMember Members[0];
    hkVector4f m_offsetPerSecondMS;  // 0x60
protected:
    float m_timeSinceLastModify;  // 0x70
};
