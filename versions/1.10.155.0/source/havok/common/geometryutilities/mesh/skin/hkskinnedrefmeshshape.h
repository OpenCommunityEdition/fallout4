#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/geometryutilities/mesh/hkmeshshape.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkSkinnedRefMeshShape(hkFinishLoadedObjectFlag);
    hkSkinnedRefMeshShape(hkSkinnedMeshShape *);
    hkSkinnedRefMeshShape(hkSkinnedMeshShape *, const short *, const hkQTransformf *, int);
    virtual ~hkSkinnedRefMeshShape();
    hkSkinnedMeshShape * getSkinnedMeshShape() const;
    void setSkinnedMeshShape(hkSkinnedMeshShape *);
    const hkArray<short, hkContainerHeapAllocator> & getBones() const;
    const hkQTransform * getTransforms() const;
    static hkSkinnedRefMeshShape * create(const hkMeshShape * const *, const hkQTransformf *, int);
    virtual int getNumSections() const;
    virtual void lockSection(int, unsigned char, hkMeshSection &) const;
    virtual void unlockSection(const hkMeshSection &) const;
    virtual const char * getName() const;
    virtual void setName(const char *);
    virtual const hkClass * getClassType() const;
    static const hkInternalClassMember Members[0];
protected:
    hkRefPtr<hkSkinnedMeshShape> m_skinnedMeshShape;  // 0x10
    hkArray<short, hkContainerHeapAllocator> m_bones;  // 0x18
    hkArray<hkVector4f, hkContainerHeapAllocator> m_localFromRootTransforms;  // 0x28
    hkStringPtr m_name;  // 0x38
};
