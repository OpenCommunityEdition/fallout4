#include "f4_common.h"
#define _VARIADIC_MAX 10
#include <algorithm>
#include <stdarg.h>
#include <string.h>

// @f4 0x1425a7e30
// ??0Allocator@bnet@@QEAA@AEBV01@@Z
namespace f4m_1425a7e40 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" TargetStruct* bnet_Allocator_ctor(TargetStruct* self, TargetStruct* source)
{
    self->unk00 = source->unk00;
    self->unk08 = source->unk08;

    return self;
}
}   // namespace f4m_1425a7e40

// @f4 0x1425a7e50
// ??0Allocator@bnet@@QEAA@P6APEAX_K@ZP6AXPEAX@Z@Z
namespace f4m_1425a7e60 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* bnet_Allocator_ctor_2(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1425a7e60

// @f4 0x1425a7e60
// ??0Allocator@bnet@@QEAA@XZ
namespace f4m_1425a7e70 {
// The no-op callback stored in the object's first slot.
extern int FUN_1425a7ec0();

// Small object whose first slot is a callback pointer and whose second slot is a zeroed qword.
struct CallbackHolder {
    int (*callback)();
    int64_t unk08;
};

// bnet_Allocator_ctor_3: initialise a CallbackHolder in place and return it.
CallbackHolder* bnet_Allocator_ctor_3(CallbackHolder* self) {
    self->callback = &FUN_1425a7ec0;
    self->unk08 = 0;
    return self;
}
}   // namespace f4m_1425a7e70

// @f4 0x1425a7e80
// ??4Allocator@bnet@@QEAAAEAV01@AEBV01@@Z
namespace f4m_1425a7e90 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" TargetStruct* bnet_Allocator_op_assign(TargetStruct* self, TargetStruct* source)
{
    self->unk00 = source->unk00;
    self->unk08 = source->unk08;

    return self;
}
}   // namespace f4m_1425a7e90

// @f4 0x1425a7ea0
// ??8Allocator@bnet@@QEAA_NAEBV01@@Z
namespace f4m_1425a7eb0 {
struct Value
{
    uint64_t component1;
    uint64_t component2;
};

bool bnet_Allocator_op_equals(const Value& left, const Value& right)
{
    return (left.component1 == right.component1)
        && (left.component2 == right.component2);
}
}   // namespace f4m_1425a7eb0

// @f4 0x1425a7ec0
// ?NullReturningAllocator@?A0x99608a2e@bnet@@YAPEAX_K@Z
namespace f4m_1425a7ed0 {
// Returns zero.
int FUN_1425a7ec0() { return 0; }
}   // namespace f4m_1425a7ed0

// @f4 0x1425a7ed0
// ?Reset@Allocator@bnet@@QEAAXXZ
namespace f4m_1425a7ee0 {
void FUN_1425a7ec0(void* context);

// A callback with its context.
struct Callback
{
    void (*function)(void* context);
    void* context;
};

// Sets the callback to the default handler with no context.
void bnet_Allocator_Reset(Callback* callback)
{
    callback->context = 0;
    callback->function = FUN_1425a7ec0;
}
}   // namespace f4m_1425a7ee0
