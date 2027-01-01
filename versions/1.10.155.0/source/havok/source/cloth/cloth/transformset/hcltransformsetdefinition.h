#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hclTransformSet;
class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

class hclTransformSetDefinition : public hkReferencedObject {
public:
    virtual hkBool checkTransformSetValidity(const hclTransformSet *) const;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hclTransformSetDefinition(hkFinishLoadedObjectFlag);
    hclTransformSetDefinition();
    static const hkInternalClassMember Members[0];
    hkStringPtr m_name;  // 0x10
    int m_type;  // 0x18
    unsigned int m_numTransforms;  // 0x1c
};
