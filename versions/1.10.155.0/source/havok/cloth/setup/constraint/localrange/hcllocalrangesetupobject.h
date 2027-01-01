#pragma once
#include "havok/cloth/cloth/constraint/localrange/hcllocalrangeconstraintset.h"
#include "havok/cloth/setup/constraint/hclconstraintsetsetupobject.h"
#include "havok/cloth/setup/setupmesh/simulation/hclsimulationsetupmesh.h"
#include "havok/cloth/setup/types/hclvertexfloatinput.h"
#include "havok/cloth/setup/types/hclvertexselectioninput.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/source/cloth/cloth/constraint/hclconstraintsettype.h"

class hclBufferSetupObject;
class hclClothSetupExecution;
class hclConstraintSet;
class hclSimClothData;
class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkResult;
template <class T, class U> class hkArray;

class hclLocalRangeSetupObject : public hclConstraintSetSetupObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hclLocalRangeSetupObject);
    static const hkClass &staticClass();
    hclLocalRangeSetupObject(hkFinishLoadedObjectFlag flag) :
        hclConstraintSetSetupObject(flag),
        m_name(flag),
        m_simulationMesh(flag),
        m_vertexSelection(flag),
        m_maximumDistance(flag),
        m_minNormalDistance(flag),
        m_maxNormalDistance(flag) {
    }
    hclLocalRangeSetupObject(const hclSimulationSetupMesh *);
    virtual ~hclLocalRangeSetupObject();
    virtual const char *getName() const;
    virtual hclConstraintSetType getConstraintSetType() const;
    virtual hkResult _createConstraintSets(hclSimClothData *, hclClothSetupExecution &, hkArray<hclConstraintSet *, hkContainerHeapAllocator> &) const;
    static const hkInternalClassMember Members[];
    hkStringPtr m_name;
    hkRefPtr<const hclSimulationSetupMesh> m_simulationMesh;
    hclBufferSetupObject *m_referenceBufferSetup;
    hclVertexSelectionInput m_vertexSelection;
    hclVertexFloatInput m_maximumDistance;
    hclVertexFloatInput m_minNormalDistance;
    hclVertexFloatInput m_maxNormalDistance;
    float m_stiffness;
    hkEnum<hclLocalRangeConstraintSet::ShapeType, unsigned int> m_localRangeShape;
    hkBool m_useMinNormalDistance;
    hkBool m_useMaxNormalDistance;
};
