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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbComputeWorldFromModelModifier(hkFinishLoadedObjectFlag);
    hkbComputeWorldFromModelModifier();
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);
    static const hkInternalClassMember Members[0];
    short m_poseMatchingRootBoneIndex;  // 0x58
    short m_poseMatchingOtherBoneIndex;  // 0x5a
    short m_poseMatchingAnotherBoneIndex;  // 0x5c
};
