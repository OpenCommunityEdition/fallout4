#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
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
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ControlData);
    ControlData(hkFinishLoadedObjectFlag flag) {}

    ControlData()
        : m_hierarchyGain(0.17f), m_velocityDamping(0.0f), m_accelerationGain(1.0f), m_velocityGain(0.6f), m_positionGain(0.05f),
          m_positionMaxLinearVelocity(1.4f), m_positionMaxAngularVelocity(1.8f), m_snapGain(0.1f), m_snapMaxLinearVelocity(0.3f),
          m_snapMaxAngularVelocity(0.3f), m_snapMaxLinearDistance(0.03f), m_snapMaxAngularDistance(0.1f) {}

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
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(WorkElem);
    hkVector4f m_prevPosition;  // 0x0
    hkQuaternionf m_prevRotation;  // 0x10
    hkVector4f m_prevLinearVelocity;  // 0x20
    hkVector4f m_prevAngularVelocity;  // 0x30
};

struct PoseData {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(PoseData);
    hkQsTransformf m_worldFromRoot;  // 0x0
    const hkQsTransformf * m_desiredPoseLocalSpace;  // 0x30
    hknpRagdollKeyFrameHierarchyUtility::WorkElem * m_workElements;  // 0x38
};

struct RagdollControl {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(RagdollControl);
    RagdollControl() : m_boneIndexToDataIndexMap(0), m_boneWeights(0) {}
    hknpRagdoll * m_ragdoll;  // 0x0
    hknpWorld * m_rwWorld;  // 0x8
    float m_deltaTime;  // 0x10
    const int * m_boneIndexToDataIndexMap;  // 0x18
    const float * m_boneWeights;  // 0x20
};

struct Output {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Output);
    float m_stressSquared;  // 0x0
};

}  // namespace hknpRagdollKeyFrameHierarchyUtility
