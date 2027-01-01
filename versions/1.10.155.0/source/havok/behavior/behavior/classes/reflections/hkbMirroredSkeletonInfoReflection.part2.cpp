#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x1419b5d80
// finishLoadedObjecthkbMirroredSkeletonInfo   hkbmirroredskeletoninforeflection.cpp:96
namespace f4m_1419b5d90 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142de86e8;

void finishLoadedObjecthkbMirroredSkeletonInfo_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142de86e8;
    }
}
}   // namespace f4m_1419b5d90

// @f4 0x1419b5da0
// cleanupLoadedObjecthkbMirroredSkeletonInfo   hkbmirroredskeletoninforeflection.cpp:102
namespace f4m_1419b5db0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbMirroredSkeletonInfo_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1419b5db0

// @f4 0x1419b5db0
// getVtablehkbMirroredSkeletonInfo   hkbmirroredskeletoninforeflection.cpp:106
namespace f4m_1419b5dc0 {
extern unsigned char DAT_142de86e8[];

void* getVtablehkbMirroredSkeletonInfo_f()
{
    return DAT_142de86e8;
}
}   // namespace f4m_1419b5dc0

// @f4 0x142ae5760
// `dynamic initializer for 'hkbMirroredSkeletonInfoClass''   hkbmirroredskeletoninforeflection.cpp:86
namespace f4m_142ae5770 {
// Havok type-info registration for hkbMirroredSkeletonInfo.  src: reasoned name (the
// binary has hkxSparselyAnimatedBool_Register; this fills the same kind of info record).
extern void* hkbMirroredSkeletonInfoClass_f;
extern void* hkReferencedObjectClass_f;
extern void* hkbMirroredSkeletonInfoClass_Members;
extern void* hkbMirroredSkeletonInfo_Default;

extern void* hkClass_ctor(void* info, const char* name, void* vtable, uint32_t size,
                           uint64_t a5, uint32_t a6, uint64_t a7, uint32_t a8,
                           void* a9, uint32_t a10, void* a11, uint64_t a12,
                           uint32_t a13, uint32_t a14);

void hkbMirroredSkeletonInfo_Register()
{
    hkClass_ctor(&hkbMirroredSkeletonInfoClass_f, "hkbMirroredSkeletonInfo", &hkReferencedObjectClass_f, 0x40,
                  0, 0, 0, 0, &hkbMirroredSkeletonInfoClass_Members, 3, &hkbMirroredSkeletonInfo_Default, 0, 0, 1);
}
}   // namespace f4m_142ae5770

// @f4 0x142ae57d0
// `dynamic initializer for 'hkbMirroredSkeletonInfoTypeInfo''   hkbmirroredskeletoninforeflection.cpp:128
namespace f4m_142ae57e0 {
extern const char* hkbMirroredSkeletonInfoTypeInfo_f;
extern const char* DAT_145b09698;
extern void* DAT_145b096a0;
extern void* DAT_145b096a8;
extern void* DAT_145b096b0;
extern unsigned __int64 DAT_145b096b8;
void* getVtablehkbMirroredSkeletonInfo_f();
void finishLoadedObjecthkbMirroredSkeletonInfo_f(void* apObject);
void cleanupLoadedObjecthkbMirroredSkeletonInfo_f(void* apObject);

void init_hkbMirroredSkeletonInfoTypeInfo()
{
	void* pType = getVtablehkbMirroredSkeletonInfo_f();
	hkbMirroredSkeletonInfoTypeInfo_f = "hkbMirroredSkeletonInfo";
	DAT_145b09698 = "!hkbMirroredSkeletonInfo";
	DAT_145b096a0 = finishLoadedObjecthkbMirroredSkeletonInfo_f;
	DAT_145b096a8 = cleanupLoadedObjecthkbMirroredSkeletonInfo_f;
	DAT_145b096b0 = pType;
	DAT_145b096b8 = 0x40;
}
}   // namespace f4m_142ae57e0
