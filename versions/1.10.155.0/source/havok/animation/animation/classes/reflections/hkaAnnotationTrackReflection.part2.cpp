#include "f4_common.h"
#include <new>
#include <intrin.h>

// @f4 0x141a68d40
// finishLoadedObjecthkaAnnotationTrackAnnotation   hkaannotationtrackreflection.cpp:67
namespace f4m_141a68d50 {
class hkFinishLoadedObjectFlag { public: int m_finishing; };
class hkStringPtr {
public:
    hkStringPtr(hkFinishLoadedObjectFlag f);
    const char* m_stringAndFlag;
};
struct NamedEntry {
    NamedEntry(hkFinishLoadedObjectFlag f) : m_name(f) {}
    uint64_t m_id;          // 00
    hkStringPtr m_name;     // 08
};

// Havok type-info finishLoadedObject callback
void finishLoadedObjecthkaAnnotationTrackAnnotation_f(void* p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    ::new (p) NamedEntry(f);
}
}   // namespace f4m_141a68d50

// @f4 0x141a68d70
// finishLoadedObjecthkaAnnotationTrack   hkaannotationtrackreflection.cpp:120
namespace f4m_141a68d80 {
class hkFinishLoadedObjectFlag { public: int m_finishing; };
class hkStringPtr {
public:
    hkStringPtr(hkFinishLoadedObjectFlag f);
    const char* m_stringAndFlag;
};

// Havok type-info finishLoadedObject callback
void finishLoadedObjecthkaAnnotationTrack_f(void* p, int finishing) {
    hkFinishLoadedObjectFlag f;
    f.m_finishing = finishing;
    ::new (p) hkStringPtr(f);
}
}   // namespace f4m_141a68d80
