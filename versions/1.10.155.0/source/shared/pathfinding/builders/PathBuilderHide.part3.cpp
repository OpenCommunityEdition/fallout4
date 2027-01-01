#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x142a66d80
// PathBuilderHide::`dynamic initializer for 'autoRegisterPathBuilderHidePath''   pathbuilderhide.cpp:37
namespace f4m_142a66d90 {
extern char PathBuilderHide_autoRegisterPathBuilderHidePath;
int PathingRequestHide_GetClassType();
void AutoRegisterPathBuilderFactory_ctor(void* apThis, int aiValue);
void PathBuilderHide_destroy_autoRegisterPathBuilderHidePath();
int atexit_f(void (*apFunc)());

void PathBuilderHide_init_autoRegisterPathBuilderHidePath()
{
	AutoRegisterPathBuilderFactory_ctor(&PathBuilderHide_autoRegisterPathBuilderHidePath, PathingRequestHide_GetClassType());
	atexit_f(PathBuilderHide_destroy_autoRegisterPathBuilderHidePath);
}
}   // namespace f4m_142a66d90

// @f4 0x142bbe7d0
// PathBuilderHide::`dynamic atexit destructor for 'autoRegisterPathBuilderHidePath''
namespace f4m_142bbe7e0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d00;
extern void* PathBuilderHide_autoRegisterPathBuilderHidePath;

void PathBuilderHide_destroy_autoRegisterPathBuilderHidePath()
{
    PathBuilderHide_autoRegisterPathBuilderHidePath = &DAT_142c69d00;
}
}   // namespace f4m_142bbe7e0
