#pragma once
#include "havok/cloth/setup/buffer/hclbuffersetupobject.h"
#include "havok/cloth/setup/simcloth/hclsimclothsetupobject.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"

class hclBufferDefinition;
class hclClothSetupExecution;
class hclSetupMesh;
class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkResult;
template <class T, class U> class hkArray;

class hclSimClothBufferSetupObject : public hclBufferSetupObject {
public:
    enum Type {
        SIM_CLOTH_MESH_CURRENT_POSITIONS,
        SIM_CLOTH_MESH_PREVIOUS_POSITIONS,
        SIM_CLOTH_MESH_ORIGINAL_POSE,
    };
    HK_DECLARE_CLASS_ALLOCATOR(hclSimClothBufferSetupObject);
    static const hkClass &staticClass();
    hclSimClothBufferSetupObject(hkFinishLoadedObjectFlag flag) : hclBufferSetupObject(flag), m_name(flag), m_simClothSetupObject(flag) {}
    hclSimClothBufferSetupObject(const hclSimClothSetupObject *);
    virtual ~hclSimClothBufferSetupObject();
    virtual const hkClass *getClassType() const;
    virtual const char *getName() const;
    virtual const hclSetupMesh *getSetupMesh() const;
    virtual hkBool hasNormals(const hclClothSetupExecution &, int) const;
    virtual hkBool hasTangents(const hclClothSetupExecution &, int) const;
    virtual hkBool hasBiTangents(const hclClothSetupExecution &, int) const;
    virtual hkBool hasTriangles() const;
    virtual hkResult _createMeshBufferDefinitions(hclClothSetupExecution &, hkArray<hclBufferDefinition *, hkContainerHeapAllocator> &) const;
    static const hkInternalClassMember Members[];
    hkEnum<Type, unsigned int> m_type;
    hkStringPtr m_name;
    hkRefPtr<const hclSimClothSetupObject> m_simClothSetupObject;
};
