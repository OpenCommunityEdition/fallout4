#include "f4_common.h"
#include "BSFixedString.h"
#include <string.h>
#include <intrin.h>

// @f4 0x1428844d0
// BSFadeNodeCuller::Process   bsfadenodeculler.cpp:33
namespace f4m_1428844e0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void BSFadeNodeCuller_Process(UnkObject* self, void* value) {
    self->unk18 = value;
}
}   // namespace f4m_1428844e0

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
