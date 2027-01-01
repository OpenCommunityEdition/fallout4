#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/geometryutilities/mesh/hkmeshshape.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkQTransformf;
class hkSkinnedMeshShape;
class hkSkinnedRefMeshShape;
class hkVector4f;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkMeshSection;
struct hkQTransform;

class hkSkinnedRefMeshShape : public hkMeshShape {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkSkinnedRefMeshShape);
    static const hkClass &staticClass();
    hkSkinnedRefMeshShape(hkFinishLoadedObjectFlag);
    hkSkinnedRefMeshShape(hkSkinnedMeshShape *);
    hkSkinnedRefMeshShape(hkSkinnedMeshShape *, const short *, const hkQTransformf *, int);
    virtual ~hkSkinnedRefMeshShape();
    hkSkinnedMeshShape *getSkinnedMeshShape() const;
    void setSkinnedMeshShape(hkSkinnedMeshShape *);
    const hkArray<short, hkContainerHeapAllocator> &getBones() const;
    const hkQTransform *getTransforms() const;
    static hkSkinnedRefMeshShape *create(const hkMeshShape *const *, const hkQTransformf *, int);
    virtual int getNumSections() const;
    virtual void lockSection(int, unsigned char, hkMeshSection &) const;
    virtual void unlockSection(const hkMeshSection &) const;
    virtual const char *getName() const;
    virtual void setName(const char *);
    virtual const hkClass *getClassType() const;
    static const hkInternalClassMember Members[];
protected:
    hkRefPtr<hkSkinnedMeshShape> m_skinnedMeshShape;
    hkArray<short, hkContainerHeapAllocator> m_bones;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_localFromRootTransforms;
    hkStringPtr m_name;
};
