#pragma once
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkbBehaviorGraph;
class hkbContext;
class hkbGeneratorOutput;
class hkbNode;
struct hkInternalClassMember;

class hkbComputeWorldFromModelModifier : public hkbModifier {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkbComputeWorldFromModelModifier);
    static const hkClass & staticClass();
    hkbComputeWorldFromModelModifier(hkFinishLoadedObjectFlag flag) : hkbModifier(flag) {}

    hkbComputeWorldFromModelModifier()
        : hkbModifier(HKB_NODE_TYPE_OTHER_MODIFIER), m_poseMatchingRootBoneIndex(-1), m_poseMatchingOtherBoneIndex(-1),
          m_poseMatchingAnotherBoneIndex(-1) {}

    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);
    static const hkInternalClassMember Members[0];
    short m_poseMatchingRootBoneIndex;  // 0x58
    short m_poseMatchingOtherBoneIndex;  // 0x5a
    short m_poseMatchingAnotherBoneIndex;  // 0x5c
};
