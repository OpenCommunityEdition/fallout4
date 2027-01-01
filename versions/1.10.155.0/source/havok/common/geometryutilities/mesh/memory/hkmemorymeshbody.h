#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/geometryutilities/mesh/hkmeshbody.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkIndexedTransformSet;
class hkMeshShape;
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
    virtual const hkMeshShape *getMeshShape() const;
    virtual void getTransform(hkMatrix4f &) const;
    virtual void setTransform(const hkMatrix4f &);
    virtual hkResult setPickingData(int, void *);
    virtual hkMeshVertexBuffer *getVertexBuffer(int);
    virtual int getNumIndexedTransforms();
    virtual void setIndexedTransforms(int, const hkMatrix4f *, int);
    virtual void getIndexedTransforms(int, hkMatrix4f *, int);
    virtual void getIndexedInverseTransforms(int, hkMatrix4f *, int);
    virtual const short *getIndexTransformsOrder() const;
    virtual const hkStringPtr *getIndexTransformNames() const;
    virtual const hkMeshBoneIndexMapping *getIndexMappings() const;
    virtual int getNumIndexMappings() const;
    virtual void completeUpdate(const hkMatrix4f &);
    virtual void completeUpdate();
    virtual const char *getName() const;
    virtual void setName(const char *);
    static const hkInternalClassMember Members[];
protected:
    hkMatrix4f m_transform;
    hkRefPtr<hkIndexedTransformSet> m_transformSet;
    hkRefPtr<const hkMeshShape> m_shape;
    hkArray<hkMeshVertexBuffer *, hkContainerHeapAllocator> m_vertexBuffers;
    hkStringPtr m_name;
};
