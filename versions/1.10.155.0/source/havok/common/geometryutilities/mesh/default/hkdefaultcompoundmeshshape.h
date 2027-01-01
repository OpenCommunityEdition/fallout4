#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/geometryutilities/mesh/hkmeshbody.h"
#include "havok/common/geometryutilities/mesh/hkmeshshape.h"
#include "havok/common/geometryutilities/mesh/indexedtransformset/hkindexedtransformset.h"

class hkBool;
class hkClass;
class hkMatrix4f;
class hkMeshShape;
class hkMeshSystem;
class hkMeshVertexBuffer;
struct hkContainerHeapAllocator;
struct hkIndexedTransformSetCinfo;
struct hkMeshSection;
struct hkMeshSectionCinfo;
struct hkResult;

class hkDefaultCompoundMeshShape : public hkMeshShape {
public:
    struct MeshSection {
        int m_shapeIndex;
        int m_sectionIndex;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkDefaultCompoundMeshShape);
    hkDefaultCompoundMeshShape(const hkMeshShape *const *, const hkMatrix4f *, int);
    virtual ~hkDefaultCompoundMeshShape();
    virtual int getNumSections() const;
    virtual void lockSection(int, unsigned char, hkMeshSection &) const;
    virtual void unlockSection(const hkMeshSection &) const;
    virtual const hkClass *getClassType() const;
    static void createTransformIndexedShapeList(hkMeshSystem *, const hkMeshSectionCinfo *, int, hkArray<const hkMeshShape *, hkContainerHeapAllocator> &);
    static hkBool hasIndexTransforms(const hkMeshSectionCinfo *, int);
    static hkDefaultCompoundMeshShape *createTransformIndexedShape(hkMeshSystem *, const hkMeshSectionCinfo *, int);
    hkArray<const hkMeshShape *, hkContainerHeapAllocator> m_shapes;
    hkArray<hkMatrix4f, hkContainerHeapAllocator> m_defaultChildTransforms;
    hkArray<MeshSection, hkContainerHeapAllocator> m_sections;
};

class hkDefaultCompoundMeshBody : public hkMeshBody {
public:
    virtual void setIndexedInverseTransforms(int, const hkMatrix4f *, int);
    virtual void ensureInverseTransforms();
    HK_DECLARE_CLASS_ALLOCATOR(hkDefaultCompoundMeshBody);
    hkDefaultCompoundMeshBody(hkMeshSystem *, const hkDefaultCompoundMeshShape *, const hkMatrix4f &, hkIndexedTransformSetCinfo *);
    virtual ~hkDefaultCompoundMeshBody();
    virtual const hkClass *getClassType() const;
    virtual const hkMeshShape *getMeshShape() const;
    virtual void getTransform(hkMatrix4f &) const;
    virtual void setTransform(const hkMatrix4f &);
    virtual hkResult setPickingData(int, void *);
    virtual hkMeshVertexBuffer *getVertexBuffer(int);
    virtual int getNumIndexedTransforms() {
        if (m_transformSet)
            return m_transformSet->m_matrices.getSize();
        return 0;
    }
    virtual void setIndexedTransforms(int, const hkMatrix4f *, int);
    virtual void getIndexedTransforms(int, hkMatrix4f *, int);
    virtual void getIndexedInverseTransforms(int, hkMatrix4f *, int);
    virtual void completeUpdate(const hkMatrix4f &);
    virtual void completeUpdate();
    void addToSystem(hkMeshSystem *);
    void removeFromSystem(hkMeshSystem *);
    const hkArray<hkMeshBody *, hkContainerHeapAllocator> &getChildBodies() const;
protected:
    void _update();
    hkArray<hkMeshBody *, hkContainerHeapAllocator> m_bodies;
    hkMatrix4f m_transform;
    const hkDefaultCompoundMeshShape *m_shape;
    hkRefPtr<hkIndexedTransformSet> m_transformSet;
    hkBool m_transformIsDirty;
    hkBool m_transformSetUpdated;
};
