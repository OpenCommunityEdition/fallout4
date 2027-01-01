#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkbContext;
class hkbGeneratorOutput;
struct hkInternalClassMember;

class hkbGravityModifier : public hkbModifier {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkbGravityModifier);
    static const hkClass & staticClass();
    hkbGravityModifier(hkFinishLoadedObjectFlag flag) : hkbModifier(flag) {}
    hkbGravityModifier();
    virtual void activate(const hkbContext &);
    virtual void update(const hkbContext &, float);
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);
    static const hkInternalClassMember Members[0];
    hkVector4f m_initialVelocityInMS;  // 0x60
    float m_gravityConstant;  // 0x70
private:
    hkVector4f m_currentVelocityInMS;  // 0x80
    float m_secondsElapsed;  // 0x90
};
