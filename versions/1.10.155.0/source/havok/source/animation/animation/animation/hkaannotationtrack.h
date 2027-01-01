#pragma once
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
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        Annotation(hkFinishLoadedObjectFlag);
        Annotation();
        static const hkInternalClassMember Members[0];
        float m_time;  // 0x0
        hkStringPtr m_text;  // 0x8
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkaAnnotationTrack(hkFinishLoadedObjectFlag);
    hkaAnnotationTrack(const hkaAnnotationTrack &);
    hkaAnnotationTrack();
    static const hkInternalClassMember Members[0];
    hkStringPtr m_trackName;  // 0x0
    hkArray<hkaAnnotationTrack::Annotation, hkContainerHeapAllocator> m_annotations;  // 0x8
};
