#pragma once
#include "havok/common/base/object/hkreferencedobject.h"

class hkMatrix4f;
class hkMeshBody;
class hkMeshMaterial;
class hkMeshMaterialRegistry;
class hkMeshShape;
class hkMeshTexture;
class hkMeshVertexBuffer;
struct hkIndexedTransformSetCinfo;
struct hkMeshSectionCinfo;
struct hkQTransform;
struct hkVertexFormat;

class hkMeshSystem : public hkReferencedObject {
public:
    virtual hkMeshMaterialRegistry * getMaterialRegistry() const = 0;
    virtual hkMeshShape * createShape(const hkMeshSectionCinfo *, int) = 0;
    virtual hkMeshShape * createCompoundShape(const hkMeshShape * const *, const hkMatrix4f *, int) = 0;
    virtual hkMeshShape * createCompoundShape(const hkMeshShape * const *, const hkQTransform *, int);
    virtual hkMeshBody * createBody(const hkMeshShape *, const hkMatrix4f &, hkIndexedTransformSetCinfo *) = 0;
    virtual hkMeshVertexBuffer * createVertexBuffer(const hkVertexFormat &, int) = 0;
    virtual hkMeshVertexBuffer * createVertexBuffer(const hkMeshVertexBuffer *, int);
    virtual void findSuitableVertexFormat(const hkVertexFormat &, hkVertexFormat &) = 0;
    virtual hkMeshMaterial * createMaterial() = 0;
    virtual hkMeshMaterial * cloneMaterial(const hkMeshMaterial *) = 0;
    virtual hkMeshTexture * createTexture() = 0;
    virtual void addBody(hkMeshBody *) = 0;
    virtual void removeBody(hkMeshBody *) = 0;
    virtual void update() = 0;
    virtual void freeResources() = 0;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
};
