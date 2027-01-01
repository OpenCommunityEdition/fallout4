#include "f4_common.h"
#include "BSFixedString.h"
#include <string.h>
#include <intrin.h>

// @f4 0x142b4e200
// `dynamic initializer for 'BSFadeNodeCuller::ms_RTTI''   bsfadenodeculler.cpp:26
namespace f4m_142b4e210 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSFadeNodeCuller_ms_RTTI;
extern TypeInfo NiCullingProcess_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSFadeNodeCuller type by name.  src: STRING "BSFadeNodeCuller"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSFadeNodeCuller_ms_RTTI, "BSFadeNodeCuller", &NiCullingProcess_ms_RTTI);
}
}   // namespace f4m_142b4e210
