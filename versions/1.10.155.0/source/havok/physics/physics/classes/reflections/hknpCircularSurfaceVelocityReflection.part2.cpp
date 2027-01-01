#include "f4_common.h"


// @f4 0x141e043f0
// finishLoadedObjecthknpCircularSurfaceVelocity   hknpcircularsurfacevelocityreflection.cpp:69
namespace f4m_141e04400 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e8f380;

void finishLoadedObjecthknpCircularSurfaceVelocity_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e8f380;
    }
}
}   // namespace f4m_141e04400

// @f4 0x141e04410
// cleanupLoadedObjecthknpCircularSurfaceVelocity   hknpcircularsurfacevelocityreflection.cpp:75
namespace f4m_141e04420 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpCircularSurfaceVelocity_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e04420

// @f4 0x141e04420
// getVtablehknpCircularSurfaceVelocity   hknpcircularsurfacevelocityreflection.cpp:79
namespace f4m_141e04430 {
// src: reasoned name

extern unsigned char DAT_142e8f380[];

void* getVtablehknpCircularSurfaceVelocity_f()
{
    return DAT_142e8f380;
}
}   // namespace f4m_141e04430

// @f4 0x141e04430
// hknpCircularSurfaceVelocity::hknpCircularSurfaceVelocity   hknpcircularsurfacevelocity.h:29
namespace f4m_141e04440 {
struct DispatchObject141e04440 { const void* dispatch; };
extern const char DAT_142e8f380[];

DispatchObject141e04440* hknpCircularSurfaceVelocity_ctor(DispatchObject141e04440* self)
{
    self->dispatch = DAT_142e8f380;
    return self;
}
}   // namespace f4m_141e04440

// @f4 0x141e04440
// hknpSurfaceVelocity::hknpSurfaceVelocity   hknpsurfacevelocity.h:44
namespace f4m_141e04450 {
struct DispatchObject141e04450 { const void* dispatch; };
extern const char DAT_142dba648[];

DispatchObject141e04450* hknpSurfaceVelocity_ctor(DispatchObject141e04450* self)
{
    self->dispatch = DAT_142dba648;
    return self;
}
}   // namespace f4m_141e04450

// @f4 0x142b0fca0
// `dynamic initializer for 'hknpCircularSurfaceVelocityClass''   hknpcircularsurfacevelocityreflection.cpp:59
namespace f4m_142b0fcb0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hknpCircularSurfaceVelocityClass_Members[];
extern unsigned char hknpSurfaceVelocityClass[];
extern unsigned char hknpCircularSurfaceVelocityClass_f[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hknpCircularSurfaceVelocityClass()
{
    hkClass_ctor(hknpCircularSurfaceVelocityClass_f, "hknpCircularSurfaceVelocity", hknpSurfaceVelocityClass, 0x40,
                  0, 0, 0, 0, hknpCircularSurfaceVelocityClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b0fcb0

// @f4 0x142b0fd10
// `dynamic initializer for 'hknpCircularSurfaceVelocityTypeInfo''   hknpcircularsurfacevelocityreflection.cpp:101
namespace f4m_142b0fd20 {
extern const char* hknpCircularSurfaceVelocityTypeInfo_f;
extern const char* DAT_146574058;
extern void* DAT_146574060;
extern void* DAT_146574068;
extern void* DAT_146574070;
extern unsigned __int64 DAT_146574078;
void* getVtablehknpCircularSurfaceVelocity_f();
void finishLoadedObjecthknpCircularSurfaceVelocity_f(void* apObject);
void cleanupLoadedObjecthknpCircularSurfaceVelocity_f(void* apObject);

void init_hknpCircularSurfaceVelocityTypeInfo()
{
	void* pType = getVtablehknpCircularSurfaceVelocity_f();
	hknpCircularSurfaceVelocityTypeInfo_f = "hknpCircularSurfaceVelocity";
	DAT_146574058 = "!hknpCircularSurfaceVelocity";
	DAT_146574060 = finishLoadedObjecthknpCircularSurfaceVelocity_f;
	DAT_146574068 = cleanupLoadedObjecthknpCircularSurfaceVelocity_f;
	DAT_146574070 = pType;
	DAT_146574078 = 0x40;
}
}   // namespace f4m_142b0fd20
