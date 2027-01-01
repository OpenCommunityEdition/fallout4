#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1429af9e0
// `dynamic initializer for 'BSTransformExtra::TagS''   bstransformextra.cpp:15
namespace f4m_1429af9f0 {
struct BSFixedString;
extern BSFixedString BSTransformExtra_TagS;
void BSFixedString_ctor(BSFixedString* string, const char* text);
void destroy_TagS();
int atexit_f(void (*function)());

// Builds the global "TFM" string and schedules its release.  src: STRING "TFM"
int init_TagS()
{
    BSFixedString_ctor(&BSTransformExtra_TagS, "TFM");
    return atexit_f(destroy_TagS);
}
}   // namespace f4m_1429af9f0

// @f4 0x1429afa10
// `dynamic initializer for 'BSTransformExtra::ms_RTTI''   bstransformextra.cpp:13
namespace f4m_1429afa20 {
extern "C" {
void NiRTTI_ctor(void* a, const char* name, void* c);
extern uint8_t BSTransformExtra_ms_RTTI;
extern uint8_t NiExtraData_ms_RTTI;
}

// src: string BSTransformExtra; registers this Gamebryo type.
void RegisterType_BSTransformExtra()
{
    NiRTTI_ctor(&BSTransformExtra_ms_RTTI, "BSTransformExtra", &NiExtraData_ms_RTTI);
}
}   // namespace f4m_1429afa20

// @f4 0x142b59be0
// `dynamic atexit destructor for 'BSTransformExtra::TagS''
namespace f4m_142b59bf0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSTransformExtra_TagS;
void BSFixedString_dtor(void *object);

void destroy_TagS() { BSFixedString_dtor(&BSTransformExtra_TagS); }
}   // namespace f4m_142b59bf0
