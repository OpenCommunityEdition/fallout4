#include "f4_common.h"
#include <windows.h>
#include <cstdint>

// @f4 0x1418eed40
// hknpBodyActivationEvent::printCommand   hknpevents.cpp:13
namespace f4m_1418eed50 {
struct BodyActivationEvent_1418eed50 {
    uint64_t unk00;
    uint32_t id;         
    uint8_t activated;   
};

void* hkOstream_op_shift_left(void* stream, const char* text);
void* hkOstream_op_shift_left_2(void* stream, uint32_t value);

void* hknpBodyActivationEvent_printCommand(BodyActivationEvent_1418eed50* event, void* unused, void* stream)
{
    hkOstream_op_shift_left(stream, "BodyActivationEvent ");
    if (event->activated != 0)
        hkOstream_op_shift_left(stream, " Activated");
    else
        hkOstream_op_shift_left(stream, " Deactivated");
    uint32_t id = event->id;
    void* result = hkOstream_op_shift_left(stream, " Id=");
    return hkOstream_op_shift_left_2(result, id);
}
}   // namespace f4m_1418eed50
