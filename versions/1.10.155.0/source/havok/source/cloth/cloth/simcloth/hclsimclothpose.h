#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkVector4f;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hclSimClothPose : public hkReferencedObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hclSimClothPose);
    static const hkClass & staticClass();
    hclSimClothPose(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag), m_name(flag), m_positions(flag) {}
    hclSimClothPose() {}
    virtual ~hclSimClothPose() {}
    static const hkInternalClassMember Members[0];
    hkStringPtr m_name;  // 0x10
    hkArray<hkVector4f, hkContainerHeapAllocator> m_positions;  // 0x18
};
