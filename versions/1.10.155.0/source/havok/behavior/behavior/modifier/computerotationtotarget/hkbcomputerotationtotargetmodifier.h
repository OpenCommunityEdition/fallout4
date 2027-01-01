#pragma once
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkReferencedObject;
class hkbBehaviorGraph;
class hkbComputeRotationToTargetModifier;
class hkbContext;
class hkbGeneratorOutput;
class hkbNode;
struct hkInternalClassMember;

class hkbComputeRotationToTargetModifier : public hkbModifier {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbComputeRotationToTargetModifier(hkFinishLoadedObjectFlag);
protected:
    hkbComputeRotationToTargetModifier(const hkbComputeRotationToTargetModifier &);
public:
    hkbComputeRotationToTargetModifier();
    virtual void activate(const hkbContext &);
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);
    virtual hkReferencedObject * createInternalState();
    virtual void getInternalState(hkReferencedObject &) const;
    virtual void setInternalState(const hkReferencedObject &);
    static const hkInternalClassMember Members[0];
    hkQuaternionf m_rotationOut;  // 0x60
    hkVector4f m_targetPosition;  // 0x70
    hkVector4f m_currentPosition;  // 0x80
    hkQuaternionf m_currentRotation;  // 0x90
    hkVector4f m_localAxisOfRotation;  // 0xa0
    hkVector4f m_localFacingDirection;  // 0xb0
    hkBool m_resultIsDelta;  // 0xc0
};
