#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/cloth/cloth/buffer/hclbufferlayout.h"

class hclBuffer;
class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
struct hclBufferUsage;
struct hkInternalClassMember;

class hclBufferDefinition : public hkReferencedObject {
public:
    virtual hkBool checkBufferValidity(const hclBuffer *) const;
    virtual hkBool checkBufferValidity(const hclBuffer *, const hclBufferUsage &) const;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hclBufferDefinition(hkFinishLoadedObjectFlag);
    hclBufferDefinition();
    static const hkInternalClassMember Members[0];
    hkStringPtr m_name;  // 0x10
    int m_type;  // 0x18
    int m_subType;  // 0x1c
    unsigned int m_numVertices;  // 0x20
    unsigned int m_numTriangles;  // 0x24
    hclBufferLayout m_bufferLayout;  // 0x28
};
