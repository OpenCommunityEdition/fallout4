#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>


// 1.10.163: 0x1413168e0
namespace f4m_1413168e0 {
struct Slot {
    uint64_t field_00;
    void* key;
};

static bool IsEmpty(const Slot* current, const Slot* end) { return current < end && current->key == 0; }

struct Table {
    uint64_t field_00;
    uint32_t field_08;
    uint32_t count;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    Slot* slots;
};

extern int FUN_141315440(void* context, Slot* slot);
int FUN_1413168e0(Table* table, void* context) {
    Slot* begin = table->slots;
    Slot* current = nullptr;
    Slot* end = nullptr;
    if (begin != nullptr) {
        end = begin + table->count;
        current = begin;
        while (IsEmpty(current, end))
            ++current;
    }
    Slot* last = nullptr;
    if (begin != nullptr) {
        last = begin + table->count;
    }
    int result = 1;
    while (current != last && result == 1) {
        result = FUN_141315440(context, current);
        do {
            ++current;
        } while (current < end && current->key == 0);
    }
    return result;
}
}   // namespace f4m_1413168e0

// 1.10.163: 0x141316990
namespace f4m_141316990 {
struct Slot {
    uint64_t field_00;
    void* key;
};

static bool IsEmpty(const Slot* current, const Slot* end) { return current < end && current->key == 0; }

struct Table {
    uint64_t field_00;
    uint32_t field_08;
    uint32_t count;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    Slot* slots;
};

extern int FUN_1413158a0(void* context, Slot* slot);
int FUN_141316990(Table* table, void* context) {
    Slot* begin = table->slots;
    Slot* current = nullptr;
    Slot* end = nullptr;
    if (begin != nullptr) {
        end = begin + table->count;
        current = begin;
        while (IsEmpty(current, end))
            ++current;
    }
    Slot* last = nullptr;
    if (begin != nullptr) {
        last = begin + table->count;
    }
    int result = 1;
    while (current != last && result == 1) {
        result = FUN_1413158a0(context, current);
        do {
            ++current;
        } while (current < end && current->key == 0);
    }
    return result;
}
}   // namespace f4m_141316990

// 1.10.163: 0x141316a40
namespace f4m_141316a40 {
struct Slot {
    uint64_t field_00;
    void* key;
};

static bool IsEmpty(const Slot* current, const Slot* end) { return current < end && current->key == 0; }

struct Table {
    uint64_t field_00;
    uint32_t field_08;
    uint32_t count;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    Slot* slots;
};

extern int FUN_141314cf0(void* context, Slot* slot);
int FUN_141316a40(Table* table, void* context) {
    Slot* begin = table->slots;
    Slot* current = nullptr;
    Slot* end = nullptr;
    if (begin != nullptr) {
        end = begin + table->count;
        current = begin;
        while (IsEmpty(current, end))
            ++current;
    }
    Slot* last = nullptr;
    if (begin != nullptr) {
        last = begin + table->count;
    }
    int result = 1;
    while (current != last && result == 1) {
        result = FUN_141314cf0(context, current);
        do {
            ++current;
        } while (current < end && current->key == 0);
    }
    return result;
}
}   // namespace f4m_141316a40

// 1.10.163: 0x141316b10
namespace f4m_141316b10 {
void FUN_141317110(void* self, void** value);

void FUN_141316b10(void* self, void* value)
{
    void* saved = value;
    FUN_141317110((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_141316b10
