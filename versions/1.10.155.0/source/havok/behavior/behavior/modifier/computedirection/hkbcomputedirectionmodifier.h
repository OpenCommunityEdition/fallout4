#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkReferencedObject;
class hkbBehaviorGraph;
class hkbComputeDirectionModifier;
class hkbContext;
class hkbGeneratorOutput;
class hkbNode;
struct hkInternalClassMember;

class hkbComputeDirectionModifier : public hkbModifier {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkbComputeDirectionModifier);
    static const hkClass & staticClass();
    hkbComputeDirectionModifier(hkFinishLoadedObjectFlag flag) : hkbModifier(flag) {}
    hkbComputeDirectionModifier(const hkbComputeDirectionModifier &);
    hkbComputeDirectionModifier();
    virtual void activate(const hkbContext &);
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);
    virtual hkReferencedObject * createInternalState();
    virtual void getInternalState(hkReferencedObject &) const;
    virtual void setInternalState(const hkReferencedObject &);
    static const hkInternalClassMember Members[0];
    hkVector4f m_pointIn;  // 0x60
    hkVector4f m_pointOut;  // 0x70
    float m_groundAngleOut;  // 0x80
    float m_upAngleOut;  // 0x84
    float m_verticalOffset;  // 0x88
    hkBool m_reverseGroundAngle;  // 0x8c
    hkBool m_reverseUpAngle;  // 0x8d
    hkBool m_projectPoint;  // 0x8e
    hkBool m_normalizePoint;  // 0x8f
    hkBool m_computeOnlyOnce;  // 0x90
protected:
    hkBool m_computedOutput;  // 0x91
};
