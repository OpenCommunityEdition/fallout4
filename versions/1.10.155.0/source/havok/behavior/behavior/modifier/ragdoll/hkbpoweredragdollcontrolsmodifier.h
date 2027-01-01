#pragma once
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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbPoweredRagdollControlsModifier(hkFinishLoadedObjectFlag);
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
