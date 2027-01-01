#pragma once
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/modifier/ragdoll/hkbworldfrommodelmodedata.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"

class BSIRagdollDriverSingleton;
class hkBool;
class hkQsTransformf;
class hkaRagdollInstance;
class hkbCharacter;
class hkbContext;
class hkbGeneratorOutput;
class hkbRagdollController;
class hkbRagdollInterface;
struct hkContainerHeapAllocator;

class hkbRagdollDriver : public hkReferencedObject {
public:
    struct KeyframeInfo {
    static void setPhysicsToAnimationScale(float);
    static void scalePose(bool, int, const hkQsTransformf *, hkQsTransformf *, float);
    static void scaleTransf(bool, const hkQsTransformf &, hkQsTransformf &);
        hkVector4f m_targetPosition;  // 0x0
        hkQuaternionf m_targetRotation;  // 0x10
        hkBool m_isKeyframed;  // 0x20
        hkBool m_isTargetValid;  // 0x21
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkbRagdollDriver);
    hkbRagdollDriver(hkbCharacter *, bool);
    virtual ~hkbRagdollDriver();
    bool isEnabled() const { return m_isEnabled; }
    void setEnabled(bool);
    bool isPoweredControllerEnabled() { return m_isPoweredControllerEnabled; }
    bool isRigidBodyControllerEnabled() { return m_isRigidBodyControllerEnabled; }
    bool isRagdollActive();
    void setRagdollInterface(hkbRagdollInterface *);
    hkbRagdollInterface * getRagdollInterface() const { return m_ragdollInterface; }
    const hkQsTransformf * getRagdollPoseWS() {
        m_ragdollPoseWasUsed = true;
        return m_ragdollPoseWS;
    }
    void setRagdollPoseFromHighResLocal(const hkQsTransformf *, int);
    void extractRagdollPose(const hkbContext &arHkbContext, hkbGeneratorOutput &arHkbGeneratorOutput, bool abValue, int aiValue, int aiValue2, int aiValue3) {
        extractRagdollPoseInternal(arHkbContext, arHkbGeneratorOutput, 0.0f, 0.0f, false, abValue, aiValue, aiValue2, aiValue3);
    }
    void preGenerate(const hkbContext &, float);
    void driveToPose(float, const hkbContext &, hkbGeneratorOutput &);
    void postPhysics(const hkbContext &, float, hkbGeneratorOutput &);
    void reset();
    void setReportingWhenKeyframed(int, bool);
    void addAttachedRigidBody(hkReferencedObject *);
    void removeAttachedRigidBody(hkReferencedObject *);
    void setRagdoll(hkaRagdollInstance *);
    hkaRagdollInstance * getRagdoll() const;
protected:
    void mapHighResPoseLocalToLowResPoseLocal(const hkQsTransformf *, int, hkQsTransformf *, int) const;
    void mapHighResPoseLocalToLowResPoseWorld(const hkQsTransformf *, const hkQsTransformf &, hkQsTransformf *) const;
    void initRagdollPoseAndVelocity(const hkbContext &, const hkbGeneratorOutput &, float);
    void saveRagdollPoseHiResLocal(const hkbContext &, hkbGeneratorOutput &);
    void updateRagdollPoseWS(const hkbContext &, float);
    void discardRagdollPoseWS();
    void addRagdollToWorld(const hkbContext &, hkbGeneratorOutput &, float);
private:
    void extractRagdollPoseInternal(const hkbContext &, hkbGeneratorOutput &, float, float, bool, bool, int, int, int);
public:
    float m_ragdollBlendOutTime;  // 0x10
    hkbWorldFromModelModeData m_worldFromModelModeData;  // 0x14
    hkBool m_autoAddRemoveRagdollToWorld;  // 0x1c
    hkBool m_useAsynchronousStepping;  // 0x1d
#if HK_SOURCE_STATE != 1  // not in the older sources
    hkBool m_wroteTransformToCharacter;  // 0x1e
#endif
protected:
    hkQsTransformf m_lastWorldFromModel;  // 0x20
    hkbWorldFromModelModeData m_worldFromModelModeDataInternal;  // 0x50
    hkPointerMap<hkReferencedObject *, unsigned int, hkContainerHeapAllocator> m_attachedRigidBodyToIndexMap;  // 0x58
    hkbCharacter * m_character;  // 0x68
    hkbRagdollInterface * m_ragdollInterface;  // 0x70
    hkQsTransformf * m_ragdollPoseWS;  // 0x78
    hkbRagdollController * m_ragdollPoweredController;  // 0x80
    hkbRagdollController * m_ragdollRigidBodyController;  // 0x88
    hkQsTransformf * m_ragdollPoseHiResLocal;  // 0x90
    hkQsTransformf * m_lastPoseLocal;  // 0x98
    int m_lastNumPoseLocal;  // 0xa0
    float m_lastFrameRigidBodyOnFraction;  // 0xa4
    float m_lastFramePoweredOnFraction;  // 0xa8
    float m_timeRigidBodyControllerActive;  // 0xac
    float m_ragdollBlendOutTimeElapsed;  // 0xb0
    hkBool m_firstGenerateAfterRagdollIsAddedToWorld;  // 0xb4
    hkBool m_firstGenerateAfterRigidBodyControllerActive;  // 0xb5
    hkBool m_firstGenerateAfterPoweredControllerActive;  // 0xb6
    hkBool m_isEnabled;  // 0xb7
    hkBool m_isPoweredControllerEnabled;  // 0xb8
    hkBool m_isRigidBodyControllerEnabled;  // 0xb9
    hkBool m_ragdollPoseWasUsed;  // 0xba
    hkBool m_allBonesKeyframed;  // 0xbb
#if HK_SOURCE_STATE != 1  // not in the older sources
    hkBool m_lastDriveHadPoweredRagdoll;  // 0xbc
#endif
};

class BSIRagdollDriverSingleton {
protected:
    virtual ~BSIRagdollDriverSingleton();
private:
    virtual void TransformWorldSpacePoseToCharacterWorldSpaceImpl(const hkbContext &, hkQsTransformf *, const unsigned int) = 0;
    virtual void TransformCharacterWorldSpacePoseToWorldSpaceImpl(const hkbContext &, hkQsTransformf *, const unsigned int) = 0;
    virtual short GetRagdollBoneIndexImpl(const hkbContext &, short) = 0;
public:

    static void TransformWorldSpacePoseToCharacterWorldSpace(const hkbContext &a0, hkQsTransformf *a1, const unsigned int a2) {
        if (pInstanceS)
            pInstanceS->TransformWorldSpacePoseToCharacterWorldSpaceImpl(a0, a1, a2);
    }

    static void TransformCharacterWorldSpacePoseToWorldSpace(const hkbContext &a0, hkQsTransformf *a1, const unsigned int a2) {
        if (pInstanceS)
            pInstanceS->TransformCharacterWorldSpacePoseToWorldSpaceImpl(a0, a1, a2);
    }

    static short GetRagdollBoneIndex(const hkbContext &arHkbContext, short asValue) {
        if (pInstanceS)
            return pInstanceS->GetRagdollBoneIndexImpl(arHkbContext, asValue);
        return asValue;
    }
    static hkBool QInitialized() { return pInstanceS != nullptr; }
private:
    BSIRagdollDriverSingleton(const BSIRagdollDriverSingleton &);
protected:
    BSIRagdollDriverSingleton();
    static void SetInstance(BSIRagdollDriverSingleton * apInstance) { pInstanceS = apInstance; }
private:
    BSIRagdollDriverSingleton & operator=(const BSIRagdollDriverSingleton &);
    static BSIRagdollDriverSingleton * pInstanceS;
};
