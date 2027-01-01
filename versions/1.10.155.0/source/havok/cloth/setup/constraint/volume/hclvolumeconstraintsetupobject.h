#pragma once
#include "havok/cloth/setup/constraint/hclconstraintsetsetupobject.h"
#include "havok/cloth/setup/setupmesh/simulation/hclsimulationsetupmesh.h"
#include "havok/cloth/setup/types/hclvertexfloatinput.h"
#include "havok/cloth/setup/types/hclvertexselectioninput.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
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
template <class T, class U> class hkArray;

class hclVolumeConstraintSetupObject : public hclConstraintSetSetupObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hclVolumeConstraintSetupObject);
    static const hkClass &staticClass();
    hclVolumeConstraintSetupObject(hkFinishLoadedObjectFlag flag) :
        hclConstraintSetSetupObject(flag),
        m_name(flag),
        m_simulationMesh(flag),
        m_applyToParticles(flag),
        m_stiffness(flag),
        m_influenceParticles(flag),
        m_particleWeights(flag) {
    }
    hclVolumeConstraintSetupObject(const hclSimulationSetupMesh *);
    virtual ~hclVolumeConstraintSetupObject();
    virtual const char *getName() const;
    virtual hclConstraintSetType getConstraintSetType() const;
    virtual hkResult _createConstraintSets(hclSimClothData *, hclClothSetupExecution &, hkArray<hclConstraintSet *, hkContainerHeapAllocator> &) const;
    static const hkInternalClassMember Members[];
    hkStringPtr m_name;
    hkRefPtr<const hclSimulationSetupMesh> m_simulationMesh;
    hclVertexSelectionInput m_applyToParticles;
    hclVertexFloatInput m_stiffness;
    hclVertexSelectionInput m_influenceParticles;
    hclVertexFloatInput m_particleWeights;
};
