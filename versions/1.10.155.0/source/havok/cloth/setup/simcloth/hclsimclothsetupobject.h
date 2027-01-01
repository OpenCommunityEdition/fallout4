#pragma once
#include "havok/cloth/setup/setupmesh/simulation/hclsimulationsetupmesh.h"
#include "havok/cloth/setup/transformset/hcltransformsetsetupobject.h"
#include "havok/cloth/setup/types/hclvertexfloatinput.h"
#include "havok/cloth/setup/types/hclvertexselectioninput.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"

class hclBufferSetupObject;
class hclClothSetupExecution;
class hclCollidable;
class hclConstraintSetSetupObject;
class hclSetupMeshSection;
class hclSimClothData;
class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkResult;

class hclSimClothSetupObject : public hkReferencedObject {
public:
    struct TransferMotionSetupData {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(TransferMotionSetupData);
        static const hkClass &staticClass();
        TransferMotionSetupData(hkFinishLoadedObjectFlag);
        TransferMotionSetupData();
        static const hkInternalClassMember Members[];
        hkRefPtr<const hclTransformSetSetupObject> m_transferMotionTransformSetSetup;
        hkStringPtr m_transferMotionTransformName;
        hkBool m_transferTranslationMotion;
        float m_minTranslationSpeed;
        float m_maxTranslationSpeed;
        float m_minTranslationBlend;
        float m_maxTranslationBlend;
        hkBool m_transferRotationMotion;
        float m_minRotationSpeed;
        float m_maxRotationSpeed;
        float m_minRotationBlend;
        float m_maxRotationBlend;
    };
    struct PerInstanceCollidable {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(PerInstanceCollidable);
        static const hkClass &staticClass();
        PerInstanceCollidable(hkFinishLoadedObjectFlag);
        PerInstanceCollidable(const hclCollidable *);
        static const hkInternalClassMember Members[];
        const hclCollidable *m_collidable;
        hclVertexSelectionInput m_collidingParticles;
        hkStringPtr m_drivingBoneName;
        hkBool m_pinchDetectionEnabled;
        signed char m_pinchDetectionPriority;
        float m_pinchDetectionRadius;
    };
    struct hclConstraintSetSetupObjectMap {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hclConstraintSetSetupObjectMap);
        hkPointerMap<const hclConstraintSetSetupObject *, unsigned int, hkContainerHeapAllocator> m_constraintSetStartIndex;
        hkPointerMap<const hclConstraintSetSetupObject *, unsigned int, hkContainerHeapAllocator> m_constraintSetNumberOfConstraintSets;
    };
    virtual hclSimClothData *_createSimClothData(hclClothSetupExecution &) const;
    HK_DECLARE_CLASS_ALLOCATOR(hclSimClothSetupObject);
    static const hkClass &staticClass();
    hclSimClothSetupObject(hkFinishLoadedObjectFlag flag) :
        hkReferencedObject(flag),
        m_name(flag),
        m_simulationMesh(flag),
        m_collidableTransformSet(flag),
        m_vertexDensity(flag),
        m_particleMass(flag),
        m_particleRadius(flag),
        m_particleFriction(flag),
        m_fixedParticles(flag),
        m_pinchDetectionEnabledParticles(flag),
        m_landscapeCollisionParticleSelection(flag),
        m_transferMotionSetupData(flag),
        m_constraintSetSetups(flag),
        m_perInstanceCollidables(flag) {
    }
    hclSimClothSetupObject(const hclSimulationSetupMesh *);
    virtual ~hclSimClothSetupObject();
    void addConstraintSetSetupObject(const hclConstraintSetSetupObject *);
    int getNumberOfConstraintSetSetupObjects() const;
    const hclConstraintSetSetupObject *getConstraintSetupObject(int) const;
    void addPerInstanceCollidable(const PerInstanceCollidable &);
    const hclSimulationSetupMesh *getSetupMesh() const;
    unsigned int getNumberOfConstraintSetIndices(const hclConstraintSetSetupObject *) const;
    unsigned int getConstraintSetIndex(const hclConstraintSetSetupObject *, unsigned int) const;
    void distributeParticleMasses(hkArray<float, hkContainerHeapAllocator> &, const hkArray<float, hkContainerHeapAllocator> &, const hclSetupMeshSection *) const;
    hkResult setupPinchDetection(hclClothSetupExecution &, hclSimClothData *) const;
    static const hkInternalClassMember Members[];
    hkStringPtr m_name;
    hkRefPtr<const hclSimulationSetupMesh> m_simulationMesh;
    hkRefPtr<const hclTransformSetSetupObject> m_collidableTransformSet;
    hkVector4f m_gravity;
    float m_globalDampingPerSecond;
    hkBool m_doNormals;
    hkBool m_specifyDensity;
    hclVertexFloatInput m_vertexDensity;
    hkBool m_rescaleMass;
    float m_totalMass;
    hclVertexFloatInput m_particleMass;
    hclVertexFloatInput m_particleRadius;
    hclVertexFloatInput m_particleFriction;
    hclVertexSelectionInput m_fixedParticles;
    hkBool m_enablePinchDetection;
    hclVertexSelectionInput m_pinchDetectionEnabledParticles;
    float m_toAnimPeriod;
    float m_toSimPeriod;
    hkBool m_drivePinchedParticlesToReferenceMesh;
    hclBufferSetupObject *m_pinchReferenceBufferSetup;
    float m_collisionTolerance;
    hclVertexSelectionInput m_landscapeCollisionParticleSelection;
    float m_landscapeCollisionParticleRadius;
    hkBool m_enableStuckParticleDetection;
    float m_stuckParticlesStretchFactor;
    hkBool m_enableLandscapePinchDetection;
    signed char m_landscapePinchDetectionPriority;
    float m_landscapePinchDetectionRadius;
    hkBool m_enableTransferMotion;
    TransferMotionSetupData m_transferMotionSetupData;
protected:
    hkArray<const hclConstraintSetSetupObject *, hkContainerHeapAllocator> m_constraintSetSetups;
    hkArray<PerInstanceCollidable, hkContainerHeapAllocator> m_perInstanceCollidables;
    hclConstraintSetSetupObjectMap *m_orderMap;
};
