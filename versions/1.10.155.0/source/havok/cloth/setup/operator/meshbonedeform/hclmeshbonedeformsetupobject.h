#pragma once
#include "havok/cloth/setup/buffer/hclbuffersetupobject.h"
#include "havok/cloth/setup/operator/hcloperatorsetupobject.h"
#include "havok/cloth/setup/transformset/hcltransformsetsetupobject.h"
#include "havok/cloth/setup/types/hcltriangleselectioninput.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkrefptr.h"

class hclClothSetupExecution;
class hclOperator;
class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkResult;

class hclMeshBoneDeformSetupObject : public hclOperatorSetupObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hclMeshBoneDeformSetupObject);
    static const hkClass &staticClass();
    hclMeshBoneDeformSetupObject(hkFinishLoadedObjectFlag flag) :
        hclOperatorSetupObject(flag),
        m_name(flag),
        m_inputBufferSetupObject(flag),
        m_inputTriangleSelection(flag),
        m_outputTransformSetSetupObject(flag),
        m_deformedBones(flag) {
    }
    hclMeshBoneDeformSetupObject();
    virtual ~hclMeshBoneDeformSetupObject();
    void setDeformedBonesToAll();
    virtual const hkClass *getClassType() const;
    virtual const char *getName() const;
    virtual hkResult _createOperators(hclClothSetupExecution &, hkArray<hclOperator *, hkContainerHeapAllocator> &) const;
protected:
    void _createMeshBoneDeformOperators(hclClothSetupExecution &, unsigned int, hkArray<hclOperator *, hkContainerHeapAllocator> &) const;
public:
    static const hkInternalClassMember Members[];
    hkStringPtr m_name;
    hkRefPtr<const hclBufferSetupObject> m_inputBufferSetupObject;
    hclTriangleSelectionInput m_inputTriangleSelection;
    hkRefPtr<const hclTransformSetSetupObject> m_outputTransformSetSetupObject;
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_deformedBones;
    unsigned int m_maxTrianglesPerBone;
    float m_minimumTriangleWeight;
};
