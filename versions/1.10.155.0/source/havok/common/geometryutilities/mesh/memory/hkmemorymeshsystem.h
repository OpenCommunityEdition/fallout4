#pragma once
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/geometryutilities/mesh/hkmeshmaterialregistry.h"
#include "havok/common/geometryutilities/mesh/hkmeshsystem.h"

class hkClass;
class hkMatrix4f;
class hkMeshBody;
class hkMeshMaterial;
class hkMeshShape;
class hkMeshTexture;
class hkMeshVertexBuffer;
struct hkContainerHeapAllocator;
struct hkIndexedTransformSetCinfo;
struct hkMeshSectionCinfo;
struct hkQTransform;
struct hkVertexFormat;

class hkMemoryMeshSystem : public hkMeshSystem {
public:
    virtual hkMeshVertexBuffer *createSkinnedVertexBuffer(const hkVertexFormat &, int);
    HK_DECLARE_CLASS_ALLOCATOR(hkMemoryMeshSystem);
    hkMemoryMeshSystem();
    virtual ~hkMemoryMeshSystem();
    virtual hkMeshMaterialRegistry *getMaterialRegistry() const;
    virtual hkMeshShape *createShape(const hkMeshSectionCinfo *, int);
    virtual hkMeshShape *createCompoundShape(const hkMeshShape *const *, const hkQTransform *, int);
    virtual hkMeshShape *createCompoundShape(const hkMeshShape *const *, const hkMatrix4f *, int);
    virtual hkMeshBody *createBody(const hkMeshShape *, const hkMatrix4f &, hkIndexedTransformSetCinfo *);
    virtual hkMeshVertexBuffer *createVertexBuffer(const hkMeshVertexBuffer *, int);
    virtual hkMeshVertexBuffer *createVertexBuffer(const hkVertexFormat &, int);
    virtual void findSuitableVertexFormat(const hkVertexFormat &, hkVertexFormat &);
    virtual void addBody(hkMeshBody *);
    virtual void removeBody(hkMeshBody *);
    virtual hkMeshMaterial *createMaterial();
    virtual hkMeshMaterial *cloneMaterial(const hkMeshMaterial *);
    virtual hkMeshTexture *createTexture();
    virtual void update() {}
    virtual void freeResources();
    virtual const hkClass *getClassType() const;
    bool isSkinnedFormat(const hkVertexFormat &);
    void setMaterialRegistry(hkMeshMaterialRegistry *);
protected:
    hkPointerMap<hkMeshBody *, int, hkContainerHeapAllocator> m_bodies;
    hkRefPtr<hkMeshMaterialRegistry> m_materialRegistry;
};
