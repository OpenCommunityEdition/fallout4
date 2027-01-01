#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <stdint.h>
#include <intrin.h>
#include <cstdint>

// @f4 0x141e12700
// finishLoadedObjecthkaAnimationPreviewColorContainer   hkaanimationpreviewcolorreflection.cpp:66
namespace f4m_141e12710 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e98300;

void finishLoadedObjecthkaAnimationPreviewColorContainer_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e98300;
    }
}
}   // namespace f4m_141e12710

// @f4 0x141e12720
// cleanupLoadedObjecthkaAnimationPreviewColorContainer   hkaanimationpreviewcolorreflection.cpp:72
namespace f4m_141e12730 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkaAnimationPreviewColorContainer_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e12730

// @f4 0x141e12730
// getVtablehkaAnimationPreviewColorContainer   hkaanimationpreviewcolorreflection.cpp:76
namespace f4m_141e12740 {
extern unsigned char DAT_142e98300[];

void* getVtablehkaAnimationPreviewColorContainer_f()
{
    return DAT_142e98300;
}
}   // namespace f4m_141e12740

// @f4 0x142b13d00
// `dynamic initializer for 'hkaAnimationPreviewColorContainerClass''   hkaanimationpreviewcolorreflection.cpp:56
namespace f4m_142b13d10 {
// Havok reflection class object; hkClass_ctor is its constructor (hkClass::hkClass), called here by the
// static initializer of the class object (a defined global cannot be bound by f4check, so it is declared extern).
struct hkClass_142b13d10
{
    void hkClass_ctor(const char* name, const hkClass_142b13d10* parent, int objectSize,
                       const void* interfaces, int numInterfaces, const void* enums, int numEnums,
                       const void* members, int numMembers, const void* defaults,
                       const void* attributes, uint32_t flags, int version);
};

extern hkClass_142b13d10 hkaAnimationPreviewColorContainerClass_f;     // hkaAnimationPreviewColorContainerClass
extern hkClass_142b13d10 hkReferencedObjectClass_f;     // hkReferencedObjectClass
extern char hkaAnimationPreviewColorContainerClass_Members;                  // its member table

// Static initializer of hkaAnimationPreviewColorContainerClass.
void init_hkaAnimationPreviewColorContainerClass()
{
    hkaAnimationPreviewColorContainerClass_f.hkClass_ctor("hkaAnimationPreviewColorContainer", &hkReferencedObjectClass_f, 0x20,
                                0, 0, 0, 0, &hkaAnimationPreviewColorContainerClass_Members, 1, 0, 0, 0, 1);
}
}   // namespace f4m_142b13d10

// @f4 0x142b13d70
// `dynamic initializer for 'hkaAnimationPreviewColorContainerTypeInfo''   hkaanimationpreviewcolorreflection.cpp:98
namespace f4m_142b13d80 {
extern const char* hkaAnimationPreviewColorContainerTypeInfo_f;
extern const char* DAT_146576c58;
extern void* DAT_146576c60;
extern void* DAT_146576c68;
extern void* DAT_146576c70;
extern unsigned __int64 DAT_146576c78;
void* getVtablehkaAnimationPreviewColorContainer_f();
void finishLoadedObjecthkaAnimationPreviewColorContainer_f(void* apObject);
void cleanupLoadedObjecthkaAnimationPreviewColorContainer_f(void* apObject);

void init_hkaAnimationPreviewColorContainerTypeInfo()
{
	void* pType = getVtablehkaAnimationPreviewColorContainer_f();
	hkaAnimationPreviewColorContainerTypeInfo_f = "hkaAnimationPreviewColorContainer";
	DAT_146576c58 = "!hkaAnimationPreviewColorContainer";
	DAT_146576c60 = finishLoadedObjecthkaAnimationPreviewColorContainer_f;
	DAT_146576c68 = cleanupLoadedObjecthkaAnimationPreviewColorContainer_f;
	DAT_146576c70 = pType;
	DAT_146576c78 = 0x20;
}
}   // namespace f4m_142b13d80
