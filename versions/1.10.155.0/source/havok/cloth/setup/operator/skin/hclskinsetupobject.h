#pragma once
#include "havok/cloth/setup/buffer/hclbuffersetupobject.h"
#include "havok/cloth/setup/operator/hcloperatorsetupobject.h"
#include "havok/cloth/setup/transformset/hcltransformsetsetupobject.h"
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

class hclSkinSetupObject : public hclOperatorSetupObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hclSkinSetupObject);
    static const hkClass &staticClass();
    hclSkinSetupObject(hkFinishLoadedObjectFlag flag) :
        hclOperatorSetupObject(flag),
        m_name(flag),
        m_transformSetSetup(flag),
        m_referenceBufferSetup(flag),
        m_outputBufferSetup(flag),
        m_vertexSelection(flag) {
    }
    hclSkinSetupObject();
    virtual ~hclSkinSetupObject();
    virtual const hkClass *getClassType() const;
    virtual const char *getName() const;
    virtual hkResult _createOperators(hclClothSetupExecution &, hkArray<hclOperator *, hkContainerHeapAllocator> &) const;
    static const hkInternalClassMember Members[];
    hkStringPtr m_name;
    hkRefPtr<const hclTransformSetSetupObject> m_transformSetSetup;
    hkRefPtr<const hclBufferSetupObject> m_referenceBufferSetup;
    hkRefPtr<const hclBufferSetupObject> m_outputBufferSetup;
    hclVertexSelectionInput m_vertexSelection;
    hkBool m_skinNormals;
    hkBool m_skinTangents;
    hkBool m_skinBiTangents;
    hkBool m_useDualQuaternionMethod;
};
