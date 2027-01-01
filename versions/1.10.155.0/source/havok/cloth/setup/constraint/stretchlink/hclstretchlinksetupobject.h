#pragma once
#include "havok/cloth/setup/constraint/hclconstraintsetsetupobject.h"
#include "havok/cloth/setup/setupmesh/simulation/hclsimulationsetupmesh.h"
#include "havok/cloth/setup/types/hclvertexfloatinput.h"
#include "havok/cloth/setup/types/hclvertexselectioninput.h"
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
template <class T, class U> class hkArray;

class hclStretchLinkSetupObject : public hclConstraintSetSetupObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hclStretchLinkSetupObject);
    static const hkClass &staticClass();
    hclStretchLinkSetupObject(hkFinishLoadedObjectFlag flag) :
        hclConstraintSetSetupObject(flag),
        m_name(flag),
        m_simulationMesh(flag),
        m_movableParticlesSelection(flag),
        m_fixedParticlesSelection(flag),
        m_rigidFactor(flag),
        m_stiffness(flag) {
    }
    hclStretchLinkSetupObject(const hclSimulationSetupMesh *);
    virtual ~hclStretchLinkSetupObject();
    virtual const char *getName() const;
    virtual hclConstraintSetType getConstraintSetType() const;
    virtual hkResult _createConstraintSets(hclSimClothData *, hclClothSetupExecution &, hkArray<hclConstraintSet *, hkContainerHeapAllocator> &) const;
    static const hkInternalClassMember Members[];
    hkStringPtr m_name;
    hkRefPtr<const hclSimulationSetupMesh> m_simulationMesh;
    hclVertexSelectionInput m_movableParticlesSelection;
    hclVertexSelectionInput m_fixedParticlesSelection;
    hclVertexFloatInput m_rigidFactor;
    hclVertexFloatInput m_stiffness;
    hkVector4f m_stretchDirection;
    hkBool m_useStretchDirection;
    hkBool m_useMeshTopology;
    hkBool m_allowDynamicLinks;
    hkBool m_useTopologicalStretchDistance;
};
