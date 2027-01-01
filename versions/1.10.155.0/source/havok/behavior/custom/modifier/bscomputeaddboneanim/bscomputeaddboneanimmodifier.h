#pragma once
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"

class BSComputeAddBoneAnimModifier;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkStringPtr;
class hkbBehaviorGraph;
class hkbCharacter;
class hkbContext;
class hkbGeneratorOutput;
class hkbNode;
struct hkInternalClassMember;

class BSComputeAddBoneAnimModifier : public hkbModifier {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
protected:
    BSComputeAddBoneAnimModifier(const BSComputeAddBoneAnimModifier &);
public:
    BSComputeAddBoneAnimModifier(hkFinishLoadedObjectFlag);
    BSComputeAddBoneAnimModifier();
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);
    static const hkInternalClassMember Members[0];
    short m_boneIndex;  // 0x58
    hkVector4f m_translationLSOut;  // 0x60
    hkQuaternionf m_rotationLSOut;  // 0x70
    hkVector4f m_scaleLSOut;  // 0x80
protected:
    char * m_pSkeletonMemory;  // 0x90
};
