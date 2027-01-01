#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkaAnimationPreviewColorContainer : public hkReferencedObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkaAnimationPreviewColorContainer);
    static const hkClass & staticClass();
    hkaAnimationPreviewColorContainer(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag), m_previewColor(flag) {}
    hkaAnimationPreviewColorContainer() {}
    virtual ~hkaAnimationPreviewColorContainer();
    void newPreviewColor(unsigned int);
    static const hkInternalClassMember Members[0];
    hkArray<unsigned int, hkContainerHeapAllocator> m_previewColor;  // 0x10
};
