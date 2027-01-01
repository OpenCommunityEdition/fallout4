#include "f4_common.h"
#include <vector>
#include <utility>
#include <new>


// 1.10.163: 0x1426b2420
namespace f4m_1426b2420 {
// src: REASONED returns the last slot address using external storage or the buffer embedded in the object.
uintptr_t LastSlotAddressStride710(const uintptr_t* fields) {
    const uintptr_t offset = fields[3] * 0x710;
    const uintptr_t base = fields[0];
    if (base != fields[1]) {
        return offset - 0x710 + base;
    }
    return offset - 0x6f0 + reinterpret_cast<uintptr_t>(fields);
}
}   // namespace f4m_1426b2420

// 1.10.163: 0x1426b2450
namespace f4m_1426b2450 {
struct FUN_1426b2450_Element
{
    uint8_t data[0x48];
};

// Reasoned: small-buffer array: the last element, in the heap storage or the inline storage (0x28).
struct FUN_1426b2450_Array
{
    FUN_1426b2450_Element* FUN_1426b2450();

    FUN_1426b2450_Element* begin; // 0x00
    FUN_1426b2450_Element* end;   // 0x08
    uint64_t               unk10;
    uint64_t               count; // 0x18
    FUN_1426b2450_Element  local[1]; // 0x20
};

FUN_1426b2450_Element* FUN_1426b2450_Array::FUN_1426b2450()
{
    if (begin != end)
        return &begin[count - 1];
    return &local[count - 1];
}
}   // namespace f4m_1426b2450

// 1.10.163: 0x1426b2480
namespace f4m_1426b2480 {
// src: REASONED returns the last slot address using external storage or the buffer embedded in the object.
uintptr_t LastSlotAddressStride4A0(const uintptr_t* fields) {
    const uintptr_t offset = fields[3] * 0x4a0;
    const uintptr_t base = fields[0];
    if (base != fields[1]) {
        return offset - 0x4a0 + base;
    }
    return offset - 0x480 + reinterpret_cast<uintptr_t>(fields);
}
}   // namespace f4m_1426b2480

// 1.10.163: 0x1426b24b0
namespace f4m_1426b24b0 {
// src: REASONED returns the last slot address using external storage or the buffer embedded in the object.
uintptr_t LastSlotAddressStrideBFE0(const uintptr_t* fields) {
    const uintptr_t offset = fields[3] * 0xbfe0;
    const uintptr_t base = fields[0];
    if (base != fields[1]) {
        return offset - 0xbfe0 + base;
    }
    return offset - 0xbfc0 + reinterpret_cast<uintptr_t>(fields);
}
}   // namespace f4m_1426b24b0

// 1.10.163: 0x1426b24e0
namespace f4m_1426b24e0 {
struct Entry_1426b24e0 {
    char data[0x200];
};
struct Object_1426b24e0 {
    Entry_1426b24e0* begin;      // 00
    Entry_1426b24e0* end;        // 08
    char pad10[8];
    size_t count;                // 18
    Entry_1426b24e0 inlineData[1];  // 20
};

// The last element: in the heap array when there is one, else in the inline storage at +0x20.
Entry_1426b24e0* FUN_1426b24e0(Object_1426b24e0* object)
{
    size_t count = object->count;
    Entry_1426b24e0* begin = object->begin;
    if (begin != object->end) {
        return &begin[count - 1];
    }
    return &object->inlineData[count - 1];
}
}   // namespace f4m_1426b24e0

// 1.10.163: 0x1426b2510
namespace f4m_1426b2510 {
// src: REASONED returns the last slot address using external storage or the buffer embedded in the object.
uintptr_t LastSlotAddressStride330(const uintptr_t* fields) {
    const uintptr_t offset = fields[3] * 0x330;
    const uintptr_t base = fields[0];
    if (base != fields[1]) {
        return offset - 0x330 + base;
    }
    return offset - 0x310 + reinterpret_cast<uintptr_t>(fields);
}
}   // namespace f4m_1426b2510

// 1.10.163: 0x1426b2540
namespace f4m_1426b2540 {
void* FUN_1426b2540(void* src, void* dst)
{
    *(void**)dst = *(void**)src;
    return dst;
}
}   // namespace f4m_1426b2540

// 1.10.163: 0x1426b2550
namespace f4m_1426b2550 {
struct FUN_1426b2550_Value {
    uint64_t data;
};

// Copies the value into the output and returns the output.
FUN_1426b2550_Value* FUN_1426b2550(const FUN_1426b2550_Value* source, FUN_1426b2550_Value* output)
{
    output->data = source->data;
    return output;
}
}   // namespace f4m_1426b2550

// 1.10.163: 0x1426b2560
namespace f4m_1426b2560 {
void* FUN_1426b2560(void* src, void* dst)
{
    *(void**)dst = *(void**)src;
    return dst;
}
}   // namespace f4m_1426b2560

// 1.10.163: 0x1426b2570
namespace f4m_1426b2570 {
void* FUN_1426b2570(void* src, void* dst)
{
    *(void**)dst = *(void**)src;
    return dst;
}
}   // namespace f4m_1426b2570

// 1.10.163: 0x1426b2580
namespace f4m_1426b2580 {
void* FUN_1426b2580(void* src, void* dst)
{
    *(void**)dst = *(void**)src;
    return dst;
}
}   // namespace f4m_1426b2580

// 1.10.163: 0x1426b2590
namespace f4m_1426b2590 {
void* FUN_1426b2590(void* src, void* dst)
{
    *(void**)dst = *(void**)src;
    return dst;
}
}   // namespace f4m_1426b2590

// 1.10.163: 0x1426b25a0
namespace f4m_1426b25a0 {
void* FUN_1426b25a0(void* src, void* dst)
{
    *(void**)dst = *(void**)src;
    return dst;
}
}   // namespace f4m_1426b25a0

// 1.10.163: 0x1426b25b0
namespace f4m_1426b25b0 {
void* FUN_1426b25b0(void* src, void* dst)
{
    *(void**)dst = *(void**)src;
    return dst;
}
}   // namespace f4m_1426b25b0

// 1.10.163: 0x1426b25c0
namespace f4m_1426b25c0 {
void* FUN_1426b25c0(void* src, void* dst)
{
    *(void**)dst = *(void**)src;
    return dst;
}
}   // namespace f4m_1426b25c0

// 1.10.163: 0x1426b25d0
namespace f4m_1426b25d0 {
struct StandInStruct {
    void* first;
    void* second;

};

void* FUN_1426b25d0(StandInStruct* obj)
{
    if (obj->first == obj->second) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(obj) + 0x20);
    }
    return obj->first;
}
}   // namespace f4m_1426b25d0

// 1.10.163: 0x1426b25e0
namespace f4m_1426b25e0 {
struct StandInStruct {
    void* first;
    void* second;

};

void* FUN_1426b25e0(StandInStruct* obj)
{
    if (obj->first == obj->second) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(obj) + 0x20);
    }
    return obj->first;
}
}   // namespace f4m_1426b25e0

// 1.10.163: 0x1426b25f0
namespace f4m_1426b25f0 {
void* FUN_1426b25f0(void* src, void* dst)
{
    *(void**)dst = *(void**)src;
    return dst;
}
}   // namespace f4m_1426b25f0

// 1.10.163: 0x1426b2600
namespace f4m_1426b2600 {
void* FUN_1426b2600(void* src, void* dst)
{
    *(void**)dst = *(void**)src;
    return dst;
}
}   // namespace f4m_1426b2600

// 1.10.163: 0x1426b2610
namespace f4m_1426b2610 {
void* FUN_1426b2610(void* src, void* dst)
{
    *(void**)dst = *(void**)src;
    return dst;
}
}   // namespace f4m_1426b2610

// 1.10.163: 0x1426b2620
namespace f4m_1426b2620 {
void* FUN_1426b2620(void* src, void* dst)
{
    *(void**)dst = *(void**)src;
    return dst;
}
}   // namespace f4m_1426b2620

// 1.10.163: 0x1426b2630
namespace f4m_1426b2630 {
void* FUN_1426b2630(void* src, void* dst)
{
    *(void**)dst = *(void**)src;
    return dst;
}
}   // namespace f4m_1426b2630

// 1.10.163: 0x1426b2640
namespace f4m_1426b2640 {
void* FUN_1426b2640(void* src, void* dst)
{
    *(void**)dst = *(void**)src;
    return dst;
}
}   // namespace f4m_1426b2640

// 1.10.163: 0x1426b2650
namespace f4m_1426b2650 {
struct Object_1426b2650
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t FUN_1426b2650(const Object_1426b2650* object)
{
    return object->value;
}
}   // namespace f4m_1426b2650

// 1.10.163: 0x1426b2660
namespace f4m_1426b2660 {
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* FUN_1426b2660(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}
}   // namespace f4m_1426b2660

// 1.10.163: 0x1426b2670
namespace f4m_1426b2670 {
// src: REASONED returns the last byte index, or the observed default for an empty range.
size_t LastByteIndexOr45(const unsigned char* const* fields) {
    const size_t size = fields[2] - fields[0];
    if (size) {
        return size - 1;
    }
    return 0x45;
}
}   // namespace f4m_1426b2670

// 1.10.163: 0x1426b2690
namespace f4m_1426b2690 {
// src: REASONED returns the last byte index, or the observed default for an empty range.
size_t LastByteIndexOrD(const unsigned char* const* fields) {
    const size_t size = fields[2] - fields[0];
    if (size) {
        return size - 1;
    }
    return 0xd;
}
}   // namespace f4m_1426b2690

// 1.10.163: 0x1426b26b0
namespace f4m_1426b26b0 {
// Three positions in an array of uint64_t.  src: reasoned name
struct Span {
    uint64_t* first;
    uint64_t* second;
    uint64_t* third;

    int64_t FUN_1426b26b0() const;
};

// The count from first to third, or 10 when the span is empty.
int64_t Span::FUN_1426b26b0() const
{
    return first != second ? third - first : 10;
}
}   // namespace f4m_1426b26b0

// 1.10.163: 0x1426b26d0
namespace f4m_1426b26d0 {
// Three positions in an array of uint64_t.  src: reasoned name
struct Span {
    uint64_t* first;
    uint64_t* second;
    uint64_t* third;

    int64_t FUN_1426b26d0() const;
};

// The count from first to third, or 16 when the span is empty.
int64_t Span::FUN_1426b26d0() const
{
    return first != second ? third - first : 16;
}
}   // namespace f4m_1426b26d0

// 1.10.163: 0x1426b26f0
namespace f4m_1426b26f0 {
// Three positions in an array of uint64_t.  src: reasoned name
struct Span {
    uint64_t* first;
    uint64_t* second;
    uint64_t* third;

    int64_t FUN_1426b26f0() const;
};

// The count from first to third, or 20 when the span is empty.
int64_t Span::FUN_1426b26f0() const
{
    return first != second ? third - first : 20;
}
}   // namespace f4m_1426b26f0

// 1.10.163: 0x1426b2710
namespace f4m_1426b2710 {
struct Range_1426b2710
{
    int64_t* first;     // 0x00
    int64_t* last;      // 0x08
    int64_t* cursor;    // 0x10

    int64_t FUN_1426b2710();
};

int64_t Range_1426b2710::FUN_1426b2710()
{
    if (first != last)
        return cursor - first;
    return 25;
}
}   // namespace f4m_1426b2710

// 1.10.163: 0x1426b2730
namespace f4m_1426b2730 {
// A block of 160-byte slots: the current pointer sits at 0x10.  src: reasoned name
struct SlotBlock
{
    char* m_pBegin;    // 0x00
    char* m_pEnd;      // 0x08
    char* m_pCurrent;  // 0x10
};

// src: reasoned name — the slot count, with the small-buffer size for an empty block.
size_t SlotBlock_GetCount(const SlotBlock* block)
{
    if (block->m_pBegin != block->m_pEnd)
        return (size_t)((block->m_pCurrent - block->m_pBegin) / 160);

    return 16;
}
}   // namespace f4m_1426b2730

// 1.10.163: 0x1426b2770
namespace f4m_1426b2770 {
struct Entry_1426b2770 {
    char data[0x10];
};
struct Object_1426b2770 {
    Entry_1426b2770* begin;     // 00
    Entry_1426b2770* end;       // 08
    Entry_1426b2770* capacity;  // 10
};

// The capacity in entries, or 10 when the array is empty.
size_t FUN_1426b2770(Object_1426b2770* object)
{
    Entry_1426b2770* begin = object->begin;
    if (begin != object->end) {
        return object->capacity - begin;
    }
    return 10;
}
}   // namespace f4m_1426b2770

// 1.10.163: 0x1426b2790
namespace f4m_1426b2790 {
struct Entry_1426b2790 {
    char data[0x710];
};
struct Object_1426b2790 {
    Entry_1426b2790* begin;     // 00
    Entry_1426b2790* end;       // 08
    Entry_1426b2790* capacity;  // 10
};

// The capacity in entries, or 8 when the array is empty.
size_t FUN_1426b2790(Object_1426b2790* object)
{
    Entry_1426b2790* begin = object->begin;
    if (begin != object->end) {
        return object->capacity - begin;
    }
    return 8;
}
}   // namespace f4m_1426b2790

// 1.10.163: 0x1426b27d0
namespace f4m_1426b27d0 {
struct Entry_1426b27d0 {
    char data[0x48];
};
struct Object_1426b27d0 {
    Entry_1426b27d0* begin;     // 00
    Entry_1426b27d0* end;       // 08
    Entry_1426b27d0* capacity;  // 10
};

// The capacity in entries, or 20 when the array is empty.
size_t FUN_1426b27d0(Object_1426b27d0* object)
{
    Entry_1426b27d0* begin = object->begin;
    if (begin != object->end) {
        return object->capacity - begin;
    }
    return 20;
}
}   // namespace f4m_1426b27d0

// 1.10.163: 0x1426b2810
namespace f4m_1426b2810 {
struct Buffer
{
    uint8_t* begin;
    uint8_t* end;
    uint8_t* capacity;
};

int64_t FUN_1426b2810(Buffer* object)
{
    uint8_t* begin = object->begin;
    if (begin != object->end) {
        int64_t count = object->capacity - begin;
        return count / 1184;
    }
    return 0x14;
}
}   // namespace f4m_1426b2810

// 1.10.163: 0x1426b2850
namespace f4m_1426b2850 {
struct Element_1426b2850
{
    char data[49120];
};

struct Vector_1426b2850
{
    Element_1426b2850* first;       // 0x00
    Element_1426b2850* last;        // 0x08
    Element_1426b2850* end;         // 0x10

    int64_t FUN_1426b2850();
};

int64_t Vector_1426b2850::FUN_1426b2850()
{
    if (first != last)
        return end - first;
    return 25;
}
}   // namespace f4m_1426b2850

// 1.10.163: 0x1426b2890
namespace f4m_1426b2890 {
struct Entry_1426b2890 {
    char data[0x200];
};
struct Object_1426b2890 {
    Entry_1426b2890* begin;     // 00
    Entry_1426b2890* end;       // 08
    Entry_1426b2890* capacity;  // 10
};

// The capacity in entries, or 20 when the array is empty.
size_t FUN_1426b2890(Object_1426b2890* object)
{
    Entry_1426b2890* begin = object->begin;
    if (begin != object->end) {
        return object->capacity - begin;
    }
    return 20;
}
}   // namespace f4m_1426b2890

// 1.10.163: 0x1426b28b0
namespace f4m_1426b28b0 {
struct Entry_1426b28b0 {
    char data[0x330];
};
struct Object_1426b28b0 {
    Entry_1426b28b0* begin;     // 00
    Entry_1426b28b0* end;       // 08
    Entry_1426b28b0* capacity;  // 10
};

// The capacity in entries, or 10 when the array is empty.
size_t FUN_1426b28b0(Object_1426b28b0* object)
{
    Entry_1426b28b0* begin = object->begin;
    if (begin != object->end) {
        return object->capacity - begin;
    }
    return 10;
}
}   // namespace f4m_1426b28b0

// 1.10.163: 0x1426b28f0
namespace f4m_1426b28f0 {
// A vector of 1264-byte entries: first, last, end of storage.
struct EntryVector_1426b28f0
{
	char* m_first;  // 00
	char* m_last;   // 08
	char* m_end;    // 10

	__int64 FUN_1426b28f0() const;
};

// Capacity: the entries the storage holds, 1264 bytes each.
__int64 EntryVector_1426b28f0::FUN_1426b28f0() const
{
	return (m_end - m_first) / 1264;
}
}   // namespace f4m_1426b28f0

// 1.10.163: 0x1426b2920
namespace f4m_1426b2920 {
// A vector of 376-byte entries: first, last, end of storage.
struct EntryVector_1426b2920
{
	char* m_first;  // 00
	char* m_last;   // 08
	char* m_end;    // 10

	__int64 FUN_1426b2920() const;
};

// Capacity: the entries the storage holds, 376 bytes each.
__int64 EntryVector_1426b2920::FUN_1426b2920() const
{
	return (m_end - m_first) / 376;
}
}   // namespace f4m_1426b2920

// 1.10.163: 0x1426b2950
namespace f4m_1426b2950 {
// A vector of 448-byte entries: first, last, end of storage.
struct EntryVector_1426b2950
{
	char* m_first;  // 00
	char* m_last;   // 08
	char* m_end;    // 10

	__int64 FUN_1426b2950() const;
};

// Capacity: the entries the storage holds, 448 bytes each.
__int64 EntryVector_1426b2950::FUN_1426b2950() const
{
	return (m_end - m_first) / 448;
}
}   // namespace f4m_1426b2950

// 1.10.163: 0x1426b2980
namespace f4m_1426b2980 {
struct Entry_1426b2980 {
    char data[0x48];
};
struct Object_1426b2980 {
    Entry_1426b2980* begin;     // 00
    Entry_1426b2980* end;       // 08
    Entry_1426b2980* capacity;  // 10
};

// Capacity in entries.
ptrdiff_t FUN_1426b2980(Object_1426b2980* object)
{
    return object->capacity - object->begin;
}
}   // namespace f4m_1426b2980

// 1.10.163: 0x1426b29b0
namespace f4m_1426b29b0 {
// A vector of 1184-byte entries: first, last, end of storage.
struct EntryVector_1426b29b0
{
	char* m_first;  // 00
	char* m_last;   // 08
	char* m_end;    // 10

	__int64 FUN_1426b29b0() const;
};

// Capacity: the entries the storage holds, 1184 bytes each.
__int64 EntryVector_1426b29b0::FUN_1426b29b0() const
{
	return (m_end - m_first) / 1184;
}
}   // namespace f4m_1426b29b0

// 1.10.163: 0x1426b29e0
namespace f4m_1426b29e0 {
struct Buffer
{
    const uint8_t* begin;
    uint8_t unknown008[0x8];
    const uint8_t* end;
};

int64_t FUN_1426b29e0(const Buffer* buffer)
{
    return (buffer->end - buffer->begin) / 49120;
}
}   // namespace f4m_1426b29e0

// 1.10.163: 0x1426b2a10
namespace f4m_1426b2a10 {
struct Block_1426b2a10 {
    char data[0x200];
};
struct Object_1426b2a10 {
    Block_1426b2a10* begin;  // 00
    char pad08[8];
    Block_1426b2a10* end;    // 10
};

// Number of 0x200-byte blocks between begin and end.
ptrdiff_t FUN_1426b2a10(Object_1426b2a10* object)
{
    return object->end - object->begin;
}
}   // namespace f4m_1426b2a10

// 1.10.163: 0x1426b2a20
namespace f4m_1426b2a20 {
// A 816-byte element.
struct Element816 {
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
};

// FUN_1426b2a20: std::vector::capacity for 816-byte elements.  src: reasoned name (placeholder kept)
size_t FUN_1426b2a20(const std::vector<Element816>* items)
{
    return items->capacity();
}
}   // namespace f4m_1426b2a20

// 1.10.163: 0x1426b2a50
namespace f4m_1426b2a50 {
struct StandInStruct {
    void* first;
    void* second;

};

void* FUN_1426b2a50(StandInStruct* obj)
{
    if (obj->first == obj->second) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(obj) + 0x20);
    }
    return obj->first;
}
}   // namespace f4m_1426b2a50

// 1.10.163: 0x1426b2a60
namespace f4m_1426b2a60 {
struct StandInStruct {
    void* first;
    void* second;

};

void* FUN_1426b2a60(StandInStruct* obj)
{
    if (obj->first == obj->second) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(obj) + 0x20);
    }
    return obj->first;
}
}   // namespace f4m_1426b2a60

// 1.10.163: 0x1426b2a70
namespace f4m_1426b2a70 {
struct StandInStruct {
    void* first;
    void* second;

};

void* FUN_1426b2a70(StandInStruct* obj)
{
    if (obj->first == obj->second) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(obj) + 0x20);
    }
    return obj->first;
}
}   // namespace f4m_1426b2a70

// 1.10.163: 0x1426b2a80
namespace f4m_1426b2a80 {
struct StandInStruct {
    void* first;
    void* second;

};

void* FUN_1426b2a80(StandInStruct* obj)
{
    if (obj->first == obj->second) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(obj) + 0x20);
    }
    return obj->first;
}
}   // namespace f4m_1426b2a80

// 1.10.163: 0x1426b2a90
namespace f4m_1426b2a90 {
struct StandInStruct {
    void* first;
    void* second;

};

void* FUN_1426b2a90(StandInStruct* obj)
{
    if (obj->first == obj->second) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(obj) + 0x20);
    }
    return obj->first;
}
}   // namespace f4m_1426b2a90

// 1.10.163: 0x1426b2aa0
namespace f4m_1426b2aa0 {
struct Object_1426b2aa0 {
    void** begin;     // 00
    void** end;       // 08
    char pad10[8];
    size_t count;     // 18
    void* inlineData[1];  // 20
};

// The element past count: in the heap array when there is one, else in the inline storage at +0x20.
void** FUN_1426b2aa0(Object_1426b2aa0* object)
{
    void** begin = object->begin;
    size_t count = object->count;
    if (begin != object->end) {
        return &begin[count];
    }
    return &object->inlineData[count];
}
}   // namespace f4m_1426b2aa0

// 1.10.163: 0x1426b2ac0
namespace f4m_1426b2ac0 {
struct Object_1426b2ac0 {
    void** begin;     // 00
    void** end;       // 08
    char pad10[8];
    size_t count;     // 18
    void* inlineData[1];  // 20
};

// The element past count: in the heap array when there is one, else in the inline storage at +0x20.
void** FUN_1426b2ac0(Object_1426b2ac0* object)
{
    void** begin = object->begin;
    size_t count = object->count;
    if (begin != object->end) {
        return &begin[count];
    }
    return &object->inlineData[count];
}
}   // namespace f4m_1426b2ac0

// 1.10.163: 0x1426b2ae0
namespace f4m_1426b2ae0 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" uint64_t FUN_1426b2ae0(TargetStruct* self)
{
    uint64_t rdx = self->unk00;
    uint64_t rax = self->unk18;

    if (rdx != self->unk08)
    {
        return (rdx + rax * 8);
    }

    return (uintptr_t)self + (rax + 4) * 8;
}
}   // namespace f4m_1426b2ae0

// 1.10.163: 0x1426b2b00
namespace f4m_1426b2b00 {
struct Entry_1426b2b00 {
    char data[0x10];
};
struct Object_1426b2b00 {
    Entry_1426b2b00* begin;      // 00
    Entry_1426b2b00* end;        // 08
    char pad10[8];
    size_t count;                // 18
    Entry_1426b2b00 inlineData[1];  // 20
};

// The element past count: in the heap array when there is one, else in the inline storage at +0x20.
Entry_1426b2b00* FUN_1426b2b00(Object_1426b2b00* object)
{
    Entry_1426b2b00* begin = object->begin;
    size_t count = object->count;
    if (begin != object->end) {
        return &begin[count];
    }
    return &object->inlineData[count];
}
}   // namespace f4m_1426b2b00

// 1.10.163: 0x1426b2b30
namespace f4m_1426b2b30 {
struct Entry_1426b2b00 {
    char data[0x10];
};
struct Object_1426b2b00 {
    Entry_1426b2b00* begin;      // 00
    Entry_1426b2b00* end;        // 08
    char pad10[8];
    size_t count;                // 18
    Entry_1426b2b00 inlineData[1];  // 20
};

// The element past count: in the heap array when there is one, else in the inline storage at +0x20.
Entry_1426b2b00* FUN_1426b2b30(Object_1426b2b00* object)
{
    Entry_1426b2b00* begin = object->begin;
    size_t count = object->count;
    if (begin != object->end) {
        return &begin[count];
    }
    return &object->inlineData[count];
}
}   // namespace f4m_1426b2b30

// 1.10.163: 0x1426b2b60
namespace f4m_1426b2b60 {
struct TargetStruct
{
    void* unk00;
    void* unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" void FUN_1426b2b60(TargetStruct* self)
{
    void* val = self->unk00;
    self->unk18 = 0;
    if (val != self->unk08)
    {
        self->unk08 = val;
    }
}
}   // namespace f4m_1426b2b60

// 1.10.163: 0x1426b2b80
namespace f4m_1426b2b80 {
struct TargetStruct
{
    void* unk00;
    void* unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" void FUN_1426b2b80(TargetStruct* self)
{
    void* val = self->unk00;
    self->unk18 = 0;
    if (val != self->unk08)
    {
        self->unk08 = val;
    }
}
}   // namespace f4m_1426b2b80

// 1.10.163: 0x1426b2ba0
namespace f4m_1426b2ba0 {
struct TargetStruct
{
    void* unk00;
    void* unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" void FUN_1426b2ba0(TargetStruct* self)
{
    void* val = self->unk00;
    self->unk18 = 0;
    if (val != self->unk08)
    {
        self->unk08 = val;
    }
}
}   // namespace f4m_1426b2ba0

// 1.10.163: 0x1426b2bc0
namespace f4m_1426b2bc0 {
struct TargetStruct
{
    void* unk00;
    void* unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" void FUN_1426b2bc0(TargetStruct* self)
{
    void* val = self->unk00;
    self->unk18 = 0;
    if (val != self->unk08)
    {
        self->unk08 = val;
    }
}
}   // namespace f4m_1426b2bc0

// 1.10.163: 0x1426b2be0
namespace f4m_1426b2be0 {
struct TargetStruct
{
    void* unk00;
    void* unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" void FUN_1426b2be0(TargetStruct* self)
{
    void* val = self->unk00;
    self->unk18 = 0;
    if (val != self->unk08)
    {
        self->unk08 = val;
    }
}
}   // namespace f4m_1426b2be0

// 1.10.163: 0x1426b2f40
namespace f4m_1426b2f40 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" uint64_t FUN_1426b2f40(TargetStruct* self)
{
    uint64_t rdx = self->unk00;
    uint64_t rax = self->unk18;

    if (rdx != self->unk08)
    {
        return (rdx + rax * 8);
    }

    return (uintptr_t)self + (rax + 4) * 8;
}
}   // namespace f4m_1426b2f40

// 1.10.163: 0x1426b2f60
namespace f4m_1426b2f60 {
struct PointerStruct {
    void* padding;
    void* data;
};

void* FUN_1426b2f60(PointerStruct* src, void* dst)
{
    *(void**)dst = src->data;
    return dst;
}
}   // namespace f4m_1426b2f60

// 1.10.163: 0x1426b2f70
namespace f4m_1426b2f70 {
struct PointerStruct {
    void* padding;
    void* data;
};

void* FUN_1426b2f70(PointerStruct* src, void* dst)
{
    *(void**)dst = src->data;
    return dst;
}
}   // namespace f4m_1426b2f70

// 1.10.163: 0x1426b2f80
namespace f4m_1426b2f80 {
struct PointerStruct {
    void* padding;
    void* data;
};

void* FUN_1426b2f80(PointerStruct* src, void* dst)
{
    *(void**)dst = src->data;
    return dst;
}
}   // namespace f4m_1426b2f80

// 1.10.163: 0x1426b2f90
namespace f4m_1426b2f90 {
struct PointerStruct {
    void* padding;
    void* data;
};

void* FUN_1426b2f90(PointerStruct* src, void* dst)
{
    *(void**)dst = src->data;
    return dst;
}
}   // namespace f4m_1426b2f90

// 1.10.163: 0x1426b2fa0
namespace f4m_1426b2fa0 {
struct PointerStruct {
    void* padding;
    void* data;
};

void* FUN_1426b2fa0(PointerStruct* src, void* dst)
{
    *(void**)dst = src->data;
    return dst;
}
}   // namespace f4m_1426b2fa0

// 1.10.163: 0x1426b2fb0
namespace f4m_1426b2fb0 {
struct PointerStruct {
    void* padding;
    void* data;
};

void* FUN_1426b2fb0(PointerStruct* src, void* dst)
{
    *(void**)dst = src->data;
    return dst;
}
}   // namespace f4m_1426b2fb0

// 1.10.163: 0x1426b2fc0
namespace f4m_1426b2fc0 {
struct Entry {
    void* object;
    void (*release)(void*);
};

struct IteratorTag {};

struct Iterator : IteratorTag {
    Entry* position;
    Iterator() : position(0) {}
    Iterator(Entry* start) : position(start) {}
};

struct EntryArray {
    Entry* first;
    Entry* last;
    Iterator FUN_1426b2fc0(Iterator from, Iterator to);
};

Entry* FUN_1426a4840(Entry* from, Entry* to, Entry* dest, IteratorTag tag);
void FUN_142597d30(EntryArray* array, Entry* from, Entry* to);
void FUN_142599a70(EntryArray* array);

// Removes the entries in [from, to) and returns an iterator to the entry now at 'from'.
Iterator EntryArray::FUN_1426b2fc0(Iterator from, Iterator to)
{
    if (from.position == first && to.position == last) {
        FUN_142599a70(this);
        return from;
    }
    if (from.position != to.position) {
        Entry* newLast = FUN_1426a4840(to.position, last, from.position, from);
        FUN_142597d30(this, newLast, last);
        last = newLast;
        return from;
    }
    return from;
}
}   // namespace f4m_1426b2fc0
