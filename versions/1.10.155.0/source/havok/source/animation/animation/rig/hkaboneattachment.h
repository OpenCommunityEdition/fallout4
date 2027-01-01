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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkaBoneAttachment(hkFinishLoadedObjectFlag);
    hkaBoneAttachment();
    static const hkInternalClassMember Members[0];
    hkStringPtr m_originalSkeletonName;  // 0x10
    hkMatrix4f m_boneFromAttachment;  // 0x20
    hkRefVariant m_attachment;  // 0x60
    hkStringPtr m_name;  // 0x68
    short m_boneIndex;  // 0x70
};
