#pragma once
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"
#include "havok/source/common/base/container/array/hkarray.h"

class BSReverseSpineTwistModifier;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkStringPtr;
class hkbBehaviorGraph;
class hkbCharacter;
class hkbContext;
class hkbGeneratorOutput;
class hkbNode;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

struct BSSpringState {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    BSSpringState(hkFinishLoadedObjectFlag);
    BSSpringState();
    float Update(const float, const float, const float);
    static const hkInternalClassMember Members[0];
    float m_SpringConstant;  // 0x0
    float m_IN_ValueToSmooth;  // 0x4
    float m_Current;  // 0x8
    float m_Equilibrium;  // 0xc
    float m_Velocity;  // 0x10
};

class BSReverseSpineTwistModifier : public hkbModifier {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    BSReverseSpineTwistModifier(hkFinishLoadedObjectFlag);
protected:
    BSReverseSpineTwistModifier(const BSReverseSpineTwistModifier &);
public:
    BSReverseSpineTwistModifier();
    virtual void activate(const hkbContext &);
    virtual void deactivate(const hkbContext &);
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void update(const hkbContext &, float);
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);
    virtual void predictiveModify(const hkbContext &, hkbGeneratorOutput &, float);
    static const hkInternalClassMember Members[0];
    hkBool m_isAdditive;  // 0x58
    short m_COMIndex;  // 0x5a
    short m_Bone0Index;  // 0x5c
    hkVector4f m_Bone0Translate;  // 0x60
    hkQuaternionf m_Bone0Rotate;  // 0x70
    short m_Bone1Index;  // 0x80
    hkVector4f m_Bone1Translate;  // 0x90
    hkQuaternionf m_Bone1Rotate;  // 0xa0
    short m_Bone2Index;  // 0xb0
    float m_RunSpeed;  // 0xb4
    float m_WalkSpeed;  // 0xb8
    float m_MaxZRotationRun;  // 0xbc
    float m_MaxZRotationWalk;  // 0xc0
    float m_MaxTurnDeltaRun;  // 0xc4
    float m_MaxTurnDeltaWalk;  // 0xc8
    float m_IN_Speed;  // 0xcc
    BSSpringState m_SpringZ;  // 0xd0
private:
    hkArray<short, hkContainerHeapAllocator> m_parentOfBone0ToCOMIndices;  // 0xe8
};
