#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/geometryutilities/mesh/hkmeshbody.h"
#include "havok/common/geometryutilities/mesh/hkmeshshape.h"
#include "havok/common/geometryutilities/mesh/indexedtransformset/hkindexedtransformset.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkMeshSystem;
class hkMeshVertexBuffer;
struct hkContainerHeapAllocator;
struct hkIndexedTransformSetCinfo;
struct hkInternalClassMember;
struct hkMeshBoneIndexMapping;
struct hkResult;

class hkMemoryMeshBody : public hkMeshBody {
public:
    static const hkClass &staticClass();
    HK_DECLARE_CLASS_ALLOCATOR(hkMemoryMeshBody);
    hkMemoryMeshBody(hkFinishLoadedObjectFlag);
    hkMemoryMeshBody(hkMeshSystem *, const hkMeshShape *, const hkMatrix4f &, hkIndexedTransformSetCinfo *);
    virtual ~hkMemoryMeshBody();
    virtual const hkMeshShape *getMeshShape() const { return m_shape; }
    virtual void getTransform(hkMatrix4f &transform) const { transform = m_transform; }
    virtual void setTransform(const hkMatrix4f &transform) { m_transform = transform; }
    virtual hkResult setPickingData(int id, void *data) { return HK_FAILURE; }
    virtual hkMeshVertexBuffer *getVertexBuffer(int sectionIndex) { return m_vertexBuffers[sectionIndex]; }
    virtual int getNumIndexedTransforms() { return m_transformSet ? m_transformSet->getNumMatrices() : 0; }
    virtual void setIndexedTransforms(int startIndex, const hkMatrix4f *matrices, int numMatrices) {
        m_transformSet->setMatrices(startIndex, matrices, numMatrices);
    }

    virtual void getIndexedTransforms(int startIndex, hkMatrix4f *matrices, int numMatrices) {
        m_transformSet->getMatrices(startIndex, matrices, numMatrices);
    }

    virtual void getIndexedInverseTransforms(int startIndex, hkMatrix4f *matrices, int numMatrices) {
        m_transformSet->getInverseMatrices(startIndex, matrices, numMatrices);
    }

    virtual const short *getIndexTransformsOrder() const { return &m_transformSet->m_matricesOrder[0]; }
    virtual const hkStringPtr *getIndexTransformNames() const { return &m_transformSet->m_matricesNames[0]; }
    virtual const hkMeshBoneIndexMapping *getIndexMappings() const { return &m_transformSet->m_indexMappings[0]; }
    virtual int getNumIndexMappings() const {
        if (!m_transformSet)
            return 0;
        return m_transformSet->m_indexMappings.getSize();
    }
    virtual void completeUpdate(const hkMatrix4f &transform) {}
    virtual void completeUpdate() {}
    virtual const char *getName() const { return m_name; }
    virtual void setName(const char *name) { m_name = name; }
    static const hkInternalClassMember Members[];
protected:
    hkMatrix4f m_transform;
    hkRefPtr<hkIndexedTransformSet> m_transformSet;
    hkRefPtr<const hkMeshShape> m_shape;
    hkArray<hkMeshVertexBuffer *, hkContainerHeapAllocator> m_vertexBuffers;
    hkStringPtr m_name;
};
