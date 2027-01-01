#include "f4_common.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include "BSTArray.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <new>

// @f4 0x142af83c0
// `dynamic initializer for 'bhkWorldM::ms_RTTI''   bhkworldm.cpp:12
namespace f4m_142af83d0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration bhkWorldM_ms_RTTI;
extern TypeInfo bhkWorld_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the bhkWorldM type by name.  src: STRING "bhkWorldM"
void init_ms_RTTI()
{
    NiRTTI_ctor(&bhkWorldM_ms_RTTI, "bhkWorldM", &bhkWorld_ms_RTTI);
}
}   // namespace f4m_142af83d0
