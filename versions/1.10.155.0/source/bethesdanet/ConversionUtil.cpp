#include "f4_common.h"
#include <thr/xtimec.h>
#include <random>
#include <stdint.h>
#include <stdexcept>
#include <new>
#include <stdlib.h>
#include <windows.h>
#include <stdio.h>
#include <algorithm>

// @f4 0x14267fb30
// ?Base64DecodedSize@ConversionUtil@bnet@@YA_KPEBD_K@Z
namespace f4m_14267fb40 {
uint64_t base64_decode_bhvr(uint64_t, uint32_t, uint64_t, uint64_t);

uint64_t bnet_ConversionUtil_Base64DecodedSize(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    outputValue1 = 0;
    const uint64_t callResult1 = base64_decode_bhvr(arg1, 0, arg2, reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult1;
}
}   // namespace f4m_14267fb40

// @f4 0x14267fca0
// ?DecodeFromBase64@ConversionUtil@bnet@@YA_NPEBD_KAEAV?$FixedVector@E$0DOI@$00V?$StdAllocator@E@_impl@bnet@@@_impl@2@@Z
namespace f4m_14267fcb0 {
extern "C" void *base64_decode_bhvr(void *a1, void *p, void *a2, unsigned int *out);
extern "C" void impl_FixedVector_resize(void *a3, void *r);

// src: reasoned name - resolves a position via the helper, then reports whether the second lookup found a slot.
bool LookupFoundSlot(void *a1, void *a2, void *a3)
{
    unsigned int local58 = 0;
    void *r = base64_decode_bhvr(a1, 0, a2, &local58);
    impl_FixedVector_resize(a3, r);

    void *p = *(void **)a3;
    unsigned int local50 = 0;
    if (p == *(void **)((char *)a3 + 8))
        p = (char *)a3 + 0x20;

    base64_decode_bhvr(a1, p, a2, &local50);
    return local50 != 0;
}
}   // namespace f4m_14267fcb0

// @f4 0x14267fd10
// ?EncodeToBase64@ConversionUtil@bnet@@YA_NPEBE_KAEAV?$FixedString@$0FNM@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@2@@Z
namespace f4m_14267fd20 {
extern "C" void detail_FixedString_resize(void* obj, size_t count);
extern "C" bool base64_encode_bhvr(void* obj, void* data, size_t size, size_t flags);

struct BufferBlock
{
    void* data;
    void* pad08;
    void* end;
    void* pad18;
    void* inlineData;
};

bool bnet_ConversionUtil_EncodeToBase64(void* obj, size_t size, BufferBlock* block)
{
    size_t value = size;
    size_t quotient = value / 3;
    size_t remainder = value - quotient * 3;
    size_t adjust = remainder == 0 ? 0 : 3 - remainder;
    size_t padded = value + adjust;
    detail_FixedString_resize(block, padded / 3 * 4);
    void* data = block->data;
    void* target = block->end == data ? (void*)((uint8_t*)block + 0x20) : data;
    base64_encode_bhvr(obj, target, size, 0);
    return true;
}
}   // namespace f4m_14267fd20

// @f4 0x14267fec0
// ?ToSizeType@ConversionUtil@bnet@@YA_KPEBD@Z
namespace f4m_14267fed0 {
extern const char DAT_143067674[];

uint64_t bnet_ConversionUtil_ToSizeType(const char* source)
{
    uint64_t value;
    sscanf_s(source, DAT_143067674, &value);
    return value;
}
}   // namespace f4m_14267fed0

// @f4 0x14267fee0
// ?ToSizeType@ConversionUtil@bnet@@YA_KPEB_W@Z
namespace f4m_14267fef0 {
extern const wchar_t DAT_143067678[];

// Reasoned: parses a 64-bit value from the text.
uint64_t bnet_ConversionUtil_ToSizeType_2(const wchar_t* text)
{
    uint64_t value;
    swscanf_s(text, DAT_143067678, &value);
    return value;
}
}   // namespace f4m_14267fef0

// @f4 0x14267ff60
// ?resize@?$FixedString@D$0FNM@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAX_K@Z
namespace f4m_14267ff70 {
// Heap storage used once the text outgrows the inline buffer.
struct ByteVector
{
    char* first;
    char* last;
    char* end;

    size_t Capacity() const { return end - first; }
    void std_vector_resize(size_t count);
};

// Text buffer with 1500 inline bytes and a heap fallback.
struct InlineTextBuffer
{
    ByteVector heap;
    size_t length;
    char local[1500];

    void detail_FixedString_resize(size_t newLength);
};

// Sets the text length, zero-filling new bytes and moving to the heap when the inline buffer is too small.
void InlineTextBuffer::detail_FixedString_resize(size_t newLength)
{
    if (heap.Capacity() != 0)
    {
        heap.std_vector_resize(newLength + 1);
        length = newLength;
    }
    else if (newLength > sizeof(local) - 1)
    {
        heap.std_vector_resize(newLength + 1);
        memcpy(heap.first, local, length + 1);
        length = newLength;
    }
    else if (newLength > length)
    {
        memset(local + length, 0, newLength - length + 1);
        length = newLength;
    }
    else
    {
        local[newLength] = 0;
        length = newLength;
    }
}
}   // namespace f4m_14267ff70

// @f4 0x142680010
// ?resize@?$FixedVector@E$0DOI@$00V?$StdAllocator@E@_impl@bnet@@@_impl@bnet@@QEAAX_K@Z
namespace f4m_142680020 {
// Byte array with 1000 bytes of inline storage used until it grows past them.
class DynArray_14267fbd0
{
public:
    char* first;
    char* last;
    char* capacityEnd;
    size_t size;
    char inlineData[1000];

    void MigrateToDynamic(size_t newSize);
    void std_vector_resize_2(size_t newSize);
    void impl_FixedVector_resize(size_t newSize);
};

void DynArray_14267fbd0::impl_FixedVector_resize(size_t newSize)
{
    if (first == last)
    {
        if (newSize > size)
        {
            if (newSize > 1000)
            {
                MigrateToDynamic(newSize);
                std_vector_resize_2(newSize);
                size = last - first;
                return;
            }
            else
            {
                for (size_t i = size; i < newSize; ++i)
                    ::new (&inlineData[i]) char(0);
                size = newSize;
                return;
            }
        }
        else
        {
            size = newSize;
            return;
        }
    }
    else
    {
        std_vector_resize_2(newSize);
        size = last - first;
    }
}
}   // namespace f4m_142680020
