#pragma once
#include "havok/cloth/setup/buffer/hclbuffersetupobject.h"
#include "havok/cloth/setup/operator/hcloperatorsetupobject.h"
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

class hclBlendSetupObject : public hclOperatorSetupObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hclBlendSetupObject);
    static const hkClass &staticClass();
    hclBlendSetupObject(hkFinishLoadedObjectFlag flag) :
        hclOperatorSetupObject(flag),
        m_name(flag),
        m_A(flag),
        m_B(flag),
        m_C(flag),
        m_vertexSelection(flag),
        m_blendWeights(flag) {
    }
    hclBlendSetupObject();
    virtual ~hclBlendSetupObject();
    virtual const hkClass *getClassType() const;
    virtual const char *getName() const;
    virtual hkResult _createOperators(hclClothSetupExecution &, hkArray<hclOperator *, hkContainerHeapAllocator> &) const;
    static const hkInternalClassMember Members[];
    hkStringPtr m_name;
    hkRefPtr<hclBufferSetupObject> m_A;
    hkRefPtr<hclBufferSetupObject> m_B;
    hkRefPtr<hclBufferSetupObject> m_C;
    hclVertexSelectionInput m_vertexSelection;
    hclVertexFloatInput m_blendWeights;
    hkBool m_mapToScurve;
    hkBool m_blendNormals;
    hkBool m_blendTangents;
    hkBool m_blendBitangents;
};
