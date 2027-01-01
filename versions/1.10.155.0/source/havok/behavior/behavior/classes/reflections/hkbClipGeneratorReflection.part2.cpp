#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x142ae2bc0
// `dynamic initializer for 'hkbClipGeneratorEchoClass''   hkbclipgeneratorreflection.cpp:97
namespace f4m_142ae2bd0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hkbClipGenerator_EchoClass_Members[];
extern unsigned char hkbClipGeneratorEchoClass_f[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hkbClipGeneratorEchoClass()
{
    hkClass_ctor(hkbClipGeneratorEchoClass_f, "hkbClipGeneratorEcho", 0, 16,
                  0, 0, 0, 0, hkbClipGenerator_EchoClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142ae2bd0
