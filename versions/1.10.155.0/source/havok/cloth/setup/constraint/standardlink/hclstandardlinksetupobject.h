#pragma once
#include "havok/cloth/cloth/constraint/standardlink/hclstandardlinkconstraintset.h"
#include "havok/cloth/setup/constraint/hclconstraintsetsetupobject.h"
#include "havok/cloth/setup/setupmesh/simulation/hclsimulationsetupmesh.h"
#include "havok/cloth/setup/types/hcledgeselectioninput.h"
#include "havok/cloth/setup/types/hclvertexfloatinput.h"
#include "havok/cloth/setup/types/hclvertexselectioninput.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/source/cloth/cloth/constraint/hclconstraintsettype.h"

class hclClothSetupExecution;
class hclConstraintSet;
class hclSimClothData;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkVector4f;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkResult;
template <class T, class U> class hkArray;

class hclStandardLinkSetupObject : public hclConstraintSetSetupObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hclStandardLinkSetupObject);
    static const hkClass &staticClass();
    hclStandardLinkSetupObject(hkFinishLoadedObjectFlag flag) :
        hclConstraintSetSetupObject(flag),
        m_name(flag),
        m_simulationMesh(flag),
        m_vertexSelection(flag),
        m_edgeSelection(flag),
        m_stiffness(flag),
        m_allowedCompression(flag),
        m_allowedStretching(flag) {
    }
    hclStandardLinkSetupObject(const hclSimulationSetupMesh *);
    virtual ~hclStandardLinkSetupObject();
    virtual const char *getName() const;
    virtual hclConstraintSetType getConstraintSetType() const;
    virtual hkResult _createConstraintSets(hclSimClothData *, hclClothSetupExecution &, hkArray<hclConstraintSet *, hkContainerHeapAllocator> &) const;
    static void _setupStandardLinkConstraintSetLink(const unsigned short, const unsigned short, const hclSimClothData *, const hkArray<hkVector4f, hkContainerHeapAllocator> &, const hkArray<float, hkContainerHeapAllocator> &, hclStandardLinkConstraintSet::Link &, bool);
    static const hkInternalClassMember Members[];
    hkStringPtr m_name;
    hkRefPtr<const hclSimulationSetupMesh> m_simulationMesh;
    hclVertexSelectionInput m_vertexSelection;
    hclEdgeSelectionInput m_edgeSelection;
    hkBool m_ignoreHiddenEdges;
    hclVertexFloatInput m_stiffness;
    hclVertexFloatInput m_allowedCompression;
    hclVertexFloatInput m_allowedStretching;
};
