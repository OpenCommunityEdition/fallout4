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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
protected:
    BSRootTwistModifier(const BSRootTwistModifier &);
public:
    BSRootTwistModifier(hkFinishLoadedObjectFlag);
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
