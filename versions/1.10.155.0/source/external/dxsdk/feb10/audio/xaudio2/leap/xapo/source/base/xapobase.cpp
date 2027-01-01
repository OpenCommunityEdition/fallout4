#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x141b00f44
// CXAPOBase::GetRegistrationProperties   xapobase.cpp:215
namespace f4m_141b00f54 {
struct RegistrationProperties_141b00f54 {
    uint8_t unk00[0x42c];                                    
};

struct Object_141b00f54 {
    void* unk00;                                             
    const RegistrationProperties_141b00f54* properties;      
};

extern "C" void* (*imp_CoTaskMemAlloc)(uint64_t size);
extern "C" void memcpy_f(void* dest, const void* src, uint64_t size);

// src: PC_PDB_2019 0x141b00f54
int32_t CXAPOBase_GetRegistrationProperties(Object_141b00f54* self, RegistrationProperties_141b00f54** result)
{
    RegistrationProperties_141b00f54* copy = (RegistrationProperties_141b00f54*)imp_CoTaskMemAlloc(0x42c);
    int32_t mask = ~(copy != 0 ? -1 : 0);
    int32_t status = mask & (int32_t)0x8007000E;
    if (status >= 0) {
        memcpy_f(copy, self->properties, 0x42c);
        *result = copy;
    }
    return status;
}
}   // namespace f4m_141b00f54

// @f4 0x141b00fd8
// NORMANG   channelmatrix.cpp:120
namespace f4m_141b00fe8 {
extern "C" float (__stdcall *imp_floorf)(float);

float NORMANG_f(float angle)
{
    return angle - imp_floorf(angle / 360.0f) * 360.0f;
}
}   // namespace f4m_141b00fe8

// @f4 0x141b01680
// CXAPOParametersBase::~CXAPOParametersBase   xapobase.cpp:947
namespace f4m_141b01690 {
extern "C" __declspec(dllimport) void __stdcall CoTaskMemFree(void* memory);

struct TaskBuffer {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* memory;
};

// CXAPOParametersBase_dtor: frees the COM task memory block and clears the pointer.  src: reasoned name (placeholder kept)
void CXAPOParametersBase_dtor(TaskBuffer* self)
{
    if (self->memory) {
        CoTaskMemFree(self->memory);
        self->memory = 0;
    }
}
}   // namespace f4m_141b01690
