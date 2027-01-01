#include "f4_common.h"
#include "BSSpinLock.h"
#include <windows.h>
#include <xmmintrin.h>
#include <stdint.h>
#include "NiPoint3.h"
#include <math.h>
#include <DirectXMath.h>
#include <new>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x141b900b0
// NiTransform::SaveBinary   nitransform.cpp:99
namespace f4m_141b900c0 {
extern "C" void NiMatrix3_SaveBinary(void* self);
extern "C" void NiPoint3_SaveBinary(void* self, void* param);

struct VTable_141b900c0 {
    void* entries[6];
    uint64_t (*func30)(void* self, void* dest, uint32_t size);
};

struct Object_141b900c0 {
    void* vtable;
    uint64_t unk08;
};

struct Stream_141b900c0 {
    VTable_141b900c0* vtable;
    uint64_t offset;
};

struct Arg_141b900c0 {
    uint8_t unk00[0x3a0];
    Stream_141b900c0* stream;
};

struct Target_141b900c0 {
    uint8_t unk00[0x30];
    uint32_t unk30;
    uint8_t unk34[8];
    uint32_t unk3c;
};

extern "C" void NiTransform_SaveBinary(Target_141b900c0* self, Arg_141b900c0* arg)
{
    NiMatrix3_SaveBinary(self);
    NiPoint3_SaveBinary(&self->unk30, arg);
    Stream_141b900c0* stream = arg->stream;
    uint64_t written = stream->vtable->func30(stream, &self->unk3c, 4);
    stream->offset += written;
}
}   // namespace f4m_141b900c0
