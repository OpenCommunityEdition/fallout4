#pragma once
#include "havok/cloth/cloth/operator/meshmeshdeform/hclmeshmeshdeformoperator.h"
#include "havok/cloth/setup/buffer/hclbuffersetupobject.h"
#include "havok/cloth/setup/operator/hcloperatorsetupobject.h"
#include "havok/cloth/setup/types/hcltriangleselectioninput.h"
#include "havok/cloth/setup/types/hclvertexfloatinput.h"
#include "havok/cloth/setup/types/hclvertexselectioninput.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"

class hclClothSetupExecution;
class hclOperator;
class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkResult;
template <class T, class U> class hkArray;

class hclMeshMeshDeformSetupObject : public hclOperatorSetupObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hclMeshMeshDeformSetupObject);
    static const hkClass &staticClass();
    hclMeshMeshDeformSetupObject(hkFinishLoadedObjectFlag flag) :
        hclOperatorSetupObject(flag),
        m_name(flag),
        m_inputBufferSetupObject(flag),
        m_inputTriangleSelection(flag),
        m_outputBufferSetupObject(flag),
        m_outputVertexSelection(flag),
        m_influenceRadiusPerVertex(flag) {
    }
    hclMeshMeshDeformSetupObject();
    virtual ~hclMeshMeshDeformSetupObject();
    virtual const hkClass *getClassType() const;
    virtual const char *getName() const;
    virtual hkResult _createOperators(hclClothSetupExecution &, hkArray<hclOperator *, hkContainerHeapAllocator> &) const;
protected:
    void _createMeshMeshDeformOperators(hclClothSetupExecution &, unsigned int, unsigned int, hkArray<hclOperator *, hkContainerHeapAllocator> &) const;
public:
    static const hkInternalClassMember Members[];
    hkStringPtr m_name;
    hkRefPtr<const hclBufferSetupObject> m_inputBufferSetupObject;
    hclTriangleSelectionInput m_inputTriangleSelection;
    hkRefPtr<const hclBufferSetupObject> m_outputBufferSetupObject;
    hclVertexSelectionInput m_outputVertexSelection;
    hclVertexFloatInput m_influenceRadiusPerVertex;
    hkEnum<hclMeshMeshDeformOperator::ScaleNormalBehaviour, unsigned int> m_scaleNormalBehaviour;
    unsigned int m_maxTrianglesPerVertex;
    float m_minimumTriangleWeight;
    hkBool m_deformNormals;
    hkBool m_deformTangents;
    hkBool m_deformBiTangents;
    hkBool m_useMeshTopology;
};
