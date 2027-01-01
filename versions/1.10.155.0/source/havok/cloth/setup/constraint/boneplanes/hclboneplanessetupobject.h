#pragma once
#include "havok/cloth/setup/constraint/hclconstraintsetsetupobject.h"
#include "havok/cloth/setup/setupmesh/simulation/hclsimulationsetupmesh.h"
#include "havok/cloth/setup/transformset/hcltransformsetsetupobject.h"
#include "havok/cloth/setup/types/hclvertexfloatinput.h"
#include "havok/cloth/setup/types/hclvertexselectioninput.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/source/cloth/cloth/constraint/hclconstraintsettype.h"

class hclClothSetupExecution;
class hclConstraintSet;
class hclSimClothData;
class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkResult;

class hclBonePlanesSetupObject : public hclConstraintSetSetupObject {
public:
    struct PerParticlePlane {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(PerParticlePlane);
        static const hkClass &staticClass();
        PerParticlePlane(hkFinishLoadedObjectFlag);
        PerParticlePlane();
        static const hkInternalClassMember Members[];
        hkStringPtr m_transformName;
        hclVertexSelectionInput m_particles;
        hkVector4f m_directionBoneSpace;
        hclVertexFloatInput m_allowedDistance;
        hclVertexFloatInput m_stiffness;
    };
    struct GlobalPlane {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(GlobalPlane);
        static const hkClass &staticClass();
        GlobalPlane(hkFinishLoadedObjectFlag);
        GlobalPlane();
        static const hkInternalClassMember Members[];
        hkStringPtr m_transformName;
        hclVertexSelectionInput m_particles;
        hkVector4f m_planeEquationBoneSpace;
        hclVertexFloatInput m_allowedPenetration;
        hclVertexFloatInput m_stiffness;
    };
    struct PerParticleAngle {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(PerParticleAngle);
        static const hkClass &staticClass();
        PerParticleAngle(hkFinishLoadedObjectFlag);
        PerParticleAngle();
        static const hkInternalClassMember Members[];
        hkStringPtr m_transformName;
        hclVertexSelectionInput m_particlesMaxAngle;
        hclVertexSelectionInput m_particlesMinAngle;
        hkVector4f m_originBoneSpace;
        hkVector4f m_axisBoneSpace;
        hclVertexFloatInput m_minAngle;
        hclVertexFloatInput m_maxAngle;
        hclVertexFloatInput m_stiffness;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hclBonePlanesSetupObject);
    static const hkClass &staticClass();
    hclBonePlanesSetupObject(hkFinishLoadedObjectFlag flag) :
        hclConstraintSetSetupObject(flag),
        m_name(flag),
        m_simulationMesh(flag),
        m_transformSetSetup(flag),
        m_perParticlePlanes(flag),
        m_globalPlanes(flag),
        m_perParticleAngle(flag) {
    }
    hclBonePlanesSetupObject(const hclSimulationSetupMesh *);
    virtual ~hclBonePlanesSetupObject();
    void addPerParticleDistancePlane(const PerParticlePlane &);
    void addGlobalPlane(const GlobalPlane &);
    void addPerParticleAngle(const PerParticleAngle &);
    virtual const char *getName() const;
    virtual hclConstraintSetType getConstraintSetType() const;
    virtual hkResult _createConstraintSets(hclSimClothData *, hclClothSetupExecution &, hkArray<hclConstraintSet *, hkContainerHeapAllocator> &) const;
    static const hkInternalClassMember Members[];
    hkStringPtr m_name;
    hkRefPtr<const hclSimulationSetupMesh> m_simulationMesh;
    hkRefPtr<const hclTransformSetSetupObject> m_transformSetSetup;
    hkArray<PerParticlePlane, hkContainerHeapAllocator> m_perParticlePlanes;
    hkArray<GlobalPlane, hkContainerHeapAllocator> m_globalPlanes;
    hkArray<PerParticleAngle, hkContainerHeapAllocator> m_perParticleAngle;
    hkBool m_angleSpecifiedInDegrees;
};
