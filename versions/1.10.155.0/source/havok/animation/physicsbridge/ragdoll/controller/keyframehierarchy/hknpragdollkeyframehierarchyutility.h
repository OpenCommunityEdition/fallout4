#pragma once
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"

class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hknpRagdoll;
class hknpWorld;
struct hkInternalClassMember;
namespace hknpRagdollKeyFrameHierarchyUtility { struct WorkElem; }

namespace hknpRagdollKeyFrameHierarchyUtility {

struct ControlData {
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    ControlData(hkFinishLoadedObjectFlag);
    ControlData();
    hkBool isValid() const;
    static const hkInternalClassMember Members[0];
    float m_hierarchyGain;  // 0x0
    float m_velocityDamping;  // 0x4
    float m_accelerationGain;  // 0x8
    float m_velocityGain;  // 0xc
    float m_positionGain;  // 0x10
    float m_positionMaxLinearVelocity;  // 0x14
    float m_positionMaxAngularVelocity;  // 0x18
    float m_snapGain;  // 0x1c
    float m_snapMaxLinearVelocity;  // 0x20
    float m_snapMaxAngularVelocity;  // 0x24
    float m_snapMaxLinearDistance;  // 0x28
    float m_snapMaxAngularDistance;  // 0x2c
};

struct WorkElem {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkVector4f m_prevPosition;  // 0x0
    hkQuaternionf m_prevRotation;  // 0x10
    hkVector4f m_prevLinearVelocity;  // 0x20
    hkVector4f m_prevAngularVelocity;  // 0x30
};

struct PoseData {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkQsTransformf m_worldFromRoot;  // 0x0
    const hkQsTransformf * m_desiredPoseLocalSpace;  // 0x30
    hknpRagdollKeyFrameHierarchyUtility::WorkElem * m_workElements;  // 0x38
};

struct RagdollControl {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    RagdollControl();
    hknpRagdoll * m_ragdoll;  // 0x0
    hknpWorld * m_rwWorld;  // 0x8
    float m_deltaTime;  // 0x10
    const int * m_boneIndexToDataIndexMap;  // 0x18
    const float * m_boneWeights;  // 0x20
};

struct Output {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    float m_stressSquared;  // 0x0
};

}  // namespace hknpRagdollKeyFrameHierarchyUtility
