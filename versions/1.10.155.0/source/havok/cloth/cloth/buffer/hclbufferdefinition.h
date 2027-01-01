#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/cloth/cloth/buffer/hclbufferlayout.h"

enum hclBufferType {
    HCL_BUFFER_TYPE_INVALID,
    HCL_BUFFER_TYPE_CLOTH_CURRENT_POSITIONS,
    HCL_BUFFER_TYPE_CLOTH_PREVIOUS_POSITIONS,
    HCL_BUFFER_TYPE_CLOTHDATA_POSE,
    HCL_BUFFER_TYPE_DISPLAY,
    HCL_BUFFER_TYPE_STATIC_DISPLAY,
    HCL_BUFFER_TYPE_SCRATCH_BUFFER,
    HCL_BUFFER_TYPE_SHADOW,
    HCL_BUFFER_TYPE_STATIC_SHADOW,
    HCL_BUFFER_TYPE_USER_0 = 100,
    HCL_BUFFER_TYPE_USER_1,
};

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
    HK_DECLARE_CLASS_ALLOCATOR(hclBufferDefinition);
    static const hkClass & staticClass();
    hclBufferDefinition(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag), m_name(flag), m_bufferLayout(flag) {}
    hclBufferDefinition();
    static const hkInternalClassMember Members[0];
    hkStringPtr m_name;  // 0x10
    int m_type;  // 0x18
    int m_subType;  // 0x1c
    unsigned int m_numVertices;  // 0x20
    unsigned int m_numTriangles;  // 0x24
    hclBufferLayout m_bufferLayout;  // 0x28
};
