#pragma once
#include "havok/behavior/behavior/modifier/ragdoll/hkbrigidbodyragdollcontroldata.h"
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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbRigidBodyRagdollControlsModifier(hkFinishLoadedObjectFlag);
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
