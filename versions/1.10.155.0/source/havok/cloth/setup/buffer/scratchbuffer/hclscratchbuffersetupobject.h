#pragma once
#include "havok/cloth/setup/buffer/hclbuffersetupobject.h"
#include "havok/cloth/setup/setupmesh/hclsetupmesh.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"

class hclBufferDefinition;
class hclClothSetupExecution;
class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkResult;
template <class T, class U> class hkArray;

class hclScratchBufferSetupObject : public hclBufferSetupObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hclScratchBufferSetupObject);
    static const hkClass &staticClass();
    hclScratchBufferSetupObject(hkFinishLoadedObjectFlag flag) : hclBufferSetupObject(flag), m_name(flag), m_setupMesh(flag) {}
    hclScratchBufferSetupObject(const hclSetupMesh *);
    virtual ~hclScratchBufferSetupObject();
    virtual const hkClass *getClassType() const;
    virtual const char *getName() const;
    virtual const hclSetupMesh *getSetupMesh() const;
    virtual hkBool hasNormals(const hclClothSetupExecution &, int) const;
    virtual hkBool hasTangents(const hclClothSetupExecution &, int) const;
    virtual hkBool hasBiTangents(const hclClothSetupExecution &, int) const;
    virtual hkBool hasTriangles() const;
    virtual hkResult _createMeshBufferDefinitions(hclClothSetupExecution &, hkArray<hclBufferDefinition *, hkContainerHeapAllocator> &) const;
    static const hkInternalClassMember Members[];
    hkStringPtr m_name;
    hkRefPtr<const hclSetupMesh> m_setupMesh;
    hkBool m_storeNormals;
    hkBool m_storeTangentsAndBiTangents;
    hkBool m_storeTriangles;
};
