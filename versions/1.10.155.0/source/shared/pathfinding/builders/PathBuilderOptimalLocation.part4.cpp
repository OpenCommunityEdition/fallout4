#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <type_traits>
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x142a66f20
// PathBuilderOptimalLocation::`dynamic initializer for 'autoRegisterPathBuilderOptimalLocationPath''   pathbuilderoptimallocation.cpp:36
namespace f4m_142a66f30 {
extern char PathBuilderOptimalLocation_autoRegisterPathBuilderOptimalLocationPath;
int PathingRequestOptimalLocation_GetClassType();
void AutoRegisterPathBuilderFactory_ctor(void* apThis, int aiValue);
void PathBuilderOptimalLocation_destroy_autoRegisterPathBuilderOptimalLocationPath();
int atexit_f(void (*apFunc)());

void PathBuilderOptimalLocation_init_autoRegisterPathBuilderOptimalLocationPath()
{
	AutoRegisterPathBuilderFactory_ctor(&PathBuilderOptimalLocation_autoRegisterPathBuilderOptimalLocationPath, PathingRequestOptimalLocation_GetClassType());
	atexit_f(PathBuilderOptimalLocation_destroy_autoRegisterPathBuilderOptimalLocationPath);
}
}   // namespace f4m_142a66f30

// @f4 0x142bbe7f0
// PathBuilderOptimalLocation::`dynamic atexit destructor for 'autoRegisterPathBuilderOptimalLocationPath''
namespace f4m_142bbe800 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d00;
extern void* PathBuilderOptimalLocation_autoRegisterPathBuilderOptimalLocationPath;

void PathBuilderOptimalLocation_destroy_autoRegisterPathBuilderOptimalLocationPath()
{
    PathBuilderOptimalLocation_autoRegisterPathBuilderOptimalLocationPath = &DAT_142c69d00;
}
}   // namespace f4m_142bbe800
