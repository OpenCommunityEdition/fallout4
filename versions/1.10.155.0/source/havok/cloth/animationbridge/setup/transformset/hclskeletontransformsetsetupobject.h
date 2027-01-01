#pragma once
#include "havok/cloth/setup/transformset/hcltransformsetsetupobject.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/source/animation/animation/rig/hkaskeleton.h"

class hclClothSetupExecution;
class hclTransformSetDefinition;
class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
template <class T, class U> class hkArray;

class hclSkeletonTransformSetSetupObject : public hclTransformSetSetupObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hclSkeletonTransformSetSetupObject);
    static const hkClass &staticClass();
    hclSkeletonTransformSetSetupObject(hkFinishLoadedObjectFlag flag) : hclTransformSetSetupObject(flag), m_name(flag), m_skeleton(flag) {}
    hclSkeletonTransformSetSetupObject(const hkaSkeleton *);
    virtual const char *getName() const;
    virtual const char *getSkeletonName() const;
    virtual void getSetupTransforms(hkArray<hkMatrix4f, hkContainerHeapAllocator> &) const;
    virtual unsigned int getNumberOfTransforms() const;
    virtual const char *getTransformName(unsigned int) const;
    virtual int getTransformParentIndex(unsigned int) const;
    virtual hclTransformSetDefinition *_createTransformSetDefinition(const hclClothSetupExecution &) const;
    static const hkInternalClassMember Members[];
    hkStringPtr m_name;
    hkRefPtr<const hkaSkeleton> m_skeleton;
    hkMatrix4f m_worldFromModel;
};
