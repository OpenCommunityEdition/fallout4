#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkrefvariant.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

class hkaBoneAttachment : public hkReferencedObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkaBoneAttachment);
    static const hkClass & staticClass();

    hkaBoneAttachment(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag), m_originalSkeletonName(flag), m_attachment(flag), m_name(flag) {}

    hkaBoneAttachment() : m_boneIndex(-1) {}
    static const hkInternalClassMember Members[0];
    hkStringPtr m_originalSkeletonName;  // 0x10
    hkMatrix4f m_boneFromAttachment;  // 0x20
    hkRefVariant m_attachment;  // 0x60
    hkStringPtr m_name;  // 0x68
    short m_boneIndex;  // 0x70
};
