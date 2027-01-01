#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/object/hkreferencedobject.h"

enum hclTransformSetType {
    HCL_TRANSFORMSET_TYPE_INVALID,
    HCL_TRANSFORMSET_TYPE_ANIMATION,
    HCL_TRANSFORMSET_TYPE_USER_0 = 100,
    HCL_TRANSFORMSET_TYPE_USER_1,
};

class hclTransformSet;
class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

class hclTransformSetDefinition : public hkReferencedObject {
public:
    virtual hkBool checkTransformSetValidity(const hclTransformSet *) const;
    HK_DECLARE_CLASS_ALLOCATOR(hclTransformSetDefinition);
    static const hkClass & staticClass();
    hclTransformSetDefinition(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag), m_name(flag) {}
    hclTransformSetDefinition();
    static const hkInternalClassMember Members[0];
    hkStringPtr m_name;  // 0x10
    int m_type;  // 0x18
    unsigned int m_numTransforms;  // 0x1c
};
