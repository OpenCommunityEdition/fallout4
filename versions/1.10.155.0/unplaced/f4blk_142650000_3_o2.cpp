#include "f4_common.h"
#include <memory>
#include <new>


// 1.10.163: 0x142653240
namespace f4m_142653240 {
// A block whose fifth pointer slot sits at offset 0x28.
struct OwnedBlockH {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
};

// Returns the block's pointer field at 0x28.
void* FUN_142653240(OwnedBlockH* self)
{
    return self->unk28;
}
}   // namespace f4m_142653240

// 1.10.163: 0x142653250
namespace f4m_142653250 {
// Answers the block's secondary link.
void* FUN_142653250(void** block)
{
    return block[1];
}
}   // namespace f4m_142653250

// 1.10.163: 0x1426538d0
namespace f4m_1426538d0 {
extern void (*DAT_1465a34c0)(void*);

struct Elem_1426538d0 {
    uint64_t raw[0x128 / 8];
};

struct Vec_1426538d0 {
    Elem_1426538d0* first;
    Elem_1426538d0* last;
    Elem_1426538d0* end;

    void FUN_1426538d0();
};

void FUN_142652be0(Elem_1426538d0* p);

// src: reasoned name (destroy and free element range)
void Vec_1426538d0::FUN_1426538d0() {
    Elem_1426538d0* p = first;
    if (p) {
        for (Elem_1426538d0* q = last; p != q; ++p) {
            if (p) {
                FUN_142652be0(p);
            }
        }
        DAT_1465a34c0(first);
        first = 0;
        last = 0;
        end = 0;
    }
}
}   // namespace f4m_1426538d0

// 1.10.163: 0x142653940
namespace f4m_142653940 {
struct Entry_142653940 {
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
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
};

struct ElementArray_1426539c0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t count;
    Entry_142653940 entries[1];
};

void FUN_142652be0(Entry_142653940* entry);
void FUN_1426539c0(ElementArray_1426539c0* table);

void FUN_142653940(ElementArray_1426539c0* table)
{
    if (table->unk00 == table->unk08) {
        for (uint64_t i = 0; i < table->count; ++i)
            FUN_142652be0(&table->entries[i]);
    } else {
        FUN_1426539c0(table);
    }
    table->count = 0;
}
}   // namespace f4m_142653940
