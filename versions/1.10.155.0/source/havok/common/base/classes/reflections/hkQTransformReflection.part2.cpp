#include "f4_common.h"
#include <cstdint>

// @f4 0x141de8b90
// finishLoadedObjecthkQTransform   hkqtransformreflection.cpp:63
namespace f4m_141de8ba0 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkQTransform_f() {
}
}   // namespace f4m_141de8ba0

// @f4 0x141de8ba0
// cleanupLoadedObjecthkQTransform   hkqtransformreflection.cpp:69
namespace f4m_141de8bb0 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkQTransform_f() {
}
}   // namespace f4m_141de8bb0

// @f4 0x142b00960
// `dynamic initializer for 'hkQTransformClass''   hkqtransformreflection.cpp:53
namespace f4m_142b00970 {
void hkClass_ctor(void* record, const char* name, void* parent, uint32_t size, void* first, int firstCount, void* second, int secondCount, void* third, int thirdCount, void* fourth, void* fifth, int sixthCount, int flags);

extern char hkQTransformClass_f;
extern char hkQTransformfClass;

// Static initializer: registers the hkQTransform class description.
void init_hkQTransformClass()
{
    hkClass_ctor(&hkQTransformClass_f, "hkQTransform", &hkQTransformfClass, 0x20, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2);
}
}   // namespace f4m_142b00970
