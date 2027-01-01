#pragma once
#include "havok/common/base/types/hkbasetypes.h"

class hkClass;
struct hkInternalClassMember;

struct hclBufferUsage {
    enum Component {
        COMPONENT_POSITION,
        COMPONENT_NORMAL,
        COMPONENT_TANGENT,
        COMPONENT_BITANGENT,
    };
    enum InternalFlags {
        USAGE_NONE,
        USAGE_READ,
        USAGE_WRITE,
        USAGE_FULL_WRITE = 4,
        USAGE_READ_BEFORE_WRITE = 8,
    };
    static const hkClass & staticClass();
    hclBufferUsage();
    hkBool isComponentRead(hclBufferUsage::Component) const;
    hkBool isComponentWritten(hclBufferUsage::Component) const;
    hkBool isComponentFullyWritten(hclBufferUsage::Component) const;
    hkBool isComponentReadBeforeWrite(hclBufferUsage::Component) const;
    hkBool isComponentUsed(hclBufferUsage::Component aeComponent) const { return hkBool(m_perComponentFlags[aeComponent] != 0); }
    hkBool areTrianglesRead() const { return m_trianglesRead; }
    void clear() {
        m_perComponentFlags[0] = 0;
        m_perComponentFlags[1] = 0;
        m_perComponentFlags[2] = 0;
        m_perComponentFlags[3] = 0;
        m_trianglesRead = false;
    }
    static const hkInternalClassMember Members[0];
    unsigned char m_perComponentFlags[4];  // 0x0
    hkBool m_trianglesRead;  // 0x4
};
