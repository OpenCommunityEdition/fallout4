#include "f4_common.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include <atomic>
#include <string.h>
#include <new>

// @f4 0x1423a8ef0
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_text::CSMSettings>   as3_value.h:712
namespace f4m_1423a8f00 {
void AS3_Value_Pick(void* apThis);

void* AS3_Value_op_assign(void* apThis)
{
	AS3_Value_Pick(apThis);
	return apThis;
}
}   // namespace f4m_1423a8f00

// @f4 0x1423a8f10
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_text::Font>   as3_value.h:712
namespace f4m_1423a8f20 {
void AS3_Value_Pick(void* apThis);

void* AS3_Value_op_assign_2(void* apThis)
{
	AS3_Value_Pick(apThis);
	return apThis;
}
}   // namespace f4m_1423a8f20

// @f4 0x1423a8f30
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_text::StaticText>   as3_value.h:712
namespace f4m_1423a8f40 {
void AS3_Value_Pick(void* apThis);

void* AS3_Value_op_assign_3(void* apThis)
{
	AS3_Value_Pick(apThis);
	return apThis;
}
}   // namespace f4m_1423a8f40

// @f4 0x1423a8f50
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet>   as3_value.h:712
namespace f4m_1423a8f60 {
void AS3_Value_Pick(void* apThis);

void* AS3_Value_op_assign_4(void* apThis)
{
	AS3_Value_Pick(apThis);
	return apThis;
}
}   // namespace f4m_1423a8f60

// @f4 0x1423a8f70
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_text::TextField>   as3_value.h:712
namespace f4m_1423a8f80 {
void AS3_Value_Pick(void* apThis);

void* AS3_Value_op_assign_5(void* apThis)
{
	AS3_Value_Pick(apThis);
	return apThis;
}
}   // namespace f4m_1423a8f80

// @f4 0x1423a8f90
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_text::TextFormat>   as3_value.h:712
namespace f4m_1423a8fa0 {
void AS3_Value_Pick(void* apThis);

void* AS3_Value_op_assign_6(void* apThis)
{
	AS3_Value_Pick(apThis);
	return apThis;
}
}   // namespace f4m_1423a8fa0

// @f4 0x1423a8fb0
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_text::TextLineMetrics>   as3_value.h:712
namespace f4m_1423a8fc0 {
void AS3_Value_Pick(void* apThis);

void* AS3_Value_op_assign_7(void* apThis)
{
	AS3_Value_Pick(apThis);
	return apThis;
}
}   // namespace f4m_1423a8fc0

// @f4 0x1423a8fd0
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot>   as3_value.h:712
namespace f4m_1423a8fe0 {
struct Object {
    void AS3_Value_Pick();
    Object* AS3_Value_op_assign_8();
};

// Runs the shared set-up step on the object and returns the object.
Object* Object::AS3_Value_op_assign_8()
{
    AS3_Value_Pick();
    return this;
}
}   // namespace f4m_1423a8fe0

// @f4 0x1423a9e90
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_text::CSMSettings>   as3_value.h:675
namespace f4m_1423a9ea0 {
// AS3_Value_Pick_2: a sort entry point: passes the range and the (empty) comparison object on to AS3_Value_Pick. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_1423a9ea0 {
};

void AS3_Value_Pick(void* a_first, void* a_last, Less_1423a9ea0 a_pred);

void AS3_Value_Pick_2(void* a_first, void* a_last, Less_1423a9ea0 a_pred)
{
    AS3_Value_Pick(a_first, a_last, a_pred);
}
}   // namespace f4m_1423a9ea0

// @f4 0x1423a9ea0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_text::Font>   as3_value.h:675
namespace f4m_1423a9eb0 {
// AS3_Value_Pick_3: a sort entry point: passes the range and the (empty) comparison object on to AS3_Value_Pick. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_1423a9eb0 {
};

void AS3_Value_Pick(void* a_first, void* a_last, Less_1423a9eb0 a_pred);

void AS3_Value_Pick_3(void* a_first, void* a_last, Less_1423a9eb0 a_pred)
{
    AS3_Value_Pick(a_first, a_last, a_pred);
}
}   // namespace f4m_1423a9eb0

// @f4 0x1423a9eb0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_text::StaticText>   as3_value.h:675
namespace f4m_1423a9ec0 {
// AS3_Value_Pick_4: a sort entry point: passes the range and the (empty) comparison object on to AS3_Value_Pick. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_1423a9ec0 {
};

void AS3_Value_Pick(void* a_first, void* a_last, Less_1423a9ec0 a_pred);

void AS3_Value_Pick_4(void* a_first, void* a_last, Less_1423a9ec0 a_pred)
{
    AS3_Value_Pick(a_first, a_last, a_pred);
}
}   // namespace f4m_1423a9ec0

// @f4 0x1423a9ec0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet>   as3_value.h:675
namespace f4m_1423a9ed0 {
// AS3_Value_Pick_5: a sort entry point: passes the range and the (empty) comparison object on to AS3_Value_Pick. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_1423a9ed0 {
};

void AS3_Value_Pick(void* a_first, void* a_last, Less_1423a9ed0 a_pred);

void AS3_Value_Pick_5(void* a_first, void* a_last, Less_1423a9ed0 a_pred)
{
    AS3_Value_Pick(a_first, a_last, a_pred);
}
}   // namespace f4m_1423a9ed0

// @f4 0x1423a9ed0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_text::TextField>   as3_value.h:675
namespace f4m_1423a9ee0 {
// AS3_Value_Pick_6: a sort entry point: passes the range and the (empty) comparison object on to AS3_Value_Pick. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_1423a9ee0 {
};

void AS3_Value_Pick(void* a_first, void* a_last, Less_1423a9ee0 a_pred);

void AS3_Value_Pick_6(void* a_first, void* a_last, Less_1423a9ee0 a_pred)
{
    AS3_Value_Pick(a_first, a_last, a_pred);
}
}   // namespace f4m_1423a9ee0

// @f4 0x1423a9ee0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_text::TextFormat>   as3_value.h:675
namespace f4m_1423a9ef0 {
// AS3_Value_Pick_7: a sort entry point: passes the range and the (empty) comparison object on to AS3_Value_Pick. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_1423a9ef0 {
};

void AS3_Value_Pick(void* a_first, void* a_last, Less_1423a9ef0 a_pred);

void AS3_Value_Pick_7(void* a_first, void* a_last, Less_1423a9ef0 a_pred)
{
    AS3_Value_Pick(a_first, a_last, a_pred);
}
}   // namespace f4m_1423a9ef0

// @f4 0x1423a9ef0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_text::TextLineMetrics>   as3_value.h:675
namespace f4m_1423a9f00 {
// AS3_Value_Pick_8: a sort entry point: passes the range and the (empty) comparison object on to AS3_Value_Pick. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_1423a9f00 {
};

void AS3_Value_Pick(void* a_first, void* a_last, Less_1423a9f00 a_pred);

void AS3_Value_Pick_8(void* a_first, void* a_last, Less_1423a9f00 a_pred)
{
    AS3_Value_Pick(a_first, a_last, a_pred);
}
}   // namespace f4m_1423a9f00

// @f4 0x1423a9f00
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot>   as3_value.h:675
namespace f4m_1423a9f10 {
// Stores a handle's payload pointer together with the value that goes with it.
void AS3_Value_Pick(void* handle, void* value);

// The pointer a payload record carries; such a record is passed whole.
struct HandlePayload
{
    void* pointer;  // 0x00
};

// Rebinds a handle to the payload record and value it is given.
void AS3_Value_Pick_9(HandlePayload payload, void* value)
{
    AS3_Value_Pick(payload.pointer, value);
}
}   // namespace f4m_1423a9f10

// @f4 0x1423ac980
// Scaleform::GFx::AS3::UnboxArgV2<long,double,double>::~UnboxArgV2<long,double,double>
namespace f4m_1423ac990 {
// Scaleform-style value: SetInt sets the kind (2 = int) and stores the int in the 16-byte data union.
union ValueData_1423ac990
{
    ValueData_1423ac990() {}
    ValueData_1423ac990(int32_t v) : intValue(v) {}
    int32_t intValue;
    uint64_t words[2];
};
struct Value_1423ac990
{
    void SetKind(uint32_t k) { flags = (flags & ~0x1fu) | k; }
    void SetInt(int32_t v) { SetKind(2); data = ValueData_1423ac990(v); }
    uint32_t flags;
    uint32_t pad04;
    uint64_t pad08;
    ValueData_1423ac990 data;
};

struct Machine_1423ac990
{
    char pad00[0xa8];
    bool locked;                // 0xA8
};

struct SetIntArgs_1423ac990
{
    Machine_1423ac990* machine;
    Value_1423ac990* result;
    int32_t value;
};
void AS3_UnboxArgV2_dtor(SetIntArgs_1423ac990* args)
{
    if (!args->machine->locked)
    {
        Value_1423ac990* result = args->result;
        result->SetInt(args->value);
    }
}
}   // namespace f4m_1423ac990

// @f4 0x1423aca10
// Scaleform::GFx::AS3::UnboxArgV2<bool,long,long>::~UnboxArgV2<bool,long,long>
namespace f4m_1423aca20 {
// Stores a boolean into a typed value slot unless the owner is locked (reasoned name kept as FUN_).

struct ValueOwner
{
    void* vtable;
    unsigned long long fields[20];
    bool locked;
};

struct ValuePayload_1423aca20
{
    union
    {
        bool b;
        long long i;
    };
    long long extra;
};

struct ValueSlot
{
    unsigned int typeFlags;
    unsigned int unused;
    unsigned long long reserved;
    ValuePayload_1423aca20 payload;
};

struct SetBoolContext_1423aca20
{
    ValueOwner* owner;
    ValueSlot* slot;
    bool value;
};

inline void StoreBool(ValueSlot* slot, bool value)
{
    slot->typeFlags = (slot->typeFlags & ~0x1eu) | 1u;
    ValuePayload_1423aca20 p;
    p.b = value;
    slot->payload = p;
}

void AS3_UnboxArgV2_dtor_3(SetBoolContext_1423aca20* ctx)
{
    if (!ctx->owner->locked)
    {
        ValueSlot* slot = ctx->slot;
        bool value = ctx->value;
        StoreBool(slot, value);
    }
}
}   // namespace f4m_1423aca20

// @f4 0x1423aca80
// Scaleform::GFx::AS3::UnboxArgV3<long,long,Scaleform::GFx::ASString const &,bool>::~UnboxArgV3<long,long,Scaleform::GFx::ASString const &,bool>
namespace f4m_1423aca90 {
namespace Scaleform {
namespace GFx {
struct ASStringNode {
    const char* text;
    void* manager;
    ASStringNode* lowerCase;
    unsigned references;
};

namespace AS3 {
struct VM {
    void* state[21];
    bool exceptionPending;
};

union ValueData {
    long integer;
    uint64_t words[2];
};

struct Value {
    unsigned flags;
    uint64_t metadata;
    ValueData data;

};

struct UnboxedArguments {
    VM* vm;
    Value* result;
    long integer;
    long argument;
    void* stringReference;
    ASStringNode* stringNode;

    ~UnboxedArguments();
};
}
}
}

extern "C" void GFx_ASStringNode_ReleaseNode(Scaleform::GFx::ASStringNode* node);

Scaleform::GFx::AS3::UnboxedArguments::~UnboxedArguments()
{
    ASStringNode* node = stringNode;
    if (--node->references == 0)
        GFx_ASStringNode_ReleaseNode(node);

    if (!vm->exceptionPending)
    {
        Value* destination = result;
        unsigned flags = destination->flags;
        long resultInteger = integer;
        destination->flags = (flags & ~0x1Du) | 2;
        ValueData output;
        output.integer = resultInteger;
        destination->data = output;
    }
}
}   // namespace f4m_1423aca90

// @f4 0x1423acad0
// Scaleform::GFx::AS3::UnboxArgV3<double,double,double,double>::~UnboxArgV3<double,double,double,double>
namespace f4m_1423acae0 {
struct TimeSpan {
    double start;
    double length;
};

struct TimerState {
    uint32_t flags;
    uint32_t unk04;
    uint64_t unk08;
    TimeSpan span;
};

struct TimerOwner {
    uint8_t unk00[0xa8];
    bool paused;
};

struct TimerStart {
    void AS3_UnboxArgV3_dtor();

    TimerOwner* owner;
    TimerState* timer;
    double time;
};

// Starts the timer at time unless the owner is paused.
void TimerStart::AS3_UnboxArgV3_dtor() {
    if (!owner->paused) {
        TimerState* state = timer;
        TimeSpan span;
        span.start = time;
        state->flags = (state->flags & ~0x1b) | 4;
        state->span = span;
    }
}
}   // namespace f4m_1423acae0
