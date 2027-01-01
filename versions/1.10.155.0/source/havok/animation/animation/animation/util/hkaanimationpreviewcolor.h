#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkaAnimationPreviewColorContainer : public hkReferencedObject {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkaAnimationPreviewColorContainer(hkFinishLoadedObjectFlag);
    hkaAnimationPreviewColorContainer();
    virtual ~hkaAnimationPreviewColorContainer();
    void newPreviewColor(unsigned int);
    static const hkInternalClassMember Members[0];
    hkArray<unsigned int, hkContainerHeapAllocator> m_previewColor;  // 0x10
};
