#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"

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

class hclBufferSetupObject : public hkReferencedObject {
public:
    virtual const hclSetupMesh *getSetupMesh() const = 0;
    virtual const char *getName() const = 0;
    virtual hkResult _createMeshBufferDefinitions(hclClothSetupExecution &, hkArray<hclBufferDefinition *, hkContainerHeapAllocator> &) const = 0;
    virtual hkBool hasNormals(const hclClothSetupExecution &, int) const = 0;
    virtual hkBool hasTangents(const hclClothSetupExecution &, int) const = 0;
    virtual hkBool hasBiTangents(const hclClothSetupExecution &, int) const = 0;
    virtual hkBool hasTriangles() const = 0;
    HK_DECLARE_CLASS_ALLOCATOR(hclBufferSetupObject);
    static const hkClass &staticClass();
    hclBufferSetupObject(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag) {}
    hclBufferSetupObject() {}
    virtual const hkClass *getClassType() const;
    static const hkInternalClassMember Members[];
};
