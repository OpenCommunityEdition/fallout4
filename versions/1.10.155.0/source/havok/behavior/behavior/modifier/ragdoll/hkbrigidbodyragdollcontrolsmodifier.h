#pragma once
#include "havok/behavior/behavior/modifier/ragdoll/hkbrigidbodyragdollcontroldata.h"
#include "havok/source/behavior/behavior/character/hkbboneindexarray.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkbBehaviorGraph;
class hkbBindableCollector;
class hkbBoneIndexArray;
class hkbContext;
class hkbGeneratorOutput;
class hkbNode;
class hkbRigidBodyRagdollControlsModifier;
struct hkInternalClassMember;

class hkbRigidBodyRagdollControlsModifier : public hkbModifier {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkbRigidBodyRagdollControlsModifier);
    static const hkClass & staticClass();
    hkbRigidBodyRagdollControlsModifier(hkFinishLoadedObjectFlag flag) : hkbModifier(flag), m_controlData(flag), m_bones(flag) {}
protected:
    hkbRigidBodyRagdollControlsModifier(const hkbRigidBodyRagdollControlsModifier &);
public:
    hkbRigidBodyRagdollControlsModifier();
    virtual ~hkbRigidBodyRagdollControlsModifier();
    virtual void collectBindables(hkbBindableCollector &);
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);
    static const hkInternalClassMember Members[0];
    hkbRigidBodyRagdollControlData m_controlData;  // 0x60
    hkRefPtr<hkbBoneIndexArray> m_bones;  // 0xa0
    float m_animationBlendFraction;  // 0xa8
};
