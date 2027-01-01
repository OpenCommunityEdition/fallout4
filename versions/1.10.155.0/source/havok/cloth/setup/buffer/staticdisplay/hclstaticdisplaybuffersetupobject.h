#pragma once
#include "havok/cloth/setup/buffer/hclbuffersetupobject.h"
#include "havok/cloth/setup/setupmesh/hclsetupmesh.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkrefptr.h"

class hclBufferDefinition;
class hclClothSetupExecution;
class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkResult;
template <class T, class U> class hkArray;

class hclStaticDisplayBufferSetupObject : public hclBufferSetupObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hclStaticDisplayBufferSetupObject);
    static const hkClass &staticClass();
    hclStaticDisplayBufferSetupObject(hkFinishLoadedObjectFlag flag) : hclBufferSetupObject(flag), m_setupMesh(flag), m_name(flag) {}
    hclStaticDisplayBufferSetupObject(const hclSetupMesh *);
    virtual ~hclStaticDisplayBufferSetupObject();
    virtual const hkClass *getClassType() const;
    virtual const char *getName() const;
    virtual const hclSetupMesh *getSetupMesh() const;
    virtual hkBool hasNormals(const hclClothSetupExecution &, int) const;
    virtual hkBool hasTangents(const hclClothSetupExecution &, int) const;
    virtual hkBool hasBiTangents(const hclClothSetupExecution &, int) const;
    virtual hkBool hasTriangles() const;
    virtual hkResult _createMeshBufferDefinitions(hclClothSetupExecution &, hkArray<hclBufferDefinition *, hkContainerHeapAllocator> &) const;
    static const hkInternalClassMember Members[];
    hkRefPtr<const hclSetupMesh> m_setupMesh;
    hkStringPtr m_name;
};
