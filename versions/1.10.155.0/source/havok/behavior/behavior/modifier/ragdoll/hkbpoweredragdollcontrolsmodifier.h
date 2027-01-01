#pragma once
#include "havok/behavior/behavior/character/hkbboneweightarray.h"
#include "havok/source/behavior/behavior/character/hkbboneindexarray.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"
#include "havok/source/behavior/behavior/modifier/ragdoll/hkbpoweredragdollcontroldata.h"
#include "havok/source/behavior/behavior/modifier/ragdoll/hkbworldfrommodelmodedata.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkStringPtr;
class hkbBehaviorGraph;
class hkbBindableCollector;
class hkbBoneIndexArray;
class hkbBoneWeightArray;
class hkbCharacter;
class hkbContext;
class hkbGeneratorOutput;
class hkbNode;
class hkbPoweredRagdollControlsModifier;
struct hkInternalClassMember;

class hkbPoweredRagdollControlsModifier : public hkbModifier {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkbPoweredRagdollControlsModifier);
    static const hkClass & staticClass();

    hkbPoweredRagdollControlsModifier(hkFinishLoadedObjectFlag flag)
        : hkbModifier(flag), m_controlData(flag), m_bones(flag), m_boneWeights(flag) {}

protected:
    hkbPoweredRagdollControlsModifier(const hkbPoweredRagdollControlsModifier &);
public:
    hkbPoweredRagdollControlsModifier();
    virtual ~hkbPoweredRagdollControlsModifier();
    virtual void collectBindables(hkbBindableCollector &);
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);
    static const hkInternalClassMember Members[0];
    hkbPoweredRagdollControlData m_controlData;  // 0x60
    hkRefPtr<hkbBoneIndexArray> m_bones;  // 0x80
    hkbWorldFromModelModeData m_worldFromModelModeData;  // 0x88
    hkRefPtr<hkbBoneWeightArray> m_boneWeights;  // 0x90
    float m_animationBlendFraction;  // 0x98
};
