#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hclClothSetupExecution;
class hclTransformSetDefinition;
class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkMatrix4f;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
template <class T, class U> class hkArray;

class hclTransformSetSetupObject : public hkReferencedObject {
public:
    virtual const char *getName() const = 0;
    virtual const char *getSkeletonName() const = 0;
    virtual void getSetupTransforms(hkArray<hkMatrix4f, hkContainerHeapAllocator> &) const = 0;
    virtual unsigned int getNumberOfTransforms() const = 0;
    virtual const char *getTransformName(unsigned int) const = 0;
    virtual int getTransformParentIndex(unsigned int) const = 0;
    virtual hclTransformSetDefinition *_createTransformSetDefinition(const hclClothSetupExecution &) const = 0;
    virtual void setWrappedTransformSetSetupObject(const hclTransformSetSetupObject *);
    virtual const hclTransformSetSetupObject *getWrappedTransformSetSetupObject() const;
    HK_DECLARE_CLASS_ALLOCATOR(hclTransformSetSetupObject);
    static const hkClass &staticClass();
    int findTransformByName(const char *) const;
    hkBool isValid() const;
    hclTransformSetSetupObject(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag) {}
    hclTransformSetSetupObject() {}
    static const hkInternalClassMember Members[];
};
