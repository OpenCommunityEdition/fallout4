#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkReferencedObject;
class hkbBehaviorGraph;
class hkbContext;
class hkbGeneratorOutput;
class hkbNode;
class hkbRotateCharacterModifier;
struct hkInternalClassMember;

class hkbRotateCharacterModifier : public hkbModifier {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkbRotateCharacterModifier);
    static const hkClass & staticClass();
    hkbRotateCharacterModifier(hkFinishLoadedObjectFlag flag) : hkbModifier(flag) {}
    hkbRotateCharacterModifier(const hkbRotateCharacterModifier &);
    hkbRotateCharacterModifier();
    virtual void activate(const hkbContext &);
    virtual void update(const hkbContext &, float);
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);
    virtual void predictiveModify(const hkbContext &, hkbGeneratorOutput &, float);
    virtual hkReferencedObject * createInternalState();
    virtual void getInternalState(hkReferencedObject &) const;
    virtual void setInternalState(const hkReferencedObject &);
    static const hkInternalClassMember Members[0];
    float m_degreesPerSecond;  // 0x58
    float m_speedMultiplier;  // 0x5c
    hkVector4f m_axisOfRotation;  // 0x60
protected:
    float m_angle;  // 0x70
};
