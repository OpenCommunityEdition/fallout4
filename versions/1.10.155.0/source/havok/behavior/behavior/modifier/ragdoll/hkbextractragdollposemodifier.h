#pragma once
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkStringPtr;
class hkbBehaviorGraph;
class hkbCharacter;
class hkbContext;
class hkbExtractRagdollPoseModifier;
class hkbGeneratorOutput;
class hkbNode;
struct hkInternalClassMember;

class hkbExtractRagdollPoseModifier : public hkbModifier {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkbExtractRagdollPoseModifier);
    static const hkClass & staticClass();
    hkbExtractRagdollPoseModifier(hkFinishLoadedObjectFlag flag) : hkbModifier(flag) {}
protected:
    hkbExtractRagdollPoseModifier(const hkbExtractRagdollPoseModifier &);
public:

    hkbExtractRagdollPoseModifier()
        : hkbModifier(HKB_NODE_TYPE_OTHER_MODIFIER), m_poseMatchingBone0(-1), m_poseMatchingBone1(-1), m_poseMatchingBone2(-1),
          m_enableComputeWorldFromModel(false) {}

    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);
    static const hkInternalClassMember Members[0];
    short m_poseMatchingBone0;  // 0x58
    short m_poseMatchingBone1;  // 0x5a
    short m_poseMatchingBone2;  // 0x5c
    hkBool m_enableComputeWorldFromModel;  // 0x5e
};
