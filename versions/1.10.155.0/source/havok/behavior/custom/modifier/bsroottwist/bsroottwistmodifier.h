#pragma once
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"
#include "havok/source/common/base/types/hkbasetypes.h"

class BSRootTwistModifier;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkbBehaviorGraph;
class hkbContext;
class hkbGeneratorOutput;
class hkbNode;
struct hkInternalClassMember;

class BSRootTwistModifier : public hkbModifier {
public:
    enum SetTwistMethod {
        ANGLE_DEGREES,
        DIRECTION,
    };
    HK_DECLARE_CLASS_ALLOCATOR(BSRootTwistModifier);
    static const hkClass & staticClass();
protected:
    BSRootTwistModifier(const BSRootTwistModifier &);
public:
    BSRootTwistModifier(hkFinishLoadedObjectFlag flag) : hkbModifier(flag) {}
    BSRootTwistModifier();
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void update(const hkbContext &, float);
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);
    virtual void predictiveModify(const hkbContext &, hkbGeneratorOutput &, float);
    static const hkInternalClassMember Members[0];
    float m_rootTwistAngle;  // 0x58
    hkEnum<BSRootTwistModifier::SetTwistMethod, signed char> m_twistType;  // 0x5c
private:
    hkQsTransformf m_calculatedRotation;  // 0x60
};
