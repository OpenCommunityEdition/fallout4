#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkStringPtr;
class hkbBehaviorGraph;
class hkbCharacter;
class hkbContext;
class hkbGeneratorOutput;
class hkbNode;
class hkbTwistModifier;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkbTwistModifier : public hkbModifier {
public:
    enum SetAngleMethod {
        LINEAR,
        RAMPED,
    };
    enum RotationAxisCoordinates {
        ROTATION_AXIS_IN_MODEL_COORDINATES,
        ROTATION_AXIS_IN_PARENT_COORDINATES,
        ROTATION_AXIS_IN_LOCAL_COORDINATES,
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbTwistModifier(hkFinishLoadedObjectFlag);
protected:
    hkbTwistModifier(const hkbTwistModifier &);
public:
    hkbTwistModifier();
    virtual void activate(const hkbContext &);
    virtual void deactivate(const hkbContext &);
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);
    virtual void predictiveModify(const hkbContext &, hkbGeneratorOutput &, float);
protected:
    void getBonesForChain(short &, short &) const;
public:
    static const hkInternalClassMember Members[0];
    hkVector4f m_axisOfRotation;  // 0x60
    float m_twistAngle;  // 0x70
    short m_startBoneIndex;  // 0x74
    short m_endBoneIndex;  // 0x76
    hkEnum<hkbTwistModifier::SetAngleMethod, signed char> m_setAngleMethod;  // 0x78
    hkEnum<hkbTwistModifier::RotationAxisCoordinates, signed char> m_rotationAxisCoordinates;  // 0x79
    hkBool m_isAdditive;  // 0x7a
protected:
    hkArray<short, hkContainerHeapAllocator> m_boneChainIndices;  // 0x80
    hkArray<short, hkContainerHeapAllocator> m_parentBoneIndices;  // 0x90
};
