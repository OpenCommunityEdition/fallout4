#include "f4_common.h"
#include <cstdint>
#include "hkPlanarPrelude.h"
#include <new>
#include <stdint.h>

// @f4 0x141a68d60
// cleanupLoadedObjecthkaAnnotationTrackAnnotation   hkaannotationtrackreflection.cpp:73
namespace f4m_141a68d70 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void hkStringPtr_dtor(void*);

void cleanupLoadedObjecthkaAnnotationTrackAnnotation_f(Object* apArg1)
{
    hkStringPtr_dtor(&apArg1->m8);
}
}   // namespace f4m_141a68d70

// @f4 0x141a68d90
// cleanupLoadedObjecthkaAnnotationTrack   hkaannotationtrackreflection.cpp:126
namespace f4m_141a68da0 {
void hkaAnnotationTrack_dtor();

void cleanupLoadedObjecthkaAnnotationTrack_f(void)
{
    hkaAnnotationTrack_dtor();
    return;
}
}   // namespace f4m_141a68da0

// @f4 0x141a68da0
// hkArray<hkaAnnotationTrack::Annotation,hkContainerHeapAllocator>::hkArray<hkaAnnotationTrack::Annotation,hkContainerHeapAllocator>   hkarray.h:327
namespace f4m_141a68db0 {
// src: PC_PDB_2019 0x141a68db0  hkArrayBase<hkaAnnotationTrack::Annotation>::hkArrayBase<hkaAnnotationTrack::Annotation>(hkFinishLoadedObjectFlag f)
struct hkArray_ctor
{
    hkArray_ctor();
};

hkArray_ctor::hkArray_ctor()
{
}
}   // namespace f4m_141a68db0

// @f4 0x141a68db0
// hkArrayBase<hkaAnnotationTrack::Annotation>::hkArrayBase<hkaAnnotationTrack::Annotation>   hkarray.h:291
namespace f4m_141a68dc0 {
// src: PC_PDB_2019 0x141a68dc0  hkArrayBase<hkaAnnotationTrack::Annotation>::hkArrayBase<hkaAnnotationTrack::Annotation>(hkFinishLoadedObjectFlag f)
struct hkArrayBase_ctor
{
    hkArrayBase_ctor();
};

hkArrayBase_ctor::hkArrayBase_ctor()
{
}
}   // namespace f4m_141a68dc0

// @f4 0x141a68dc0
// hkaAnnotationTrack::Annotation::Annotation   hkaannotationtrack.h:44
namespace f4m_141a68dd0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void hkStringPtr_ctor(void*);

void* hkaAnnotationTrack_Annotation_ctor(Object* apArg1)
{
    hkStringPtr_ctor(&apArg1->m8);
    return apArg1;
}
}   // namespace f4m_141a68dd0

// @f4 0x141a68de0
// hkaAnnotationTrack::hkaAnnotationTrack   hkaannotationtrack.h:60
namespace f4m_141a68df0 {
void hkStringPtr_ctor(void*);

void* hkaAnnotationTrack_ctor(void* apArg1)
{
    hkStringPtr_ctor(apArg1);
    return apArg1;
}
}   // namespace f4m_141a68df0

// @f4 0x142ae7dc0
// `dynamic initializer for 'hkaAnnotationTrackAnnotationClass''   hkaannotationtrackreflection.cpp:57
namespace f4m_142ae7dd0 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkaAnnotationTrackAnnotationClass_f;
extern hkClassMember const hkaAnnotationTrack_AnnotationClass_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkaAnnotationTrackAnnotation"); named like the bound hkClassInit_ siblings
void hkClassInit_hkaAnnotationTrackAnnotation()
{
    hkClass_ctor(&hkaAnnotationTrackAnnotationClass_f, "hkaAnnotationTrackAnnotation", 0, 0x10, 0, 0, 0, 0, hkaAnnotationTrack_AnnotationClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142ae7dd0

// @f4 0x142ae7e20
// `dynamic initializer for 'hkaAnnotationTrackClass''   hkaannotationtrackreflection.cpp:110
namespace f4m_142ae7e30 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkaAnnotationTrackClass_f;
extern hkClassMember const hkaAnnotationTrackClass_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkaAnnotationTrack"); named like the bound hkClassInit_ siblings
void hkClassInit_hkaAnnotationTrack()
{
    hkClass_ctor(&hkaAnnotationTrackClass_f, "hkaAnnotationTrack", 0, 0x18, 0, 0, 0, 0, hkaAnnotationTrackClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142ae7e30
