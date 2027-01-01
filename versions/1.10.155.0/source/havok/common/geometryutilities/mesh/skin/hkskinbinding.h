#pragma once
#include "havok/common/geometryutilities/mesh/hkmeshshape.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkMatrix4f;
class hkStringPtr;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkMeshSection;

class hkSkinBinding : public hkMeshShape {
public:
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkSkinBinding(hkFinishLoadedObjectFlag);
    hkSkinBinding(hkMeshShape *, const hkMatrix4f *, const hkStringPtr *, int);
    virtual int getNumSections() const;
    virtual void lockSection(int, unsigned char, hkMeshSection &) const;
    virtual void unlockSection(const hkMeshSection &) const;
    virtual const char * getName() const;
    virtual void setName(const char *);
    virtual const hkClass * getClassType() const;
    int findBone(const char *) const;
    const hkMeshShape * getSkin() const;
    hkMeshShape * accessSkin();
    int getNumBones() const;
    const hkMatrix4f * getWorldFromBoneTransform() const;
    const hkStringPtr * getBoneNames() const;
    hkStringPtr * accessBoneNames();
    static const hkInternalClassMember Members[0];
protected:
    hkRefPtr<hkMeshShape> m_skin;  // 0x10
    hkArray<hkMatrix4f, hkContainerHeapAllocator> m_worldFromBoneTransforms;  // 0x18
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_boneNames;  // 0x28
};
