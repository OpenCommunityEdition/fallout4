#pragma once
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkpRigidBody;
struct hkInternalClassMember;

class hkaKeyFrameHierarchyUtility {
public:
    struct ControlData {
        static const hkClass &staticClass();
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ControlData);
        ControlData(hkFinishLoadedObjectFlag);
        ControlData();
        hkBool isValid() const;
        static const hkInternalClassMember Members[];
        float m_hierarchyGain;
        float m_velocityDamping;
        float m_accelerationGain;
        float m_velocityGain;
        float m_positionGain;
        float m_positionMaxLinearVelocity;
        float m_positionMaxAngularVelocity;
        float m_snapGain;
        float m_snapMaxLinearVelocity;
        float m_snapMaxAngularVelocity;
        float m_snapMaxLinearDistance;
        float m_snapMaxAngularDistance;
    };
    struct WorkElem {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(WorkElem);
        hkVector4f m_prevPosition;
        hkQuaternionf m_prevRotation;
        hkVector4f m_prevLinearVelocity;
        hkVector4f m_prevAngularVelocity;
    };
    struct KeyFrameData {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(KeyFrameData);
        hkQsTransformf m_worldFromRoot;
        const hkQsTransformf *m_desiredPoseLocalSpace;
        WorkElem *m_internalReferencePose;
    };
    struct BodyData {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(BodyData);
        BodyData();
        int m_numRigidBodies;
        hkpRigidBody *const *m_rigidBodies;
        const short *m_parentIndices;
        int *m_controlDataIndices;
        const float *m_boneWeights;
    };
    struct Output {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Output);
        float m_stressSquared;
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkaKeyFrameHierarchyUtility);
    static const hkClass &staticClass();
    static void initialize(const BodyData &, WorkElem *);
    static void initialize(const hkpRigidBody *, WorkElem &);
    static void applyKeyFrame(float, const KeyFrameData &, const BodyData &, const ControlData *, Output *);
    static const hkInternalClassMember Members[];
};
