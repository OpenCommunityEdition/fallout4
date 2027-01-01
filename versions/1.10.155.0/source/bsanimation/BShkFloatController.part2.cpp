#include "f4_common.h"
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include <string.h>
#include "BSFixedString.h"
#include <intrin.h>
#include <cstdint>
#include <xmmintrin.h>

// @f4 0x1416e6ed0
// BShkFloatController::GetRawValue   bshkfloatcontroller.cpp:34
namespace f4m_1416e6ee0 {
struct FloatValueTable {
    uint8_t pad00[0x62];
    int16_t count;
    int16_t valuesOffset;
};

struct FloatValueContext {
    const FloatValueTable* table;
};

struct FloatController {
    uint8_t pad00[0x8];
    uint32_t valueIndex;
};

float BShkFloatController_GetRawValue(const FloatController* controller, const FloatValueContext* context) {
    const FloatValueTable* table = context->table;
    if (controller->valueIndex < static_cast<uint32_t>(table->count)) {
        const float* values = reinterpret_cast<const float*>(
            reinterpret_cast<const char*>(table) + table->valuesOffset);
        return values[controller->valueIndex];
    }
    return 0.0f;
}
}   // namespace f4m_1416e6ee0

// @f4 0x1416e6f00
// hkbGeneratorOutput::accessTrackHeader   hkbgeneratoroutput.inl:226
namespace f4m_1416e6f10 {
// src: reasoned; a 16-byte element
struct Element_1416e6f10 {
    void* unk[2];
};

struct Array_1416e6f10 {
    Element_1416e6f10* elements;  // 00
};

// src: reasoned; address of element i + 1 (the first element is a header). Name unknown.
Element_1416e6f10* hkbGeneratorOutput_accessTrackHeader(const Array_1416e6f10* array, int i)
{
    return array->elements + i + 1;
}
}   // namespace f4m_1416e6f10

// @f4 0x1416e6f10
// hkbGeneratorOutput::getTrackDataReal   hkbgeneratoroutput.inl:241
namespace f4m_1416e6f20 {
// src: reasoned; a 16-byte directory entry whose +4 field is a byte offset from the block start
struct Entry_1416e6f20 {
    int unk00;       // 00
    short offset;    // 04
    short unk06;     // 06
    void* unk08;     // 08
};

// src: reasoned layout: a 16-byte header, then the entries
struct Block_1416e6f20 {
    void* unk00;                   // 00
    void* unk08;                   // 08
    Entry_1416e6f20 entries[1];    // 10
};

struct Handle_1416e6f20 {
    Block_1416e6f20* block;  // 00
};

// src: reasoned; the address entry i points at inside the block. Name unknown.
char* hkbGeneratorOutput_getTrackDataReal(const Handle_1416e6f20* handle, int i)
{
    Block_1416e6f20* block = handle->block;
    return (char*)block + block->entries[i].offset;
}
}   // namespace f4m_1416e6f20
