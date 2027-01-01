#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/geometryutilities/mesh/hkmeshshape.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkMatrix4f;
class hkStringPtr;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkMeshSection;

class hkSkinBinding : public hkMeshShape {
public:
    static const hkClass &staticClass();
    HK_DECLARE_CLASS_ALLOCATOR(hkSkinBinding);
    hkSkinBinding(hkFinishLoadedObjectFlag);
    hkSkinBinding(hkMeshShape *, const hkMatrix4f *, const hkStringPtr *, int);
    virtual int getNumSections() const;
    virtual void lockSection(int, unsigned char, hkMeshSection &) const;
    virtual void unlockSection(const hkMeshSection &) const;
    virtual const char *getName() const;
    virtual void setName(const char *);
    virtual const hkClass *getClassType() const;
    int findBone(const char *) const;
    const hkMeshShape *getSkin() const;
    hkMeshShape *accessSkin();
    int getNumBones() const;
    const hkMatrix4f *getWorldFromBoneTransform() const;
    const hkStringPtr *getBoneNames() const;
    hkStringPtr *accessBoneNames();
    static const hkInternalClassMember Members[];
protected:
    hkRefPtr<hkMeshShape> m_skin;
    hkArray<hkMatrix4f, hkContainerHeapAllocator> m_worldFromBoneTransforms;
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_boneNames;
};
