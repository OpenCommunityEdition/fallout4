#pragma once
#include "havok/cloth/setup/transformset/hcltransformsetsetupobject.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hclClothSetupExecution;
class hclTransformSetDefinition;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkMatrix4f;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
template <class T, class U> class hkArray;

class hclNamedTransformSetSetupObject : public hclTransformSetSetupObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hclNamedTransformSetSetupObject);
    static const hkClass &staticClass();
    hclNamedTransformSetSetupObject(hkFinishLoadedObjectFlag flag) : hclTransformSetSetupObject(flag), m_name(flag), m_skelName(flag) {}
    hclNamedTransformSetSetupObject();
    virtual ~hclNamedTransformSetSetupObject();
    void setName(const char *);
    void setSkeletonName(const char *);
    virtual const char *getName() const;
    virtual const char *getSkeletonName() const;
    virtual void getSetupTransforms(hkArray<hkMatrix4f, hkContainerHeapAllocator> &) const;
    virtual unsigned int getNumberOfTransforms() const;
    virtual const char *getTransformName(unsigned int) const;
    virtual int getTransformParentIndex(unsigned int) const;
    virtual hclTransformSetDefinition *_createTransformSetDefinition(const hclClothSetupExecution &) const;
    virtual void setWrappedTransformSetSetupObject(const hclTransformSetSetupObject *);
    virtual const hclTransformSetSetupObject *getWrappedTransformSetSetupObject() const;
    static const hkInternalClassMember Members[];
protected:
    hkStringPtr m_name;
    hkStringPtr m_skelName;
    const hclTransformSetSetupObject *m_transformSet;
};
