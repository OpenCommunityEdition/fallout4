#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>
#include <float.h>

// @f4 0x141ba63f0
// NiRTTI::NiRTTI   nirtti.cpp:23
namespace f4m_141ba6400 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* NiRTTI_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_141ba6400
