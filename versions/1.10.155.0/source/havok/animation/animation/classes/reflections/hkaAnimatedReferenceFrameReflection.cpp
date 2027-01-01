#include "f4_common.h"
#include <stdint.h>

// @f4 0x142ae7e80
// `dynamic initializer for 'hkaAnimatedReferenceFrameClass''   hkaanimatedreferenceframereflection.cpp:73
namespace f4m_142ae7e90 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hkaAnimatedReferenceFrameClass_f[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkaAnimatedReferenceFrameEnums[];
extern unsigned char hkaAnimatedReferenceFrameClass_Members[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hkaAnimatedReferenceFrameClass()
{
    hkClass_ctor(hkaAnimatedReferenceFrameClass_f, "hkaAnimatedReferenceFrame", hkReferencedObjectClass_f, 24,
                  0, 0, hkaAnimatedReferenceFrameEnums, 1, hkaAnimatedReferenceFrameClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142ae7e90
