#include "f4_common.h"
#include <stdint.h>
#include <type_traits>
#include <math.h>
#include <new>
#include <atomic>
#include <string.h>

// @f4 0x1423d7310
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter,2,double>::Func   as3_marshalling.h:2626
namespace f4m_1423d7320 {
struct ScaleformVMState
{
    char unk00[0xa8];
    bool exceptionRaised;
};

union ScaleformValueData
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct ScaleformValue
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ScaleformValueData data;

    void SetNumber(double value)
    {
        ScaleformValueData temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

class __multiple_inheritance ScaleformNumberSetter;
typedef void (ScaleformNumberSetter::*NumberSetterMethod)(double* value);

extern NumberSetterMethod AS3_ThunkFunc0_Method;
double GFx_NumberUtil_NaN(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_1423d7320(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = GFx_NumberUtil_NaN(context);
    (object->*AS3_ThunkFunc0_Method)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423d7320

// @f4 0x1423d7380
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter,10,double>::Func   as3_marshalling.h:2626
namespace f4m_1423d7390 {
struct ScaleformVMState
{
    char unk00[0xa8];
    bool exceptionRaised;
};

union ScaleformValueData
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct ScaleformValue
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ScaleformValueData data;

    void SetNumber(double value)
    {
        ScaleformValueData temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

class __multiple_inheritance ScaleformNumberSetter;
typedef void (ScaleformNumberSetter::*NumberSetterMethod)(double* value);

extern NumberSetterMethod AS3_ThunkFunc0_Method_2;
double GFx_NumberUtil_NaN(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_1423d7390(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = GFx_NumberUtil_NaN(context);
    (object->*AS3_ThunkFunc0_Method_2)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423d7390

// @f4 0x1423d73f0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter,3,Scaleform::GFx::AS3::Value const ,double>::Func   as3_marshalling.h:2636
namespace f4m_1423d7400 {
struct Object {
    char pad[0xa8];
    uint8_t disabled;
};

struct Source {
    char pad[0x10];
    int64_t base;
};

struct Request {
    Object* object;
    void* target;
    double amount;
};

double GFx_NumberUtil_NaN(void* first, Object* object, Source* source);
void AS3_Value_Convert2Number(void* context, uint32_t* count, double* amount);
extern int DAT_146593388;
extern void (*AS3_ThunkFunc1_Method)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void AS3_ThunkFunc1_Func(void* first, Object* object, Source* source, void* target, uint32_t count, void* context)
{
    int64_t base = source->base;
    Request request;

    request.amount = GFx_NumberUtil_NaN(first, object, source);
    request.object = object;
    request.target = target;
    if (count > 0) {
        AS3_Value_Convert2Number(context, &count, &request.amount);
    }
    if (object->disabled == 0) {
        AS3_ThunkFunc1_Method(DAT_146593388 + base, request.target, request.amount);
    }
}
}   // namespace f4m_1423d7400

// @f4 0x1423d7480
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter,11,Scaleform::GFx::AS3::Value const ,double>::Func   as3_marshalling.h:2636
namespace f4m_1423d7490 {
struct Object {
    char pad[0xa8];
    uint8_t disabled;
};

struct Source {
    char pad[0x10];
    int64_t base;
};

struct Request {
    Object* object;
    void* target;
    double amount;
};

double GFx_NumberUtil_NaN(void* first, Object* object, Source* source);
void AS3_Value_Convert2Number(void* context, uint32_t* count, double* amount);
extern int DAT_146593298;
extern void (*AS3_ThunkFunc1_Method_2)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void AS3_ThunkFunc1_Func_2(void* first, Object* object, Source* source, void* target, uint32_t count, void* context)
{
    int64_t base = source->base;
    Request request;

    request.amount = GFx_NumberUtil_NaN(first, object, source);
    request.object = object;
    request.target = target;
    if (count > 0) {
        AS3_Value_Convert2Number(context, &count, &request.amount);
    }
    if (object->disabled == 0) {
        AS3_ThunkFunc1_Method_2(DAT_146593298 + base, request.target, request.amount);
    }
}
}   // namespace f4m_1423d7490

// @f4 0x1423d7510
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter,0,double>::Func   as3_marshalling.h:2626
namespace f4m_1423d7520 {
struct ScaleformVMState
{
    char unk00[0xa8];
    bool exceptionRaised;
};

union ScaleformValueData
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct ScaleformValue
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ScaleformValueData data;

    void SetNumber(double value)
    {
        ScaleformValueData temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

class __multiple_inheritance ScaleformNumberSetter;
typedef void (ScaleformNumberSetter::*NumberSetterMethod)(double* value);

extern NumberSetterMethod AS3_ThunkFunc0_Method_3;
double GFx_NumberUtil_NaN(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_1423d7520(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = GFx_NumberUtil_NaN(context);
    (object->*AS3_ThunkFunc0_Method_3)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423d7520

// @f4 0x1423d7580
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter,4,double>::Func   as3_marshalling.h:2626
namespace f4m_1423d7590 {
struct ScaleformVMState
{
    char unk00[0xa8];
    bool exceptionRaised;
};

union ScaleformValueData
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct ScaleformValue
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ScaleformValueData data;

    void SetNumber(double value)
    {
        ScaleformValueData temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

class __multiple_inheritance ScaleformNumberSetter;
typedef void (ScaleformNumberSetter::*NumberSetterMethod)(double* value);

extern NumberSetterMethod AS3_ThunkFunc0_Method_4;
double GFx_NumberUtil_NaN(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_1423d7590(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = GFx_NumberUtil_NaN(context);
    (object->*AS3_ThunkFunc0_Method_4)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423d7590

// @f4 0x1423d75f0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter,12,bool>::Func   as3_marshalling.h:2626
namespace f4m_1423d7600 {
// Bound native method: the target object derives from two bases, so the stored member pointer carries a this adjustment.
struct NativeBaseA_1423d7600
{
    virtual ~NativeBaseA_1423d7600();
};

struct NativeBaseB_1423d7600
{
    virtual ~NativeBaseB_1423d7600();
};

struct NativeTarget_1423d7600 : NativeBaseA_1423d7600, NativeBaseB_1423d7600
{
};

extern void (NativeTarget_1423d7600::*AS3_ThunkFunc0_Method_5)(bool& result);

struct CallState_1423d7600
{
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    uint64_t unknown48;
    uint64_t unknown50;
    uint64_t unknown58;
    uint64_t unknown60;
    uint64_t unknown68;
    uint64_t unknown70;
    uint64_t unknown78;
    uint64_t unknown80;
    uint64_t unknown88;
    uint64_t unknown90;
    uint64_t unknown98;
    uint64_t unknownA0;
    bool failed;  // 0xA8
};

struct CallArgs_1423d7600
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget_1423d7600* target;  // 0x10
};

struct ResultValue_1423d7600
{
    bool flag;
    uint64_t extra;

    explicit ResultValue_1423d7600(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot_1423d7600
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue_1423d7600 value;  // 0x10
};

// The call keeps its inputs and the returned flag together; the method writes the flag through a reference.
struct CallContext
{
    CallState_1423d7600* state;
    ResultSlot_1423d7600* out;
    bool result;
};

void AS3_ThunkFunc0_Func(void* self, CallState_1423d7600* state, CallArgs_1423d7600* args, ResultSlot_1423d7600* out)
{
    CallContext context = { state, out, false };
    (args->target->*AS3_ThunkFunc0_Method_5)(context.result);
    if (!context.state->failed)
    {
        ResultSlot_1423d7600* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue_1423d7600(flag);
    }
}
}   // namespace f4m_1423d7600

// @f4 0x1423d7660
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::ColorMatrixFilter,0,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array> >::Func   as3_marshalling.h:2626
namespace f4m_1423d7670 {
struct RefObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;  // 20
};

struct Holder
{
    uint64_t unk00;
    uint64_t unk08;
    char* unk10;
};

struct Context
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    bool unkA8;
};

typedef void (*LookupFn)(char* base, RefObject** out);

extern LookupFn AS3_ThunkFunc0_Method_6;
extern int32_t DAT_146593088;

void AS3_Value_AssignUnsafe(void* target, RefObject* obj);
void AS3_RefCountBaseGC_ReleaseInternal(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        AS3_RefCountBaseGC_ReleaseInternal(obj);
    }
}

void AS3_ThunkFunc0_Func_2(void* unused, Context* ctx, Holder* holder, void* target)
{
    struct Locals
    {
        Context* ctx;
        void* target;
        RefObject* obj;
    } l;
    l.ctx = ctx;
    l.target = target;
    l.obj = nullptr;
    AS3_ThunkFunc0_Method_6(holder->unk10 + DAT_146593088, &l.obj);
    if (!l.ctx->unkA8) {
        void* t = l.target;
        RefObject* arg = l.obj;
        if (arg) {
            arg->refCount++;
            arg->refCount &= 0x8FBFFFFF;
        }
        AS3_Value_AssignUnsafe(t, arg);
        ReleaseRef(arg);
    }
    ReleaseRef(l.obj);
}
}   // namespace f4m_1423d7670

// @f4 0x1423d7710
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter,0,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter> >::Func   as3_marshalling.h:2626
namespace f4m_1423d7720 {
extern "C" {
    extern void (*AS3_ThunkFunc0_Method_7)(void* target, void** out);
    extern int32_t DAT_146593008;
}

void AS3_Value_AssignUnsafe(void* context, void* object);
void AS3_RefCountBaseGC_ReleaseInternal(void* object);

struct RefObject {
    uint8_t pad[0x20];
    uint32_t refCount;
};

struct Holder {
    uint8_t pad[0x10];
    void* base;
};

struct Caller {
    uint8_t pad[0xa8];
    uint8_t flag;
};

struct Frame {
    Caller* caller;
    void* target;
    RefObject* value;
    void* spare;
};

void AS3_ThunkFunc0_Func_3(void* context, Caller* caller, Holder* holder, void* target)
{
    Frame frame;
    frame.caller = caller;
    frame.target = target;
    frame.value = 0;
    AS3_ThunkFunc0_Method_7((void*)((int64_t)DAT_146593008 + (int64_t)holder->base), (void**)&frame.value);
    if (frame.caller->flag == 0) {
        void* t = frame.target;
        RefObject* extra = frame.value;
        if (extra != 0) {
            ++extra->refCount;
            extra->refCount &= 0x8fbfffffu;
        }
        AS3_Value_AssignUnsafe(t, extra);
        if (extra != 0 && ((uintptr_t)extra & 1) == 0) {
            uint32_t count = extra->refCount;
            if ((count & 0x3fffff) != 0) {
                --count;
                extra->refCount = count;
                AS3_RefCountBaseGC_ReleaseInternal(extra);
            }
        }
    }
    RefObject* v = frame.value;
    if (v != 0 && ((uintptr_t)v & 1) == 0) {
        uint32_t count = v->refCount;
        if ((count & 0x3fffff) != 0) {
            --count;
            v->refCount = count;
            AS3_RefCountBaseGC_ReleaseInternal(v);
        }
    }
}
}   // namespace f4m_1423d7720

// @f4 0x1423d77c0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter,5,Scaleform::GFx::AS3::Value const ,double>::Func   as3_marshalling.h:2636
namespace f4m_1423d77d0 {
struct Object {
    char pad[0xa8];
    uint8_t disabled;
};

struct Source {
    char pad[0x10];
    int64_t base;
};

struct Request {
    Object* object;
    void* target;
    double amount;
};

double GFx_NumberUtil_NaN(void* first, Object* object, Source* source);
void AS3_Value_Convert2Number(void* context, uint32_t* count, double* amount);
extern int DAT_1465933a8;
extern void (*AS3_ThunkFunc1_Method_3)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void AS3_ThunkFunc1_Func_3(void* first, Object* object, Source* source, void* target, uint32_t count, void* context)
{
    int64_t base = source->base;
    Request request;

    request.amount = GFx_NumberUtil_NaN(first, object, source);
    request.object = object;
    request.target = target;
    if (count > 0) {
        AS3_Value_Convert2Number(context, &count, &request.amount);
    }
    if (object->disabled == 0) {
        AS3_ThunkFunc1_Method_3(DAT_1465933a8 + base, request.target, request.amount);
    }
}
}   // namespace f4m_1423d77d0

// @f4 0x1423d7850
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter,13,Scaleform::GFx::AS3::Value const ,bool>::Func   as3_marshalling.h:2636
namespace f4m_1423d7860 {
struct Entry {
    char pad[0x10];
    char* data;
};

struct Source {
    char pad[0xa8];
    bool locked;
};

struct Unknown;

bool AS3_Value_Convert2Boolean(Unknown* arg);
extern int DAT_1465932b8;
extern void (*AS3_ThunkFunc1_Method_4)(char* destination, char* text, bool flag);

void AS3_ThunkFunc1_Func_4(void* unused, Source* source, Entry* entry, char* text, unsigned int count, Unknown* arg) {
    char* data = entry->data;
    bool flag = false;
    if (count > 0)
        flag = AS3_Value_Convert2Boolean(arg);
    if (!source->locked)
        AS3_ThunkFunc1_Method_4(data + DAT_1465932b8, text, flag);
}
}   // namespace f4m_1423d7860

// @f4 0x1423d7960
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter,1,Scaleform::GFx::AS3::Value const ,double>::Func   as3_marshalling.h:2636
namespace f4m_1423d7970 {
struct Object {
    char pad[0xa8];
    uint8_t disabled;
};

struct Source {
    char pad[0x10];
    int64_t base;
};

struct Request {
    Object* object;
    void* target;
    double amount;
};

double GFx_NumberUtil_NaN(void* first, Object* object, Source* source);
void AS3_Value_Convert2Number(void* context, uint32_t* count, double* amount);
extern int DAT_146592e88;
extern void (*AS3_ThunkFunc1_Method_5)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void AS3_ThunkFunc1_Func_5(void* first, Object* object, Source* source, void* target, uint32_t count, void* context)
{
    int64_t base = source->base;
    Request request;

    request.amount = GFx_NumberUtil_NaN(first, object, source);
    request.object = object;
    request.target = target;
    if (count > 0) {
        AS3_Value_Convert2Number(context, &count, &request.amount);
    }
    if (object->disabled == 0) {
        AS3_ThunkFunc1_Method_5(DAT_146592e88 + base, request.target, request.amount);
    }
}
}   // namespace f4m_1423d7970

// @f4 0x1423d79f0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter,6,unsigned long>::Func   as3_marshalling.h:2626
namespace f4m_1423d7a00 {
extern int DAT_1465933b8;
extern void (*AS3_ThunkFunc0_Method_8)(long long, unsigned int*);

struct Context {
    unsigned char field_00[0xa8];
    unsigned char disabled;
};

struct Source {
    long long field_00;
    long long field_08;
    long long offset;
};

struct Value16 {
    unsigned int code;
    unsigned int field_04;
    long long field_08;
};

struct Record {
    unsigned int flags;
    unsigned int field_04;
    long long field_08;
    Value16 value;
};

struct Lookup {
    Context* context;
    Record* record;
    unsigned int code;
};

// Looks up a value through the global callback and stores it in the record unless the context is disabled.
void AS3_ThunkFunc0_Func_4(void* unused, Context* context, Source* source, Record* record)
{
    Lookup lookup;
    lookup.context = context;
    lookup.record = record;
    lookup.code = 0;
    AS3_ThunkFunc0_Method_8(static_cast<long long>(DAT_1465933b8) + source->offset, &lookup.code);
    if (lookup.context->disabled == 0) {
        Record* target = lookup.record;
        unsigned int code = lookup.code;
        unsigned int flags = target->flags;
        target->flags = (flags & 0xffffffe3) | 3;
        Value16 result;
        result.code = code;
        target->value = result;
    }
}
}   // namespace f4m_1423d7a00

// @f4 0x1423d7a60
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter,14,bool>::Func   as3_marshalling.h:2626
namespace f4m_1423d7a70 {
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter, 14, bool>::Func
// Unboxes no arguments, calls the native accessor at its thunk offset and
// stores the returned bool into the result value. // src: PDB 1.10.155

// src: PDB 1.10.155
union VU1
{
    bool VBool;
    int VInt;
    unsigned int VUInt;
    char* VStr;
    void* VObj;
    double VNumber;
};

// src: PDB 1.10.155
struct VSUnion
{
    VU1 _1;
    void* _2;
};

// src: PDB 1.10.155
union VU
{
    VSUnion VS;
};

// ActionScript value: type flags followed by a 16-byte union. // src: PDB 1.10.155
struct Value
{
    unsigned int Flags;   // +0x00
    unsigned int m_pad04; // +0x04
    void* m_pad08;        // +0x08
    VU value;             // +0x10
};

// src: PDB 1.10.155
struct VM
{
    char pad[0xa8];
    bool HandleException; // +0xa8
};

// Argument collector of the thunk: the VM and result so the callee can be
// checked for a thrown exception, plus the native result storage. // src: PDB 1.10.155
template <class R>
struct UnboxArgV0
{
    VM* Vm;        // +0x00
    Value* Result; // +0x08
    R r;           // +0x10
};

extern void (*AS3_ThunkFunc0_Method_9)(char* instance, bool* result);
extern int DAT_1465932c8;

void AS3_ThunkFunc0_Func_5(const void* formal, VM* vm, const Value* obj, Value* result)
{
    UnboxArgV0<bool> args;

    args.Vm = vm;
    char* instance = (char*)obj->value.VS._1.VStr + DAT_1465932c8;
    args.Result = result;
    args.r = false;
    AS3_ThunkFunc0_Method_9(instance, &args.r);
    if (!args.Vm->HandleException)
    {
        bool bValue = args.r;
        VU returned;
        Value* pResult = args.Result;
        pResult->Flags = pResult->Flags & 0xFFFFFFE0 | 1;
        returned.VS._1.VBool = bValue;
        pResult->value = returned;
    }
}
}   // namespace f4m_1423d7a70

// @f4 0x1423d7ad0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::ColorMatrixFilter,2,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter> >::Func   as3_marshalling.h:2626
namespace f4m_1423d7ae0 {
struct RefObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;  // 20
};

struct Holder
{
    uint64_t unk00;
    uint64_t unk08;
    char* unk10;
};

struct Context
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    bool unkA8;
};

typedef void (*LookupFn)(char* base, RefObject** out);

extern LookupFn AS3_ThunkFunc0_Method_10;
extern int32_t DAT_1465930a8;

void AS3_Value_AssignUnsafe(void* target, RefObject* obj);
void AS3_RefCountBaseGC_ReleaseInternal(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        AS3_RefCountBaseGC_ReleaseInternal(obj);
    }
}

void AS3_ThunkFunc0_Func_6(void* unused, Context* ctx, Holder* holder, void* target)
{
    struct Locals
    {
        Context* ctx;
        void* target;
        RefObject* obj;
    } l;
    l.ctx = ctx;
    l.target = target;
    l.obj = nullptr;
    AS3_ThunkFunc0_Method_10(holder->unk10 + DAT_1465930a8, &l.obj);
    if (!l.ctx->unkA8) {
        void* t = l.target;
        RefObject* arg = l.obj;
        if (arg) {
            arg->refCount++;
            arg->refCount &= 0x8FBFFFFF;
        }
        AS3_Value_AssignUnsafe(t, arg);
        ReleaseRef(arg);
    }
    ReleaseRef(l.obj);
}
}   // namespace f4m_1423d7ae0

// @f4 0x1423d7b80
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter,2,double>::Func   as3_marshalling.h:2626
namespace f4m_1423d7b90 {
struct ScaleformVMState
{
    char unk00[0xa8];
    bool exceptionRaised;
};

union ScaleformValueData
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct ScaleformValue
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ScaleformValueData data;

    void SetNumber(double value)
    {
        ScaleformValueData temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

class __multiple_inheritance ScaleformNumberSetter;
typedef void (ScaleformNumberSetter::*NumberSetterMethod)(double* value);

extern NumberSetterMethod AS3_ThunkFunc0_Method_11;
double GFx_NumberUtil_NaN(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_1423d7b90(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = GFx_NumberUtil_NaN(context);
    (object->*AS3_ThunkFunc0_Method_11)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423d7b90

// @f4 0x1423d7bf0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter,7,Scaleform::GFx::AS3::Value const ,unsigned long>::Func   as3_marshalling.h:2636
namespace f4m_1423d7c00 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// The result of a value conversion.  src: modding community (Buffout 4 PDB)
class CheckResult {
public:
    CheckResult(bool ok) : result(ok) {}  // src: reasoned (returned through a hidden pointer, so it has a constructor)

    bool result;
};

// An ActionScript 3 value.  src: modding community (Buffout 4 PDB)
class Value {
public:
    // Scaleform::GFx::AS3::Value::Convert2UInt32  // src: modding community (Buffout 4 PDB)
    CheckResult AS3_Value_Convert2UInt32(unsigned long& result) const;

    void* GetObject() const { return object; }

    uint32_t flags;    // src: reasoned (the object pointer is at +0x10)
    void* bonus;
    void* object;
};

// The ActionScript 3 virtual machine.  src: RTTI
class VM {
public:
    bool IsException() const { return exceptionPending; }

    uint8_t pad000[0xA8];
    bool exceptionPending;  // src: reasoned (tested before the call)
};

// src: modding community (Buffout 4 PDB)
class ThunkInfo;

namespace Instances {
namespace fl_filters {
// class key unknown (no RTTI)
class __multiple_inheritance GlowFilter;
}
}

// The arguments of a one-argument method, read from the script values.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 {
    UnboxArgV1(VM& vm, R& result, uint32_t argc, Value* argv) : vm(vm), result(result), a0(0)
    {
        if (argc > 0) {
            argv[0].AS3_Value_Convert2UInt32(a0);
        }
    }

    VM& vm;
    R& result;
    A0 a0;
};

// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Instances::fl_filters::GlowFilter::*AS3_ThunkFunc1_Method_6)(Value& result, unsigned long a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_filters::GlowFilter, 7, Value, unsigned long>::Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_filters::GlowFilter* object = static_cast<Instances::fl_filters::GlowFilter*>(thisValue.GetObject());
    UnboxArgV1<Value, unsigned long> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*AS3_ThunkFunc1_Method_6)(args.result, args.a0);
    }
}

}
}
}
}   // namespace f4m_1423d7c00

// @f4 0x1423d7c60
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter,15,Scaleform::GFx::AS3::Value const ,bool>::Func   as3_marshalling.h:2636
namespace f4m_1423d7c70 {
struct Entry {
    char pad[0x10];
    char* data;
};

struct Source {
    char pad[0xa8];
    bool locked;
};

struct Unknown;

bool AS3_Value_Convert2Boolean(Unknown* arg);
extern int DAT_1465932d8;
extern void (*AS3_ThunkFunc1_Method_7)(char* destination, char* text, bool flag);

void AS3_ThunkFunc1_Func_6(void* unused, Source* source, Entry* entry, char* text, unsigned int count, Unknown* arg) {
    char* data = entry->data;
    bool flag = false;
    if (count > 0)
        flag = AS3_Value_Convert2Boolean(arg);
    if (!source->locked)
        AS3_ThunkFunc1_Method_7(data + DAT_1465932d8, text, flag);
}
}   // namespace f4m_1423d7c70

// @f4 0x1423d7cc0
// Scaleform::GFx::AS3::ClassTraits::fl_filters::ColorMatrixFilter::MakeClassTraits   as3_obj_filters_colormatrixfilter.cpp:201
namespace f4m_1423d7cd0 {
namespace Scaleform { namespace GFx { namespace AS3 {

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void* Alloc(size_t size, const void* info);
};

struct VM
{
    char pad00[0x30];
    MemoryHeap* MHeap;
};

struct ClassInfo;

template <class T>
struct Pickable
{
    T* pV;
    explicit Pickable(T* p) : pV(p) {}
};

}}}

using namespace Scaleform::GFx::AS3;

extern "C" void fl_Object_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void fl_Object_ctor_2(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void AS3_Class_ctor(void* cls, void* classTraits);
extern const ClassInfo AS3_fl_filters_ColorMatrixFilterCI;
extern const void* const DAT_142f0ebc0[];
extern const void* const DAT_142f0eb40[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_filters {
class ColorMatrixFilter
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    ColorMatrixFilter(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor(this, vm, ci);
        vtable = DAT_142f0ebc0;
    }
    static Pickable<ColorMatrixFilter> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_filters {
class ColorMatrixFilter
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    ColorMatrixFilter(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor_2(this, vm, ci);
        vtable = DAT_142f0eb40;
    }
};
}}

namespace Classes { namespace fl_filters {
class ColorMatrixFilter;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f0e0a0 (TypeInfo "ColorMatrixFilter", package "flash.filters"; its factory slot is this function)
Pickable<ClassTraits::fl_filters::ColorMatrixFilter> ClassTraits::fl_filters::ColorMatrixFilter::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<ColorMatrixFilter> ctr(new (mh) ColorMatrixFilter(vm, AS3_fl_filters_ColorMatrixFilterCI));
    Pickable<InstanceTraits::fl_filters::ColorMatrixFilter> itr(new (mh) InstanceTraits::fl_filters::ColorMatrixFilter(vm, AS3_fl_filters_ColorMatrixFilterCI));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_1423d7cd0

// @f4 0x1423d7da0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter,3,Scaleform::GFx::AS3::Value const ,double>::Func   as3_marshalling.h:2636
namespace f4m_1423d7db0 {
// Scaleform AS3 value: only the member read by this thunk. // src: PDB 1.10.155
struct As3Value
{
    char pad[0x10];
    char* str;
};

// Scaleform AS3 VM: only the exception flag read by this thunk. // src: PDB 1.10.155
struct As3Vm
{
    char pad[0xa8];
    unsigned char handleException;
};

// Arguments gathered for the AS3 thunk call. // src: PDB 1.10.155
struct UnboxArgs
{
    As3Vm* vm;
    void* self;
    double value;
};

// src: PDB 1.10.155
extern double GFx_NumberUtil_NaN();

// src: PDB 1.10.155
extern void AS3_Value_Convert2Number(const void* argv, unsigned int* pResult, double* pValue);

extern void (*AS3_ThunkFunc1_Method_8)(char* thisPtr, void* result, double value);
extern unsigned int DAT_146592ea8;

void AS3_ThunkFunc1_Func_7(const void* formal, As3Vm* vm, const As3Value* obj, void* result, unsigned int argc, const void* argv)
{
    char* thisPtr = obj->str;
    As3Vm* savedVm = vm;
    void* savedResult = result;
    UnboxArgs args;
    args.value = GFx_NumberUtil_NaN();
    args.vm = savedVm;
    args.self = savedResult;
    if (argc > 0)
        AS3_Value_Convert2Number(argv, &argc, &args.value);
    if (savedVm->handleException == 0)
        AS3_ThunkFunc1_Method_8(thisPtr + (int)DAT_146592ea8, args.self, args.value);
}
}   // namespace f4m_1423d7db0

// @f4 0x1423d7e30
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter,8,bool>::Func   as3_marshalling.h:2626
namespace f4m_1423d7e40 {
// Bound native method: the target object derives from two bases, so the stored member pointer carries a this adjustment.
struct NativeBaseA_1423d7e40
{
    virtual ~NativeBaseA_1423d7e40();
};

struct NativeBaseB_1423d7e40
{
    virtual ~NativeBaseB_1423d7e40();
};

struct NativeTarget_1423d7e40 : NativeBaseA_1423d7e40, NativeBaseB_1423d7e40
{
};

extern void (NativeTarget_1423d7e40::*AS3_ThunkFunc0_Method_12)(bool& result);

struct CallState_1423d7e40
{
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    uint64_t unknown48;
    uint64_t unknown50;
    uint64_t unknown58;
    uint64_t unknown60;
    uint64_t unknown68;
    uint64_t unknown70;
    uint64_t unknown78;
    uint64_t unknown80;
    uint64_t unknown88;
    uint64_t unknown90;
    uint64_t unknown98;
    uint64_t unknownA0;
    bool failed;  // 0xA8
};

struct CallArgs_1423d7e40
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget_1423d7e40* target;  // 0x10
};

struct ResultValue_1423d7e40
{
    bool flag;
    uint64_t extra;

    explicit ResultValue_1423d7e40(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot_1423d7e40
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue_1423d7e40 value;  // 0x10
};

// The call keeps its inputs and the returned flag together; the method writes the flag through a reference.
struct CallContext
{
    CallState_1423d7e40* state;
    ResultSlot_1423d7e40* out;
    bool result;
};

void AS3_ThunkFunc0_Func_7(void* self, CallState_1423d7e40* state, CallArgs_1423d7e40* args, ResultSlot_1423d7e40* out)
{
    CallContext context = { state, out, false };
    (args->target->*AS3_ThunkFunc0_Method_12)(context.result);
    if (!context.state->failed)
    {
        ResultSlot_1423d7e40* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue_1423d7e40(flag);
    }
}
}   // namespace f4m_1423d7e40

// @f4 0x1423d7ea0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter,16,bool>::Func   as3_marshalling.h:2626
namespace f4m_1423d7eb0 {
// Bound native method: the target object derives from two bases, so the stored member pointer carries a this adjustment.
struct NativeBaseA_1423d7eb0
{
    virtual ~NativeBaseA_1423d7eb0();
};

struct NativeBaseB_1423d7eb0
{
    virtual ~NativeBaseB_1423d7eb0();
};

struct NativeTarget_1423d7eb0 : NativeBaseA_1423d7eb0, NativeBaseB_1423d7eb0
{
};

extern void (NativeTarget_1423d7eb0::*AS3_ThunkFunc0_Method_13)(bool& result);

struct CallState_1423d7eb0
{
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    uint64_t unknown48;
    uint64_t unknown50;
    uint64_t unknown58;
    uint64_t unknown60;
    uint64_t unknown68;
    uint64_t unknown70;
    uint64_t unknown78;
    uint64_t unknown80;
    uint64_t unknown88;
    uint64_t unknown90;
    uint64_t unknown98;
    uint64_t unknownA0;
    bool failed;  // 0xA8
};

struct CallArgs_1423d7eb0
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget_1423d7eb0* target;  // 0x10
};

struct ResultValue_1423d7eb0
{
    bool flag;
    uint64_t extra;

    explicit ResultValue_1423d7eb0(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot_1423d7eb0
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue_1423d7eb0 value;  // 0x10
};

// The call keeps its inputs and the returned flag together; the method writes the flag through a reference.
struct CallContext
{
    CallState_1423d7eb0* state;
    ResultSlot_1423d7eb0* out;
    bool result;
};

void AS3_ThunkFunc0_Func_8(void* self, CallState_1423d7eb0* state, CallArgs_1423d7eb0* args, ResultSlot_1423d7eb0* out)
{
    CallContext context = { state, out, false };
    (args->target->*AS3_ThunkFunc0_Method_13)(context.result);
    if (!context.state->failed)
    {
        ResultSlot_1423d7eb0* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue_1423d7eb0(flag);
    }
}
}   // namespace f4m_1423d7eb0

// @f4 0x1423d7f10
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter,4,double>::Func   as3_marshalling.h:2626
namespace f4m_1423d7f20 {
struct ScaleformVMState
{
    char unk00[0xa8];
    bool exceptionRaised;
};

union ScaleformValueData
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct ScaleformValue
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ScaleformValueData data;

    void SetNumber(double value)
    {
        ScaleformValueData temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

class __multiple_inheritance ScaleformNumberSetter;
typedef void (ScaleformNumberSetter::*NumberSetterMethod)(double* value);

extern NumberSetterMethod AS3_ThunkFunc0_Method_14;
double GFx_NumberUtil_NaN(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_1423d7f20(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = GFx_NumberUtil_NaN(context);
    (object->*AS3_ThunkFunc0_Method_14)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423d7f20

// @f4 0x1423d7f80
// Scaleform::GFx::AS3::ClassTraits::fl_filters::BitmapFilterQuality::MakeClassTraits   as3_obj_filters_bitmapfilterquality.cpp:66
namespace f4m_1423d7f90 {
namespace Scaleform { namespace GFx { namespace AS3 {

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void* Alloc(size_t size, const void* info);
};

struct VM
{
    char pad00[0x30];
    MemoryHeap* MHeap;
};

struct ClassInfo;

template <class T>
struct Pickable
{
    T* pV;
    explicit Pickable(T* p) : pV(p) {}
};

}}}

using namespace Scaleform::GFx::AS3;

extern "C" void fl_Object_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void* fl_Object_ctor_2(void* traits, VM& vm, const ClassInfo& ci);
extern "C" void ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void AS3_Class_ctor(void* cls, void* classTraits) throw();
extern const ClassInfo AS3_fl_filters_BitmapFilterQualityCI;
extern const void* const DAT_142f0e6c0[];
extern const void* const DAT_142f0e720[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_filters {
class BitmapFilterQuality
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    BitmapFilterQuality(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor(this, vm, ci);
        vtable = DAT_142f0e6c0;
    }
    static Pickable<BitmapFilterQuality> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_filters {
class BitmapFilterQuality;
}}

namespace Classes { namespace fl_filters {
class BitmapFilterQuality
{
public:
    const void* const* vtable;
    char pad08[0x48];
    uint32_t HIGH;
    uint32_t LOW;
    uint32_t MEDIUM;
    char pad5c[0x4];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    BitmapFilterQuality(ClassTraits::fl_filters::BitmapFilterQuality& traits)
    {
        AS3_Class_ctor(this, &traits);
        vtable = DAT_142f0e720;
        HIGH = 3;
        LOW = 1;
        MEDIUM = 2;
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f0c080 (TypeInfo "BitmapFilterQuality", package "flash.filters"; its factory slot is this function)
Pickable<ClassTraits::fl_filters::BitmapFilterQuality> ClassTraits::fl_filters::BitmapFilterQuality::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<BitmapFilterQuality> ctr(new (mh) BitmapFilterQuality(vm, AS3_fl_filters_BitmapFilterQualityCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_filters::BitmapFilterQuality> itr(static_cast<InstanceTraits::fl_filters::BitmapFilterQuality*>(itrMemory ? fl_Object_ctor_2(itrMemory, vm, AS3_fl_filters_BitmapFilterQualityCI) : 0));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_filters::BitmapFilterQuality> cl(new (mh) Classes::fl_filters::BitmapFilterQuality(*ctr.pV));
    return ctr;
}
}   // namespace f4m_1423d7f90

// @f4 0x1423d8080
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter,9,Scaleform::GFx::AS3::Value const ,bool>::Func   as3_marshalling.h:2636
namespace f4m_1423d8090 {
struct MovieState1423d8090 {
    char pad[0xa8];
    bool paused;
};

struct MovieObject1423d8090 {
    char pad[0x10];
    char* base;
};

class Handler1423d8090 {
public:
    void Call(MovieState1423d8090* state, MovieObject1423d8090* object, void* result, uint32_t argCount, void* args);
};

bool AS3_Value_Convert2Boolean(void* value);
extern int DAT_1465933e8;
extern void (*AS3_ThunkFunc1_Method_9)(void* target, void* result, bool flag);

// src: reasoned name (forwards the first argument as a bool to the bound setter unless paused)
void Handler1423d8090::Call(MovieState1423d8090* state, MovieObject1423d8090* object, void* result, uint32_t argCount, void* args)
{
    char* base = object->base;
    bool flag = false;
    if (argCount > 0)
        flag = AS3_Value_Convert2Boolean(args);
    if (!state->paused)
        AS3_ThunkFunc1_Method_9(base + DAT_1465933e8, result, flag);
}
}   // namespace f4m_1423d8090

// @f4 0x1423d80e0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter,17,Scaleform::GFx::AS3::Value const ,bool>::Func   as3_marshalling.h:2636
namespace f4m_1423d80f0 {
struct Entry {
    char pad[0x10];
    char* data;
};

struct Source {
    char pad[0xa8];
    bool locked;
};

struct Unknown;

bool AS3_Value_Convert2Boolean(Unknown* arg);
extern int DAT_1465932f8;
extern void (*AS3_ThunkFunc1_Method_10)(char* destination, char* text, bool flag);

void AS3_ThunkFunc1_Func_8(void* unused, Source* source, Entry* entry, char* text, unsigned int count, Unknown* arg) {
    char* data = entry->data;
    bool flag = false;
    if (count > 0)
        flag = AS3_Value_Convert2Boolean(arg);
    if (!source->locked)
        AS3_ThunkFunc1_Method_10(data + DAT_1465932f8, text, flag);
}
}   // namespace f4m_1423d80f0

// @f4 0x1423d8140
// Scaleform::GFx::AS3::ClassTraits::fl_filters::BevelFilter::MakeClassTraits   as3_obj_filters_bevelfilter.cpp:454
namespace f4m_1423d8150 {
namespace Scaleform { namespace GFx { namespace AS3 {

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void* Alloc(size_t size, const void* info);
};

struct VM
{
    char pad00[0x30];
    MemoryHeap* MHeap;
};

struct ClassInfo;

template <class T>
struct Pickable
{
    T* pV;
    explicit Pickable(T* p) : pV(p) {}
};

}}}

using namespace Scaleform::GFx::AS3;

extern "C" void fl_Object_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void fl_Object_ctor_2(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void AS3_Class_ctor(void* cls, void* classTraits);
extern const ClassInfo AS3_fl_filters_BevelFilterCI;
extern const void* const DAT_142f0e5c0[];
extern const void* const DAT_142f0e540[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_filters {
class BevelFilter
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    BevelFilter(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor(this, vm, ci);
        vtable = DAT_142f0e5c0;
    }
    static Pickable<BevelFilter> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_filters {
class BevelFilter
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    BevelFilter(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor_2(this, vm, ci);
        vtable = DAT_142f0e540;
    }
};
}}

namespace Classes { namespace fl_filters {
class BevelFilter;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f0e040 (TypeInfo "BevelFilter", package "flash.filters"; its factory slot is this function)
Pickable<ClassTraits::fl_filters::BevelFilter> ClassTraits::fl_filters::BevelFilter::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<BevelFilter> ctr(new (mh) BevelFilter(vm, AS3_fl_filters_BevelFilterCI));
    Pickable<InstanceTraits::fl_filters::BevelFilter> itr(new (mh) InstanceTraits::fl_filters::BevelFilter(vm, AS3_fl_filters_BevelFilterCI));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_1423d8150

// @f4 0x1423d8220
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter,5,Scaleform::GFx::AS3::Value const ,double>::Func   as3_marshalling.h:2636
namespace f4m_1423d8230 {
class __multiple_inheritance Listener;
struct Movie;
struct Event;
struct MovieContext
{
    void* movieState[21];
    bool blockCallbacks;
};

struct CallbackTarget
{
    void* handler;
    Movie* movie;
    Listener* listener;
};

class ConversionResult
{
    bool succeeded;

public:
    ConversionResult(bool success) : succeeded(success) {}
};

struct ActionValue
{
    ConversionResult AS3_Value_Convert2Number(double* number) const;
};

struct CallbackArguments
{
    MovieContext* context;
    Event* event;
    double number;
};

double GFx_NumberUtil_NaN();
extern void (Listener::*AS3_ThunkFunc1_Method_11)(Event*, double);

void AS3_ThunkFunc1_Func_9(void* handler, MovieContext* context, const CallbackTarget* target,
    Event* event, uint32_t argumentCount, const ActionValue* arguments)
{
    Listener* listener = target->listener;
    const double number = GFx_NumberUtil_NaN();
    CallbackArguments callback = { context, event, number };
    if (argumentCount > 0)
        arguments[0].AS3_Value_Convert2Number(&callback.number);

    if (!context->blockCallbacks)
        (listener->*AS3_ThunkFunc1_Method_11)(callback.event, callback.number);
}
}   // namespace f4m_1423d8230

// @f4 0x1423d82b0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter,10,bool>::Func   as3_marshalling.h:2626
namespace f4m_1423d82c0 {
// Bound native method: the target object derives from two bases, so the stored member pointer carries a this adjustment.
struct NativeBaseA_1423d82c0
{
    virtual ~NativeBaseA_1423d82c0();
};

struct NativeBaseB_1423d82c0
{
    virtual ~NativeBaseB_1423d82c0();
};

struct NativeTarget_1423d82c0 : NativeBaseA_1423d82c0, NativeBaseB_1423d82c0
{
};

extern void (NativeTarget_1423d82c0::*AS3_ThunkFunc0_Method_15)(bool& result);

struct CallState_1423d82c0
{
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    uint64_t unknown48;
    uint64_t unknown50;
    uint64_t unknown58;
    uint64_t unknown60;
    uint64_t unknown68;
    uint64_t unknown70;
    uint64_t unknown78;
    uint64_t unknown80;
    uint64_t unknown88;
    uint64_t unknown90;
    uint64_t unknown98;
    uint64_t unknownA0;
    bool failed;  // 0xA8
};

struct CallArgs_1423d82c0
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget_1423d82c0* target;  // 0x10
};

struct ResultValue_1423d82c0
{
    bool flag;
    uint64_t extra;

    explicit ResultValue_1423d82c0(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot_1423d82c0
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue_1423d82c0 value;  // 0x10
};

// The call keeps its inputs and the returned flag together; the method writes the flag through a reference.
struct CallContext
{
    CallState_1423d82c0* state;
    ResultSlot_1423d82c0* out;
    bool result;
};

void AS3_ThunkFunc0_Func_9(void* self, CallState_1423d82c0* state, CallArgs_1423d82c0* args, ResultSlot_1423d82c0* out)
{
    CallContext context = { state, out, false };
    (args->target->*AS3_ThunkFunc0_Method_15)(context.result);
    if (!context.state->failed)
    {
        ResultSlot_1423d82c0* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue_1423d82c0(flag);
    }
}
}   // namespace f4m_1423d82c0

// @f4 0x1423d8320
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter,18,long>::Func   as3_marshalling.h:2626
namespace f4m_1423d8330 {
extern int DAT_146593308;
extern void (*AS3_ThunkFunc0_Method_16)(long long, unsigned int*);

struct Context {
    unsigned char field_00[0xa8];
    unsigned char disabled;
};

struct Source {
    long long field_00;
    long long field_08;
    long long offset;
};

struct Value16 {
    unsigned int code;
    unsigned int field_04;
    long long field_08;
};

struct Record {
    unsigned int flags;
    unsigned int field_04;
    long long field_08;
    Value16 value;
};

struct Lookup {
    Context* context;
    Record* record;
    unsigned int code;
};

// Looks up a value through the global callback and stores it in the record unless the context is disabled.
void AS3_ThunkFunc0_Func_10(void* unused, Context* context, Source* source, Record* record)
{
    Lookup lookup;
    lookup.context = context;
    lookup.record = record;
    lookup.code = 0;
    AS3_ThunkFunc0_Method_16(static_cast<long long>(DAT_146593308) + source->offset, &lookup.code);
    if (lookup.context->disabled == 0) {
        Record* target = lookup.record;
        unsigned int code = lookup.code;
        unsigned int flags = target->flags;
        target->flags = (flags & 0xffffffe2) | 2;
        Value16 result;
        result.code = code;
        target->value = result;
    }
}
}   // namespace f4m_1423d8330

// @f4 0x1423d8390
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter,6,double>::Func   as3_marshalling.h:2626
namespace f4m_1423d83a0 {
struct ScaleformVMState
{
    char unk00[0xa8];
    bool exceptionRaised;
};

union ScaleformValueData
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct ScaleformValue
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ScaleformValueData data;

    void SetNumber(double value)
    {
        ScaleformValueData temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

class __multiple_inheritance ScaleformNumberSetter;
typedef void (ScaleformNumberSetter::*NumberSetterMethod)(double* value);

extern NumberSetterMethod AS3_ThunkFunc0_Method_17;
double GFx_NumberUtil_NaN(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_1423d83a0(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = GFx_NumberUtil_NaN(context);
    (object->*AS3_ThunkFunc0_Method_17)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423d83a0

// @f4 0x1423d8400
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter,11,Scaleform::GFx::AS3::Value const ,bool>::Func   as3_marshalling.h:2636
namespace f4m_1423d8410 {
struct Entry {
    char pad[0x10];
    char* data;
};

struct Source {
    char pad[0xa8];
    bool locked;
};

struct Unknown;

bool AS3_Value_Convert2Boolean(Unknown* arg);
extern int DAT_146593408;
extern void (*AS3_ThunkFunc1_Method_12)(char* destination, char* text, bool flag);

void AS3_ThunkFunc1_Func_10(void* unused, Source* source, Entry* entry, char* text, unsigned int count, Unknown* arg) {
    char* data = entry->data;
    bool flag = false;
    if (count > 0)
        flag = AS3_Value_Convert2Boolean(arg);
    if (!source->locked)
        AS3_ThunkFunc1_Method_12(data + DAT_146593408, text, flag);
}
}   // namespace f4m_1423d8410

// @f4 0x1423d8460
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter,19,Scaleform::GFx::AS3::Value const ,long>::Func   as3_marshalling.h:2636
namespace f4m_1423d8470 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// The result of a value conversion.  src: modding community (Buffout 4 PDB)
class CheckResult {
public:
    CheckResult(bool ok) : result(ok) {}  // src: reasoned (returned through a hidden pointer, so it has a constructor)

    bool result;
};

// An ActionScript 3 value.  src: modding community (Buffout 4 PDB)
class Value {
public:
    // Scaleform::GFx::AS3::Value::Convert2Int32  // src: modding community (Buffout 4 PDB)
    CheckResult AS3_Value_Convert2Int32(long& result) const;

    void* GetObject() const { return object; }

    uint32_t flags;    // src: reasoned (the object pointer is at +0x10)
    void* bonus;
    void* object;
};

// The ActionScript 3 virtual machine.  src: RTTI
class VM {
public:
    bool IsException() const { return exceptionPending; }

    uint8_t pad000[0xA8];
    bool exceptionPending;  // src: reasoned (tested before the call)
};

// src: modding community (Buffout 4 PDB)
class ThunkInfo;

namespace Instances {
namespace fl_filters {
// class key unknown (no RTTI)
class __multiple_inheritance DropShadowFilter;
}
}

// The arguments of a one-argument method, read from the script values.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 {
    UnboxArgV1(VM& vm, R& result, uint32_t argc, Value* argv) : vm(vm), result(result), a0(0)
    {
        if (argc > 0) {
            argv[0].AS3_Value_Convert2Int32(a0);
        }
    }

    VM& vm;
    R& result;
    A0 a0;
};

// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Instances::fl_filters::DropShadowFilter::*AS3_ThunkFunc1_Method_13)(Value& result, long a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_filters::DropShadowFilter, 19, Value, long>::Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_filters::DropShadowFilter* object = static_cast<Instances::fl_filters::DropShadowFilter*>(thisValue.GetObject());
    UnboxArgV1<Value, long> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*AS3_ThunkFunc1_Method_13)(args.result, args.a0);
    }
}

}
}
}
}   // namespace f4m_1423d8470

// @f4 0x1423d84d0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter,7,Scaleform::GFx::AS3::Value const ,double>::Func   as3_marshalling.h:2636
namespace f4m_1423d84e0 {
struct Object {
    char pad[0xa8];
    uint8_t disabled;
};

struct Source {
    char pad[0x10];
    int64_t base;
};

struct Request {
    Object* object;
    void* target;
    double amount;
};

double GFx_NumberUtil_NaN(void* first, Object* object, Source* source);
void AS3_Value_Convert2Number(void* context, uint32_t* count, double* amount);
extern int DAT_146592ee8;
extern void (*AS3_ThunkFunc1_Method_14)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void AS3_ThunkFunc1_Func_11(void* first, Object* object, Source* source, void* target, uint32_t count, void* context)
{
    int64_t base = source->base;
    Request request;

    request.amount = GFx_NumberUtil_NaN(first, object, source);
    request.object = object;
    request.target = target;
    if (count > 0) {
        AS3_Value_Convert2Number(context, &count, &request.amount);
    }
    if (object->disabled == 0) {
        AS3_ThunkFunc1_Method_14(DAT_146592ee8 + base, request.target, request.amount);
    }
}
}   // namespace f4m_1423d84e0

// @f4 0x1423d8560
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter,12,long>::Func   as3_marshalling.h:2626
namespace f4m_1423d8570 {
extern int DAT_146593418;
extern void (*AS3_ThunkFunc0_Method_18)(long long, unsigned int*);

struct Context {
    unsigned char field_00[0xa8];
    unsigned char disabled;
};

struct Source {
    long long field_00;
    long long field_08;
    long long offset;
};

struct Value16 {
    unsigned int code;
    unsigned int field_04;
    long long field_08;
};

struct Record {
    unsigned int flags;
    unsigned int field_04;
    long long field_08;
    Value16 value;
};

struct Lookup {
    Context* context;
    Record* record;
    unsigned int code;
};

// Looks up a value through the global callback and stores it in the record unless the context is disabled.
void AS3_ThunkFunc0_Func_11(void* unused, Context* context, Source* source, Record* record)
{
    Lookup lookup;
    lookup.context = context;
    lookup.record = record;
    lookup.code = 0;
    AS3_ThunkFunc0_Method_18(static_cast<long long>(DAT_146593418) + source->offset, &lookup.code);
    if (lookup.context->disabled == 0) {
        Record* target = lookup.record;
        unsigned int code = lookup.code;
        unsigned int flags = target->flags;
        target->flags = (flags & 0xffffffe2) | 2;
        Value16 result;
        result.code = code;
        target->value = result;
    }
}
}   // namespace f4m_1423d8570

// @f4 0x1423d85d0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter,20,double>::Func   as3_marshalling.h:2626
namespace f4m_1423d85e0 {
struct ScaleformVMState
{
    char unk00[0xa8];
    bool exceptionRaised;
};

union ScaleformValueData
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct ScaleformValue
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ScaleformValueData data;

    void SetNumber(double value)
    {
        ScaleformValueData temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

class __multiple_inheritance ScaleformNumberSetter;
typedef void (ScaleformNumberSetter::*NumberSetterMethod)(double* value);

extern NumberSetterMethod AS3_ThunkFunc0_Method_19;
double GFx_NumberUtil_NaN(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_1423d85e0(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = GFx_NumberUtil_NaN(context);
    (object->*AS3_ThunkFunc0_Method_19)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423d85e0

// @f4 0x1423d8640
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter,8,double>::Func   as3_marshalling.h:2626
namespace f4m_1423d8650 {
struct ScaleformVMState
{
    char unk00[0xa8];
    bool exceptionRaised;
};

union ScaleformValueData
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct ScaleformValue
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ScaleformValueData data;

    void SetNumber(double value)
    {
        ScaleformValueData temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

class __multiple_inheritance ScaleformNumberSetter;
typedef void (ScaleformNumberSetter::*NumberSetterMethod)(double* value);

extern NumberSetterMethod AS3_ThunkFunc0_Method_20;
double GFx_NumberUtil_NaN(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_1423d8650(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = GFx_NumberUtil_NaN(context);
    (object->*AS3_ThunkFunc0_Method_20)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423d8650

// @f4 0x1423d86b0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter,13,Scaleform::GFx::AS3::Value const ,long>::Func   as3_marshalling.h:2636
namespace f4m_1423d86c0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// The result of a value conversion.  src: modding community (Buffout 4 PDB)
class CheckResult {
public:
    CheckResult(bool ok) : result(ok) {}  // src: reasoned (returned through a hidden pointer, so it has a constructor)

    bool result;
};

// An ActionScript 3 value.  src: modding community (Buffout 4 PDB)
class Value {
public:
    // Scaleform::GFx::AS3::Value::Convert2Int32  // src: modding community (Buffout 4 PDB)
    CheckResult AS3_Value_Convert2Int32(long& result) const;

    void* GetObject() const { return object; }

    uint32_t flags;    // src: reasoned (the object pointer is at +0x10)
    void* bonus;
    void* object;
};

// The ActionScript 3 virtual machine.  src: RTTI
class VM {
public:
    bool IsException() const { return exceptionPending; }

    uint8_t pad000[0xA8];
    bool exceptionPending;  // src: reasoned (tested before the call)
};

// src: modding community (Buffout 4 PDB)
class ThunkInfo;

namespace Instances {
namespace fl_filters {
// class key unknown (no RTTI)
class __multiple_inheritance GlowFilter;
}
}

// The arguments of a one-argument method, read from the script values.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 {
    UnboxArgV1(VM& vm, R& result, uint32_t argc, Value* argv) : vm(vm), result(result), a0(0)
    {
        if (argc > 0) {
            argv[0].AS3_Value_Convert2Int32(a0);
        }
    }

    VM& vm;
    R& result;
    A0 a0;
};

// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Instances::fl_filters::GlowFilter::*AS3_ThunkFunc1_Method_15)(Value& result, long a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_filters::GlowFilter, 13, Value, long>::Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_filters::GlowFilter* object = static_cast<Instances::fl_filters::GlowFilter*>(thisValue.GetObject());
    UnboxArgV1<Value, long> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*AS3_ThunkFunc1_Method_15)(args.result, args.a0);
    }
}

}
}
}
}   // namespace f4m_1423d86c0

// @f4 0x1423d8720
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter,21,Scaleform::GFx::AS3::Value const ,double>::Func   as3_marshalling.h:2636
namespace f4m_1423d8730 {
struct Target_1423d8730
{
    uint8_t unk00[0xA8];
    bool    readOnly; // 0xA8
};

struct Holder_1423d8730
{
    uint8_t  unk00[0x10];
    uint8_t* object; // 0x10
};

struct Converter_1423d8730
{
    void AS3_Value_Convert2Number(uint32_t* count, double* value);
};

// The setter currently bound to the member, and the member's offset.
extern void (*AS3_ThunkFunc1_Method_16)(void* member, void* context, double value);
extern int32_t DAT_146593338;

struct Assignment_1423d8730
{
    Target_1423d8730* target;
    void*             context;
    double            value;
};

struct Binding_1423d8730
{
    double GFx_NumberUtil_NaN(Target_1423d8730* target, Holder_1423d8730* holder, void* context);
    void   AS3_ThunkFunc1_Func_12(Target_1423d8730* target, Holder_1423d8730* holder, void* context, uint32_t count,
                         Converter_1423d8730* converter);
};

// Evaluates the value, lets the converter adjust it when there are arguments, and stores it in the bound member.
void Binding_1423d8730::AS3_ThunkFunc1_Func_12(Target_1423d8730* target, Holder_1423d8730* holder, void* context, uint32_t count,
                                      Converter_1423d8730* converter)
{
    uint8_t* object = holder->object;
    Assignment_1423d8730 assignment;
    assignment.value = GFx_NumberUtil_NaN(target, holder, context);
    assignment.target = target;
    assignment.context = context;
    if (count > 0)
    {
        converter->AS3_Value_Convert2Number(&count, &assignment.value);
    }
    if (!target->readOnly)
    {
        AS3_ThunkFunc1_Method_16(object + DAT_146593338, assignment.context, assignment.value);
    }
}
}   // namespace f4m_1423d8730

// @f4 0x1423d87b0
// Scaleform::GFx::AS3::ClassTraits::fl_filters::BitmapFilterType::MakeClassTraits   as3_obj_filters_bitmapfiltertype.cpp:66
namespace f4m_1423d87c0 {
namespace Scaleform { namespace GFx { namespace AS3 {

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void* Alloc(size_t size, const void* info);
};

struct VM
{
    char pad00[0x30];
    MemoryHeap* MHeap;
};

struct ClassInfo;

template <class T>
struct Pickable
{
    T* pV;
    explicit Pickable(T* p) : pV(p) {}
};

}}}

using namespace Scaleform::GFx::AS3;

extern "C" void fl_Object_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void* fl_Object_ctor_2(void* traits, VM& vm, const ClassInfo& ci);
extern "C" void ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void AS3_Class_ctor(void* cls, void* classTraits) throw();
extern const ClassInfo AS3_fl_filters_BitmapFilterTypeCI;
extern const void* const DAT_142f0e7f0[];
extern const void* const DAT_142f0e850[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_filters {
class BitmapFilterType
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    BitmapFilterType(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor(this, vm, ci);
        vtable = DAT_142f0e7f0;
    }
    static Pickable<BitmapFilterType> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_filters {
class BitmapFilterType;
}}

namespace Classes { namespace fl_filters {
class BitmapFilterType
{
public:
    const void* const* vtable;
    char pad08[0x48];
    const char* FULL;
    const char* INNER;
    const char* OUTER;

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    BitmapFilterType(ClassTraits::fl_filters::BitmapFilterType& traits)
    {
        AS3_Class_ctor(this, &traits);
        vtable = DAT_142f0e850;
        FULL = "full";
        INNER = "inner";
        OUTER = "outer";
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f0c4c0 (TypeInfo "BitmapFilterType", package "flash.filters"; its factory slot is this function)
Pickable<ClassTraits::fl_filters::BitmapFilterType> ClassTraits::fl_filters::BitmapFilterType::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<BitmapFilterType> ctr(new (mh) BitmapFilterType(vm, AS3_fl_filters_BitmapFilterTypeCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_filters::BitmapFilterType> itr(static_cast<InstanceTraits::fl_filters::BitmapFilterType*>(itrMemory ? fl_Object_ctor_2(itrMemory, vm, AS3_fl_filters_BitmapFilterTypeCI) : 0));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_filters::BitmapFilterType> cl(new (mh) Classes::fl_filters::BitmapFilterType(*ctr.pV));
    return ctr;
}
}   // namespace f4m_1423d87c0

// @f4 0x1423d88c0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter,9,Scaleform::GFx::AS3::Value const ,double>::Func   as3_marshalling.h:2636
namespace f4m_1423d88d0 {
struct Object {
    char pad[0xa8];
    uint8_t disabled;
};

struct Source {
    char pad[0x10];
    int64_t base;
};

struct Request {
    Object* object;
    void* target;
    double amount;
};

double GFx_NumberUtil_NaN(void* first, Object* object, Source* source);
void AS3_Value_Convert2Number(void* context, uint32_t* count, double* amount);
extern int DAT_146592f08;
extern void (*AS3_ThunkFunc1_Method_17)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void AS3_ThunkFunc1_Func_13(void* first, Object* object, Source* source, void* target, uint32_t count, void* context)
{
    int64_t base = source->base;
    Request request;

    request.amount = GFx_NumberUtil_NaN(first, object, source);
    request.object = object;
    request.target = target;
    if (count > 0) {
        AS3_Value_Convert2Number(context, &count, &request.amount);
    }
    if (object->disabled == 0) {
        AS3_ThunkFunc1_Method_17(DAT_146592f08 + base, request.target, request.amount);
    }
}
}   // namespace f4m_1423d88d0

// @f4 0x1423d8950
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter,14,double>::Func   as3_marshalling.h:2626
namespace f4m_1423d8960 {
struct ScaleformVMState
{
    char unk00[0xa8];
    bool exceptionRaised;
};

union ScaleformValueData
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct ScaleformValue
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ScaleformValueData data;

    void SetNumber(double value)
    {
        ScaleformValueData temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

class __multiple_inheritance ScaleformNumberSetter;
typedef void (ScaleformNumberSetter::*NumberSetterMethod)(double* value);

extern NumberSetterMethod AS3_ThunkFunc0_Method_21;
double GFx_NumberUtil_NaN(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_1423d8960(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = GFx_NumberUtil_NaN(context);
    (object->*AS3_ThunkFunc0_Method_21)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423d8960

// @f4 0x1423d89c0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter,22,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter> >::Func   as3_marshalling.h:2626
namespace f4m_1423d89d0 {
struct RefObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;  // 20
};

struct Holder
{
    uint64_t unk00;
    uint64_t unk08;
    char* unk10;
};

struct Context
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    bool unkA8;
};

typedef void (*LookupFn)(char* base, RefObject** out);

extern LookupFn AS3_ThunkFunc0_Method_22;
extern int32_t DAT_146593348;

void AS3_Value_AssignUnsafe(void* target, RefObject* obj);
void AS3_RefCountBaseGC_ReleaseInternal(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        AS3_RefCountBaseGC_ReleaseInternal(obj);
    }
}

void AS3_ThunkFunc0_Func_12(void* unused, Context* ctx, Holder* holder, void* target)
{
    struct Locals
    {
        Context* ctx;
        void* target;
        RefObject* obj;
    } l;
    l.ctx = ctx;
    l.target = target;
    l.obj = nullptr;
    AS3_ThunkFunc0_Method_22(holder->unk10 + DAT_146593348, &l.obj);
    if (!l.ctx->unkA8) {
        void* t = l.target;
        RefObject* arg = l.obj;
        if (arg) {
            arg->refCount++;
            arg->refCount &= 0x8FBFFFFF;
        }
        AS3_Value_AssignUnsafe(t, arg);
        ReleaseRef(arg);
    }
    ReleaseRef(l.obj);
}
}   // namespace f4m_1423d89d0

// @f4 0x1423d8a70
// Scaleform::GFx::AS3::ClassTraits::fl_filters::ConvolutionFilter::MakeClassTraits   as3_obj_filters_convolutionfilter.cpp:95
namespace f4m_1423d8a80 {
namespace Scaleform { namespace GFx { namespace AS3 {

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void* Alloc(size_t size, const void* info);
};

struct VM
{
    char pad00[0x30];
    MemoryHeap* MHeap;
};

struct ClassInfo;

template <class T>
struct Pickable
{
    T* pV;
    explicit Pickable(T* p) : pV(p) {}
};

}}}

using namespace Scaleform::GFx::AS3;

extern "C" void fl_Object_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void fl_Object_ctor_2(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void AS3_Class_ctor(void* cls, void* classTraits);
extern const ClassInfo AS3_fl_filters_ConvolutionFilterCI;
extern const void* const DAT_142f0ec20[];
extern const void* const DAT_142f0e3b0[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_filters {
class ConvolutionFilter
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    ConvolutionFilter(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor(this, vm, ci);
        vtable = DAT_142f0ec20;
    }
    static Pickable<ConvolutionFilter> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_filters {
class ConvolutionFilter
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    ConvolutionFilter(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor_2(this, vm, ci);
        vtable = DAT_142f0e3b0;
    }
};
}}

namespace Classes { namespace fl_filters {
class ConvolutionFilter;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f0c568 (TypeInfo "ConvolutionFilter", package "flash.filters"; its factory slot is this function)
Pickable<ClassTraits::fl_filters::ConvolutionFilter> ClassTraits::fl_filters::ConvolutionFilter::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<ConvolutionFilter> ctr(new (mh) ConvolutionFilter(vm, AS3_fl_filters_ConvolutionFilterCI));
    Pickable<InstanceTraits::fl_filters::ConvolutionFilter> itr(new (mh) InstanceTraits::fl_filters::ConvolutionFilter(vm, AS3_fl_filters_ConvolutionFilterCI));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_1423d8a80

// @f4 0x1423d8b50
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter,10,unsigned long>::Func   as3_marshalling.h:2626
namespace f4m_1423d8b60 {
extern int DAT_146592f18;
extern void (*AS3_ThunkFunc0_Method_23)(long long, unsigned int*);

struct Context {
    unsigned char field_00[0xa8];
    unsigned char disabled;
};

struct Source {
    long long field_00;
    long long field_08;
    long long offset;
};

struct Value16 {
    unsigned int code;
    unsigned int field_04;
    long long field_08;
};

struct Record {
    unsigned int flags;
    unsigned int field_04;
    long long field_08;
    Value16 value;
};

struct Lookup {
    Context* context;
    Record* record;
    unsigned int code;
};

// Looks up a value through the global callback and stores it in the record unless the context is disabled.
void AS3_ThunkFunc0_Func_13(void* unused, Context* context, Source* source, Record* record)
{
    Lookup lookup;
    lookup.context = context;
    lookup.record = record;
    lookup.code = 0;
    AS3_ThunkFunc0_Method_23(static_cast<long long>(DAT_146592f18) + source->offset, &lookup.code);
    if (lookup.context->disabled == 0) {
        Record* target = lookup.record;
        unsigned int code = lookup.code;
        unsigned int flags = target->flags;
        target->flags = (flags & 0xffffffe3) | 3;
        Value16 result;
        result.code = code;
        target->value = result;
    }
}
}   // namespace f4m_1423d8b60

// @f4 0x1423d8bc0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter,15,Scaleform::GFx::AS3::Value const ,double>::Func   as3_marshalling.h:2636
namespace f4m_1423d8bd0 {
struct Object {
    char pad[0xa8];
    uint8_t disabled;
};

struct Source {
    char pad[0x10];
    int64_t base;
};

struct Request {
    Object* object;
    void* target;
    double amount;
};

double GFx_NumberUtil_NaN(void* first, Object* object, Source* source);
void AS3_Value_Convert2Number(void* context, uint32_t* count, double* amount);
extern int DAT_146593448;
extern void (*AS3_ThunkFunc1_Method_18)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void AS3_ThunkFunc1_Func_14(void* first, Object* object, Source* source, void* target, uint32_t count, void* context)
{
    int64_t base = source->base;
    Request request;

    request.amount = GFx_NumberUtil_NaN(first, object, source);
    request.object = object;
    request.target = target;
    if (count > 0) {
        AS3_Value_Convert2Number(context, &count, &request.amount);
    }
    if (object->disabled == 0) {
        AS3_ThunkFunc1_Method_18(DAT_146593448 + base, request.target, request.amount);
    }
}
}   // namespace f4m_1423d8bd0

// @f4 0x1423d8c50
// Scaleform::GFx::AS3::ClassTraits::fl_filters::DisplacementMapFilter::MakeClassTraits   as3_obj_filters_displacementmapfilter.cpp:438
namespace f4m_1423d8c60 {
namespace Scaleform { namespace GFx { namespace AS3 {

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void* Alloc(size_t size, const void* info);
};

struct VM
{
    char pad00[0x30];
    MemoryHeap* MHeap;
};

struct ClassInfo;

template <class T>
struct Pickable
{
    T* pV;
    explicit Pickable(T* p) : pV(p) {}
};

}}}

using namespace Scaleform::GFx::AS3;

extern "C" void fl_Object_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void fl_Object_ctor_2(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void AS3_Class_ctor(void* cls, void* classTraits);
extern const ClassInfo AS3_fl_filters_DisplacementMapFilterCI;
extern const void* const DAT_142f0eda0[];
extern const void* const DAT_142f0ed20[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_filters {
class DisplacementMapFilter
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    DisplacementMapFilter(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor(this, vm, ci);
        vtable = DAT_142f0eda0;
    }
    static Pickable<DisplacementMapFilter> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_filters {
class DisplacementMapFilter
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    DisplacementMapFilter(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor_2(this, vm, ci);
        vtable = DAT_142f0ed20;
    }
};
}}

namespace Classes { namespace fl_filters {
class DisplacementMapFilter;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f0bb70 (TypeInfo "DisplacementMapFilter", package "flash.filters"; its factory slot is this function)
Pickable<ClassTraits::fl_filters::DisplacementMapFilter> ClassTraits::fl_filters::DisplacementMapFilter::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<DisplacementMapFilter> ctr(new (mh) DisplacementMapFilter(vm, AS3_fl_filters_DisplacementMapFilterCI));
    Pickable<InstanceTraits::fl_filters::DisplacementMapFilter> itr(new (mh) InstanceTraits::fl_filters::DisplacementMapFilter(vm, AS3_fl_filters_DisplacementMapFilterCI));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_1423d8c60

// @f4 0x1423d8d30
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter,11,Scaleform::GFx::AS3::Value const ,unsigned long>::Func   as3_marshalling.h:2636
namespace f4m_1423d8d40 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// The result of a value conversion.  src: modding community (Buffout 4 PDB)
class CheckResult {
public:
    CheckResult(bool ok) : result(ok) {}  // src: reasoned (returned through a hidden pointer, so it has a constructor)

    bool result;
};

// An ActionScript 3 value.  src: modding community (Buffout 4 PDB)
class Value {
public:
    // Scaleform::GFx::AS3::Value::Convert2UInt32  // src: modding community (Buffout 4 PDB)
    CheckResult AS3_Value_Convert2UInt32(unsigned long& result) const;

    void* GetObject() const { return object; }

    uint32_t flags;    // src: reasoned (the object pointer is at +0x10)
    void* bonus;
    void* object;
};

// The ActionScript 3 virtual machine.  src: RTTI
class VM {
public:
    bool IsException() const { return exceptionPending; }

    uint8_t pad000[0xA8];
    bool exceptionPending;  // src: reasoned (tested before the call)
};

// src: modding community (Buffout 4 PDB)
class ThunkInfo;

namespace Instances {
namespace fl_filters {
// class key unknown (no RTTI)
class __multiple_inheritance BevelFilter;
}
}

// The arguments of a one-argument method, read from the script values.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 {
    UnboxArgV1(VM& vm, R& result, uint32_t argc, Value* argv) : vm(vm), result(result), a0(0)
    {
        if (argc > 0) {
            argv[0].AS3_Value_Convert2UInt32(a0);
        }
    }

    VM& vm;
    R& result;
    A0 a0;
};

// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Instances::fl_filters::BevelFilter::*AS3_ThunkFunc1_Method_19)(Value& result, unsigned long a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_filters::BevelFilter, 11, Value, unsigned long>::Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_filters::BevelFilter* object = static_cast<Instances::fl_filters::BevelFilter*>(thisValue.GetObject());
    UnboxArgV1<Value, unsigned long> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*AS3_ThunkFunc1_Method_19)(args.result, args.a0);
    }
}

}
}
}
}   // namespace f4m_1423d8d40

// @f4 0x1423d8da0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter,16,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter> >::Func   as3_marshalling.h:2626
namespace f4m_1423d8db0 {
struct RefObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;  // 20
};

struct Holder
{
    uint64_t unk00;
    uint64_t unk08;
    char* unk10;
};

struct Context
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    bool unkA8;
};

typedef void (*LookupFn)(char* base, RefObject** out);

extern LookupFn AS3_ThunkFunc0_Method_24;
extern int32_t DAT_146593458;

void AS3_Value_AssignUnsafe(void* target, RefObject* obj);
void AS3_RefCountBaseGC_ReleaseInternal(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        AS3_RefCountBaseGC_ReleaseInternal(obj);
    }
}

void AS3_ThunkFunc0_Func_14(void* unused, Context* ctx, Holder* holder, void* target)
{
    struct Locals
    {
        Context* ctx;
        void* target;
        RefObject* obj;
    } l;
    l.ctx = ctx;
    l.target = target;
    l.obj = nullptr;
    AS3_ThunkFunc0_Method_24(holder->unk10 + DAT_146593458, &l.obj);
    if (!l.ctx->unkA8) {
        void* t = l.target;
        RefObject* arg = l.obj;
        if (arg) {
            arg->refCount++;
            arg->refCount &= 0x8FBFFFFF;
        }
        AS3_Value_AssignUnsafe(t, arg);
        ReleaseRef(arg);
    }
    ReleaseRef(l.obj);
}
}   // namespace f4m_1423d8db0

// @f4 0x1423d8e50
// Scaleform::GFx::AS3::ClassTraits::fl_filters::DisplacementMapFilterMode::MakeClassTraits   as3_obj_filters_displacementmapfiltermode.cpp:68
namespace f4m_1423d8e60 {
namespace Scaleform { namespace GFx { namespace AS3 {

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void* Alloc(size_t size, const void* info);
};

struct VM
{
    char pad00[0x30];
    MemoryHeap* MHeap;
};

struct ClassInfo;

template <class T>
struct Pickable
{
    T* pV;
    explicit Pickable(T* p) : pV(p) {}
};

}}}

using namespace Scaleform::GFx::AS3;

extern "C" void fl_Object_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void* fl_Object_ctor_2(void* traits, VM& vm, const ClassInfo& ci);
extern "C" void ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void AS3_Class_ctor(void* cls, void* classTraits) throw();
extern const ClassInfo AS3_fl_filters_DisplacementMapFilterModeCI;
extern const void* const DAT_142f0ee00[];
extern const void* const DAT_142f0ee60[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_filters {
class DisplacementMapFilterMode
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    DisplacementMapFilterMode(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor(this, vm, ci);
        vtable = DAT_142f0ee00;
    }
    static Pickable<DisplacementMapFilterMode> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_filters {
class DisplacementMapFilterMode;
}}

namespace Classes { namespace fl_filters {
class DisplacementMapFilterMode
{
public:
    const void* const* vtable;
    char pad08[0x48];
    const char* CLAMP;
    const char* COLOR;
    const char* IGNORE;
    const char* WRAP;

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    DisplacementMapFilterMode(ClassTraits::fl_filters::DisplacementMapFilterMode& traits)
    {
        AS3_Class_ctor(this, &traits);
        vtable = DAT_142f0ee60;
        CLAMP = "clamp";
        COLOR = "color";
        IGNORE = "ignore";
        WRAP = "wrap";
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f0c9c0 (TypeInfo "DisplacementMapFilterMode", package "flash.filters"; its factory slot is this function)
Pickable<ClassTraits::fl_filters::DisplacementMapFilterMode> ClassTraits::fl_filters::DisplacementMapFilterMode::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<DisplacementMapFilterMode> ctr(new (mh) DisplacementMapFilterMode(vm, AS3_fl_filters_DisplacementMapFilterModeCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_filters::DisplacementMapFilterMode> itr(static_cast<InstanceTraits::fl_filters::DisplacementMapFilterMode*>(itrMemory ? fl_Object_ctor_2(itrMemory, vm, AS3_fl_filters_DisplacementMapFilterModeCI) : 0));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_filters::DisplacementMapFilterMode> cl(new (mh) Classes::fl_filters::DisplacementMapFilterMode(*ctr.pV));
    return ctr;
}
}   // namespace f4m_1423d8e60

// @f4 0x1423d8f60
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter,12,bool>::Func   as3_marshalling.h:2626
namespace f4m_1423d8f70 {
// Bound native method: the target object derives from two bases, so the stored member pointer carries a this adjustment.
struct NativeBaseA_1423d8f70
{
    virtual ~NativeBaseA_1423d8f70();
};

struct NativeBaseB_1423d8f70
{
    virtual ~NativeBaseB_1423d8f70();
};

struct NativeTarget_1423d8f70 : NativeBaseA_1423d8f70, NativeBaseB_1423d8f70
{
};

extern void (NativeTarget_1423d8f70::*AS3_ThunkFunc0_Method_25)(bool& result);

struct CallState_1423d8f70
{
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    uint64_t unknown48;
    uint64_t unknown50;
    uint64_t unknown58;
    uint64_t unknown60;
    uint64_t unknown68;
    uint64_t unknown70;
    uint64_t unknown78;
    uint64_t unknown80;
    uint64_t unknown88;
    uint64_t unknown90;
    uint64_t unknown98;
    uint64_t unknownA0;
    bool failed;  // 0xA8
};

struct CallArgs_1423d8f70
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget_1423d8f70* target;  // 0x10
};

struct ResultValue_1423d8f70
{
    bool flag;
    uint64_t extra;

    explicit ResultValue_1423d8f70(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot_1423d8f70
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue_1423d8f70 value;  // 0x10
};

// The call keeps its inputs and the returned flag together; the method writes the flag through a reference.
struct CallContext
{
    CallState_1423d8f70* state;
    ResultSlot_1423d8f70* out;
    bool result;
};

void AS3_ThunkFunc0_Func_15(void* self, CallState_1423d8f70* state, CallArgs_1423d8f70* args, ResultSlot_1423d8f70* out)
{
    CallContext context = { state, out, false };
    (args->target->*AS3_ThunkFunc0_Method_25)(context.result);
    if (!context.state->failed)
    {
        ResultSlot_1423d8f70* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue_1423d8f70(flag);
    }
}
}   // namespace f4m_1423d8f70

// @f4 0x1423d8fd0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter,13,Scaleform::GFx::AS3::Value const ,bool>::Func   as3_marshalling.h:2636
namespace f4m_1423d8fe0 {
struct Entry {
    char pad[0x10];
    char* data;
};

struct Source {
    char pad[0xa8];
    bool locked;
};

struct Unknown;

bool AS3_Value_Convert2Boolean(Unknown* arg);
extern int DAT_146592f48;
extern void (*AS3_ThunkFunc1_Method_20)(char* destination, char* text, bool flag);

void AS3_ThunkFunc1_Func_15(void* unused, Source* source, Entry* entry, char* text, unsigned int count, Unknown* arg) {
    char* data = entry->data;
    bool flag = false;
    if (count > 0)
        flag = AS3_Value_Convert2Boolean(arg);
    if (!source->locked)
        AS3_ThunkFunc1_Method_20(data + DAT_146592f48, text, flag);
}
}   // namespace f4m_1423d8fe0

// @f4 0x1423d9030
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter,14,long>::Func   as3_marshalling.h:2626
namespace f4m_1423d9040 {
extern int DAT_146592f58;
extern void (*AS3_ThunkFunc0_Method_26)(long long, unsigned int*);

struct Context {
    unsigned char field_00[0xa8];
    unsigned char disabled;
};

struct Source {
    long long field_00;
    long long field_08;
    long long offset;
};

struct Value16 {
    unsigned int code;
    unsigned int field_04;
    long long field_08;
};

struct Record {
    unsigned int flags;
    unsigned int field_04;
    long long field_08;
    Value16 value;
};

struct Lookup {
    Context* context;
    Record* record;
    unsigned int code;
};

// Looks up a value through the global callback and stores it in the record unless the context is disabled.
void AS3_ThunkFunc0_Func_16(void* unused, Context* context, Source* source, Record* record)
{
    Lookup lookup;
    lookup.context = context;
    lookup.record = record;
    lookup.code = 0;
    AS3_ThunkFunc0_Method_26(static_cast<long long>(DAT_146592f58) + source->offset, &lookup.code);
    if (lookup.context->disabled == 0) {
        Record* target = lookup.record;
        unsigned int code = lookup.code;
        unsigned int flags = target->flags;
        target->flags = (flags & 0xffffffe2) | 2;
        Value16 result;
        result.code = code;
        target->value = result;
    }
}
}   // namespace f4m_1423d9040

// @f4 0x1423d90a0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter,15,Scaleform::GFx::AS3::Value const ,long>::Func   as3_marshalling.h:2636
namespace f4m_1423d90b0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// The result of a value conversion.  src: modding community (Buffout 4 PDB)
class CheckResult {
public:
    CheckResult(bool ok) : result(ok) {}  // src: reasoned (returned through a hidden pointer, so it has a constructor)

    bool result;
};

// An ActionScript 3 value.  src: modding community (Buffout 4 PDB)
class Value {
public:
    // Scaleform::GFx::AS3::Value::Convert2Int32  // src: modding community (Buffout 4 PDB)
    CheckResult AS3_Value_Convert2Int32(long& result) const;

    void* GetObject() const { return object; }

    uint32_t flags;    // src: reasoned (the object pointer is at +0x10)
    void* bonus;
    void* object;
};

// The ActionScript 3 virtual machine.  src: RTTI
class VM {
public:
    bool IsException() const { return exceptionPending; }

    uint8_t pad000[0xA8];
    bool exceptionPending;  // src: reasoned (tested before the call)
};

// src: modding community (Buffout 4 PDB)
class ThunkInfo;

namespace Instances {
namespace fl_filters {
// class key unknown (no RTTI)
class __multiple_inheritance BevelFilter;
}
}

// The arguments of a one-argument method, read from the script values.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 {
    UnboxArgV1(VM& vm, R& result, uint32_t argc, Value* argv) : vm(vm), result(result), a0(0)
    {
        if (argc > 0) {
            argv[0].AS3_Value_Convert2Int32(a0);
        }
    }

    VM& vm;
    R& result;
    A0 a0;
};

// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Instances::fl_filters::BevelFilter::*AS3_ThunkFunc1_Method_21)(Value& result, long a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_filters::BevelFilter, 15, Value, long>::Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_filters::BevelFilter* object = static_cast<Instances::fl_filters::BevelFilter*>(thisValue.GetObject());
    UnboxArgV1<Value, long> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*AS3_ThunkFunc1_Method_21)(args.result, args.a0);
    }
}

}
}
}
}   // namespace f4m_1423d90b0

// @f4 0x1423d9110
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter,16,double>::Func   as3_marshalling.h:2626
namespace f4m_1423d9120 {
struct ScaleformVMState
{
    char unk00[0xa8];
    bool exceptionRaised;
};

union ScaleformValueData
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct ScaleformValue
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ScaleformValueData data;

    void SetNumber(double value)
    {
        ScaleformValueData temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

class __multiple_inheritance ScaleformNumberSetter;
typedef void (ScaleformNumberSetter::*NumberSetterMethod)(double* value);

extern NumberSetterMethod AS3_ThunkFunc0_Method_27;
double GFx_NumberUtil_NaN(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_1423d9120(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = GFx_NumberUtil_NaN(context);
    (object->*AS3_ThunkFunc0_Method_27)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423d9120

// @f4 0x1423d9180
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter,17,Scaleform::GFx::AS3::Value const ,double>::Func   as3_marshalling.h:2636
namespace f4m_1423d9190 {
struct Object {
    char pad[0xa8];
    uint8_t disabled;
};

struct Source {
    char pad[0x10];
    int64_t base;
};

struct Request {
    Object* object;
    void* target;
    double amount;
};

double GFx_NumberUtil_NaN(void* first, Object* object, Source* source);
void AS3_Value_Convert2Number(void* context, uint32_t* count, double* amount);
extern int DAT_146592f88;
extern void (*AS3_ThunkFunc1_Method_22)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void AS3_ThunkFunc1_Func_16(void* first, Object* object, Source* source, void* target, uint32_t count, void* context)
{
    int64_t base = source->base;
    Request request;

    request.amount = GFx_NumberUtil_NaN(first, object, source);
    request.object = object;
    request.target = target;
    if (count > 0) {
        AS3_Value_Convert2Number(context, &count, &request.amount);
    }
    if (object->disabled == 0) {
        AS3_ThunkFunc1_Method_22(DAT_146592f88 + base, request.target, request.amount);
    }
}
}   // namespace f4m_1423d9190

// @f4 0x1423d9210
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter,0,double>::Func   as3_marshalling.h:2626
namespace f4m_1423d9220 {
struct ScaleformVMState
{
    char unk00[0xa8];
    bool exceptionRaised;
};

union ScaleformValueData
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct ScaleformValue
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ScaleformValueData data;

    void SetNumber(double value)
    {
        ScaleformValueData temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

class __multiple_inheritance ScaleformNumberSetter;
typedef void (ScaleformNumberSetter::*NumberSetterMethod)(double* value);

extern NumberSetterMethod AS3_ThunkFunc0_Method_28;
double GFx_NumberUtil_NaN(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_1423d9220(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = GFx_NumberUtil_NaN(context);
    (object->*AS3_ThunkFunc0_Method_28)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423d9220

// @f4 0x1423d9280
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter,18,unsigned long>::Func   as3_marshalling.h:2626
namespace f4m_1423d9290 {
extern int DAT_146592f98;
extern void (*AS3_ThunkFunc0_Method_29)(long long, unsigned int*);

struct Context {
    unsigned char field_00[0xa8];
    unsigned char disabled;
};

struct Source {
    long long field_00;
    long long field_08;
    long long offset;
};

struct Value16 {
    unsigned int code;
    unsigned int field_04;
    long long field_08;
};

struct Record {
    unsigned int flags;
    unsigned int field_04;
    long long field_08;
    Value16 value;
};

struct Lookup {
    Context* context;
    Record* record;
    unsigned int code;
};

// Looks up a value through the global callback and stores it in the record unless the context is disabled.
void AS3_ThunkFunc0_Func_17(void* unused, Context* context, Source* source, Record* record)
{
    Lookup lookup;
    lookup.context = context;
    lookup.record = record;
    lookup.code = 0;
    AS3_ThunkFunc0_Method_29(static_cast<long long>(DAT_146592f98) + source->offset, &lookup.code);
    if (lookup.context->disabled == 0) {
        Record* target = lookup.record;
        unsigned int code = lookup.code;
        unsigned int flags = target->flags;
        target->flags = (flags & 0xffffffe3) | 3;
        Value16 result;
        result.code = code;
        target->value = result;
    }
}
}   // namespace f4m_1423d9290

// @f4 0x1423d92f0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter,1,Scaleform::GFx::AS3::Value const ,double>::Func   as3_marshalling.h:2636
namespace f4m_1423d9300 {
struct Object {
    char pad[0xa8];
    uint8_t disabled;
};

struct Source {
    char pad[0x10];
    int64_t base;
};

struct Request {
    Object* object;
    void* target;
    double amount;
};

double GFx_NumberUtil_NaN(void* first, Object* object, Source* source);
void AS3_Value_Convert2Number(void* context, uint32_t* count, double* amount);
extern int DAT_1465930c8;
extern void (*AS3_ThunkFunc1_Method_23)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void AS3_ThunkFunc1_Func_17(void* first, Object* object, Source* source, void* target, uint32_t count, void* context)
{
    int64_t base = source->base;
    Request request;

    request.amount = GFx_NumberUtil_NaN(first, object, source);
    request.object = object;
    request.target = target;
    if (count > 0) {
        AS3_Value_Convert2Number(context, &count, &request.amount);
    }
    if (object->disabled == 0) {
        AS3_ThunkFunc1_Method_23(DAT_1465930c8 + base, request.target, request.amount);
    }
}
}   // namespace f4m_1423d9300

// @f4 0x1423d9380
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter,19,Scaleform::GFx::AS3::Value const ,unsigned long>::Func   as3_marshalling.h:2636
namespace f4m_1423d9390 {
// The outcome of a conversion.
struct CheckResult {
    CheckResult(bool ok) : result(ok) {}

    bool result;
};

class ScriptObject;

// A script value.
struct Value {
    CheckResult AS3_Value_Convert2UInt32(uint32_t& number) const;

    uint64_t unk00;
    uint64_t unk08;
    ScriptObject* object;
    uint64_t unk18;
};

// The script machine; only its error flag is used here.
struct VM {
    bool IsException() const { return exception; }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    bool exception;
};

struct ThunkInfo;

// The two bases of the script class.  Its member function pointers carry an adjustment of `this`, so the class has
// more than one base; what they are is not known.
struct ScriptObjectBase {
    uint64_t unk00;
};
struct ScriptObjectSecondBase {
    uint64_t unk00;
};
class ScriptObject : public ScriptObjectBase, public ScriptObjectSecondBase {};

// The member function this thunk calls.
extern void (ScriptObject::*AS3_ThunkFunc1_Method_24)(Value& result, uint32_t number);

// The arguments of a one-number call, converted from script values.
struct NumberArgument {
    NumberArgument(VM& machine, Value& callResult, uint32_t argc, const Value* argv)
        : vm(machine), result(callResult), number(0)
    {
        if (argc > 0) {
            argv[0].AS3_Value_Convert2UInt32(number);
        }
    }

    VM& vm;
    Value& result;
    uint32_t number;
};

// Script thunk: converts the first argument to a number and calls the member function on the object behind `self`,
// unless the conversion raised an error.
void AS3_ThunkFunc1_Func_18(const ThunkInfo& info, VM& vm, const Value& self, Value& result, uint32_t argc, const Value* argv)
{
    ScriptObject* object = self.object;
    NumberArgument arguments(vm, result, argc, argv);
    if (vm.IsException()) {
        return;
    }
    (object->*AS3_ThunkFunc1_Method_24)(arguments.result, arguments.number);
}
}   // namespace f4m_1423d9390

// @f4 0x1423d93f0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter,2,unsigned long>::Func   as3_marshalling.h:2626
namespace f4m_1423d9400 {
extern int DAT_1465930d8;
extern void (*AS3_ThunkFunc0_Method_30)(long long, unsigned int*);

struct Context {
    unsigned char field_00[0xa8];
    unsigned char disabled;
};

struct Source {
    long long field_00;
    long long field_08;
    long long offset;
};

struct Value16 {
    unsigned int code;
    unsigned int field_04;
    long long field_08;
};

struct Record {
    unsigned int flags;
    unsigned int field_04;
    long long field_08;
    Value16 value;
};

struct Lookup {
    Context* context;
    Record* record;
    unsigned int code;
};

// Looks up a value through the global callback and stores it in the record unless the context is disabled.
void AS3_ThunkFunc0_Func_18(void* unused, Context* context, Source* source, Record* record)
{
    Lookup lookup;
    lookup.context = context;
    lookup.record = record;
    lookup.code = 0;
    AS3_ThunkFunc0_Method_30(static_cast<long long>(DAT_1465930d8) + source->offset, &lookup.code);
    if (lookup.context->disabled == 0) {
        Record* target = lookup.record;
        unsigned int code = lookup.code;
        unsigned int flags = target->flags;
        target->flags = (flags & 0xffffffe3) | 3;
        Value16 result;
        result.code = code;
        target->value = result;
    }
}
}   // namespace f4m_1423d9400

// @f4 0x1423d9460
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter,20,double>::Func   as3_marshalling.h:2626
namespace f4m_1423d9470 {
struct ScaleformVMState
{
    char unk00[0xa8];
    bool exceptionRaised;
};

union ScaleformValueData
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct ScaleformValue
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ScaleformValueData data;

    void SetNumber(double value)
    {
        ScaleformValueData temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

class __multiple_inheritance ScaleformNumberSetter;
typedef void (ScaleformNumberSetter::*NumberSetterMethod)(double* value);

extern NumberSetterMethod AS3_ThunkFunc0_Method_31;
double GFx_NumberUtil_NaN(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_1423d9470(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = GFx_NumberUtil_NaN(context);
    (object->*AS3_ThunkFunc0_Method_31)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423d9470

// @f4 0x1423d94d0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter,3,Scaleform::GFx::AS3::Value const ,unsigned long>::Func   as3_marshalling.h:2636
namespace f4m_1423d94e0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// The result of a value conversion.  src: modding community (Buffout 4 PDB)
class CheckResult {
public:
    CheckResult(bool ok) : result(ok) {}  // src: reasoned (returned through a hidden pointer, so it has a constructor)

    bool result;
};

// An ActionScript 3 value.  src: modding community (Buffout 4 PDB)
class Value {
public:
    // Scaleform::GFx::AS3::Value::Convert2UInt32  // src: modding community (Buffout 4 PDB)
    CheckResult AS3_Value_Convert2UInt32(unsigned long& result) const;

    void* GetObject() const { return object; }

    uint32_t flags;    // src: reasoned (the object pointer is at +0x10)
    void* bonus;
    void* object;
};

// The ActionScript 3 virtual machine.  src: RTTI
class VM {
public:
    bool IsException() const { return exceptionPending; }

    uint8_t pad000[0xA8];
    bool exceptionPending;  // src: reasoned (tested before the call)
};

// src: modding community (Buffout 4 PDB)
class ThunkInfo;

namespace Instances {
namespace fl_filters {
// class key unknown (no RTTI)
class __multiple_inheritance DisplacementMapFilter;
}
}

// The arguments of a one-argument method, read from the script values.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 {
    UnboxArgV1(VM& vm, R& result, uint32_t argc, Value* argv) : vm(vm), result(result), a0(0)
    {
        if (argc > 0) {
            argv[0].AS3_Value_Convert2UInt32(a0);
        }
    }

    VM& vm;
    R& result;
    A0 a0;
};

// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Instances::fl_filters::DisplacementMapFilter::*AS3_ThunkFunc1_Method_25)(Value& result, unsigned long a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_filters::DisplacementMapFilter, 3, Value, unsigned long>::Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_filters::DisplacementMapFilter* object = static_cast<Instances::fl_filters::DisplacementMapFilter*>(thisValue.GetObject());
    UnboxArgV1<Value, unsigned long> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*AS3_ThunkFunc1_Method_25)(args.result, args.a0);
    }
}

}
}
}
}   // namespace f4m_1423d94e0

// @f4 0x1423d9540
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter,21,Scaleform::GFx::AS3::Value const ,double>::Func   as3_marshalling.h:2636
namespace f4m_1423d9550 {
class __multiple_inheritance Listener;
struct Movie;
struct Event;
struct MovieContext
{
    std::aligned_storage<0xa8, 8>::type movieState;
    bool blockCallbacks;
};

struct CallbackTarget
{
    void* handler;
    Movie* movie;
    Listener* listener;
};

class ConversionResult
{
    bool succeeded;

public:
    ConversionResult(bool success) : succeeded(success) {}
};

struct ActionValue
{
    ConversionResult AS3_Value_Convert2Number(double* number) const;
};

struct CallbackArguments
{
    MovieContext* context;
    Event* event;
    double number;
};

double GFx_NumberUtil_NaN();
extern void (Listener::*AS3_ThunkFunc1_Method_26)(Event*, double);

void AS3_ThunkFunc1_Func_19(void* handler, MovieContext* context, const CallbackTarget* target,
    Event* event, uint32_t argumentCount, const ActionValue* arguments)
{
    Listener* listener = target->listener;
    const double number = GFx_NumberUtil_NaN();
    CallbackArguments callback = { context, event, number };
    if (argumentCount > 0)
        arguments[0].AS3_Value_Convert2Number(&callback.number);

    if (!context->blockCallbacks)
        (listener->*AS3_ThunkFunc1_Method_26)(callback.event, callback.number);
}
}   // namespace f4m_1423d9550

// @f4 0x1423d95d0
// Scaleform::GFx::AS3::ClassTraits::fl_filters::BlurFilter::MakeClassTraits   as3_obj_filters_blurfilter.cpp:196
namespace f4m_1423d95e0 {
namespace Scaleform { namespace GFx { namespace AS3 {

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void* Alloc(size_t size, const void* info);
};

struct VM
{
    char pad00[0x30];
    MemoryHeap* MHeap;
};

struct ClassInfo;

template <class T>
struct Pickable
{
    T* pV;
    explicit Pickable(T* p) : pV(p) {}
};

}}}

using namespace Scaleform::GFx::AS3;

extern "C" void fl_Object_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void fl_Object_ctor_2(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void AS3_Class_ctor(void* cls, void* classTraits);
extern const ClassInfo AS3_fl_filters_BlurFilterCI;
extern const void* const DAT_142f0ea40[];
extern const void* const DAT_142f0e9c0[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_filters {
class BlurFilter
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    BlurFilter(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor(this, vm, ci);
        vtable = DAT_142f0ea40;
    }
    static Pickable<BlurFilter> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_filters {
class BlurFilter
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    BlurFilter(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor_2(this, vm, ci);
        vtable = DAT_142f0e9c0;
    }
};
}}

namespace Classes { namespace fl_filters {
class BlurFilter;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f0ca80 (TypeInfo "BlurFilter", package "flash.filters"; its factory slot is this function)
Pickable<ClassTraits::fl_filters::BlurFilter> ClassTraits::fl_filters::BlurFilter::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<BlurFilter> ctr(new (mh) BlurFilter(vm, AS3_fl_filters_BlurFilterCI));
    Pickable<InstanceTraits::fl_filters::BlurFilter> itr(new (mh) InstanceTraits::fl_filters::BlurFilter(vm, AS3_fl_filters_BlurFilterCI));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_1423d95e0

// @f4 0x1423d96b0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter,4,unsigned long>::Func   as3_marshalling.h:2626
namespace f4m_1423d96c0 {
extern int DAT_1465930f8;
extern void (*AS3_ThunkFunc0_Method_32)(long long, unsigned int*);

struct Context {
    unsigned char field_00[0xa8];
    unsigned char disabled;
};

struct Source {
    long long field_00;
    long long field_08;
    long long offset;
};

struct Value16 {
    unsigned int code;
    unsigned int field_04;
    long long field_08;
};

struct Record {
    unsigned int flags;
    unsigned int field_04;
    long long field_08;
    Value16 value;
};

struct Lookup {
    Context* context;
    Record* record;
    unsigned int code;
};

// Looks up a value through the global callback and stores it in the record unless the context is disabled.
void AS3_ThunkFunc0_Func_19(void* unused, Context* context, Source* source, Record* record)
{
    Lookup lookup;
    lookup.context = context;
    lookup.record = record;
    lookup.code = 0;
    AS3_ThunkFunc0_Method_32(static_cast<long long>(DAT_1465930f8) + source->offset, &lookup.code);
    if (lookup.context->disabled == 0) {
        Record* target = lookup.record;
        unsigned int code = lookup.code;
        unsigned int flags = target->flags;
        target->flags = (flags & 0xffffffe3) | 3;
        Value16 result;
        result.code = code;
        target->value = result;
    }
}
}   // namespace f4m_1423d96c0

// @f4 0x1423d9720
// Scaleform::GFx::AS3::ClassTraits::fl_filters::GradientBevelFilter::MakeClassTraits   as3_obj_filters_gradientbevelfilter.cpp:103
namespace f4m_1423d9730 {
namespace Scaleform { namespace GFx { namespace AS3 {

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void* Alloc(size_t size, const void* info);
};

struct VM
{
    char pad00[0x30];
    MemoryHeap* MHeap;
};

struct ClassInfo;

template <class T>
struct Pickable
{
    T* pV;
    explicit Pickable(T* p) : pV(p) {}
};

}}}

using namespace Scaleform::GFx::AS3;

extern "C" void fl_Object_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void fl_Object_ctor_2(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void AS3_Class_ctor(void* cls, void* classTraits);
extern const ClassInfo AS3_fl_filters_GradientBevelFilterCI;
extern const void* const DAT_142f0f230[];
extern const void* const DAT_142f0e3b0[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_filters {
class GradientBevelFilter
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    GradientBevelFilter(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor(this, vm, ci);
        vtable = DAT_142f0f230;
    }
    static Pickable<GradientBevelFilter> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_filters {
class GradientBevelFilter
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    GradientBevelFilter(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor_2(this, vm, ci);
        vtable = DAT_142f0e3b0;
    }
};
}}

namespace Classes { namespace fl_filters {
class GradientBevelFilter;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f0d140 (TypeInfo "GradientBevelFilter", package "flash.filters"; its factory slot is this function)
Pickable<ClassTraits::fl_filters::GradientBevelFilter> ClassTraits::fl_filters::GradientBevelFilter::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<GradientBevelFilter> ctr(new (mh) GradientBevelFilter(vm, AS3_fl_filters_GradientBevelFilterCI));
    Pickable<InstanceTraits::fl_filters::GradientBevelFilter> itr(new (mh) InstanceTraits::fl_filters::GradientBevelFilter(vm, AS3_fl_filters_GradientBevelFilterCI));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_1423d9730

// @f4 0x1423d9800
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter,22,Scaleform::GFx::ASString>::Func   as3_marshalling.h:2626
namespace f4m_1423d9810 {
extern void (*AS3_ThunkFunc0_Method_33)(void* target, void* slot);
extern int32_t DAT_146592fd8;

void AS3_Value_AssignUnsafe_2(void* target, void* slot);
void GFx_ASStringNode_ReleaseNode(void* object);

struct RefObject {
    uint8_t pad0[0x18];
    int32_t refCount;

    void Release() {
        if (--refCount == 0)
            GFx_ASStringNode_ReleaseNode(this);
    }
};

struct Attachment {
    uint8_t pad0[0x40];
    RefObject object;
};

struct Node {
    uint8_t pad0[0x208];
    Attachment* attachment;
};

struct SceneObject {
    uint8_t pad0[0x10];
    Node* node;
    uint8_t pad1[0x90];
    bool visible;
};

struct AnimationContext {
    uint8_t pad0[0x10];
    char* anchor;
};

struct Frame {
    SceneObject* object;
    void* target;
    RefObject* ref;
};

void AS3_ThunkFunc0_Func_20(void* owner, SceneObject* object, AnimationContext* context, void* target) {
    char* anchor = context->anchor;
    Frame frame;
    frame.object = object;
    frame.target = target;
    frame.ref = &frame.object->node->attachment->object;
    ++frame.ref->refCount;
    AS3_ThunkFunc0_Method_33(anchor + DAT_146592fd8, &frame.ref);
    if (!frame.object->visible)
        AS3_Value_AssignUnsafe_2(frame.target, &frame.ref);
    frame.ref->Release();
}
}   // namespace f4m_1423d9810

// @f4 0x1423d9870
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter,5,Scaleform::GFx::AS3::Value const ,unsigned long>::Func   as3_marshalling.h:2636
namespace f4m_1423d9880 {

struct ConvertResult_1423d9880
{
    bool ok;
    ConvertResult_1423d9880() {}
};

struct GFxValue
{
    ConvertResult_1423d9880 AS3_Value_Convert2UInt32(uint32_t* out) const;
};

struct HandlerBaseA_1423d9880
{
    virtual ~HandlerBaseA_1423d9880();
};

struct HandlerBaseB_1423d9880
{
    virtual ~HandlerBaseB_1423d9880();
};

struct Handler : public HandlerBaseA_1423d9880, public HandlerBaseB_1423d9880
{
};

typedef void (Handler::*HandlerMethod)(void* data, uint32_t value);

extern HandlerMethod AS3_ThunkFunc1_Method_27;

struct Owner
{
    uint64_t unk00;
    uint64_t unk08;
    Handler* handler;
};

struct Caller
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    bool disabled;
};

struct CallArgs_1423d9880
{
    Caller* caller;
    void* data;
    uint32_t value;
};

void AS3_ThunkFunc1_Func_20(void* self, Caller* caller, Owner* owner, void* data, uint32_t argCount, const GFxValue* args)
{
    Handler* handler = owner->handler;
    CallArgs_1423d9880 call = { caller, data, 0 };
    if (argCount > 0)
    {
        args->AS3_Value_Convert2UInt32(&call.value);
    }
    if (!caller->disabled)
    {
        (handler->*AS3_ThunkFunc1_Method_27)(call.data, call.value);
    }
}
}   // namespace f4m_1423d9880

// @f4 0x1423d99e0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter,6,unsigned long>::Func   as3_marshalling.h:2626
namespace f4m_1423d99f0 {
extern int DAT_146593118;
extern void (*AS3_ThunkFunc0_Method_34)(long long, unsigned int*);

struct Context {
    unsigned char field_00[0xa8];
    unsigned char disabled;
};

struct Source {
    long long field_00;
    long long field_08;
    long long offset;
};

struct Value16 {
    unsigned int code;
    unsigned int field_04;
    long long field_08;
};

struct Record {
    unsigned int flags;
    unsigned int field_04;
    long long field_08;
    Value16 value;
};

struct Lookup {
    Context* context;
    Record* record;
    unsigned int code;
};

// Looks up a value through the global callback and stores it in the record unless the context is disabled.
void AS3_ThunkFunc0_Func_21(void* unused, Context* context, Source* source, Record* record)
{
    Lookup lookup;
    lookup.context = context;
    lookup.record = record;
    lookup.code = 0;
    AS3_ThunkFunc0_Method_34(static_cast<long long>(DAT_146593118) + source->offset, &lookup.code);
    if (lookup.context->disabled == 0) {
        Record* target = lookup.record;
        unsigned int code = lookup.code;
        unsigned int flags = target->flags;
        target->flags = (flags & 0xffffffe3) | 3;
        Value16 result;
        result.code = code;
        target->value = result;
    }
}
}   // namespace f4m_1423d99f0

// @f4 0x1423d9a50
// Scaleform::GFx::AS3::ClassTraits::fl_filters::DropShadowFilter::MakeClassTraits   as3_obj_filters_dropshadowfilter.cpp:404
namespace f4m_1423d9a60 {
namespace Scaleform { namespace GFx { namespace AS3 {

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void* Alloc(size_t size, const void* info);
};

struct VM
{
    char pad00[0x30];
    MemoryHeap* MHeap;
};

struct ClassInfo;

template <class T>
struct Pickable
{
    T* pV;
    explicit Pickable(T* p) : pV(p) {}
};

}}}

using namespace Scaleform::GFx::AS3;

extern "C" void fl_Object_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void fl_Object_ctor_2(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void AS3_Class_ctor(void* cls, void* classTraits);
extern const ClassInfo AS3_fl_filters_DropShadowFilterCI;
extern const void* const DAT_142f0f050[];
extern const void* const DAT_142f0efd0[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_filters {
class DropShadowFilter
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    DropShadowFilter(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor(this, vm, ci);
        vtable = DAT_142f0f050;
    }
    static Pickable<DropShadowFilter> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_filters {
class DropShadowFilter
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    DropShadowFilter(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor_2(this, vm, ci);
        vtable = DAT_142f0efd0;
    }
};
}}

namespace Classes { namespace fl_filters {
class DropShadowFilter;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f0c5c8 (TypeInfo "DropShadowFilter", package "flash.filters"; its factory slot is this function)
Pickable<ClassTraits::fl_filters::DropShadowFilter> ClassTraits::fl_filters::DropShadowFilter::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<DropShadowFilter> ctr(new (mh) DropShadowFilter(vm, AS3_fl_filters_DropShadowFilterCI));
    Pickable<InstanceTraits::fl_filters::DropShadowFilter> itr(new (mh) InstanceTraits::fl_filters::DropShadowFilter(vm, AS3_fl_filters_DropShadowFilterCI));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_1423d9a60

// @f4 0x1423d9b30
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::BlurFilter,0,double>::Func   as3_marshalling.h:2626
namespace f4m_1423d9b40 {
struct ScaleformVMState
{
    char unk00[0xa8];
    bool exceptionRaised;
};

union ScaleformValueData
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct ScaleformValue
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ScaleformValueData data;

    void SetNumber(double value)
    {
        ScaleformValueData temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

class __multiple_inheritance ScaleformNumberSetter;
typedef void (ScaleformNumberSetter::*NumberSetterMethod)(double* value);

extern NumberSetterMethod AS3_ThunkFunc0_Method_35;
double GFx_NumberUtil_NaN(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_1423d9b40(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = GFx_NumberUtil_NaN(context);
    (object->*AS3_ThunkFunc0_Method_35)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423d9b40

// @f4 0x1423d9ba0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter,24,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter> >::Func   as3_marshalling.h:2626
namespace f4m_1423d9bb0 {
struct RefObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;  // 20
};

struct Holder
{
    uint64_t unk00;
    uint64_t unk08;
    char* unk10;
};

struct Context
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    bool unkA8;
};

typedef void (*LookupFn)(char* base, RefObject** out);

extern LookupFn AS3_ThunkFunc0_Method_36;
extern int32_t DAT_146592ff8;

void AS3_Value_AssignUnsafe(void* target, RefObject* obj);
void AS3_RefCountBaseGC_ReleaseInternal(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        AS3_RefCountBaseGC_ReleaseInternal(obj);
    }
}

void AS3_ThunkFunc0_Func_22(void* unused, Context* ctx, Holder* holder, void* target)
{
    struct Locals
    {
        Context* ctx;
        void* target;
        RefObject* obj;
    } l;
    l.ctx = ctx;
    l.target = target;
    l.obj = nullptr;
    AS3_ThunkFunc0_Method_36(holder->unk10 + DAT_146592ff8, &l.obj);
    if (!l.ctx->unkA8) {
        void* t = l.target;
        RefObject* arg = l.obj;
        if (arg) {
            arg->refCount++;
            arg->refCount &= 0x8FBFFFFF;
        }
        AS3_Value_AssignUnsafe(t, arg);
        ReleaseRef(arg);
    }
    ReleaseRef(l.obj);
}
}   // namespace f4m_1423d9bb0

// @f4 0x1423d9c50
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter,7,Scaleform::GFx::AS3::Value const ,unsigned long>::Func   as3_marshalling.h:2636
namespace f4m_1423d9c60 {

struct ConvertResult_1423d9c60
{
    bool ok;
    ConvertResult_1423d9c60() {}
};

struct GFxValue
{
    ConvertResult_1423d9c60 AS3_Value_Convert2UInt32(uint32_t* out) const;
};

struct HandlerBaseA_1423d9c60
{
    virtual ~HandlerBaseA_1423d9c60();
};

struct HandlerBaseB_1423d9c60
{
    virtual ~HandlerBaseB_1423d9c60();
};

struct Handler : public HandlerBaseA_1423d9c60, public HandlerBaseB_1423d9c60
{
};

typedef void (Handler::*HandlerMethod)(void* data, uint32_t value);

extern HandlerMethod AS3_ThunkFunc1_Method_28;

struct Owner
{
    uint64_t unk00;
    uint64_t unk08;
    Handler* handler;
};

struct Caller
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    bool disabled;
};

struct CallArgs_1423d9c60
{
    Caller* caller;
    void* data;
    uint32_t value;
};

void AS3_ThunkFunc1_Func_21(void* self, Caller* caller, Owner* owner, void* data, uint32_t argCount, const GFxValue* args)
{
    Handler* handler = owner->handler;
    CallArgs_1423d9c60 call = { caller, data, 0 };
    if (argCount > 0)
    {
        args->AS3_Value_Convert2UInt32(&call.value);
    }
    if (!caller->disabled)
    {
        (handler->*AS3_ThunkFunc1_Method_28)(call.data, call.value);
    }
}
}   // namespace f4m_1423d9c60

// @f4 0x1423d9cc0
// Scaleform::GFx::AS3::ClassTraits::fl_filters::GradientGlowFilter::MakeClassTraits   as3_obj_filters_gradientglowfilter.cpp:103
namespace f4m_1423d9cd0 {
struct MovieHeap;
struct MovieLoadContext;
struct ObjectDefinition;
struct MovieRoot
{
    const void* dispatch;
};
struct MovieChild
{
    const void* dispatch;
};
struct MovieWrapper;

struct HeapDispatch
{
    void (*heapOperations[10])();
    void* (*allocate)(MovieHeap*, size_t, const void*);
};

struct MovieHeap
{
    const HeapDispatch* dispatch;

    void* Allocate(size_t bytes)
    {
        return dispatch->allocate(this, bytes, nullptr);
    }
};

struct MovieLoadContext
{
    void* loadStates[6];
    MovieHeap* heap;
};

extern const void* const DAT_142f0f290[];
extern const void* const DAT_142f0e3b0[];
extern const ObjectDefinition AS3_fl_filters_GradientGlowFilterCI;

void fl_Object_ctor(MovieRoot*, MovieLoadContext*, const ObjectDefinition*);
void fl_Object_ctor_2(MovieChild*, MovieLoadContext*, const ObjectDefinition*);
void ClassTraits_Traits_SetInstanceTraits(MovieRoot*, MovieChild*);
void AS3_Class_ctor(MovieWrapper*, MovieRoot*);

struct MovieInstance
{
    MovieRoot* root;

    MovieInstance* fl_filters_GradientGlowFilter_MakeClassTraits(MovieLoadContext* context);
};

MovieInstance* MovieInstance::fl_filters_GradientGlowFilter_MakeClassTraits(MovieLoadContext* context)
{
    MovieHeap* heap = context->heap;
    MovieRoot* newRoot = static_cast<MovieRoot*>(heap->Allocate(0xd0));
    if (newRoot)
    {
        fl_Object_ctor(newRoot, context, &AS3_fl_filters_GradientGlowFilterCI);
        newRoot->dispatch = DAT_142f0f290;
    }
    else
        newRoot = nullptr;
    const HeapDispatch* dispatch = heap->dispatch;
    root = newRoot;
    MovieChild* child = static_cast<MovieChild*>(dispatch->allocate(heap, 0xf0, nullptr));
    if (child)
    {
        fl_Object_ctor_2(child, context, &AS3_fl_filters_GradientGlowFilterCI);
        child->dispatch = DAT_142f0e3b0;
    }
    else
        child = nullptr;
    ClassTraits_Traits_SetInstanceTraits(root, child);

    MovieWrapper* wrapper = static_cast<MovieWrapper*>(heap->Allocate(0x50));
    if (wrapper)
        AS3_Class_ctor(wrapper, root);
    return this;
}
}   // namespace f4m_1423d9cd0

// @f4 0x1423d9da0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::BlurFilter,1,Scaleform::GFx::AS3::Value const ,double>::Func   as3_marshalling.h:2636
namespace f4m_1423d9db0 {
struct Object {
    char pad[0xa8];
    uint8_t disabled;
};

struct Source {
    char pad[0x10];
    int64_t base;
};

struct Request {
    Object* object;
    void* target;
    double amount;
};

double GFx_NumberUtil_NaN(void* first, Object* object, Source* source);
void AS3_Value_Convert2Number(void* context, uint32_t* count, double* amount);
extern int DAT_146593028;
extern void (*AS3_ThunkFunc1_Method_29)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void AS3_ThunkFunc1_Func_22(void* first, Object* object, Source* source, void* target, uint32_t count, void* context)
{
    int64_t base = source->base;
    Request request;

    request.amount = GFx_NumberUtil_NaN(first, object, source);
    request.object = object;
    request.target = target;
    if (count > 0) {
        AS3_Value_Convert2Number(context, &count, &request.amount);
    }
    if (object->disabled == 0) {
        AS3_ThunkFunc1_Method_29(DAT_146593028 + base, request.target, request.amount);
    }
}
}   // namespace f4m_1423d9db0

// @f4 0x1423d9e30
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter,8,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::BitmapData> >::Func   as3_marshalling.h:2626
namespace f4m_1423d9e40 {
struct RefObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;  // 20
};

struct Holder
{
    uint64_t unk00;
    uint64_t unk08;
    char* unk10;
};

struct Context
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    bool unkA8;
};

typedef void (*LookupFn)(char* base, RefObject** out);

extern LookupFn AS3_ThunkFunc0_Method_37;
extern int32_t DAT_146593138;

void AS3_Value_AssignUnsafe(void* target, RefObject* obj);
void AS3_RefCountBaseGC_ReleaseInternal(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        AS3_RefCountBaseGC_ReleaseInternal(obj);
    }
}

void AS3_ThunkFunc0_Func_23(void* unused, Context* ctx, Holder* holder, void* target)
{
    struct Locals
    {
        Context* ctx;
        void* target;
        RefObject* obj;
    } l;
    l.ctx = ctx;
    l.target = target;
    l.obj = nullptr;
    AS3_ThunkFunc0_Method_37(holder->unk10 + DAT_146593138, &l.obj);
    if (!l.ctx->unkA8) {
        void* t = l.target;
        RefObject* arg = l.obj;
        if (arg) {
            arg->refCount++;
            arg->refCount &= 0x8FBFFFFF;
        }
        AS3_Value_AssignUnsafe(t, arg);
        ReleaseRef(arg);
    }
    ReleaseRef(l.obj);
}
}   // namespace f4m_1423d9e40

// @f4 0x1423d9ee0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::BlurFilter,2,double>::Func   as3_marshalling.h:2626
namespace f4m_1423d9ef0 {
struct ScaleformVMState
{
    char unk00[0xa8];
    bool exceptionRaised;
};

union ScaleformValueData
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct ScaleformValue
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ScaleformValueData data;

    void SetNumber(double value)
    {
        ScaleformValueData temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

class __multiple_inheritance ScaleformNumberSetter;
typedef void (ScaleformNumberSetter::*NumberSetterMethod)(double* value);

extern NumberSetterMethod AS3_ThunkFunc0_Method_38;
double GFx_NumberUtil_NaN(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_1423d9ef0(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = GFx_NumberUtil_NaN(context);
    (object->*AS3_ThunkFunc0_Method_38)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423d9ef0

// @f4 0x1423da000
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::BlurFilter,3,Scaleform::GFx::AS3::Value const ,double>::Func   as3_marshalling.h:2636
namespace f4m_1423da010 {
struct Object {
    char pad[0xa8];
    uint8_t disabled;
};

struct Source {
    char pad[0x10];
    int64_t base;
};

struct Request {
    Object* object;
    void* target;
    double amount;
};

double GFx_NumberUtil_NaN(void* first, Object* object, Source* source);
void AS3_Value_Convert2Number(void* context, uint32_t* count, double* amount);
extern int DAT_146593048;
extern void (*AS3_ThunkFunc1_Method_30)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void AS3_ThunkFunc1_Func_23(void* first, Object* object, Source* source, void* target, uint32_t count, void* context)
{
    int64_t base = source->base;
    Request request;

    request.amount = GFx_NumberUtil_NaN(first, object, source);
    request.object = object;
    request.target = target;
    if (count > 0) {
        AS3_Value_Convert2Number(context, &count, &request.amount);
    }
    if (object->disabled == 0) {
        AS3_ThunkFunc1_Method_30(DAT_146593048 + base, request.target, request.amount);
    }
}
}   // namespace f4m_1423da010

// @f4 0x1423da090
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter,10,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Point> >::Func   as3_marshalling.h:2626
namespace f4m_1423da0a0 {
struct RefObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;  // 20
};

struct Holder
{
    uint64_t unk00;
    uint64_t unk08;
    char* unk10;
};

struct Context
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    bool unkA8;
};

typedef void (*LookupFn)(char* base, RefObject** out);

extern LookupFn AS3_ThunkFunc0_Method_39;
extern int32_t DAT_146593158;

void AS3_Value_AssignUnsafe(void* target, RefObject* obj);
void AS3_RefCountBaseGC_ReleaseInternal(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        AS3_RefCountBaseGC_ReleaseInternal(obj);
    }
}

void AS3_ThunkFunc0_Func_24(void* unused, Context* ctx, Holder* holder, void* target)
{
    struct Locals
    {
        Context* ctx;
        void* target;
        RefObject* obj;
    } l;
    l.ctx = ctx;
    l.target = target;
    l.obj = nullptr;
    AS3_ThunkFunc0_Method_39(holder->unk10 + DAT_146593158, &l.obj);
    if (!l.ctx->unkA8) {
        void* t = l.target;
        RefObject* arg = l.obj;
        if (arg) {
            arg->refCount++;
            arg->refCount &= 0x8FBFFFFF;
        }
        AS3_Value_AssignUnsafe(t, arg);
        ReleaseRef(arg);
    }
    ReleaseRef(l.obj);
}
}   // namespace f4m_1423da0a0

// @f4 0x1423da140
// Scaleform::GFx::AS3::ClassTraits::fl_filters::ShaderFilter::MakeClassTraits   as3_obj_filters_shaderfilter.cpp:76
namespace f4m_1423da150 {
namespace Scaleform { namespace GFx { namespace AS3 {

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void* Alloc(size_t size, const void* info);
};

struct VM
{
    char pad00[0x30];
    MemoryHeap* MHeap;
};

struct ClassInfo;

template <class T>
struct Pickable
{
    T* pV;
    explicit Pickable(T* p) : pV(p) {}
};

}}}

using namespace Scaleform::GFx::AS3;

extern "C" void fl_Object_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void fl_Object_ctor_2(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void AS3_Class_ctor(void* cls, void* classTraits);
extern const ClassInfo AS3_fl_filters_ShaderFilterCI;
extern const void* const DAT_142f0f2f0[];
extern const void* const DAT_142f0e3b0[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_filters {
class ShaderFilter
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    ShaderFilter(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor(this, vm, ci);
        vtable = DAT_142f0f2f0;
    }
    static Pickable<ShaderFilter> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_filters {
class ShaderFilter
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    ShaderFilter(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor_2(this, vm, ci);
        vtable = DAT_142f0e3b0;
    }
};
}}

namespace Classes { namespace fl_filters {
class ShaderFilter;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f0daa0 (TypeInfo "ShaderFilter", package "flash.filters"; its factory slot is this function)
Pickable<ClassTraits::fl_filters::ShaderFilter> ClassTraits::fl_filters::ShaderFilter::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<ShaderFilter> ctr(new (mh) ShaderFilter(vm, AS3_fl_filters_ShaderFilterCI));
    Pickable<InstanceTraits::fl_filters::ShaderFilter> itr(new (mh) InstanceTraits::fl_filters::ShaderFilter(vm, AS3_fl_filters_ShaderFilterCI));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_1423da150

// @f4 0x1423da220
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::BlurFilter,4,long>::Func   as3_marshalling.h:2626
namespace f4m_1423da230 {
extern int DAT_146593058;
extern void (*AS3_ThunkFunc0_Method_40)(long long, unsigned int*);

struct Context {
    unsigned char field_00[0xa8];
    unsigned char disabled;
};

struct Source {
    long long field_00;
    long long field_08;
    long long offset;
};

struct Value16 {
    unsigned int code;
    unsigned int field_04;
    long long field_08;
};

struct Record {
    unsigned int flags;
    unsigned int field_04;
    long long field_08;
    Value16 value;
};

struct Lookup {
    Context* context;
    Record* record;
    unsigned int code;
};

// Looks up a value through the global callback and stores it in the record unless the context is disabled.
void AS3_ThunkFunc0_Func_25(void* unused, Context* context, Source* source, Record* record)
{
    Lookup lookup;
    lookup.context = context;
    lookup.record = record;
    lookup.code = 0;
    AS3_ThunkFunc0_Method_40(static_cast<long long>(DAT_146593058) + source->offset, &lookup.code);
    if (lookup.context->disabled == 0) {
        Record* target = lookup.record;
        unsigned int code = lookup.code;
        unsigned int flags = target->flags;
        target->flags = (flags & 0xffffffe2) | 2;
        Value16 result;
        result.code = code;
        target->value = result;
    }
}
}   // namespace f4m_1423da230

// @f4 0x1423da340
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter,0,double>::Func   as3_marshalling.h:2626
namespace f4m_1423da350 {
struct ScaleformVMState
{
    char unk00[0xa8];
    bool exceptionRaised;
};

union ScaleformValueData
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct ScaleformValue
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ScaleformValueData data;

    void SetNumber(double value)
    {
        ScaleformValueData temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

class __multiple_inheritance ScaleformNumberSetter;
typedef void (ScaleformNumberSetter::*NumberSetterMethod)(double* value);

extern NumberSetterMethod AS3_ThunkFunc0_Method_41;
double GFx_NumberUtil_NaN(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_1423da350(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = GFx_NumberUtil_NaN(context);
    (object->*AS3_ThunkFunc0_Method_41)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423da350

// @f4 0x1423da3b0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::BlurFilter,5,Scaleform::GFx::AS3::Value const ,long>::Func   as3_marshalling.h:2636
namespace f4m_1423da3c0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// The result of a value conversion.  src: modding community (Buffout 4 PDB)
class CheckResult {
public:
    CheckResult(bool ok) : result(ok) {}  // src: reasoned (returned through a hidden pointer, so it has a constructor)

    bool result;
};

// An ActionScript 3 value.  src: modding community (Buffout 4 PDB)
class Value {
public:
    // Scaleform::GFx::AS3::Value::Convert2Int32  // src: modding community (Buffout 4 PDB)
    CheckResult AS3_Value_Convert2Int32(long& result) const;

    void* GetObject() const { return object; }

    uint32_t flags;    // src: reasoned (the object pointer is at +0x10)
    void* bonus;
    void* object;
};

// The ActionScript 3 virtual machine.  src: RTTI
class VM {
public:
    bool IsException() const { return exceptionPending; }

    uint8_t pad000[0xA8];
    bool exceptionPending;  // src: reasoned (tested before the call)
};

// src: modding community (Buffout 4 PDB)
class ThunkInfo;

namespace Instances {
namespace fl_filters {
// class key unknown (no RTTI)
class __multiple_inheritance BlurFilter;
}
}

// The arguments of a one-argument method, read from the script values.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 {
    UnboxArgV1(VM& vm, R& result, uint32_t argc, Value* argv) : vm(vm), result(result), a0(0)
    {
        if (argc > 0) {
            argv[0].AS3_Value_Convert2Int32(a0);
        }
    }

    VM& vm;
    R& result;
    A0 a0;
};

// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Instances::fl_filters::BlurFilter::*AS3_ThunkFunc1_Method_31)(Value& result, long a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_filters::BlurFilter, 5, Value, long>::Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_filters::BlurFilter* object = static_cast<Instances::fl_filters::BlurFilter*>(thisValue.GetObject());
    UnboxArgV1<Value, long> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*AS3_ThunkFunc1_Method_31)(args.result, args.a0);
    }
}

}
}
}
}   // namespace f4m_1423da3c0

// @f4 0x1423da420
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter,12,Scaleform::GFx::ASString>::Func   as3_marshalling.h:2626
namespace f4m_1423da430 {
extern void (*AS3_ThunkFunc0_Method_42)(void* target, void* slot);
extern int32_t DAT_146593178;

void AS3_Value_AssignUnsafe_2(void* target, void* slot);
void GFx_ASStringNode_ReleaseNode(void* object);

struct RefObject {
    uint8_t pad0[0x18];
    int32_t refCount;

    void Release() {
        if (--refCount == 0)
            GFx_ASStringNode_ReleaseNode(this);
    }
};

struct Attachment {
    uint8_t pad0[0x40];
    RefObject object;
};

struct Node {
    uint8_t pad0[0x208];
    Attachment* attachment;
};

struct SceneObject {
    uint8_t pad0[0x10];
    Node* node;
    uint8_t pad1[0x90];
    bool visible;
};

struct AnimationContext {
    uint8_t pad0[0x10];
    char* anchor;
};

struct Frame {
    SceneObject* object;
    void* target;
    RefObject* ref;
};

void AS3_ThunkFunc0_Func_26(void* owner, SceneObject* object, AnimationContext* context, void* target) {
    char* anchor = context->anchor;
    Frame frame;
    frame.object = object;
    frame.target = target;
    frame.ref = &frame.object->node->attachment->object;
    ++frame.ref->refCount;
    AS3_ThunkFunc0_Method_42(anchor + DAT_146593178, &frame.ref);
    if (!frame.object->visible)
        AS3_Value_AssignUnsafe_2(frame.target, &frame.ref);
    frame.ref->Release();
}
}   // namespace f4m_1423da430

// @f4 0x1423da490
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::BlurFilter,6,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter> >::Func   as3_marshalling.h:2626
namespace f4m_1423da4a0 {
struct RefObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;  // 20
};

struct Holder
{
    uint64_t unk00;
    uint64_t unk08;
    char* unk10;
};

struct Context
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    bool unkA8;
};

typedef void (*LookupFn)(char* base, RefObject** out);

extern LookupFn AS3_ThunkFunc0_Method_43;
extern int32_t DAT_146593078;

void AS3_Value_AssignUnsafe(void* target, RefObject* obj);
void AS3_RefCountBaseGC_ReleaseInternal(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        AS3_RefCountBaseGC_ReleaseInternal(obj);
    }
}

void AS3_ThunkFunc0_Func_27(void* unused, Context* ctx, Holder* holder, void* target)
{
    struct Locals
    {
        Context* ctx;
        void* target;
        RefObject* obj;
    } l;
    l.ctx = ctx;
    l.target = target;
    l.obj = nullptr;
    AS3_ThunkFunc0_Method_43(holder->unk10 + DAT_146593078, &l.obj);
    if (!l.ctx->unkA8) {
        void* t = l.target;
        RefObject* arg = l.obj;
        if (arg) {
            arg->refCount++;
            arg->refCount &= 0x8FBFFFFF;
        }
        AS3_Value_AssignUnsafe(t, arg);
        ReleaseRef(arg);
    }
    ReleaseRef(l.obj);
}
}   // namespace f4m_1423da4a0

// @f4 0x1423da540
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter,1,Scaleform::GFx::AS3::Value const ,double>::Func   as3_marshalling.h:2636
namespace f4m_1423da550 {
struct Object {
    char pad[0xa8];
    uint8_t disabled;
};

struct Source {
    char pad[0x10];
    int64_t base;
};

struct Request {
    Object* object;
    void* target;
    double amount;
};

double GFx_NumberUtil_NaN(void* first, Object* object, Source* source);
void AS3_Value_Convert2Number(void* context, uint32_t* count, double* amount);
extern int DAT_1465931f8;
extern void (*AS3_ThunkFunc1_Method_32)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void AS3_ThunkFunc1_Func_24(void* first, Object* object, Source* source, void* target, uint32_t count, void* context)
{
    int64_t base = source->base;
    Request request;

    request.amount = GFx_NumberUtil_NaN(first, object, source);
    request.object = object;
    request.target = target;
    if (count > 0) {
        AS3_Value_Convert2Number(context, &count, &request.amount);
    }
    if (object->disabled == 0) {
        AS3_ThunkFunc1_Method_32(DAT_1465931f8 + base, request.target, request.amount);
    }
}
}   // namespace f4m_1423da550

// @f4 0x1423da6d0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter,2,double>::Func   as3_marshalling.h:2626
namespace f4m_1423da6e0 {
struct ScaleformVMState
{
    char unk00[0xa8];
    bool exceptionRaised;
};

union ScaleformValueData
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct ScaleformValue
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ScaleformValueData data;

    void SetNumber(double value)
    {
        ScaleformValueData temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

class __multiple_inheritance ScaleformNumberSetter;
typedef void (ScaleformNumberSetter::*NumberSetterMethod)(double* value);

extern NumberSetterMethod AS3_ThunkFunc0_Method_44;
double GFx_NumberUtil_NaN(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_1423da6e0(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = GFx_NumberUtil_NaN(context);
    (object->*AS3_ThunkFunc0_Method_44)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423da6e0

// @f4 0x1423da740
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter,14,double>::Func   as3_marshalling.h:2626
namespace f4m_1423da750 {
struct ScaleformVMState
{
    char unk00[0xa8];
    bool exceptionRaised;
};

union ScaleformValueData
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct ScaleformValue
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ScaleformValueData data;

    void SetNumber(double value)
    {
        ScaleformValueData temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

class __multiple_inheritance ScaleformNumberSetter;
typedef void (ScaleformNumberSetter::*NumberSetterMethod)(double* value);

extern NumberSetterMethod AS3_ThunkFunc0_Method_45;
double GFx_NumberUtil_NaN(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_1423da750(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = GFx_NumberUtil_NaN(context);
    (object->*AS3_ThunkFunc0_Method_45)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423da750

// @f4 0x1423da7b0
// Scaleform::GFx::AS3::ClassTraits::fl_filters::BitmapFilter::MakeClassTraits   as3_obj_filters_bitmapfilter.cpp:102
namespace f4m_1423da7c0 {
namespace Scaleform { namespace GFx { namespace AS3 {

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void* Alloc(size_t size, const void* info);
};

struct VM
{
    char pad00[0x30];
    MemoryHeap* MHeap;
};

struct ClassInfo;

template <class T>
struct Pickable
{
    T* pV;
    explicit Pickable(T* p) : pV(p) {}
};

}}}

using namespace Scaleform::GFx::AS3;

extern "C" void fl_Object_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void fl_Object_ctor_2(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void AS3_Class_ctor(void* cls, void* classTraits);
extern const ClassInfo AS3_fl_filters_BitmapFilterCI;
extern const void* const DAT_142f0e430[];
extern const void* const DAT_142f0e3b0[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_filters {
class BitmapFilter
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    BitmapFilter(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor(this, vm, ci);
        vtable = DAT_142f0e430;
    }
    static Pickable<BitmapFilter> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_filters {
class BitmapFilter
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    BitmapFilter(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor_2(this, vm, ci);
        vtable = DAT_142f0e3b0;
    }
};
}}

namespace Classes { namespace fl_filters {
class BitmapFilter;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f0d080 (TypeInfo "BitmapFilter", package "flash.filters"; its factory slot is this function)
Pickable<ClassTraits::fl_filters::BitmapFilter> ClassTraits::fl_filters::BitmapFilter::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<BitmapFilter> ctr(new (mh) BitmapFilter(vm, AS3_fl_filters_BitmapFilterCI));
    Pickable<InstanceTraits::fl_filters::BitmapFilter> itr(new (mh) InstanceTraits::fl_filters::BitmapFilter(vm, AS3_fl_filters_BitmapFilterCI));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_1423da7c0

// @f4 0x1423da890
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter,3,Scaleform::GFx::AS3::Value const ,double>::Func   as3_marshalling.h:2636
namespace f4m_1423da8a0 {
struct Object {
    char pad[0xa8];
    uint8_t disabled;
};

struct Source {
    char pad[0x10];
    int64_t base;
};

struct Request {
    Object* object;
    void* target;
    double amount;
};

double GFx_NumberUtil_NaN(void* first, Object* object, Source* source);
void AS3_Value_Convert2Number(void* context, uint32_t* count, double* amount);
extern int DAT_146593218;
extern void (*AS3_ThunkFunc1_Method_33)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void AS3_ThunkFunc1_Func_25(void* first, Object* object, Source* source, void* target, uint32_t count, void* context)
{
    int64_t base = source->base;
    Request request;

    request.amount = GFx_NumberUtil_NaN(first, object, source);
    request.object = object;
    request.target = target;
    if (count > 0) {
        AS3_Value_Convert2Number(context, &count, &request.amount);
    }
    if (object->disabled == 0) {
        AS3_ThunkFunc1_Method_33(DAT_146593218 + base, request.target, request.amount);
    }
}
}   // namespace f4m_1423da8a0

// @f4 0x1423da920
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter,15,Scaleform::GFx::AS3::Value const ,double>::Func   as3_marshalling.h:2636
namespace f4m_1423da930 {
struct Object {
    char pad[0xa8];
    uint8_t disabled;
};

struct Source {
    char pad[0x10];
    int64_t base;
};

struct Request {
    Object* object;
    void* target;
    double amount;
};

double GFx_NumberUtil_NaN(void* first, Object* object, Source* source);
void AS3_Value_Convert2Number(void* context, uint32_t* count, double* amount);
extern int DAT_1465931a8;
extern void (*AS3_ThunkFunc1_Method_34)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void AS3_ThunkFunc1_Func_26(void* first, Object* object, Source* source, void* target, uint32_t count, void* context)
{
    int64_t base = source->base;
    Request request;

    request.amount = GFx_NumberUtil_NaN(first, object, source);
    request.object = object;
    request.target = target;
    if (count > 0) {
        AS3_Value_Convert2Number(context, &count, &request.amount);
    }
    if (object->disabled == 0) {
        AS3_ThunkFunc1_Method_34(DAT_1465931a8 + base, request.target, request.amount);
    }
}
}   // namespace f4m_1423da930

// @f4 0x1423da9b0
// Scaleform::GFx::AS3::ClassTraits::fl_filters::GlowFilter::MakeClassTraits   as3_obj_filters_glowfilter.cpp:328
namespace f4m_1423da9c0 {
namespace Scaleform { namespace GFx { namespace AS3 {

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void* Alloc(size_t size, const void* info);
};

struct VM
{
    char pad00[0x30];
    MemoryHeap* MHeap;
};

struct ClassInfo;

template <class T>
struct Pickable
{
    T* pV;
    explicit Pickable(T* p) : pV(p) {}
};

}}}

using namespace Scaleform::GFx::AS3;

extern "C" void fl_Object_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void fl_Object_ctor_2(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void AS3_Class_ctor(void* cls, void* classTraits);
extern const ClassInfo AS3_fl_filters_GlowFilterCI;
extern const void* const DAT_142f0f1d0[];
extern const void* const DAT_142f0f150[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_filters {
class GlowFilter
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    GlowFilter(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor(this, vm, ci);
        vtable = DAT_142f0f1d0;
    }
    static Pickable<GlowFilter> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_filters {
class GlowFilter
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    GlowFilter(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor_2(this, vm, ci);
        vtable = DAT_142f0f150;
    }
};
}}

namespace Classes { namespace fl_filters {
class GlowFilter;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f0d0e0 (TypeInfo "GlowFilter", package "flash.filters"; its factory slot is this function)
Pickable<ClassTraits::fl_filters::GlowFilter> ClassTraits::fl_filters::GlowFilter::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<GlowFilter> ctr(new (mh) GlowFilter(vm, AS3_fl_filters_GlowFilterCI));
    Pickable<InstanceTraits::fl_filters::GlowFilter> itr(new (mh) InstanceTraits::fl_filters::GlowFilter(vm, AS3_fl_filters_GlowFilterCI));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_1423da9c0

// @f4 0x1423daa90
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter,4,double>::Func   as3_marshalling.h:2626
namespace f4m_1423daaa0 {
struct ScaleformVMState
{
    char unk00[0xa8];
    bool exceptionRaised;
};

union ScaleformValueData
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct ScaleformValue
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ScaleformValueData data;

    void SetNumber(double value)
    {
        ScaleformValueData temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

class __multiple_inheritance ScaleformNumberSetter;
typedef void (ScaleformNumberSetter::*NumberSetterMethod)(double* value);

extern NumberSetterMethod AS3_ThunkFunc0_Method_46;
double GFx_NumberUtil_NaN(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_1423daaa0(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = GFx_NumberUtil_NaN(context);
    (object->*AS3_ThunkFunc0_Method_46)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423daaa0

// @f4 0x1423dab00
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter,16,double>::Func   as3_marshalling.h:2626
namespace f4m_1423dab10 {
class __multiple_inheritance Listener;

struct MovieContext
{
    void* movieState[21];
    bool blockCallbacks;
};

struct CallbackTarget
{
    void* handler;
    void* movie;
    Listener* listener;
};

struct ActionValue
{
    uint32_t type;
    void* objectInterface;
    double number;
    double auxiliary;
};

union CallbackResult
{
    ActionValue* value;
    double storage;
};

struct CallbackArguments
{
    MovieContext* context;
    CallbackResult result;
    double number;
};

double GFx_NumberUtil_NaN();
extern void (Listener::*AS3_ThunkFunc0_Method_47)(double*);

void AS3_ThunkFunc0_Func_28(void* handler, MovieContext* context, const CallbackTarget* target,
                  ActionValue* result)
{
    Listener* listener = target->listener;
    CallbackArguments callback;
    callback.context = context;
    callback.result.value = result;
    callback.number = GFx_NumberUtil_NaN();

    (listener->*AS3_ThunkFunc0_Method_47)(&callback.number);
    if (!callback.context->blockCallbacks)
    {
        ActionValue* value = callback.result.value;
        const uint32_t type = value->type;
        value->number = callback.number;
        value->type = (type & ~0x1bu) | 4;
        value->auxiliary = callback.result.storage;
    }
}
}   // namespace f4m_1423dab10

// @f4 0x1423dab70
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter,5,Scaleform::GFx::AS3::Value const ,double>::Func   as3_marshalling.h:2636
namespace f4m_1423dab80 {
struct Object {
    char pad[0xa8];
    uint8_t disabled;
};

struct Source {
    char pad[0x10];
    int64_t base;
};

struct Request {
    Object* object;
    void* target;
    double amount;
};

double GFx_NumberUtil_NaN(void* first, Object* object, Source* source);
void AS3_Value_Convert2Number(void* context, uint32_t* count, double* amount);
extern int DAT_146593238;
extern void (*AS3_ThunkFunc1_Method_35)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void AS3_ThunkFunc1_Func_27(void* first, Object* object, Source* source, void* target, uint32_t count, void* context)
{
    int64_t base = source->base;
    Request request;

    request.amount = GFx_NumberUtil_NaN(first, object, source);
    request.object = object;
    request.target = target;
    if (count > 0) {
        AS3_Value_Convert2Number(context, &count, &request.amount);
    }
    if (object->disabled == 0) {
        AS3_ThunkFunc1_Method_35(DAT_146593238 + base, request.target, request.amount);
    }
}
}   // namespace f4m_1423dab80

// @f4 0x1423dac00
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter,17,Scaleform::GFx::AS3::Value const ,double>::Func   as3_marshalling.h:2636
namespace f4m_1423dac10 {
// A tagged script value: a five-bit type tag at +0 and the payload at +0x10.
struct ScriptValue {
    uint32_t type;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    double number;
};

// The object a script property belongs to.  While mirrorOnly is set the value
// stays on the mirror side and the property handler is not called.
struct PropertyOwner {
    uint8_t unk00[0xa8];
    uint8_t mirrorOnly;
};

// The mirror object the installed handler forwards the property write to.
struct PropertyMirror {
    void* unk00;
    void* unk08;
    char* target;
};

// The property write handed to the handler.
struct PropertyCall {
    PropertyOwner* owner;
    void* value;
    double number;
};

typedef void (*PropertyHandler)(char* target, void* value, double number);

// Installed by the UI layer: the handler, and the offset of the target inside
// the mirror it is called with.
extern PropertyHandler AS3_ThunkFunc1_Method_36;
extern int32_t DAT_1465931c8;

double GFx_NumberUtil_NaN();
ScriptValue* AS3_Value_Convert2Number(ScriptValue* value, bool* read, double* out);

// Writes a script value as the Y scale of the property's mirror.
// src: STRING "scaleY"
void SetScaleY(void* self, PropertyOwner* owner, PropertyMirror* mirror, void* value,
               uint32_t readable, ScriptValue* source)
{
    char* target = mirror->target;
    PropertyCall call;
    call.number = GFx_NumberUtil_NaN();
    call.owner = owner;
    call.value = value;
    if (readable > 0) {
        AS3_Value_Convert2Number(source, reinterpret_cast<bool*>(&readable), &call.number);
    }
    if (owner->mirrorOnly == 0) {
        AS3_ThunkFunc1_Method_36(target + DAT_1465931c8, call.value, call.number);
    }
}
}   // namespace f4m_1423dac10

// @f4 0x1423dac90
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter,6,double>::Func   as3_marshalling.h:2626
namespace f4m_1423daca0 {
struct ScaleformVMState
{
    char unk00[0xa8];
    bool exceptionRaised;
};

union ScaleformValueData
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct ScaleformValue
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ScaleformValueData data;

    void SetNumber(double value)
    {
        ScaleformValueData temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

class __multiple_inheritance ScaleformNumberSetter;
typedef void (ScaleformNumberSetter::*NumberSetterMethod)(double* value);

extern NumberSetterMethod AS3_ThunkFunc0_Method_48;
double GFx_NumberUtil_NaN(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_1423daca0(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = GFx_NumberUtil_NaN(context);
    (object->*AS3_ThunkFunc0_Method_48)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423daca0

// @f4 0x1423dad00
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter,18,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter> >::Func   as3_marshalling.h:2626
namespace f4m_1423dad10 {
struct RefObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;  // 20
};

struct Holder
{
    uint64_t unk00;
    uint64_t unk08;
    char* unk10;
};

struct Context
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    bool unkA8;
};

typedef void (*LookupFn)(char* base, RefObject** out);

extern LookupFn AS3_ThunkFunc0_Method_49;
extern int32_t DAT_1465931d8;

void AS3_Value_AssignUnsafe(void* target, RefObject* obj);
void AS3_RefCountBaseGC_ReleaseInternal(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        AS3_RefCountBaseGC_ReleaseInternal(obj);
    }
}

void AS3_ThunkFunc0_Func_29(void* unused, Context* ctx, Holder* holder, void* target)
{
    struct Locals
    {
        Context* ctx;
        void* target;
        RefObject* obj;
    } l;
    l.ctx = ctx;
    l.target = target;
    l.obj = nullptr;
    AS3_ThunkFunc0_Method_49(holder->unk10 + DAT_1465931d8, &l.obj);
    if (!l.ctx->unkA8) {
        void* t = l.target;
        RefObject* arg = l.obj;
        if (arg) {
            arg->refCount++;
            arg->refCount &= 0x8FBFFFFF;
        }
        AS3_Value_AssignUnsafe(t, arg);
        ReleaseRef(arg);
    }
    ReleaseRef(l.obj);
}
}   // namespace f4m_1423dad10

// @f4 0x1423dadb0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter,7,Scaleform::GFx::AS3::Value const ,double>::Func   as3_marshalling.h:2636
namespace f4m_1423dadc0 {
struct ThunkInfo;
struct Instance;

struct VM {
    bool IsException() const { return *(reinterpret_cast<const uint8_t*>(this) + 0xa8) != 0; }
};

struct CheckResult {
    bool result;
    CheckResult(bool r) : result(r) {}
};

struct Value {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    Instance* object;

    CheckResult AS3_Value_Convert2Number(double& number) const;
};

struct InstanceBase0 {
    void* unk00;
};

struct InstanceBase1 {
    void* unk08;
};

struct Instance : InstanceBase0, InstanceBase1 {
};

double GFx_NumberUtil_NaN();

extern void (Instance::*AS3_ThunkFunc1_Method_37)(Value& result, double a0);

struct DefaultArgs1 {
    double a0;
    DefaultArgs1(double v0) : a0(v0) {}
};

struct UnboxArgs0 {
    VM& vm;
    Value& result;
    UnboxArgs0(VM& v, Value& r) : vm(v), result(r) {}
};

struct UnboxArgs1 : UnboxArgs0 {
    double a0;
    UnboxArgs1(VM& v, Value& r, unsigned argc, const Value* argv, const DefaultArgs1& defaults)
        : UnboxArgs0(v, r), a0(defaults.a0)
    {
        if (argc > 0)
            argv[0].AS3_Value_Convert2Number(a0);
    }
};

// Calls the bound one-number method on the instance held by the this value.
void AS3_ThunkFunc1_Func_28(const ThunkInfo& info, VM& vm, const Value& self, Value& result, unsigned argc, const Value* argv)
{
    Instance* object = self.object;
    UnboxArgs1 args(vm, result, argc, argv, DefaultArgs1(GFx_NumberUtil_NaN()));
    if (!vm.IsException())
        (object->*AS3_ThunkFunc1_Method_37)(args.result, args.a0);
}
}   // namespace f4m_1423dadc0

// @f4 0x1423dae40
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter,0,double>::Func   as3_marshalling.h:2626
namespace f4m_1423dae50 {
struct ScaleformVMState
{
    char unk00[0xa8];
    bool exceptionRaised;
};

union ScaleformValueData
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct ScaleformValue
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ScaleformValueData data;

    void SetNumber(double value)
    {
        ScaleformValueData temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

class __multiple_inheritance ScaleformNumberSetter;
typedef void (ScaleformNumberSetter::*NumberSetterMethod)(double* value);

extern NumberSetterMethod AS3_ThunkFunc0_Method_50;
double GFx_NumberUtil_NaN(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_1423dae50(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = GFx_NumberUtil_NaN(context);
    (object->*AS3_ThunkFunc0_Method_50)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423dae50

// @f4 0x1423daeb0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter,8,unsigned long>::Func   as3_marshalling.h:2626
namespace f4m_1423daec0 {
extern int DAT_146593268;
extern void (*AS3_ThunkFunc0_Method_51)(long long, unsigned int*);

struct Context {
    unsigned char field_00[0xa8];
    unsigned char disabled;
};

struct Source {
    long long field_00;
    long long field_08;
    long long offset;
};

struct Value16 {
    unsigned int code;
    unsigned int field_04;
    long long field_08;
};

struct Record {
    unsigned int flags;
    unsigned int field_04;
    long long field_08;
    Value16 value;
};

struct Lookup {
    Context* context;
    Record* record;
    unsigned int code;
};

// Looks up a value through the global callback and stores it in the record unless the context is disabled.
void AS3_ThunkFunc0_Func_30(void* unused, Context* context, Source* source, Record* record)
{
    Lookup lookup;
    lookup.context = context;
    lookup.record = record;
    lookup.code = 0;
    AS3_ThunkFunc0_Method_51(static_cast<long long>(DAT_146593268) + source->offset, &lookup.code);
    if (lookup.context->disabled == 0) {
        Record* target = lookup.record;
        unsigned int code = lookup.code;
        unsigned int flags = target->flags;
        target->flags = (flags & 0xffffffe3) | 3;
        Value16 result;
        result.code = code;
        target->value = result;
    }
}
}   // namespace f4m_1423daec0

// @f4 0x1423daf20
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter,1,Scaleform::GFx::AS3::Value const ,double>::Func   as3_marshalling.h:2636
namespace f4m_1423daf30 {
struct Object {
    char pad[0xa8];
    uint8_t disabled;
};

struct Source {
    char pad[0x10];
    int64_t base;
};

struct Request {
    Object* object;
    void* target;
    double amount;
};

double GFx_NumberUtil_NaN(void* first, Object* object, Source* source);
void AS3_Value_Convert2Number(void* context, uint32_t* count, double* amount);
extern int DAT_146593368;
extern void (*AS3_ThunkFunc1_Method_38)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void AS3_ThunkFunc1_Func_29(void* first, Object* object, Source* source, void* target, uint32_t count, void* context)
{
    int64_t base = source->base;
    Request request;

    request.amount = GFx_NumberUtil_NaN(first, object, source);
    request.object = object;
    request.target = target;
    if (count > 0) {
        AS3_Value_Convert2Number(context, &count, &request.amount);
    }
    if (object->disabled == 0) {
        AS3_ThunkFunc1_Method_38(DAT_146593368 + base, request.target, request.amount);
    }
}
}   // namespace f4m_1423daf30

// @f4 0x1423dafb0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter,9,Scaleform::GFx::AS3::Value const ,unsigned long>::Func   as3_marshalling.h:2636
namespace f4m_1423dafc0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// The result of a value conversion.  src: modding community (Buffout 4 PDB)
class CheckResult {
public:
    CheckResult(bool ok) : result(ok) {}  // src: reasoned (returned through a hidden pointer, so it has a constructor)

    bool result;
};

// An ActionScript 3 value.  src: modding community (Buffout 4 PDB)
class Value {
public:
    // Scaleform::GFx::AS3::Value::Convert2UInt32  // src: modding community (Buffout 4 PDB)
    CheckResult AS3_Value_Convert2UInt32(unsigned long& result) const;

    void* GetObject() const { return object; }

    uint32_t flags;    // src: reasoned (the object pointer is at +0x10)
    void* bonus;
    void* object;
};

// The ActionScript 3 virtual machine.  src: RTTI
class VM {
public:
    bool IsException() const { return exceptionPending; }

    uint8_t pad000[0xA8];
    bool exceptionPending;  // src: reasoned (tested before the call)
};

// src: modding community (Buffout 4 PDB)
class ThunkInfo;

namespace Instances {
namespace fl_filters {
// class key unknown (no RTTI)
class __multiple_inheritance DropShadowFilter;
}
}

// The arguments of a one-argument method, read from the script values.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 {
    UnboxArgV1(VM& vm, R& result, uint32_t argc, Value* argv) : vm(vm), result(result), a0(0)
    {
        if (argc > 0) {
            argv[0].AS3_Value_Convert2UInt32(a0);
        }
    }

    VM& vm;
    R& result;
    A0 a0;
};

// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Instances::fl_filters::DropShadowFilter::*AS3_ThunkFunc1_Method_39)(Value& result, unsigned long a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_filters::DropShadowFilter, 9, Value, unsigned long>::Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_filters::DropShadowFilter* object = static_cast<Instances::fl_filters::DropShadowFilter*>(thisValue.GetObject());
    UnboxArgV1<Value, unsigned long> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*AS3_ThunkFunc1_Method_39)(args.result, args.a0);
    }
}

}
}
}
}   // namespace f4m_1423dafc0

// @f4 0x1423db080
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter>   as3_value.h:712
namespace f4m_1423db090 {
void AS3_Value_Pick(void* apThis);

void* AS3_Value_op_assign(void* apThis)
{
	AS3_Value_Pick(apThis);
	return apThis;
}
}   // namespace f4m_1423db090

// @f4 0x1423db0a0
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter>   as3_value.h:712
namespace f4m_1423db0b0 {
void AS3_Value_Pick(void* apThis);

void* AS3_Value_op_assign_2(void* apThis)
{
	AS3_Value_Pick(apThis);
	return apThis;
}
}   // namespace f4m_1423db0b0

// @f4 0x1423db0c0
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_filters::BlurFilter>   as3_value.h:712
namespace f4m_1423db0d0 {
void AS3_Value_Pick(void* apThis);

void* AS3_Value_op_assign_3(void* apThis)
{
	AS3_Value_Pick(apThis);
	return apThis;
}
}   // namespace f4m_1423db0d0

// @f4 0x1423db0e0
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_filters::ColorMatrixFilter>   as3_value.h:712
namespace f4m_1423db0f0 {
void AS3_Value_Pick(void* apThis);

void* AS3_Value_op_assign_4(void* apThis)
{
	AS3_Value_Pick(apThis);
	return apThis;
}
}   // namespace f4m_1423db0f0

// @f4 0x1423db100
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter>   as3_value.h:712
namespace f4m_1423db110 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign_5(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_1423db110

// @f4 0x1423db120
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter>   as3_value.h:712
namespace f4m_1423db130 {
void AS3_Value_Pick(void* apThis);

void* AS3_Value_op_assign_6(void* apThis)
{
	AS3_Value_Pick(apThis);
	return apThis;
}
}   // namespace f4m_1423db130

// @f4 0x1423db140
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter>   as3_value.h:712
namespace f4m_1423db150 {
void AS3_Value_Pick(void* apThis);

void* AS3_Value_op_assign_7(void* apThis)
{
	AS3_Value_Pick(apThis);
	return apThis;
}
}   // namespace f4m_1423db150

// @f4 0x1423db160
// Scaleform::GFx::AS3::ConvertUnsafe<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter> >   as3_marshalling.h:1201
namespace f4m_1423db170 {
extern "C" void AS3_Value_AssignUnsafe(void* self, void* obj);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(void* self);

struct RefCounted_1423ba2c0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t flags;
};

extern "C" void GFx_AS3_ConvertUnsafe(void* self, RefCounted_1423ba2c0** objPtr)
{
    RefCounted_1423ba2c0* obj = *objPtr;
    if (obj != nullptr) {
        obj->flags = (obj->flags + 1) & 0x8fbfffff;
    }
    AS3_Value_AssignUnsafe(self, obj);
    if (obj != nullptr && (reinterpret_cast<uintptr_t>(obj) & 1) == 0) {
        uint32_t flags = obj->flags;
        if ((flags & 0x3fffff) != 0) {
            obj->flags = flags - 1;
            AS3_RefCountBaseGC_ReleaseInternal(obj);
        }
    }
}
}   // namespace f4m_1423db170

// @f4 0x1423db4a0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter>   as3_value.h:675
namespace f4m_1423db4b0 {
// AS3_Value_Pick_2: a sort entry point: passes the range and the (empty) comparison object on to AS3_Value_Pick. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_1423db4b0 {
};

void AS3_Value_Pick(void* a_first, void* a_last, Less_1423db4b0 a_pred);

void AS3_Value_Pick_2(void* a_first, void* a_last, Less_1423db4b0 a_pred)
{
    AS3_Value_Pick(a_first, a_last, a_pred);
}
}   // namespace f4m_1423db4b0

// @f4 0x1423db4b0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter>   as3_value.h:675
namespace f4m_1423db4c0 {
// AS3_Value_Pick_3: a sort entry point: passes the range and the (empty) comparison object on to AS3_Value_Pick. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_1423db4c0 {
};

void AS3_Value_Pick(void* a_first, void* a_last, Less_1423db4c0 a_pred);

void AS3_Value_Pick_3(void* a_first, void* a_last, Less_1423db4c0 a_pred)
{
    AS3_Value_Pick(a_first, a_last, a_pred);
}
}   // namespace f4m_1423db4c0

// @f4 0x1423db4c0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_filters::BlurFilter>   as3_value.h:675
namespace f4m_1423db4d0 {
// AS3_Value_Pick_4: a sort entry point: passes the range and the (empty) comparison object on to AS3_Value_Pick. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_1423db4d0 {
};

void AS3_Value_Pick(void* a_first, void* a_last, Less_1423db4d0 a_pred);

void AS3_Value_Pick_4(void* a_first, void* a_last, Less_1423db4d0 a_pred)
{
    AS3_Value_Pick(a_first, a_last, a_pred);
}
}   // namespace f4m_1423db4d0

// @f4 0x1423db4d0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_filters::ColorMatrixFilter>   as3_value.h:675
namespace f4m_1423db4e0 {
// AS3_Value_Pick_5: a sort entry point: passes the range and the (empty) comparison object on to AS3_Value_Pick. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_1423db4e0 {
};

void AS3_Value_Pick(void* a_first, void* a_last, Less_1423db4e0 a_pred);

void AS3_Value_Pick_5(void* a_first, void* a_last, Less_1423db4e0 a_pred)
{
    AS3_Value_Pick(a_first, a_last, a_pred);
}
}   // namespace f4m_1423db4e0

// @f4 0x1423db4e0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter>   as3_value.h:675
namespace f4m_1423db4f0 {
// AS3_Value_Pick_6: a sort entry point: passes the range and the (empty) comparison object on to AS3_Value_Pick. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_1423db4f0 {
};

void AS3_Value_Pick(void* a_first, void* a_last, Less_1423db4f0 a_pred);

void AS3_Value_Pick_6(void* a_first, void* a_last, Less_1423db4f0 a_pred)
{
    AS3_Value_Pick(a_first, a_last, a_pred);
}
}   // namespace f4m_1423db4f0

// @f4 0x1423db4f0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter>   as3_value.h:675
namespace f4m_1423db500 {
// AS3_Value_Pick_7: a sort entry point: passes the range and the (empty) comparison object on to AS3_Value_Pick. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_1423db500 {
};

void AS3_Value_Pick(void* a_first, void* a_last, Less_1423db500 a_pred);

void AS3_Value_Pick_7(void* a_first, void* a_last, Less_1423db500 a_pred)
{
    AS3_Value_Pick(a_first, a_last, a_pred);
}
}   // namespace f4m_1423db500

// @f4 0x1423db500
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter>   as3_value.h:675
namespace f4m_1423db510 {
// AS3_Value_Pick_8: a sort entry point: passes the range and the (empty) comparison object on to AS3_Value_Pick. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_1423db510 {
};

void AS3_Value_Pick(void* a_first, void* a_last, Less_1423db510 a_pred);

void AS3_Value_Pick_8(void* a_first, void* a_last, Less_1423db510 a_pred)
{
    AS3_Value_Pick(a_first, a_last, a_pred);
}
}   // namespace f4m_1423db510

// @f4 0x1423db510
// Scaleform::GFx::AS3::Impl::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter>,Scaleform::GFx::AS3::Value>::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<Scalef   as3_marshalling.h:683
namespace f4m_1423db520 {
struct Counted_1423db520
{
    char pad00[0x20];
    uint32_t refs;
};

struct Holder_1423db520 { char pad[1]; };
struct Target_1423db520 { char pad[1]; };

void AS3_Value_AssignUnsafe(Target_1423db520* target, Counted_1423db520* value);
void AS3_RefCountBaseGC_ReleaseInternal(Counted_1423db520* value);

Holder_1423db520* Impl_ConvertUnsafe_ctor(Holder_1423db520* self, Target_1423db520* target, Counted_1423db520** slot)
{
    AS3_Value_AssignUnsafe(target, *slot);
    Counted_1423db520* value = *slot;
    if (value)
    {
        if ((uintptr_t)value & 1)
        {
            *slot = (Counted_1423db520*)((uintptr_t)value - 1);
            return self;
        }
        if (value->refs & 0x3fffff)
        {
            --value->refs;
            AS3_RefCountBaseGC_ReleaseInternal(value);
        }
    }
    return self;
}
}   // namespace f4m_1423db520

// @f4 0x1423db630
// Scaleform::Render::BevelFilter::BevelFilter   render_filters.h:235
namespace f4m_1423db640 {
// Scaleform::RefCountImplCore vftable
extern const void* const DAT_142d274a0[];
// Scaleform::Render::BevelFilter vftable
extern const void* const DAT_142eeaf98[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void* Alloc(UPInt size, unsigned flags);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile  int RefCount;
    };

    class RefCountVImpl : public RefCountImplCore
    {
    public:
        RefCountVImpl() {}
        void Release();
    };

    template <class C, int Stat>
    class RefCountBaseV : public RefCountVImpl
    {
    public:
        RefCountBaseV() {}
        void* operator new(UPInt size) { return Scaleform_Memory_pGlobalHeap->Alloc(size, 0); }
        void operator delete(void* p);
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr& operator=(C* p)
        {
            if (pObject)
                pObject->Release();
            pObject = p;
            return *this;
        }

        C* pObject;
    };

    namespace Render
    {
        template <class T>
        class Point
        {
        public:
            Point() : x(0), y(0) {}
            Point(T x_, T y_) : x(x_), y(y_) {}
            Point& operator=(const Point& o)
            {
                x = o.x;
                y = o.y;
                return *this;
            }

            T x;
            T y;
        };

        class Color
        {
        public:
            struct Rgb32
            {
                unsigned char Blue;
                unsigned char Green;
                unsigned char Red;
                unsigned char Alpha;
            };

            Color() {}
            void SetRGBA(unsigned char r, unsigned char g, unsigned char b, unsigned char a)
            {
                Channels.Red = r;
                Channels.Green = g;
                Channels.Blue = b;
                Channels.Alpha = a;
            }

            union
            {
                Rgb32 Channels;
                unsigned long Raw;
            };
        };

        enum FilterType
        {
            Filter_Blur,
            Filter_Shadow,
            Filter_Glow,
            Filter_Bevel
        };

        enum
        {
            BlurFilterParams_FilterTypeMask = 7,
            BlurFilterParams_Inner = 0x20,
            BlurFilterParams_Highlight = 0x80
        };

        struct BlurFilterParams
        {
            BlurFilterParams(unsigned mode = Filter_Blur, unsigned passes = 1, float blurx = 100, float blury = 100, float strength = 1.0f)
                : Mode(mode), Passes(passes), BlurX(blurx), BlurY(blury), Strength(strength)
            {
                Colors[0].SetRGBA(0, 0, 0, 255);
                Colors[1].SetRGBA(0, 0, 0, 0);
            }

            unsigned int Mode;
            unsigned int Passes;
            float BlurX;
            float BlurY;
            Point<float> Offset;
            float Strength;
            Color Colors[2];
        };

        class Filter : public RefCountBaseV<Filter, 2>
        {
        public:
            Filter(FilterType type) : Type(type), Frozen(false) {}

            FilterType Type;
            bool Frozen;
        };

        class BlurFilterImpl : public Filter
        {
        public:
            BlurFilterImpl(FilterType type) : Filter(type), Params(), Distance(0), Angle(0)
            {
                Params.Mode = (Params.Mode & ~BlurFilterParams_FilterTypeMask) | type;
            }

            void SetAngleDistance(float angle, float distance)
            {
                Angle = angle;
                Distance = distance;
                Params.Offset = Point<float>(cosf(angle) * distance, sinf(angle) * distance);
            }

            BlurFilterParams Params;
            float Distance;
            float Angle;
        };

        // The game's Render::BevelFilter vftable (DAT_142eeaf98) has no symbol-map name,
        // so the ctor stores it by hand instead of letting the compiler bind ??_7BevelFilter.
        class __declspec(novtable) BevelFilter : public BlurFilterImpl
        {
        public:
            BevelFilter(float blurx = 4.0f, float blury = 4.0f, unsigned passes = 1);
        };
    }
}

namespace Scaleform
{
    namespace Render
    {
        // src: PC_PDB_2019 0x1423db640
        BevelFilter::BevelFilter(float blurx, float blury, unsigned passes) : BlurFilterImpl(Filter_Bevel)
        {
    *reinterpret_cast<const void* const**>(this) = DAT_142eeaf98;
    Params.BlurX = blurx * 20.0f;
    Params.BlurY = blury * 20.0f;
    Params.Passes = passes;
    SetAngleDistance(0.7853982f, 80.0f);
    Params.Mode |= BlurFilterParams_Inner | BlurFilterParams_Highlight;
    Params.Colors[0].SetRGBA(0, 0, 0, 0xFF);
    Params.Colors[1].SetRGBA(0xFF, 0xFF, 0xFF, 0xFF);
        }
    }
}
}   // namespace f4m_1423db640

// @f4 0x1423db740
// Scaleform::GFx::AS3::ClassTraits::fl_filters::BevelFilter::BevelFilter   as3_obj_filters_bevelfilter.cpp:447
namespace f4m_1423db750 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0e5c0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_filters_BevelFilter_ctor();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_filters_BevelFilter_ctor()
{
    fl_Object_ctor(this);
    vftable = DAT_142f0e5c0;
    return this;
}
}   // namespace f4m_1423db750

// @f4 0x1423db770
// Scaleform::GFx::AS3::InstanceTraits::fl_filters::BevelFilter::BevelFilter   as3_obj_filters_bevelfilter.cpp:425
namespace f4m_1423db780 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0e540[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_filters_BevelFilter_ctor_2();
};
// Base class constructor.
void fl_Object_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_filters_BevelFilter_ctor_2()
{
    fl_Object_ctor_2(this);
    vftable = DAT_142f0e540;
    return this;
}
}   // namespace f4m_1423db780

// @f4 0x1423db7a0
// Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter::BevelFilter   as3_obj_filters_bevelfilter.cpp:88
namespace f4m_1423db7b0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    void* m40; // +0x40
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void* vf10(int, int);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142f0e490[];
void Scaleform_RefCountImpl_Release(void*);
void fl_Object_ctor_3(void*);
void* Render_BevelFilter_ctor(void*, float, float, int);

void* fl_filters_BevelFilter_ctor_3(Object* apArg1)
{
    fl_Object_ctor_3(apArg1);
    apArg1->m40 = 0;
    (&apArg1->m0)[0] = DAT_142f0e490;
    void* result2 = Scaleform_Memory_pGlobalHeap->vf10(0 + 0x48, 0);
    void* value4 = 0;
    if (result2 != 0)
    {
        void* result3 = Render_BevelFilter_ctor(result2, 4.0f, 4.0f, 0 + 1);
        value4 = result3;
    }
    if (apArg1->m40 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m40);
    }
    apArg1->m40 = value4;
    return apArg1;
}
}   // namespace f4m_1423db7b0

// @f4 0x1423db820
// Scaleform::GFx::AS3::ClassTraits::fl_filters::BitmapFilter::BitmapFilter   as3_obj_filters_bitmapfilter.cpp:95
namespace f4m_1423db830 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0e430[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_filters_BitmapFilter_ctor();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_filters_BitmapFilter_ctor()
{
    fl_Object_ctor(this);
    vftable = DAT_142f0e430;
    return this;
}
}   // namespace f4m_1423db830

// @f4 0x1423db850
// Scaleform::GFx::AS3::InstanceTraits::fl_filters::BitmapFilter::BitmapFilter   as3_obj_filters_bitmapfilter.cpp:73
namespace f4m_1423db860 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0e3b0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_filters_BitmapFilter_ctor_2();
};
// Base class constructor.
void fl_Object_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_filters_BitmapFilter_ctor_2()
{
    fl_Object_ctor_2(this);
    vftable = DAT_142f0e3b0;
    return this;
}
}   // namespace f4m_1423db860

// @f4 0x1423db880
// Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter::BitmapFilter   as3_obj_filters_bitmapfilter.cpp:41
namespace f4m_1423db890 {
struct Object
{
	void** pVtable;
	char pad08[0x38];
	volatile unsigned __int64 uiValue;
};
extern void* DAT_142f0e310[];
void fl_Object_ctor_3(Object* apThis);

Object* fl_filters_BitmapFilter_ctor_3(Object* apThis)
{
	fl_Object_ctor_3(apThis);
	apThis->pVtable = DAT_142f0e310;
	apThis->uiValue = 0;
	return apThis;
}
}   // namespace f4m_1423db890

// @f4 0x1423db8b0
// Scaleform::GFx::AS3::ClassTraits::fl_filters::BitmapFilterQuality::BitmapFilterQuality   as3_obj_filters_bitmapfilterquality.cpp:59
namespace f4m_1423db8c0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0e6c0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_filters_BitmapFilterQuality_ctor();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_filters_BitmapFilterQuality_ctor()
{
    fl_Object_ctor(this);
    vftable = DAT_142f0e6c0;
    return this;
}
}   // namespace f4m_1423db8c0

// @f4 0x1423db8e0
// Scaleform::GFx::AS3::Classes::fl_filters::BitmapFilterQuality::BitmapFilterQuality   as3_obj_filters_bitmapfilterquality.cpp:38
namespace f4m_1423db8f0 {
extern "C" void AS3_Class_ctor(void* self);
extern "C" void* DAT_142f0e720;

struct Cls_1423db8f0 {
    void* vtable;
    uint8_t unk08[0x48];
    uint32_t unk50;
    uint32_t unk54;
    uint32_t unk58;
};

extern "C" Cls_1423db8f0* fl_filters_BitmapFilterQuality_ctor_2(Cls_1423db8f0* self)
{
    AS3_Class_ctor(self);
    self->vtable = &DAT_142f0e720;
    self->unk50 = 3;
    self->unk54 = 1;
    self->unk58 = 2;
    return self;
}
}   // namespace f4m_1423db8f0

// @f4 0x1423db920
// Scaleform::GFx::AS3::ClassTraits::fl_filters::BitmapFilterType::BitmapFilterType   as3_obj_filters_bitmapfiltertype.cpp:59
namespace f4m_1423db930 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0e7f0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_filters_BitmapFilterType_ctor();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_filters_BitmapFilterType_ctor()
{
    fl_Object_ctor(this);
    vftable = DAT_142f0e7f0;
    return this;
}
}   // namespace f4m_1423db930

// @f4 0x1423db950
// Scaleform::GFx::AS3::Classes::fl_filters::BitmapFilterType::BitmapFilterType   as3_obj_filters_bitmapfiltertype.cpp:38
namespace f4m_1423db960 {
// Constructor: runs the base constructor, installs the vtable and names the three modes "full", "inner", "outer".
// src: reasoned name unknown; kept as the placeholder.

struct Object1423db960 {
    const void* vtable;
    uint8_t unk08[0x48];
    const char* fullName;
    const char* innerName;
    const char* outerName;
};

extern uint8_t DAT_142f0e850[];   // the class vtable

void AS3_Class_ctor(Object1423db960* object);   // base constructor

Object1423db960* fl_filters_BitmapFilterType_ctor_2(Object1423db960* object)
{
    AS3_Class_ctor(object);
    object->vtable = DAT_142f0e850;
    object->fullName = "full";
    object->innerName = "inner";
    object->outerName = "outer";
    return object;
}
}   // namespace f4m_1423db960

// @f4 0x1423db9a0
// Scaleform::GFx::AS3::ClassTraits::fl_filters::BlurFilter::BlurFilter   as3_obj_filters_blurfilter.cpp:189
namespace f4m_1423db9b0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0ea40[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_filters_BlurFilter_ctor();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_filters_BlurFilter_ctor()
{
    fl_Object_ctor(this);
    vftable = DAT_142f0ea40;
    return this;
}
}   // namespace f4m_1423db9b0

// @f4 0x1423db9d0
// Scaleform::GFx::AS3::InstanceTraits::fl_filters::BlurFilter::BlurFilter   as3_obj_filters_blurfilter.cpp:167
namespace f4m_1423db9e0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0e9c0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_filters_BlurFilter_ctor_2();
};
// Base class constructor.
void fl_Object_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_filters_BlurFilter_ctor_2()
{
    fl_Object_ctor_2(this);
    vftable = DAT_142f0e9c0;
    return this;
}
}   // namespace f4m_1423db9e0

// @f4 0x1423dba00
// Scaleform::GFx::AS3::Instances::fl_filters::BlurFilter::BlurFilter   as3_obj_filters_blurfilter.cpp:52
namespace f4m_1423dba10 {
// Scaleform::RefCountImplCore vftable
extern const void* const DAT_142d274a0[];
// Scaleform::Render::BlurFilter vftable
extern const void* const DAT_142ee01e8[];
// Scaleform::GFx::AS3::Instances::fl_filters::BlurFilter vftable
extern const void* const DAT_142f0e920[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void* Alloc(UPInt size, unsigned flags);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile  int RefCount;
    };

    class RefCountVImpl : public RefCountImplCore
    {
    public:
        RefCountVImpl() {}
        void Release();
    };

    template <class C, int Stat>
    class RefCountBaseV : public RefCountVImpl
    {
    public:
        RefCountBaseV() {}
        void* operator new(UPInt size) { return Scaleform_Memory_pGlobalHeap->Alloc(size, 0); }
        void operator delete(void* p);
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr& operator=(C* p)
        {
            if (pObject)
                pObject->Release();
            pObject = p;
            return *this;
        }

        C* pObject;
    };

    namespace Render
    {
        template <class T>
        class Point
        {
        public:
            Point() : x(0), y(0) {}
            Point(T x_, T y_) : x(x_), y(y_) {}

            T x;
            T y;
        };

        class Color
        {
        public:
            struct Rgb32
            {
                unsigned char Blue;
                unsigned char Green;
                unsigned char Red;
                unsigned char Alpha;
            };

            Color() {}
            void SetRGBA(unsigned char r, unsigned char g, unsigned char b, unsigned char a)
            {
                Channels.Red = r;
                Channels.Green = g;
                Channels.Blue = b;
                Channels.Alpha = a;
            }

            union
            {
                Rgb32 Channels;
                unsigned long Raw;
            };
        };

        enum FilterType
        {
            Filter_Blur,
            Filter_Shadow,
            Filter_Glow,
            Filter_Bevel
        };

        enum
        {
            BlurFilterParams_FilterTypeMask = 7
        };

        struct BlurFilterParams
        {
            BlurFilterParams(unsigned mode = Filter_Blur, unsigned passes = 1, float blurx = 100, float blury = 100, float strength = 1.0f)
                : Mode(mode), Passes(passes), BlurX(blurx), BlurY(blury), Strength(strength)
            {
                Colors[0].SetRGBA(0, 0, 0, 255);
                Colors[1].SetRGBA(0, 0, 0, 0);
            }

            unsigned int Mode;
            unsigned int Passes;
            float BlurX;
            float BlurY;
            Point<float> Offset;
            float Strength;
            Color Colors[2];
        };

        class Filter : public RefCountBaseV<Filter, 2>
        {
        public:
            Filter(FilterType type) : Type(type), Frozen(false) {}

            FilterType Type;
            bool Frozen;
        };

        class BlurFilterImpl : public Filter
        {
        public:
            BlurFilterImpl(FilterType type) : Filter(type), Params(), Distance(0), Angle(0)
            {
                Params.Mode = (Params.Mode & ~BlurFilterParams_FilterTypeMask) | type;
            }

            BlurFilterParams Params;
            float Distance;
            float Angle;
        };

        // The game's Render::BlurFilter vftable (DAT_142ee01e8) has no symbol-map name,
        // so the ctor stores it by hand instead of letting the compiler bind ??_7BlurFilter.
        class __declspec(novtable) BlurFilter : public BlurFilterImpl
        {
        public:
            __forceinline BlurFilter(float blurx = 80.0f, float blury = 80.0f, unsigned passes = 1) : BlurFilterImpl(Filter_Blur)
            {
                *reinterpret_cast<const void* const**>(this) = DAT_142ee01e8;
                Params.BlurX = blurx;
                Params.BlurY = blury;
                Params.Passes = passes;
            }
        };
    }

    namespace GFx
    {
        namespace AS3
        {
            namespace InstanceTraits
            {
                class Traits;
            }

            // Stand-in without virtuals: the AS3 vftables have no symbol-map names,
            // so the BlurFilter ctor stores its vftable (DAT_142f0e920) by hand.
            class GASRefCountBase
            {
            public:
                const void* const* vfptr;
                void* pRCCRaw;
                unsigned __int64 RefCountRaw;
                void* pNextRoot;
                unsigned int RefCount;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public GASRefCountBase
                    {
                    protected:
                        Object(InstanceTraits::Traits& t);

                    public:
                        void* pTraits;
                        void* pDynAttrsTable;
                        void* pUserDataHolder;
                    };
                }

                namespace fl_filters
                {
                    class BitmapFilter : public fl::Object
                    {
                    protected:
                        BitmapFilter(InstanceTraits::Traits& t) : fl::Object(t) {}

                    public:
                        Ptr<Render::Filter> FilterData;
                    };

                    class BlurFilter : public BitmapFilter
                    {
                    protected:
                        BlurFilter(InstanceTraits::Traits& t);
                    };

                    // src: PC_PDB_2019 0x1423dba10
                    BlurFilter::BlurFilter(InstanceTraits::Traits& t) : BitmapFilter(t)
                    {
                        vfptr = DAT_142f0e920;
                        FilterData = new Render::BlurFilter();
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1423dba10

// @f4 0x1423dbaf0
// Scaleform::GFx::AS3::ClassTraits::fl_filters::ColorMatrixFilter::ColorMatrixFilter   as3_obj_filters_colormatrixfilter.cpp:194
namespace f4m_1423dbb00 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0ebc0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_filters_ColorMatrixFilter_ctor();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_filters_ColorMatrixFilter_ctor()
{
    fl_Object_ctor(this);
    vftable = DAT_142f0ebc0;
    return this;
}
}   // namespace f4m_1423dbb00

// @f4 0x1423dbb20
// Scaleform::GFx::AS3::InstanceTraits::fl_filters::ColorMatrixFilter::ColorMatrixFilter   as3_obj_filters_colormatrixfilter.cpp:172
namespace f4m_1423dbb30 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0eb40[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_filters_ColorMatrixFilter_ctor_2();
};
// Base class constructor.
void fl_Object_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_filters_ColorMatrixFilter_ctor_2()
{
    fl_Object_ctor_2(this);
    vftable = DAT_142f0eb40;
    return this;
}
}   // namespace f4m_1423dbb30

// @f4 0x1423dbb50
// Scaleform::GFx::AS3::Instances::fl_filters::ColorMatrixFilter::ColorMatrixFilter   as3_obj_filters_colormatrixfilter.cpp:45
namespace f4m_1423dbb60 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    void* m40; // +0x40
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void* vf10(int, int);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142f0eaa0[];
void Scaleform_RefCountImpl_Release(void*);
void fl_Object_ctor_3(void*);
void* Render_ColorMatrixFilter_ctor(void*);

void* fl_filters_ColorMatrixFilter_ctor_3(Object* apArg1)
{
    fl_Object_ctor_3(apArg1);
    apArg1->m40 = 0;
    (&apArg1->m0)[0] = DAT_142f0eaa0;
    void* result2 = Scaleform_Memory_pGlobalHeap->vf10(0 + 0x68, 0);
    void* value4 = 0;
    if (result2 != 0)
    {
        void* result3 = Render_ColorMatrixFilter_ctor(result2);
        value4 = result3;
    }
    if (apArg1->m40 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m40);
    }
    apArg1->m40 = value4;
    return apArg1;
}
}   // namespace f4m_1423dbb60

// @f4 0x1423dbbc0
// Scaleform::GFx::AS3::ClassTraits::fl_filters::ConvolutionFilter::ConvolutionFilter   as3_obj_filters_convolutionfilter.cpp:88
namespace f4m_1423dbbd0 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void fl_Object_ctor(ConstructedObject* object);

extern const char DAT_142f0ec20;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* fl_filters_ConvolutionFilter_ctor(ConstructedObject* object)
{
    fl_Object_ctor(object);
    object->vtable = &DAT_142f0ec20;
    return object;
}
}   // namespace f4m_1423dbbd0

// @f4 0x1423dbbf0
// Scaleform::GFx::AS3::ClassTraits::fl_filters::DisplacementMapFilter::DisplacementMapFilter   as3_obj_filters_displacementmapfilter.cpp:430
namespace f4m_1423dbc00 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0eda0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_filters_DisplacementMapFilter_ctor();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_filters_DisplacementMapFilter_ctor()
{
    fl_Object_ctor(this);
    vftable = DAT_142f0eda0;
    return this;
}
}   // namespace f4m_1423dbc00

// @f4 0x1423dbc20
// Scaleform::GFx::AS3::InstanceTraits::fl_filters::DisplacementMapFilter::DisplacementMapFilter   as3_obj_filters_displacementmapfilter.cpp:408
namespace f4m_1423dbc30 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0ed20[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_filters_DisplacementMapFilter_ctor_2();
};
// Base class constructor.
void fl_Object_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_filters_DisplacementMapFilter_ctor_2()
{
    fl_Object_ctor_2(this);
    vftable = DAT_142f0ed20;
    return this;
}
}   // namespace f4m_1423dbc30

// @f4 0x1423dbc50
// Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter::DisplacementMapFilter   as3_obj_filters_displacementmapfilter.cpp:79
namespace f4m_1423dbc60 {
// src: PC_PDB_2019 0x1423dbc60

extern "C" void  Scaleform_RefCountImpl_Release(void* p);
extern "C" void* Scaleform_Memory_pGlobalHeap;
extern "C" char  DAT_142f0ec80[];   // fl_filters::DisplacementMapFilter vftable

// -------------------- AS3 side --------------------
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace InstanceTraits {
class Traits {};
}
namespace Instances {
namespace fl {
class Object {
    void* m_vptr;
protected:
    Object(InstanceTraits::Traits& t);
};
}
namespace fl_filters {

class DisplacementMapFilter : public fl::Object {
public:
    char   pad[0x40 - 0x08];
    void*  m_pFilter;   // +0x40
    void*  MapBitmap;   // +0x48

    // ??0DisplacementMapFilter@fl_filters@Instances@AS3@GFx@Scaleform@@IEAA@AEAVTraits@InstanceTraits@345@@Z
    DisplacementMapFilter(InstanceTraits::Traits& t);
};

}
}
}
}
}

// -------------------- Render side --------------------
namespace Scaleform {
namespace Render {

class Image;

template <class T> class Point {
public:
    Point() : X(T(0)), Y(T(0)) {}
    Point(const Point& o) : X(o.X), Y(o.Y) {}
    T X, Y;
};

namespace DrawableImage { enum ChannelBits { CH_0 = 0, CH_1 = 1 }; }

class Color {
public:
    Color() : value(0) {}
    Color(const Color& o) : value(o.value) {}
    unsigned int value;
};

class DisplacementMapFilter {
public:
    enum DisplacementMode { DM_WRAP = 0, DM_CLAMP = 1 };
    // ??0DisplacementMapFilter@Render@Scaleform@@QEAA@PEAVImage@12@V?$Point@M@12@W4ChannelBits@DrawableImage@12@2W4DisplacementMode@012@MMVColor@12@@Z
    DisplacementMapFilter(Image*, Point<float>, DrawableImage::ChannelBits,
                          DrawableImage::ChannelBits, DisplacementMode, float, float, Color) throw();
};

}
}

// -------------------- target --------------------
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_filters {

DisplacementMapFilter::DisplacementMapFilter(InstanceTraits::Traits& t)
    : fl::Object(t)
{
    m_pFilter = 0;
    *(void**)this = DAT_142f0ec80;
    void** pMap = &MapBitmap;
    *pMap = 0;

    void* heap = Scaleform_Memory_pGlobalHeap;
    typedef void* (__fastcall *AllocFn)(void*, unsigned, unsigned);
    void* mem = ((AllocFn)(*(void***)heap)[0x50/8])(heap, 0x40, 0);

    void* newFilter = 0;
    if (mem) {
        Scaleform::Render::Point<float> pt;
        Scaleform::Render::Color col;
        newFilter = new (mem) Scaleform::Render::DisplacementMapFilter(
            (Scaleform::Render::Image*)0, pt,
            Scaleform::Render::DrawableImage::CH_1,
            Scaleform::Render::DrawableImage::CH_1,
            Scaleform::Render::DisplacementMapFilter::DM_WRAP, 0.0f, 0.0f, col);
    }

    void* old = m_pFilter;
    if (old) Scaleform_RefCountImpl_Release(old);
    m_pFilter = newFilter;
}

}
}
}
}
}
}   // namespace f4m_1423dbc60

// @f4 0x1423dbd00
// Scaleform::GFx::AS3::ClassTraits::fl_filters::DisplacementMapFilterMode::DisplacementMapFilterMode   as3_obj_filters_displacementmapfiltermode.cpp:61
namespace f4m_1423dbd10 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0ee00[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_filters_DisplacementMapFilterMode_ctor();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_filters_DisplacementMapFilterMode_ctor()
{
    fl_Object_ctor(this);
    vftable = DAT_142f0ee00;
    return this;
}
}   // namespace f4m_1423dbd10

// @f4 0x1423dbd30
// Scaleform::GFx::AS3::Classes::fl_filters::DisplacementMapFilterMode::DisplacementMapFilterMode   as3_obj_filters_displacementmapfiltermode.cpp:39
namespace f4m_1423dbd40 {
struct Object
{
	void** pVtable;
	char pad08[0x48];
	void** pVtable50;
	void** pVtable58;
	void** pVtable60;
	void** pVtable68;
};
extern void* DAT_142f0ee60[];
void AS3_Class_ctor(Object* apThis);
extern void* DAT_142dfe890[];
extern void* DAT_142dd92dc[];
extern void* DAT_142f0ef28[];
extern void* DAT_142df56c8[];

Object* fl_filters_DisplacementMapFilterMode_ctor_2(Object* apThis)
{
	AS3_Class_ctor(apThis);
	apThis->pVtable = DAT_142f0ee60;
	apThis->pVtable50 = DAT_142dfe890;
	apThis->pVtable58 = DAT_142dd92dc;
	apThis->pVtable60 = DAT_142f0ef28;
	apThis->pVtable68 = DAT_142df56c8;
	return apThis;
}
}   // namespace f4m_1423dbd40

// @f4 0x1423dbd80
// Scaleform::GFx::AS3::ClassTraits::fl_filters::DropShadowFilter::DropShadowFilter   as3_obj_filters_dropshadowfilter.cpp:397
namespace f4m_1423dbd90 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0f050[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_filters_DropShadowFilter_ctor();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_filters_DropShadowFilter_ctor()
{
    fl_Object_ctor(this);
    vftable = DAT_142f0f050;
    return this;
}
}   // namespace f4m_1423dbd90

// @f4 0x1423dbdb0
// Scaleform::GFx::AS3::InstanceTraits::fl_filters::DropShadowFilter::DropShadowFilter   as3_obj_filters_dropshadowfilter.cpp:375
namespace f4m_1423dbdc0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0efd0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_filters_DropShadowFilter_ctor_2();
};
// Base class constructor.
void fl_Object_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_filters_DropShadowFilter_ctor_2()
{
    fl_Object_ctor_2(this);
    vftable = DAT_142f0efd0;
    return this;
}
}   // namespace f4m_1423dbdc0

// @f4 0x1423dbde0
// Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter::DropShadowFilter   as3_obj_filters_dropshadowfilter.cpp:84
namespace f4m_1423dbdf0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    void* m40; // +0x40
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void* vf10(int, int);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142f0ef30[];
void Scaleform_RefCountImpl_Release(void*);
void fl_Object_ctor_3(void*);
void* Render_ShadowFilter_ctor(void*, float, float, float, float, int);

void* fl_filters_DropShadowFilter_ctor_3(Object* apArg1)
{
    fl_Object_ctor_3(apArg1);
    apArg1->m40 = 0;
    (&apArg1->m0)[0] = DAT_142f0ef30;
    void* result2 = Scaleform_Memory_pGlobalHeap->vf10(0 + 0x48, 0);
    void* value4 = 0;
    if (result2 != 0)
    {
        void* result3 = Render_ShadowFilter_ctor(result2, 0.7853982f, 4.0f, 4.0f, 4.0f, 1);
        value4 = result3;
    }
    if (apArg1->m40 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m40);
    }
    apArg1->m40 = value4;
    return apArg1;
}
}   // namespace f4m_1423dbdf0

// @f4 0x1423dbe70
// Scaleform::GFx::AS3::ClassTraits::fl_filters::GlowFilter::GlowFilter   as3_obj_filters_glowfilter.cpp:321
namespace f4m_1423dbe80 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0f1d0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_filters_GlowFilter_ctor();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_filters_GlowFilter_ctor()
{
    fl_Object_ctor(this);
    vftable = DAT_142f0f1d0;
    return this;
}
}   // namespace f4m_1423dbe80

// @f4 0x1423dbea0
// Scaleform::GFx::AS3::InstanceTraits::fl_filters::GlowFilter::GlowFilter   as3_obj_filters_glowfilter.cpp:299
namespace f4m_1423dbeb0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0f150[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_filters_GlowFilter_ctor_2();
};
// Base class constructor.
void fl_Object_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_filters_GlowFilter_ctor_2()
{
    fl_Object_ctor_2(this);
    vftable = DAT_142f0f150;
    return this;
}
}   // namespace f4m_1423dbeb0

// @f4 0x1423dbed0
// Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter::GlowFilter   as3_obj_filters_glowfilter.cpp:72
namespace f4m_1423dbee0 {
// Scaleform::RefCountImplCore vftable
extern const void* const DAT_142d274a0[];
// Scaleform::Render::GlowFilter vftable
extern const void* const DAT_142ee0228[];
// Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter vftable
extern const void* const DAT_142f0f0b0[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void* Alloc(UPInt size, unsigned flags);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        volatile  int RefCount;
    };

    class RefCountVImpl : public RefCountImplCore
    {
    public:
        RefCountVImpl() {}
        void Release();
    };

    template <class C, int Stat>
    class RefCountBaseV : public RefCountVImpl
    {
    public:
        RefCountBaseV() {}
        void* operator new(UPInt size) { return Scaleform_Memory_pGlobalHeap->Alloc(size, 0); }
        void operator delete(void* p);
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr& operator=(C* p)
        {
            if (pObject)
                pObject->Release();
            pObject = p;
            return *this;
        }

        C* pObject;
    };

    namespace Render
    {
        template <class T>
        class Point
        {
        public:
            Point() : x(0), y(0) {}
            Point(T x_, T y_) : x(x_), y(y_) {}
            Point& operator=(const Point& o)
            {
                x = o.x;
                y = o.y;
                return *this;
            }

            T x;
            T y;
        };

        class Color
        {
        public:
            struct Rgb32
            {
                unsigned char Blue;
                unsigned char Green;
                unsigned char Red;
                unsigned char Alpha;
            };

            Color() {}
            void SetRGBA(unsigned char r, unsigned char g, unsigned char b, unsigned char a)
            {
                Channels.Red = r;
                Channels.Green = g;
                Channels.Blue = b;
                Channels.Alpha = a;
            }

            union
            {
                Rgb32 Channels;
                unsigned long Raw;
            };
        };

        enum FilterType
        {
            Filter_Blur,
            Filter_Shadow,
            Filter_Glow,
            Filter_Bevel
        };

        enum
        {
            BlurFilterParams_FilterTypeMask = 7
        };

        struct BlurFilterParams
        {
            BlurFilterParams(unsigned mode = Filter_Blur, unsigned passes = 1, float blurx = 100, float blury = 100, float strength = 1.0f)
                : Mode(mode), Passes(passes), BlurX(blurx), BlurY(blury), Strength(strength)
            {
                Colors[0].SetRGBA(0, 0, 0, 255);
                Colors[1].SetRGBA(0, 0, 0, 0);
            }

            unsigned int Mode;
            unsigned int Passes;
            float BlurX;
            float BlurY;
            Point<float> Offset;
            float Strength;
            Color Colors[2];
        };

        class Filter : public RefCountBaseV<Filter, 2>
        {
        public:
            Filter(FilterType type) : Type(type), Frozen(false) {}

            FilterType Type;
            bool Frozen;
        };

        class BlurFilterImpl : public Filter
        {
        public:
            BlurFilterImpl(FilterType type) : Filter(type), Params(), Distance(0), Angle(0)
            {
                Params.Mode = (Params.Mode & ~BlurFilterParams_FilterTypeMask) | type;
            }

            BlurFilterParams Params;
            float Distance;
            float Angle;
        };

        // The game's Render::GlowFilter vftable (DAT_142ee0228) has no symbol-map name,
        // so the ctor stores it by hand instead of letting the compiler bind ??_7GlowFilter.
        class __declspec(novtable) GlowFilter : public BlurFilterImpl
        {
        public:
            __forceinline GlowFilter(float blurx = 120.0f, float blury = 120.0f, float strength = 2.0f, unsigned passes = 1) : BlurFilterImpl(Filter_Glow)
            {
                *reinterpret_cast<const void* const**>(this) = DAT_142ee0228;
                Params.BlurX = blurx;
                Params.BlurY = blury;
                Params.Passes = passes;
                Params.Offset = Point<float>(0, 0);
                Params.Colors[0].SetRGBA(0xFF, 0, 0, 0xFF);
                Params.Strength = strength;
            }
        };
    }

    namespace GFx
    {
        namespace AS3
        {
            namespace InstanceTraits
            {
                class Traits;
            }

            // Stand-in without virtuals: the AS3 vftables have no symbol-map names,
            // so the GlowFilter ctor stores its vftable (DAT_142f0f0b0) by hand.
            class GASRefCountBase
            {
            public:
                const void* const* vfptr;
                void* pRCCRaw;
                unsigned __int64 RefCountRaw;
                void* pNextRoot;
                unsigned int RefCount;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public GASRefCountBase
                    {
                    protected:
                        Object(InstanceTraits::Traits& t);

                    public:
                        void* pTraits;
                        void* pDynAttrsTable;
                        void* pUserDataHolder;
                    };
                }

                namespace fl_filters
                {
                    class BitmapFilter : public fl::Object
                    {
                    protected:
                        BitmapFilter(InstanceTraits::Traits& t) : fl::Object(t) {}

                    public:
                        Ptr<Render::Filter> FilterData;
                    };

                    class GlowFilter : public BitmapFilter
                    {
                    protected:
                        GlowFilter(InstanceTraits::Traits& t);
                    };

                    // src: PC_PDB_2019 0x1423dbee0
                    GlowFilter::GlowFilter(InstanceTraits::Traits& t) : BitmapFilter(t)
                    {
                        vfptr = DAT_142f0f0b0;
                        FilterData = new Render::GlowFilter();
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1423dbee0

// @f4 0x1423dbfe0
// Scaleform::GFx::AS3::ClassTraits::fl_filters::GradientBevelFilter::GradientBevelFilter   as3_obj_filters_gradientbevelfilter.cpp:96
namespace f4m_1423dbff0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0f230[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_filters_GradientBevelFilter_ctor();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_filters_GradientBevelFilter_ctor()
{
    fl_Object_ctor(this);
    vftable = DAT_142f0f230;
    return this;
}
}   // namespace f4m_1423dbff0

// @f4 0x1423dc010
// Scaleform::GFx::AS3::ClassTraits::fl_filters::GradientGlowFilter::GradientGlowFilter   as3_obj_filters_gradientglowfilter.cpp:96
namespace f4m_1423dc020 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0f290[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_filters_GradientGlowFilter_ctor();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_filters_GradientGlowFilter_ctor()
{
    fl_Object_ctor(this);
    vftable = DAT_142f0f290;
    return this;
}
}   // namespace f4m_1423dc020

// @f4 0x1423dc040
// Scaleform::GFx::AS3::ClassTraits::fl_filters::ShaderFilter::ShaderFilter   as3_obj_filters_shaderfilter.cpp:69
namespace f4m_1423dc050 {
class VM;
struct ClassInfo;

extern const void* DAT_142f0f2f0[];

struct TraitsBase
{
    const void* const* vtable;  // 00
};

TraitsBase* fl_Object_ctor(TraitsBase* self, VM& vm, const ClassInfo& info);

struct Traits : TraitsBase
{
    Traits* fl_filters_ShaderFilter_ctor(VM& vm, const ClassInfo& info);
};

// Constructor: builds the base traits from the same arguments, then installs this class's vtable.
Traits* Traits::fl_filters_ShaderFilter_ctor(VM& vm, const ClassInfo& info)
{
    fl_Object_ctor(this, vm, info);
    vtable = DAT_142f0f2f0;
    return this;
}
}   // namespace f4m_1423dc050

// @f4 0x1423dc070
// Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter> >::~UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_filters:   as3_marshalling.h:2156
namespace f4m_1423dc080 {
struct Context
{
    char field_00[0xa8];
    uint8_t skip;
};

struct Object
{
    char field_00[0x20];
    uint32_t refs;
};

struct Holder
{
    Context* context;
    void* target;
    Object* object;
};

extern void AS3_Value_AssignUnsafe(void* target, Object* object);
extern void AS3_RefCountBaseGC_ReleaseInternal(Object* object);

inline bool IsTagged(Object* object)
{
    return (reinterpret_cast<uintptr_t>(object) & 1) != 0;
}

inline void Release(Object* object)
{
    if (object && !IsTagged(object)) {
        uint32_t refs = object->refs;
        if ((refs & 0x3fffff) != 0) {
            object->refs = refs - 1;
            AS3_RefCountBaseGC_ReleaseInternal(object);
        }
    }
}

// Passes the held object to a handler, then releases the holder's reference.
void AS3_UnboxArgV0_dtor(Holder* holder)
{
    if (!holder->context->skip) {
        void* target = holder->target;
        Object* object = holder->object;
        if (object) {
            object->refs = (object->refs + 1) & 0x8fbfffff;
        }
        AS3_Value_AssignUnsafe(target, object);
        Release(object);
    }
    Object* held = holder->object;
    if (held) {
        if (IsTagged(held)) {
            holder->object = reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(held) - 1);
            return;
        }
        uint32_t refs = held->refs;
        if ((refs & 0x3fffff) != 0) {
            held->refs = refs - 1;
            AS3_RefCountBaseGC_ReleaseInternal(held);
        }
    }
}
}   // namespace f4m_1423dc080

// @f4 0x1423dc110
// Scaleform::GFx::AS3::ClassTraits::fl_filters::BevelFilter::~BevelFilter
namespace f4m_1423dc120 {
extern "C" void AS3_Traits_dtor(void* self);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct Host {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void fl_filters_BevelFilter_dtor(Host* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            AS3_Traits_dtor(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            AS3_RefCountBaseGC_ReleaseInternal(o);
        }
    }
    AS3_Traits_dtor(self);
}
}   // namespace f4m_1423dc120

// @f4 0x1423dc180
// Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter::~BevelFilter
namespace f4m_1423dc190 {
extern "C" {
    void Scaleform_RefCountImpl_Release(void* param);
    void AS3_Instance_dtor(void* param);
}

void fl_filters_BevelFilter_dtor_2(void* param)
{
    void* sub_ptr = *(void**)((uint8_t*)param + 0x40);
    if (sub_ptr != nullptr)
    {
        Scaleform_RefCountImpl_Release(sub_ptr);
    }
    AS3_Instance_dtor(param);
}
}   // namespace f4m_1423dc190

// @f4 0x1423dc1b0
// Scaleform::GFx::AS3::ClassTraits::fl_filters::BitmapFilter::~BitmapFilter
namespace f4m_1423dc1c0 {
extern "C" void AS3_Traits_dtor(void* self);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct Host {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void fl_filters_BitmapFilter_dtor(Host* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            AS3_Traits_dtor(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            AS3_RefCountBaseGC_ReleaseInternal(o);
        }
    }
    AS3_Traits_dtor(self);
}
}   // namespace f4m_1423dc1c0

// @f4 0x1423dc220
// Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter::~BitmapFilter
namespace f4m_1423dc230 {
extern "C" {
    void Scaleform_RefCountImpl_Release(void* param);
    void AS3_Instance_dtor(void* param);
}

void fl_filters_BitmapFilter_dtor_2(void* param)
{
    void* sub_ptr = *(void**)((uint8_t*)param + 0x40);
    if (sub_ptr != nullptr)
    {
        Scaleform_RefCountImpl_Release(sub_ptr);
    }
    AS3_Instance_dtor(param);
}
}   // namespace f4m_1423dc230

// @f4 0x1423dc250
// Scaleform::GFx::AS3::ClassTraits::fl_filters::BitmapFilterQuality::~BitmapFilterQuality
namespace f4m_1423dc260 {
extern "C" void AS3_Traits_dtor(void* self);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct Host {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void fl_filters_BitmapFilterQuality_dtor(Host* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            AS3_Traits_dtor(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            AS3_RefCountBaseGC_ReleaseInternal(o);
        }
    }
    AS3_Traits_dtor(self);
}
}   // namespace f4m_1423dc260

// @f4 0x1423dc2c0
// Scaleform::GFx::AS3::ClassTraits::fl_filters::BitmapFilterType::~BitmapFilterType
namespace f4m_1423dc2d0 {
// A garbage-collected script object: the low 22 bits of the word at 0x20 count its references.
struct CollectedObject {
    void AS3_RefCountBaseGC_ReleaseInternal();

    void Release()
    {
        if ((refCount & 0x3FFFFF) != 0) {
            --refCount;
            AS3_RefCountBaseGC_ReleaseInternal();
        }
    }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;
};

// A counted reference to a collected object; bit 0 of the pointer marks a reference that does not count.
struct CollectedPointer {
    void Release()
    {
        if (object) {
            if (reinterpret_cast<uintptr_t>(object) & 1) {
                object = reinterpret_cast<CollectedObject*>(reinterpret_cast<uintptr_t>(object) - 1);
            } else {
                object->Release();
            }
        }
    }

    CollectedObject* object;
};

struct ScriptInstance {
    void AS3_Traits_dtor();
    void fl_filters_BitmapFilterType_dtor();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    CollectedPointer reference;
};

// Tears the instance down: drops its reference at 0xC8, then runs the base class's teardown.
void ScriptInstance::fl_filters_BitmapFilterType_dtor()
{
    reference.Release();
    AS3_Traits_dtor();
}
}   // namespace f4m_1423dc2d0

// @f4 0x1423dc330
// Scaleform::GFx::AS3::ClassTraits::fl_filters::BlurFilter::~BlurFilter
namespace f4m_1423dc340 {
extern "C" void AS3_Traits_dtor(void* self);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct Host {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void fl_filters_BlurFilter_dtor(Host* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            AS3_Traits_dtor(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            AS3_RefCountBaseGC_ReleaseInternal(o);
        }
    }
    AS3_Traits_dtor(self);
}
}   // namespace f4m_1423dc340

// @f4 0x1423dc3a0
// Scaleform::GFx::AS3::Instances::fl_filters::BlurFilter::~BlurFilter
namespace f4m_1423dc3b0 {
extern "C" {
    void Scaleform_RefCountImpl_Release(void* param);
    void AS3_Instance_dtor(void* param);
}

void fl_filters_BlurFilter_dtor_2(void* param)
{
    void* sub_ptr = *(void**)((uint8_t*)param + 0x40);
    if (sub_ptr != nullptr)
    {
        Scaleform_RefCountImpl_Release(sub_ptr);
    }
    AS3_Instance_dtor(param);
}
}   // namespace f4m_1423dc3b0

// @f4 0x1423dc3d0
// Scaleform::GFx::AS3::ClassTraits::fl_filters::ColorMatrixFilter::~ColorMatrixFilter
namespace f4m_1423dc3e0 {
extern "C" void AS3_Traits_dtor(void* self);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct Host {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void fl_filters_ColorMatrixFilter_dtor(Host* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            AS3_Traits_dtor(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            AS3_RefCountBaseGC_ReleaseInternal(o);
        }
    }
    AS3_Traits_dtor(self);
}
}   // namespace f4m_1423dc3e0

// @f4 0x1423dc440
// Scaleform::GFx::AS3::Instances::fl_filters::ColorMatrixFilter::~ColorMatrixFilter
namespace f4m_1423dc450 {
extern "C" {
    void Scaleform_RefCountImpl_Release(void* param);
    void AS3_Instance_dtor(void* param);
}

void fl_filters_ColorMatrixFilter_dtor_2(void* param)
{
    void* sub_ptr = *(void**)((uint8_t*)param + 0x40);
    if (sub_ptr != nullptr)
    {
        Scaleform_RefCountImpl_Release(sub_ptr);
    }
    AS3_Instance_dtor(param);
}
}   // namespace f4m_1423dc450

// @f4 0x1423dc470
// Scaleform::GFx::AS3::ClassTraits::fl_filters::ConvolutionFilter::~ConvolutionFilter
namespace f4m_1423dc480 {
extern "C" void AS3_Traits_dtor(void* self);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct Host {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void fl_filters_ConvolutionFilter_dtor(Host* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            AS3_Traits_dtor(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            AS3_RefCountBaseGC_ReleaseInternal(o);
        }
    }
    AS3_Traits_dtor(self);
}
}   // namespace f4m_1423dc480

// @f4 0x1423dc4d0
// Scaleform::GFx::AS3::ClassTraits::fl_filters::DisplacementMapFilter::~DisplacementMapFilter
namespace f4m_1423dc4e0 {
extern "C" void AS3_Traits_dtor(void* self);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct Host {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void fl_filters_DisplacementMapFilter_dtor(Host* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            AS3_Traits_dtor(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            AS3_RefCountBaseGC_ReleaseInternal(o);
        }
    }
    AS3_Traits_dtor(self);
}
}   // namespace f4m_1423dc4e0

// @f4 0x1423dc540
// Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter::~DisplacementMapFilter
namespace f4m_1423dc550 {
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(void* self);
extern "C" void Scaleform_RefCountImpl_Release(void* self);
extern "C" void AS3_Instance_dtor(void* self);

struct Cls_1423dc550 {
    uint8_t unk00[0x40];
    void* ptr40;
    void* ptr48;
};

extern "C" void fl_filters_DisplacementMapFilter_dtor_2(Cls_1423dc550* self)
{
    void* p = self->ptr48;
    if (p != nullptr) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptr48 = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else {
            uint32_t v = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 0x20);
            if ((v & 0x3FFFFF) != 0) {
                v -= 1;
                *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 0x20) = v;
                AS3_RefCountBaseGC_ReleaseInternal(p);
            }
        }
    }
    if (self->ptr40 != nullptr) {
        Scaleform_RefCountImpl_Release(self->ptr40);
    }
    AS3_Instance_dtor(self);
}
}   // namespace f4m_1423dc550

// @f4 0x1423dc590
// Scaleform::GFx::AS3::ClassTraits::fl_filters::DisplacementMapFilterMode::~DisplacementMapFilterMode
namespace f4m_1423dc5a0 {
// Scaleform::GFx::AS3::ClassTraits::fl_filters::DisplacementMapFilterMode::~DisplacementMapFilterMode  // src: PDB 1.10.155

struct FilterTraits  // src: PDB 1.10.155
{
    char unused[0x20];
    unsigned int RefCount;
};

struct FilterModeTraits  // src: PDB 1.10.155
{
    char unused[0xc8];
    FilterTraits* pObject;
};

void AS3_Traits_dtor(FilterModeTraits* self);
void AS3_RefCountBaseGC_ReleaseInternal(FilterTraits* pObject);

void fl_filters_DisplacementMapFilterMode_dtor(FilterModeTraits* self)
{
    FilterTraits* pObject = self->pObject;
    if (pObject != nullptr)
    {
        if (((uintptr_t)pObject & 1) != 0)
        {
            self->pObject = (FilterTraits*)((char*)pObject - 1);
            AS3_Traits_dtor(self);
            return;
        }
        unsigned int RefCount = pObject->RefCount;
        if ((RefCount & 0x3FFFFF) != 0)
        {
            pObject->RefCount = RefCount - 1;
            AS3_RefCountBaseGC_ReleaseInternal(pObject);
        }
    }
    AS3_Traits_dtor(self);
}
}   // namespace f4m_1423dc5a0

// @f4 0x1423dc600
// Scaleform::GFx::AS3::ClassTraits::fl_filters::DropShadowFilter::~DropShadowFilter
namespace f4m_1423dc610 {
extern "C" void AS3_Traits_dtor(void* self);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct Host {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void fl_filters_DropShadowFilter_dtor(Host* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            AS3_Traits_dtor(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            AS3_RefCountBaseGC_ReleaseInternal(o);
        }
    }
    AS3_Traits_dtor(self);
}
}   // namespace f4m_1423dc610

// @f4 0x1423dc670
// Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter::~DropShadowFilter
namespace f4m_1423dc680 {
void Scaleform_RefCountImpl_Release(void* object);

class Base_FUN_14206c290
{
public:
    ~Base_FUN_14206c290() throw();
    char pad[0x40];
};

class Obj_1423dc680 : public Base_FUN_14206c290
{
public:
    void fl_filters_DropShadowFilter_dtor_2();

    void* child;   // 0x40
};

void Obj_1423dc680::fl_filters_DropShadowFilter_dtor_2()
{
    if (child)
        Scaleform_RefCountImpl_Release(child);
    this->Base_FUN_14206c290::~Base_FUN_14206c290();
}
}   // namespace f4m_1423dc680

// @f4 0x1423dc6a0
// Scaleform::GFx::AS3::ClassTraits::fl_filters::GlowFilter::~GlowFilter
namespace f4m_1423dc6b0 {
extern "C" void AS3_Traits_dtor(void* self);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct Host {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void fl_filters_GlowFilter_dtor(Host* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            AS3_Traits_dtor(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            AS3_RefCountBaseGC_ReleaseInternal(o);
        }
    }
    AS3_Traits_dtor(self);
}
}   // namespace f4m_1423dc6b0

// @f4 0x1423dc710
// Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter::~GlowFilter
namespace f4m_1423dc720 {
extern "C" {
    void Scaleform_RefCountImpl_Release(void* param);
    void AS3_Instance_dtor(void* param);
}

void fl_filters_GlowFilter_dtor_2(void* param)
{
    void* sub_ptr = *(void**)((uint8_t*)param + 0x40);
    if (sub_ptr != nullptr)
    {
        Scaleform_RefCountImpl_Release(sub_ptr);
    }
    AS3_Instance_dtor(param);
}
}   // namespace f4m_1423dc720

// @f4 0x1423dc740
// Scaleform::GFx::AS3::ClassTraits::fl_filters::GradientBevelFilter::~GradientBevelFilter
namespace f4m_1423dc750 {
extern "C" void AS3_Traits_dtor(void* self);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct Host {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void fl_filters_GradientBevelFilter_dtor(Host* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            AS3_Traits_dtor(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            AS3_RefCountBaseGC_ReleaseInternal(o);
        }
    }
    AS3_Traits_dtor(self);
}
}   // namespace f4m_1423dc750

// @f4 0x1423dc7a0
// Scaleform::GFx::AS3::ClassTraits::fl_filters::GradientGlowFilter::~GradientGlowFilter
namespace f4m_1423dc7b0 {
extern "C" void AS3_Traits_dtor(void* self);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct Host {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void fl_filters_GradientGlowFilter_dtor(Host* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            AS3_Traits_dtor(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            AS3_RefCountBaseGC_ReleaseInternal(o);
        }
    }
    AS3_Traits_dtor(self);
}
}   // namespace f4m_1423dc7b0

// @f4 0x1423dc800
// Scaleform::GFx::AS3::ClassTraits::fl_filters::ShaderFilter::~ShaderFilter
namespace f4m_1423dc810 {
extern "C" void AS3_Traits_dtor(void* self);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct Host {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void fl_filters_ShaderFilter_dtor(Host* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            AS3_Traits_dtor(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            AS3_RefCountBaseGC_ReleaseInternal(o);
        }
    }
    AS3_Traits_dtor(self);
}
}   // namespace f4m_1423dc810

// @f4 0x1423dc860
// Scaleform::Ptr<Scaleform::Render::Filter>::operator=   sf_refcount.h:462
namespace f4m_1423dc870 {
struct Object;
void Scaleform_RefCountImpl_Release(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_op_assign(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_op_assign(Object* other)
{
    if (object)
        Scaleform_RefCountImpl_Release(object);
    object = other;
    return this;
}
}   // namespace f4m_1423dc870

// @f4 0x1423dc8a0
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter>::operator=   as3_abc_type.h:201
namespace f4m_1423dc8b0 {
// src: PC_PDB_2019 0x142071220
namespace Scaleform {

template <class T>
class Pickable
{
public:
	T* GetPtr() const { return pV; }
	T* pV;
};

namespace GFx { namespace AS3 {

template <int Stat>
class RefCountBaseGC
{
public:
	void Release() const
	{
		if ((RefCount & 0x3FFFFF) == 0)
			return;
		--RefCount;
		ReleaseInternal();
	}

	char pad00[0x20];
	mutable unsigned int RefCount;

private:
	void ReleaseInternal() const;

};

namespace Instances { namespace fl {
class Array : public RefCountBaseGC<328>
{
};
} }

template <class T>
class SPtr
{
public:
	SPtr& operator=(Pickable<T> v)
	{
		if (v.GetPtr() != pObject)
		{
			if (pObject)
			{
				if ((unsigned __int64)pObject & 1)
					pObject = (T*)((unsigned __int64)pObject - 1);
				else
					pObject->Release();
			}
			pObject = v.GetPtr();
		}
		return *this;
	}

	T* pObject;
};

} } }

using namespace Scaleform;
using namespace Scaleform::GFx::AS3;

SPtr<Instances::fl::Array>* AS3_SPtr_op_assign(SPtr<Instances::fl::Array>* apThis, Pickable<Instances::fl::Array> v)
{
	return &(*apThis = v);
}
}   // namespace f4m_1423dc8b0

// @f4 0x1423dc9a0
// Scaleform::GFx::AS3::ClassTraits::fl_filters::BevelFilter::`scalar deleting destructor'
namespace f4m_1423dc9b0 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void AS3_Traits_dtor(Object* object);
void AS3_RefCountBaseGC_ReleaseInternal(Counted* counted);
extern Allocator* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* fl_filters_BevelFilter_scalar_deleting_destructor(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                AS3_RefCountBaseGC_ReleaseInternal(counted);
            }
        }
    }
    AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1423dc9b0

// @f4 0x1423dca10
// Scaleform::GFx::AS3::InstanceTraits::fl_filters::BevelFilter::`scalar deleting destructor'
namespace f4m_1423dca20 {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern ScaleformMemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy_1423dca20(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1423dca20

// @f4 0x1423dca50
// Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter::`scalar deleting destructor'
namespace f4m_1423dca60 {
extern "C" void Scaleform_RefCountImpl_Release(void* self);
extern "C" void AS3_Instance_dtor(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct Cls_1423dca60 {
    uint8_t unk00[0x40];
    void* unk40;
};

extern "C" Cls_1423dca60* fl_filters_BevelFilter_scalar_deleting_destructor_2(Cls_1423dca60* self, uint32_t flags)
{
    if (self->unk40 != nullptr) {
        Scaleform_RefCountImpl_Release(self->unk40);
    }
    AS3_Instance_dtor(self);
    if ((flags & 1) != 0) {
        void** vtable = *reinterpret_cast<void***>(Scaleform_Memory_pGlobalHeap);
        typedef void (*FreeFunc)(void*, void*);
        FreeFunc func = reinterpret_cast<FreeFunc>(vtable[0x60 / 8]);
        func(Scaleform_Memory_pGlobalHeap, self);
    }
    return self;
}
}   // namespace f4m_1423dca60

// @f4 0x1423dcaa0
// Scaleform::GFx::AS3::ClassTraits::fl_filters::BitmapFilter::`scalar deleting destructor'
namespace f4m_1423dcab0 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void AS3_Traits_dtor(Object* object);
void AS3_RefCountBaseGC_ReleaseInternal(Counted* counted);
extern Allocator* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* fl_filters_BitmapFilter_scalar_deleting_destructor(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                AS3_RefCountBaseGC_ReleaseInternal(counted);
            }
        }
    }
    AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1423dcab0

// @f4 0x1423dcb10
// Scaleform::GFx::AS3::InstanceTraits::fl_filters::BitmapFilter::`scalar deleting destructor'
namespace f4m_1423dcb20 {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern ScaleformMemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy_1423dcb20(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1423dcb20

// @f4 0x1423dcb50
// Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter::`scalar deleting destructor'
namespace f4m_1423dcb60 {
extern "C" void Scaleform_RefCountImpl_Release(void* self);
extern "C" void AS3_Instance_dtor(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct Cls_1423dca60 {
    uint8_t unk00[0x40];
    void* unk40;
};

extern "C" Cls_1423dca60* fl_filters_BitmapFilter_scalar_deleting_destructor_2(Cls_1423dca60* self, uint32_t flags)
{
    if (self->unk40 != nullptr) {
        Scaleform_RefCountImpl_Release(self->unk40);
    }
    AS3_Instance_dtor(self);
    if ((flags & 1) != 0) {
        void** vtable = *reinterpret_cast<void***>(Scaleform_Memory_pGlobalHeap);
        typedef void (*FreeFunc)(void*, void*);
        FreeFunc func = reinterpret_cast<FreeFunc>(vtable[0x60 / 8]);
        func(Scaleform_Memory_pGlobalHeap, self);
    }
    return self;
}
}   // namespace f4m_1423dcb60

// @f4 0x1423dcba0
// Scaleform::GFx::AS3::ClassTraits::fl_filters::BitmapFilterQuality::`scalar deleting destructor'
namespace f4m_1423dcbb0 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void AS3_Traits_dtor(Object* object);
void AS3_RefCountBaseGC_ReleaseInternal(Counted* counted);
extern Allocator* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* fl_filters_BitmapFilterQuality_scalar_deleting_destructor(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                AS3_RefCountBaseGC_ReleaseInternal(counted);
            }
        }
    }
    AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1423dcbb0

// @f4 0x1423dcc10
// Scaleform::GFx::AS3::Classes::fl_filters::BitmapFilterQuality::`scalar deleting destructor'
namespace f4m_1423dcc20 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void* apThis);

void* fl_filters_BitmapFilterQuality_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423dcc20

// @f4 0x1423dcc50
// Scaleform::GFx::AS3::ClassTraits::fl_filters::BitmapFilterType::`scalar deleting destructor'
namespace f4m_1423dcc60 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void AS3_Traits_dtor(Object* object);
void AS3_RefCountBaseGC_ReleaseInternal(Counted* counted);
extern Allocator* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* fl_filters_BitmapFilterType_scalar_deleting_destructor(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                AS3_RefCountBaseGC_ReleaseInternal(counted);
            }
        }
    }
    AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1423dcc60

// @f4 0x1423dccc0
// Scaleform::GFx::AS3::Classes::fl_filters::BitmapFilterType::`scalar deleting destructor'
namespace f4m_1423dccd0 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void* apThis);

void* fl_filters_BitmapFilterType_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423dccd0

// @f4 0x1423dcd00
// Scaleform::GFx::AS3::ClassTraits::fl_filters::BlurFilter::`scalar deleting destructor'
namespace f4m_1423dcd10 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void AS3_Traits_dtor(Object* object);
void AS3_RefCountBaseGC_ReleaseInternal(Counted* counted);
extern Allocator* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* fl_filters_BlurFilter_scalar_deleting_destructor(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                AS3_RefCountBaseGC_ReleaseInternal(counted);
            }
        }
    }
    AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1423dcd10

// @f4 0x1423dcd70
// Scaleform::GFx::AS3::InstanceTraits::fl_filters::BlurFilter::`scalar deleting destructor'
namespace f4m_1423dcd80 {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern ScaleformMemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy_1423dcd80(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1423dcd80

// @f4 0x1423dcdb0
// Scaleform::GFx::AS3::Instances::fl_filters::BlurFilter::`scalar deleting destructor'
namespace f4m_1423dcdc0 {
class ObjectHeap
{
public:
    virtual ~ObjectHeap();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Free(void* object);  // 0C
};
extern ObjectHeap* Scaleform_Memory_pGlobalHeap;

struct SharedData;
void Scaleform_RefCountImpl_Release(SharedData* data);

struct HeapObject;
void AS3_Instance_dtor(HeapObject* object);

struct HeapObject
{
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    SharedData* data;  // 40

    HeapObject* fl_filters_BlurFilter_scalar_deleting_destructor_2(uint32_t flags);
};

HeapObject* HeapObject::fl_filters_BlurFilter_scalar_deleting_destructor_2(uint32_t flags)
{
    if (data)
        Scaleform_RefCountImpl_Release(data);
    AS3_Instance_dtor(this);
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);
    return this;
}
}   // namespace f4m_1423dcdc0

// @f4 0x1423dce00
// Scaleform::GFx::AS3::ClassTraits::fl_filters::ColorMatrixFilter::`scalar deleting destructor'
namespace f4m_1423dce10 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void AS3_Traits_dtor(Object* object);
void AS3_RefCountBaseGC_ReleaseInternal(Counted* counted);
extern Allocator* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* fl_filters_ColorMatrixFilter_scalar_deleting_destructor(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                AS3_RefCountBaseGC_ReleaseInternal(counted);
            }
        }
    }
    AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1423dce10

// @f4 0x1423dce70
// Scaleform::GFx::AS3::InstanceTraits::fl_filters::ColorMatrixFilter::`scalar deleting destructor'
namespace f4m_1423dce80 {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern ScaleformMemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy_1423dce80(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1423dce80

// @f4 0x1423dceb0
// Scaleform::GFx::AS3::Instances::fl_filters::ColorMatrixFilter::`scalar deleting destructor'
namespace f4m_1423dcec0 {
// Forward declarations for Scaleform types (not in shared headers)

struct Scaleform__Render__Filter; // src: PDB 1.10.155

struct Scaleform__GFx__AS3__Instance // src: PDB 1.10.155
{
    // Instance base — destructor at AS3_Instance_dtor
};

void AS3_Instance_dtor(Scaleform__GFx__AS3__Instance* pInstance); // src: PDB 1.10.155
void Scaleform_RefCountImpl_Release(Scaleform__Render__Filter* pFilter); // src: PDB 1.10.155

struct Scaleform__GFx__AS3__Instances__fl_filters__ColorMatrixFilter // src: PDB 1.10.155
    : Scaleform__GFx__AS3__Instance
{
    char        pad_00[0x40];
    Scaleform__Render__Filter* pObject; // offset 0x40
};

struct Scaleform__Memory__GlobalHeap // src: PDB 1.10.155
{
    __int64* vtable;
};
extern Scaleform__Memory__GlobalHeap* Scaleform_Memory_pGlobalHeap;

// Scaleform::GFx::AS3::Instances::fl_filters::ColorMatrixFilter::`scalar deleting destructor' // src: PDB 1.10.155
Scaleform__GFx__AS3__Instances__fl_filters__ColorMatrixFilter* fl_filters_ColorMatrixFilter_scalar_deleting_destructor_2(
    Scaleform__GFx__AS3__Instances__fl_filters__ColorMatrixFilter* pThis, int a2)
{
    Scaleform__Render__Filter* pObject = pThis->pObject;
    if (pObject != nullptr)
        Scaleform_RefCountImpl_Release(pObject);
    AS3_Instance_dtor(pThis);
    if ((a2 & 1) != 0)
    {
        Scaleform__Memory__GlobalHeap* pHeap = Scaleform_Memory_pGlobalHeap;
        void (*pFree)(Scaleform__Memory__GlobalHeap*, void*) =
            (void (*)(Scaleform__Memory__GlobalHeap*, void*))pHeap->vtable[0x60 / 8];
        pFree(pHeap, pThis);
    }
    return pThis;
}
}   // namespace f4m_1423dcec0

// @f4 0x1423dcf00
// Scaleform::GFx::AS3::ClassTraits::fl_filters::ConvolutionFilter::`scalar deleting destructor'
namespace f4m_1423dcf10 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void AS3_Traits_dtor(Object* object);
void AS3_RefCountBaseGC_ReleaseInternal(Counted* counted);
extern Allocator* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* fl_filters_ConvolutionFilter_scalar_deleting_destructor(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                AS3_RefCountBaseGC_ReleaseInternal(counted);
            }
        }
    }
    AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1423dcf10

// @f4 0x1423dcf70
// Scaleform::GFx::AS3::ClassTraits::fl_filters::DisplacementMapFilter::`scalar deleting destructor'
namespace f4m_1423dcf80 {
struct GcObject
{
    void* dispatch;
    uintptr_t collectorAndFlags;
    GcObject* next;
    GcObject* previous;
    uint32_t referenceState;
};

void AS3_RefCountBaseGC_ReleaseInternal(GcObject* object);

struct GcPointer
{
    uintptr_t taggedObject;

    void Release()
    {
        const uintptr_t value = taggedObject;
        if (value)
        {
            if (value & 1)
            {
                taggedObject = value - 1;
            }
            else
            {
                GcObject* object = reinterpret_cast<GcObject*>(value);
                const uint32_t state = object->referenceState;
                if (state & 0x3fffff)
                {
                    object->referenceState = state - 1;
                    AS3_RefCountBaseGC_ReleaseInternal(object);
                }
            }
        }
    }
};

struct ScaleformHeap
{
    const void* const* dispatch;
    void Free(void* memory)
    {
        enum { FreeSlot = 12 };
        typedef void (*FreeFunction)(ScaleformHeap*, void*);
        reinterpret_cast<FreeFunction>(dispatch[FreeSlot])(this, memory);
    }
};

struct ScriptObject
{
    std::aligned_storage<0xb8, 8>::type objectState;
};

extern ScaleformHeap* Scaleform_Memory_pGlobalHeap;
void AS3_Traits_dtor(ScriptObject* object);

struct LinkedScriptObject : ScriptObject
{
    std::aligned_storage<0x10, 8>::type linkState;
    GcPointer linkedObject;
    LinkedScriptObject* fl_filters_DisplacementMapFilter_scalar_deleting_destructor(uint32_t destroyFlags);
};

LinkedScriptObject* LinkedScriptObject::fl_filters_DisplacementMapFilter_scalar_deleting_destructor(uint32_t destroyFlags)
{
    linkedObject.Release();
    AS3_Traits_dtor(this);
    if (destroyFlags & 1)
    {
        Scaleform_Memory_pGlobalHeap->Free(this);
    }
    return this;
}
}   // namespace f4m_1423dcf80

// @f4 0x1423dcfe0
// Scaleform::GFx::AS3::InstanceTraits::fl_filters::DisplacementMapFilter::`scalar deleting destructor'
namespace f4m_1423dcff0 {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern ScaleformMemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy_1423dcff0(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1423dcff0

// @f4 0x1423dd020
// Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter::`scalar deleting destructor'
namespace f4m_1423dd030 {
uint64_t AS3_Instance_dtor(uint64_t);
class DispatchInterface1423dd030_64 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
uint64_t Scaleform_RefCountImpl_Release(uint64_t);
uint64_t AS3_RefCountBaseGC_ReleaseInternal(uint64_t);

extern uint64_t Scaleform_Memory_pGlobalHeap;

uint64_t fl_filters_DisplacementMapFilter_scalar_deleting_destructor_2(uint64_t arg1, uint32_t arg2)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x48);
    if (!(value131 == 0)) {
        if (!((static_cast<uint8_t>(value131) & 1) == 0)) {
            *reinterpret_cast<uint64_t*>(arg1 + 0x48) = value131 - 0x1;
        } else {
            const uint32_t value391 = *reinterpret_cast<const uint32_t*>(value131 + 0x20);
            if (!((value391 & 0x3fffff) == 0)) {
                *reinterpret_cast<uint32_t*>(value131 + 0x20) = (value391 - 1);
                AS3_RefCountBaseGC_ReleaseInternal(value131);
            }
        }
    }
    const uint64_t value591 = *reinterpret_cast<const uint64_t*>(arg1 + 0x40);
    if (!(value591 == 0)) {
        Scaleform_RefCountImpl_Release(value591);
    }
    AS3_Instance_dtor(arg1);
    if (!((static_cast<uint8_t>(arg2) & 1) == 0)) {
        const uint64_t value871 = Scaleform_Memory_pGlobalHeap;
        const uint64_t value971 = *reinterpret_cast<const uint64_t*>(value871);
        reinterpret_cast<DispatchInterface1423dd030_64*>(value871)->Invoke(arg1);
    }
    return arg1;
}
}   // namespace f4m_1423dd030

// @f4 0x1423dd0a0
// Scaleform::GFx::AS3::ClassTraits::fl_filters::DisplacementMapFilterMode::`scalar deleting destructor'
namespace f4m_1423dd0b0 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void AS3_Traits_dtor(Object* object);
void AS3_RefCountBaseGC_ReleaseInternal(Counted* counted);
extern Allocator* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* fl_filters_DisplacementMapFilterMode_scalar_deleting_destructor(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                AS3_RefCountBaseGC_ReleaseInternal(counted);
            }
        }
    }
    AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1423dd0b0

// @f4 0x1423dd110
// Scaleform::GFx::AS3::Classes::fl_filters::DisplacementMapFilterMode::`scalar deleting destructor'
namespace f4m_1423dd120 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void AS3_Class_dtor(void* apThis);

void* fl_filters_DisplacementMapFilterMode_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423dd120

// @f4 0x1423dd150
// Scaleform::GFx::AS3::ClassTraits::fl_filters::DropShadowFilter::`scalar deleting destructor'
namespace f4m_1423dd160 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void AS3_Traits_dtor(Object* object);
void AS3_RefCountBaseGC_ReleaseInternal(Counted* counted);
extern Allocator* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* fl_filters_DropShadowFilter_scalar_deleting_destructor(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                AS3_RefCountBaseGC_ReleaseInternal(counted);
            }
        }
    }
    AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1423dd160

// @f4 0x1423dd1c0
// Scaleform::GFx::AS3::InstanceTraits::fl_filters::DropShadowFilter::`scalar deleting destructor'
namespace f4m_1423dd1d0 {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern ScaleformMemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy_1423dd1d0(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1423dd1d0

// @f4 0x1423dd200
// Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter::`scalar deleting destructor'
namespace f4m_1423dd210 {
struct Attachment;
struct Object;

struct Allocator
{
    virtual void Destroy();
    virtual void Initialize();
    virtual void Shutdown();
    virtual void* Allocate(size_t bytes);
    virtual void* AllocateAligned(size_t bytes, size_t alignment);
    virtual void* Reallocate(void* memory, size_t bytes);
    virtual void FreeAligned(void* memory);
    virtual size_t AllocationSize(const void* memory);
    virtual void Collect();
    virtual void Lock();
    virtual void Unlock();
    virtual void Report();
    virtual void Free(void* memory);
};

extern Allocator* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImpl_Release(Attachment* attachment);
void AS3_Instance_dtor(Object* object);

Object* fl_filters_DropShadowFilter_scalar_deleting_destructor_2(Object* object, uint32_t flags)
{
    const size_t attachmentOffset = 0x40;
    Attachment* attachment = *reinterpret_cast<Attachment**>(
        reinterpret_cast<unsigned char*>(object) + attachmentOffset);
    if (attachment)
        Scaleform_RefCountImpl_Release(attachment);
    AS3_Instance_dtor(object);
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1423dd210

// @f4 0x1423dd250
// Scaleform::GFx::AS3::ClassTraits::fl_filters::GlowFilter::`scalar deleting destructor'
namespace f4m_1423dd260 {
// fl_filters_GlowFilter_scalar_deleting_destructor: releases a tagged reference held by an owner and notifies the tracking manager.

void AS3_Traits_dtor(void* self);
void AS3_RefCountBaseGC_ReleaseInternal(void* ref);

// Object whose intrusive reference count lives at offset 0x20.
struct RefCounted {
    uint32_t unk00, unk04, unk08, unk0c;
    uint32_t unk10, unk14, unk18, unk1c;
    uint32_t refCount; // +0x20
};

// Manager notified when a reference is dropped; the notification is virtual slot 0x60.
class RefManager {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void NotifyDropped(void* owner); // +0x60
};

extern RefManager* Scaleform_Memory_pGlobalHeap;

struct Owner {
    uint64_t unk00, unk08, unk10, unk18;
    uint64_t unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    uint64_t unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98;
    uint64_t unka0, unka8, unkb0, unkb8;
    uint64_t unkc0;
    RefCounted* ref; // +0xc8
};

Owner* fl_filters_GlowFilter_scalar_deleting_destructor(Owner* self, int notify) {
    RefCounted* ref = self->ref;
    if (ref) {
        if ((uintptr_t)ref & 1) {
            self->ref = (RefCounted*)((uintptr_t)ref - 1);
        } else if (ref->refCount & 0x3fffff) {
            --ref->refCount;
            AS3_RefCountBaseGC_ReleaseInternal(ref);
        }
    }
    AS3_Traits_dtor(self);
    if (notify & 1)
        Scaleform_Memory_pGlobalHeap->NotifyDropped(self);
    return self;
}
}   // namespace f4m_1423dd260

// @f4 0x1423dd2c0
// Scaleform::GFx::AS3::InstanceTraits::fl_filters::GlowFilter::`scalar deleting destructor'
namespace f4m_1423dd2d0 {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern ScaleformMemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy_1423dd2d0(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1423dd2d0

// @f4 0x1423dd300
// Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter::`scalar deleting destructor'
namespace f4m_1423dd310 {
void Scaleform_RefCountImpl_Release(void* object);

class Allocator_1423dd310
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void* memory);
};

extern Allocator_1423dd310* Scaleform_Memory_pGlobalHeap;

class Base_FUN_14206c290
{
public:
    ~Base_FUN_14206c290() throw();
    char pad[0x40];
};

class Obj_1423dd310 : public Base_FUN_14206c290
{
public:
    static void operator delete(void* memory)
    {
        Scaleform_Memory_pGlobalHeap->Free(memory);
    }

    void* fl_filters_GlowFilter_scalar_deleting_destructor_2(uint32_t flags);

    void* child;   // 0x40
};

void* Obj_1423dd310::fl_filters_GlowFilter_scalar_deleting_destructor_2(uint32_t flags)
{
    if (child)
        Scaleform_RefCountImpl_Release(child);
    this->Base_FUN_14206c290::~Base_FUN_14206c290();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1423dd310

// @f4 0x1423dd350
// Scaleform::GFx::AS3::ClassTraits::fl_filters::GradientBevelFilter::`scalar deleting destructor'
namespace f4m_1423dd360 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void AS3_Traits_dtor(Object* object);
void AS3_RefCountBaseGC_ReleaseInternal(Counted* counted);
extern Allocator* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* fl_filters_GradientBevelFilter_scalar_deleting_destructor(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                AS3_RefCountBaseGC_ReleaseInternal(counted);
            }
        }
    }
    AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1423dd360

// @f4 0x1423dd3c0
// Scaleform::GFx::AS3::ClassTraits::fl_filters::GradientGlowFilter::`scalar deleting destructor'
namespace f4m_1423dd3d0 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void AS3_Traits_dtor(Object* object);
void AS3_RefCountBaseGC_ReleaseInternal(Counted* counted);
extern Allocator* Scaleform_Memory_pGlobalHeap;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* fl_filters_GradientGlowFilter_scalar_deleting_destructor(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                AS3_RefCountBaseGC_ReleaseInternal(counted);
            }
        }
    }
    AS3_Traits_dtor(object);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1423dd3d0

// @f4 0x1423dd430
// Scaleform::GFx::AS3::ClassTraits::fl_filters::ShaderFilter::`scalar deleting destructor'
namespace f4m_1423dd440 {
// Scaleform AS3 reference-counted object; a stored pointer with bit 0 set is a weak
// (non-owning) reference and is released by clearing that bit.  // src: PDB 1.10.155
struct InstanceTraits
{
    void** vfTable;
    void* pRCC;
    InstanceTraits* pNext;
    InstanceTraits* pPrev;
    unsigned int RefCount;
};

// Class-traits object: its payload holds the instance traits at 0xc8.  // src: PDB 1.10.155
struct ClassTraits
{
    unsigned char traitsData[0xc8];
    InstanceTraits* ITraits;
};

// Scaleform memory heap; Free is virtual slot 12 (offset 0x60).  // src: PDB 1.10.155
class MemoryHeap
{
public:
    virtual void Destroy() = 0;
    virtual void CreateArena(unsigned __int64 arena, void* allocator) = 0;
    virtual void DestroyArena(unsigned __int64 arena) = 0;
    virtual bool ArenaIsEmpty(unsigned __int64 arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const void* desc) = 0;
    virtual void SetLimitHandler(void* handler) = 0;
    virtual void SetLimit(unsigned __int64 limit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(unsigned __int64 size, unsigned __int64 align, const void* info) = 0;
    virtual void* AllocNoAlign(unsigned __int64 size, const void* info) = 0;
    virtual void* Realloc(void* pMem, unsigned __int64 size) = 0;
    virtual void Free(void* pMem) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;  // src: PDB 1.10.155 pGlobalHeap

void AS3_Traits_dtor(ClassTraits* self);      // src: PDB 1.10.155 Traits::~Traits
void AS3_RefCountBaseGC_ReleaseInternal(InstanceTraits* self);   // src: PDB 1.10.155 ReleaseInternal

// Scalar deleting destructor of the ShaderFilter class traits.  // src: PDB 1.10.155
void* fl_filters_ShaderFilter_scalar_deleting_destructor(ClassTraits* self, int flags)
{
    InstanceTraits* itraits = self->ITraits;

    if (itraits != nullptr)
    {
        if (((unsigned __int64)itraits & 1) != 0)
        {
            self->ITraits = (InstanceTraits*)((char*)itraits - 1);
        }
        else
        {
            unsigned int refCount = itraits->RefCount;

            if ((refCount & 0x3FFFFF) != 0)
            {
                itraits->RefCount = refCount - 1;
                AS3_RefCountBaseGC_ReleaseInternal(itraits);
            }
        }
    }
    AS3_Traits_dtor(self);
    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(self);
    return self;
}
}   // namespace f4m_1423dd440

// @f4 0x1423dda60
// Scaleform::GFx::AS3::Instances::fl_filters::ColorMatrixFilter::AS3Constructor   as3_obj_filters_colormatrixfilter.cpp:128
namespace f4m_1423dda70 {
struct ArrayTraits
{
    std::aligned_storage<0x70, 8>::type traitState;
    uint64_t attributes;
    uint32_t type;
};

struct ScriptArray
{
    std::aligned_storage<0x28, 8>::type objectState;
    const ArrayTraits* traits;
};

struct ScriptValue
{
    uint32_t flags;
    void* reference;
    ScriptArray* object;
    uint64_t extra;
};

struct ColorMatrixFilter;

void fl_filters_ColorMatrixFilter_matrixSet(ColorMatrixFilter* filter, ScriptValue* result, ScriptArray* entries);
void AS3_Value_ReleaseWeakRef(ScriptValue* value);
void AS3_Value_ReleaseInternal(ScriptValue* value);

void fl_filters_ColorMatrixFilter_AS3Constructor(ColorMatrixFilter* filter, uint32_t argumentCount, const ScriptValue* arguments)
{
    if (!argumentCount)
        return;
    const uint32_t type = arguments->flags & 0x1f;
    if (type < 12 || type > 15)
        return;

    ScriptArray* entries = arguments->object;
    if (!entries || entries->traits->type != 7)
        return;

    const uint8_t attributes = static_cast<uint8_t>(entries->traits->attributes);
    if ((static_cast<uint8_t>(~(attributes >> 5)) & 1) == 0)
        return;

    ScriptValue result;
    result.flags = 0;
    result.reference = 0;
    fl_filters_ColorMatrixFilter_matrixSet(filter, &result, entries);

    const uint32_t flags = result.flags;
    if (static_cast<int32_t>(flags & 0x1f) > 9)
    {
        if ((flags & 0x200) ? true : false)
            AS3_Value_ReleaseWeakRef(&result);
        else
            AS3_Value_ReleaseInternal(&result);
    }
}
}   // namespace f4m_1423dda70

// @f4 0x1423dde80
// Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter::AS3Constructor   as3_obj_filters_dropshadowfilter.cpp:282
#pragma push_macro("SF_DEGTORAD")
#pragma push_macro("SF_MATH_PI")
namespace f4m_1423dde90 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/Filters/AS3_Obj_Filters_DropShadowFilter.cpp (AS3Constructor and the
//      inline setters it calls), Src/GFx/AS3/AS3_Value.h, Src/Render/Render_Filters.h, Render_FilterParams.h,
//      Render_Color.h (reduced to what this one function needs)
// src: Kernel/SF_Alg.h (Min, Max, Clamp), Kernel/SF_Math.h (SF_MATH_PI, SF_DEGTORAD), Render/Render_Twips.h
//      (PixelsToTwips), Render/Render_Types2D.h (Point)
// src: PC_PDB_2019 0x1423dde90 (unit AS3_Obj_Filters_All.obj). The game's build is older than 4.3.28: the line map
//      shows ten argument conversions and no argc >= 12 check, hide is never read from argv, and the listing shows
//      the mode setters only OR their flag in (no clearing), so hideObjectSet(result, false) emits no code (line 311).
extern "C" float __cdecl cosf(float);
extern "C" float __cdecl sinf(float);

namespace Scaleform {
typedef unsigned char       UByte;
typedef long                SInt32;
typedef unsigned long       UInt32;
typedef double              Double;
}

namespace Scaleform { namespace Alg {

template <typename T> inline const T Min(const T a, const T b)
    { return (a < b) ? a : b; }

template <typename T> inline const T Max(const T a, const T b)
    { return (b < a) ? a : b; }

template <typename T> inline const T Clamp(const T v, const T minVal, const T maxVal)
    { return Max<T>(minVal, Min<T>(v, maxVal)); }

}}

namespace Scaleform { namespace Render {

template <typename T> T PixelsToTwips(T x) { return T((x) * T(20.)); }

struct Rgb32
{
    UByte Blue;
    UByte Green;
    UByte Red;
    UByte Alpha;
};

class Color
{
public:
    union
    {
        Rgb32   Channels;
        UInt32  Raw;
    };

    inline UByte GetAlpha() const               { return Channels.Alpha; }
    inline void  SetAlpha(UByte a)              { Channels.Alpha = a; }
    inline void  SetColor(UInt32 raw, UByte a8) { Raw = raw; SetAlpha(a8); }
};

template <class T>
class Point
{
public:
    T   x;
    T   y;

    inline Point(T x2, T y2)           { SetPoint(x2,y2); }
    inline Point(const Point<T> &pt)   { SetPoint(pt); }

    inline void SetPoint(T x2, T y2)           { x=x2; y=y2; }
    inline void SetPoint(const Point<T> &pt)   { SetPoint(pt.x, pt.y); }

    inline const Point<T>& operator = (const Point<T> &pt) { SetPoint(pt); return *this; }
};

typedef Point<float> PointF;

struct BlurFilterParams
{
    enum ModeConstants
    {
        Mode_Knockout       = 0x10,
        Mode_Inner          = 0x20,
        Mode_HideObject     = 0x40
    };

    unsigned            Mode;
    unsigned            Passes;
    float               BlurX, BlurY;
    PointF              Offset;
    float               Strength;
    Color               Colors[2];

    static PointF CalcOffsetByAngleDistance(float angle, float distance)
    {
        return PointF(cosf(angle) * distance, sinf(angle) * distance);
    }
};

class Filter
{
public:
    virtual ~Filter();
protected:
    int         RefCount;
    int         Type;
    bool        Frozen;
};

class BlurFilterImpl : public Filter
{
public:
    BlurFilterParams& GetParams()   { return Params; }
    float   GetDistance() const     { return Distance; }
    float   GetAngle() const        { return Angle; }

    void  SetAngleDistance(float angle, float distance)
    {
        Angle = angle;
        Distance = distance;
        Params.Offset = BlurFilterParams::CalcOffsetByAngleDistance(angle, distance);
    }

protected:
    BlurFilterParams Params;
    float            Distance, Angle;
};

class ShadowFilter : public BlurFilterImpl
{
};

}}

#define SF_MATH_PI                     (double(3.14159265358979323846))
#define SF_DEGTORAD(d)                 (double(d)*(SF_MATH_PI)/(double(180.0)))

namespace Scaleform { namespace GFx { namespace AS3
{
class WeakProxy;

class CheckResult
{
public:
    CheckResult(bool r)
        : Result(r)
    {
    }
    CheckResult(const CheckResult& other)
        : Result(other.Result)
    {
    }
    ~CheckResult()
    {
    }

public:
    operator bool() const
    {
        return Result;
    }
    bool operator !() const
    {
        return !Result;
    }
private:
    bool Result;
};

class Value
{
public:
    typedef Double Number;
    enum KindType
    {
        kUndefined = 0,
        kBoolean,
        kInt,
        kUInt,
        kNumber,
        kThunk,
        kMethodInd,
        kVTableInd,
        kInstanceTraits,
        kClassTraits,
        kString
    };
    enum { kindMask = 0x1F, weakRefMask = 0x200 };

    Value() : Flags(kUndefined)
    {
    }
    ~Value()
    {
        Release();
    }

    KindType GetKind() const
    {
        return static_cast<KindType>(Flags & kindMask);
    }
    bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }

    CheckResult Convert2Number(Number& result) const;
    CheckResult Convert2UInt32(UInt32& result) const;
    CheckResult Convert2Int32(SInt32& result) const;
    bool Convert2Boolean() const;

    static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }

private:
    void ReleaseInternal();
    void ReleaseWeakRef();

    void Release()
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }

    union Extra
    {
        Extra() : pWeakProxy(0) {}
        WeakProxy* pWeakProxy;
    };

    UInt32  Flags;
    Extra   Bonus;
    void*   value_1;
    void*   value_2;
};

namespace Instances { namespace fl_filters
{
    class BitmapFilter
    {
    protected:
        virtual void AS3Constructor(unsigned argc, const Value* argv);
        char            Instance_pad[0x38];
        Render::Filter* FilterData;     // Ptr<Render::Filter>
    };

    class DropShadowFilter : public BitmapFilter
    {
    protected:
        virtual void AS3Constructor(unsigned argc, const Value* argv);
        Render::ShadowFilter* GetShadowFilterData() const
        {
            return static_cast<Render::ShadowFilter*>(FilterData);
        }
    public:
        void alphaSet(const Value& result, Value::Number value)
        {
            GetShadowFilterData()->GetParams().Colors[0].SetAlpha((UByte)(value * 255));
        }
        void angleSet(const Value& result, Value::Number value)
        {
            GetShadowFilterData()->SetAngleDistance((float)SF_DEGTORAD((float)value), GetShadowFilterData()->GetDistance());
        }
        void blurXSet(const Value& result, Value::Number value)
        {
            GetShadowFilterData()->GetParams().BlurX = Render::PixelsToTwips((float)value);
        }
        void blurYSet(const Value& result, Value::Number value)
        {
            GetShadowFilterData()->GetParams().BlurY = Render::PixelsToTwips((float)value);
        }
        void colorSet(const Value& result, UInt32 value)
        {
            Render::Color& c = GetShadowFilterData()->GetParams().Colors[0];
            c.SetColor(value, c.GetAlpha());
        }
        void distanceSet(const Value& result, Value::Number value)
        {
            GetShadowFilterData()->SetAngleDistance(GetShadowFilterData()->GetAngle(), Render::PixelsToTwips((float)value));
        }
        void hideObjectSet(const Value& result, bool value)
        {
            unsigned& mode = GetShadowFilterData()->GetParams().Mode;
            mode |= (value ? Render::BlurFilterParams::Mode_HideObject : 0);
        }
        void innerSet(const Value& result, bool value)
        {
            unsigned& mode = GetShadowFilterData()->GetParams().Mode;
            mode |= (value ? Render::BlurFilterParams::Mode_Inner : 0);
        }
        void knockoutSet(const Value& result, bool value)
        {
            unsigned& mode = GetShadowFilterData()->GetParams().Mode;
            mode |= (value ? Render::BlurFilterParams::Mode_Knockout : 0);
        }
        void qualitySet(const Value& result, SInt32 value)
        {
            GetShadowFilterData()->GetParams().Passes = Alg::Clamp<unsigned>(value, 0, 15);
        }
        void strengthSet(const Value& result, Value::Number value)
        {
            GetShadowFilterData()->GetParams().Strength = (float)value;
        }
    };

    void DropShadowFilter::AS3Constructor(unsigned argc, const Value* argv)
    {
        Value::Number dist(4), angl(45);
        UInt32 color(0);
        Value::Number alpha(1), blurX(4), blurY(4), stren(1);
        SInt32 qual(1);
        bool inner(false), knock(false), hide(false);

        if ( argc >= 1 && !argv[0].Convert2Number(dist)) return;
        if ( argc >= 2 && !argv[1].Convert2Number(angl)) return;
        if ( argc >= 3 && !argv[2].Convert2UInt32(color)) return;
        if ( argc >= 4 && !argv[3].Convert2Number(alpha)) return;
        if ( argc >= 5 && !argv[4].Convert2Number(blurX)) return;
        if ( argc >= 6 && !argv[5].Convert2Number(blurY)) return;
        if ( argc >= 7 && !argv[6].Convert2Number(stren)) return;
        if ( argc >= 8 && !argv[7].Convert2Int32(qual)) return;
        if ( argc >= 9 ) inner = argv[8].Convert2Boolean();
        if ( argc >= 10 ) knock = argv[9].Convert2Boolean();

        Value result;
        distanceSet(result, dist);
        angleSet(result, angl);
        colorSet(result, color);
        alphaSet(result, alpha);
        blurXSet(result, blurX);
        blurYSet(result, blurY);
        strengthSet(result, stren);
        qualitySet(result, qual);
        innerSet(result, inner);
        knockoutSet(result, knock);
        hideObjectSet(result, hide);
    }
}}
}}}
}   // namespace f4m_1423dde90
#pragma pop_macro("SF_DEGTORAD")
#pragma pop_macro("SF_MATH_PI")

// @f4 0x1423de1e0
// Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter::AS3Constructor   as3_obj_filters_glowfilter.cpp:224
namespace f4m_1423de1f0 {
namespace Scaleform
{
    typedef size_t UPInt;

    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        int RefCount;
    };

    template <class C, int Stat>
    class RefCountBase : public RefCountImplCore
    {
    };

    template <class C>
    class Ptr
    {
    public:
        C* GetPtr() const { return pObject; }

        C* pObject;
    };

    template <class T>
    inline T PixelsToTwips(T x) { return x * T(20); }

    namespace Alg
    {
        template <class T>
        inline const T Min(const T a, const T b) { return (a < b) ? a : b; }
    }

    namespace Render
    {
        template <class T>
        class Point
        {
        public:
            T x;
            T y;
        };

        class Color
        {
        public:
            struct Rgb32
            {
                unsigned char Blue;
                unsigned char Green;
                unsigned char Red;
                unsigned char Alpha;
            };

            unsigned char GetAlpha() const { return Channels.Alpha; }
            void SetAlpha(unsigned char a) { Channels.Alpha = a; }
            void SetColor(unsigned long raw, unsigned char alpha)
            {
                Raw = raw;
                Channels.Alpha = alpha;
            }

            union
            {
                Rgb32 Channels;
                unsigned long Raw;
            };
        };

        enum FilterType
        {
            Filter_None
        };

        enum BlurFilterModeFlags
        {
            BlurFilterParams_Knockout = 0x10,
            BlurFilterParams_Inner = 0x20
        };

        struct BlurFilterParams
        {
            unsigned int Mode;
            unsigned int Passes;
            float BlurX;
            float BlurY;
            Point<float> Offset;
            float Strength;
            Color Colors[2];
        };

        class Filter : public RefCountBase<Filter, 2>
        {
        public:
            FilterType Type;
            bool Frozen;
        };

        class BlurFilterImpl : public Filter
        {
        public:
            BlurFilterParams& GetParams() { return Params; }

            BlurFilterParams Params;
            float unk3c;
            float unk40;
        };

        class GlowFilter : public BlurFilterImpl
        {
        };
    }
    class MemoryHeap;

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pNextAlloc;
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        class ASString
        {
        public:
            explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };

        class ASStringManager
        {
        public:
            ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, unsigned long stringFlags);
            ASString CreateConstString(const char* pstr, UPInt length, unsigned long stringFlags = 0)
            {
                return ASString(CreateConstStringNode(pstr, length, stringFlags));
            }
            ASString CreateConstString(const char* pstr) { return CreateConstString(pstr, strlen(pstr)); }
        };

        namespace AS3
        {
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}
                operator bool() const { return Result; }

                bool Result;
            };

            template <int Stat>
            class RefCountCollector;

            template <int Stat>
            class RefCountBaseGC
            {
            public:
                enum
                {
                    Mask_RefCount = 0x3FFFFF,
                    Mask_Flags = 0x70400000
                };

                virtual void ForEachChild_GC(RefCountCollector<Stat>* prcc, void (*op)(RefCountCollector<Stat>*, const RefCountBaseGC<Stat>**)) const;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

                void AddRef() const
                {
                    ++RefCount;
                    RefCount &= ~Mask_Flags;
                }
                void Release() const
                {
                    if ((RefCount & Mask_RefCount) == 0)
                        return;
                    --RefCount;
                    ReleaseInternal();
                }

            private:
                void ReleaseInternal() const;

            public:
                RefCountBaseGC* pPrev;
                RefCountBaseGC* pNext;
                RefCountCollector<Stat>* pRCC;
                mutable unsigned int RefCount;
            };

            typedef RefCountBaseGC<328> GASRefCountBase;

            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(NULL) {}
                ~SPtr()
                {
                    if (pObject)
                    {
                        if ((UPInt)pObject & 1)
                            pObject = (T*)((UPInt)pObject - 1);
                        else
                            pObject->Release();
                    }
                }

                SPtr& operator=(const SPtr& other)
                {
                    if (&other != this)
                    {
                        if (other.pObject)
                            other.pObject->AddRef();
                        if (pObject)
                        {
                            if ((UPInt)pObject & 1)
                                pObject = (T*)((UPInt)pObject - 1);
                            else
                                pObject->Release();
                        }
                        pObject = other.pObject;
                    }
                    return *this;
                }
                SPtr& operator=(T* p) { return SetPtr(p); }
                SPtr& SetPtr(T* p);

                T* operator->() const { return pObject; }
                T* GetPtr() const { return pObject; }

                T* pObject;
            };

            class Object;

            namespace Instances
            {
                namespace fl
                {
                    class Object;

                    class Namespace : public GASRefCountBase
                    {
                    };
                }
            }

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined,
                    kBoolean,
                    kInt,
                    kUInt,
                    kNumber,
                    kThunk,
                    kVTableInd,
                    kInstanceTraits,
                    kClassTraits,
                    kNamespaceSet,
                    kString,
                    kNamespace,
                    kObject,
                    kClass,
                    kFunction,
                    kThunkFunction,
                    kThunkClosure,
                    kVTableIndClosure
                };

                enum
                {
                    kKindMask = 0x1F,
                    kWeakRef = 0x200
                };

                Value() : Flags(kUndefined), Bonus(NULL) {}
                Value(const ASString& v);
                Value(bool v) : Flags(kBoolean), Bonus(NULL) { value.VBool = v; }
                ~Value()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            ReleaseInternal();
                    }
                }

                void Assign(const Value& other);
                Value& operator=(const Value& other)
                {
                    Assign(other);
                    return *this;
                }

                KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
                bool IsRefCounted() const { return GetKind() > kNamespaceSet; }
                bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
                bool IsObject() const { KindType k = GetKind(); return k == kObject || k == kClass || k == kFunction || k == kThunkFunction; }
                Instances::fl::Object* GetObject() const { return value.VObj; }
                unsigned int AsUInt() const { return value.VUInt; }

                CheckResult ToUInt32Value();
                CheckResult Convert2String(ASString& result) const;
                CheckResult Convert2UInt32(unsigned long& result) const;
                CheckResult Convert2Int32(long& result) const;
                CheckResult Convert2Number(double& result) const;
                bool Convert2Boolean() const;

            private:
                void ReleaseWeakRef();
                void ReleaseInternal();

            public:
                unsigned int Flags;
                void* Bonus;
                union
                {
                    bool VBool;
                    unsigned int VUInt;
                    Instances::fl::Object* VObj;
                    unsigned __int64 VU64[2];
                } value;
            };

            class Multiname
            {
            public:
                Multiname(Instances::fl::Namespace& ns, const Value& name);

                unsigned int Kind;
                SPtr<Instances::fl::Namespace> Obj;
                Value Name;
            };

            class Traits;
            class VMAbcFile;
            class VMAppDomain;
            class XMLSupport;
            class FlashUI;
            class SlotInfo;
            class PropRef;

            class AbsoluteIndex
            {
            public:
                __int64 Index;
            };

            class GlobalSlotIndex
            {
            public:
                UPInt Index;
            };

            namespace Instances
            {
                namespace fl
                {
                    class XMLList;
                    class GlobalObject;
                }
            }

            namespace Abc
            {
                class MbiInd
                {
                public:
                    long Ind;
                };
            }

            struct ArrayDefaultPolicy
            {
                UPInt Capacity;
            };

            // Scaleform::ArrayLH<T,SID>: ArrayBase<ArrayData<T, AllocatorLH<T,SID> > > (Data, Size, Policy).
            template <class T, int SID>
            class ArrayLH
            {
            public:
                T* Data;
                UPInt Size;
                ArrayDefaultPolicy Policy;
            };

            // Scaleform::ArrayDH<T,SID>: ArrayBase<ArrayDataDH<T, AllocatorDH<T,SID> > > (Data, Size, Policy, pHeap).
            template <class T, int SID>
            class ArrayDH
            {
            public:
                T* Data;
                UPInt Size;
                ArrayDefaultPolicy Policy;
                MemoryHeap* pHeap;
            };

            template <class T, int SID>
            struct AllocatorPagedCC
            {
            };

            // Scaleform::ArrayPagedCC<T,PageSh,PtrPoolInc,SID> = ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedCC<T,SID> >:
            // Size @8, NumPages @0x10, MaxPages @0x18, Pages @0x20 (read by its ClearAndRelease 0x142084d90), then DefaultValue.
            template <class T, int PageSh, int PtrPoolInc, int SID>
            class ArrayPagedCC
            {
            public:
                AllocatorPagedCC<T, SID> Allocator;
                UPInt Size;
                UPInt NumPages;
                UPInt MaxPages;
                T** Pages;
                T DefaultValue;
            };

            class VSBase
            {
            public:
                Value* pCurrent;
                Value* pStack;
            };

            class ValueStack : public VSBase
            {
            public:
                struct Page;

                Page* pCurrentPage;
                Page* pReserved;
            };

            class VRFBase
            {
            public:
                Value* pRF;
                UPInt ReservedNum;
            };

            class ValueRegisterFile : public VRFBase
            {
            public:
                struct Page;

                unsigned short MaxReservedPageSize;
                unsigned short MaxAllocatedPageSize;
                Page* pCurrentPage;
                Page* pReserved;
            };

            class CallFrame
            {
            public:
                bool DiscardResult;
                bool ACopy;
                unsigned __int64 ScopeStackBaseInd;
                const unsigned __int64* CP;
                ValueRegisterFile* pRegisterFile;
                MemoryHeap* pHeap;
                VMAbcFile* pFile;
                Abc::MbiInd MBIIndex;
                const ArrayDH<Value, 2>* pSavedScope;
                const Traits* OriginationTraits;
                ArrayDH<Value, 2>* pScopeStack;
                Value* PrevInitialStackPos;
                SPtr<Instances::fl::Namespace> DefXMLNamespace;
                Value* PrevFirstStackPos;
                Value Invoker;
            };

            enum BuiltinType
            {
                NumBuiltins = 65
            };

            template <class T, int Count>
            class ASStringBuiltinManagerT
            {
            public:
                ASStringNode* Builtins[Count];
                ASStringManager* pStringManager;
            };

            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            public:
                ASString CreateConstString(const char* pstr) { return pStringManager->CreateConstString(pstr); }
            };

            class VM
            {
            public:
                class GCGuard
                {
                public:
                    RefCountCollector<328>* pRCC;
                };

                virtual ~VM();

                StringManager& GetStringManager() const { return StringManagerRef; }
                Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace.GetPtr(); }

                bool Initialized;
                bool InDestructor;
                bool LoadingAbcFile;
                StringManager& StringManagerRef;
                GCGuard GC;
                FlashUI& UI;
                int InInitializer;
                MemoryHeap* MHeap;
                SPtr<XMLSupport> XMLSupport_;
                ValueStack OpStack;
                ValueRegisterFile RegisterFile;
                ArrayDH<Value, 2> ScopeStack;
                bool HandleException;
                Value ExceptionObj;
                ArrayLH<Instances::fl::GlobalObject*, 2> GlobalObjects;
                ArrayPagedCC<CallFrame, 6, 64, 329> CallStack;
                SPtr<VMAppDomain> SystemDomain;
                SPtr<VMAppDomain> CurrentDomain;
                SPtr<Instances::fl::Namespace> PublicNamespace;
            };

            class ASVM : public VM
            {
            public:
                template <class T>
                bool ConstructInstance(SPtr<T>& result, Object* _class, unsigned argc, const Value* argv)
                {
                    return _constructInstance(reinterpret_cast<SPtr<Object>&>(result), _class, argc, argv);
                }

            private:
                bool _constructInstance(SPtr<Object>& result, Object* _class, unsigned argc, const Value* argv);
            };

            class Slots
            {
            public:
                struct Pair;
                struct SetTableType;

                unsigned __int64 FirstOwnSlotNum;
                const Slots* Parent;
                ArrayLH<Pair, 332> VArray;
                SetTableType* pSetTable;
            };

            class Traits : public GASRefCountBase, public Slots
            {
            public:
                VM& GetVM() const { return *pVM; }
                bool IsUserDefined() const { return (((unsigned __int64)Flags >> 4) & 1) != 0; }

                AbsoluteIndex FirstOwnSlotInd;
                unsigned __int64 FixedValueSlotNumber;
                unsigned int MemSize;
                __int64 Flags;
                int TraitsType;
                VM* pVM;
            };

            class Object : public GASRefCountBase
            {
            public:
                enum SlotAttribute
                {
                    aDontEnum = 1
                };
                struct DynAttrsTableType;
                class UserDataHolder;

                virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);
                virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);
                virtual void GetDynamicProperty(AbsoluteIndex ind, Value& value);
                virtual bool HasProperty(const Multiname& prop_name, bool check_prototype);
                virtual void GetDescendants(Instances::fl::XMLList& list, const Multiname& prop_name);
                virtual CheckResult DeleteProperty(const Multiname& prop_name);
                virtual void Call(const Value& _this, Value& result, unsigned argc, const Value* const argv);
                virtual CheckResult ExecutePropertyUnsafe(const Multiname& prop_name, Value& result, unsigned argc, const Value* argv);
                virtual void AS3Constructor(unsigned argc, const Value* argv);
                virtual void Construct(Value& _this, unsigned argc, const Value* argv, bool extCall);
                virtual void InitInstance(bool extCall);
                virtual void AddDynamicSlotValuePair(const Value& prop_name, const Value& v, SlotAttribute a);
                virtual void GetNextPropertyName(Value& name, GlobalSlotIndex ind) const;
                virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;
                virtual void GetNextPropertyValue(Value& value, GlobalSlotIndex ind);
                virtual PropRef FindDynamicSlot(const Multiname& mn);
                virtual const SlotInfo* InitializeOnDemand(const SlotInfo* si, const ASString& name, const Instances::fl::Namespace& ns, UPInt& index);

                Traits& GetTraits() const { return *pTraits.GetPtr(); }
                VM& GetVM() const { return GetTraits().GetVM(); }

                SPtr<Traits> pTraits;
                DynAttrsTableType* pDynAttrsTable;
                UserDataHolder* pUserDataHolder;
            };

            class Instance : public Object
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public Instance
                    {
                    };
                }


                namespace fl_filters
                {
                    class BitmapFilter : public fl::Object
                    {
                    public:
                        Ptr<Render::Filter> FilterData;
                    };

                    class GlowFilter : public BitmapFilter
                    {
                    public:
                        void alphaSet(const Value& result, double value) { GetGlowFilterData()->GetParams().Colors[0].SetAlpha((unsigned char)(unsigned long)(value * 255.0)); }
                        void blurXSet(const Value& result, double value) { GetGlowFilterData()->GetParams().BlurX = PixelsToTwips((float)value); }
                        void blurYSet(const Value& result, double value) { GetGlowFilterData()->GetParams().BlurY = PixelsToTwips((float)value); }
                        void colorSet(const Value& result, unsigned long value)
                        {
                            Render::Color& c = GetGlowFilterData()->GetParams().Colors[0];
                            c.SetColor(value, c.GetAlpha());
                        }
                        void innerSet(const Value& result, bool value) { GetGlowFilterData()->GetParams().Mode |= value ? Render::BlurFilterParams_Inner : 0; }
                        void knockoutSet(const Value& result, bool value) { GetGlowFilterData()->GetParams().Mode |= value ? Render::BlurFilterParams_Knockout : 0; }
                        void qualitySet(const Value& result, long value) { GetGlowFilterData()->GetParams().Passes = Alg::Min((unsigned)value, 15u); }
                        void strengthSet(const Value& result, double value) { GetGlowFilterData()->GetParams().Strength = (float)value; }

                        Render::GlowFilter* GetGlowFilterData() const { return static_cast<Render::GlowFilter*>(FilterData.GetPtr()); }

                    protected:
                        virtual void AS3Constructor(unsigned argc, const Value* argv);
                    };

                    // src: PC_PDB_2019 0x1423de1f0
                    void GlowFilter::AS3Constructor(unsigned argc, const Value* argv)
                    {
                        unsigned long color = 0xFF0000;
                        double alpha = 1.0;
                        double blurX = 6.0;
                        double blurY = 6.0;
                        double stren = 2.0;
                        long qual = 1;
                        bool inner = false;
                        bool knockout = false;

                        if (argc >= 1 && !argv[0].Convert2UInt32(color))
                            return;
                        if (argc >= 2 && !argv[1].Convert2Number(alpha))
                            return;
                        if (argc >= 3 && !argv[2].Convert2Number(blurX))
                            return;
                        if (argc >= 4 && !argv[3].Convert2Number(blurY))
                            return;
                        if (argc >= 5 && !argv[4].Convert2Number(stren))
                            return;
                        if (argc >= 6 && !argv[5].Convert2Int32(qual))
                            return;
                        if (argc >= 7)
                            inner = argv[6].Convert2Boolean();
                        if (argc >= 8)
                            knockout = argv[7].Convert2Boolean();

                        Value result;
                        colorSet(result, color);
                        alphaSet(result, alpha);
                        blurXSet(result, blurX);
                        blurYSet(result, blurY);
                        strengthSet(result, stren);
                        qualitySet(result, qual);
                        innerSet(result, inner);
                        knockoutSet(result, knockout);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1423de1f0

// @f4 0x1423de430
// Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter::GetBevelFilterData   as3_obj_filters_bevelfilter.h:101
namespace f4m_1423de440 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

void* fl_filters_BevelFilter_GetBevelFilterData(UnkObject* self) {
    return self->unk40;
}
}   // namespace f4m_1423de440

// @f4 0x1423de440
// Scaleform::GFx::AS3::Instances::fl_filters::BlurFilter::GetBlurFilterData   as3_obj_filters_blurfilter.h:95
namespace f4m_1423de450 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

void* fl_filters_BlurFilter_GetBlurFilterData(UnkObject* self) {
    return self->unk40;
}
}   // namespace f4m_1423de450

// @f4 0x1423de450
// Scaleform::GFx::AS3::Instances::fl_filters::ColorMatrixFilter::GetColorMatrixFilterData   as3_obj_filters_colormatrixfilter.h:94
namespace f4m_1423de460 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

void* fl_filters_ColorMatrixFilter_GetColorMatrixFilterData(UnkObject* self) {
    return self->unk40;
}
}   // namespace f4m_1423de460

// @f4 0x1423de460
// Scaleform::Render::Color::GetColorRGB   render_color.h:213
namespace f4m_1423de470 {
// A 24-bit id held in a 4-byte struct.
struct Id24_1423de470
{
	unsigned int m_value;  // 00
};

// An object whose low 24 bits of the word at +0 are its id.
struct PackedIdHolder_1423de470
{
	unsigned int m_packed;  // 00

	Id24_1423de470 Render_Color_GetColorRGB() const;
};

// Returns the id as a struct (through the hidden result pointer).
Id24_1423de470 PackedIdHolder_1423de470::Render_Color_GetColorRGB() const
{
	Id24_1423de470 result;
	result.m_value = m_packed & 0xFFFFFF;
	return result;
}
}   // namespace f4m_1423de470

// @f4 0x1423de470
// Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter::GetDisplacementMapFilterData   as3_obj_filters_displacementmapfilter.h:115
namespace f4m_1423de480 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

void* fl_filters_DisplacementMapFilter_GetDisplacementMapFilterData(UnkObject* self) {
    return self->unk40;
}
}   // namespace f4m_1423de480

// @f4 0x1423de480
// Scaleform::Render::BlurFilterImpl::GetDistance   render_filters.h:119
namespace f4m_1423de490 {
struct Obj {
    char m_pad[0x3c];
    float m_value;
};

float Render_BlurFilterImpl_GetDistance(Obj* self) { return self->m_value; }
}   // namespace f4m_1423de490

// @f4 0x1423de490
// Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter::GetGlowFilterData   as3_obj_filters_glowfilter.h:99
namespace f4m_1423de4a0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

void* fl_filters_GlowFilter_GetGlowFilterData(UnkObject* self) {
    return self->unk40;
}
}   // namespace f4m_1423de4a0

// @f4 0x1423de4a0
// Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter>::GetPtr   sf_refcount.h:339
namespace f4m_1423de4b0 {
struct Object_1423de4b0
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t Scaleform_Pickable_GetPtr(const Object_1423de4b0* object)
{
    return object->value;
}
}   // namespace f4m_1423de4b0

// @f4 0x1423de4b0
// Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter>::GetPtr   sf_refcount.h:339
namespace f4m_1423de4c0 {
__int64 Scaleform_Pickable_GetPtr_2(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1423de4c0

// @f4 0x1423de4c0
// Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_filters::BlurFilter>::GetPtr   sf_refcount.h:339
namespace f4m_1423de4d0 {
__int64 Scaleform_Pickable_GetPtr_3(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1423de4d0

// @f4 0x1423de4d0
// Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_filters::ColorMatrixFilter>::GetPtr   sf_refcount.h:339
namespace f4m_1423de4e0 {
__int64 Scaleform_Pickable_GetPtr_4(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1423de4e0

// @f4 0x1423de4e0
// Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter>::GetPtr   sf_refcount.h:339
namespace f4m_1423de4f0 {
struct Object_1423de4f0
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t Scaleform_Pickable_GetPtr_5(const Object_1423de4f0* object)
{
    return object->value;
}
}   // namespace f4m_1423de4f0

// @f4 0x1423de4f0
// Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter>::GetPtr   sf_refcount.h:339
namespace f4m_1423de500 {
__int64 Scaleform_Pickable_GetPtr_6(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1423de500

// @f4 0x1423de500
// Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter>::GetPtr   sf_refcount.h:339
namespace f4m_1423de510 {
__int64 Scaleform_Pickable_GetPtr_7(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1423de510

// @f4 0x1423de510
// Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter::GetShadowFilterData   as3_obj_filters_dropshadowfilter.h:99
namespace f4m_1423de520 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

void* fl_filters_DropShadowFilter_GetShadowFilterData(UnkObject* self) {
    return self->unk40;
}
}   // namespace f4m_1423de520

// @f4 0x1423de520
// Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter> >::GetStringManager   as3_marshalling.h:2170
namespace f4m_1423de530 {
struct Inner_1423de530
{
    uint8_t unk00[0x10];
    void* value; // 0x10
};

struct Object_1423de530
{
    void* AS3_UnboxArgV0_GetStringManager() const;

    Inner_1423de530* inner; // 0x00
};

// Returns the inner object's value.
void* Object_1423de530::AS3_UnboxArgV0_GetStringManager() const
{
    return inner->value;
}
}   // namespace f4m_1423de530

// @f4 0x1423de530
// Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter> >::GetVM   as3_marshalling.h:2165
namespace f4m_1423de540 {
struct Object_1423de540
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t AS3_UnboxArgV0_GetVM(const Object_1423de540* object)
{
    return object->value;
}
}   // namespace f4m_1423de540

// @f4 0x1423de540
// Scaleform::GFx::AS3::Instances::fl_filters::ColorMatrixFilter::IsValidArrayObject   as3_obj_filters_colormatrixfilter.cpp:137
namespace f4m_1423de550 {
struct Data_1423de550
{
    uint8_t  unk00[0x70];
    volatile uint8_t flags; // 0x70, bit 5

    bool IsNotBit5() const
    {
        uint8_t f = ~(flags >> 5);
        return f & 1;
    }
    uint8_t  unk71[7];
    int32_t  kind;  // 0x78
};

struct Inner_1423de550
{
    uint8_t         unk00[0x28];
    Data_1423de550* data; // 0x28
};

struct Ref_1423de550
{
    uint32_t         type;  // 0x00, low 5 bits
    uint8_t          unk04[0xc];
    Inner_1423de550* inner; // 0x10
};

struct Object_1423de550
{
    bool fl_filters_ColorMatrixFilter_IsValidArrayObject(const Ref_1423de550* ref) const;
};

bool Object_1423de550::fl_filters_ColorMatrixFilter_IsValidArrayObject(const Ref_1423de550* ref) const
{
    bool result = false;
    switch (ref->type & 0x1f)
    {
    case 12:
    case 13:
    case 14:
    case 15:
        if (ref->inner)
        {
            Data_1423de550* data = ref->inner->data;
            if (data->kind == 7)
            {
                if (data->IsNotBit5())
                {
                    result = true;
                }
            }
        }
        break;
    }
    return result;
}
}   // namespace f4m_1423de550

// @f4 0x1423de580
// Scaleform::GFx::AS3::InstanceTraits::fl_filters::BevelFilter::MakeInstance   as3_obj_filters_bevelfilter.h:304
namespace f4m_1423de590 {
void *AS3_Traits_Alloc(void *key);
void *fl_filters_BevelFilter_ctor_3(void *parent, void *key);

void **fl_filters_BevelFilter_MakeInstance(void **slot, void *key)
{
    void *parent = AS3_Traits_Alloc(key);
    if (parent)
        *slot = fl_filters_BevelFilter_ctor_3(parent, key);
    else
        *slot = 0;
    return slot;
}
}   // namespace f4m_1423de590

// @f4 0x1423de5d0
// Scaleform::GFx::AS3::InstanceTraits::fl_filters::BitmapFilter::MakeInstance   as3_obj_filters_bitmapfilter.h:129
namespace f4m_1423de5e0 {
uint64_t AS3_Traits_Alloc(uint64_t);
uint64_t fl_Object_ctor_3(uint64_t, uint64_t);

extern unsigned char DAT_142f0e310[];

uint64_t fl_filters_BitmapFilter_MakeInstance(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = AS3_Traits_Alloc(arg2);
    if (!(callResult1 == 0)) {
        fl_Object_ctor_3(callResult1, arg2);
        *reinterpret_cast<uint64_t*>(arg1) = callResult1;
        *reinterpret_cast<uint64_t*>(callResult1) = reinterpret_cast<uintptr_t>(DAT_142f0e310);
        *reinterpret_cast<uint64_t*>(callResult1 + 0x40) = 0;
        return arg1;
    }
    *reinterpret_cast<uint64_t*>(arg1) = 0;
    return arg1;
}
}   // namespace f4m_1423de5e0

// @f4 0x1423de650
// Scaleform::GFx::AS3::InstanceTraits::fl_filters::BlurFilter::MakeInstance   as3_obj_filters_blurfilter.h:172
namespace f4m_1423de660 {
void *AS3_Traits_Alloc(void *key);
void *fl_filters_BlurFilter_ctor_3(void *parent, void *key);

void **fl_filters_BlurFilter_MakeInstance(void **slot, void *key)
{
    void *parent = AS3_Traits_Alloc(key);
    if (parent)
        *slot = fl_filters_BlurFilter_ctor_3(parent, key);
    else
        *slot = 0;
    return slot;
}
}   // namespace f4m_1423de660

// @f4 0x1423de6a0
// Scaleform::GFx::AS3::InstanceTraits::fl_filters::ColorMatrixFilter::MakeInstance   as3_obj_filters_colormatrixfilter.h:138
namespace f4m_1423de6b0 {
void *AS3_Traits_Alloc(void *key);
void *fl_filters_ColorMatrixFilter_ctor_3(void *parent, void *key);

void **fl_filters_ColorMatrixFilter_MakeInstance(void **slot, void *key)
{
    void *parent = AS3_Traits_Alloc(key);
    if (parent)
        *slot = fl_filters_ColorMatrixFilter_ctor_3(parent, key);
    else
        *slot = 0;
    return slot;
}
}   // namespace f4m_1423de6b0

// @f4 0x1423de6f0
// Scaleform::GFx::AS3::InstanceTraits::fl_filters::DisplacementMapFilter::MakeInstance   as3_obj_filters_displacementmapfilter.h:267
namespace f4m_1423de700 {
void *AS3_Traits_Alloc(void *key);
void *fl_filters_DisplacementMapFilter_ctor_3(void *parent, void *key);

void **fl_filters_DisplacementMapFilter_MakeInstance(void **slot, void *key)
{
    void *parent = AS3_Traits_Alloc(key);
    if (parent)
        *slot = fl_filters_DisplacementMapFilter_ctor_3(parent, key);
    else
        *slot = 0;
    return slot;
}
}   // namespace f4m_1423de700

// @f4 0x1423de740
// Scaleform::GFx::AS3::InstanceTraits::fl_filters::DropShadowFilter::MakeInstance   as3_obj_filters_dropshadowfilter.h:288
namespace f4m_1423de750 {
void *AS3_Traits_Alloc(void *key);
void *fl_filters_DropShadowFilter_ctor_3(void *parent, void *key);

void **fl_filters_DropShadowFilter_MakeInstance(void **slot, void *key)
{
    void *parent = AS3_Traits_Alloc(key);
    if (parent)
        *slot = fl_filters_DropShadowFilter_ctor_3(parent, key);
    else
        *slot = 0;
    return slot;
}
}   // namespace f4m_1423de750

// @f4 0x1423de790
// Scaleform::GFx::AS3::InstanceTraits::fl_filters::GlowFilter::MakeInstance   as3_obj_filters_glowfilter.h:246
namespace f4m_1423de7a0 {
void *AS3_Traits_Alloc(void *key);
void *fl_filters_GlowFilter_ctor_3(void *parent, void *key);

void **fl_filters_GlowFilter_MakeInstance(void **slot, void *key)
{
    void *parent = AS3_Traits_Alloc(key);
    if (parent)
        *slot = fl_filters_GlowFilter_ctor_3(parent, key);
    else
        *slot = 0;
    return slot;
}
}   // namespace f4m_1423de7a0

// @f4 0x1423de7e0
// Scaleform::GFx::AS3::InstanceTraits::fl_filters::BevelFilter::MakeObject   as3_obj_filters_bevelfilter.cpp:432
namespace f4m_1423de7f0 {
void* AS3_Traits_Alloc(void* object);
void* fl_filters_BevelFilter_ctor_3(void* object, void* source);
void* AS3_Value_Pick(void* destination, void* value);

void* fl_filters_BevelFilter_MakeObject(void* object, void* destination, void* source)
{
    void* found = AS3_Traits_Alloc(source);
    if (found)
        found = fl_filters_BevelFilter_ctor_3(found, source);
    return AS3_Value_Pick(destination, found);
}
}   // namespace f4m_1423de7f0

// @f4 0x1423de820
// Scaleform::GFx::AS3::InstanceTraits::fl_filters::BitmapFilter::MakeObject   as3_obj_filters_bitmapfilter.cpp:80
namespace f4m_1423de830 {
extern "C" void* AS3_Traits_Alloc(void* self);
extern "C" void fl_Object_ctor_3(void* self, void* arg);
extern "C" void AS3_Value_Pick(void* self, void* arg);
extern "C" void* DAT_142f0e310;

extern "C" void fl_filters_BitmapFilter_MakeObject(void* self, void* a, void* b)
{
    void* r = AS3_Traits_Alloc(b);
    if (r != nullptr) {
        fl_Object_ctor_3(r, b);
        *static_cast<void**>(r) = &DAT_142f0e310;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        *reinterpret_cast<uint64_t*>(static_cast<uint8_t*>(r) + 0x40) = 0;
    } else {
        r = nullptr;
    }
    AS3_Value_Pick(a, r);
}
}   // namespace f4m_1423de830

// @f4 0x1423de880
// Scaleform::GFx::AS3::InstanceTraits::fl_filters::BlurFilter::MakeObject   as3_obj_filters_blurfilter.cpp:174
namespace f4m_1423de890 {
void* AS3_Traits_Alloc(void* object);
void* fl_filters_BlurFilter_ctor_3(void* object, void* source);
void* AS3_Value_Pick(void* destination, void* value);

void* fl_filters_BlurFilter_MakeObject(void* object, void* destination, void* source)
{
    void* found = AS3_Traits_Alloc(source);
    if (found)
        found = fl_filters_BlurFilter_ctor_3(found, source);
    return AS3_Value_Pick(destination, found);
}
}   // namespace f4m_1423de890

// @f4 0x1423de8c0
// Scaleform::GFx::AS3::InstanceTraits::fl_filters::ColorMatrixFilter::MakeObject   as3_obj_filters_colormatrixfilter.cpp:179
namespace f4m_1423de8d0 {
void* AS3_Traits_Alloc(void* object);
void* fl_filters_ColorMatrixFilter_ctor_3(void* object, void* source);
void* AS3_Value_Pick(void* destination, void* value);

void* fl_filters_ColorMatrixFilter_MakeObject(void* object, void* destination, void* source)
{
    void* found = AS3_Traits_Alloc(source);
    if (found)
        found = fl_filters_ColorMatrixFilter_ctor_3(found, source);
    return AS3_Value_Pick(destination, found);
}
}   // namespace f4m_1423de8d0

// @f4 0x1423de900
// Scaleform::GFx::AS3::InstanceTraits::fl_filters::DisplacementMapFilter::MakeObject   as3_obj_filters_displacementmapfilter.cpp:415
namespace f4m_1423de910 {
void* AS3_Traits_Alloc(void* object);
void* fl_filters_DisplacementMapFilter_ctor_3(void* object, void* source);
void* AS3_Value_Pick(void* destination, void* value);

void* fl_filters_DisplacementMapFilter_MakeObject(void* object, void* destination, void* source)
{
    void* found = AS3_Traits_Alloc(source);
    if (found)
        found = fl_filters_DisplacementMapFilter_ctor_3(found, source);
    return AS3_Value_Pick(destination, found);
}
}   // namespace f4m_1423de910

// @f4 0x1423de940
// Scaleform::GFx::AS3::InstanceTraits::fl_filters::DropShadowFilter::MakeObject   as3_obj_filters_dropshadowfilter.cpp:382
namespace f4m_1423de950 {
void* AS3_Traits_Alloc(void* object);
void* fl_filters_DropShadowFilter_ctor_3(void* object, void* source);
void* AS3_Value_Pick(void* destination, void* value);

void* fl_filters_DropShadowFilter_MakeObject(void* object, void* destination, void* source)
{
    void* found = AS3_Traits_Alloc(source);
    if (found)
        found = fl_filters_DropShadowFilter_ctor_3(found, source);
    return AS3_Value_Pick(destination, found);
}
}   // namespace f4m_1423de950

// @f4 0x1423de980
// Scaleform::GFx::AS3::InstanceTraits::fl_filters::GlowFilter::MakeObject   as3_obj_filters_glowfilter.cpp:306
namespace f4m_1423de990 {
class ScaleformValue;
class ScaleformMovieView;

void* AS3_Traits_Alloc(ScaleformMovieView* movie);
void* fl_filters_GlowFilter_ctor_3(void* object, ScaleformMovieView* movie);
void AS3_Value_Pick(ScaleformValue* value, void* object);

// src: reasoned name (looks up an object in the movie and stores it in the result value)
void AssignResolvedObjectToValue(void* context, ScaleformValue* result, ScaleformMovieView* movie)
{
    void* object = AS3_Traits_Alloc(movie);
    if (object)
        object = fl_filters_GlowFilter_ctor_3(object, movie);
    AS3_Value_Pick(result, object);
}
}   // namespace f4m_1423de990

// @f4 0x1423de9c0
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter>::Pick   as3_abc_type.h:223
namespace f4m_1423de9d0 {
// src: PC_PDB_2019 0x1423de9d0
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter>::Pick

struct BitmapFilter
{
    char reserved[0x20];
    uint32_t refCount;
};

struct Pickable
{
    BitmapFilter* pV;
};

struct SPtr
{
    BitmapFilter* pObject;

    SPtr& Pick(Pickable v);
};

extern "C" void AS3_RefCountBaseGC_ReleaseInternal(BitmapFilter* p);

SPtr& SPtr::Pick(Pickable v)
{
    BitmapFilter* old = pObject;
    if (v.pV == old)
        return *this;
    if (old)
    {
        if ((uintptr_t)old & 1)
            pObject = (BitmapFilter*)((uintptr_t)old - 1);
        else
        {
            uint32_t refs = old->refCount;
            if ((refs & 0x3FFFFFu) != 0)
            {
                old->refCount = refs - 1;
                AS3_RefCountBaseGC_ReleaseInternal(old);
            }
        }
    }
    pObject = v.pV;
    return *this;
}
}   // namespace f4m_1423de9d0

// @f4 0x1423dea50
// Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter::alphaGet   as3_obj_filters_displacementmapfilter.cpp:86
namespace f4m_1423dea60 {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30;
    uint32_t unk38;
    uint16_t unk3C;
    uint8_t unk3E;
    uint8_t alpha;
};

namespace AS3 {

namespace Instances {
namespace fl_filters {

class DisplacementMapFilter
{
public:
    void alphaGet(double& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "alpha" (property getter of the ActionScript class flash.filters.DisplacementMapFilter)
void DisplacementMapFilter::alphaGet(double& result)
{
    const uint8_t alpha = pFilter->alpha;
    result = alpha == 0 ? 0.0f : alpha / 255.0f;
}

}
}
}
}
}
}   // namespace f4m_1423dea60

// @f4 0x1423dea90
// Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter::alphaGet   as3_obj_filters_dropshadowfilter.cpp:91
namespace f4m_1423deaa0 {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    uint32_t unk30;
    uint16_t unk34;
    uint8_t unk36;
    uint8_t alpha;
};

namespace AS3 {

namespace Instances {
namespace fl_filters {

class DropShadowFilter
{
public:
    void alphaGet(double& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "alpha" (property getter of the ActionScript class flash.filters.DropShadowFilter)
void DropShadowFilter::alphaGet(double& result)
{
    result = pFilter->alpha / 255.0;
}

}
}
}
}
}
}   // namespace f4m_1423deaa0

// @f4 0x1423deab0
// Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter::alphaGet   as3_obj_filters_glowfilter.cpp:79
namespace f4m_1423deac0 {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    uint32_t unk30;
    uint16_t unk34;
    uint8_t unk36;
    uint8_t alpha;
};

namespace AS3 {

namespace Instances {
namespace fl_filters {

class GlowFilter
{
public:
    void alphaGet(double& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "alpha" (property getter of the ActionScript class flash.filters.GlowFilter)
void GlowFilter::alphaGet(double& result)
{
    result = pFilter->alpha / 255.0;
}

}
}
}
}
}
}   // namespace f4m_1423deac0

// @f4 0x1423dead0
// Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter::alphaSet   as3_obj_filters_displacementmapfilter.cpp:94
namespace f4m_1423deae0 {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30;
    uint32_t unk38;
    uint16_t unk3C;
    uint8_t unk3E;
    uint8_t alpha;
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_filters {

class DisplacementMapFilter
{
public:
    void alphaSet(const Value& result, double value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "alpha" (property setter of the ActionScript class flash.filters.DisplacementMapFilter)
void DisplacementMapFilter::alphaSet(const Value&, double value)
{
    pFilter->alpha = static_cast<uint8_t>(static_cast<float>(value) * 255.0f);
}

}
}
}
}
}
}   // namespace f4m_1423deae0

// @f4 0x1423deaf0
// Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter::alphaSet   as3_obj_filters_dropshadowfilter.cpp:97
namespace f4m_1423deb00 {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    uint32_t unk30;
    uint16_t unk34;
    uint8_t unk36;
    uint8_t alpha;
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_filters {

class DropShadowFilter
{
public:
    void alphaSet(const Value& result, double value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "alpha" (property setter of the ActionScript class flash.filters.DropShadowFilter)
void DropShadowFilter::alphaSet(const Value&, double value)
{
    pFilter->alpha = static_cast<uint8_t>(value * 255.0);
}

}
}
}
}
}
}   // namespace f4m_1423deb00

// @f4 0x1423deb10
// Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter::alphaSet   as3_obj_filters_glowfilter.cpp:85
namespace f4m_1423deb20 {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    uint32_t unk30;
    uint16_t unk34;
    uint8_t unk36;
    uint8_t alpha;
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_filters {

class GlowFilter
{
public:
    void alphaSet(const Value& result, double value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "alpha" (property setter of the ActionScript class flash.filters.GlowFilter)
void GlowFilter::alphaSet(const Value&, double value)
{
    pFilter->alpha = static_cast<uint8_t>(value * 255.0);
}

}
}
}
}
}
}   // namespace f4m_1423deb20

// @f4 0x1423deb30
// Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter::angleGet   as3_obj_filters_bevelfilter.cpp:95
namespace f4m_1423deb40 {
// fl_filters_BevelFilter_angleGet: reports the object's angle (radians, at +0x40 of its data, slot 20) in degrees.

struct AngleData
{
    unsigned char pad00[0x40];
    float angle;
};

class AngleSource
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual AngleData* GetData();

    void fl_filters_BevelFilter_angleGet(double* a_degrees);
};

void AngleSource::fl_filters_BevelFilter_angleGet(double* a_degrees)
{
    *a_degrees = static_cast<double>(GetData()->angle) * 180.0 / 3.141592653589793;
}
}   // namespace f4m_1423deb40

// @f4 0x1423deb70
// Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter::angleGet   as3_obj_filters_dropshadowfilter.cpp:104
namespace f4m_1423deb80 {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    float angle;
};

namespace AS3 {

namespace Instances {
namespace fl_filters {

class DropShadowFilter
{
public:
    void angleGet(double& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "angle" (property getter of the ActionScript class flash.filters.DropShadowFilter)
void DropShadowFilter::angleGet(double& result)
{
    result = pFilter->angle * 180.0 / 3.14159265358979323846;
}

}
}
}
}
}
}   // namespace f4m_1423deb80

// @f4 0x1423deba0
// Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter::angleSet   as3_obj_filters_bevelfilter.cpp:101
namespace f4m_1423debb0 {
extern "C" float cosf_f(float x);
extern "C" float sinf_f(float x);
extern "C" double DAT_142eb4328;
extern "C" double DAT_142eb4340;

struct Cls_1423debb0 {
    virtual void* FUN_0000();
    virtual void* FUN_0008();
    virtual void* FUN_0010();
    virtual void* FUN_0018();
    virtual void* FUN_0020();
    virtual void* FUN_0028();
    virtual void* FUN_0030();
    virtual void* FUN_0038();
    virtual void* FUN_0040();
    virtual void* FUN_0048();
    virtual void* FUN_0050();
    virtual void* FUN_0058();
    virtual void* FUN_0060();
    virtual void* FUN_0068();
    virtual void* FUN_0070();
    virtual void* FUN_0078();
    virtual void* FUN_0080();
    virtual void* FUN_0088();
    virtual void* FUN_0090();
    virtual void* FUN_0098();
    virtual void* FUN_00a0();
};

struct Sub_1423debb0 {
    uint8_t unk00[0x28];
    float unk28;
    float unk2c;
    uint8_t unk30[0xc];
    float unk3c;
    float unk40;
};

extern "C" void fl_filters_BevelFilter_angleSet(Cls_1423debb0* self, double a2, double a3)
{
    void** vtbl = *reinterpret_cast<void***>(self);
    Sub_1423debb0* p = static_cast<Sub_1423debb0*>(reinterpret_cast<void*(*)(Cls_1423debb0*)>(vtbl[0x14])(self));
    float f8 = p->unk3c;
    float f7 = static_cast<float>(static_cast<double>(static_cast<float>(a3)) * DAT_142eb4328 / DAT_142eb4340);
    void** vtbl2 = *reinterpret_cast<void***>(self);
    Sub_1423debb0* q = static_cast<Sub_1423debb0*>(reinterpret_cast<void*(*)(Cls_1423debb0*)>(vtbl2[0x14])(self));
    q->unk40 = f7;
    q->unk3c = f8;
    float c = cosf_f(f7) * f8;
    float s = sinf_f(f7) * f8;
    q->unk28 = c;
    q->unk2c = s;
}
}   // namespace f4m_1423debb0

// @f4 0x1423dec40
// Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter::angleSet   as3_obj_filters_dropshadowfilter.cpp:110
namespace f4m_1423dec50 {
extern double DAT_142eb4328;
extern double DAT_142eb4340;
float cosf_f(float, double);
float sinf_f(float);

float fl_filters_DropShadowFilter_angleSet(__int64 obj, __int64 unused, double value)
{
    __int64 target = *(__int64*)(obj + 0x40);
    float scale = *(float*)(target + 0x3c);
    double ratio = (double)(float)value * DAT_142eb4328;
    *(float*)(*(__int64*)(obj + 0x40) + 0x3c) = scale;
    ratio = ratio / DAT_142eb4340;
    float f = (float)ratio;
    *(float*)(target + 0x40) = f;
    float x = cosf_f(f, ratio) * scale;
    float y = sinf_f(f) * scale;
    *(float*)(target + 0x28) = x;
    *(float*)(target + 0x2c) = y;
    return y;
}
}   // namespace f4m_1423dec50

// @f4 0x1423decd0
// Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter::blurXGet   as3_obj_filters_bevelfilter.cpp:108
namespace f4m_1423dece0 {
// The scale applied to the object's value.  src: reasoned name
extern "C" float DAT_142c54428;

// The part of the object's virtual table this routine reaches.  src: reasoned name
struct SelfVtbl
{
    char pad000[0xa0];
    void* (*m_pfnA0)(void* aSelf);  // 0xa0
};

// The object.  src: reasoned name
struct Self
{
    SelfVtbl* m_pVtbl;  // 0x00
};

// The returned object.  src: reasoned name
struct Object
{
    char pad000[0x20];
    float m_f20;  // 0x20
};

// Stores the scaled value as a double.
// src: reasoned name
void fl_filters_BevelFilter_blurXGet(Self* self, double* a2)
{
    Object* obj = (Object*)self->m_pVtbl->m_pfnA0(self);
    *a2 = (double)(obj->m_f20 * 0.05f);
}
}   // namespace f4m_1423dece0

// @f4 0x1423ded00
// Scaleform::GFx::AS3::Instances::fl_filters::BlurFilter::blurXGet   as3_obj_filters_blurfilter.cpp:59
namespace f4m_1423ded10 {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    float blurX;
};

namespace AS3 {

namespace Instances {
namespace fl_filters {

class BlurFilter
{
public:
    void blurXGet(double& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "blurX" (property getter of the ActionScript class flash.filters.BlurFilter)
void BlurFilter::blurXGet(double& result)
{
    result = pFilter->blurX * 0.05f;
}

}
}
}
}
}
}   // namespace f4m_1423ded10

// @f4 0x1423ded20
// Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter::blurXGet   as3_obj_filters_dropshadowfilter.cpp:117
namespace f4m_1423ded30 {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    float blurX;
};

namespace AS3 {

namespace Instances {
namespace fl_filters {

class DropShadowFilter
{
public:
    void blurXGet(double& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "blurX" (property getter of the ActionScript class flash.filters.DropShadowFilter)
void DropShadowFilter::blurXGet(double& result)
{
    result = pFilter->blurX * 0.05f;
}

}
}
}
}
}
}   // namespace f4m_1423ded30

// @f4 0x1423ded40
// Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter::blurXGet   as3_obj_filters_glowfilter.cpp:92
namespace f4m_1423ded50 {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    float blurX;
};

namespace AS3 {

namespace Instances {
namespace fl_filters {

class GlowFilter
{
public:
    void blurXGet(double& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "blurX" (property getter of the ActionScript class flash.filters.GlowFilter)
void GlowFilter::blurXGet(double& result)
{
    result = pFilter->blurX * 0.05f;
}

}
}
}
}
}
}   // namespace f4m_1423ded50

// @f4 0x1423ded60
// Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter::blurXSet   as3_obj_filters_bevelfilter.cpp:114
namespace f4m_1423ded70 {
class Object;
struct Result0;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual Result0* V20();
};

struct Result0
{
	char pad00[0x20];
	float f20;
};



void fl_filters_BevelFilter_blurXSet(Object* apThis, void*, double afArg2)
{
	Result0* r0 = apThis->V20();
	Result0* v0 = r0;
	r0->f20 = (float)afArg2 * 20.0f;
}
}   // namespace f4m_1423ded70

// @f4 0x1423ded90
// Scaleform::GFx::AS3::Instances::fl_filters::BlurFilter::blurXSet   as3_obj_filters_blurfilter.cpp:65
namespace f4m_1423deda0 {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    float blurX;
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_filters {

class BlurFilter
{
public:
    void blurXSet(const Value& result, double value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "blurX" (property setter of the ActionScript class flash.filters.BlurFilter)
void BlurFilter::blurXSet(const Value&, double value)
{
    pFilter->blurX = static_cast<float>(value) * 20.0f;
}

}
}
}
}
}
}   // namespace f4m_1423deda0

// @f4 0x1423dedb0
// Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter::blurXSet   as3_obj_filters_dropshadowfilter.cpp:123
namespace f4m_1423dedc0 {
struct Data_1423dedc0 { unsigned char unknown[0x20]; float value; };
struct Binding_1423dedc0 { unsigned char unknown[0x40]; Data_1423dedc0* data; };
extern const float DAT_142c5b754;

void fl_filters_DropShadowFilter_blurXSet(Binding_1423dedc0* self, void*, double value)
{
    self->data->value = static_cast<float>(value) * DAT_142c5b754;
}
}   // namespace f4m_1423dedc0

// @f4 0x1423dedd0
// Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter::blurXSet   as3_obj_filters_glowfilter.cpp:98
namespace f4m_1423dede0 {
struct Data_1423dede0 { unsigned char unknown[0x20]; float value; };
struct Binding_1423dede0 { unsigned char unknown[0x40]; Data_1423dede0* data; };
extern const float DAT_142c5b754;

void fl_filters_GlowFilter_blurXSet(Binding_1423dede0* self, void*, double value)
{
    self->data->value = static_cast<float>(value) * DAT_142c5b754;
}
}   // namespace f4m_1423dede0

// @f4 0x1423dedf0
// Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter::blurYGet   as3_obj_filters_bevelfilter.cpp:121
namespace f4m_1423dee00 {
// The scale applied to the object's value.  src: reasoned name
extern "C" float DAT_142c54428;

// The part of the object's virtual table this routine reaches.  src: reasoned name
struct SelfVtbl
{
    char pad000[0xa0];
    void* (*m_pfnA0)(void* aSelf);  // 0xa0
};

// The object.  src: reasoned name
struct Self
{
    SelfVtbl* m_pVtbl;  // 0x00
};

// The returned object.  src: reasoned name
struct Object
{
    char pad000[0x24];
    float m_f24;  // 0x24
};

// Stores the scaled value as a double.
// src: reasoned name
void fl_filters_BevelFilter_blurYGet(Self* self, double* a2)
{
    Object* obj = (Object*)self->m_pVtbl->m_pfnA0(self);
    *a2 = (double)(obj->m_f24 * 0.05f);
}
}   // namespace f4m_1423dee00

// @f4 0x1423dee20
// Scaleform::GFx::AS3::Instances::fl_filters::BlurFilter::blurYGet   as3_obj_filters_blurfilter.cpp:72
namespace f4m_1423dee30 {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    uint32_t unk20;
    float blurY;
};

namespace AS3 {

namespace Instances {
namespace fl_filters {

class BlurFilter
{
public:
    void blurYGet(double& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "blurY" (property getter of the ActionScript class flash.filters.BlurFilter)
void BlurFilter::blurYGet(double& result)
{
    result = pFilter->blurY * 0.05f;
}

}
}
}
}
}
}   // namespace f4m_1423dee30

// @f4 0x1423dee40
// Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter::blurYGet   as3_obj_filters_dropshadowfilter.cpp:130
namespace f4m_1423dee50 {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    uint32_t unk20;
    float blurY;
};

namespace AS3 {

namespace Instances {
namespace fl_filters {

class DropShadowFilter
{
public:
    void blurYGet(double& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "blurY" (property getter of the ActionScript class flash.filters.DropShadowFilter)
void DropShadowFilter::blurYGet(double& result)
{
    result = pFilter->blurY * 0.05f;
}

}
}
}
}
}
}   // namespace f4m_1423dee50

// @f4 0x1423dee60
// Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter::blurYGet   as3_obj_filters_glowfilter.cpp:105
namespace f4m_1423dee70 {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    uint32_t unk20;
    float blurY;
};

namespace AS3 {

namespace Instances {
namespace fl_filters {

class GlowFilter
{
public:
    void blurYGet(double& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "blurY" (property getter of the ActionScript class flash.filters.GlowFilter)
void GlowFilter::blurYGet(double& result)
{
    result = pFilter->blurY * 0.05f;
}

}
}
}
}
}
}   // namespace f4m_1423dee70

// @f4 0x1423dee80
// Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter::blurYSet   as3_obj_filters_bevelfilter.cpp:127
namespace f4m_1423dee90 {
class Object;
struct Result0;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual Result0* V20();
};

struct Result0
{
	char pad00[0x24];
	float f24;
};



void fl_filters_BevelFilter_blurYSet(Object* apThis, void*, double afArg2)
{
	Result0* r0 = apThis->V20();
	Result0* v0 = r0;
	r0->f24 = (float)afArg2 * 20.0f;
}
}   // namespace f4m_1423dee90

// @f4 0x1423deeb0
// Scaleform::GFx::AS3::Instances::fl_filters::BlurFilter::blurYSet   as3_obj_filters_blurfilter.cpp:78
namespace f4m_1423deec0 {
struct Data_1423deec0 { unsigned char unknown[0x24]; float value; };
struct Binding_1423deec0 { unsigned char unknown[0x40]; Data_1423deec0* data; };
extern const float DAT_142c5b754;

void fl_filters_BlurFilter_blurYSet(Binding_1423deec0* self, void*, double value)
{
    self->data->value = static_cast<float>(value) * DAT_142c5b754;
}
}   // namespace f4m_1423deec0

// @f4 0x1423deed0
// Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter::blurYSet   as3_obj_filters_dropshadowfilter.cpp:136
namespace f4m_1423deee0 {
struct Data_1423deee0 { unsigned char unknown[0x24]; float value; };
struct Binding_1423deee0 { unsigned char unknown[0x40]; Data_1423deee0* data; };
extern const float DAT_142c5b754;

void fl_filters_DropShadowFilter_blurYSet(Binding_1423deee0* self, void*, double value)
{
    self->data->value = static_cast<float>(value) * DAT_142c5b754;
}
}   // namespace f4m_1423deee0

// @f4 0x1423deef0
// Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter::blurYSet   as3_obj_filters_glowfilter.cpp:111
namespace f4m_1423def00 {
struct Data_1423def00 { unsigned char unknown[0x24]; float value; };
struct Binding_1423def00 { unsigned char unknown[0x40]; Data_1423def00* data; };
extern const float DAT_142c5b754;

void fl_filters_GlowFilter_blurYSet(Binding_1423def00* self, void*, double value)
{
    self->data->value = static_cast<float>(value) * DAT_142c5b754;
}
}   // namespace f4m_1423def00

// @f4 0x1423def10
// Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter::clone   as3_obj_filters_bevelfilter.cpp:314
namespace f4m_1423def20 {
struct Self;
struct Result;
void fl_filters_BevelFilter_clone(Self* self, Result** out);

// Clears the out pointer, lets the helper fill it, and returns it.
Result** fl_filters_BevelFilter_clone_2(Self* self, Result** out)
{
    *out = 0;
    fl_filters_BevelFilter_clone(self, out);
    return out;
}
}   // namespace f4m_1423def20

// @f4 0x1423df450
// Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter::clone   as3_obj_filters_bitmapfilter.cpp:47
namespace f4m_1423df460 {
struct Log_1423df460
{
    virtual ~Log_1423df460();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1423df460 { unsigned char unknown[0x20]; Log_1423df460* log; };
struct Runtime_1423df460 { unsigned char unknown[0x80]; Services_1423df460* services; };
struct Binding_1423df460 { unsigned char unknown[0x28]; Runtime_1423df460* runtime; };
extern const char DAT_142f0e678[];

void fl_filters_BitmapFilter_clone(const Binding_1423df460* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f0e678);
}
}   // namespace f4m_1423df460

// @f4 0x1423df480
// Scaleform::GFx::AS3::Instances::fl_filters::BlurFilter::clone   as3_obj_filters_blurfilter.cpp:118
namespace f4m_1423df490 {
struct Self;
struct Result;
void fl_filters_BlurFilter_clone(Self* self, Result** out);

// Clears the out pointer, lets the helper fill it, and returns it.
Result** fl_filters_BlurFilter_clone_2(Self* self, Result** out)
{
    *out = 0;
    fl_filters_BlurFilter_clone(self, out);
    return out;
}
}   // namespace f4m_1423df490

// @f4 0x1423df4a0
// Scaleform::GFx::AS3::Instances::fl_filters::BlurFilter::clone   as3_obj_filters_blurfilter.cpp:98
namespace f4m_1423df4b0 {
// src: PC_PDB_2019 0x1423df4b0

extern "C" {
    void* AS3_Traits_Alloc(void* traits);
    void* fl_filters_BlurFilter_ctor_3(void* mem, void* traits);
    void  AS3_RefCountBaseGC_ReleaseInternal(void* p);
    void  AS3_Value_ReleaseInternal(void* p);
}

namespace Scaleform { namespace GFx { namespace AS3 {

namespace Instances { namespace fl_filters {

class BitmapFilter {
public:
    char  pad00[0x28];
    void* Traits;
    char  pad30[0x10];
    void* FilterData;
};

struct BlurFilterData {
    char     pad00[0x1c];
    uint32_t Passes;
    float    BlurX;
    float    BlurY;
};

struct RCBase {
    char     pad00[0x20];
    uint32_t RefCount;
};

}} // Instances::fl_filters

template<class T> class SPtr {
public:
    T* pObject;
    SPtr() : pObject(0) {}
};

class Value {
public:
    uint32_t Flags;
    union Extra {
        void* pWeakProxy;
        Extra() : pWeakProxy(0) {}
    } Bonus;
    union VU {
        uint64_t v[2];
        VU() {}
    } value;
    Value() : Flags(0) {}
private:
    void ReleaseWeakRef();
public:
    int GetKind() const { return Flags & 0x1f; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    void Release() {
        if (GetKind() > 9) {
            if (IsWeakRef()) ReleaseWeakRef();
            else AS3_Value_ReleaseInternal(this);
        }
    }
};

namespace Instances { namespace fl_filters {

class BlurFilter : public BitmapFilter {
public:
    void clone(SPtr<BitmapFilter>& result);
};

}} // Instances::fl_filters
}}} // Scaleform::GFx::AS3

using namespace Scaleform::GFx::AS3;
using namespace Scaleform::GFx::AS3::Instances::fl_filters;

static inline double TwipsToPixels(float x) { return (double)(x * 0.05f); }
static inline float  PixelsToTwips(double x) { return (float)x * 20.0f; }

void BlurFilter::clone(SPtr<BitmapFilter>& result)
{
    void* traits = Traits;
    void* mem = AS3_Traits_Alloc(traits);
    BlurFilter* r = mem ? (BlurFilter*)fl_filters_BlurFilter_ctor_3(mem, traits) : 0;

    uint32_t passes = ((BlurFilterData*)FilterData)->Passes;
    uint32_t qual = passes < 15 ? passes : 15;
    double blurX = TwipsToPixels(((BlurFilterData*)FilterData)->BlurX);
    double blurY = TwipsToPixels(((BlurFilterData*)FilterData)->BlurY);

    Value tempResult;

    ((BlurFilterData*)r->FilterData)->BlurX = PixelsToTwips(blurX);
    ((BlurFilterData*)r->FilterData)->BlurY = PixelsToTwips(blurY);
    ((BlurFilterData*)r->FilterData)->Passes = qual;

    BitmapFilter* old = result.pObject;
    if ((void*)r != (void*)old) {
        if (old) {
            if ((uintptr_t)old & 1)
                result.pObject = (BitmapFilter*)((uintptr_t)old - 1);
            else {
                uint32_t refs = ((RCBase*)old)->RefCount;
                if ((refs & 0x3fffff) != 0) {
                    ((RCBase*)old)->RefCount = refs - 1;
                    AS3_RefCountBaseGC_ReleaseInternal(old);
                }
            }
        }
        result.pObject = r;
    }
    tempResult.Release();
}
}   // namespace f4m_1423df4b0

// @f4 0x1423df5d0
// Scaleform::GFx::AS3::Instances::fl_filters::ColorMatrixFilter::clone   as3_obj_filters_colormatrixfilter.cpp:121
namespace f4m_1423df5e0 {
struct Self;
struct Result;
void fl_filters_ColorMatrixFilter_clone(Self* self, Result** out);

// Clears the out pointer, lets the helper fill it, and returns it.
Result** fl_filters_ColorMatrixFilter_clone_2(Self* self, Result** out)
{
    *out = 0;
    fl_filters_ColorMatrixFilter_clone(self, out);
    return out;
}
}   // namespace f4m_1423df5e0

// @f4 0x1423df5f0
// Scaleform::GFx::AS3::Instances::fl_filters::ColorMatrixFilter::clone   as3_obj_filters_colormatrixfilter.cpp:98
namespace f4m_1423df600 {
struct RefCounted_1423df600 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;   
};

struct Variant_1423df600 {
    int32_t bits;
    uint64_t value;
    uint64_t extra;

    inline void Release();
};

struct Holder_1423df600 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

void* AS3_Traits_Alloc(void* object);
void* fl_filters_ColorMatrixFilter_ctor_3(void* a, void* b);
void fl_filters_ColorMatrixFilter_matrixGet(Holder_1423df600* holder, void** out);
void fl_filters_ColorMatrixFilter_matrixSet(void* a, Variant_1423df600* variant, void* c);
void AS3_RefCountBaseGC_ReleaseInternal(RefCounted_1423df600* object);
void AS3_Value_ReleaseWeakRef(Variant_1423df600* variant);
void AS3_Value_ReleaseInternal(Variant_1423df600* variant);

inline void Variant_1423df600::Release()
{
    int bitsCopy = bits;
    if ((bitsCopy & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
            AS3_Value_ReleaseWeakRef(this);
        else
            AS3_Value_ReleaseInternal(this);
    }
}

void fl_filters_ColorMatrixFilter_clone(Holder_1423df600* holder, RefCounted_1423df600** slot)
{
    void* inner = (void*)holder->unk28;
    void* found = AS3_Traits_Alloc(inner);
    RefCounted_1423df600* result = found != 0 ? (RefCounted_1423df600*)fl_filters_ColorMatrixFilter_ctor_3(found, inner) : 0;

    void* local = 0;
    Variant_1423df600 variant;
    variant.bits = 0;
    variant.value = 0;
    fl_filters_ColorMatrixFilter_matrixGet(holder, &local);
    void* localCopy = local;
    fl_filters_ColorMatrixFilter_matrixSet(result, &variant, localCopy);

    RefCounted_1423df600* previous = *slot;
    if (result != previous) {
        if (previous != 0) {
            if ((uintptr_t)previous & 1) {
                *slot = (RefCounted_1423df600*)((uintptr_t)previous - 1);
            } else {
                uint32_t count = previous->refCount;
                if ((count & 0x3fffff) != 0) {
                    previous->refCount = count - 1;
                    AS3_RefCountBaseGC_ReleaseInternal(previous);
                }
            }
        }
        *slot = result;
    }

    variant.Release();

    if (localCopy != 0 && !((uintptr_t)localCopy & 1)) {
        RefCounted_1423df600* obj = (RefCounted_1423df600*)localCopy;
        uint32_t count = obj->refCount;
        if ((count & 0x3fffff) != 0) {
            obj->refCount = count - 1;
            AS3_RefCountBaseGC_ReleaseInternal(obj);
        }
    }
}
}   // namespace f4m_1423df600

// @f4 0x1423df700
// Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter::clone   as3_obj_filters_displacementmapfilter.cpp:294
namespace f4m_1423df710 {
struct Self;
struct Result;
void fl_filters_DisplacementMapFilter_clone(Self* self, Result** out);

// Clears the out pointer, lets the helper fill it, and returns it.
Result** fl_filters_DisplacementMapFilter_clone_2(Self* self, Result** out)
{
    *out = 0;
    fl_filters_DisplacementMapFilter_clone(self, out);
    return out;
}
}   // namespace f4m_1423df710

// @f4 0x1423df720
// Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter::clone   as3_obj_filters_displacementmapfilter.cpp:241
namespace f4m_1423df730 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace InstanceTraits
{
class Traits;
}
namespace Instances
{
namespace fl_filters
{
class DisplacementMapFilter;
}
}
}
}
}

Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter*
fl_filters_DisplacementMapFilter_ctor_3(void* memory, Scaleform::GFx::AS3::InstanceTraits::Traits& traits);

namespace Scaleform
{
namespace Render
{
class DrawableImage
{
public:
    virtual ~DrawableImage();
    virtual void AddRef();
    virtual void Release();
};

// src: PC_PDB_2019, filter properties
union Color
{
    struct Channels
    {
        uint8_t Blue;
        uint8_t Green;
        uint8_t Red;
        uint8_t Alpha;
    } channels;
    uint32_t Raw;

    float GetAlpha() const
    {
        if (!channels.Alpha)
            return 0.0f;
        return static_cast<float>(channels.Alpha) / 255.0f;
    }

    void SetAlpha(float alpha)
    {
        channels.Alpha = static_cast<uint8_t>(static_cast<unsigned>(alpha * 255.0f));
    }

    void SetRGB(Color color)
    {
        channels.Red = static_cast<uint8_t>(color.Raw >> 16);
        channels.Green = static_cast<uint8_t>(color.Raw >> 8);
        channels.Blue = color.channels.Blue;
    }
};

template <class T>
struct Point
{
    T x;
    T y;
};

struct DisplacementMapFilter
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    DrawableImage* Map;
    Point<float> MapPoint;
    uint32_t ComponentX;
    uint32_t ComponentY;
    enum ModeType
    {
        Wrap,
        Clamp,
        Ignore,
        UseColor
    } Mode;
    float ScaleX;
    float ScaleY;
    Color FillColor;
};
}

namespace GFx
{
// src: PC_PDB_2019
struct ASStringNode
{
    const char* pData;
    ASStringNode* pLowercase;
    void* pManager;
    int RefCount;

    void ReleaseNode();
};

struct ASString
{
    ASStringNode* pNode;

    explicit ASString(ASStringNode* node) : pNode(node) { ++pNode->RefCount; }
    void Release()
    {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0)
            node->ReleaseNode();
    }

    void operator=(const char* text);
};

// src: reasoned layout of the interned empty string
struct ASStringManager
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    ASStringNode EmptyStringNode;
};

namespace AS3
{
namespace Instances
{
namespace fl_display
{
class BitmapData;
}
}

namespace InstanceTraits
{
class Traits;
}

struct StringManager
{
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
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    ASStringManager* pASStringManager;
};

struct VM
{
    uint64_t unk00;
    uint64_t unk08;
    StringManager* pStringManager;
};

// src: PC_PDB_2019
class Traits
{
public:
    void* Alloc() const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    VM* pVM;
};

namespace InstanceTraits
{
class Traits : public AS3::Traits
{
};
}

// src: PC_PDB_2019
template <unsigned Stat>
class RefCountBaseGC
{
    void ReleaseInternal() const;

public:
    void AddRef()
    {
        RefCount = (RefCount + 1) & 0x8fbfffff;
    }

    void Release()
    {
        if (RefCount & 0x3fffff)
        {
            --RefCount;
            ReleaseInternal();
        }
    }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t RefCount;
    uint32_t unk24;
};

class Object : public RefCountBaseGC<328>
{
public:
    InstanceTraits::Traits* pTraits;
    uint64_t unk30;
    uint64_t unk38;
};

// src: PC_PDB_2019
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    void Release()
    {
        if (pObject && !(reinterpret_cast<uintptr_t>(pObject) & 1))
            pObject->Release();
    }

    SPtr& operator=(const SPtr& other)
    {
        if (&other != this)
        {
            if (other.pObject)
                other.pObject->AddRef();
            if (pObject)
                pObject->Release();
            pObject = other.pObject;
        }
        return *this;
    }

    SPtr& SetPtr(T* object);

    void Pick(T* object)
    {
        if (object != pObject)
        {
            if (pObject)
            {
                if (reinterpret_cast<uintptr_t>(pObject) & 1)
                    pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
                else
                    pObject->Release();
            }
            pObject = object;
        }
    }

    T* pObject;
};

template <>
SPtr<Instances::fl_display::BitmapData>&
SPtr<Instances::fl_display::BitmapData>::SetPtr(Instances::fl_display::BitmapData* object);

// src: PC_PDB_2019
class Value
{
    void ReleaseWeakRef();
    void ReleaseInternal();

public:
    Value() : Flags(0), ValueData(0) {}
    void Release()
    {
        const uint32_t flags = Flags;
        const int kind = static_cast<int>(flags & 0x1f);
        if (kind > 9)
        {
            if (static_cast<uint8_t>(flags >> 9) & 1)
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }

    unsigned Flags;
    unsigned Bonus;
    uint64_t ValueData;
    uint64_t ClosureData;
};

namespace Instances
{
namespace fl_display
{
class BitmapData : public Object
{
public:
    Render::DrawableImage* getDrawableImageFromBitmapData(BitmapData* bitmapData);
};
}

namespace fl_geom
{
// src: reasoned layout of the map point coordinates
class Point : public Object
{
public:
    double x;
    double y;
};
}

namespace fl_filters
{
// src: PC_PDB_2019
class BitmapFilter : public Object
{
public:
    Render::DisplacementMapFilter* pFilter;
};

class DisplacementMapFilter : public BitmapFilter
{
protected:
    explicit DisplacementMapFilter(InstanceTraits::Traits& traits);

public:
    void clone(SPtr<BitmapFilter>& result);

    void alphaGet(double& result) const
    {
        result = pFilter->FillColor.GetAlpha();
    }

    void colorGet(uint32_t& result) const
    {
        Render::Color color = pFilter->FillColor;
        color.channels.Alpha = 0;
        result = color.Raw;
    }

    void componentXGet(uint32_t& result) const { result = pFilter->ComponentX; }
    void componentYGet(uint32_t& result) const { result = pFilter->ComponentY; }
    void scaleXGet(double& result) const { result = pFilter->ScaleX; }
    void scaleYGet(double& result) const { result = pFilter->ScaleY; }

    void alphaSet(const Value&, double alpha)
    {
        pFilter->FillColor.SetAlpha(static_cast<float>(alpha));
    }

    void colorSet(const Value&, uint32_t rgb)
    {
        Render::Color color;
        color.Raw = rgb;
        pFilter->FillColor.SetRGB(color);
    }

    void componentXSet(const Value&, uint32_t value) { pFilter->ComponentX = value; }
    void componentYSet(const Value&, uint32_t value) { pFilter->ComponentY = value; }

    void scaleXSet(const Value&, double value) { pFilter->ScaleX = static_cast<float>(value); }
    void scaleYSet(const Value&, double value) { pFilter->ScaleY = static_cast<float>(value); }

    void mapBitmapSet(const Value&, fl_display::BitmapData* bitmapData)
    {
        MapBitmap.SetPtr(bitmapData);
        Render::DrawableImage* image = 0;
        if (MapBitmap.pObject)
            image = bitmapData->getDrawableImageFromBitmapData(bitmapData);
        Render::DisplacementMapFilter* filter = pFilter;
        if (image)
            image->AddRef();
        if (filter->Map)
            filter->Map->Release();
        filter->Map = image;
    }

    void mapPointGet(SPtr<fl_geom::Point>& result)
    {
        result.pObject->x = pFilter->MapPoint.x;
        result.pObject->y = pFilter->MapPoint.y;
    }

    const char* getModeName() const
    {
        switch (pFilter->Mode)
        {
        case Render::DisplacementMapFilter::Wrap:
            return "wrap";
        case Render::DisplacementMapFilter::Clamp:
            return "clamp";
        case Render::DisplacementMapFilter::Ignore:
            return "ignore";
        case Render::DisplacementMapFilter::UseColor:
            return "color";
        default:
            return "wrap";
        }
    }

    static void mapPointSet(Render::DisplacementMapFilter& filter, const Value&, fl_geom::Point* point)
    {
        double x = 0.0;
        double y = 0.0;
        if (point)
        {
            x = point->x;
            y = point->y;
        }
        filter.MapPoint.x = static_cast<float>(x);
        filter.MapPoint.y = static_cast<float>(y);
    }

    static void modeSet(Render::DisplacementMapFilter& filter, const Value&, const ASString& mode)
    {
        const char* text = mode.pNode->pData;
        if (strcmp(text, "wrap") == 0 || strcmp(text, "clamp") == 0 || strcmp(text, "ignore") == 0)
            filter.Mode = Render::DisplacementMapFilter::Wrap;
        else
            filter.Mode = Render::DisplacementMapFilter::Wrap;
    }

    SPtr<fl_display::BitmapData> MapBitmap;
};

// src: PC_PDB_2019 0x1423df730
void DisplacementMapFilter::clone(SPtr<BitmapFilter>& result)
{
    InstanceTraits::Traits& traits = *pTraits;
    void* memory = traits.Alloc();
    DisplacementMapFilter* filter = memory ? fl_filters_DisplacementMapFilter_ctor_3(memory, traits) : 0;
    SPtr<fl_display::BitmapData> mapBitmap;
    ASString mode(&pTraits->pVM->pStringManager->pASStringManager->EmptyStringNode);

    double alpha;
    uint32_t color;
    uint32_t componentX;
    uint32_t componentY;
    alphaGet(alpha);
    colorGet(color);
    componentXGet(componentX);
    componentYGet(componentY);
    mapBitmap = MapBitmap;

    SPtr<fl_geom::Point> mapPoint;
    mapPointGet(mapPoint);
    mode = getModeName();

    double scaleX;
    double scaleY;
    scaleXGet(scaleX);
    scaleYGet(scaleY);

    Value tempResult;
    filter->alphaSet(tempResult, alpha);
    filter->colorSet(tempResult, color);
    filter->componentXSet(tempResult, componentX);
    filter->componentYSet(tempResult, componentY);

    filter->mapBitmapSet(tempResult, mapBitmap.pObject);

    Render::DisplacementMapFilter* renderFilter = filter->pFilter;
    mapPointSet(*renderFilter, tempResult, mapPoint.pObject);
    modeSet(*renderFilter, tempResult, mode);

    filter->scaleXSet(tempResult, scaleX);
    filter->scaleYSet(tempResult, scaleY);
    result.Pick(filter);
    tempResult.Release();
    mode.Release();
    mapBitmap.Release();
}
}
}
}
}
}
}   // namespace f4m_1423df730

// @f4 0x1423dfa80
// Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter::clone   as3_obj_filters_dropshadowfilter.cpp:275
namespace f4m_1423dfa90 {
struct Self;
struct Result;
void fl_filters_DropShadowFilter_clone(Self* self, Result** out);

// Clears the out pointer, lets the helper fill it, and returns it.
Result** fl_filters_DropShadowFilter_clone_2(Self* self, Result** out)
{
    *out = 0;
    fl_filters_DropShadowFilter_clone(self, out);
    return out;
}
}   // namespace f4m_1423dfa90

// @f4 0x1423dfd90
// Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter::clone   as3_obj_filters_glowfilter.cpp:217
namespace f4m_1423dfda0 {
struct Self;
struct Result;
void fl_filters_GlowFilter_clone(Self* self, Result** out);

// Clears the out pointer, lets the helper fill it, and returns it.
Result** fl_filters_GlowFilter_clone_2(Self* self, Result** out)
{
    *out = 0;
    fl_filters_GlowFilter_clone(self, out);
    return out;
}
}   // namespace f4m_1423dfda0

// @f4 0x1423dff70
// Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter::colorGet   as3_obj_filters_displacementmapfilter.cpp:101
namespace f4m_1423dff80 {
struct Color_1423dff80 { unsigned char rgb[3], alpha; };
struct Data_1423dff80 { unsigned char unknown[0x3c]; Color_1423dff80 color; };
struct Binding_1423dff80 { unsigned char unknown[0x40]; Data_1423dff80* data; };

void fl_filters_DisplacementMapFilter_colorGet(Binding_1423dff80* self, Color_1423dff80* result)
{
    Color_1423dff80 color = self->data->color;
    color.alpha = 0;
    *result = color;
}
}   // namespace f4m_1423dff80

// @f4 0x1423dff90
// Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter::colorGet   as3_obj_filters_dropshadowfilter.cpp:143
namespace f4m_1423dffa0 {
namespace Scaleform {
typedef unsigned long UInt32;
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    uint32_t unk30;
    uint32_t color;
};

namespace AS3 {

namespace Instances {
namespace fl_filters {

class DropShadowFilter
{
public:
    void colorGet(UInt32& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "color" (property getter of the ActionScript class flash.filters.DropShadowFilter)
void DropShadowFilter::colorGet(UInt32& result)
{
    result = pFilter->color & 0x00FFFFFF;       // without the alpha channel
}

}
}
}
}
}
}   // namespace f4m_1423dffa0

// @f4 0x1423dffa0
// Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter::colorGet   as3_obj_filters_glowfilter.cpp:118
namespace f4m_1423dffb0 {
namespace Scaleform {
typedef unsigned long UInt32;
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    uint32_t unk30;
    uint32_t color;
};

namespace AS3 {

namespace Instances {
namespace fl_filters {

class GlowFilter
{
public:
    void colorGet(UInt32& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "color" (property getter of the ActionScript class flash.filters.GlowFilter)
void GlowFilter::colorGet(UInt32& result)
{
    result = pFilter->color & 0x00FFFFFF;       // without the alpha channel
}

}
}
}
}
}
}   // namespace f4m_1423dffb0

// @f4 0x1423dffb0
// Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter::colorSet   as3_obj_filters_displacementmapfilter.cpp:109
namespace f4m_1423dffc0 {
namespace Scaleform {
typedef unsigned long UInt32;
namespace GFx {

// A colour: its four channels, or all of them as one number.
union Color
{
    void SetRgb(uint32_t rgb)
    {
        channels.red = static_cast<uint8_t>(rgb >> 16);
        channels.green = static_cast<uint8_t>(rgb >> 8);
        channels.blue = static_cast<uint8_t>(rgb);
    }

    struct
    {
        uint8_t blue, green, red, alpha;
    } channels;
    uint32_t raw;
};

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30;
    uint32_t unk38;
    Color color;
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_filters {

class DisplacementMapFilter
{
public:
    void colorSet(Value& result, UInt32 value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "color" (property setter of the ActionScript class flash.filters.DisplacementMapFilter)
void DisplacementMapFilter::colorSet(Value&, UInt32 value)
{
    pFilter->color.SetRgb(value);       // the alpha channel is a property of its own
}

}
}
}
}
}
}   // namespace f4m_1423dffc0

// @f4 0x1423dffd0
// Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter::colorSet   as3_obj_filters_dropshadowfilter.cpp:150
namespace f4m_1423dffe0 {
namespace Scaleform {
typedef unsigned long UInt32;
namespace GFx {

// A colour: its four channels, or all of them as one number.
union Color
{
    void SetRgb(uint32_t rgb)
    {
        const uint8_t alpha = channels.alpha;
        raw = rgb;
        channels.alpha = alpha;
    }

    struct
    {
        uint8_t blue, green, red, alpha;
    } channels;
    uint32_t raw;
};

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    uint32_t unk30;
    Color color;
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_filters {

class DropShadowFilter
{
public:
    void colorSet(Value& result, UInt32 value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "color" (property setter of the ActionScript class flash.filters.DropShadowFilter)
void DropShadowFilter::colorSet(Value&, UInt32 value)
{
    pFilter->color.SetRgb(value);       // the alpha channel is a property of its own
}

}
}
}
}
}
}   // namespace f4m_1423dffe0

// @f4 0x1423dffe0
// Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter::colorSet   as3_obj_filters_glowfilter.cpp:125
namespace f4m_1423dfff0 {
namespace Scaleform {
typedef unsigned long UInt32;
namespace GFx {

// A colour: its four channels, or all of them as one number.
union Color
{
    void SetRgb(uint32_t rgb)
    {
        const uint8_t alpha = channels.alpha;
        raw = rgb;
        channels.alpha = alpha;
    }

    struct
    {
        uint8_t blue, green, red, alpha;
    } channels;
    uint32_t raw;
};

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    uint32_t unk30;
    Color color;
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_filters {

class GlowFilter
{
public:
    void colorSet(Value& result, UInt32 value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "color" (property setter of the ActionScript class flash.filters.GlowFilter)
void GlowFilter::colorSet(Value&, UInt32 value)
{
    pFilter->color.SetRgb(value);       // the alpha channel is a property of its own
}

}
}
}
}
}
}   // namespace f4m_1423dfff0

// @f4 0x1423dfff0
// Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter::componentXGet   as3_obj_filters_displacementmapfilter.cpp:117
namespace f4m_1423e0000 {
namespace Scaleform {
typedef unsigned long UInt32;
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20;
    uint32_t componentX;
};

namespace AS3 {

namespace Instances {
namespace fl_filters {

class DisplacementMapFilter
{
public:
    void componentXGet(UInt32& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "componentX" (property getter of the ActionScript class flash.filters.DisplacementMapFilter)
void DisplacementMapFilter::componentXGet(UInt32& result)
{
    result = pFilter->componentX;
}

}
}
}
}
}
}   // namespace f4m_1423e0000

// @f4 0x1423e0000
// Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter::componentXSet   as3_obj_filters_displacementmapfilter.cpp:123
namespace f4m_1423e0010 {
struct Data_1423e0010 { unsigned char unknown[0x28]; unsigned value; };
struct Owner_1423e0010 { unsigned char unknown[0x40]; Data_1423e0010* data; };

void fl_filters_DisplacementMapFilter_componentXSet(Owner_1423e0010* self, void*, unsigned value)
{
    self->data->value = value;
}
}   // namespace f4m_1423e0010

// @f4 0x1423e0010
// Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter::componentYGet   as3_obj_filters_displacementmapfilter.cpp:130
namespace f4m_1423e0020 {
namespace Scaleform {
typedef unsigned long UInt32;
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20;
    uint32_t unk28;
    uint32_t componentY;
};

namespace AS3 {

namespace Instances {
namespace fl_filters {

class DisplacementMapFilter
{
public:
    void componentYGet(UInt32& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "componentY" (property getter of the ActionScript class flash.filters.DisplacementMapFilter)
void DisplacementMapFilter::componentYGet(UInt32& result)
{
    result = pFilter->componentY;
}

}
}
}
}
}
}   // namespace f4m_1423e0020

// @f4 0x1423e0020
// Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter::componentYSet   as3_obj_filters_displacementmapfilter.cpp:136
namespace f4m_1423e0030 {
struct Data_1423e0030 { unsigned char unknown[0x2c]; unsigned value; };
struct Owner_1423e0030 { unsigned char unknown[0x40]; Data_1423e0030* data; };

void fl_filters_DisplacementMapFilter_componentYSet(Owner_1423e0030* self, void*, unsigned value)
{
    self->data->value = value;
}
}   // namespace f4m_1423e0030

// @f4 0x1423e0030
// Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter::distanceGet   as3_obj_filters_bevelfilter.cpp:134
namespace f4m_1423e0040 {
// The scale applied to the object's value.  src: reasoned name
extern "C" float DAT_142c54428;

// The part of the object's virtual table this routine reaches.  src: reasoned name
struct SelfVtbl
{
    char pad000[0xa0];
    void* (*m_pfnA0)(void* aSelf);  // 0xa0
};

// The object.  src: reasoned name
struct Self
{
    SelfVtbl* m_pVtbl;  // 0x00
};

// The returned object.  src: reasoned name
struct Object
{
    char pad000[0x3c];
    float m_f3c;  // 0x3c
};

// Stores the scaled value as a double.
// src: reasoned name
void fl_filters_BevelFilter_distanceGet(Self* self, double* a2)
{
    Object* obj = (Object*)self->m_pVtbl->m_pfnA0(self);
    *a2 = (double)(obj->m_f3c * 0.05f);
}
}   // namespace f4m_1423e0040

// @f4 0x1423e0060
// Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter::distanceGet   as3_obj_filters_dropshadowfilter.cpp:158
namespace f4m_1423e0070 {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30;
    uint32_t unk38;
    float distance;
};

namespace AS3 {

namespace Instances {
namespace fl_filters {

class DropShadowFilter
{
public:
    void distanceGet(double& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "distance" (property getter of the ActionScript class flash.filters.DropShadowFilter)
void DropShadowFilter::distanceGet(double& result)
{
    result = pFilter->distance * 0.05f;
}

}
}
}
}
}
}   // namespace f4m_1423e0070

// @f4 0x1423e0080
// Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter::distanceSet   as3_obj_filters_bevelfilter.cpp:140
namespace f4m_1423e0090 {
extern float DAT_142c5b754;

extern "C" float cosf_f(float);
extern "C" float sinf_f(float);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    unsigned long Flags;
    uint8_t pad08[8 - sizeof(unsigned long)];
    uint64_t Bonus;
    uint64_t value;
};

namespace Instances
{
namespace fl_filters
{
class BevelFilterData
{
public:
    uint8_t pad00[0x28];
    float x;
    float y;
    uint8_t pad30[0xC];
    float magnitude;
    float angle;
};

class BevelFilter
{
public:
    void** vtable;

    BevelFilterData* getData()
    {
        return ((BevelFilterData* (__fastcall*)(BevelFilter*))vtable[0xa0 / 8])(this);
    }

    void distanceSet(const Value& result, double value);
};

// src: PC_PDB_2019 0x1423e0090
void BevelFilter::distanceSet(const Value& result, double value)
{
    BevelFilterData* data = getData();
    float angle = data->angle;
    float magnitude = (float)value * DAT_142c5b754;
    data = getData();
    data->angle = angle;
    data->magnitude = magnitude;
    float x = cosf_f(angle) * magnitude;
    float y = sinf_f(angle) * magnitude;
    data->x = x;
    data->y = y;
}
}
}
}
}
}
}   // namespace f4m_1423e0090

// @f4 0x1423e0120
// Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter::distanceSet   as3_obj_filters_dropshadowfilter.cpp:164
namespace f4m_1423e0130 {
extern "C" float cosf_f(float x);
extern "C" float sinf_f(float x);
extern "C" float DAT_142c5b754;

struct Cls_1423e0130 {
    uint8_t unk00[0x40];
    void* unk40;
};

struct Cls_1423e0130_inner {
    uint8_t unk00[0x28];
    float volatile unk28;
    float volatile unk2c;
    uint8_t unk30[0xc];
    float volatile unk3c;
    float volatile unk40;
};

extern "C" void fl_filters_DropShadowFilter_distanceSet(Cls_1423e0130* self, double a2, double a3)
{
    Cls_1423e0130_inner* rbx = static_cast<Cls_1423e0130_inner*>(self->unk40);
    float xmm7 = rbx->unk40;
    rbx->unk40 = xmm7;
    float xmm8 = static_cast<float>(a3) * DAT_142c5b754;
    rbx->unk3c = xmm8;
    float xmm6 = cosf_f(xmm7) * xmm8;
    float s = sinf_f(xmm7) * xmm8;
    rbx->unk28 = xmm6;
    rbx->unk2c = s;
}
}   // namespace f4m_1423e0130

// @f4 0x1423e01a0
// Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter::hideObjectGet   as3_obj_filters_dropshadowfilter.cpp:171
namespace f4m_1423e01b0 {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    enum { Flag_HideObject = 0x40 };

    uint64_t unk00, unk08, unk10;
    uint32_t flags;
};

namespace AS3 {

namespace Instances {
namespace fl_filters {

class DropShadowFilter
{
public:
    void hideObjectGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "hideObject" (property getter of the ActionScript class flash.filters.DropShadowFilter)
void DropShadowFilter::hideObjectGet(bool& result)
{
    result = (pFilter->flags & FilterParameters::Flag_HideObject) != 0;
}

}
}
}
}
}
}   // namespace f4m_1423e01b0

// @f4 0x1423e01b0
// Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter::hideObjectSet   as3_obj_filters_dropshadowfilter.cpp:177
namespace f4m_1423e01c0 {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    enum { Flag_HideObject = 0x40 };

    uint64_t unk00, unk08, unk10;
    uint32_t flags;
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_filters {

class DropShadowFilter
{
public:
    void hideObjectSet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "hideObject" (property setter of the ActionScript class flash.filters.DropShadowFilter)
void DropShadowFilter::hideObjectSet(const Value&, bool value)
{
    // The game only ever sets the flag; false leaves it as it is.
    pFilter->flags |= value ? FilterParameters::Flag_HideObject : 0;
}

}
}
}
}
}
}   // namespace f4m_1423e01c0

// @f4 0x1423e01c0
// Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter::highlightAlphaGet   as3_obj_filters_bevelfilter.cpp:147
namespace f4m_1423e01d0 {
// A colour of four bytes: red, green, blue, alpha.
struct Color32_1423e01d0
{
	unsigned char r;  // 00
	unsigned char g;  // 01
	unsigned char b;  // 02
	unsigned char a;  // 03
};

// The record the owner hands out from its twenty-first virtual function: two colours at +0x34 and +0x38.
struct ColorRecord_1423e01d0
{
	void* m_00;                     // 00
	void* m_08;                     // 08
	void* m_10;                     // 10
	void* m_18;                     // 18
	void* m_20;                     // 20
	void* m_28;                     // 28
	unsigned int m_30;              // 30
	Color32_1423e01d0 m_color34;    // 34
	Color32_1423e01d0 m_color38;    // 38
};

// An object whose record comes from virtual slot 20.
struct ColorOwner_1423e01d0
{
	virtual void Slot00();
	virtual void Slot01();
	virtual void Slot02();
	virtual void Slot03();
	virtual void Slot04();
	virtual void Slot05();
	virtual void Slot06();
	virtual void Slot07();
	virtual void Slot08();
	virtual void Slot09();
	virtual void Slot10();
	virtual void Slot11();
	virtual void Slot12();
	virtual void Slot13();
	virtual void Slot14();
	virtual void Slot15();
	virtual void Slot16();
	virtual void Slot17();
	virtual void Slot18();
	virtual void Slot19();
	virtual ColorRecord_1423e01d0* GetRecord();
};

// Hands back the alpha of the owner's second colour as a fraction of 255.
void fl_filters_BevelFilter_highlightAlphaGet(ColorOwner_1423e01d0* a_owner, double* a_result)
{
	*a_result = a_owner->GetRecord()->m_color38.a / 255.0;
}
}   // namespace f4m_1423e01d0

// @f4 0x1423e01f0
// Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter::highlightAlphaSet   as3_obj_filters_bevelfilter.cpp:153
namespace f4m_1423e0200 {
extern double DAT_142d264f8;

struct Result
{
    uint8_t unknown000[0x3b];
    uint8_t unknown03b;
};

struct Object
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual Result* unknown0a0(uint32_t index, double scale);
};

void fl_filters_BevelFilter_highlightAlphaSet(Object* object, uint32_t index, double scale)
{
    scale *= DAT_142d264f8;
    int64_t value = (int64_t)scale;
    Result* result = object->unknown0a0(index, scale);
    result->unknown03b = (uint8_t)value;
}
}   // namespace f4m_1423e0200

// @f4 0x1423e0220
// Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter::highlightColorGet   as3_obj_filters_bevelfilter.cpp:160
namespace f4m_1423e0230 {
class DispatchInterface1423e0230_c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t fl_filters_BevelFilter_highlightColorGet(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface1423e0230_c*>(arg1)->Invoke();
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x38);
    *reinterpret_cast<uint32_t*>(arg2) = (value3 & 0xffffff);
    return callResult1;
}
}   // namespace f4m_1423e0230

// @f4 0x1423e0250
// Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter::highlightColorSet   as3_obj_filters_bevelfilter.cpp:167
namespace f4m_1423e0260 {
struct BSRecord {
    uint8_t pad[0x38];
    union {
        uint32_t value;
        struct {
            uint8_t valueBytes[3];
            uint8_t flags;
        };
    };
};

class BSRecordOwner {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual BSRecord* GetRecord();
};

BSRecord* fl_filters_BevelFilter_highlightColorSet(BSRecordOwner* self, int unused, uint32_t value)
{
    BSRecord* record = self->GetRecord();
    uint8_t savedFlags = record->flags;
    record->value = value;
    record->flags = savedFlags;
    return record;
}
}   // namespace f4m_1423e0260

// @f4 0x1423e0280
// Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter::innerGet   as3_obj_filters_dropshadowfilter.cpp:184
namespace f4m_1423e0290 {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    enum { Flag_Inner = 0x20 };

    uint64_t unk00, unk08, unk10;
    uint32_t flags;
};

namespace AS3 {

namespace Instances {
namespace fl_filters {

class DropShadowFilter
{
public:
    void innerGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "inner" (property getter of the ActionScript class flash.filters.DropShadowFilter)
void DropShadowFilter::innerGet(bool& result)
{
    result = (pFilter->flags & FilterParameters::Flag_Inner) != 0;
}

}
}
}
}
}
}   // namespace f4m_1423e0290

// @f4 0x1423e0290
// Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter::innerGet   as3_obj_filters_glowfilter.cpp:133
namespace f4m_1423e02a0 {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    enum { Flag_Inner = 0x20 };

    uint64_t unk00, unk08, unk10;
    uint32_t flags;
};

namespace AS3 {

namespace Instances {
namespace fl_filters {

class GlowFilter
{
public:
    void innerGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "inner" (property getter of the ActionScript class flash.filters.GlowFilter)
void GlowFilter::innerGet(bool& result)
{
    result = (pFilter->flags & FilterParameters::Flag_Inner) != 0;
}

}
}
}
}
}
}   // namespace f4m_1423e02a0

// @f4 0x1423e02a0
// Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter::innerSet   as3_obj_filters_dropshadowfilter.cpp:190
namespace f4m_1423e02b0 {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    enum { Flag_Inner = 0x20 };

    uint64_t unk00, unk08, unk10;
    uint32_t flags;
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_filters {

class DropShadowFilter
{
public:
    void innerSet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "inner" (property setter of the ActionScript class flash.filters.DropShadowFilter)
void DropShadowFilter::innerSet(const Value&, bool value)
{
    // The game only ever sets the flag; false leaves it as it is.
    pFilter->flags |= value ? FilterParameters::Flag_Inner : 0;
}

}
}
}
}
}
}   // namespace f4m_1423e02b0

// @f4 0x1423e02b0
// Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter::innerSet   as3_obj_filters_glowfilter.cpp:139
namespace f4m_1423e02c0 {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    enum { Flag_Inner = 0x20 };

    uint64_t unk00, unk08, unk10;
    uint32_t flags;
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_filters {

class GlowFilter
{
public:
    void innerSet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "inner" (property setter of the ActionScript class flash.filters.GlowFilter)
void GlowFilter::innerSet(const Value&, bool value)
{
    // The game only ever sets the flag; false leaves it as it is.
    pFilter->flags |= value ? FilterParameters::Flag_Inner : 0;
}

}
}
}
}
}
}   // namespace f4m_1423e02c0

// @f4 0x1423e02c0
// Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter::knockoutGet   as3_obj_filters_bevelfilter.cpp:175
namespace f4m_1423e02d0 {
class DispatchInterface1423e02d0_c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t fl_filters_BevelFilter_knockoutGet(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface1423e02d0_c*>(arg1)->Invoke();
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x18);
    *reinterpret_cast<uint8_t*>(arg2) = (static_cast<uint8_t>((value3 >> 4)) & 1);
    return callResult1;
}
}   // namespace f4m_1423e02d0

// @f4 0x1423e02f0
// Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter::knockoutGet   as3_obj_filters_dropshadowfilter.cpp:197
namespace f4m_1423e0300 {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    enum { Flag_Knockout = 0x10 };

    uint64_t unk00, unk08, unk10;
    uint32_t flags;
};

namespace AS3 {

namespace Instances {
namespace fl_filters {

class DropShadowFilter
{
public:
    void knockoutGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "knockout" (property getter of the ActionScript class flash.filters.DropShadowFilter)
void DropShadowFilter::knockoutGet(bool& result)
{
    result = (pFilter->flags & FilterParameters::Flag_Knockout) != 0;
}

}
}
}
}
}
}   // namespace f4m_1423e0300

// @f4 0x1423e0300
// Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter::knockoutGet   as3_obj_filters_glowfilter.cpp:146
namespace f4m_1423e0310 {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    enum { Flag_Knockout = 0x10 };

    uint64_t unk00, unk08, unk10;
    uint32_t flags;
};

namespace AS3 {

namespace Instances {
namespace fl_filters {

class GlowFilter
{
public:
    void knockoutGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "knockout" (property getter of the ActionScript class flash.filters.GlowFilter)
void GlowFilter::knockoutGet(bool& result)
{
    result = (pFilter->flags & FilterParameters::Flag_Knockout) != 0;
}

}
}
}
}
}
}   // namespace f4m_1423e0310

// @f4 0x1423e0310
// Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter::knockoutSet   as3_obj_filters_bevelfilter.cpp:181
namespace f4m_1423e0320 {
struct FUN_1423e0320_Entry
{
    uint8_t  unk00[0x18];
    uint32_t flags; // 0x18
};

// Reasoned: adds flag 0x10 to the looked-up entry when asked.
class FUN_1423e0320_Table
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();    virtual FUN_1423e0320_Entry* Get(void* key); // 0xa0

    void fl_filters_BevelFilter_knockoutSet(void* key, bool set);
};

void FUN_1423e0320_Table::fl_filters_BevelFilter_knockoutSet(void* key, bool set)
{
    Get(key)->flags |= set ? 0x10 : 0;
}
}   // namespace f4m_1423e0320

// @f4 0x1423e0340
// Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter::knockoutSet   as3_obj_filters_dropshadowfilter.cpp:203
namespace f4m_1423e0350 {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    enum { Flag_Knockout = 0x10 };

    uint64_t unk00, unk08, unk10;
    uint32_t flags;
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_filters {

class DropShadowFilter
{
public:
    void knockoutSet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "knockout" (property setter of the ActionScript class flash.filters.DropShadowFilter)
void DropShadowFilter::knockoutSet(const Value&, bool value)
{
    // The game only ever sets the flag; false leaves it as it is.
    pFilter->flags |= value ? FilterParameters::Flag_Knockout : 0;
}

}
}
}
}
}
}   // namespace f4m_1423e0350

// @f4 0x1423e0350
// Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter::knockoutSet   as3_obj_filters_glowfilter.cpp:152
namespace f4m_1423e0360 {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    enum { Flag_Knockout = 0x10 };

    uint64_t unk00, unk08, unk10;
    uint32_t flags;
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_filters {

class GlowFilter
{
public:
    void knockoutSet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "knockout" (property setter of the ActionScript class flash.filters.GlowFilter)
void GlowFilter::knockoutSet(const Value&, bool value)
{
    // The game only ever sets the flag; false leaves it as it is.
    pFilter->flags |= value ? FilterParameters::Flag_Knockout : 0;
}

}
}
}
}
}
}   // namespace f4m_1423e0360

// @f4 0x1423e0360
// Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter::mapBitmapGet   as3_obj_filters_displacementmapfilter.cpp:282
namespace f4m_1423e0370 {
struct Self;
struct Result;
void fl_filters_DisplacementMapFilter_mapBitmapGet(Self* self, Result** out);

// Clears the out pointer, lets the helper fill it, and returns it.
Result** fl_filters_DisplacementMapFilter_mapBitmapGet_2(Self* self, Result** out)
{
    *out = 0;
    fl_filters_DisplacementMapFilter_mapBitmapGet(self, out);
    return out;
}
}   // namespace f4m_1423e0370

// @f4 0x1423e0380
// Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter::mapBitmapGet   as3_obj_filters_displacementmapfilter.cpp:143
namespace f4m_1423e0390 {
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(void*);

class RefPointed_1423e0390 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    uint32_t unk20;
};

class Holder_1423e0390 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    RefPointed_1423e0390* m_48;

    void fl_filters_DisplacementMapFilter_mapBitmapGet(RefPointed_1423e0390** dst);
};

void Holder_1423e0390::fl_filters_DisplacementMapFilter_mapBitmapGet(RefPointed_1423e0390** dst)
{
    if (&m_48 == dst)
        return;
    RefPointed_1423e0390* src = m_48;
    if (src)
        src->unk20 = (src->unk20 + 1) & 0x8FBFFFFF;
    RefPointed_1423e0390* old = *dst;
    if (old) {
        if ((uintptr_t)old & 1) {
            *dst = (RefPointed_1423e0390*)((uintptr_t)old - 1);
            goto assign;
        }
        if (old->unk20 & 0x3FFFFF) {
            old->unk20 = old->unk20 - 1;
            AS3_RefCountBaseGC_ReleaseInternal(old);
        }
    }
assign:
    *dst = m_48;
}
}   // namespace f4m_1423e0390

// @f4 0x1423e0400
// Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter::mapBitmapSet   as3_obj_filters_displacementmapfilter.cpp:149
namespace f4m_1423e0410 {
struct DisplayObject;

struct RenderNode {
    virtual void Destroy();
    virtual void AddRef();
    virtual void Release();
};

struct DisplayPointer {
    DisplayObject* object;
    DisplayPointer& AS3_SPtr_SetPtr(DisplayObject* source);
};

RenderNode* fl_display_BitmapData_getDrawableImageFromBitmapData(DisplayObject* owner, DisplayObject* source);

struct RenderBinding {
    uint64_t bindingState[3];
    RenderNode* node;

    void SetNode(RenderNode* replacement)
    {
        if (replacement)
            replacement->AddRef();
        if (node)
            node->Release();
        node = replacement;
    }
};

struct DisplayBinding {
    uint64_t displayState[8];
    RenderBinding* renderBinding;
    DisplayPointer source;

    void fl_filters_DisplacementMapFilter_mapBitmapSet(void*, DisplayObject* display);
};

void DisplayBinding::fl_filters_DisplacementMapFilter_mapBitmapSet(void*, DisplayObject* display)
{
    RenderBinding* binding;
    source.AS3_SPtr_SetPtr(display);
    RenderNode* replacement = 0;
    if (source.object)
        replacement = fl_display_BitmapData_getDrawableImageFromBitmapData(display, display);
    binding = renderBinding;
    binding->SetNode(replacement);
}
}   // namespace f4m_1423e0410

// @f4 0x1423e04c0
// Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter::mapPointGet   as3_obj_filters_displacementmapfilter.cpp:164
namespace f4m_1423e04d0 {
namespace Scaleform {
namespace GFx {

struct FilterOffset
{
    float x, y;
};

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FilterOffset offset;
};

namespace AS3 {

// Counted pointer to an ActionScript object.
template <class T>
class SPtr
{
public:
    SPtr& SetPtr(T* object);

    T* pObject;
};

namespace Instances { namespace fl_geom {
class Point
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    double x;
    double y;
};
} }

namespace Instances {
namespace fl_geom { class Point; }
namespace fl_filters {

class DisplacementMapFilter
{
public:
    void mapPointGet(SPtr<fl_geom::Point>& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "mapPoint" (property getter of the ActionScript class flash.filters.DisplacementMapFilter)
void DisplacementMapFilter::mapPointGet(SPtr<fl_geom::Point>& result)
{
    const FilterParameters* const filter = pFilter;
    fl_geom::Point* const point = result.pObject;
    point->x = filter->offset.x;
    point->y = filter->offset.y;
}

}
}
}
}
}
}   // namespace f4m_1423e04d0

// @f4 0x1423e04f0
// Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter::mapPointSet   as3_obj_filters_displacementmapfilter.cpp:171
namespace f4m_1423e0500 {
namespace Scaleform {
namespace GFx {

struct FilterOffset
{
    FilterOffset(float newX, float newY) : x(newX), y(newY) {}
    FilterOffset& operator=(const FilterOffset& other)
    {
        x = other.x;
        y = other.y;
        return *this;
    }

    float x, y;
};

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FilterOffset offset;
};

namespace AS3 {

class Value;

namespace Instances { namespace fl_geom {
class Point
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    double x;
    double y;
};
} }

namespace Instances {
namespace fl_geom { class Point; }
namespace fl_filters {

class DisplacementMapFilter
{
public:
    void mapPointSet(const Value& result, fl_geom::Point* value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "mapPoint" (property setter of the ActionScript class flash.filters.DisplacementMapFilter)
void DisplacementMapFilter::mapPointSet(const Value&, fl_geom::Point* value)
{
    FilterParameters* const filter = pFilter;
    if (value)
        filter->offset = FilterOffset(static_cast<float>(value->x), static_cast<float>(value->y));
    else
        memset(&filter->offset, 0, sizeof(filter->offset));
}

}
}
}
}
}
}   // namespace f4m_1423e0500

// @f4 0x1423e0520
// Scaleform::GFx::AS3::Instances::fl_filters::ColorMatrixFilter::matrixGet   as3_obj_filters_colormatrixfilter.cpp:115
namespace f4m_1423e0530 {
struct Self;
struct Result;
void fl_filters_ColorMatrixFilter_matrixGet(Self* self, Result** out);

// Clears the out pointer, lets the helper fill it, and returns it.
Result** fl_filters_ColorMatrixFilter_matrixGet_2(Self* self, Result** out)
{
    *out = 0;
    fl_filters_ColorMatrixFilter_matrixGet(self, out);
    return out;
}
}   // namespace f4m_1423e0530

// @f4 0x1423e06f0
// Scaleform::GFx::AS3::Instances::fl_filters::ColorMatrixFilter::matrixSet   as3_obj_filters_colormatrixfilter.cpp:73
namespace f4m_1423e0700 {
namespace Scaleform {
namespace Render {

class ColorMatrixFilter {
public:
    unsigned char pad00[0x18];
    float Matrix[20];
};

}  // namespace Render

namespace GFx {
namespace AS3 {

class CheckResult {
public:
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
    bool Result;
};

class Value {
public:
    unsigned char pad00[0x20];
    CheckResult Convert2Number(double& result) const;
};

namespace Impl {

class SparseArray {
public:
    size_t Length;
    const Value& At(size_t index) const;
};

}  // namespace Impl

namespace Instances {
namespace fl {

class Object {
public:
    unsigned char pad00[0x40];
};

class Array : public Object {
public:
    Impl::SparseArray SA;
};

}  // namespace fl

namespace fl_filters {

class BitmapFilter {
public:
    unsigned char pad00[0x40];
    Render::ColorMatrixFilter* FilterData;
};

class ColorMatrixFilter : public BitmapFilter {
public:
    void matrixSet(const Value& result, fl::Array* value);
};

// src: PC_PDB_2019 0x1423e0700
void ColorMatrixFilter::matrixSet(const Value& result, fl::Array* value) {
    (void)result;
    if (value) {
        Render::ColorMatrixFilter* filter = FilterData;
        for (unsigned int i = 0; i < value->SA.Length; ++i) {
            double n;
            if (!value->SA.At(i).Convert2Number(n)) {
                break;
            }
            if (i < 20) {
                float f = static_cast<float>(n);
                unsigned int row = i / 5;
                unsigned int col = i % 5;
                unsigned int idx;
                if (col == 4) {
                    f /= 255.0f;
                    idx = row + 16;
                } else {
                    idx = i - row;
                }
                filter->Matrix[idx] = f;
            }
        }
    }
}

}  // namespace fl_filters
}  // namespace Instances
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1423e0700

// @f4 0x1423e07b0
// Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter::modeGet   as3_obj_filters_displacementmapfilter.cpp:181
namespace f4m_1423e07c0 {
namespace Scaleform {
namespace GFx {

class ASString
{
public:
    void operator=(const char* text);

    void* pNode;
};

// The filter as the renderer uses it.
class FilterParameters
{
public:
    enum { Mode_Wrap, Mode_Clamp, Mode_Ignore, Mode_Color };

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    uint32_t mode;
};

// The ActionScript name of a displacement mode.
inline const char* GetModeName(uint32_t mode)
{
    switch (mode)
    {
    case FilterParameters::Mode_Wrap:
        return "wrap";
    case FilterParameters::Mode_Clamp:
        return "clamp";
    case FilterParameters::Mode_Ignore:
        return "ignore";
    case FilterParameters::Mode_Color:
        return "color";
    }
    return "wrap";
}

namespace AS3 {

namespace Instances {
namespace fl_filters {

class DisplacementMapFilter
{
public:
    void modeGet(ASString& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "mode" (property getter of the ActionScript class flash.filters.DisplacementMapFilter)
void DisplacementMapFilter::modeGet(ASString& result)
{
    result = GetModeName(pFilter->mode);
}

}
}
}
}
}
}   // namespace f4m_1423e07c0

// @f4 0x1423e0810
// Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter::modeSet   as3_obj_filters_displacementmapfilter.cpp:196
namespace f4m_1423e0820 {
namespace Scaleform {
namespace GFx {

struct ASStringNode
{
    const char* pData;
};

class ASString
{
public:
    const char* ToCStr() const { return pNode->pData; }
    bool operator==(const char* text) const { return strcmp(ToCStr(), text) == 0; }

    ASStringNode* pNode;
};

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    uint32_t mode;
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_filters {

class DisplacementMapFilter
{
public:
    void modeSet(const Value& result, const ASString& value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "mode" (property setter of the ActionScript class flash.filters.DisplacementMapFilter)
void DisplacementMapFilter::modeSet(const Value&, const ASString& value)
{
    // Every name stores the first mode.
    if (value == "wrap")
        pFilter->mode = 0;
    else if (value == "clamp")
        pFilter->mode = 0;
    else if (value == "ignore")
        pFilter->mode = 0;
    else if (value == "color")
        pFilter->mode = 0;
    else
        pFilter->mode = 0;
}

}
}
}
}
}
}   // namespace f4m_1423e0820

// @f4 0x1423e08e0
// Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter::qualityGet   as3_obj_filters_bevelfilter.cpp:188
namespace f4m_1423e08f0 {
class DispatchInterface1423e08f0_c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t fl_filters_BevelFilter_qualityGet(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface1423e08f0_c*>(arg1)->Invoke();
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x1c);
    *reinterpret_cast<uint32_t*>(arg2) = value3;
    return callResult1;
}
}   // namespace f4m_1423e08f0

// @f4 0x1423e0900
// Scaleform::GFx::AS3::Instances::fl_filters::BlurFilter::qualityGet   as3_obj_filters_blurfilter.cpp:85
namespace f4m_1423e0910 {
struct Data_1423e0910 { unsigned char unknown[0x1c]; unsigned value; };
struct Owner_1423e0910 { unsigned char unknown[0x40]; Data_1423e0910* data; };

void fl_filters_BlurFilter_qualityGet(const Owner_1423e0910* self, unsigned* result)
{
    *result = self->data->value;
}
}   // namespace f4m_1423e0910

// @f4 0x1423e0910
// Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter::qualityGet   as3_obj_filters_dropshadowfilter.cpp:210
namespace f4m_1423e0920 {
struct Data_1423e0920 { unsigned char unknown[0x1c]; unsigned value; };
struct Owner_1423e0920 { unsigned char unknown[0x40]; Data_1423e0920* data; };

void fl_filters_DropShadowFilter_qualityGet(const Owner_1423e0920* self, unsigned* result)
{
    *result = self->data->value;
}
}   // namespace f4m_1423e0920

// @f4 0x1423e0920
// Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter::qualityGet   as3_obj_filters_glowfilter.cpp:159
namespace f4m_1423e0930 {
struct Data_1423e0930 { unsigned char unknown[0x1c]; unsigned value; };
struct Owner_1423e0930 { unsigned char unknown[0x40]; Data_1423e0930* data; };

void fl_filters_GlowFilter_qualityGet(const Owner_1423e0930* self, unsigned* result)
{
    *result = self->data->value;
}
}   // namespace f4m_1423e0930

// @f4 0x1423e0930
// Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter::qualitySet   as3_obj_filters_bevelfilter.cpp:194
namespace f4m_1423e0940 {
class DispatchInterface1423e0940_15 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual uint64_t Invoke() = 0;
};

void fl_filters_BevelFilter_qualitySet(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface1423e0940_15*>(arg1)->Invoke();
    *reinterpret_cast<uint32_t*>(callResult1 + 0x1c) = (static_cast<uint32_t>(arg3) < 15) ? static_cast<uint32_t>(arg3) : 15;
    return;
}
}   // namespace f4m_1423e0940

// @f4 0x1423e0960
// Scaleform::GFx::AS3::Instances::fl_filters::BlurFilter::qualitySet   as3_obj_filters_blurfilter.cpp:91
namespace f4m_1423e0970 {
namespace Scaleform {
typedef long SInt32;
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10;
    uint32_t unk18;
    unsigned int passes;
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_filters {

class BlurFilter
{
public:
    void qualitySet(Value& result, SInt32 value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "quality" (property setter of the ActionScript class flash.filters.BlurFilter)
void BlurFilter::qualitySet(Value&, SInt32 value)
{
    const unsigned int maxPasses = 15;
    const unsigned int passes = value;
    pFilter->passes = passes < maxPasses ? passes : maxPasses;
}

}
}
}
}
}
}   // namespace f4m_1423e0970

// @f4 0x1423e0980
// Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter::qualitySet   as3_obj_filters_dropshadowfilter.cpp:216
namespace f4m_1423e0990 {
namespace Scaleform {
typedef long SInt32;
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10;
    uint32_t unk18;
    unsigned int passes;
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_filters {

class DropShadowFilter
{
public:
    void qualitySet(Value& result, SInt32 value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "quality" (property setter of the ActionScript class flash.filters.DropShadowFilter)
void DropShadowFilter::qualitySet(Value&, SInt32 value)
{
    const unsigned int maxPasses = 15;
    const unsigned int passes = value;
    pFilter->passes = passes < maxPasses ? passes : maxPasses;
}

}
}
}
}
}
}   // namespace f4m_1423e0990

// @f4 0x1423e09a0
// Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter::qualitySet   as3_obj_filters_glowfilter.cpp:165
namespace f4m_1423e09b0 {
namespace Scaleform {
typedef long SInt32;
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10;
    uint32_t unk18;
    unsigned int passes;
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_filters {

class GlowFilter
{
public:
    void qualitySet(Value& result, SInt32 value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "quality" (property setter of the ActionScript class flash.filters.GlowFilter)
void GlowFilter::qualitySet(Value&, SInt32 value)
{
    const unsigned int maxPasses = 15;
    const unsigned int passes = value;
    pFilter->passes = passes < maxPasses ? passes : maxPasses;
}

}
}
}
}
}
}   // namespace f4m_1423e09b0

// @f4 0x1423e09c0
// Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter::scaleXGet   as3_obj_filters_displacementmapfilter.cpp:215
namespace f4m_1423e09d0 {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    uint32_t unk30;
    float scaleX;
};

namespace AS3 {

namespace Instances {
namespace fl_filters {

class DisplacementMapFilter
{
public:
    void scaleXGet(double& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "scaleX" (property getter of the ActionScript class flash.filters.DisplacementMapFilter)
void DisplacementMapFilter::scaleXGet(double& result)
{
    result = pFilter->scaleX;
}

}
}
}
}
}
}   // namespace f4m_1423e09d0

// @f4 0x1423e09e0
// Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter::scaleXSet   as3_obj_filters_displacementmapfilter.cpp:221
namespace f4m_1423e09f0 {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    uint32_t unk30;
    float scaleX;
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_filters {

class DisplacementMapFilter
{
public:
    void scaleXSet(const Value& result, double value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "scaleX" (property setter of the ActionScript class flash.filters.DisplacementMapFilter)
void DisplacementMapFilter::scaleXSet(const Value&, double value)
{
    pFilter->scaleX = static_cast<float>(value);
}

}
}
}
}
}
}   // namespace f4m_1423e09f0

// @f4 0x1423e0a00
// Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter::scaleYGet   as3_obj_filters_displacementmapfilter.cpp:228
namespace f4m_1423e0a10 {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30;
    float scaleY;
};

namespace AS3 {

namespace Instances {
namespace fl_filters {

class DisplacementMapFilter
{
public:
    void scaleYGet(double& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "scaleY" (property getter of the ActionScript class flash.filters.DisplacementMapFilter)
void DisplacementMapFilter::scaleYGet(double& result)
{
    result = pFilter->scaleY;
}

}
}
}
}
}
}   // namespace f4m_1423e0a10

// @f4 0x1423e0a20
// Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter::scaleYSet   as3_obj_filters_displacementmapfilter.cpp:234
namespace f4m_1423e0a30 {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30;
    float scaleY;
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_filters {

class DisplacementMapFilter
{
public:
    void scaleYSet(const Value& result, double value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "scaleY" (property setter of the ActionScript class flash.filters.DisplacementMapFilter)
void DisplacementMapFilter::scaleYSet(const Value&, double value)
{
    pFilter->scaleY = static_cast<float>(value);
}

}
}
}
}
}
}   // namespace f4m_1423e0a30

// @f4 0x1423e0a40
// Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter::shadowAlphaGet   as3_obj_filters_bevelfilter.cpp:201
namespace f4m_1423e0a50 {
// A colour of four bytes: red, green, blue, alpha.
struct Color32_1423e01d0
{
	unsigned char r;  // 00
	unsigned char g;  // 01
	unsigned char b;  // 02
	unsigned char a;  // 03
};

// The record the owner hands out from its twenty-first virtual function: two colours at +0x34 and +0x38.
struct ColorRecord_1423e01d0
{
	void* m_00;                     // 00
	void* m_08;                     // 08
	void* m_10;                     // 10
	void* m_18;                     // 18
	void* m_20;                     // 20
	void* m_28;                     // 28
	unsigned int m_30;              // 30
	Color32_1423e01d0 m_color34;    // 34
	Color32_1423e01d0 m_color38;    // 38
};

// An object whose record comes from virtual slot 20.
struct ColorOwner_1423e01d0
{
	virtual void Slot00();
	virtual void Slot01();
	virtual void Slot02();
	virtual void Slot03();
	virtual void Slot04();
	virtual void Slot05();
	virtual void Slot06();
	virtual void Slot07();
	virtual void Slot08();
	virtual void Slot09();
	virtual void Slot10();
	virtual void Slot11();
	virtual void Slot12();
	virtual void Slot13();
	virtual void Slot14();
	virtual void Slot15();
	virtual void Slot16();
	virtual void Slot17();
	virtual void Slot18();
	virtual void Slot19();
	virtual ColorRecord_1423e01d0* GetRecord();
};

// Hands back the alpha of the owner's first colour as a fraction of 255.
void fl_filters_BevelFilter_shadowAlphaGet(ColorOwner_1423e01d0* a_owner, double* a_result)
{
	*a_result = a_owner->GetRecord()->m_color34.a / 255.0;
}
}   // namespace f4m_1423e0a50

// @f4 0x1423e0a70
// Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter::shadowAlphaSet   as3_obj_filters_bevelfilter.cpp:207
namespace f4m_1423e0a80 {
class Scalable {
public:
    virtual void* Slot00() = 0;
    virtual void* Slot01() = 0;
    virtual void* Slot02() = 0;
    virtual void* Slot03() = 0;
    virtual void* Slot04() = 0;
    virtual void* Slot05() = 0;
    virtual void* Slot06() = 0;
    virtual void* Slot07() = 0;
    virtual void* Slot08() = 0;
    virtual void* Slot09() = 0;
    virtual void* Slot10() = 0;
    virtual void* Slot11() = 0;
    virtual void* Slot12() = 0;
    virtual void* Slot13() = 0;
    virtual void* Slot14() = 0;
    virtual void* Slot15() = 0;
    virtual void* Slot16() = 0;
    virtual void* Slot17() = 0;
    virtual void* Slot18() = 0;
    virtual void* Slot19() = 0;
    virtual void* Slot20() = 0;
};

void fl_filters_BevelFilter_shadowAlphaSet(Scalable* apSelf, int32_t, double aValue)
{
    int64_t scaled = static_cast<int64_t>(aValue * 255.0);
    uint8_t* target = reinterpret_cast<uint8_t*>(apSelf->Slot20());
    target[0x37] = static_cast<uint8_t>(scaled);
}
}   // namespace f4m_1423e0a80

// @f4 0x1423e0aa0
// Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter::shadowColorGet   as3_obj_filters_bevelfilter.cpp:214
namespace f4m_1423e0ab0 {
class DispatchInterface1423e0ab0_c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t fl_filters_BevelFilter_shadowColorGet(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface1423e0ab0_c*>(arg1)->Invoke();
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x34);
    *reinterpret_cast<uint32_t*>(arg2) = (value3 & 0xffffff);
    return callResult1;
}
}   // namespace f4m_1423e0ab0

// @f4 0x1423e0ad0
// Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter::shadowColorSet   as3_obj_filters_bevelfilter.cpp:221
namespace f4m_1423e0ae0 {
struct FUN_1423e0ae0_Entry
{
    uint8_t  unk00[0x34];
    union
    {
        uint32_t value;    // 0x34 (low 24 bits)
        uint8_t  bytes[4];
    };
};

// Reasoned: sets the 24-bit value of the looked-up entry.
class FUN_1423e0ae0_Table
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();    virtual FUN_1423e0ae0_Entry* Get(void* key); // 0xa0

    void fl_filters_BevelFilter_shadowColorSet(void* key, uint32_t value);
};

void FUN_1423e0ae0_Table::fl_filters_BevelFilter_shadowColorSet(void* key, uint32_t value)
{
    FUN_1423e0ae0_Entry* entry = Get(key);
    uint8_t top = entry->bytes[3];
    entry->value = value;
    entry->bytes[3] = top;
}
}   // namespace f4m_1423e0ae0

// @f4 0x1423e0b00
// Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter::strengthGet   as3_obj_filters_bevelfilter.cpp:229
namespace f4m_1423e0b10 {
struct FUN_1423e0b10_Entry
{
    uint8_t unk00[0x30];
    float   value; // 0x30
};

// Reasoned: writes the entry's value (0x30) as a double.
class FUN_1423e0b10_Table
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();    virtual FUN_1423e0b10_Entry* Get(double* key); // 0xa0

    void fl_filters_BevelFilter_strengthGet(double* out);
};

void FUN_1423e0b10_Table::fl_filters_BevelFilter_strengthGet(double* out)
{
    *out = Get(out)->value;
}
}   // namespace f4m_1423e0b10

// @f4 0x1423e0b30
// Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter::strengthGet   as3_obj_filters_dropshadowfilter.cpp:223
namespace f4m_1423e0b40 {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    float strength;
};

namespace AS3 {

namespace Instances {
namespace fl_filters {

class DropShadowFilter
{
public:
    void strengthGet(double& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "strength" (property getter of the ActionScript class flash.filters.DropShadowFilter)
void DropShadowFilter::strengthGet(double& result)
{
    result = pFilter->strength;
}

}
}
}
}
}
}   // namespace f4m_1423e0b40

// @f4 0x1423e0b50
// Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter::strengthGet   as3_obj_filters_glowfilter.cpp:172
namespace f4m_1423e0b60 {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    float strength;
};

namespace AS3 {

namespace Instances {
namespace fl_filters {

class GlowFilter
{
public:
    void strengthGet(double& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "strength" (property getter of the ActionScript class flash.filters.GlowFilter)
void GlowFilter::strengthGet(double& result)
{
    result = pFilter->strength;
}

}
}
}
}
}
}   // namespace f4m_1423e0b60

// @f4 0x1423e0b70
// Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter::strengthSet   as3_obj_filters_bevelfilter.cpp:235
namespace f4m_1423e0b80 {
struct VirtualObject {
  virtual void U00();
  virtual void U08();
  virtual void U10();
  virtual void U18();
  virtual void U20();
  virtual void U28();
  virtual void U30();
  virtual void U38();
  virtual void U40();
  virtual void U48();
  virtual void U50();
  virtual void U58();
  virtual void U60();
  virtual void U68();
  virtual void U70();
  virtual void U78();
  virtual void U80();
  virtual void U88();
  virtual void U90();
  virtual void U98();
  virtual void *SlotA0();
};

void fl_filters_BevelFilter_strengthSet(VirtualObject *object, void *, double value) {
  void *result = object->SlotA0();
  float converted = static_cast<float>(value);
  *reinterpret_cast<float *>(static_cast<char *>(result) + 0x30) = converted;
}
}   // namespace f4m_1423e0b80

// @f4 0x1423e0ba0
// Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter::strengthSet   as3_obj_filters_dropshadowfilter.cpp:229
namespace f4m_1423e0bb0 {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    float strength;
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_filters {

class DropShadowFilter
{
public:
    void strengthSet(const Value& result, double value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "strength" (property setter of the ActionScript class flash.filters.DropShadowFilter)
void DropShadowFilter::strengthSet(const Value&, double value)
{
    pFilter->strength = static_cast<float>(value);
}

}
}
}
}
}
}   // namespace f4m_1423e0bb0

// @f4 0x1423e0bc0
// Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter::strengthSet   as3_obj_filters_glowfilter.cpp:178
namespace f4m_1423e0bd0 {
namespace Scaleform {
namespace GFx {

// The filter as the renderer uses it.
class FilterParameters
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    float strength;
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_filters {

class GlowFilter
{
public:
    void strengthSet(const Value& result, double value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    FilterParameters* pFilter;
};

// src: STRING "strength" (property setter of the ActionScript class flash.filters.GlowFilter)
void GlowFilter::strengthSet(const Value&, double value)
{
    pFilter->strength = static_cast<float>(value);
}

}
}
}
}
}
}   // namespace f4m_1423e0bd0

// @f4 0x1423e0be0
// Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter::typeGet   as3_obj_filters_bevelfilter.cpp:242
namespace f4m_1423e0bf0 {
class DispatchInterface1423e0bf0_c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t GFx_ASString_op_assign(uint64_t, uint64_t);

extern unsigned char DAT_142f0e2a0[];
extern unsigned char DAT_142f0e620[];

uint64_t fl_filters_BevelFilter_typeGet(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface1423e0bf0_c*>(arg1)->Invoke();
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>(callResult1 + 0x18);
    if ((value3 & 0x20) != 0) {
        return GFx_ASString_op_assign(arg2, reinterpret_cast<uintptr_t>(DAT_142f0e2a0));
    }
    return GFx_ASString_op_assign(arg2, reinterpret_cast<uintptr_t>(DAT_142f0e620));
}
}   // namespace f4m_1423e0bf0

// @f4 0x1423e0c20
// Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter::typeSet   as3_obj_filters_bevelfilter.cpp:251
namespace f4m_1423e0c30 {
extern const char DAT_142f0e630[];

namespace Scaleform
{
namespace GFx
{
struct ASStringNode
{
    const char* pData;
};

class ASConstString
{
public:
    ASStringNode* pNode;
};

class ASString : public ASConstString
{
};

namespace AS3
{
class Value;

class FlashUI
{
public:
    virtual void Unknown0();
    virtual void Output(unsigned level, const char* pMessage);
};

struct AS3VM
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    FlashUI* pUI;
};

struct ClassTraits
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    AS3VM* pVM;
};

namespace Instances
{
namespace fl_filters
{
struct BevelFilterData
{
    unsigned long unk00;
    unsigned long unk04;
    unsigned long unk08;
    unsigned long unk0C;
    unsigned long unk10;
    unsigned long unk14;
    unsigned long Mode;
};

class BitmapFilter
{
public:
    virtual void Method00();
    virtual void Method01();
    virtual void Method02();
    virtual void Method03();
    virtual void Method04();
    virtual void Method05();
    virtual void Method06();
    virtual void Method07();
    virtual void Method08();
    virtual void Method09();
    virtual void Method10();
    virtual void Method11();
    virtual void Method12();
    virtual void Method13();
    virtual void Method14();
    virtual void Method15();
    virtual void Method16();
    virtual void Method17();
    virtual void Method18();
    virtual void Method19();
    virtual BevelFilterData* GetBevelFilterData();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    ClassTraits* pTraits;
};

class BevelFilter : public BitmapFilter
{
public:
    void typeSet(const AS3::Value& result, const ASString& value);
};
} // namespace fl_filters
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1423e0c30
void Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter::typeSet(const Scaleform::GFx::AS3::Value& result,
                                                                     const Scaleform::GFx::ASString& value)
{
    const char* pType = value.pNode->pData;

    if (strcmp(pType, "inner") == 0)
        GetBevelFilterData()->Mode |= 0x20;
    else if (strcmp(pType, "outer") == 0)
        GetBevelFilterData()->Mode &= ~0x20;
    else if (strcmp(pType, "full") == 0)
        pTraits->pVM->pUI->Output(2, DAT_142f0e630);
}
}   // namespace f4m_1423e0c30

// @f4 0x142b352d0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter,2,double>::Method''   as3_obj_filters_bevelfilter.cpp:58
namespace f4m_142b352e0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_BevelFilter_blurXGet();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_11)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method()
{
	AS3_ThunkFunc0_Method_11 = &MemberOwner::fl_filters_BevelFilter_blurXGet;
}
}   // namespace f4m_142b352e0

// @f4 0x142b35300
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter,4,double>::Method''   as3_obj_filters_bevelfilter.cpp:60
namespace f4m_142b35310 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_BevelFilter_blurYGet();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_14)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_2()
{
	AS3_ThunkFunc0_Method_14 = &MemberOwner::fl_filters_BevelFilter_blurYGet;
}
}   // namespace f4m_142b35310

// @f4 0x142b35330
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter,6,double>::Method''   as3_obj_filters_bevelfilter.cpp:62
namespace f4m_142b35340 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_BevelFilter_distanceGet();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_17)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_3()
{
	AS3_ThunkFunc0_Method_17 = &MemberOwner::fl_filters_BevelFilter_distanceGet;
}
}   // namespace f4m_142b35340

// @f4 0x142b35360
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter,8,double>::Method''   as3_obj_filters_bevelfilter.cpp:64
namespace f4m_142b35370 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_BevelFilter_highlightAlphaGet();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_20)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_4()
{
	AS3_ThunkFunc0_Method_20 = &MemberOwner::fl_filters_BevelFilter_highlightAlphaGet;
}
}   // namespace f4m_142b35370

// @f4 0x142b35390
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter,10,unsigned long>::Method''   as3_obj_filters_bevelfilter.cpp:66
namespace f4m_142b353a0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_BevelFilter_highlightColorGet();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_23)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_5()
{
	AS3_ThunkFunc0_Method_23 = &MemberOwner::fl_filters_BevelFilter_highlightColorGet;
}
}   // namespace f4m_142b353a0

// @f4 0x142b353c0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter,0,double>::Method''   as3_obj_filters_bevelfilter.cpp:56
namespace f4m_142b353d0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_BevelFilter_angleGet();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_3)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_6()
{
	AS3_ThunkFunc0_Method_3 = &MemberOwner::fl_filters_BevelFilter_angleGet;
}
}   // namespace f4m_142b353d0

// @f4 0x142b353f0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter,16,double>::Method''   as3_obj_filters_bevelfilter.cpp:72
namespace f4m_142b35400 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_BevelFilter_shadowAlphaGet();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_27)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_7()
{
	AS3_ThunkFunc0_Method_27 = &MemberOwner::fl_filters_BevelFilter_shadowAlphaGet;
}
}   // namespace f4m_142b35400

// @f4 0x142b35420
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter,18,unsigned long>::Method''   as3_obj_filters_bevelfilter.cpp:74
namespace f4m_142b35430 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_BevelFilter_shadowColorGet();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_29)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_8()
{
	AS3_ThunkFunc0_Method_29 = &MemberOwner::fl_filters_BevelFilter_shadowColorGet;
}
}   // namespace f4m_142b35430

// @f4 0x142b35450
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter,20,double>::Method''   as3_obj_filters_bevelfilter.cpp:76
namespace f4m_142b35460 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_BevelFilter_strengthGet();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_31)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_9()
{
	AS3_ThunkFunc0_Method_31 = &MemberOwner::fl_filters_BevelFilter_strengthGet;
}
}   // namespace f4m_142b35460

// @f4 0x142b35480
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter,22,Scaleform::GFx::ASString>::Method''   as3_obj_filters_bevelfilter.cpp:78
namespace f4m_142b35490 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_BevelFilter_typeGet();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_33)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_10()
{
	AS3_ThunkFunc0_Method_33 = &MemberOwner::fl_filters_BevelFilter_typeGet;
}
}   // namespace f4m_142b35490

// @f4 0x142b354b0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter,24,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter>   as3_obj_filters_bevelfilter.cpp:80
namespace f4m_142b354c0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_BevelFilter_clone();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_36)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_11()
{
	AS3_ThunkFunc0_Method_36 = &MemberOwner::fl_filters_BevelFilter_clone;
}
}   // namespace f4m_142b354c0

// @f4 0x142b354e0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter,12,bool>::Method''   as3_obj_filters_bevelfilter.cpp:68
namespace f4m_142b354f0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_BevelFilter_knockoutGet();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_25)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_12()
{
	AS3_ThunkFunc0_Method_25 = &MemberOwner::fl_filters_BevelFilter_knockoutGet;
}
}   // namespace f4m_142b354f0

// @f4 0x142b35510
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter,14,long>::Method''   as3_obj_filters_bevelfilter.cpp:70
namespace f4m_142b35520 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_BevelFilter_qualityGet();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_26)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_13()
{
	AS3_ThunkFunc0_Method_26 = &MemberOwner::fl_filters_BevelFilter_qualityGet;
}
}   // namespace f4m_142b35520

// @f4 0x142b35540
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter,0,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter>   as3_obj_filters_bitmapfilter.cpp:32
namespace f4m_142b35550 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_BitmapFilter_clone();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_7)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_14()
{
	AS3_ThunkFunc0_Method_7 = &MemberOwner::fl_filters_BitmapFilter_clone;
}
}   // namespace f4m_142b35550

// @f4 0x142b35570
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::BlurFilter,2,double>::Method''   as3_obj_filters_blurfilter.cpp:40
namespace f4m_142b35580 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_BlurFilter_blurYGet();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_38)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_15()
{
	AS3_ThunkFunc0_Method_38 = &MemberOwner::fl_filters_BlurFilter_blurYGet;
}
}   // namespace f4m_142b35580

// @f4 0x142b355a0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::BlurFilter,4,long>::Method''   as3_obj_filters_blurfilter.cpp:42
namespace f4m_142b355b0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_BlurFilter_qualityGet();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_40)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_16()
{
	AS3_ThunkFunc0_Method_40 = &MemberOwner::fl_filters_BlurFilter_qualityGet;
}
}   // namespace f4m_142b355b0

// @f4 0x142b355d0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::BlurFilter,6,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter> >   as3_obj_filters_blurfilter.cpp:44
namespace f4m_142b355e0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_BlurFilter_clone();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_43)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_17()
{
	AS3_ThunkFunc0_Method_43 = &MemberOwner::fl_filters_BlurFilter_clone;
}
}   // namespace f4m_142b355e0

// @f4 0x142b35600
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::BlurFilter,0,double>::Method''   as3_obj_filters_blurfilter.cpp:38
namespace f4m_142b35610 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_BlurFilter_blurXGet();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_35)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_18()
{
	AS3_ThunkFunc0_Method_35 = &MemberOwner::fl_filters_BlurFilter_blurXGet;
}
}   // namespace f4m_142b35610

// @f4 0x142b35630
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::ColorMatrixFilter,2,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_filters::BitmapFi   as3_obj_filters_colormatrixfilter.cpp:37
namespace f4m_142b35640 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_ColorMatrixFilter_clone();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_10)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_19()
{
	AS3_ThunkFunc0_Method_10 = &MemberOwner::fl_filters_ColorMatrixFilter_clone;
}
}   // namespace f4m_142b35640

// @f4 0x142b35660
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::ColorMatrixFilter,0,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array> >::Method   as3_obj_filters_colormatrixfilter.cpp:35
namespace f4m_142b35670 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_ColorMatrixFilter_matrixGet();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_6)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_20()
{
	AS3_ThunkFunc0_Method_6 = &MemberOwner::fl_filters_ColorMatrixFilter_matrixGet;
}
}   // namespace f4m_142b35670

// @f4 0x142b35690
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter,2,unsigned long>::Method''   as3_obj_filters_displacementmapfilter.cpp:55
namespace f4m_142b356a0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_DisplacementMapFilter_colorGet();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_30)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_21()
{
	AS3_ThunkFunc0_Method_30 = &MemberOwner::fl_filters_DisplacementMapFilter_colorGet;
}
}   // namespace f4m_142b356a0

// @f4 0x142b356c0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter,4,unsigned long>::Method''   as3_obj_filters_displacementmapfilter.cpp:57
namespace f4m_142b356d0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_DisplacementMapFilter_componentXGet();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_32)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_22()
{
	AS3_ThunkFunc0_Method_32 = &MemberOwner::fl_filters_DisplacementMapFilter_componentXGet;
}
}   // namespace f4m_142b356d0

// @f4 0x142b356f0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter,6,unsigned long>::Method''   as3_obj_filters_displacementmapfilter.cpp:59
namespace f4m_142b35700 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_DisplacementMapFilter_componentYGet();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_34)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_23()
{
	AS3_ThunkFunc0_Method_34 = &MemberOwner::fl_filters_DisplacementMapFilter_componentYGet;
}
}   // namespace f4m_142b35700

// @f4 0x142b35720
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter,8,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Bitm   as3_obj_filters_displacementmapfilter.cpp:61
namespace f4m_142b35730 {
struct HandlerBaseA
{
    virtual ~HandlerBaseA();
};

struct HandlerBaseB
{
    virtual ~HandlerBaseB();
};

// Handler class with two bases, so its member-function pointers carry a this adjustment.
struct DualBaseHandler : HandlerBaseA, HandlerBaseB
{
    void fl_filters_DisplacementMapFilter_mapBitmapGet();
};

typedef void (DualBaseHandler::*HandlerMethod)();

extern HandlerMethod AS3_ThunkFunc0_Method_37;

// Dynamic initializer: points the handler method at its implementation.
void init_Method_24()
{
    AS3_ThunkFunc0_Method_37 = &DualBaseHandler::fl_filters_DisplacementMapFilter_mapBitmapGet;
}
}   // namespace f4m_142b35730

// @f4 0x142b35750
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter,10,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Point>   as3_obj_filters_displacementmapfilter.cpp:63
namespace f4m_142b35760 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_DisplacementMapFilter_mapPointGet();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_39)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_25()
{
	AS3_ThunkFunc0_Method_39 = &MemberOwner::fl_filters_DisplacementMapFilter_mapPointGet;
}
}   // namespace f4m_142b35760

// @f4 0x142b35780
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter,0,double>::Method''   as3_obj_filters_displacementmapfilter.cpp:53
namespace f4m_142b35790 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_DisplacementMapFilter_alphaGet();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_28)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_26()
{
	AS3_ThunkFunc0_Method_28 = &MemberOwner::fl_filters_DisplacementMapFilter_alphaGet;
}
}   // namespace f4m_142b35790

// @f4 0x142b357b0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter,16,double>::Method''   as3_obj_filters_displacementmapfilter.cpp:69
namespace f4m_142b357c0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_DisplacementMapFilter_scaleYGet();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_47)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_27()
{
	AS3_ThunkFunc0_Method_47 = &MemberOwner::fl_filters_DisplacementMapFilter_scaleYGet;
}
}   // namespace f4m_142b357c0

// @f4 0x142b357e0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter,18,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_filters::Bit   as3_obj_filters_displacementmapfilter.cpp:71
namespace f4m_142b357f0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_DisplacementMapFilter_clone();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_49)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_28()
{
	AS3_ThunkFunc0_Method_49 = &MemberOwner::fl_filters_DisplacementMapFilter_clone;
}
}   // namespace f4m_142b357f0

// @f4 0x142b35810
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter,12,Scaleform::GFx::ASString>::Method''   as3_obj_filters_displacementmapfilter.cpp:65
namespace f4m_142b35820 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_DisplacementMapFilter_modeGet();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_42)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_29()
{
	AS3_ThunkFunc0_Method_42 = &MemberOwner::fl_filters_DisplacementMapFilter_modeGet;
}
}   // namespace f4m_142b35820

// @f4 0x142b35840
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter,14,double>::Method''   as3_obj_filters_displacementmapfilter.cpp:67
namespace f4m_142b35850 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_DisplacementMapFilter_scaleXGet();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_45)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_30()
{
	AS3_ThunkFunc0_Method_45 = &MemberOwner::fl_filters_DisplacementMapFilter_scaleXGet;
}
}   // namespace f4m_142b35850

// @f4 0x142b35870
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter,2,double>::Method''   as3_obj_filters_dropshadowfilter.cpp:56
namespace f4m_142b35880 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_DropShadowFilter_angleGet();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_44)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_31()
{
	AS3_ThunkFunc0_Method_44 = &MemberOwner::fl_filters_DropShadowFilter_angleGet;
}
}   // namespace f4m_142b35880

// @f4 0x142b358a0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter,4,double>::Method''   as3_obj_filters_dropshadowfilter.cpp:58
namespace f4m_142b358b0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_DropShadowFilter_blurXGet();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_46)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_32()
{
	AS3_ThunkFunc0_Method_46 = &MemberOwner::fl_filters_DropShadowFilter_blurXGet;
}
}   // namespace f4m_142b358b0

// @f4 0x142b358d0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter,6,double>::Method''   as3_obj_filters_dropshadowfilter.cpp:60
namespace f4m_142b358e0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_DropShadowFilter_blurYGet();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_48)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_33()
{
	AS3_ThunkFunc0_Method_48 = &MemberOwner::fl_filters_DropShadowFilter_blurYGet;
}
}   // namespace f4m_142b358e0

// @f4 0x142b35900
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter,8,unsigned long>::Method''   as3_obj_filters_dropshadowfilter.cpp:62
namespace f4m_142b35910 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_DropShadowFilter_colorGet();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_51)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_34()
{
	AS3_ThunkFunc0_Method_51 = &MemberOwner::fl_filters_DropShadowFilter_colorGet;
}
}   // namespace f4m_142b35910

// @f4 0x142b35930
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter,10,double>::Method''   as3_obj_filters_dropshadowfilter.cpp:64
namespace f4m_142b35940 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_DropShadowFilter_distanceGet();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_2)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_35()
{
	AS3_ThunkFunc0_Method_2 = &MemberOwner::fl_filters_DropShadowFilter_distanceGet;
}
}   // namespace f4m_142b35940

// @f4 0x142b35960
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter,0,double>::Method''   as3_obj_filters_dropshadowfilter.cpp:54
namespace f4m_142b35970 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_DropShadowFilter_alphaGet();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_41)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_36()
{
	AS3_ThunkFunc0_Method_41 = &MemberOwner::fl_filters_DropShadowFilter_alphaGet;
}
}   // namespace f4m_142b35970

// @f4 0x142b35990
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter,16,bool>::Method''   as3_obj_filters_dropshadowfilter.cpp:70
namespace f4m_142b359a0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_DropShadowFilter_knockoutGet();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_13)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_37()
{
	AS3_ThunkFunc0_Method_13 = &MemberOwner::fl_filters_DropShadowFilter_knockoutGet;
}
}   // namespace f4m_142b359a0

// @f4 0x142b359c0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter,18,long>::Method''   as3_obj_filters_dropshadowfilter.cpp:72
namespace f4m_142b359d0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_DropShadowFilter_qualityGet();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_16)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_38()
{
	AS3_ThunkFunc0_Method_16 = &MemberOwner::fl_filters_DropShadowFilter_qualityGet;
}
}   // namespace f4m_142b359d0

// @f4 0x142b359f0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter,20,double>::Method''   as3_obj_filters_dropshadowfilter.cpp:74
namespace f4m_142b35a00 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_DropShadowFilter_strengthGet();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_19)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_39()
{
	AS3_ThunkFunc0_Method_19 = &MemberOwner::fl_filters_DropShadowFilter_strengthGet;
}
}   // namespace f4m_142b35a00

// @f4 0x142b35a20
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter,22,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_filters::BitmapFi   as3_obj_filters_dropshadowfilter.cpp:76
namespace f4m_142b35a30 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_DropShadowFilter_clone();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_22)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_40()
{
	AS3_ThunkFunc0_Method_22 = &MemberOwner::fl_filters_DropShadowFilter_clone;
}
}   // namespace f4m_142b35a30

// @f4 0x142b35a50
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter,12,bool>::Method''   as3_obj_filters_dropshadowfilter.cpp:66
namespace f4m_142b35a60 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_DropShadowFilter_hideObjectGet();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_5)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_41()
{
	AS3_ThunkFunc0_Method_5 = &MemberOwner::fl_filters_DropShadowFilter_hideObjectGet;
}
}   // namespace f4m_142b35a60

// @f4 0x142b35a80
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter,14,bool>::Method''   as3_obj_filters_dropshadowfilter.cpp:68
namespace f4m_142b35a90 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_DropShadowFilter_innerGet();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_9)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_42()
{
	AS3_ThunkFunc0_Method_9 = &MemberOwner::fl_filters_DropShadowFilter_innerGet;
}
}   // namespace f4m_142b35a90

// @f4 0x142b35ab0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter,2,double>::Method''   as3_obj_filters_glowfilter.cpp:50
namespace f4m_142b35ac0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_GlowFilter_blurXGet();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_43()
{
	AS3_ThunkFunc0_Method = &MemberOwner::fl_filters_GlowFilter_blurXGet;
}
}   // namespace f4m_142b35ac0

// @f4 0x142b35ae0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter,4,double>::Method''   as3_obj_filters_glowfilter.cpp:52
namespace f4m_142b35af0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_GlowFilter_blurYGet();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_4)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_44()
{
	AS3_ThunkFunc0_Method_4 = &MemberOwner::fl_filters_GlowFilter_blurYGet;
}
}   // namespace f4m_142b35af0

// @f4 0x142b35b10
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter,6,unsigned long>::Method''   as3_obj_filters_glowfilter.cpp:54
namespace f4m_142b35b20 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_GlowFilter_colorGet();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_8)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_45()
{
	AS3_ThunkFunc0_Method_8 = &MemberOwner::fl_filters_GlowFilter_colorGet;
}
}   // namespace f4m_142b35b20

// @f4 0x142b35b40
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter,8,bool>::Method''   as3_obj_filters_glowfilter.cpp:56
namespace f4m_142b35b50 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_GlowFilter_innerGet();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_12)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_46()
{
	AS3_ThunkFunc0_Method_12 = &MemberOwner::fl_filters_GlowFilter_innerGet;
}
}   // namespace f4m_142b35b50

// @f4 0x142b35b70
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter,10,bool>::Method''   as3_obj_filters_glowfilter.cpp:58
namespace f4m_142b35b80 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_GlowFilter_knockoutGet();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_15)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_47()
{
	AS3_ThunkFunc0_Method_15 = &MemberOwner::fl_filters_GlowFilter_knockoutGet;
}
}   // namespace f4m_142b35b80

// @f4 0x142b35ba0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter,0,double>::Method''   as3_obj_filters_glowfilter.cpp:48
namespace f4m_142b35bb0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_GlowFilter_alphaGet();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_50)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_48()
{
	AS3_ThunkFunc0_Method_50 = &MemberOwner::fl_filters_GlowFilter_alphaGet;
}
}   // namespace f4m_142b35bb0

// @f4 0x142b35bd0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter,16,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter>    as3_obj_filters_glowfilter.cpp:64
namespace f4m_142b35be0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_GlowFilter_clone();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_24)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_49()
{
	AS3_ThunkFunc0_Method_24 = &MemberOwner::fl_filters_GlowFilter_clone;
}
}   // namespace f4m_142b35be0

// @f4 0x142b35c00
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter,12,long>::Method''   as3_obj_filters_glowfilter.cpp:60
namespace f4m_142b35c10 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_GlowFilter_qualityGet();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_18)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_50()
{
	AS3_ThunkFunc0_Method_18 = &MemberOwner::fl_filters_GlowFilter_qualityGet;
}
}   // namespace f4m_142b35c10

// @f4 0x142b35c30
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter,14,double>::Method''   as3_obj_filters_glowfilter.cpp:62
namespace f4m_142b35c40 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_GlowFilter_strengthGet();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_21)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_51()
{
	AS3_ThunkFunc0_Method_21 = &MemberOwner::fl_filters_GlowFilter_strengthGet;
}
}   // namespace f4m_142b35c40

// @f4 0x142b35c60
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter,1,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_filters_bevelfilter.cpp:57
namespace f4m_142b35c70 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_BevelFilter_angleSet();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_5)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_52()
{
	AS3_ThunkFunc1_Method_5 = &MemberOwner::fl_filters_BevelFilter_angleSet;
}
}   // namespace f4m_142b35c70

// @f4 0x142b35c90
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter,3,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_filters_bevelfilter.cpp:59
namespace f4m_142b35ca0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_BevelFilter_blurXSet();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_8)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_53()
{
	AS3_ThunkFunc1_Method_8 = &MemberOwner::fl_filters_BevelFilter_blurXSet;
}
}   // namespace f4m_142b35ca0

// @f4 0x142b35cc0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter,5,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_filters_bevelfilter.cpp:61
namespace f4m_142b35cd0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_BevelFilter_blurYSet();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_11)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_54()
{
	AS3_ThunkFunc1_Method_11 = &MemberOwner::fl_filters_BevelFilter_blurYSet;
}
}   // namespace f4m_142b35cd0

// @f4 0x142b35cf0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter,7,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_filters_bevelfilter.cpp:63
namespace f4m_142b35d00 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_BevelFilter_distanceSet();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_14)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_55()
{
	AS3_ThunkFunc1_Method_14 = &MemberOwner::fl_filters_BevelFilter_distanceSet;
}
}   // namespace f4m_142b35d00

// @f4 0x142b35d20
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter,9,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_filters_bevelfilter.cpp:65
namespace f4m_142b35d30 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_BevelFilter_highlightAlphaSet();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_17)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_56()
{
	AS3_ThunkFunc1_Method_17 = &MemberOwner::fl_filters_BevelFilter_highlightAlphaSet;
}
}   // namespace f4m_142b35d30

// @f4 0x142b35d50
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter,17,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_filters_bevelfilter.cpp:73
namespace f4m_142b35d60 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_BevelFilter_shadowAlphaSet();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_22)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_57()
{
	AS3_ThunkFunc1_Method_22 = &MemberOwner::fl_filters_BevelFilter_shadowAlphaSet;
}
}   // namespace f4m_142b35d60

// @f4 0x142b35d80
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter,19,Scaleform::GFx::AS3::Value const ,unsigned long>::Method''   as3_obj_filters_bevelfilter.cpp:75
namespace f4m_142b35d90 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_BevelFilter_shadowColorSet();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_24)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_58()
{
	AS3_ThunkFunc1_Method_24 = &MemberOwner::fl_filters_BevelFilter_shadowColorSet;
}
}   // namespace f4m_142b35d90

// @f4 0x142b35db0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter,21,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_filters_bevelfilter.cpp:77
namespace f4m_142b35dc0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_BevelFilter_strengthSet();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_26)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_59()
{
	AS3_ThunkFunc1_Method_26 = &MemberOwner::fl_filters_BevelFilter_strengthSet;
}
}   // namespace f4m_142b35dc0

// @f4 0x142b35de0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter,23,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &>::Method''   as3_obj_filters_bevelfilter.cpp:79
namespace f4m_142b35df0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_BevelFilter_typeSet();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_40)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_60()
{
	AS3_ThunkFunc1_Method_40 = &MemberOwner::fl_filters_BevelFilter_typeSet;
}
}   // namespace f4m_142b35df0

// @f4 0x142b35e10
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter,11,Scaleform::GFx::AS3::Value const ,unsigned long>::Method''   as3_obj_filters_bevelfilter.cpp:67
namespace f4m_142b35e20 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_BevelFilter_highlightColorSet();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_19)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_61()
{
	AS3_ThunkFunc1_Method_19 = &MemberOwner::fl_filters_BevelFilter_highlightColorSet;
}
}   // namespace f4m_142b35e20

// @f4 0x142b35e40
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter,13,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_filters_bevelfilter.cpp:69
namespace f4m_142b35e50 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_BevelFilter_knockoutSet();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_20)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_62()
{
	AS3_ThunkFunc1_Method_20 = &MemberOwner::fl_filters_BevelFilter_knockoutSet;
}
}   // namespace f4m_142b35e50

// @f4 0x142b35e70
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter,15,Scaleform::GFx::AS3::Value const ,long>::Method''   as3_obj_filters_bevelfilter.cpp:71
namespace f4m_142b35e80 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_BevelFilter_qualitySet();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_21)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_63()
{
	AS3_ThunkFunc1_Method_21 = &MemberOwner::fl_filters_BevelFilter_qualitySet;
}
}   // namespace f4m_142b35e80

// @f4 0x142b35ea0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::BlurFilter,1,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_filters_blurfilter.cpp:39
namespace f4m_142b35eb0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_BlurFilter_blurXSet();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_29)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_64()
{
	AS3_ThunkFunc1_Method_29 = &MemberOwner::fl_filters_BlurFilter_blurXSet;
}
}   // namespace f4m_142b35eb0

// @f4 0x142b35ed0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::BlurFilter,3,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_filters_blurfilter.cpp:41
namespace f4m_142b35ee0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_BlurFilter_blurYSet();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_30)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_65()
{
	AS3_ThunkFunc1_Method_30 = &MemberOwner::fl_filters_BlurFilter_blurYSet;
}
}   // namespace f4m_142b35ee0

// @f4 0x142b35f00
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::BlurFilter,5,Scaleform::GFx::AS3::Value const ,long>::Method''   as3_obj_filters_blurfilter.cpp:43
namespace f4m_142b35f10 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_BlurFilter_qualitySet();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_31)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_66()
{
	AS3_ThunkFunc1_Method_31 = &MemberOwner::fl_filters_BlurFilter_qualitySet;
}
}   // namespace f4m_142b35f10

// @f4 0x142b35f30
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::ColorMatrixFilter,1,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl::Array *>   as3_obj_filters_colormatrixfilter.cpp:36
namespace f4m_142b35f40 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_ColorMatrixFilter_matrixSet();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_41)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_67()
{
	AS3_ThunkFunc1_Method_41 = &MemberOwner::fl_filters_ColorMatrixFilter_matrixSet;
}
}   // namespace f4m_142b35f40

// @f4 0x142b35f60
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter,1,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_filters_displacementmapfilter.cpp:54
namespace f4m_142b35f70 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_DisplacementMapFilter_alphaSet();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_23)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_68()
{
	AS3_ThunkFunc1_Method_23 = &MemberOwner::fl_filters_DisplacementMapFilter_alphaSet;
}
}   // namespace f4m_142b35f70

// @f4 0x142b35f90
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter,3,Scaleform::GFx::AS3::Value const ,unsigned long>::Method''   as3_obj_filters_displacementmapfilter.cpp:56
namespace f4m_142b35fa0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_DisplacementMapFilter_colorSet();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_25)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_69()
{
	AS3_ThunkFunc1_Method_25 = &MemberOwner::fl_filters_DisplacementMapFilter_colorSet;
}
}   // namespace f4m_142b35fa0

// @f4 0x142b35fc0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter,5,Scaleform::GFx::AS3::Value const ,unsigned long>::Method''   as3_obj_filters_displacementmapfilter.cpp:58
namespace f4m_142b35fd0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_DisplacementMapFilter_componentXSet();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_27)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_70()
{
	AS3_ThunkFunc1_Method_27 = &MemberOwner::fl_filters_DisplacementMapFilter_componentXSet;
}
}   // namespace f4m_142b35fd0

// @f4 0x142b35ff0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter,7,Scaleform::GFx::AS3::Value const ,unsigned long>::Method''   as3_obj_filters_displacementmapfilter.cpp:60
namespace f4m_142b36000 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_DisplacementMapFilter_componentYSet();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_28)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_71()
{
	AS3_ThunkFunc1_Method_28 = &MemberOwner::fl_filters_DisplacementMapFilter_componentYSet;
}
}   // namespace f4m_142b36000

// @f4 0x142b36020
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter,9,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_displ   as3_obj_filters_displacementmapfilter.cpp:62
namespace f4m_142b36030 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_DisplacementMapFilter_mapBitmapSet();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_42)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_72()
{
	AS3_ThunkFunc1_Method_42 = &MemberOwner::fl_filters_DisplacementMapFilter_mapBitmapSet;
}
}   // namespace f4m_142b36030

// @f4 0x142b36050
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter,17,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_filters_displacementmapfilter.cpp:70
namespace f4m_142b36060 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_DisplacementMapFilter_scaleYSet();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_36)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_73()
{
	AS3_ThunkFunc1_Method_36 = &MemberOwner::fl_filters_DisplacementMapFilter_scaleYSet;
}
}   // namespace f4m_142b36060

// @f4 0x142b36080
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter,11,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_geom   as3_obj_filters_displacementmapfilter.cpp:64
namespace f4m_142b36090 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_DisplacementMapFilter_mapPointSet();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_43)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_74()
{
	AS3_ThunkFunc1_Method_43 = &MemberOwner::fl_filters_DisplacementMapFilter_mapPointSet;
}
}   // namespace f4m_142b36090

// @f4 0x142b360b0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter,13,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &>::Meth   as3_obj_filters_displacementmapfilter.cpp:66
namespace f4m_142b360c0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_DisplacementMapFilter_modeSet();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_44)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_75()
{
	AS3_ThunkFunc1_Method_44 = &MemberOwner::fl_filters_DisplacementMapFilter_modeSet;
}
}   // namespace f4m_142b360c0

// @f4 0x142b360e0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::DisplacementMapFilter,15,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_filters_displacementmapfilter.cpp:68
namespace f4m_142b360f0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_DisplacementMapFilter_scaleXSet();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_34)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_76()
{
	AS3_ThunkFunc1_Method_34 = &MemberOwner::fl_filters_DisplacementMapFilter_scaleXSet;
}
}   // namespace f4m_142b360f0

// @f4 0x142b36110
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter,1,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_filters_dropshadowfilter.cpp:55
namespace f4m_142b36120 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_DropShadowFilter_alphaSet();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_32)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_77()
{
	AS3_ThunkFunc1_Method_32 = &MemberOwner::fl_filters_DropShadowFilter_alphaSet;
}
}   // namespace f4m_142b36120

// @f4 0x142b36140
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter,3,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_filters_dropshadowfilter.cpp:57
namespace f4m_142b36150 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_DropShadowFilter_angleSet();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_33)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_78()
{
	AS3_ThunkFunc1_Method_33 = &MemberOwner::fl_filters_DropShadowFilter_angleSet;
}
}   // namespace f4m_142b36150

// @f4 0x142b36170
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter,5,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_filters_dropshadowfilter.cpp:59
namespace f4m_142b36180 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_DropShadowFilter_blurXSet();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_35)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_79()
{
	AS3_ThunkFunc1_Method_35 = &MemberOwner::fl_filters_DropShadowFilter_blurXSet;
}
}   // namespace f4m_142b36180

// @f4 0x142b361a0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter,7,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_filters_dropshadowfilter.cpp:61
namespace f4m_142b361b0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_DropShadowFilter_blurYSet();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_37)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_80()
{
	AS3_ThunkFunc1_Method_37 = &MemberOwner::fl_filters_DropShadowFilter_blurYSet;
}
}   // namespace f4m_142b361b0

// @f4 0x142b361d0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter,9,Scaleform::GFx::AS3::Value const ,unsigned long>::Method''   as3_obj_filters_dropshadowfilter.cpp:63
namespace f4m_142b361e0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_DropShadowFilter_colorSet();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_39)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_81()
{
	AS3_ThunkFunc1_Method_39 = &MemberOwner::fl_filters_DropShadowFilter_colorSet;
}
}   // namespace f4m_142b361e0

// @f4 0x142b36200
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter,17,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_filters_dropshadowfilter.cpp:71
namespace f4m_142b36210 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_DropShadowFilter_knockoutSet();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_10)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_82()
{
	AS3_ThunkFunc1_Method_10 = &MemberOwner::fl_filters_DropShadowFilter_knockoutSet;
}
}   // namespace f4m_142b36210

// @f4 0x142b36230
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter,19,Scaleform::GFx::AS3::Value const ,long>::Method''   as3_obj_filters_dropshadowfilter.cpp:73
namespace f4m_142b36240 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_DropShadowFilter_qualitySet();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_13)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_83()
{
	AS3_ThunkFunc1_Method_13 = &MemberOwner::fl_filters_DropShadowFilter_qualitySet;
}
}   // namespace f4m_142b36240

// @f4 0x142b36260
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter,21,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_filters_dropshadowfilter.cpp:75
namespace f4m_142b36270 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_DropShadowFilter_strengthSet();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_16)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_84()
{
	AS3_ThunkFunc1_Method_16 = &MemberOwner::fl_filters_DropShadowFilter_strengthSet;
}
}   // namespace f4m_142b36270

// @f4 0x142b36290
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter,11,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_filters_dropshadowfilter.cpp:65
namespace f4m_142b362a0 {
struct CallbackReceiver;
struct CallbackArguments;
struct CallbackContext;

void fl_filters_DropShadowFilter_distanceSet(CallbackReceiver* receiver, bool* result,
                   CallbackArguments* arguments, CallbackContext* context);

typedef void (*Callback)(CallbackReceiver*, bool*, CallbackArguments*, CallbackContext*);

struct __declspec(align(8)) CallbackState
{
    uint32_t index;
};

struct CallbackBinding
{
    Callback invoke;
    CallbackState state;
};

extern CallbackBinding AS3_ThunkFunc1_Method_2;

void init_Method_85()
{
    CallbackBinding binding;
    binding.state.index = 0;
    binding.invoke = fl_filters_DropShadowFilter_distanceSet;
    AS3_ThunkFunc1_Method_2 = binding;
}
}   // namespace f4m_142b362a0

// @f4 0x142b362c0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter,13,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_filters_dropshadowfilter.cpp:67
namespace f4m_142b362d0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_DropShadowFilter_hideObjectSet();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_4)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_86()
{
	AS3_ThunkFunc1_Method_4 = &MemberOwner::fl_filters_DropShadowFilter_hideObjectSet;
}
}   // namespace f4m_142b362d0

// @f4 0x142b362f0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter,15,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_filters_dropshadowfilter.cpp:69
namespace f4m_142b36300 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_DropShadowFilter_innerSet();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_7)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_87()
{
	AS3_ThunkFunc1_Method_7 = &MemberOwner::fl_filters_DropShadowFilter_innerSet;
}
}   // namespace f4m_142b36300

// @f4 0x142b36320
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter,1,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_filters_glowfilter.cpp:49
namespace f4m_142b36330 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_GlowFilter_alphaSet();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_38)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_88()
{
	AS3_ThunkFunc1_Method_38 = &MemberOwner::fl_filters_GlowFilter_alphaSet;
}
}   // namespace f4m_142b36330

// @f4 0x142b36350
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter,3,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_filters_glowfilter.cpp:51
namespace f4m_142b36360 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_GlowFilter_blurXSet();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_89()
{
	AS3_ThunkFunc1_Method = &MemberOwner::fl_filters_GlowFilter_blurXSet;
}
}   // namespace f4m_142b36360

// @f4 0x142b36380
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter,5,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_filters_glowfilter.cpp:53
namespace f4m_142b36390 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_GlowFilter_blurYSet();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_3)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_90()
{
	AS3_ThunkFunc1_Method_3 = &MemberOwner::fl_filters_GlowFilter_blurYSet;
}
}   // namespace f4m_142b36390

// @f4 0x142b363b0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter,7,Scaleform::GFx::AS3::Value const ,unsigned long>::Method''   as3_obj_filters_glowfilter.cpp:55
namespace f4m_142b363c0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_GlowFilter_colorSet();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_6)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_91()
{
	AS3_ThunkFunc1_Method_6 = &MemberOwner::fl_filters_GlowFilter_colorSet;
}
}   // namespace f4m_142b363c0

// @f4 0x142b363e0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter,9,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_filters_glowfilter.cpp:57
namespace f4m_142b363f0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_GlowFilter_innerSet();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_9)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_92()
{
	AS3_ThunkFunc1_Method_9 = &MemberOwner::fl_filters_GlowFilter_innerSet;
}
}   // namespace f4m_142b363f0

// @f4 0x142b36410
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter,11,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_filters_glowfilter.cpp:59
namespace f4m_142b36420 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_GlowFilter_knockoutSet();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_12)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_93()
{
	AS3_ThunkFunc1_Method_12 = &MemberOwner::fl_filters_GlowFilter_knockoutSet;
}
}   // namespace f4m_142b36420

// @f4 0x142b36440
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter,13,Scaleform::GFx::AS3::Value const ,long>::Method''   as3_obj_filters_glowfilter.cpp:61
namespace f4m_142b36450 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_GlowFilter_qualitySet();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_15)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_94()
{
	AS3_ThunkFunc1_Method_15 = &MemberOwner::fl_filters_GlowFilter_qualitySet;
}
}   // namespace f4m_142b36450

// @f4 0x142b36470
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_filters::GlowFilter,15,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_filters_glowfilter.cpp:63
namespace f4m_142b36480 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_filters_GlowFilter_strengthSet();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_18)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_95()
{
	AS3_ThunkFunc1_Method_18 = &MemberOwner::fl_filters_GlowFilter_strengthSet;
}
}   // namespace f4m_142b36480
