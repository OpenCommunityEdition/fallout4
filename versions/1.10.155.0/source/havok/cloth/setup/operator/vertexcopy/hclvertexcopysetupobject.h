#pragma once
#include "havok/cloth/setup/buffer/hclbuffersetupobject.h"
#include "havok/cloth/setup/operator/hcloperatorsetupobject.h"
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

class hclVertexCopySetupObject : public hclOperatorSetupObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hclVertexCopySetupObject);
    static const hkClass &staticClass();
    hclVertexCopySetupObject(hkFinishLoadedObjectFlag flag) :
        hclOperatorSetupObject(flag),
        m_name(flag),
        m_inputBufferSetupObject(flag),
        m_outputBufferSetupObject(flag) {
    }
    hclVertexCopySetupObject();
    virtual ~hclVertexCopySetupObject();
    virtual const hkClass *getClassType() const;
    virtual const char *getName() const;
    virtual hkResult _createOperators(hclClothSetupExecution &, hkArray<hclOperator *, hkContainerHeapAllocator> &) const;
protected:
    hkResult _getBufferIndices(const hclOperator *, hclClothSetupExecution &, unsigned int, unsigned int, unsigned int &, unsigned int &) const;
public:
    static const hkInternalClassMember Members[];
    hkStringPtr m_name;
    hkRefPtr<const hclBufferSetupObject> m_inputBufferSetupObject;
    hkRefPtr<const hclBufferSetupObject> m_outputBufferSetupObject;
    hkBool m_copyNormals;
};
