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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbExtractRagdollPoseModifier(hkFinishLoadedObjectFlag);
protected:
    hkbExtractRagdollPoseModifier(const hkbExtractRagdollPoseModifier &);
public:
    hkbExtractRagdollPoseModifier();
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);
    static const hkInternalClassMember Members[0];
    short m_poseMatchingBone0;  // 0x58
    short m_poseMatchingBone1;  // 0x5a
    short m_poseMatchingBone2;  // 0x5c
    hkBool m_enableComputeWorldFromModel;  // 0x5e
};
