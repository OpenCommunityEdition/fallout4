#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkaAnnotationTrack;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkaAnnotationTrack {
public:
    struct Annotation {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Annotation);
        static const hkClass & staticClass();
        Annotation(hkFinishLoadedObjectFlag flag) : m_text(flag) {}
        Annotation();
        static const hkInternalClassMember Members[0];
        float m_time;  // 0x0
        hkStringPtr m_text;  // 0x8
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkaAnnotationTrack);
    static const hkClass & staticClass();
    hkaAnnotationTrack(hkFinishLoadedObjectFlag flag) : m_trackName(flag), m_annotations(flag) {}
    hkaAnnotationTrack(const hkaAnnotationTrack &);
    hkaAnnotationTrack() {}
    static const hkInternalClassMember Members[0];
    hkStringPtr m_trackName;  // 0x0
    hkArray<hkaAnnotationTrack::Annotation, hkContainerHeapAllocator> m_annotations;  // 0x8
};
