#include "f4_common.h"
#include <memory>


// 1.10.163: 0x141420800
namespace f4m_141420800 {
struct Object_141420800
{
    void FUN_1403f71a0();
};

void FUN_140089b00(void* item, void* value);

// Visit callback: applies the captured value to the item, then updates the captured object if any.
struct ApplyVisitor_141420800
{
    void FUN_141420800(void* item);

    void* value;                    // 0x00
    Object_141420800** object;      // 0x08
};

void ApplyVisitor_141420800::FUN_141420800(void* item)
{
    FUN_140089b00(item, value);
    Object_141420800* target = *object;
    if (target)
        target->FUN_1403f71a0();
}
}   // namespace f4m_141420800

// 1.10.163: 0x141420880
namespace f4m_141420880 {
extern "C" void FUN_1400899e0(void* self, void* ptr, uint8_t flag);
extern "C" void FUN_1403f71a0(void* self);

struct FUN_141402f00_Struct {
    void* unk00;
    void** unk08;
};

extern "C" void FUN_141420880(FUN_141402f00_Struct* self, void* param)
{
    FUN_1400899e0(param, self->unk00, 1);
    void* target = *self->unk08;
    if (target != nullptr) {
        FUN_1403f71a0(target);
    }
}
}   // namespace f4m_141420880

// 1.10.163: 0x1414208c0
namespace f4m_1414208c0 {
struct ExtraDataList;
struct ChangeTarget;

struct ChangeDispatch
{
    void* lifecycleAndQueryMethods[13];
    void (*markChanged)(ChangeTarget*, uint32_t);
};

struct ChangeTarget
{
    ChangeDispatch* dispatch;
};

struct EntryUpdate
{
    uint8_t value;
    ChangeTarget** target;
};

void FUN_1400983b0(ExtraDataList* list, uint32_t type, uint8_t value);

void FUN_1414208c0(EntryUpdate* update, ExtraDataList* list)
{
    FUN_1400983b0(list, 0x20, update->value);
    ChangeTarget* target = *update->target;
    if (target)
        return target->dispatch->markChanged(target, 0x80000000u);
}
}   // namespace f4m_1414208c0

// 1.10.163: 0x141420900
namespace f4m_141420900 {
extern "C" void FUN_1400899e0(void* self, void* param, uint32_t flags);
extern "C" void FUN_1403f71a0(void* self);

struct FUN_14140d7f0_Struct {
    void* unk00;
    void** unk08;
};

extern "C" void FUN_141420900(FUN_14140d7f0_Struct* self, void* param)
{
    FUN_1400899e0(param, self->unk00, 0);
    void* ptr = *self->unk08;
    if (ptr != nullptr) {
        FUN_1403f71a0(ptr);
    }
}
}   // namespace f4m_141420900
