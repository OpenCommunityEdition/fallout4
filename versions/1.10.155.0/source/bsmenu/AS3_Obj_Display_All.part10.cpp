#include "f4_common.h"
#include <new>
#include <cstdint>
#include <stdint.h>
#include <algorithm>
#include <string.h>

// @f4 0x14222df20
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::Stage,44,Scaleform::GFx::AS3::Value const >::Func   as3_marshalling.h:2626
namespace f4m_14222df30 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_146580b18;
extern void (*AS3_ThunkFunc0_Method)(uint64_t, void*, Object*, void*);

void AS3_ThunkFunc0_Func(int32_t first, void* second, Object* object, void* value)
{
    AS3_ThunkFunc0_Method(DAT_146580b18 + object->unknown010, value, object, value);
}
}   // namespace f4m_14222df30

// @f4 0x14222e2a0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject,3,Scaleform::GFx::AS3::Value const ,bool>::Func   as3_marshalling.h:2636
namespace f4m_14222e2b0 {
struct Condition
{
    uint8_t unknown000[0xa8];
    uint8_t unknown0a8;
};

struct Holder
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern bool AS3_Value_Convert2Boolean(void* buffer);
extern int32_t DAT_146580268;
extern void (*AS3_ThunkFunc1_Method)(uint64_t target, void* context, uint32_t flag);

void AS3_ThunkFunc1_Func(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = AS3_Value_Convert2Boolean(buffer);
    if (condition->unknown0a8 == 0)
        AS3_ThunkFunc1_Method(target + DAT_146580268, context, flag);
}
}   // namespace f4m_14222e2b0

// @f4 0x14222e3e0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,3,Scaleform::GFx::AS3::Value const ,double>::Func   as3_marshalling.h:2636
namespace f4m_14222e3f0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct ThunkInfo_14222e3f0 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_14222e3f0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_14222e3f0 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double GFx_NumberUtil_NaN();
extern "C" MemberFnPtr_14222e3f0 AS3_ThunkFunc1_Method_2;

struct UnboxArg_14222e3f0 {
    VM_14222e3f0* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_14222e3f0(VM_14222e3f0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14222e3f0
void AS3_ThunkFunc1_Func_2(
    const void*,
    VM_14222e3f0& vm,
    const ThunkInfo_14222e3f0& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_14222e3f0 args(vm, result, argc, argv, GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc1_Method_2.adj;
        AS3_ThunkFunc1_Method_2.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_14222e3f0

// @f4 0x14222e740
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject,4,Scaleform::GFx::AS3::Value>::Func   as3_marshalling.h:2626
namespace f4m_14222e750 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_146580278;
extern void (*AS3_ThunkFunc0_Method_2)(uint64_t, void*, Object*, void*);

void AS3_ThunkFunc0_Func_2(int32_t first, void* second, Object* object, void* value)
{
    AS3_ThunkFunc0_Method_2(DAT_146580278 + object->unknown010, value, object, value);
}
}   // namespace f4m_14222e750

// @f4 0x14222e760
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::Stage,46,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject>,long>::Func   as3_marshalling.h:2636
namespace f4m_14222e770 {
struct CheckResult_14222e770 { bool ok; };
struct RefCount_14222e770 { uint8_t pad00[0x20]; uint32_t refCount; };
struct Value_14222e770 { uint32_t flags; uint32_t pad04; void* bonus; uint64_t val0; uint64_t val1; };
struct VM_14222e770 { uint8_t pad00[0xa8]; bool exception; };
struct BaseA_14222e770 { void* a; };
struct BaseB_14222e770 { void* b; };
struct Obj_14222e770 : BaseA_14222e770, BaseB_14222e770 {};

extern "C" CheckResult_14222e770* AS3_Value_Convert2Int32(const Value_14222e770* self, CheckResult_14222e770* outRet, int32_t* outVal);
extern "C" void AS3_Value_AssignUnsafe(Value_14222e770* dst, RefCount_14222e770* obj);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RefCount_14222e770* obj);

struct SPtr_14222e770 {
    RefCount_14222e770* pObject;
    SPtr_14222e770() : pObject(nullptr) {}
    void Release() {
        RefCount_14222e770* p = pObject;
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1u)) {
            uint32_t rc = p->refCount;
            if (rc & 0x3fffffu) {
                p->refCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(p);
            }
        }
    }
};

typedef void (Obj_14222e770::*Method_14222e770)(SPtr_14222e770&, int32_t);
extern "C" Method_14222e770 AS3_ThunkFunc1_Method_3;

struct CallState_14222e770 {
    VM_14222e770& vm;
    Value_14222e770& result;
    SPtr_14222e770 resVal;
    int32_t a1;
    CallState_14222e770(VM_14222e770& v, Value_14222e770& r) : vm(v), result(r), resVal(), a1(0) {}
};

// Dispatches a 1-argument Scaleform AS3 method returning a smart pointer.
// src: PC_PDB_2019 0x14222e770
void Func_14222e770(
    const void* ti,
    VM_14222e770& vm,
    const Value_14222e770& selfVal,
    Value_14222e770& result,
    uint32_t argc,
    const Value_14222e770* argv)
{
    (void)ti;
    Obj_14222e770* obj = reinterpret_cast<Obj_14222e770*>(selfVal.val0);
    CallState_14222e770 st(vm, result);
    if (argc > 0) {
        CheckResult_14222e770 cr; AS3_Value_Convert2Int32(&argv[0], &cr, &st.a1);
    }
    if (!vm.exception) {
        (obj->*AS3_ThunkFunc1_Method_3)(st.resVal, st.a1);
    }
    if (!st.vm.exception) {
        Value_14222e770* r = &st.result;
        RefCount_14222e770* p = st.resVal.pObject;
        if (p) {
            p->refCount++;
            p->refCount &= 0x8fbfffffu;
        }
        AS3_Value_AssignUnsafe(r, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1u)) {
            uint32_t rc = p->refCount;
            if (rc & 0x3fffffu) {
                p->refCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(p);
            }
        }
    }
    st.resVal.Release();
}
}   // namespace f4m_14222e770

// @f4 0x14222e860
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,45,Scaleform::GFx::AS3::Value const ,bool>::Func   as3_marshalling.h:2636
namespace f4m_14222e870 {
struct Condition
{
    uint8_t unknown000[0xa8];
    uint8_t unknown0a8;
};

struct Holder
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern bool AS3_Value_Convert2Boolean(void* buffer);
extern int32_t DAT_14657fe38;
extern void (*AS3_ThunkFunc1_Method_4)(uint64_t target, void* context, uint32_t flag);

void AS3_ThunkFunc1_Func_3(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = AS3_Value_Convert2Boolean(buffer);
    if (condition->unknown0a8 == 0)
        AS3_ThunkFunc1_Method_4(target + DAT_14657fe38, context, flag);
}
}   // namespace f4m_14222e870

// @f4 0x14222e8c0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer,1,Scaleform::GFx::AS3::Value const ,bool>::Func   as3_marshalling.h:2636
namespace f4m_14222e8d0 {
struct Condition
{
    uint8_t unknown000[0xa8];
    uint8_t unknown0a8;
};

struct Holder
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern bool AS3_Value_Convert2Boolean(void* buffer);
extern int32_t DAT_14657ff58;
extern void (*AS3_ThunkFunc1_Method_5)(uint64_t target, void* context, uint32_t flag);

void AS3_ThunkFunc1_Func_4(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = AS3_Value_Convert2Boolean(buffer);
    if (condition->unknown0a8 == 0)
        AS3_ThunkFunc1_Method_5(target + DAT_14657ff58, context, flag);
}
}   // namespace f4m_14222e8d0

// @f4 0x14222f0d0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::Sprite,1,Scaleform::GFx::AS3::Value const ,bool>::Func   as3_marshalling.h:2636
namespace f4m_14222f0e0 {
struct Condition
{
    uint8_t unknown000[0xa8];
    uint8_t unknown0a8;
};

struct Holder
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern bool AS3_Value_Convert2Boolean(void* buffer);
extern int32_t DAT_146580788;
extern void (*AS3_ThunkFunc1_Method_6)(uint64_t target, void* context, uint32_t flag);

void AS3_ThunkFunc1_Func_5(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = AS3_Value_Convert2Boolean(buffer);
    if (condition->unknown0a8 == 0)
        AS3_ThunkFunc1_Method_6(target + DAT_146580788, context, flag);
}
}   // namespace f4m_14222f0e0

// @f4 0x14222f630
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,47,Scaleform::GFx::AS3::Value const ,double>::Func   as3_marshalling.h:2636
namespace f4m_14222f640 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct ThunkInfo_14222f640 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_14222f640 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_14222f640 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double GFx_NumberUtil_NaN();
extern "C" MemberFnPtr_14222f640 AS3_ThunkFunc1_Method_7;

struct UnboxArg_14222f640 {
    VM_14222f640* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_14222f640(VM_14222f640& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14222f640
void AS3_ThunkFunc1_Func_6(
    const void*,
    VM_14222f640& vm,
    const ThunkInfo_14222f640& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_14222f640 args(vm, result, argc, argv, GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc1_Method_7.adj;
        AS3_ThunkFunc1_Method_7.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_14222f640

// @f4 0x14222f730
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::Stage,48,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *,long>::Func   as3_marshalling.h:2653
namespace f4m_14222f740 {
// ActionScript 3 values, virtual machine and thunk argument block.
// Layouts follow the class definitions. // src: PDB 1.10.155

struct Value
{
    enum Kind
    {
        LastPrimitive = 9,
        KindMask = 31
    };

    union Payload
    {
        void* Object;   // +0x10
        double Number;
        struct
        {
            void* First;
            void* Second;
        } Pair;
    };

    unsigned int Flags;   // +0x00
    void* Bonus;          // +0x08
    Payload data;         // +0x10
};

struct VM
{
    char pad[0xa8];
    bool HandleException;   // +0xa8
};

// Unboxed arguments handed to the script method.
struct UnboxArgV2
{
    VM* Vm;        // +0x00
    Value* Result; // +0x08
    void* Arg0;    // +0x10
    long Arg1;     // +0x18
};

// Value::ReleaseInternal / Value::ReleaseWeakRef
void AS3_Value_ReleaseInternal(Value* value);
void AS3_Value_ReleaseWeakRef(Value* value);
// AS3::Impl::CoerceInternal
void AS3_Impl_CoerceInternal(VM* vm, const void* type, Value* out, const Value* in);
// Value::Convert2Int32
void AS3_Value_Convert2Int32(const Value* value, bool* ok, long* out);

extern const unsigned char AS3_fl_display_DisplayObjectTI[];   // DisplayObject type info
extern void (*AS3_ThunkFunc2_Method)(void* self, Value* result, void* arg0, long arg1);
extern int DAT_146580b58;                     // this-adjust delta for the method

// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::Stage,48,
//     Scaleform::GFx::AS3::Value const, Scaleform::GFx::AS3::Instances::fl_display::DisplayObject*,
//     long>::Func
// src: PC_PDB_2019 0x14222f740
void AS3_ThunkFunc2_Func(const void* formal, VM& vm, const Value& obj, Value& result, unsigned int argc,
                   const Value* argv)
{
    void* instance = obj.data.Object;

    UnboxArgV2 args;
    args.Vm = &vm;
    args.Result = &result;
    args.Arg0 = 0;

    if (argc > 0)
    {
        Value converted;
        converted.Flags = 0;
        converted.Bonus = 0;
        AS3_Impl_CoerceInternal(&vm, AS3_fl_display_DisplayObjectTI, &converted, argv);
        args.Arg0 = converted.data.Object;
        if (static_cast<Value::Kind>(converted.Flags & Value::KindMask) > Value::LastPrimitive)
        {
            if ((unsigned char)(converted.Flags >> 9) & 1)
                AS3_Value_ReleaseWeakRef(&converted);
            else
                AS3_Value_ReleaseInternal(&converted);
        }
    }

    args.Arg1 = 0;
    long arg1 = 0;
    if (!vm.HandleException && argc > 1)
    {
        bool ok;
        AS3_Value_Convert2Int32(argv + 1, &ok, &args.Arg1);
        arg1 = args.Arg1;
    }

    if (!vm.HandleException)
        AS3_ThunkFunc2_Method((char*)instance + DAT_146580b58, args.Result, args.Arg0, arg1);
}
}   // namespace f4m_14222f740

// @f4 0x14222fbf0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject,7,Scaleform::GFx::AS3::Value const ,bool>::Func   as3_marshalling.h:2636
namespace f4m_14222fc00 {
struct Condition
{
    uint8_t unknown000[0xa8];
    uint8_t unknown0a8;
};

struct Holder
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern bool AS3_Value_Convert2Boolean(void* buffer);
extern int32_t DAT_1465802a8;
extern void (*AS3_ThunkFunc1_Method_8)(uint64_t target, void* context, uint32_t flag);

void AS3_ThunkFunc1_Func_7(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = AS3_Value_Convert2Boolean(buffer);
    if (condition->unknown0a8 == 0)
        AS3_ThunkFunc1_Method_8(target + DAT_1465802a8, context, flag);
}
}   // namespace f4m_14222fc00

// @f4 0x14222fcc0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer,4,Scaleform::GFx::AS3::Value const ,bool>::Func   as3_marshalling.h:2636
namespace f4m_14222fcd0 {
struct Condition
{
    uint8_t unknown000[0xa8];
    uint8_t unknown0a8;
};

struct Holder
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern bool AS3_Value_Convert2Boolean(void* buffer);
extern int32_t DAT_14657ff88;
extern void (*AS3_ThunkFunc1_Method_9)(uint64_t target, void* context, uint32_t flag);

void AS3_ThunkFunc1_Func_8(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = AS3_Value_Convert2Boolean(buffer);
    if (condition->unknown0a8 == 0)
        AS3_ThunkFunc1_Method_9(target + DAT_14657ff88, context, flag);
}
}   // namespace f4m_14222fcd0

// @f4 0x14222fe10
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,7,Scaleform::GFx::AS3::Value const ,bool>::Func   as3_marshalling.h:2636
namespace f4m_14222fe20 {
struct Condition
{
    uint8_t unknown000[0xa8];
    uint8_t unknown0a8;
};

struct Holder
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern bool AS3_Value_Convert2Boolean(void* buffer);
extern int32_t DAT_14657fbd8;
extern void (*AS3_ThunkFunc1_Method_10)(uint64_t target, void* context, uint32_t flag);

void AS3_ThunkFunc1_Func_9(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = AS3_Value_Convert2Boolean(buffer);
    if (condition->unknown0a8 == 0)
        AS3_ThunkFunc1_Method_10(target + DAT_14657fbd8, context, flag);
}
}   // namespace f4m_14222fe20

// @f4 0x142230020
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::Stage,9,Scaleform::GFx::AS3::Value const ,double>::Func   as3_marshalling.h:2636
namespace f4m_142230030 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct ThunkInfo_142230030 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_142230030 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_142230030 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double GFx_NumberUtil_NaN();
extern "C" MemberFnPtr_142230030 AS3_ThunkFunc1_Method_11;

struct UnboxArg_142230030 {
    VM_142230030* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_142230030(VM_142230030& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x142230030
void AS3_ThunkFunc1_Func_10(
    const void*,
    VM_142230030& vm,
    const ThunkInfo_142230030& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_142230030 args(vm, result, argc, argv, GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc1_Method_11.adj;
        AS3_ThunkFunc1_Method_11.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_142230030

// @f4 0x142230120
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::BitmapData,6,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *,Scaleform::GFx::AS3::Ins   as3_marshalling.h:2653
namespace f4m_142230130 {
struct Object
{
    uint8_t unknown000[0xa8];
    uint8_t unknown0a8;
};

struct Source
{
    uint8_t unknown000[0x10];
    uint8_t* unknown010;
};

struct Result
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
};

struct Aux
{
    uint64_t unknown000;
    uint64_t unknown008;
};

void AS3_UnboxArgV2_ctor(Result* result, Object* object, uint64_t value, int32_t count, uint64_t extra, Aux* aux);

extern int32_t DAT_14657f998;
extern void (*AS3_ThunkFunc2_Method_2)(uint8_t*, uint64_t, uint64_t, uint64_t);

void AS3_ThunkFunc2_Func_2(void* context, Object* object, Source* source, uint64_t value, int32_t count, uint64_t extra)
{
    uint8_t* data = source->unknown010;
    Result result;
    Aux aux = {};
    AS3_UnboxArgV2_ctor(&result, object, value, count, extra, &aux);
    if (object->unknown0a8 != 0)
        return;
    AS3_ThunkFunc2_Method_2(data + DAT_14657f998, result.unknown008, result.unknown010, result.unknown018);
}
}   // namespace f4m_142230130

// @f4 0x1422302c0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,49,Scaleform::GFx::AS3::Value const ,double>::Func   as3_marshalling.h:2636
namespace f4m_1422302d0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct ThunkInfo_1422302d0 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_1422302d0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_1422302d0 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double GFx_NumberUtil_NaN();
extern "C" MemberFnPtr_1422302d0 AS3_ThunkFunc1_Method_12;

struct UnboxArg_1422302d0 {
    VM_1422302d0* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_1422302d0(VM_1422302d0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x1422302d0
void AS3_ThunkFunc1_Func_11(
    const void*,
    VM_1422302d0& vm,
    const ThunkInfo_1422302d0& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_1422302d0 args(vm, result, argc, argv, GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc1_Method_12.adj;
        AS3_ThunkFunc1_Method_12.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_1422302d0

// @f4 0x142230690
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::Stage,50,Scaleform::GFx::AS3::Value const ,long,long>::Func   as3_marshalling.h:2653
namespace f4m_1422306a0 {
// src: PC_PDB_2019 0x1422306a0
// Scaleform AS3 thunk for Stage method 50 (int and int arguments, returns a value): unboxes the arguments (defaults
// when missing), calls the method through the thunk's member-function pointer unless the VM is handling an
// exception, then boxes the returned number into the result value.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl_display
{
class __multiple_inheritance Stage;
}
}

class Value;

typedef void (Instances::fl_display::Stage::*StageMethod1422306a0)(Value& result, long a0, long a1);
extern StageMethod1422306a0 AS3_ThunkFunc2_Method_3;   // the thunk's method pointer (code, this adjustment)

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

class Object;

class CheckResult
{
public:
    CheckResult() {}

    bool Result;
};

class Value
{
public:
    enum
    {
        kNumber = 4,
        kKindMask = 0x1f
    };

    struct VU
    {
        double V1;
        void* V2;
    };

    Object* GetObject() const { return static_cast<Object*>(value.V2Obj); }
    CheckResult Convert2Int32(long& result) const;

    void SetKind(unsigned k) { Flags = (Flags & ~kKindMask) | k; }
    void AssignUnsafe(double v)
    {
        SetKind(kNumber);
        VU u;
        u.V1 = v;
        value.vu = u;
    }

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    union
    {
        VU vu;
        void* V2Obj;
    } value;
};


template <class R>
struct UnboxArgV0;

template <>
struct UnboxArgV0<const Value>
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), r(aresult) {}

    VM& vm;
    Value& r;
};

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& d) : d0(d) {}

    A0 d0;
};

template <class A0, class A1>
struct DefArgs2 : public DefArgs1<A0>
{
    DefArgs2(const A0& ad0, const A1& ad1) : DefArgs1<A0>(ad0), d1(ad1) {}

    A1 d1;
};

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
            argv[0].Convert2Int32(a0);
    }

    A0 a0;
};

template <class R, class A0, class A1>
struct UnboxArgV2 : public UnboxArgV1<R, A0>
{
    UnboxArgV2(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs2<A0, A1>& da)
        : UnboxArgV1<R, A0>(avm, aresult, argc, argv, da), a1(da.d1)
    {
        if (!avm.IsException() && argc > 1)
            argv[1].Convert2Int32(a1);
    }

    A1 a1;
};

struct ThunkInfo;

template <class T, int N, class R, class A0, class A1>
struct ThunkFunc2
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc2<Instances::fl_display::Stage, 50, const Value, long, long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                    Value& result, unsigned int argc,
                                                                    const Value* argv)
{
    Instances::fl_display::Stage* self = reinterpret_cast<Instances::fl_display::Stage*>(obj.GetObject());
    UnboxArgV2<const Value, long, long> args(
        vm, result, argc, argv,
        DefArgs2<long, long>(0, 0));
    if (!vm.IsException())
        (self->*AS3_ThunkFunc2_Method_3)(args.r, args.a0, args.a1);
}
}
}
}
}   // namespace f4m_1422306a0

// @f4 0x142230860
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::BitmapData,7,Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Instances::fl_display::BitmapData *>::Func   as3_marshalling.h:2636
namespace f4m_142230870 {
extern "C" char AS3_fl_display_BitmapDataTI;
extern "C" int DAT_14657f9a8;

struct Value
{
    int Flags;
    char pad[4];
    unsigned __int64 Bonus;
    unsigned __int64 value;
};

struct VM
{
    char pad[0xa8];
    char flag;
};

struct ThunkInfo
{
    char pad[0x30];
};

extern "C" void (*AS3_ThunkFunc1_Method_13)(void*, Value&, void*);
extern "C" void AS3_Impl_CoerceInternal(VM&, void*, Value*, const Value*);
extern "C" void AS3_Value_ReleaseWeakRef(Value*);
extern "C" void AS3_Value_ReleaseInternal(Value*);

// src: PC_PDB_2019 0x142230870
void AS3_ThunkFunc1_Func_12(const ThunkInfo& info, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv)
{
    void* objPtr = (void*)obj.value;
    unsigned int zero = 0;
    void* ptr = 0;
    if (argc > zero)
    {
        Value local;
        local.Flags = 0;
        local.Bonus = 0;
        AS3_Impl_CoerceInternal(vm, &AS3_fl_display_BitmapDataTI, &local, argv);
        int flags = local.Flags;
        ptr = (void*)local.value;
        if ((flags & 0x1f) > 9)
        {
            unsigned char shifted = (unsigned char)((unsigned int)flags >> 9);
            if ((shifted & 1) != 0)
                AS3_Value_ReleaseWeakRef(&local);
            else
                AS3_Value_ReleaseInternal(&local);
        }
    }
    if (vm.flag == 0)
        AS3_ThunkFunc1_Method_13((char*)objPtr + DAT_14657f9a8, result, ptr);
}
}   // namespace f4m_142230870

// @f4 0x142230a20
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject,9,Scaleform::GFx::AS3::Value const ,bool>::Func   as3_marshalling.h:2636
namespace f4m_142230a30 {
struct Condition
{
    uint8_t unknown000[0xa8];
    uint8_t unknown0a8;
};

struct Holder
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern bool AS3_Value_Convert2Boolean(void* buffer);
extern int32_t DAT_1465802c8;
extern void (*AS3_ThunkFunc1_Method_14)(uint64_t target, void* context, uint32_t flag);

void AS3_ThunkFunc1_Func_13(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = AS3_Value_Convert2Boolean(buffer);
    if (condition->unknown0a8 == 0)
        AS3_ThunkFunc1_Method_14(target + DAT_1465802c8, context, flag);
}
}   // namespace f4m_142230a30

// @f4 0x1422310b0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,51,Scaleform::GFx::AS3::Value const ,double>::Func   as3_marshalling.h:2636
namespace f4m_1422310c0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct ThunkInfo_1422310c0 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_1422310c0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_1422310c0 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double GFx_NumberUtil_NaN();
extern "C" MemberFnPtr_1422310c0 AS3_ThunkFunc1_Method_15;

struct UnboxArg_1422310c0 {
    VM_1422310c0* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_1422310c0(VM_1422310c0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x1422310c0
void AS3_ThunkFunc1_Func_14(
    const void*,
    VM_1422310c0& vm,
    const ThunkInfo_1422310c0& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_1422310c0 args(vm, result, argc, argv, GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc1_Method_15.adj;
        AS3_ThunkFunc1_Method_15.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_1422310c0

// @f4 0x142231140
// Scaleform::GFx::AS3::ThunkFunc5<Scaleform::GFx::AS3::Instances::fl_display::BitmapData,8,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_display::BitmapData *,Scaleform::GFx::AS3:   as3_marshalling.h:2710
namespace f4m_142231150 {
struct Context_142231150 {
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
    uint64_t unka0;                      
    uint8_t flag;                        
};

struct Provider_142231150 {
    uint64_t unk00;                      
    uint64_t unk08;                      
    uint8_t* base;                       
};

struct Frame_142231150 {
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
};

struct Result_142231150 {
    uint64_t unk00;                      
    uint64_t unk08;                      
    uint64_t unk10;                      
    uint64_t unk18;                      
    uint64_t unk20;                      
    uint32_t unk28;                      
    uint32_t unk2c;                      
    uint32_t unk30;                      
};

struct InitBlock_142231150 {
    uint64_t unk00;                      
    uint64_t unk08;                      
    uint64_t unk10;                      
    uint32_t unk18;                      
    uint32_t unk1c;                      
    uint32_t unk20;                      
    uint32_t unk24;                      
};

struct Variant_142231150 {
    int32_t bits;                        
    uint64_t value;                      
    uint64_t extra;                      

    void Release();
};

struct Name_142231150 {
    const char* data;                    
};

extern "C" {
extern char AS3_fl_geom_PointTI;
extern int32_t DAT_14657f9b8;
extern void (*AS3_ThunkFunc5_Method)(uint8_t*, uint64_t, uint64_t, uint64_t, uint64_t, uint32_t, uint32_t);
}

void AS3_UnboxArgV2_ctor_2(Result_142231150* result, Context_142231150* context, void* arg4, uint32_t count, Frame_142231150* frame, InitBlock_142231150* init);
void AS3_Impl_CoerceInternal(Context_142231150* context, const char* name, Variant_142231150* variant, uint64_t* slot);
void AS3_Value_Convert2UInt32(void* field, Name_142231150* name, uint32_t* out);
void AS3_Value_ReleaseWeakRef(Variant_142231150* variant);
void AS3_Value_ReleaseInternal(Variant_142231150* variant);

inline void Variant_142231150::Release()
{
    int32_t bitsCopy = bits;
    if ((bitsCopy & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
            AS3_Value_ReleaseWeakRef(this);
        else
            AS3_Value_ReleaseInternal(this);
    }
}

void AS3_ThunkFunc5_Func(void* self, Context_142231150* context, Provider_142231150* provider,
                   void* arg4, uint32_t count, Frame_142231150* frame)
{
    uint8_t* base = provider->base;
    Result_142231150 result;
    Name_142231150 name;

    {
        InitBlock_142231150 init;
        init.unk00 = 0;
        init.unk08 = 0;
        init.unk10 = 0;
        init.unk18 = 0;
        init.unk20 = 0;
        AS3_UnboxArgV2_ctor_2(&result, context, arg4, count, frame, &init);
    }

    result.unk20 = 0;
    if (context->flag == 0 && count > 2) {
        Variant_142231150 variant;
        variant.bits = 0;
        variant.value = 0;
        AS3_Impl_CoerceInternal(context, &AS3_fl_geom_PointTI, &variant, &frame->unk40);
        result.unk20 = variant.extra;
        variant.Release();
    }

    result.unk28 = 0;
    if (context->flag == 0 && count > 3)
        AS3_Value_Convert2UInt32(&frame->unk60, &name, &result.unk28);

    result.unk30 = 0;
    if (context->flag == 0 && count > 4)
        AS3_Value_Convert2UInt32(&frame->unk80, &name, &result.unk30);

    uint32_t last = result.unk30;
    if (context->flag == 0)
        AS3_ThunkFunc5_Method(base + DAT_14657f9b8, result.unk08, result.unk10, result.unk18,
                      result.unk20, result.unk28, last);
}
}   // namespace f4m_142231150

// @f4 0x142231650
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject,11,Scaleform::GFx::AS3::Value const ,long>::Func   as3_marshalling.h:2636
namespace f4m_142231660 {
// src: PC_PDB_2019 0x142231660

// The Scaleform AS3 value type, the virtual machine, the thunk table entry and the dispatch
// helper this thunk uses are not part of the shared headers, so the pieces the function needs
// are declared here.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class VM;
class Value;
struct ThunkInfo;

namespace Instances
{
namespace fl_display
{
class InteractiveObject;
}
}  // namespace Instances

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

// Outcome of a value coercion: false when the value could not be converted.
class CheckResult
{
public:
    CheckResult(bool result);
    CheckResult(const CheckResult& other);

    bool Result;
};

// The AS3 virtual machine. Only the exception flag is used here, but the members before it
// are named so the flag keeps the offset the engine's own code gives it: the two reference
// members, the initializer counter and the heap pointer, then the operand stack, the register
// file and the scope stack of the current call frame, which this function never touches.
class VM
{
public:
    virtual void Unused();

    bool Initialized;                        // 0x08
    bool InDestructor;                       // 0x09
    bool LoadingAbcFile;                     // 0x0a
    void* pStringManager;                    // 0x10
    void* pGCGuard;                          // 0x18
    void* pFlashUI;                          // 0x20
    int InInitializer;                       // 0x28
    void* pMemoryHeap;                       // 0x30
    void* pXMLSupport;                       // 0x38
    unsigned __int64 OpStack[4];             // 0x40
    unsigned __int64 RegisterFile[5];        // 0x60
    unsigned __int64 ScopeStack[4];          // 0x88
    bool HandleException;                    // 0xa8, set while an AS3 exception unwinds
};

// An AS3 value: the type flags, the extra word and the payload.
class Value
{
public:
    CheckResult Convert2Int32(long& result) const;

    unsigned long Flags;                     // 0x00
    unsigned __int64 Bonus;                  // 0x08
    union
    {
        void* m_pointer;
        unsigned __int64 m_integer;
        double m_number;
        unsigned __int64 m_bits[2];
    } value;                                 // 0x10
};

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl_display
{

// The event-dispatch base of the display tree and the interface a display object offers to
// the Flash player; a display object is both.
class EventDispatcherBase
{
public:
    virtual void Unused1();
};

class IPlayerObject
{
public:
    virtual void Unused2();
};

class InteractiveObject : public EventDispatcherBase, public IPlayerObject
{
public:
    void tabIndexSet(const Value& value, long index);
};

}  // namespace fl_display
}  // namespace Instances

// Entry of the table of compiled method pointers: the function to call and the adjustment the
// engine applies to the object pointer. Filled in when the unit is registered.
typedef void (Instances::fl_display::InteractiveObject::*MethodPtr)(const Value&, long);

extern MethodPtr AS3_ThunkFunc1_Method_16;

// Unboxes the argument of a one-argument method and keeps the value the method is called on.
class UnboxArg1
{
public:
    UnboxArg1(VM& vm, Value& result, unsigned argc, const Value* argv);

    VM* m_pVM;
    Value* m_pResult;
    long m_arg;
};

inline UnboxArg1::UnboxArg1(VM& vm, Value& result, unsigned argc, const Value* argv)
    : m_pVM(&vm), m_pResult(&result), m_arg(0)
{
    if (argc > 0)
        argv->Convert2Int32(m_arg);
}

// A thunk of the AS3 method table: it unboxes the value arguments and forwards them to the
// native method the table entry names.
template <class T, int Id, class P1, class R>
class ThunkFunc1
{
public:
    static void Func(const ThunkInfo& thunkInfo, VM& vm, const Value& obj, Value& result, unsigned argc,
                     const Value* argv);
};

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

template <class T, int Id, class P1, class R>
void ThunkFunc1<T, Id, P1, R>::Func(const ThunkInfo& thunkInfo, VM& vm, const Value& obj, Value& result,
                                    unsigned argc, const Value* argv)
{
    T* pthis = (T*)obj.value.m_pointer;
    UnboxArg1 args(vm, result, argc, argv);
    if (!vm.HandleException)
        (pthis->*AS3_ThunkFunc1_Method_16)(*args.m_pResult, args.m_arg);
}

template class ThunkFunc1<Instances::fl_display::InteractiveObject, 11, const Value, long>;

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_142231660

// @f4 0x142231930
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,11,Scaleform::GFx::AS3::Value const ,double>::Func   as3_marshalling.h:2636
namespace f4m_142231940 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct ThunkInfo_142231940 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_142231940 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_142231940 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double GFx_NumberUtil_NaN();
extern "C" MemberFnPtr_142231940 AS3_ThunkFunc1_Method_17;

struct UnboxArg_142231940 {
    VM_142231940* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_142231940(VM_142231940& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x142231940
void AS3_ThunkFunc1_Func_15(
    const void*,
    VM_142231940& vm,
    const ThunkInfo_142231940& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_142231940 args(vm, result, argc, argv, GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc1_Method_17.adj;
        AS3_ThunkFunc1_Method_17.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_142231940

// @f4 0x142231c00
// Scaleform::GFx::AS3::ThunkFunc6<Scaleform::GFx::AS3::Instances::fl_display::BitmapData,9,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_display::BitmapData *,Scaleform::GFx::AS3:   as3_marshalling.h:2731
namespace f4m_142231c10 {
struct Value_142231c10
{
    union
    {
        uint64_t raw00;                 
        int32_t bits;                   
    };
    uint64_t value;                     
    uint64_t extra;                     
    uint64_t unk18;                     
};

struct Local_142231c10
{
    Value_142231c10 result;             
    uint64_t unk20;                     
    uint8_t unk28;                      
};

struct Unboxer_142231c10
{
    uint64_t unk00;                     
    void* unk08;                        
    void* unk10;                        
    void* unk18;                        
    uint64_t unk20;                     
    uint64_t unk28;                     
    uint64_t unk30;                     
    uint64_t unk38;                     
};

struct VM_142231c10
{
    uint8_t unk00[0xa8];                
    uint8_t flag;                       
};

struct Defaults_142231c10
{
    uint8_t unk00[0x40];                
    Value_142231c10 optional2;          
    Value_142231c10 optional3;          
    Value_142231c10 optional4;          
    Value_142231c10 optional5;          
};

struct ThunkInfo_142231c10
{
    uint64_t unk00;                     
    uint64_t unk08;                     
    uint8_t* table;                     
};

void AS3_UnboxArgV2_ctor_2(Unboxer_142231c10* self, VM_142231c10* vm, const void* args, uint32_t count, Defaults_142231c10* defaults, Local_142231c10* out);
void AS3_Impl_CoerceInternal(VM_142231c10* vm, const void* typeInfo, Value_142231c10* out, const Value_142231c10* in);
void AS3_Value_ReleaseWeakRef(Value_142231c10* value);
void AS3_Value_ReleaseInternal(Value_142231c10* value);
bool AS3_Value_Convert2Boolean(const Value_142231c10* value);

extern char AS3_fl_geom_PointTI;
extern char AS3_fl_display_BitmapDataTI;
extern int32_t DAT_14657f9c8;
extern void (*AS3_ThunkFunc6_Method)(uint8_t* context, void* a, void* b, void* c, uint64_t d, uint64_t e, uint64_t f, bool g);

static inline void Release_142231c10(Value_142231c10* value)
{
    int32_t bitsCopy = value->bits;
    if ((bitsCopy & 0x1f) > 9)
    {
        if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
            AS3_Value_ReleaseWeakRef(value);
        else
            AS3_Value_ReleaseInternal(value);
    }
}

void AS3_ThunkFunc6_Func(void* context, VM_142231c10* vm, ThunkInfo_142231c10* info, const void* args, uint32_t count, Defaults_142231c10* defaults)
{
    uint8_t* table = info->table;
    Local_142231c10 local;
    Unboxer_142231c10 unboxer;

    local.result.raw00 = 0;
    local.result.value = 0;
    local.result.extra = 0;
    local.result.unk18 = 0;
    local.unk20 = 0;
    local.unk28 = 0;

    AS3_UnboxArgV2_ctor_2(&unboxer, vm, args, count, defaults, &local);

    uint64_t extra3 = 0;

    uint64_t extra1 = 0;
    if (vm->flag == 0 && count > 2)
    {
        local.result.bits = 0;
        local.result.value = 0;
        AS3_Impl_CoerceInternal(vm, &AS3_fl_geom_PointTI, &local.result, &defaults->optional2);
        extra1 = local.result.extra;
        Release_142231c10(&local.result);
    }

    uint64_t extra2 = 0;
    if (vm->flag == 0 && count > 3)
    {
        local.result.bits = 0;
        local.result.value = 0;
        AS3_Impl_CoerceInternal(vm, &AS3_fl_display_BitmapDataTI, &local.result, &defaults->optional3);
        extra2 = local.result.extra;
        Release_142231c10(&local.result);
    }

    if (vm->flag == 0 && count > 4)
    {
        local.result.bits = 0;
        local.result.value = 0;
        AS3_Impl_CoerceInternal(vm, &AS3_fl_geom_PointTI, &local.result, &defaults->optional4);
        extra3 = local.result.extra;
        Release_142231c10(&local.result);
    }

    bool fifth = false;
    if (vm->flag == 0 && count > 5)
        fifth = AS3_Value_Convert2Boolean(&defaults->optional5);

    if (vm->flag == 0)
        AS3_ThunkFunc6_Method(table + DAT_14657f9c8, unboxer.unk08, unboxer.unk10, unboxer.unk18, extra1, extra2, extra3, fifth);
}
}   // namespace f4m_142231c10

// @f4 0x142231df0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,53,Scaleform::GFx::AS3::Value const ,double>::Func   as3_marshalling.h:2636
namespace f4m_142231e00 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct ThunkInfo_142231e00 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_142231e00 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_142231e00 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double GFx_NumberUtil_NaN();
extern "C" MemberFnPtr_142231e00 AS3_ThunkFunc1_Method_18;

struct UnboxArg_142231e00 {
    VM_142231e00* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_142231e00(VM_142231e00& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x142231e00
void AS3_ThunkFunc1_Func_16(
    const void*,
    VM_142231e00& vm,
    const ThunkInfo_142231e00& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_142231e00 args(vm, result, argc, argv, GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc1_Method_18.adj;
        AS3_ThunkFunc1_Method_18.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_142231e00

// @f4 0x142232220
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::BitmapData,10,Scaleform::GFx::AS3::Value const >::Func   as3_marshalling.h:2626
namespace f4m_142232230 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_14657f9d8;
extern void (*AS3_ThunkFunc0_Method_5)(uint64_t, void*, Object*, void*);

void AS3_ThunkFunc0_Func_3(int32_t first, void* second, Object* object, void* value)
{
    AS3_ThunkFunc0_Method_5(DAT_14657f9d8 + object->unknown010, value, object, value);
}
}   // namespace f4m_142232230

// @f4 0x1422324e0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer,10,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject>,long>::Func   as3_marshalling.h:2636
namespace f4m_1422324f0 {
struct CheckResult_1422324f0 { bool ok; };
struct RefCount_1422324f0 { uint8_t pad00[0x20]; uint32_t refCount; };
struct Value_1422324f0 { uint32_t flags; uint32_t pad04; void* bonus; uint64_t val0; uint64_t val1; };
struct VM_1422324f0 { uint8_t pad00[0xa8]; bool exception; };
struct BaseA_1422324f0 { void* a; };
struct BaseB_1422324f0 { void* b; };
struct Obj_1422324f0 : BaseA_1422324f0, BaseB_1422324f0 {};

extern "C" CheckResult_1422324f0* AS3_Value_Convert2Int32(const Value_1422324f0* self, CheckResult_1422324f0* outRet, int32_t* outVal);
extern "C" void AS3_Value_AssignUnsafe(Value_1422324f0* dst, RefCount_1422324f0* obj);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RefCount_1422324f0* obj);

struct SPtr_1422324f0 {
    RefCount_1422324f0* pObject;
    SPtr_1422324f0() : pObject(nullptr) {}
    void Release() {
        RefCount_1422324f0* p = pObject;
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1u)) {
            uint32_t rc = p->refCount;
            if (rc & 0x3fffffu) {
                p->refCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(p);
            }
        }
    }
};

typedef void (Obj_1422324f0::*Method_1422324f0)(SPtr_1422324f0&, int32_t);
extern "C" Method_1422324f0 AS3_ThunkFunc1_Method_19;

struct CallState_1422324f0 {
    VM_1422324f0& vm;
    Value_1422324f0& result;
    SPtr_1422324f0 resVal;
    int32_t a1;
    CallState_1422324f0(VM_1422324f0& v, Value_1422324f0& r) : vm(v), result(r), resVal(), a1(0) {}
};

// Dispatches a 1-argument Scaleform AS3 method returning a smart pointer.
// src: PC_PDB_2019 0x1422324f0
void Func_1422324f0(
    const void* ti,
    VM_1422324f0& vm,
    const Value_1422324f0& selfVal,
    Value_1422324f0& result,
    uint32_t argc,
    const Value_1422324f0* argv)
{
    (void)ti;
    Obj_1422324f0* obj = reinterpret_cast<Obj_1422324f0*>(selfVal.val0);
    CallState_1422324f0 st(vm, result);
    if (argc > 0) {
        CheckResult_1422324f0 cr; AS3_Value_Convert2Int32(&argv[0], &cr, &st.a1);
    }
    if (!vm.exception) {
        (obj->*AS3_ThunkFunc1_Method_19)(st.resVal, st.a1);
    }
    if (!st.vm.exception) {
        Value_1422324f0* r = &st.result;
        RefCount_1422324f0* p = st.resVal.pObject;
        if (p) {
            p->refCount++;
            p->refCount &= 0x8fbfffffu;
        }
        AS3_Value_AssignUnsafe(r, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1u)) {
            uint32_t rc = p->refCount;
            if (rc & 0x3fffffu) {
                p->refCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(p);
            }
        }
    }
    st.resVal.Release();
}
}   // namespace f4m_1422324f0

// @f4 0x1422325e0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::Sprite,9,Scaleform::GFx::AS3::Value const ,bool>::Func   as3_marshalling.h:2636
namespace f4m_1422325f0 {
struct Condition
{
    uint8_t unknown000[0xa8];
    uint8_t unknown0a8;
};

struct Holder
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern bool AS3_Value_Convert2Boolean(void* buffer);
extern int32_t DAT_146580808;
extern void (*AS3_ThunkFunc1_Method_20)(uint64_t target, void* context, uint32_t flag);

void AS3_ThunkFunc1_Func_17(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = AS3_Value_Convert2Boolean(buffer);
    if (condition->unknown0a8 == 0)
        AS3_ThunkFunc1_Method_20(target + DAT_146580808, context, flag);
}
}   // namespace f4m_1422325f0

// @f4 0x1422326b0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::Stage,15,Scaleform::GFx::AS3::Value const ,double>::Func   as3_marshalling.h:2636
namespace f4m_1422326c0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct ThunkInfo_1422326c0 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_1422326c0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_1422326c0 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double GFx_NumberUtil_NaN();
extern "C" MemberFnPtr_1422326c0 AS3_ThunkFunc1_Method_21;

struct UnboxArg_1422326c0 {
    VM_1422326c0* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_1422326c0(VM_1422326c0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x1422326c0
void AS3_ThunkFunc1_Func_18(
    const void*,
    VM_1422326c0& vm,
    const ThunkInfo_1422326c0& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_1422326c0 args(vm, result, argc, argv, GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc1_Method_21.adj;
        AS3_ThunkFunc1_Method_21.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_1422326c0

// @f4 0x142233110
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::SimpleButton,3,Scaleform::GFx::AS3::Value const ,bool>::Func   as3_marshalling.h:2636
namespace f4m_142233120 {
struct Condition
{
    uint8_t unknown000[0xa8];
    uint8_t unknown0a8;
};

struct Holder
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern bool AS3_Value_Convert2Boolean(void* buffer);
extern int32_t DAT_1465806a8;
extern void (*AS3_ThunkFunc1_Method_23)(uint64_t target, void* context, uint32_t flag);

void AS3_ThunkFunc1_Func_19(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = AS3_Value_Convert2Boolean(buffer);
    if (condition->unknown0a8 == 0)
        AS3_ThunkFunc1_Method_23(target + DAT_1465806a8, context, flag);
}
}   // namespace f4m_142233120

// @f4 0x142233790
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::Sprite,11,Scaleform::GFx::AS3::Value const >::Func   as3_marshalling.h:2626
namespace f4m_1422337a0 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_146580828;
extern void (*AS3_ThunkFunc0_Method_6)(uint64_t, void*, Object*, void*);

void AS3_ThunkFunc0_Func_4(int32_t first, void* second, Object* object, void* value)
{
    AS3_ThunkFunc0_Method_6(DAT_146580828 + object->unknown010, value, object, value);
}
}   // namespace f4m_1422337a0

// @f4 0x142233860
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::Stage,17,Scaleform::GFx::AS3::Value const ,bool>::Func   as3_marshalling.h:2636
namespace f4m_142233870 {
struct Condition
{
    uint8_t unknown000[0xa8];
    uint8_t unknown0a8;
};

struct Holder
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern bool AS3_Value_Convert2Boolean(void* buffer);
extern int32_t DAT_146580968;
extern void (*AS3_ThunkFunc1_Method_24)(uint64_t target, void* context, uint32_t flag);

void AS3_ThunkFunc1_Func_20(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = AS3_Value_Convert2Boolean(buffer);
    if (condition->unknown0a8 == 0)
        AS3_ThunkFunc1_Method_24(target + DAT_146580968, context, flag);
}
}   // namespace f4m_142233870

// @f4 0x142233c10
// Scaleform::GFx::AS3::ThunkFunc3<Scaleform::GFx::AS3::Instances::fl_display::BitmapData,13,Scaleform::GFx::AS3::Value const ,long,long,unsigned long>::Func   as3_marshalling.h:2671
namespace f4m_142233c20 {
// src: PC_PDB_2019 0x142233c20
// Scaleform AS3 thunk for BitmapData method 13 (3 numeric arguments): unboxes the arguments (defaults when missing,
// stopping at an exception), calls the method through the thunk's member-function pointer unless the VM is
// handling an exception.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl_display
{
class __multiple_inheritance BitmapData;
}
}

class Value;

typedef void (Instances::fl_display::BitmapData::*BitmapDataMethod142233c20)(Value& result, long a0, long a1, unsigned long a2);
extern BitmapDataMethod142233c20 AS3_ThunkFunc3_Method;   // the thunk's method pointer (code, this adjustment)

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

class Object;

class CheckResult
{
public:
    CheckResult() {}

    bool Result;
};

class Value
{
public:
    Object* GetObject() const { return pObj; }
    CheckResult Convert2Int32(long& result) const;
    CheckResult Convert2UInt32(unsigned long& result) const;

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    Object* pObj;
    void* pV2;
};

template <class R>
struct UnboxArgV0;

template <>
struct UnboxArgV0<const Value>
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), r(aresult) {}

    VM& vm;
    Value& r;
};

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& ad0) : d0(ad0) {}

    A0 d0;
};

template <class A0, class A1>
struct DefArgs2 : public DefArgs1<A0>
{
    DefArgs2(const A0& ad0, const A1& ad1) : DefArgs1<A0>(ad0), d1(ad1) {}

    A1 d1;
};

template <class A0, class A1, class A2>
struct DefArgs3 : public DefArgs2<A0, A1>
{
    DefArgs3(const A0& ad0, const A1& ad1, const A2& ad2) : DefArgs2<A0, A1>(ad0, ad1), d2(ad2) {}

    A2 d2;
};

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
            argv[0].Convert2Int32(a0);
    }

    A0 a0;
};

template <class R, class A0, class A1>
struct UnboxArgV2 : public UnboxArgV1<R, A0>
{
    UnboxArgV2(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs2<A0, A1>& da)
        : UnboxArgV1<R, A0>(avm, aresult, argc, argv, da), a1(da.d1)
    {
        if (!avm.IsException() && argc > 1)
            argv[1].Convert2Int32(a1);
    }

    A1 a1;
};

template <class R, class A0, class A1, class A2>
struct UnboxArgV3 : public UnboxArgV2<R, A0, A1>
{
    UnboxArgV3(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs3<A0, A1, A2>& da)
        : UnboxArgV2<R, A0, A1>(avm, aresult, argc, argv, da), a2(da.d2)
    {
        if (!avm.IsException() && argc > 2)
            argv[2].Convert2UInt32(a2);
    }

    A2 a2;
};

struct ThunkInfo;

template <class T, int N, class R, class A0, class A1, class A2>
struct ThunkFunc3
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc3<Instances::fl_display::BitmapData, 13, const Value, long, long, unsigned long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result,
    unsigned int argc, const Value* argv)
{
    Instances::fl_display::BitmapData* self = reinterpret_cast<Instances::fl_display::BitmapData*>(obj.GetObject());
    UnboxArgV3<const Value, long, long, unsigned long> args(vm, result, argc, argv, DefArgs3<long, long, unsigned long>(0, 0, 0));
    if (!vm.IsException())
        (self->*AS3_ThunkFunc3_Method)(args.r, args.a0, args.a1, args.a2);
}
}
}
}
}   // namespace f4m_142233c20

// @f4 0x142234500
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer,14,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Func   as3_marshalling.h:1402
namespace f4m_142234510 {
extern "C" int32_t DAT_146580028;
extern "C" void (*AS3_ThunkFunc2_Method_4)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void AS3_ThunkFunc2_Func_3(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    AS3_ThunkFunc2_Method_4(DAT_146580028 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_142234510

// @f4 0x142234610
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::Sprite,13,Scaleform::GFx::AS3::Value const ,long>::Func   as3_marshalling.h:2636
namespace f4m_142234620 {
// Scaleform GFx AS3 method thunk: converts the first argument to an unsigned integer and, unless that
// raised an exception, calls the native method, which writes the result value itself.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

class CheckResult
{
public:
    CheckResult(bool result) : Result(result) {}

    bool Result;
};

class Value
{
public:
    void* GetObject() const { return value; }
    CheckResult Convert2Int32(long& result) const;
    CheckResult Convert2UInt32(unsigned long& result) const;

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

class GASRefCountBase
{
public:
    void* vtable;
    unsigned RefCount;
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

inline void Coerce(const Value& v, long& result) { v.Convert2Int32(result); }
inline void Coerce(const Value& v, unsigned long& result) { v.Convert2UInt32(result); }

// Converted arguments of a one-argument native method that writes its result value directly.
template <class A0>
struct UnboxArgV1
{
    UnboxArgV1(VM& vm, Value& result, unsigned argc, const Value* argv) : _vm(vm), Result(result), a0(0)
    {
        if (argc > 0)
            Coerce(argv[0], a0);
    }

    VM& _vm;
    Value& Result;
    A0 a0;
};

// The native-method thunk for method N of T, returning R and taking A0.
template <class T, size_t N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_display { 
class Sprite : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::Sprite::*AS3_ThunkFunc1_Method_26)(Value& result, long a0);

// src: PC_PDB_2019 0x142234620
template <>
void ThunkFunc1<Instances::fl_display::Sprite, 13, const Value, long>::Func(const ThunkInfo& ti, VM& vm,
    const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_display::Sprite* obj = static_cast<Instances::fl_display::Sprite*>(_this.GetObject());
    UnboxArgV1<long> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*AS3_ThunkFunc1_Method_26)(args.Result, args.a0);
}
}   // namespace f4m_142234620

// @f4 0x142236110
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer,18,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *,Scal   as3_marshalling.h:2653
namespace f4m_142236120 {
struct Object
{
    uint8_t unknown000[0xa8];
    uint8_t unknown0a8;
};

struct Source
{
    uint8_t unknown000[0x10];
    uint8_t* unknown010;
};

struct Result
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
};

struct Aux
{
    uint64_t unknown000;
    uint64_t unknown008;
};

void AS3_UnboxArgV2_ctor_3(Result* result, Object* object, uint64_t value, int32_t count, uint64_t extra, Aux* aux);

extern int32_t DAT_146580068;
extern void (*AS3_ThunkFunc2_Method_7)(uint8_t*, uint64_t, uint64_t, uint64_t);

void AS3_ThunkFunc2_Func_4(void* context, Object* object, Source* source, uint64_t value, int32_t count, uint64_t extra)
{
    uint8_t* data = source->unknown010;
    Result result;
    Aux aux = {};
    AS3_UnboxArgV2_ctor_3(&result, object, value, count, extra, &aux);
    if (object->unknown0a8 != 0)
        return;
    AS3_ThunkFunc2_Method_7(data + DAT_146580068, result.unknown008, result.unknown010, result.unknown018);
}
}   // namespace f4m_142236120

// @f4 0x142236550
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::Graphics,2,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Func   as3_marshalling.h:1402
namespace f4m_142236560 {
extern "C" int32_t DAT_1465800c8;
extern "C" void (*AS3_ThunkFunc2_Method_8)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void AS3_ThunkFunc2_Func_5(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    AS3_ThunkFunc2_Method_8(DAT_1465800c8 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_142236560

// @f4 0x142236670
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::SimpleButton,11,Scaleform::GFx::AS3::Value const ,bool>::Func   as3_marshalling.h:2636
namespace f4m_142236680 {
struct Condition
{
    uint8_t unknown000[0xa8];
    uint8_t unknown0a8;
};

struct Holder
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern bool AS3_Value_Convert2Boolean(void* buffer);
extern int32_t DAT_146580728;
extern void (*AS3_ThunkFunc1_Method_27)(uint64_t target, void* context, uint32_t flag);

void AS3_ThunkFunc1_Func_21(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = AS3_Value_Convert2Boolean(buffer);
    if (condition->unknown0a8 == 0)
        AS3_ThunkFunc1_Method_27(target + DAT_146580728, context, flag);
}
}   // namespace f4m_142236680

// @f4 0x142236880
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer,19,Scaleform::GFx::AS3::Value const ,long,long>::Func   as3_marshalling.h:2653
namespace f4m_142236890 {
// src: PC_PDB_2019 0x142236890
// Scaleform AS3 thunk for DisplayObjectContainer method 19 (int and int arguments, returns a value): unboxes the arguments (defaults
// when missing), calls the method through the thunk's member-function pointer unless the VM is handling an
// exception, then boxes the returned number into the result value.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl_display
{
class __multiple_inheritance DisplayObjectContainer;
}
}

class Value;

typedef void (Instances::fl_display::DisplayObjectContainer::*DisplayObjectContainerMethod142236890)(Value& result, long a0, long a1);
extern DisplayObjectContainerMethod142236890 AS3_ThunkFunc2_Method_9;   // the thunk's method pointer (code, this adjustment)

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

class Object;

class CheckResult
{
public:
    CheckResult() {}

    bool Result;
};

class Value
{
public:
    enum
    {
        kNumber = 4,
        kKindMask = 0x1f
    };

    struct VU
    {
        double V1;
        void* V2;
    };

    Object* GetObject() const { return static_cast<Object*>(value.V2Obj); }
    CheckResult Convert2Int32(long& result) const;

    void SetKind(unsigned k) { Flags = (Flags & ~kKindMask) | k; }
    void AssignUnsafe(double v)
    {
        SetKind(kNumber);
        VU u;
        u.V1 = v;
        value.vu = u;
    }

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    union
    {
        VU vu;
        void* V2Obj;
    } value;
};


template <class R>
struct UnboxArgV0;

template <>
struct UnboxArgV0<const Value>
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), r(aresult) {}

    VM& vm;
    Value& r;
};

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& d) : d0(d) {}

    A0 d0;
};

template <class A0, class A1>
struct DefArgs2 : public DefArgs1<A0>
{
    DefArgs2(const A0& ad0, const A1& ad1) : DefArgs1<A0>(ad0), d1(ad1) {}

    A1 d1;
};

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
            argv[0].Convert2Int32(a0);
    }

    A0 a0;
};

template <class R, class A0, class A1>
struct UnboxArgV2 : public UnboxArgV1<R, A0>
{
    UnboxArgV2(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs2<A0, A1>& da)
        : UnboxArgV1<R, A0>(avm, aresult, argc, argv, da), a1(da.d1)
    {
        if (!avm.IsException() && argc > 1)
            argv[1].Convert2Int32(a1);
    }

    A1 a1;
};

struct ThunkInfo;

template <class T, int N, class R, class A0, class A1>
struct ThunkFunc2
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc2<Instances::fl_display::DisplayObjectContainer, 19, const Value, long, long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                    Value& result, unsigned int argc,
                                                                    const Value* argv)
{
    Instances::fl_display::DisplayObjectContainer* self = reinterpret_cast<Instances::fl_display::DisplayObjectContainer*>(obj.GetObject());
    UnboxArgV2<const Value, long, long> args(
        vm, result, argc, argv,
        DefArgs2<long, long>(0, 0));
    if (!vm.IsException())
        (self->*AS3_ThunkFunc2_Method_9)(args.r, args.a0, args.a1);
}
}
}
}
}   // namespace f4m_142236890

// @f4 0x142236b00
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::Graphics,3,Scaleform::GFx::AS3::Value const >::Func   as3_marshalling.h:2626
namespace f4m_142236b10 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_1465800d8;
extern void (*AS3_ThunkFunc0_Method_7)(uint64_t, void*, Object*, void*);

void AS3_ThunkFunc0_Func_5(int32_t first, void* second, Object* object, void* value)
{
    AS3_ThunkFunc0_Method_7(DAT_1465800d8 + object->unknown010, value, object, value);
}
}   // namespace f4m_142236b10

// @f4 0x142237030
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,24,Scaleform::GFx::AS3::Value const ,double>::Func   as3_marshalling.h:2636
namespace f4m_142237040 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct ThunkInfo_142237040 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_142237040 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_142237040 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double GFx_NumberUtil_NaN();
extern "C" MemberFnPtr_142237040 AS3_ThunkFunc1_Method_28;

struct UnboxArg_142237040 {
    VM_142237040* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_142237040(VM_142237040& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x142237040
void AS3_ThunkFunc1_Func_22(
    const void*,
    VM_142237040& vm,
    const ThunkInfo_142237040& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_142237040 args(vm, result, argc, argv, GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc1_Method_28.adj;
        AS3_ThunkFunc1_Method_28.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_142237040

// @f4 0x142237470
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::Stage,26,Scaleform::GFx::AS3::Value const ,bool>::Func   as3_marshalling.h:2636
namespace f4m_142237480 {
struct Condition
{
    uint8_t unknown000[0xa8];
    uint8_t unknown0a8;
};

struct Holder
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern bool AS3_Value_Convert2Boolean(void* buffer);
extern int32_t DAT_1465809f8;
extern void (*AS3_ThunkFunc1_Method_29)(uint64_t target, void* context, uint32_t flag);

void AS3_ThunkFunc1_Func_23(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = AS3_Value_Convert2Boolean(buffer);
    if (condition->unknown0a8 == 0)
        AS3_ThunkFunc1_Method_29(target + DAT_1465809f8, context, flag);
}
}   // namespace f4m_142237480

// @f4 0x142237580
// Scaleform::GFx::AS3::ThunkFunc4<Scaleform::GFx::AS3::Instances::fl_display::Graphics,4,Scaleform::GFx::AS3::Value const ,double,double,double,double>::Func   as3_marshalling.h:2690
namespace f4m_142237590 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    uint8_t unk00[0x20];
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct ThunkInfo_142237590 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_142237590 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_142237590 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double, double, double, double);
    int32_t adj;
};
extern "C" double GFx_NumberUtil_NaN();
extern "C" MemberFnPtr_142237590 AS3_ThunkFunc4_Method_2;

struct UnboxArgV0_142237590 {
    VM_142237590* vm;
    Scaleform::GFx::AS3::Value* result;
    UnboxArgV0_142237590(VM_142237590& a_vm, Scaleform::GFx::AS3::Value& a_res) : vm(&a_vm), result(&a_res) {}
};
struct UnboxArgV1_142237590 : public UnboxArgV0_142237590 {
    double v1;
    UnboxArgV1_142237590(VM_142237590& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1) : UnboxArgV0_142237590(a_vm, a_res), v1(d1) {
        if (argc > 0) { argv[0].Convert2Number(v1); }
    }
};
struct UnboxArgV2_142237590 : public UnboxArgV1_142237590 {
    double v2;
    UnboxArgV2_142237590(VM_142237590& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2) : UnboxArgV1_142237590(a_vm, a_res, argc, argv, d1), v2(d2) {
        if (!a_vm.ExceptionThrown && argc > 1) { argv[1].Convert2Number(v2); }
    }
};
struct UnboxArgV3_142237590 : public UnboxArgV2_142237590 {
    double v3;
    UnboxArgV3_142237590(VM_142237590& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2, double d3) : UnboxArgV2_142237590(a_vm, a_res, argc, argv, d1, d2), v3(d3) {
        if (!a_vm.ExceptionThrown && argc > 2) { argv[2].Convert2Number(v3); }
    }
};
struct UnboxArgV4_142237590 : public UnboxArgV3_142237590 {
    double v4;
    UnboxArgV4_142237590(VM_142237590& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2, double d3, double d4) : UnboxArgV3_142237590(a_vm, a_res, argc, argv, d1, d2, d3), v4(d4) {
        if (!a_vm.ExceptionThrown && argc > 3) { argv[3].Convert2Number(v4); }
    }
};

// src: PC_PDB_2019 0x142237590
void AS3_ThunkFunc4_Func(
    const void*,
    VM_142237590& vm,
    const ThunkInfo_142237590& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArgV4_142237590 args(vm, result, argc, argv, GFx_NumberUtil_NaN(), GFx_NumberUtil_NaN(), GFx_NumberUtil_NaN(), GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc4_Method_2.adj;
        AS3_ThunkFunc4_Method_2.fn(self, *args.result, args.v1, args.v2, args.v3, args.v4);
    }
}
}   // namespace f4m_142237590

// @f4 0x142237840
// Scaleform::GFx::AS3::ThunkFunc6<Scaleform::GFx::AS3::Instances::fl_display::GraphicsPath,2,Scaleform::GFx::AS3::Value const ,double,double,double,double,double,double>::Func   as3_marshalling.h:2731
namespace f4m_142237850 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    uint8_t unk00[0x20];
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct ThunkInfo_142237850 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_142237850 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_142237850 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double, double, double, double, double, double);
    int32_t adj;
};
extern "C" double GFx_NumberUtil_NaN();
extern "C" MemberFnPtr_142237850 AS3_ThunkFunc6_Method_2;

struct UnboxArgV0_142237850 {
    VM_142237850* vm;
    Scaleform::GFx::AS3::Value* result;
    UnboxArgV0_142237850(VM_142237850& a_vm, Scaleform::GFx::AS3::Value& a_res) : vm(&a_vm), result(&a_res) {}
};
struct UnboxArgV1_142237850 : public UnboxArgV0_142237850 {
    double v1;
    UnboxArgV1_142237850(VM_142237850& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1) : UnboxArgV0_142237850(a_vm, a_res), v1(d1) {
        if (argc > 0) { argv[0].Convert2Number(v1); }
    }
};
struct UnboxArgV2_142237850 : public UnboxArgV1_142237850 {
    double v2;
    UnboxArgV2_142237850(VM_142237850& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2) : UnboxArgV1_142237850(a_vm, a_res, argc, argv, d1), v2(d2) {
        if (!a_vm.ExceptionThrown && argc > 1) { argv[1].Convert2Number(v2); }
    }
};
struct UnboxArgV3_142237850 : public UnboxArgV2_142237850 {
    double v3;
    UnboxArgV3_142237850(VM_142237850& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2, double d3) : UnboxArgV2_142237850(a_vm, a_res, argc, argv, d1, d2), v3(d3) {
        if (!a_vm.ExceptionThrown && argc > 2) { argv[2].Convert2Number(v3); }
    }
};
struct UnboxArgV4_142237850 : public UnboxArgV3_142237850 {
    double v4;
    UnboxArgV4_142237850(VM_142237850& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2, double d3, double d4) : UnboxArgV3_142237850(a_vm, a_res, argc, argv, d1, d2, d3), v4(d4) {
        if (!a_vm.ExceptionThrown && argc > 3) { argv[3].Convert2Number(v4); }
    }
};
struct UnboxArgV5_142237850 : public UnboxArgV4_142237850 {
    double v5;
    UnboxArgV5_142237850(VM_142237850& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2, double d3, double d4, double d5) : UnboxArgV4_142237850(a_vm, a_res, argc, argv, d1, d2, d3, d4), v5(d5) {
        if (!a_vm.ExceptionThrown && argc > 4) { argv[4].Convert2Number(v5); }
    }
};
struct UnboxArgV6_142237850 : public UnboxArgV5_142237850 {
    double v6;
    UnboxArgV6_142237850(VM_142237850& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2, double d3, double d4, double d5, double d6) : UnboxArgV5_142237850(a_vm, a_res, argc, argv, d1, d2, d3, d4, d5), v6(d6) {
        if (!a_vm.ExceptionThrown && argc > 5) { argv[5].Convert2Number(v6); }
    }
};

// src: PC_PDB_2019 0x142237850
void AS3_ThunkFunc6_Func_2(
    const void*,
    VM_142237850& vm,
    const ThunkInfo_142237850& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArgV6_142237850 args(vm, result, argc, argv, GFx_NumberUtil_NaN(), GFx_NumberUtil_NaN(), GFx_NumberUtil_NaN(), GFx_NumberUtil_NaN(), GFx_NumberUtil_NaN(), GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc6_Method_2.adj;
        AS3_ThunkFunc6_Method_2.fn(self, *args.result, args.v1, args.v2, args.v3, args.v4, args.v5, args.v6);
    }
}
}   // namespace f4m_142237850

// @f4 0x142237c40
// Scaleform::GFx::AS3::ThunkFunc3<Scaleform::GFx::AS3::Instances::fl_display::Graphics,5,Scaleform::GFx::AS3::Value const ,double,double,double>::Func   as3_marshalling.h:2671
namespace f4m_142237c50 {
struct AS3Value_142237c50 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;
};

struct CheckResult_142237c50 {
    bool ok;
};

extern "C" {
double GFx_NumberUtil_NaN();
CheckResult_142237c50* AS3_Value_Convert2Number(const AS3Value_142237c50* self, CheckResult_142237c50* out, double& v);
}

struct ThunkInfo_142237c50 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_142237c50 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_142237c50 {
    void (*fn)(void*, AS3Value_142237c50&, double, double, double);
    int32_t adj;
};

extern "C" MemberFnPtr_142237c50 AS3_ThunkFunc3_Method_2;

struct UnboxArgV0_142237c50 {
    VM_142237c50* vm;
    AS3Value_142237c50* result;

    UnboxArgV0_142237c50(VM_142237c50& v, AS3Value_142237c50& r) : vm(&v), result(&r) {}
};

struct UnboxArgV1_142237c50 : public UnboxArgV0_142237c50 {
    double v1;

    UnboxArgV1_142237c50(VM_142237c50& vm, AS3Value_142237c50& r, uint32_t argc, const AS3Value_142237c50* argv, double def)
        : UnboxArgV0_142237c50(vm, r), v1(def) {
        if (argc > 0) {
            CheckResult_142237c50 cr;
            AS3_Value_Convert2Number(&argv[0], &cr, v1);
        }
    }
};

struct UnboxArgV2_142237c50 : public UnboxArgV1_142237c50 {
    double v2;

    UnboxArgV2_142237c50(VM_142237c50& vm, AS3Value_142237c50& r, uint32_t argc, const AS3Value_142237c50* argv, double def1, double def2)
        : UnboxArgV1_142237c50(vm, r, argc, argv, def1), v2(def2) {
        if (!vm.ExceptionThrown && argc > 1) {
            CheckResult_142237c50 cr;
            AS3_Value_Convert2Number(&argv[1], &cr, v2);
        }
    }
};

struct UnboxArgV3_142237c50 : public UnboxArgV2_142237c50 {
    double v3;

    UnboxArgV3_142237c50(VM_142237c50& vm, AS3Value_142237c50& r, uint32_t argc, const AS3Value_142237c50* argv, double def1, double def2, double def3)
        : UnboxArgV2_142237c50(vm, r, argc, argv, def1, def2), v3(def3) {
        if (!vm.ExceptionThrown && argc > 2) {
            CheckResult_142237c50 cr;
            AS3_Value_Convert2Number(&argv[2], &cr, v3);
        }
    }
};

// src: PC_PDB_2019 0x142237c50
void AS3_ThunkFunc3_Func(
    const void*,
    VM_142237c50& vm,
    const ThunkInfo_142237c50& ti,
    AS3Value_142237c50& result,
    uint32_t argc,
    const AS3Value_142237c50* argv
) {
    void* obj = ti.obj;
    double d3 = GFx_NumberUtil_NaN();
    double d2 = GFx_NumberUtil_NaN();
    double d1 = GFx_NumberUtil_NaN();
    UnboxArgV3_142237c50 args(vm, result, argc, argv, d1, d2, d3);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc3_Method_2.adj;
        AS3_ThunkFunc3_Method_2.fn(self, *args.result, args.v1, args.v2, args.v3);
    }
}
}   // namespace f4m_142237c50

// @f4 0x142237e50
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::MovieClip,6,Scaleform::GFx::AS3::Value const ,bool>::Func   as3_marshalling.h:2636
namespace f4m_142237e60 {
struct Condition
{
    uint8_t unknown000[0xa8];
    uint8_t unknown0a8;
};

struct Holder
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern bool AS3_Value_Convert2Boolean(void* buffer);
extern int32_t DAT_146580548;
extern void (*AS3_ThunkFunc1_Method_30)(uint64_t target, void* context, uint32_t flag);

void AS3_ThunkFunc1_Func_24(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = AS3_Value_Convert2Boolean(buffer);
    if (condition->unknown0a8 == 0)
        AS3_ThunkFunc1_Method_30(target + DAT_146580548, context, flag);
}
}   // namespace f4m_142237e60

// @f4 0x142237f60
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,26,Scaleform::GFx::AS3::Value const ,double>::Func   as3_marshalling.h:2636
namespace f4m_142237f70 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct ThunkInfo_142237f70 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_142237f70 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_142237f70 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double GFx_NumberUtil_NaN();
extern "C" MemberFnPtr_142237f70 AS3_ThunkFunc1_Method_31;

struct UnboxArg_142237f70 {
    VM_142237f70* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_142237f70(VM_142237f70& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x142237f70
void AS3_ThunkFunc1_Func_25(
    const void*,
    VM_142237f70& vm,
    const ThunkInfo_142237f70& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_142237f70 args(vm, result, argc, argv, GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc1_Method_31.adj;
        AS3_ThunkFunc1_Method_31.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_142237f70

// @f4 0x1422380e0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::BitmapData,22,Scaleform::GFx::AS3::Value const >::Func   as3_marshalling.h:2626
namespace f4m_1422380f0 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_14657fa98;
extern void (*AS3_ThunkFunc0_Method_8)(uint64_t, void*, Object*, void*);

void AS3_ThunkFunc0_Func_6(int32_t first, void* second, Object* object, void* value)
{
    AS3_ThunkFunc0_Method_8(DAT_14657fa98 + object->unknown010, value, object, value);
}
}   // namespace f4m_1422380f0

// @f4 0x142238100
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::Stage,28,Scaleform::GFx::AS3::Value const ,bool>::Func   as3_marshalling.h:2636
namespace f4m_142238110 {
struct Condition
{
    uint8_t unknown000[0xa8];
    uint8_t unknown0a8;
};

struct Holder
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern bool AS3_Value_Convert2Boolean(void* buffer);
extern int32_t DAT_146580a18;
extern void (*AS3_ThunkFunc1_Method_32)(uint64_t target, void* context, uint32_t flag);

void AS3_ThunkFunc1_Func_26(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = AS3_Value_Convert2Boolean(buffer);
    if (condition->unknown0a8 == 0)
        AS3_ThunkFunc1_Method_32(target + DAT_146580a18, context, flag);
}
}   // namespace f4m_142238110

// @f4 0x142238160
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::SimpleButton,15,Scaleform::GFx::AS3::Value const ,bool>::Func   as3_marshalling.h:2636
namespace f4m_142238170 {
struct Condition
{
    uint8_t unknown000[0xa8];
    uint8_t unknown0a8;
};

struct Holder
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern bool AS3_Value_Convert2Boolean(void* buffer);
extern int32_t DAT_146580768;
extern void (*AS3_ThunkFunc1_Method_33)(uint64_t target, void* context, uint32_t flag);

void AS3_ThunkFunc1_Func_27(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = AS3_Value_Convert2Boolean(buffer);
    if (condition->unknown0a8 == 0)
        AS3_ThunkFunc1_Method_33(target + DAT_146580768, context, flag);
}
}   // namespace f4m_142238170

// @f4 0x1422381c0
// Scaleform::GFx::AS3::ThunkFunc4<Scaleform::GFx::AS3::Instances::fl_display::GraphicsPath,3,Scaleform::GFx::AS3::Value const ,double,double,double,double>::Func   as3_marshalling.h:2690
namespace f4m_1422381d0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    uint8_t unk00[0x20];
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct ThunkInfo_1422381d0 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_1422381d0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_1422381d0 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double, double, double, double);
    int32_t adj;
};
extern "C" double GFx_NumberUtil_NaN();
extern "C" MemberFnPtr_1422381d0 AS3_ThunkFunc4_Method_3;

struct UnboxArgV0_1422381d0 {
    VM_1422381d0* vm;
    Scaleform::GFx::AS3::Value* result;
    UnboxArgV0_1422381d0(VM_1422381d0& a_vm, Scaleform::GFx::AS3::Value& a_res) : vm(&a_vm), result(&a_res) {}
};
struct UnboxArgV1_1422381d0 : public UnboxArgV0_1422381d0 {
    double v1;
    UnboxArgV1_1422381d0(VM_1422381d0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1) : UnboxArgV0_1422381d0(a_vm, a_res), v1(d1) {
        if (argc > 0) { argv[0].Convert2Number(v1); }
    }
};
struct UnboxArgV2_1422381d0 : public UnboxArgV1_1422381d0 {
    double v2;
    UnboxArgV2_1422381d0(VM_1422381d0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2) : UnboxArgV1_1422381d0(a_vm, a_res, argc, argv, d1), v2(d2) {
        if (!a_vm.ExceptionThrown && argc > 1) { argv[1].Convert2Number(v2); }
    }
};
struct UnboxArgV3_1422381d0 : public UnboxArgV2_1422381d0 {
    double v3;
    UnboxArgV3_1422381d0(VM_1422381d0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2, double d3) : UnboxArgV2_1422381d0(a_vm, a_res, argc, argv, d1, d2), v3(d3) {
        if (!a_vm.ExceptionThrown && argc > 2) { argv[2].Convert2Number(v3); }
    }
};
struct UnboxArgV4_1422381d0 : public UnboxArgV3_1422381d0 {
    double v4;
    UnboxArgV4_1422381d0(VM_1422381d0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2, double d3, double d4) : UnboxArgV3_1422381d0(a_vm, a_res, argc, argv, d1, d2, d3), v4(d4) {
        if (!a_vm.ExceptionThrown && argc > 3) { argv[3].Convert2Number(v4); }
    }
};

// src: PC_PDB_2019 0x1422381d0
void AS3_ThunkFunc4_Func_2(
    const void*,
    VM_1422381d0& vm,
    const ThunkInfo_1422381d0& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArgV4_1422381d0 args(vm, result, argc, argv, GFx_NumberUtil_NaN(), GFx_NumberUtil_NaN(), GFx_NumberUtil_NaN(), GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc4_Method_3.adj;
        AS3_ThunkFunc4_Method_3.fn(self, *args.result, args.v1, args.v2, args.v3, args.v4);
    }
}
}   // namespace f4m_1422381d0

// @f4 0x1422384c0
// Scaleform::GFx::AS3::ThunkFunc4<Scaleform::GFx::AS3::Instances::fl_display::Graphics,6,Scaleform::GFx::AS3::Value const ,double,double,double,double>::Func   as3_marshalling.h:2690
namespace f4m_1422384d0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    uint8_t unk00[0x20];
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct ThunkInfo_1422384d0 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_1422384d0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_1422384d0 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double, double, double, double);
    int32_t adj;
};
extern "C" double GFx_NumberUtil_NaN();
extern "C" MemberFnPtr_1422384d0 AS3_ThunkFunc4_Method_4;

struct UnboxArgV0_1422384d0 {
    VM_1422384d0* vm;
    Scaleform::GFx::AS3::Value* result;
    UnboxArgV0_1422384d0(VM_1422384d0& a_vm, Scaleform::GFx::AS3::Value& a_res) : vm(&a_vm), result(&a_res) {}
};
struct UnboxArgV1_1422384d0 : public UnboxArgV0_1422384d0 {
    double v1;
    UnboxArgV1_1422384d0(VM_1422384d0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1) : UnboxArgV0_1422384d0(a_vm, a_res), v1(d1) {
        if (argc > 0) { argv[0].Convert2Number(v1); }
    }
};
struct UnboxArgV2_1422384d0 : public UnboxArgV1_1422384d0 {
    double v2;
    UnboxArgV2_1422384d0(VM_1422384d0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2) : UnboxArgV1_1422384d0(a_vm, a_res, argc, argv, d1), v2(d2) {
        if (!a_vm.ExceptionThrown && argc > 1) { argv[1].Convert2Number(v2); }
    }
};
struct UnboxArgV3_1422384d0 : public UnboxArgV2_1422384d0 {
    double v3;
    UnboxArgV3_1422384d0(VM_1422384d0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2, double d3) : UnboxArgV2_1422384d0(a_vm, a_res, argc, argv, d1, d2), v3(d3) {
        if (!a_vm.ExceptionThrown && argc > 2) { argv[2].Convert2Number(v3); }
    }
};
struct UnboxArgV4_1422384d0 : public UnboxArgV3_1422384d0 {
    double v4;
    UnboxArgV4_1422384d0(VM_1422384d0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2, double d3, double d4) : UnboxArgV3_1422384d0(a_vm, a_res, argc, argv, d1, d2, d3), v4(d4) {
        if (!a_vm.ExceptionThrown && argc > 3) { argv[3].Convert2Number(v4); }
    }
};

// src: PC_PDB_2019 0x1422384d0
void AS3_ThunkFunc4_Func_3(
    const void*,
    VM_1422384d0& vm,
    const ThunkInfo_1422384d0& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArgV4_1422384d0 args(vm, result, argc, argv, GFx_NumberUtil_NaN(), GFx_NumberUtil_NaN(), GFx_NumberUtil_NaN(), GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc4_Method_4.adj;
        AS3_ThunkFunc4_Method_4.fn(self, *args.result, args.v1, args.v2, args.v3, args.v4);
    }
}
}   // namespace f4m_1422384d0

// @f4 0x142238710
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::BitmapData,23,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Func   as3_marshalling.h:1402
namespace f4m_142238720 {
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
struct ThunkInfo;
class Value {
public:
    void* GetObject() const { return VObj; }
    uint32_t Flags;
    void* Bonus;
    void* VObj;    // 10
    void* VObj2;
};
namespace Instances { namespace fl_display {
class ObjectBase { public: virtual ~ObjectBase(); };
class ArrayBase { public: virtual ~ArrayBase(); };
class BitmapData : public ObjectBase, public ArrayBase {
};
}}
template <class T, int N, class R, class A1, class A2>
class ThunkFunc2 {
public:
    static void Func(const ThunkInfo&, VM&, const Value& obj, Value& result, unsigned argc, const Value* argv);
};
}}}

using namespace Scaleform::GFx::AS3;
extern void (Instances::fl_display::BitmapData::*AS3_ThunkFunc2_Method_10)(Value& result, unsigned argc, const Value* argv);   // Method

// src: PC_PDB_2019 0x142238720
template <>
void ThunkFunc2<Instances::fl_display::BitmapData, 23, Value, unsigned, const Value*>::Func(const ThunkInfo&, VM&, const Value& obj, Value& result, unsigned argc, const Value* argv) {
    Instances::fl_display::BitmapData* self = static_cast<Instances::fl_display::BitmapData*>(obj.GetObject());
    (self->*AS3_ThunkFunc2_Method_10)(result, argc, argv);
}
}   // namespace f4m_142238720

// @f4 0x1422387a0
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::GraphicsPath,4,Scaleform::GFx::AS3::Value const ,double,double>::Func   as3_marshalling.h:2653
namespace f4m_1422387b0 {
// AS3_ThunkFunc2_Func_6: the script-side entry of a native method that takes two numbers: reads the first two arguments as
// numbers (GFx_NumberUtil_NaN's value for each that is missing), stopping once the call has raised an exception, and
// unless it has, calls the method held in AS3_ThunkFunc2_Method_11 on the target object. Written after the Scaleform GFx source
// (private reference); every type is a private stand-in with names of our own.

class __multiple_inheritance ScriptObject;

struct ConversionResult
{
    ConversionResult() {}
    bool succeeded;
};

struct ScriptValue
{
    ConversionResult AS3_Value_Convert2Number(double& number) const;

    uint8_t unknown000[0x10];
    ScriptObject* object;
    uint8_t unknown018[0x8];
};

struct ScriptMachine
{
    uint8_t unknown000[0xa8];
    bool exceptionPending;
};

struct CallInfo;

extern void (ScriptObject::*AS3_ThunkFunc2_Method_11)(ScriptValue& result, double first, double second);

double GFx_NumberUtil_NaN();

// Reads the first argument as a number, keeping the fallback when there is none.
struct OneNumberArgument
{
    OneNumberArgument(ScriptMachine& machine, ScriptValue& result, uint32_t count, const ScriptValue* arguments,
                      double fallback)
        : machine(machine), result(result), first(fallback)
    {
        if (count > 0)
            arguments[0].AS3_Value_Convert2Number(first);
    }

    ScriptMachine& machine;
    ScriptValue& result;
    double first;
};

// Adds the second argument, read only while no exception is pending.
struct TwoNumberArguments : OneNumberArgument
{
    TwoNumberArguments(ScriptMachine& machine, ScriptValue& result, uint32_t count, const ScriptValue* arguments,
                       double firstFallback, double secondFallback)
        : OneNumberArgument(machine, result, count, arguments, firstFallback), second(secondFallback)
    {
        if (!machine.exceptionPending && count > 1)
            arguments[1].AS3_Value_Convert2Number(second);
    }

    double second;
};

void AS3_ThunkFunc2_Func_6(const CallInfo& info, ScriptMachine& machine, const ScriptValue& self, ScriptValue& result,
                   uint32_t count, const ScriptValue* arguments)
{
    ScriptObject* object = self.object;
    TwoNumberArguments values(machine, result, count, arguments, GFx_NumberUtil_NaN(), GFx_NumberUtil_NaN());
    if (!machine.exceptionPending)
        (object->*AS3_ThunkFunc2_Method_11)(values.result, values.first, values.second);
}
}   // namespace f4m_1422387b0

// @f4 0x142238ab0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,28,Scaleform::GFx::AS3::Value const ,double>::Func   as3_marshalling.h:2636
namespace f4m_142238ac0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct ThunkInfo_142238ac0 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_142238ac0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_142238ac0 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double GFx_NumberUtil_NaN();
extern "C" MemberFnPtr_142238ac0 AS3_ThunkFunc1_Method_34;

struct UnboxArg_142238ac0 {
    VM_142238ac0* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_142238ac0(VM_142238ac0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x142238ac0
void AS3_ThunkFunc1_Func_28(
    const void*,
    VM_142238ac0& vm,
    const ThunkInfo_142238ac0& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_142238ac0 args(vm, result, argc, argv, GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc1_Method_34.adj;
        AS3_ThunkFunc1_Method_34.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_142238ac0

// @f4 0x142238c50
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::Stage,30,Scaleform::GFx::AS3::Value const ,long>::Func   as3_marshalling.h:2636
namespace f4m_142238c60 {
// Scaleform GFx AS3 method thunk: converts the first argument to an unsigned integer and, unless that
// raised an exception, calls the native method, which writes the result value itself.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

class CheckResult
{
public:
    CheckResult(bool result) : Result(result) {}

    bool Result;
};

class Value
{
public:
    void* GetObject() const { return value; }
    CheckResult Convert2Int32(long& result) const;
    CheckResult Convert2UInt32(unsigned long& result) const;

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

class GASRefCountBase
{
public:
    void* vtable;
    unsigned RefCount;
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

inline void Coerce(const Value& v, long& result) { v.Convert2Int32(result); }
inline void Coerce(const Value& v, unsigned long& result) { v.Convert2UInt32(result); }

// Converted arguments of a one-argument native method that writes its result value directly.
template <class A0>
struct UnboxArgV1
{
    UnboxArgV1(VM& vm, Value& result, unsigned argc, const Value* argv) : _vm(vm), Result(result), a0(0)
    {
        if (argc > 0)
            Coerce(argv[0], a0);
    }

    VM& _vm;
    Value& Result;
    A0 a0;
};

// The native-method thunk for method N of T, returning R and taking A0.
template <class T, size_t N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_display { 
class Stage : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::Stage::*AS3_ThunkFunc1_Method_35)(Value& result, long a0);

// src: PC_PDB_2019 0x142238c60
template <>
void ThunkFunc1<Instances::fl_display::Stage, 30, const Value, long>::Func(const ThunkInfo& ti, VM& vm,
    const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_display::Stage* obj = static_cast<Instances::fl_display::Stage*>(_this.GetObject());
    UnboxArgV1<long> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*AS3_ThunkFunc1_Method_35)(args.Result, args.a0);
}
}   // namespace f4m_142238c60

// @f4 0x142238fb0
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::GraphicsPath,5,Scaleform::GFx::AS3::Value const ,double,double>::Func   as3_marshalling.h:2653
namespace f4m_142238fc0 {
// AS3_ThunkFunc2_Func_7: the script-side entry of a native method that takes two numbers: reads the first two arguments as
// numbers (GFx_NumberUtil_NaN's value for each that is missing), stopping once the call has raised an exception, and
// unless it has, calls the method held in AS3_ThunkFunc2_Method_12 on the target object. Written after the Scaleform GFx source
// (private reference); every type is a private stand-in with names of our own.

class __multiple_inheritance ScriptObject;

struct ConversionResult
{
    ConversionResult() {}
    bool succeeded;
};

struct ScriptValue
{
    ConversionResult AS3_Value_Convert2Number(double& number) const;

    uint8_t unknown000[0x10];
    ScriptObject* object;
    uint8_t unknown018[0x8];
};

struct ScriptMachine
{
    uint8_t unknown000[0xa8];
    bool exceptionPending;
};

struct CallInfo;

extern void (ScriptObject::*AS3_ThunkFunc2_Method_12)(ScriptValue& result, double first, double second);

double GFx_NumberUtil_NaN();

// Reads the first argument as a number, keeping the fallback when there is none.
struct OneNumberArgument
{
    OneNumberArgument(ScriptMachine& machine, ScriptValue& result, uint32_t count, const ScriptValue* arguments,
                      double fallback)
        : machine(machine), result(result), first(fallback)
    {
        if (count > 0)
            arguments[0].AS3_Value_Convert2Number(first);
    }

    ScriptMachine& machine;
    ScriptValue& result;
    double first;
};

// Adds the second argument, read only while no exception is pending.
struct TwoNumberArguments : OneNumberArgument
{
    TwoNumberArguments(ScriptMachine& machine, ScriptValue& result, uint32_t count, const ScriptValue* arguments,
                       double firstFallback, double secondFallback)
        : OneNumberArgument(machine, result, count, arguments, firstFallback), second(secondFallback)
    {
        if (!machine.exceptionPending && count > 1)
            arguments[1].AS3_Value_Convert2Number(second);
    }

    double second;
};

void AS3_ThunkFunc2_Func_7(const CallInfo& info, ScriptMachine& machine, const ScriptValue& self, ScriptValue& result,
                   uint32_t count, const ScriptValue* arguments)
{
    ScriptObject* object = self.object;
    TwoNumberArguments values(machine, result, count, arguments, GFx_NumberUtil_NaN(), GFx_NumberUtil_NaN());
    if (!machine.exceptionPending)
        (object->*AS3_ThunkFunc2_Method_12)(values.result, values.first, values.second);
}
}   // namespace f4m_142238fc0

// @f4 0x1422395d0
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::BitmapData,25,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Func   as3_marshalling.h:1402
namespace f4m_1422395e0 {
extern "C" int32_t DAT_14657fac8;
extern "C" void (*AS3_ThunkFunc2_Method_13)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void AS3_ThunkFunc2_Func_8(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    AS3_ThunkFunc2_Method_13(DAT_14657fac8 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_1422395e0

// @f4 0x142239660
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::GraphicsPath,6,Scaleform::GFx::AS3::Value const ,double,double>::Func   as3_marshalling.h:2653
namespace f4m_142239670 {
// AS3_ThunkFunc2_Func_9: the script-side entry of a native method that takes two numbers: reads the first two arguments as
// numbers (GFx_NumberUtil_NaN's value for each that is missing), stopping once the call has raised an exception, and
// unless it has, calls the method held in AS3_ThunkFunc2_Method_14 on the target object. Written after the Scaleform GFx source
// (private reference); every type is a private stand-in with names of our own.

class __multiple_inheritance ScriptObject;

struct ConversionResult
{
    ConversionResult() {}
    bool succeeded;
};

struct ScriptValue
{
    ConversionResult AS3_Value_Convert2Number(double& number) const;

    uint8_t unknown000[0x10];
    ScriptObject* object;
    uint8_t unknown018[0x8];
};

struct ScriptMachine
{
    uint8_t unknown000[0xa8];
    bool exceptionPending;
};

struct CallInfo;

extern void (ScriptObject::*AS3_ThunkFunc2_Method_14)(ScriptValue& result, double first, double second);

double GFx_NumberUtil_NaN();

// Reads the first argument as a number, keeping the fallback when there is none.
struct OneNumberArgument
{
    OneNumberArgument(ScriptMachine& machine, ScriptValue& result, uint32_t count, const ScriptValue* arguments,
                      double fallback)
        : machine(machine), result(result), first(fallback)
    {
        if (count > 0)
            arguments[0].AS3_Value_Convert2Number(first);
    }

    ScriptMachine& machine;
    ScriptValue& result;
    double first;
};

// Adds the second argument, read only while no exception is pending.
struct TwoNumberArguments : OneNumberArgument
{
    TwoNumberArguments(ScriptMachine& machine, ScriptValue& result, uint32_t count, const ScriptValue* arguments,
                       double firstFallback, double secondFallback)
        : OneNumberArgument(machine, result, count, arguments, firstFallback), second(secondFallback)
    {
        if (!machine.exceptionPending && count > 1)
            arguments[1].AS3_Value_Convert2Number(second);
    }

    double second;
};

void AS3_ThunkFunc2_Func_9(const CallInfo& info, ScriptMachine& machine, const ScriptValue& self, ScriptValue& result,
                   uint32_t count, const ScriptValue* arguments)
{
    ScriptObject* object = self.object;
    TwoNumberArguments values(machine, result, count, arguments, GFx_NumberUtil_NaN(), GFx_NumberUtil_NaN());
    if (!machine.exceptionPending)
        (object->*AS3_ThunkFunc2_Method_14)(values.result, values.first, values.second);
}
}   // namespace f4m_142239670

// @f4 0x1422397e0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,30,Scaleform::GFx::AS3::Value const ,double>::Func   as3_marshalling.h:2636
namespace f4m_1422397f0 {
namespace Scaleform
{
	namespace GFx
	{
		double GFx_NumberUtil_NaN();  // NumberUtil::POSITIVE_INFINITY

		namespace AS3
		{
			struct ThunkInfo;
			namespace Instances { namespace fl_display { class DisplayObject; } }

			class CheckResult
			{
			public:
				CheckResult(bool r) : Result(r) {}
				bool Result;
			};

			class VM
			{
			public:
				bool IsException() const { return HandleException; }

				uint8_t unk00[0xA8];
				bool HandleException;  // A8
			};

			class Value
			{
			public:
				CheckResult Convert2Number(double& result) const;

				uint32_t Flags;  // 00
				void* Bonus;     // 08
				void* pObject;   // 10
				void* unk18;     // 18
			};

			template <class T1>
			struct DefArgs1
			{
				DefArgs1(T1 a1) : _1(a1) {}
				T1 _1;
			};

			template <class R, class A1>
			class UnboxArgV1
			{
			public:
				UnboxArgV1(VM& a_vm, Value& a_result, unsigned argc, const Value* argv, const DefArgs1<A1>& defaults) : vm(a_vm), result(a_result), _1(defaults._1)
				{
					if (argc > 0)
						argv[0].Convert2Number(_1);
				}

				VM& vm;         // 00
				Value& result;  // 08
				A1 _1;          // 10
			};

			template <class T, size_t N, class R, class A1>
			struct ThunkFunc1
			{
				static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv);
			};
		}
	}
}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern int32_t DAT_14657fd48;
extern void (*AS3_ThunkFunc1_Method_36)(void* self, Value& result, double a1);

// src: PC_PDB_2019 0x1422397f0
template <>
void ThunkFunc1<Instances::fl_display::DisplayObject, 30, const Value, double>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv)
{
	char* self = static_cast<char*>(obj.pObject);
	UnboxArgV1<const Value, double> args(vm, result, argc, argv, DefArgs1<double>(GFx_NumberUtil_NaN()));
	if (!vm.IsException())
		AS3_ThunkFunc1_Method_36(self + DAT_14657fd48, args.result, args._1);
}
}   // namespace f4m_1422397f0

// @f4 0x142239870
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::Stage,32,Scaleform::GFx::AS3::Value const ,long>::Func   as3_marshalling.h:2636
namespace f4m_142239880 {
// Scaleform GFx AS3 method thunk: converts the first argument to an unsigned integer and, unless that
// raised an exception, calls the native method, which writes the result value itself.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

class CheckResult
{
public:
    CheckResult(bool result) : Result(result) {}

    bool Result;
};

class Value
{
public:
    void* GetObject() const { return value; }
    CheckResult Convert2Int32(long& result) const;
    CheckResult Convert2UInt32(unsigned long& result) const;

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

class GASRefCountBase
{
public:
    void* vtable;
    unsigned RefCount;
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

inline void Coerce(const Value& v, long& result) { v.Convert2Int32(result); }
inline void Coerce(const Value& v, unsigned long& result) { v.Convert2UInt32(result); }

// Converted arguments of a one-argument native method that writes its result value directly.
template <class A0>
struct UnboxArgV1
{
    UnboxArgV1(VM& vm, Value& result, unsigned argc, const Value* argv) : _vm(vm), Result(result), a0(0)
    {
        if (argc > 0)
            Coerce(argv[0], a0);
    }

    VM& _vm;
    Value& Result;
    A0 a0;
};

// The native-method thunk for method N of T, returning R and taking A0.
template <class T, size_t N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_display { 
class Stage : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::Stage::*AS3_ThunkFunc1_Method_37)(Value& result, long a0);

// src: PC_PDB_2019 0x142239880
template <>
void ThunkFunc1<Instances::fl_display::Stage, 32, const Value, long>::Func(const ThunkInfo& ti, VM& vm,
    const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_display::Stage* obj = static_cast<Instances::fl_display::Stage*>(_this.GetObject());
    UnboxArgV1<long> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*AS3_ThunkFunc1_Method_37)(args.Result, args.a0);
}
}   // namespace f4m_142239880

// @f4 0x1422398e0
// Scaleform::GFx::AS3::ThunkFunc4<Scaleform::GFx::AS3::Instances::fl_display::Graphics,9,Scaleform::GFx::AS3::Value const ,double,double,double,double>::Func   as3_marshalling.h:2690
namespace f4m_1422398f0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    uint8_t unk00[0x20];
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct ThunkInfo_1422398f0 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_1422398f0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_1422398f0 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double, double, double, double);
    int32_t adj;
};
extern "C" double GFx_NumberUtil_NaN();
extern "C" MemberFnPtr_1422398f0 AS3_ThunkFunc4_Method_5;

struct UnboxArgV0_1422398f0 {
    VM_1422398f0* vm;
    Scaleform::GFx::AS3::Value* result;
    UnboxArgV0_1422398f0(VM_1422398f0& a_vm, Scaleform::GFx::AS3::Value& a_res) : vm(&a_vm), result(&a_res) {}
};
struct UnboxArgV1_1422398f0 : public UnboxArgV0_1422398f0 {
    double v1;
    UnboxArgV1_1422398f0(VM_1422398f0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1) : UnboxArgV0_1422398f0(a_vm, a_res), v1(d1) {
        if (argc > 0) { argv[0].Convert2Number(v1); }
    }
};
struct UnboxArgV2_1422398f0 : public UnboxArgV1_1422398f0 {
    double v2;
    UnboxArgV2_1422398f0(VM_1422398f0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2) : UnboxArgV1_1422398f0(a_vm, a_res, argc, argv, d1), v2(d2) {
        if (!a_vm.ExceptionThrown && argc > 1) { argv[1].Convert2Number(v2); }
    }
};
struct UnboxArgV3_1422398f0 : public UnboxArgV2_1422398f0 {
    double v3;
    UnboxArgV3_1422398f0(VM_1422398f0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2, double d3) : UnboxArgV2_1422398f0(a_vm, a_res, argc, argv, d1, d2), v3(d3) {
        if (!a_vm.ExceptionThrown && argc > 2) { argv[2].Convert2Number(v3); }
    }
};
struct UnboxArgV4_1422398f0 : public UnboxArgV3_1422398f0 {
    double v4;
    UnboxArgV4_1422398f0(VM_1422398f0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2, double d3, double d4) : UnboxArgV3_1422398f0(a_vm, a_res, argc, argv, d1, d2, d3), v4(d4) {
        if (!a_vm.ExceptionThrown && argc > 3) { argv[3].Convert2Number(v4); }
    }
};

// src: PC_PDB_2019 0x1422398f0
void AS3_ThunkFunc4_Func_4(
    const void*,
    VM_1422398f0& vm,
    const ThunkInfo_1422398f0& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArgV4_1422398f0 args(vm, result, argc, argv, GFx_NumberUtil_NaN(), GFx_NumberUtil_NaN(), GFx_NumberUtil_NaN(), GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc4_Method_5.adj;
        AS3_ThunkFunc4_Method_5.fn(self, *args.result, args.v1, args.v2, args.v3, args.v4);
    }
}
}   // namespace f4m_1422398f0

// @f4 0x142239b50
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::BitmapData,26,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Func   as3_marshalling.h:1402
namespace f4m_142239b60 {
extern "C" int32_t DAT_14657fad8;
extern "C" void (*AS3_ThunkFunc2_Method_15)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void AS3_ThunkFunc2_Func_10(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    AS3_ThunkFunc2_Method_15(DAT_14657fad8 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_142239b60

// @f4 0x142239b70
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::MovieClip,11,Scaleform::GFx::AS3::Value const ,bool>::Func   as3_marshalling.h:2636
namespace f4m_142239b80 {
struct Condition
{
    uint8_t unknown000[0xa8];
    uint8_t unknown0a8;
};

struct Holder
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern bool AS3_Value_Convert2Boolean(void* buffer);
extern int32_t DAT_146580598;
extern void (*AS3_ThunkFunc1_Method_38)(uint64_t target, void* context, uint32_t flag);

void AS3_ThunkFunc1_Func_29(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = AS3_Value_Convert2Boolean(buffer);
    if (condition->unknown0a8 == 0)
        AS3_ThunkFunc1_Method_38(target + DAT_146580598, context, flag);
}
}   // namespace f4m_142239b80

// @f4 0x142239bd0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::Loader,2,Scaleform::GFx::AS3::Value const >::Func   as3_marshalling.h:2626
namespace f4m_142239be0 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_146580318;
extern void (*AS3_ThunkFunc0_Method_9)(uint64_t, void*, Object*, void*);

void AS3_ThunkFunc0_Func_7(int32_t first, void* second, Object* object, void* value)
{
    AS3_ThunkFunc0_Method_9(DAT_146580318 + object->unknown010, value, object, value);
}
}   // namespace f4m_142239be0

// @f4 0x142239bf0
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::GraphicsPath,7,Scaleform::GFx::AS3::Value const ,double,double>::Func   as3_marshalling.h:2653
namespace f4m_142239c00 {
// AS3_ThunkFunc2_Func_11: the script-side entry of a native method that takes two numbers: reads the first two arguments as
// numbers (GFx_NumberUtil_NaN's value for each that is missing), stopping once the call has raised an exception, and
// unless it has, calls the method held in AS3_ThunkFunc2_Method_16 on the target object. Written after the Scaleform GFx source
// (private reference); every type is a private stand-in with names of our own.

class __multiple_inheritance ScriptObject;

struct ConversionResult
{
    ConversionResult() {}
    bool succeeded;
};

struct ScriptValue
{
    ConversionResult AS3_Value_Convert2Number(double& number) const;

    uint8_t unknown000[0x10];
    ScriptObject* object;
    uint8_t unknown018[0x8];
};

struct ScriptMachine
{
    uint8_t unknown000[0xa8];
    bool exceptionPending;
};

struct CallInfo;

extern void (ScriptObject::*AS3_ThunkFunc2_Method_16)(ScriptValue& result, double first, double second);

double GFx_NumberUtil_NaN();

// Reads the first argument as a number, keeping the fallback when there is none.
struct OneNumberArgument
{
    OneNumberArgument(ScriptMachine& machine, ScriptValue& result, uint32_t count, const ScriptValue* arguments,
                      double fallback)
        : machine(machine), result(result), first(fallback)
    {
        if (count > 0)
            arguments[0].AS3_Value_Convert2Number(first);
    }

    ScriptMachine& machine;
    ScriptValue& result;
    double first;
};

// Adds the second argument, read only while no exception is pending.
struct TwoNumberArguments : OneNumberArgument
{
    TwoNumberArguments(ScriptMachine& machine, ScriptValue& result, uint32_t count, const ScriptValue* arguments,
                       double firstFallback, double secondFallback)
        : OneNumberArgument(machine, result, count, arguments, firstFallback), second(secondFallback)
    {
        if (!machine.exceptionPending && count > 1)
            arguments[1].AS3_Value_Convert2Number(second);
    }

    double second;
};

void AS3_ThunkFunc2_Func_11(const CallInfo& info, ScriptMachine& machine, const ScriptValue& self, ScriptValue& result,
                   uint32_t count, const ScriptValue* arguments)
{
    ScriptObject* object = self.object;
    TwoNumberArguments values(machine, result, count, arguments, GFx_NumberUtil_NaN(), GFx_NumberUtil_NaN());
    if (!machine.exceptionPending)
        (object->*AS3_ThunkFunc2_Method_16)(values.result, values.first, values.second);
}
}   // namespace f4m_142239c00

// @f4 0x142239f40
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::MovieClip,12,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Func   as3_marshalling.h:1402
namespace f4m_142239f50 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct ThunkInfo;
class VM;

class Value {
public:
    unsigned long Flags;
    void* Bonus;
    void* VObj;
};

namespace Instances {
namespace fl_display {

class BaseA {
public:
    virtual ~BaseA();
};

class BaseB {
public:
    virtual ~BaseB();
};

class MovieClip : public BaseA, public BaseB {
public:
};

}  // namespace fl_display
}  // namespace Instances

typedef void (Instances::fl_display::MovieClip::*MovieClipMethod)(Value&, unsigned int, const Value*);

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

extern Scaleform::GFx::AS3::MovieClipMethod AS3_ThunkFunc2_Method_17;

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <typename T, int N, typename R, typename A1, typename A2>
struct ThunkFunc2 {
    static void Func(const ThunkInfo&, VM&, const Value& obj, Value& result, unsigned int argc, const Value* argv);
};

// src: PC_PDB_2019 0x142239f50
template <>
void ThunkFunc2<Instances::fl_display::MovieClip, 12, Value, unsigned int, const Value*>::Func(
    const ThunkInfo&,
    VM&,
    const Value& obj,
    Value& result,
    unsigned int argc,
    const Value* argv) {
    (static_cast<Instances::fl_display::MovieClip*>(obj.VObj)->*AS3_ThunkFunc2_Method_17)(result, argc, argv);
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_142239f50

// @f4 0x14223a050
// Scaleform::GFx::AS3::ThunkFunc6<Scaleform::GFx::AS3::Instances::fl_display::Graphics,10,Scaleform::GFx::AS3::Value const ,double,double,double,double,double,double>::Func   as3_marshalling.h:2731
namespace f4m_14223a060 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    uint8_t unk00[0x20];
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct ThunkInfo_14223a060 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_14223a060 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_14223a060 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double, double, double, double, double, double);
    int32_t adj;
};
extern "C" double GFx_NumberUtil_NaN();
extern "C" MemberFnPtr_14223a060 AS3_ThunkFunc6_Method_3;

struct UnboxArgV0_14223a060 {
    VM_14223a060* vm;
    Scaleform::GFx::AS3::Value* result;
    UnboxArgV0_14223a060(VM_14223a060& a_vm, Scaleform::GFx::AS3::Value& a_res) : vm(&a_vm), result(&a_res) {}
};
struct UnboxArgV1_14223a060 : public UnboxArgV0_14223a060 {
    double v1;
    UnboxArgV1_14223a060(VM_14223a060& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1) : UnboxArgV0_14223a060(a_vm, a_res), v1(d1) {
        if (argc > 0) { argv[0].Convert2Number(v1); }
    }
};
struct UnboxArgV2_14223a060 : public UnboxArgV1_14223a060 {
    double v2;
    UnboxArgV2_14223a060(VM_14223a060& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2) : UnboxArgV1_14223a060(a_vm, a_res, argc, argv, d1), v2(d2) {
        if (!a_vm.ExceptionThrown && argc > 1) { argv[1].Convert2Number(v2); }
    }
};
struct UnboxArgV3_14223a060 : public UnboxArgV2_14223a060 {
    double v3;
    UnboxArgV3_14223a060(VM_14223a060& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2, double d3) : UnboxArgV2_14223a060(a_vm, a_res, argc, argv, d1, d2), v3(d3) {
        if (!a_vm.ExceptionThrown && argc > 2) { argv[2].Convert2Number(v3); }
    }
};
struct UnboxArgV4_14223a060 : public UnboxArgV3_14223a060 {
    double v4;
    UnboxArgV4_14223a060(VM_14223a060& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2, double d3, double d4) : UnboxArgV3_14223a060(a_vm, a_res, argc, argv, d1, d2, d3), v4(d4) {
        if (!a_vm.ExceptionThrown && argc > 3) { argv[3].Convert2Number(v4); }
    }
};
struct UnboxArgV5_14223a060 : public UnboxArgV4_14223a060 {
    double v5;
    UnboxArgV5_14223a060(VM_14223a060& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2, double d3, double d4, double d5) : UnboxArgV4_14223a060(a_vm, a_res, argc, argv, d1, d2, d3, d4), v5(d5) {
        if (!a_vm.ExceptionThrown && argc > 4) { argv[4].Convert2Number(v5); }
    }
};
struct UnboxArgV6_14223a060 : public UnboxArgV5_14223a060 {
    double v6;
    UnboxArgV6_14223a060(VM_14223a060& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2, double d3, double d4, double d5, double d6) : UnboxArgV5_14223a060(a_vm, a_res, argc, argv, d1, d2, d3, d4, d5), v6(d6) {
        if (!a_vm.ExceptionThrown && argc > 5) { argv[5].Convert2Number(v6); }
    }
};

// src: PC_PDB_2019 0x14223a060
void AS3_ThunkFunc6_Func_3(
    const void*,
    VM_14223a060& vm,
    const ThunkInfo_14223a060& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArgV6_14223a060 args(vm, result, argc, argv, GFx_NumberUtil_NaN(), GFx_NumberUtil_NaN(), GFx_NumberUtil_NaN(), GFx_NumberUtil_NaN(), GFx_NumberUtil_NaN(), GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc6_Method_3.adj;
        AS3_ThunkFunc6_Method_3.fn(self, *args.result, args.v1, args.v2, args.v3, args.v4, args.v5, args.v6);
    }
}
}   // namespace f4m_14223a060

// @f4 0x14223a230
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::Loader,3,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_net::URLRequest *,Scaleform::GFx::AS3::Instanc   as3_marshalling.h:2653
namespace f4m_14223a240 {
struct Object
{
    uint8_t unknown000[0xa8];
    uint8_t unknown0a8;
};

struct Source
{
    uint8_t unknown000[0x10];
    uint8_t* unknown010;
};

struct Result
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
};

struct Aux
{
    uint64_t unknown000;
    uint64_t unknown008;
};

void AS3_UnboxArgV2_ctor_4(Result* result, Object* object, uint64_t value, int32_t count, uint64_t extra, Aux* aux);

extern int32_t DAT_146580328;
extern void (*AS3_ThunkFunc2_Method_18)(uint8_t*, uint64_t, uint64_t, uint64_t);

void AS3_ThunkFunc2_Func_12(void* context, Object* object, Source* source, uint64_t value, int32_t count, uint64_t extra)
{
    uint8_t* data = source->unknown010;
    Result result;
    Aux aux = {};
    AS3_UnboxArgV2_ctor_4(&result, object, value, count, extra, &aux);
    if (object->unknown0a8 != 0)
        return;
    AS3_ThunkFunc2_Method_18(data + DAT_146580328, result.unknown008, result.unknown010, result.unknown018);
}
}   // namespace f4m_14223a240

// @f4 0x14223a5d0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::Stage,34,Scaleform::GFx::AS3::Value const ,bool>::Func   as3_marshalling.h:2636
namespace f4m_14223a5e0 {
struct Condition
{
    uint8_t unknown000[0xa8];
    uint8_t unknown0a8;
};

struct Holder
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern bool AS3_Value_Convert2Boolean(void* buffer);
extern int32_t DAT_146580a78;
extern void (*AS3_ThunkFunc1_Method_39)(uint64_t target, void* context, uint32_t flag);

void AS3_ThunkFunc1_Func_30(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = AS3_Value_Convert2Boolean(buffer);
    if (condition->unknown0a8 == 0)
        AS3_ThunkFunc1_Method_39(target + DAT_146580a78, context, flag);
}
}   // namespace f4m_14223a5e0

// @f4 0x14223a630
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::Bitmap,5,Scaleform::GFx::AS3::Value const ,bool>::Func   as3_marshalling.h:2636
namespace f4m_14223a640 {
namespace Scaleform { namespace GFx { namespace AS3 {
class VM {
public:
    bool IsException() const { return HandleException; }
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
    uint64_t unka0;
    bool HandleException;   // a8
};
struct ThunkInfo;
class Value {
public:
    bool Convert2Boolean() const;
    void* GetObject() const { return VObj; }
    uint32_t Flags;
    void* Bonus;
    void* VObj;    // 10
    void* VObj2;
};
namespace Instances { namespace fl_display {
class ObjectBase { public: virtual ~ObjectBase(); };
class ArrayBase { public: virtual ~ArrayBase(); };
class Bitmap : public ObjectBase, public ArrayBase {
};
}}
template <class T, int N, class R, class A0>
class ThunkFunc1 {
public:
    static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv);
};
}}}

using namespace Scaleform::GFx::AS3;
extern void (Instances::fl_display::Bitmap::*AS3_ThunkFunc1_Method_40)(const Value& result, bool a0);   // Method

// src: PC_PDB_2019 0x14223a640
template <>
void ThunkFunc1<Instances::fl_display::Bitmap, 5, const Value, bool>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv) {
    Instances::fl_display::Bitmap* self = static_cast<Instances::fl_display::Bitmap*>(obj.GetObject());
    bool a0 = false;
    if (argc > 0)
        a0 = argv[0].Convert2Boolean();
    if (!vm.IsException())
        (self->*AS3_ThunkFunc1_Method_40)(result, a0);
}
}   // namespace f4m_14223a640

// @f4 0x14223a9a0
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::Graphics,11,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Func   as3_marshalling.h:1402
namespace f4m_14223a9b0 {
extern "C" int32_t DAT_146580158;
extern "C" void (*AS3_ThunkFunc2_Method_19)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void AS3_ThunkFunc2_Func_13(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    AS3_ThunkFunc2_Method_19(DAT_146580158 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_14223a9b0

// @f4 0x14223ac40
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::Loader,4,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_utils::ByteArray *,Scaleform::GFx::AS3::Instan   as3_marshalling.h:2653
namespace f4m_14223ac50 {
struct Object
{
    uint8_t unknown000[0xa8];
    uint8_t unknown0a8;
};

struct Source
{
    uint8_t unknown000[0x10];
    uint8_t* unknown010;
};

struct Result
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
};

struct Aux
{
    uint64_t unknown000;
    uint64_t unknown008;
};

void AS3_UnboxArgV2_ctor_5(Result* result, Object* object, uint64_t value, int32_t count, uint64_t extra, Aux* aux);

extern int32_t DAT_146580338;
extern void (*AS3_ThunkFunc2_Method_20)(uint8_t*, uint64_t, uint64_t, uint64_t);

void AS3_ThunkFunc2_Func_14(void* context, Object* object, Source* source, uint64_t value, int32_t count, uint64_t extra)
{
    uint8_t* data = source->unknown010;
    Result result;
    Aux aux = {};
    AS3_UnboxArgV2_ctor_5(&result, object, value, count, extra, &aux);
    if (object->unknown0a8 != 0)
        return;
    AS3_ThunkFunc2_Method_20(data + DAT_146580338, result.unknown008, result.unknown010, result.unknown018);
}
}   // namespace f4m_14223ac50

// @f4 0x14223acc0
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::BitmapData,28,Scaleform::GFx::AS3::Value const ,long,long>::Func   as3_marshalling.h:2653
namespace f4m_14223acd0 {
// src: PC_PDB_2019 0x14223acd0
// Scaleform AS3 thunk for BitmapData method 28 (int and int arguments, returns a value): unboxes the arguments (defaults
// when missing), calls the method through the thunk's member-function pointer unless the VM is handling an
// exception, then boxes the returned number into the result value.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl_display
{
class __multiple_inheritance BitmapData;
}
}

class Value;

typedef void (Instances::fl_display::BitmapData::*BitmapDataMethod14223acd0)(Value& result, long a0, long a1);
extern BitmapDataMethod14223acd0 AS3_ThunkFunc2_Method_21;   // the thunk's method pointer (code, this adjustment)

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

class Object;

class CheckResult
{
public:
    CheckResult() {}

    bool Result;
};

class Value
{
public:
    enum
    {
        kNumber = 4,
        kKindMask = 0x1f
    };

    struct VU
    {
        double V1;
        void* V2;
    };

    Object* GetObject() const { return static_cast<Object*>(value.V2Obj); }
    CheckResult Convert2Int32(long& result) const;

    void SetKind(unsigned k) { Flags = (Flags & ~kKindMask) | k; }
    void AssignUnsafe(double v)
    {
        SetKind(kNumber);
        VU u;
        u.V1 = v;
        value.vu = u;
    }

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    union
    {
        VU vu;
        void* V2Obj;
    } value;
};


template <class R>
struct UnboxArgV0;

template <>
struct UnboxArgV0<const Value>
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), r(aresult) {}

    VM& vm;
    Value& r;
};

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& d) : d0(d) {}

    A0 d0;
};

template <class A0, class A1>
struct DefArgs2 : public DefArgs1<A0>
{
    DefArgs2(const A0& ad0, const A1& ad1) : DefArgs1<A0>(ad0), d1(ad1) {}

    A1 d1;
};

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
            argv[0].Convert2Int32(a0);
    }

    A0 a0;
};

template <class R, class A0, class A1>
struct UnboxArgV2 : public UnboxArgV1<R, A0>
{
    UnboxArgV2(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs2<A0, A1>& da)
        : UnboxArgV1<R, A0>(avm, aresult, argc, argv, da), a1(da.d1)
    {
        if (!avm.IsException() && argc > 1)
            argv[1].Convert2Int32(a1);
    }

    A1 a1;
};

struct ThunkInfo;

template <class T, int N, class R, class A0, class A1>
struct ThunkFunc2
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc2<Instances::fl_display::BitmapData, 28, const Value, long, long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                    Value& result, unsigned int argc,
                                                                    const Value* argv)
{
    Instances::fl_display::BitmapData* self = reinterpret_cast<Instances::fl_display::BitmapData*>(obj.GetObject());
    UnboxArgV2<const Value, long, long> args(
        vm, result, argc, argv,
        DefArgs2<long, long>(0, 0));
    if (!vm.IsException())
        (self->*AS3_ThunkFunc2_Method_21)(args.r, args.a0, args.a1);
}
}
}
}
}   // namespace f4m_14223acd0

// @f4 0x14223ae20
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::Graphics,12,Scaleform::GFx::AS3::Value const >::Func   as3_marshalling.h:2626
namespace f4m_14223ae30 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_146580168;
extern void (*AS3_ThunkFunc0_Method_10)(uint64_t, void*, Object*, void*);

void AS3_ThunkFunc0_Func_8(int32_t first, void* second, Object* object, void* value)
{
    AS3_ThunkFunc0_Method_10(DAT_146580168 + object->unknown010, value, object, value);
}
}   // namespace f4m_14223ae30

// @f4 0x14223b050
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,34,Scaleform::GFx::AS3::Value const ,double>::Func   as3_marshalling.h:2636
namespace f4m_14223b060 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct ThunkInfo_14223b060 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_14223b060 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_14223b060 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double GFx_NumberUtil_NaN();
extern "C" MemberFnPtr_14223b060 AS3_ThunkFunc1_Method_41;

struct UnboxArg_14223b060 {
    VM_14223b060* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_14223b060(VM_14223b060& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14223b060
void AS3_ThunkFunc1_Func_31(
    const void*,
    VM_14223b060& vm,
    const ThunkInfo_14223b060& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_14223b060 args(vm, result, argc, argv, GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc1_Method_41.adj;
        AS3_ThunkFunc1_Method_41.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_14223b060

// @f4 0x14223b0e0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::Loader,5,Scaleform::GFx::AS3::Value const >::Func   as3_marshalling.h:2626
namespace f4m_14223b0f0 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_146580348;
extern void (*AS3_ThunkFunc0_Method_11)(uint64_t, void*, Object*, void*);

void AS3_ThunkFunc0_Func_9(int32_t first, void* second, Object* object, void* value)
{
    AS3_ThunkFunc0_Method_11(DAT_146580348 + object->unknown010, value, object, value);
}
}   // namespace f4m_14223b0f0

// @f4 0x14223b170
// Scaleform::GFx::AS3::ThunkFunc3<Scaleform::GFx::AS3::Instances::fl_display::BitmapData,29,Scaleform::GFx::AS3::Value const ,long,long,unsigned long>::Func   as3_marshalling.h:2671
namespace f4m_14223b180 {
// src: PC_PDB_2019 0x14223b180
// Scaleform AS3 thunk for BitmapData method 29 (3 numeric arguments): unboxes the arguments (defaults when missing,
// stopping at an exception), calls the method through the thunk's member-function pointer unless the VM is
// handling an exception.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl_display
{
class __multiple_inheritance BitmapData;
}
}

class Value;

typedef void (Instances::fl_display::BitmapData::*BitmapDataMethod14223b180)(Value& result, long a0, long a1, unsigned long a2);
extern BitmapDataMethod14223b180 AS3_ThunkFunc3_Method_3;   // the thunk's method pointer (code, this adjustment)

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

class Object;

class CheckResult
{
public:
    CheckResult() {}

    bool Result;
};

class Value
{
public:
    Object* GetObject() const { return pObj; }
    CheckResult Convert2Int32(long& result) const;
    CheckResult Convert2UInt32(unsigned long& result) const;

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    Object* pObj;
    void* pV2;
};

template <class R>
struct UnboxArgV0;

template <>
struct UnboxArgV0<const Value>
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), r(aresult) {}

    VM& vm;
    Value& r;
};

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& ad0) : d0(ad0) {}

    A0 d0;
};

template <class A0, class A1>
struct DefArgs2 : public DefArgs1<A0>
{
    DefArgs2(const A0& ad0, const A1& ad1) : DefArgs1<A0>(ad0), d1(ad1) {}

    A1 d1;
};

template <class A0, class A1, class A2>
struct DefArgs3 : public DefArgs2<A0, A1>
{
    DefArgs3(const A0& ad0, const A1& ad1, const A2& ad2) : DefArgs2<A0, A1>(ad0, ad1), d2(ad2) {}

    A2 d2;
};

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
            argv[0].Convert2Int32(a0);
    }

    A0 a0;
};

template <class R, class A0, class A1>
struct UnboxArgV2 : public UnboxArgV1<R, A0>
{
    UnboxArgV2(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs2<A0, A1>& da)
        : UnboxArgV1<R, A0>(avm, aresult, argc, argv, da), a1(da.d1)
    {
        if (!avm.IsException() && argc > 1)
            argv[1].Convert2Int32(a1);
    }

    A1 a1;
};

template <class R, class A0, class A1, class A2>
struct UnboxArgV3 : public UnboxArgV2<R, A0, A1>
{
    UnboxArgV3(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs3<A0, A1, A2>& da)
        : UnboxArgV2<R, A0, A1>(avm, aresult, argc, argv, da), a2(da.d2)
    {
        if (!avm.IsException() && argc > 2)
            argv[2].Convert2UInt32(a2);
    }

    A2 a2;
};

struct ThunkInfo;

template <class T, int N, class R, class A0, class A1, class A2>
struct ThunkFunc3
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc3<Instances::fl_display::BitmapData, 29, const Value, long, long, unsigned long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result,
    unsigned int argc, const Value* argv)
{
    Instances::fl_display::BitmapData* self = reinterpret_cast<Instances::fl_display::BitmapData*>(obj.GetObject());
    UnboxArgV3<const Value, long, long, unsigned long> args(vm, result, argc, argv, DefArgs3<long, long, unsigned long>(0, 0, 0));
    if (!vm.IsException())
        (self->*AS3_ThunkFunc3_Method_3)(args.r, args.a0, args.a1, args.a2);
}
}
}
}
}   // namespace f4m_14223b180

// @f4 0x14223b2d0
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::Graphics,13,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Func   as3_marshalling.h:1402
namespace f4m_14223b2e0 {
extern "C" int32_t DAT_146580178;
extern "C" void (*AS3_ThunkFunc2_Method_22)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void AS3_ThunkFunc2_Func_15(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    AS3_ThunkFunc2_Method_22(DAT_146580178 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_14223b2e0

// @f4 0x14223b2f0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::MovieClip,15,Scaleform::GFx::AS3::Value const >::Func   as3_marshalling.h:2626
namespace f4m_14223b300 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_1465805d8;
extern void (*AS3_ThunkFunc0_Method_12)(uint64_t, void*, Object*, void*);

void AS3_ThunkFunc0_Func_10(int32_t first, void* second, Object* object, void* value)
{
    AS3_ThunkFunc0_Method_12(DAT_1465805d8 + object->unknown010, value, object, value);
}
}   // namespace f4m_14223b300

// @f4 0x14223b3e0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::Stage,37,Scaleform::GFx::AS3::Value const ,double>::Func   as3_marshalling.h:2636
namespace f4m_14223b3f0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct ThunkInfo_14223b3f0 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_14223b3f0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_14223b3f0 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double GFx_NumberUtil_NaN();
extern "C" MemberFnPtr_14223b3f0 AS3_ThunkFunc1_Method_43;

struct UnboxArg_14223b3f0 {
    VM_14223b3f0* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_14223b3f0(VM_14223b3f0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14223b3f0
void AS3_ThunkFunc1_Func_33(
    const void*,
    VM_14223b3f0& vm,
    const ThunkInfo_14223b3f0& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_14223b3f0 args(vm, result, argc, argv, GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc1_Method_43.adj;
        AS3_ThunkFunc1_Method_43.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_14223b3f0

// @f4 0x14223b470
// Scaleform::GFx::AS3::ThunkFunc3<Scaleform::GFx::AS3::Instances::fl_display::BitmapData,30,Scaleform::GFx::AS3::Value const ,long,long,unsigned long>::Func   as3_marshalling.h:2671
namespace f4m_14223b480 {
// src: PC_PDB_2019 0x14223b480
// Scaleform AS3 thunk for BitmapData method 30 (3 numeric arguments): unboxes the arguments (defaults when missing,
// stopping at an exception), calls the method through the thunk's member-function pointer unless the VM is
// handling an exception.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl_display
{
class __multiple_inheritance BitmapData;
}
}

class Value;

typedef void (Instances::fl_display::BitmapData::*BitmapDataMethod14223b480)(Value& result, long a0, long a1, unsigned long a2);
extern BitmapDataMethod14223b480 AS3_ThunkFunc3_Method_4;   // the thunk's method pointer (code, this adjustment)

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

class Object;

class CheckResult
{
public:
    CheckResult() {}

    bool Result;
};

class Value
{
public:
    Object* GetObject() const { return pObj; }
    CheckResult Convert2Int32(long& result) const;
    CheckResult Convert2UInt32(unsigned long& result) const;

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    Object* pObj;
    void* pV2;
};

template <class R>
struct UnboxArgV0;

template <>
struct UnboxArgV0<const Value>
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), r(aresult) {}

    VM& vm;
    Value& r;
};

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& ad0) : d0(ad0) {}

    A0 d0;
};

template <class A0, class A1>
struct DefArgs2 : public DefArgs1<A0>
{
    DefArgs2(const A0& ad0, const A1& ad1) : DefArgs1<A0>(ad0), d1(ad1) {}

    A1 d1;
};

template <class A0, class A1, class A2>
struct DefArgs3 : public DefArgs2<A0, A1>
{
    DefArgs3(const A0& ad0, const A1& ad1, const A2& ad2) : DefArgs2<A0, A1>(ad0, ad1), d2(ad2) {}

    A2 d2;
};

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
            argv[0].Convert2Int32(a0);
    }

    A0 a0;
};

template <class R, class A0, class A1>
struct UnboxArgV2 : public UnboxArgV1<R, A0>
{
    UnboxArgV2(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs2<A0, A1>& da)
        : UnboxArgV1<R, A0>(avm, aresult, argc, argv, da), a1(da.d1)
    {
        if (!avm.IsException() && argc > 1)
            argv[1].Convert2Int32(a1);
    }

    A1 a1;
};

template <class R, class A0, class A1, class A2>
struct UnboxArgV3 : public UnboxArgV2<R, A0, A1>
{
    UnboxArgV3(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs3<A0, A1, A2>& da)
        : UnboxArgV2<R, A0, A1>(avm, aresult, argc, argv, da), a2(da.d2)
    {
        if (!avm.IsException() && argc > 2)
            argv[2].Convert2UInt32(a2);
    }

    A2 a2;
};

struct ThunkInfo;

template <class T, int N, class R, class A0, class A1, class A2>
struct ThunkFunc3
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc3<Instances::fl_display::BitmapData, 30, const Value, long, long, unsigned long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result,
    unsigned int argc, const Value* argv)
{
    Instances::fl_display::BitmapData* self = reinterpret_cast<Instances::fl_display::BitmapData*>(obj.GetObject());
    UnboxArgV3<const Value, long, long, unsigned long> args(vm, result, argc, argv, DefArgs3<long, long, unsigned long>(0, 0, 0));
    if (!vm.IsException())
        (self->*AS3_ThunkFunc3_Method_4)(args.r, args.a0, args.a1, args.a2);
}
}
}
}
}   // namespace f4m_14223b480

// @f4 0x14223b560
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::Graphics,14,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Func   as3_marshalling.h:1402
namespace f4m_14223b570 {
extern "C" int32_t DAT_146580188;
extern "C" void (*AS3_ThunkFunc2_Method_23)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void AS3_ThunkFunc2_Func_16(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    AS3_ThunkFunc2_Method_23(DAT_146580188 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_14223b570

// @f4 0x14223b580
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::MovieClip,16,Scaleform::GFx::AS3::Value const >::Func   as3_marshalling.h:2626
namespace f4m_14223b590 {
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			struct ThunkInfo;
			class VM;
			namespace Instances { namespace fl_display { class MovieClip; } }

			class Value
			{
			public:
				uint32_t Flags;  // 00
				void* Bonus;     // 08
				void* pObject;   // 10
				void* unk18;     // 18
			};

			template <class T, size_t N, class R>
			struct ThunkFunc0
			{
				static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv);
			};
		}
	}
}

using namespace Scaleform::GFx::AS3;

extern int32_t DAT_1465805e8;
extern void (*AS3_ThunkFunc0_Method_13)(void* self, Value& result);

// src: PC_PDB_2019 0x14223b590
template <>
void ThunkFunc0<Instances::fl_display::MovieClip, 16, const Value>::Func(const ThunkInfo&, VM&, const Value& obj, Value& result, unsigned, const Value*)
{
	AS3_ThunkFunc0_Method_13(static_cast<char*>(obj.pObject) + DAT_1465805e8, result);
}
}   // namespace f4m_14223b590

// @f4 0x14223b5a0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,36,Scaleform::GFx::AS3::Value const ,double>::Func   as3_marshalling.h:2636
namespace f4m_14223b5b0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct ThunkInfo_14223b5b0 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_14223b5b0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_14223b5b0 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double GFx_NumberUtil_NaN();
extern "C" MemberFnPtr_14223b5b0 AS3_ThunkFunc1_Method_44;

struct UnboxArg_14223b5b0 {
    VM_14223b5b0* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_14223b5b0(VM_14223b5b0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14223b5b0
void AS3_ThunkFunc1_Func_34(
    const void*,
    VM_14223b5b0& vm,
    const ThunkInfo_14223b5b0& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_14223b5b0 args(vm, result, argc, argv, GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc1_Method_44.adj;
        AS3_ThunkFunc1_Method_44.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_14223b5b0

// @f4 0x14223b850
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::BitmapData,31,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *,Scaleform::GFx::AS3::In   as3_marshalling.h:2653
namespace f4m_14223b860 {
struct Object
{
    uint8_t unknown000[0xa8];
    uint8_t unknown0a8;
};

struct Source
{
    uint8_t unknown000[0x10];
    uint8_t* unknown010;
};

struct Result
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
};

struct Aux
{
    uint64_t unknown000;
    uint64_t unknown008;
};

void AS3_UnboxArgV2_ctor_6(Result* result, Object* object, uint64_t value, int32_t count, uint64_t extra, Aux* aux);

extern int32_t DAT_14657fb28;
extern void (*AS3_ThunkFunc2_Method_24)(uint8_t*, uint64_t, uint64_t, uint64_t);

void AS3_ThunkFunc2_Func_17(void* context, Object* object, Source* source, uint64_t value, int32_t count, uint64_t extra)
{
    uint8_t* data = source->unknown010;
    Result result;
    Aux aux = {};
    AS3_UnboxArgV2_ctor_6(&result, object, value, count, extra, &aux);
    if (object->unknown0a8 != 0)
        return;
    AS3_ThunkFunc2_Method_24(data + DAT_14657fb28, result.unknown008, result.unknown010, result.unknown018);
}
}   // namespace f4m_14223b860

// @f4 0x14223b8d0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::MovieClip,17,Scaleform::GFx::AS3::Value const >::Func   as3_marshalling.h:2626
namespace f4m_14223b8e0 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_1465805f8;
extern void (*AS3_ThunkFunc0_Method_14)(uint64_t, void*, Object*, void*);

void AS3_ThunkFunc0_Func_11(int32_t first, void* second, Object* object, void* value)
{
    AS3_ThunkFunc0_Method_14(DAT_1465805f8 + object->unknown010, value, object, value);
}
}   // namespace f4m_14223b8e0

// @f4 0x14223b8f0
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::Graphics,15,Scaleform::GFx::AS3::Value const ,double,double>::Func   as3_marshalling.h:2653
namespace f4m_14223b900 {
// AS3_ThunkFunc2_Func_18: the script-side entry of a native method that takes two numbers: reads the first two arguments as
// numbers (GFx_NumberUtil_NaN's value for each that is missing), stopping once the call has raised an exception, and
// unless it has, calls the method held in AS3_ThunkFunc2_Method_25 on the target object. Written after the Scaleform GFx source
// (private reference); every type is a private stand-in with names of our own.

class __multiple_inheritance ScriptObject;

struct ConversionResult
{
    ConversionResult() {}
    bool succeeded;
};

struct ScriptValue
{
    ConversionResult AS3_Value_Convert2Number(double& number) const;

    uint8_t unknown000[0x10];
    ScriptObject* object;
    uint8_t unknown018[0x8];
};

struct ScriptMachine
{
    uint8_t unknown000[0xa8];
    bool exceptionPending;
};

struct CallInfo;

extern void (ScriptObject::*AS3_ThunkFunc2_Method_25)(ScriptValue& result, double first, double second);

double GFx_NumberUtil_NaN();

// Reads the first argument as a number, keeping the fallback when there is none.
struct OneNumberArgument
{
    OneNumberArgument(ScriptMachine& machine, ScriptValue& result, uint32_t count, const ScriptValue* arguments,
                      double fallback)
        : machine(machine), result(result), first(fallback)
    {
        if (count > 0)
            arguments[0].AS3_Value_Convert2Number(first);
    }

    ScriptMachine& machine;
    ScriptValue& result;
    double first;
};

// Adds the second argument, read only while no exception is pending.
struct TwoNumberArguments : OneNumberArgument
{
    TwoNumberArguments(ScriptMachine& machine, ScriptValue& result, uint32_t count, const ScriptValue* arguments,
                       double firstFallback, double secondFallback)
        : OneNumberArgument(machine, result, count, arguments, firstFallback), second(secondFallback)
    {
        if (!machine.exceptionPending && count > 1)
            arguments[1].AS3_Value_Convert2Number(second);
    }

    double second;
};

void AS3_ThunkFunc2_Func_18(const CallInfo& info, ScriptMachine& machine, const ScriptValue& self, ScriptValue& result,
                   uint32_t count, const ScriptValue* arguments)
{
    ScriptObject* object = self.object;
    TwoNumberArguments values(machine, result, count, arguments, GFx_NumberUtil_NaN(), GFx_NumberUtil_NaN());
    if (!machine.exceptionPending)
        (object->*AS3_ThunkFunc2_Method_25)(values.result, values.first, values.second);
}
}   // namespace f4m_14223b900

// @f4 0x14223bc80
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::BitmapData,32,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *,Scaleform::GFx::AS3::In   as3_marshalling.h:2653
namespace f4m_14223bc90 {
struct Object
{
    uint8_t unknown000[0xa8];
    uint8_t unknown0a8;
};

struct Source
{
    uint8_t unknown000[0x10];
    uint8_t* unknown010;
};

struct Result
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
};

struct Aux
{
    uint64_t unknown000;
    uint64_t unknown008;
};

void AS3_UnboxArgV2_ctor_7(Result* result, Object* object, uint64_t value, int32_t count, uint64_t extra, Aux* aux);

extern int32_t DAT_14657fb38;
extern void (*AS3_ThunkFunc2_Method_26)(uint8_t*, uint64_t, uint64_t, uint64_t);

void AS3_ThunkFunc2_Func_19(void* context, Object* object, Source* source, uint64_t value, int32_t count, uint64_t extra)
{
    uint8_t* data = source->unknown010;
    Result result;
    Aux aux = {};
    AS3_UnboxArgV2_ctor_7(&result, object, value, count, extra, &aux);
    if (object->unknown0a8 != 0)
        return;
    AS3_ThunkFunc2_Method_26(data + DAT_14657fb38, result.unknown008, result.unknown010, result.unknown018);
}
}   // namespace f4m_14223bc90

// @f4 0x14223bd00
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::MovieClip,18,Scaleform::GFx::AS3::Value const >::Func   as3_marshalling.h:2626
namespace f4m_14223bd10 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_146580608;
extern void (*AS3_ThunkFunc0_Method_15)(uint64_t, void*, Object*, void*);

void AS3_ThunkFunc0_Func_12(int32_t first, void* second, Object* object, void* value)
{
    AS3_ThunkFunc0_Method_15(DAT_146580608 + object->unknown010, value, object, value);
}
}   // namespace f4m_14223bd10

// @f4 0x14223bd20
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,38,Scaleform::GFx::AS3::Value const ,double>::Func   as3_marshalling.h:2636
namespace f4m_14223bd30 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct ThunkInfo_14223bd30 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_14223bd30 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_14223bd30 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double GFx_NumberUtil_NaN();
extern "C" MemberFnPtr_14223bd30 AS3_ThunkFunc1_Method_45;

struct UnboxArg_14223bd30 {
    VM_14223bd30* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_14223bd30(VM_14223bd30& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14223bd30
void AS3_ThunkFunc1_Func_35(
    const void*,
    VM_14223bd30& vm,
    const ThunkInfo_14223bd30& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_14223bd30 args(vm, result, argc, argv, GFx_NumberUtil_NaN());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc1_Method_45.adj;
        AS3_ThunkFunc1_Method_45.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_14223bd30

// @f4 0x14223bdb0
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::Graphics,16,Scaleform::GFx::AS3::Value const ,double,double>::Func   as3_marshalling.h:2653
namespace f4m_14223bdc0 {
// AS3_ThunkFunc2_Func_20: the script-side entry of a native method that takes two numbers: reads the first two arguments as
// numbers (GFx_NumberUtil_NaN's value for each that is missing), stopping once the call has raised an exception, and
// unless it has, calls the method held in AS3_ThunkFunc2_Method_27 on the target object. Written after the Scaleform GFx source
// (private reference); every type is a private stand-in with names of our own.

class __multiple_inheritance ScriptObject;

struct ConversionResult
{
    ConversionResult() {}
    bool succeeded;
};

struct ScriptValue
{
    ConversionResult AS3_Value_Convert2Number(double& number) const;

    uint8_t unknown000[0x10];
    ScriptObject* object;
    uint8_t unknown018[0x8];
};

struct ScriptMachine
{
    uint8_t unknown000[0xa8];
    bool exceptionPending;
};

struct CallInfo;

extern void (ScriptObject::*AS3_ThunkFunc2_Method_27)(ScriptValue& result, double first, double second);

double GFx_NumberUtil_NaN();

// Reads the first argument as a number, keeping the fallback when there is none.
struct OneNumberArgument
{
    OneNumberArgument(ScriptMachine& machine, ScriptValue& result, uint32_t count, const ScriptValue* arguments,
                      double fallback)
        : machine(machine), result(result), first(fallback)
    {
        if (count > 0)
            arguments[0].AS3_Value_Convert2Number(first);
    }

    ScriptMachine& machine;
    ScriptValue& result;
    double first;
};

// Adds the second argument, read only while no exception is pending.
struct TwoNumberArguments : OneNumberArgument
{
    TwoNumberArguments(ScriptMachine& machine, ScriptValue& result, uint32_t count, const ScriptValue* arguments,
                       double firstFallback, double secondFallback)
        : OneNumberArgument(machine, result, count, arguments, firstFallback), second(secondFallback)
    {
        if (!machine.exceptionPending && count > 1)
            arguments[1].AS3_Value_Convert2Number(second);
    }

    double second;
};

void AS3_ThunkFunc2_Func_20(const CallInfo& info, ScriptMachine& machine, const ScriptValue& self, ScriptValue& result,
                   uint32_t count, const ScriptValue* arguments)
{
    ScriptObject* object = self.object;
    TwoNumberArguments values(machine, result, count, arguments, GFx_NumberUtil_NaN(), GFx_NumberUtil_NaN());
    if (!machine.exceptionPending)
        (object->*AS3_ThunkFunc2_Method_27)(values.result, values.first, values.second);
}
}   // namespace f4m_14223bdc0

// @f4 0x14223c340
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::BitmapData,33,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Func   as3_marshalling.h:1402
namespace f4m_14223c350 {
extern "C" int32_t DAT_14657fb48;
extern "C" void (*AS3_ThunkFunc2_Method_28)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void AS3_ThunkFunc2_Func_21(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    AS3_ThunkFunc2_Method_28(DAT_14657fb48 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_14223c350

// @f4 0x14223c440
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::MovieClip,19,Scaleform::GFx::AS3::Value const >::Func   as3_marshalling.h:2626
namespace f4m_14223c450 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_146580618;
extern void (*AS3_ThunkFunc0_Method_16)(uint64_t, void*, Object*, void*);

void AS3_ThunkFunc0_Func_13(int32_t first, void* second, Object* object, void* value)
{
    AS3_ThunkFunc0_Method_16(DAT_146580618 + object->unknown010, value, object, value);
}
}   // namespace f4m_14223c450

// @f4 0x14223c680
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::MovieClip,20,Scaleform::GFx::AS3::Value const >::Func   as3_marshalling.h:2626
namespace f4m_14223c690 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_146580628;
extern void (*AS3_ThunkFunc0_Method_17)(uint64_t, void*, Object*, void*);

void AS3_ThunkFunc0_Func_14(int32_t first, void* second, Object* object, void* value)
{
    AS3_ThunkFunc0_Method_17(DAT_146580628 + object->unknown010, value, object, value);
}
}   // namespace f4m_14223c690

// @f4 0x14223cb50
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_display::AVM1Movie>   as3_value.h:712
namespace f4m_14223cb60 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_14223cb60

// @f4 0x14223cb70
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_display::Bitmap>   as3_value.h:712
namespace f4m_14223cb80 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign_2(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_14223cb80

// @f4 0x14223cb90
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_display::BitmapData>   as3_value.h:655
namespace f4m_14223cba0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void AS3_Value_Assign(void*, void*);

void* AS3_Value_op_assign_3(void* apArg1, Object* apArg2)
{
    AS3_Value_Assign(apArg1, apArg2->m0);
    return apArg1;
}
}   // namespace f4m_14223cba0

// @f4 0x14223cbb0
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_display::BitmapData>   as3_value.h:712
namespace f4m_14223cbc0 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign_4(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_14223cbc0

// @f4 0x14223cbd0
// Scaleform::Ptr<Scaleform::RefCountNTSImpl>::operator=<Scaleform::GFx::DisplayObject>   sf_refcount.h:438
namespace f4m_14223cbe0 {
struct RefCounted
{
    uint8_t unknown000[8];
    int32_t refCount;
};

struct Holder
{
    RefCounted* object;
};

void Scaleform_RefCountNTSImpl_Release(RefCounted* object);

Holder* Scaleform_Ptr_op_assign(Holder* destination, Holder* source)
{
    RefCounted* replacement = source->object;
    if (replacement != NULL)
        ++replacement->refCount;

    RefCounted* previous = destination->object;
    if (previous != NULL)
        Scaleform_RefCountNTSImpl_Release(previous);

    destination->object = source->object;
    return destination;
}
}   // namespace f4m_14223cbe0

// @f4 0x14223cc10
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject>   as3_value.h:712
namespace f4m_14223cc20 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign_5(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_14223cc20

// @f4 0x14223cc30
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer>   as3_value.h:712
namespace f4m_14223cc40 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign_6(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_14223cc40

// @f4 0x14223cc50
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_display::FrameLabel>   as3_value.h:712
namespace f4m_14223cc60 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign_7(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_14223cc60

// @f4 0x14223cc70
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_display::Graphics>   as3_value.h:712
namespace f4m_14223cc80 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign_8(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_14223cc80

// @f4 0x14223cc90
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_display::GraphicsPath>   as3_value.h:712
namespace f4m_14223cca0 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign_9(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_14223cca0

// @f4 0x14223ccb0
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject>   as3_value.h:712
namespace f4m_14223ccc0 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign_10(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_14223ccc0

// @f4 0x14223ccd0
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_display::Loader>   as3_value.h:712
namespace f4m_14223cce0 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign_11(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_14223cce0

// @f4 0x14223ccf0
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo>   as3_value.h:712
namespace f4m_14223cd00 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign_12(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_14223cd00

// @f4 0x14223cd10
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_display::MorphShape>   as3_value.h:712
namespace f4m_14223cd20 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign_13(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_14223cd20

// @f4 0x14223cd30
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_display::MovieClip>   as3_value.h:712
namespace f4m_14223cd40 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign_14(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_14223cd40

// @f4 0x14223cd50
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_display::Scene>   as3_value.h:712
namespace f4m_14223cd60 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign_15(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_14223cd60

// @f4 0x14223cd70
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_display::Shape>   as3_value.h:712
namespace f4m_14223cd80 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign_16(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_14223cd80

// @f4 0x14223cd90
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_display::SimpleButton>   as3_value.h:712
namespace f4m_14223cda0 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign_17(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_14223cda0

// @f4 0x14223cdb0
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_display::Sprite>   as3_value.h:712
namespace f4m_14223cdc0 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign_18(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_14223cdc0

// @f4 0x14223cdd0
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_display::Stage>   as3_value.h:712
namespace f4m_14223cde0 {
void AS3_Value_Pick(void*);

void* AS3_Value_op_assign_19(void* apArg1)
{
    AS3_Value_Pick(apArg1);
    return apArg1;
}
}   // namespace f4m_14223cde0

// @f4 0x14223d070
// Scaleform::GFx::AS3::VM::ConstructBuiltinObject<Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter>   as3_vm.h:2400
namespace f4m_14223d080 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// What a builtin construction reports back; large enough to come back through a hidden buffer.
class CheckResult
{
public:
    unsigned char Data[16];
};

// The AVM2 virtual machine: it builds the AS3 objects the script asks for.
class VM
{
public:
    CheckResult AS3_VM_ConstructBuiltinObject(void* a1, void* a2, int a3, void* a4);

private:
    CheckResult AS3_VM_constructBuiltinObject(void* a1, void* a2, int a3, void* a4);
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x14223d080
Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::VM::AS3_VM_ConstructBuiltinObject(void* a1, void* a2, int a3, void* a4)
{
    return AS3_VM_constructBuiltinObject(a1, a2, a3, a4);
}
}   // namespace f4m_14223d080

// @f4 0x14223d0a0
// Scaleform::GFx::AS3::VM::ConstructBuiltinObject<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray>   as3_vm.h:2400
namespace f4m_14223d0b0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// What a builtin construction reports back; large enough to come back through a hidden buffer.
class CheckResult
{
public:
    unsigned char Data[16];
};

// The AVM2 virtual machine: it builds the AS3 objects the script asks for.
class VM
{
public:
    CheckResult AS3_VM_ConstructBuiltinObject_2(void* a1, void* a2, int a3, void* a4);

private:
    CheckResult AS3_VM_constructBuiltinObject(void* a1, void* a2, int a3, void* a4);
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x14223d0b0
Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::VM::AS3_VM_ConstructBuiltinObject_2(void* a1, void* a2, int a3, void* a4)
{
    return AS3_VM_constructBuiltinObject(a1, a2, a3, a4);
}
}   // namespace f4m_14223d0b0

// @f4 0x14223d0d0
// Scaleform::GFx::AS3::VM::ConstructBuiltinObject<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle>   as3_vm.h:2400
namespace f4m_14223d0e0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// What a builtin construction reports back; large enough to come back through a hidden buffer.
class CheckResult
{
public:
    unsigned char Data[16];
};

// The AVM2 virtual machine: it builds the AS3 objects the script asks for.
class VM
{
public:
    CheckResult AS3_VM_ConstructBuiltinObject_3(void* a1, void* a2, int a3, void* a4);

private:
    CheckResult AS3_VM_constructBuiltinObject(void* a1, void* a2, int a3, void* a4);
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x14223d0e0
Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::VM::AS3_VM_ConstructBuiltinObject_3(void* a1, void* a2, int a3, void* a4)
{
    return AS3_VM_constructBuiltinObject(a1, a2, a3, a4);
}
}   // namespace f4m_14223d0e0

// @f4 0x14223d100
// Scaleform::GFx::AS3::VM::ConstructBuiltinObject<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double>   as3_vm.h:2400
namespace f4m_14223d110 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Object;
class Value;

template <class T>
class SPtr {
public:
    T* pObject;
};

class CheckResult {
public:
    bool Result;

    CheckResult(bool r) : Result(r) {}
};

namespace Instances {
namespace fl_vec {
class Vector_double;
}
}

class VM {
public:
    template <class T>
    CheckResult ConstructBuiltinObject(SPtr<T>& pobj, const char* gname, unsigned int argc, const Value* argv);

private:
    CheckResult constructBuiltinObject(SPtr<Object>& pobj, const char* gname, unsigned int argc, const Value* argv);
};

// src: PC_PDB_2019 0x14223d110
template <class T>
CheckResult VM::ConstructBuiltinObject(SPtr<T>& pobj, const char* gname, unsigned int argc, const Value* argv) {
    return constructBuiltinObject(reinterpret_cast<SPtr<Object>&>(pobj), gname, argc, argv);
}

template CheckResult VM::ConstructBuiltinObject<Instances::fl_vec::Vector_double>(
    SPtr<Instances::fl_vec::Vector_double>& pobj, const char* gname, unsigned int argc, const Value* argv);

}
}
}
}   // namespace f4m_14223d110

// @f4 0x14223d130
// Scaleform::GFx::AS3::VM::ConstructBuiltinObject<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint>   as3_vm.h:2400
namespace f4m_14223d140 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Object
{
};

class Value;

template <class T>
class SPtr
{
public:
    T* pObject;
};

class CheckResult
{
public:
    CheckResult(bool r);
    ~CheckResult()
    {
    }

private:
    bool Result;
};

namespace Instances
{
namespace fl_vec
{
class Vector_uint : public Object
{
};
}
}

class VM
{
public:
    template <class C>
    CheckResult ConstructBuiltinObject(SPtr<C>& pobj, const char* gname, unsigned int argc, const Value* argv);

private:
    CheckResult constructBuiltinObject(SPtr<Object>& pobj, const char* gname, unsigned int argc, const Value* argv);
};

// src: PC_PDB_2019 0x14223d140
template <class C>
CheckResult VM::ConstructBuiltinObject(SPtr<C>& pobj, const char* gname, unsigned int argc, const Value* argv)
{
    return constructBuiltinObject(reinterpret_cast<SPtr<Object>&>(pobj), gname, argc, argv);
}

template CheckResult VM::ConstructBuiltinObject<Instances::fl_vec::Vector_uint>(SPtr<Instances::fl_vec::Vector_uint>& pobj, const char* gname, unsigned int argc, const Value* argv);

}
}
}
}   // namespace f4m_14223d140

// @f4 0x14223d400
// Scaleform::GFx::AS3::Convert<Scaleform::GFx::AS3::Instances::fl_geom::Matrix *,Scaleform::GFx::AS3::Value>   as3_marshalling.h:1209
namespace f4m_14223d410 {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM { public: char pad00[0xa8]; bool HandleException; };
struct TypeInfo { char pad[1]; };
extern TypeInfo AS3_fl_geom_MatrixTI;

class Value
{
public:
    Value() throw() : Flags(0), Bonus(0) {}
    ~Value() throw()
    {
        if (IsRefCounted())
            Release();
    }
    enum KindType { kNamespace = 9 };
    KindType GetKind() const { return KindType(Flags & 0x1F); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            AS3_Value_ReleaseInternal();
    }
    void AS3_Value_ReleaseInternal() throw();

    unsigned long Flags;
    void* Bonus;
    void* object;
    void* extra;
private:
    void ReleaseWeakRef() throw();
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value) throw();
}

namespace Instances { namespace fl_geom { class Matrix; } }

template <class To, class From> void Convert(VM& vm, To& to, const From& from);

// src: PC_PDB_2019 0x14223d410
template <>
void Convert<Instances::fl_geom::Matrix*, Value>(VM& vm, Instances::fl_geom::Matrix*& to, const Value& from)
{
    Value r;
    Impl::CoerceInternal(vm, AS3_fl_geom_MatrixTI, r, from);
    to = (Instances::fl_geom::Matrix*)r.object;
}

}}}
}   // namespace f4m_14223d410

// @f4 0x14223d530
// Scaleform::GFx::AS3::Convert<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *,Scaleform::GFx::AS3::Value>   as3_marshalling.h:1209
namespace f4m_14223d540 {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM { public: char pad00[0xa8]; bool HandleException; };
struct TypeInfo { char pad[1]; };
extern TypeInfo AS3_fl_geom_RectangleTI;

class Value
{
public:
    Value() throw() : Flags(0), Bonus(0) {}
    ~Value() throw()
    {
        if (IsRefCounted())
            Release();
    }
    enum KindType { kNamespace = 9 };
    KindType GetKind() const { return KindType(Flags & 0x1F); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            AS3_Value_ReleaseInternal();
    }
    void AS3_Value_ReleaseInternal() throw();

    unsigned long Flags;
    void* Bonus;
    void* object;
    void* extra;
private:
    void ReleaseWeakRef() throw();
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value) throw();
}

namespace Instances { namespace fl_geom { class Rectangle; } }

template <class To, class From> void Convert(VM& vm, To& to, const From& from);

// src: PC_PDB_2019 0x14223d540
template <>
void Convert<Instances::fl_geom::Rectangle*, Value>(VM& vm, Instances::fl_geom::Rectangle*& to, const Value& from)
{
    Value r;
    Impl::CoerceInternal(vm, AS3_fl_geom_RectangleTI, r, from);
    to = (Instances::fl_geom::Rectangle*)r.object;
}

}}}
}   // namespace f4m_14223d540

// @f4 0x14223d710
// Scaleform::GFx::AS3::Convert<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double *,Scaleform::GFx::AS3::Value>   as3_marshalling.h:1209
namespace f4m_14223d720 {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM;
struct TypeInfo;
extern const TypeInfo AS3_fl_vec_Vector_doubleTI;

class Value;
void AS3_Value_ReleaseInternal(Value* v) throw();

class Value
{
public:
    enum { kKindMask = 0x1f, kWeakBit = 0x200 };

    Value() : Flags(0) { Bonus.pWeak = 0; }
    ~Value() throw()
    {
        if (GetKind() > 9)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                AS3_Value_ReleaseInternal(this);
        }
    }

    int GetKind() const { return Flags & kKindMask; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }

private:
    void ReleaseWeakRef() throw();

public:

    unsigned long Flags;
    union { void* pWeak; unsigned long long raw; } Bonus;
    void* pObject;
    void* extra;
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value) throw();
}

namespace Instances { namespace fl_vec { class Vector_double; } }

// src: PC_PDB_2019 0x14223d720
template <class T, class F>
void Convert(VM& vm, T& to, const F& from);

template <>
void Convert<Instances::fl_vec::Vector_double*, Value>(VM& vm, Instances::fl_vec::Vector_double*& to, const Value& from)
{
    Value v;
    Impl::CoerceInternal(vm, AS3_fl_vec_Vector_doubleTI, v, from);
    to = static_cast<Instances::fl_vec::Vector_double*>(v.pObject);
}

}}}
}   // namespace f4m_14223d720

// @f4 0x14223d890
// Scaleform::GFx::AS3::ConvertUnsafe<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_accessibility::AccessibilityProperties> >   as3_marshalling.h:1201
namespace f4m_14223d8a0 {
extern void AS3_Value_AssignUnsafe(uint64_t, uint64_t);
extern void AS3_RefCountBaseGC_ReleaseInternal(uint64_t);

void GFx_AS3_ConvertUnsafe(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  AS3_Value_AssignUnsafe((uint64_t)(argument1), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  AS3_RefCountBaseGC_ReleaseInternal((uint64_t)(value1));
  return;
}
}   // namespace f4m_14223d8a0

// @f4 0x14223d8e0
// Scaleform::GFx::AS3::ConvertUnsafe<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_system::ApplicationDomain> >   as3_marshalling.h:1201
namespace f4m_14223d8f0 {
extern void AS3_Value_AssignUnsafe(uint64_t, uint64_t);
extern void AS3_RefCountBaseGC_ReleaseInternal(uint64_t);

void GFx_AS3_ConvertUnsafe_2(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  AS3_Value_AssignUnsafe((uint64_t)(argument1), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  AS3_RefCountBaseGC_ReleaseInternal((uint64_t)(value1));
  return;
}
}   // namespace f4m_14223d8f0

// @f4 0x14223d930
// Scaleform::GFx::AS3::ConvertUnsafe<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::BitmapData> >   as3_marshalling.h:1201
namespace f4m_14223d940 {
extern void AS3_Value_AssignUnsafe(uint64_t, uint64_t);
extern void AS3_RefCountBaseGC_ReleaseInternal(uint64_t);

void GFx_AS3_ConvertUnsafe_3(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  AS3_Value_AssignUnsafe((uint64_t)(argument1), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  AS3_RefCountBaseGC_ReleaseInternal((uint64_t)(value1));
  return;
}
}   // namespace f4m_14223d940

// @f4 0x14223d980
// Scaleform::GFx::AS3::ConvertUnsafe<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray> >   as3_marshalling.h:1201
namespace f4m_14223d990 {
extern void AS3_Value_AssignUnsafe(uint64_t, uint64_t);
extern void AS3_RefCountBaseGC_ReleaseInternal(uint64_t);

void GFx_AS3_ConvertUnsafe_4(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  AS3_Value_AssignUnsafe((uint64_t)(argument1), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  AS3_RefCountBaseGC_ReleaseInternal((uint64_t)(value1));
  return;
}
}   // namespace f4m_14223d990

// @f4 0x14223d9d0
// Scaleform::GFx::AS3::ConvertUnsafe<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject> >   as3_marshalling.h:1201
namespace f4m_14223d9e0 {
extern void AS3_Value_AssignUnsafe(uint64_t, uint64_t);
extern void AS3_RefCountBaseGC_ReleaseInternal(uint64_t);

void GFx_AS3_ConvertUnsafe_5(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  AS3_Value_AssignUnsafe((uint64_t)(argument1), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  AS3_RefCountBaseGC_ReleaseInternal((uint64_t)(value1));
  return;
}
}   // namespace f4m_14223d9e0

// @f4 0x14223da20
// Scaleform::GFx::AS3::ConvertUnsafe<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer> >   as3_marshalling.h:1201
namespace f4m_14223da30 {
extern void AS3_Value_AssignUnsafe(uint64_t, uint64_t);
extern void AS3_RefCountBaseGC_ReleaseInternal(uint64_t);

void GFx_AS3_ConvertUnsafe_6(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  AS3_Value_AssignUnsafe((uint64_t)(argument1), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  AS3_RefCountBaseGC_ReleaseInternal((uint64_t)(value1));
  return;
}
}   // namespace f4m_14223da30

// @f4 0x14223da70
// Scaleform::GFx::AS3::ConvertUnsafe<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher> >   as3_marshalling.h:1201
namespace f4m_14223da80 {
extern void AS3_Value_AssignUnsafe(uint64_t, uint64_t);
extern void AS3_RefCountBaseGC_ReleaseInternal(uint64_t);

void GFx_AS3_ConvertUnsafe_7(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  AS3_Value_AssignUnsafe((uint64_t)(argument1), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  AS3_RefCountBaseGC_ReleaseInternal((uint64_t)(value1));
  return;
}
}   // namespace f4m_14223da80

// @f4 0x14223dac0
// Scaleform::GFx::AS3::ConvertUnsafe<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Graphics> >   as3_marshalling.h:1201
namespace f4m_14223dad0 {
extern void AS3_Value_AssignUnsafe(uint64_t, uint64_t);
extern void AS3_RefCountBaseGC_ReleaseInternal(uint64_t);

void GFx_AS3_ConvertUnsafe_8(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  AS3_Value_AssignUnsafe((uint64_t)(argument1), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  AS3_RefCountBaseGC_ReleaseInternal((uint64_t)(value1));
  return;
}
}   // namespace f4m_14223dad0

// @f4 0x14223db10
// Scaleform::GFx::AS3::ConvertUnsafe<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Loader> >   as3_marshalling.h:1201
namespace f4m_14223db20 {
extern void AS3_Value_AssignUnsafe(uint64_t, uint64_t);
extern void AS3_RefCountBaseGC_ReleaseInternal(uint64_t);

void GFx_AS3_ConvertUnsafe_9(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  AS3_Value_AssignUnsafe((uint64_t)(argument1), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  AS3_RefCountBaseGC_ReleaseInternal((uint64_t)(value1));
  return;
}
}   // namespace f4m_14223db20

// @f4 0x14223db60
// Scaleform::GFx::AS3::ConvertUnsafe<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo> >   as3_marshalling.h:1201
namespace f4m_14223db70 {
extern void AS3_Value_AssignUnsafe(uint64_t, uint64_t);
extern void AS3_RefCountBaseGC_ReleaseInternal(uint64_t);

void GFx_AS3_ConvertUnsafe_10(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  AS3_Value_AssignUnsafe((uint64_t)(argument1), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  AS3_RefCountBaseGC_ReleaseInternal((uint64_t)(value1));
  return;
}
}   // namespace f4m_14223db70

// @f4 0x14223dbb0
// Scaleform::GFx::AS3::ConvertUnsafe<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Point> >   as3_marshalling.h:1201
namespace f4m_14223dbc0 {
extern void AS3_Value_AssignUnsafe(uint64_t, uint64_t);
extern void AS3_RefCountBaseGC_ReleaseInternal(uint64_t);

void GFx_AS3_ConvertUnsafe_11(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  AS3_Value_AssignUnsafe((uint64_t)(argument1), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  AS3_RefCountBaseGC_ReleaseInternal((uint64_t)(value1));
  return;
}
}   // namespace f4m_14223dbc0

// @f4 0x14223dc00
// Scaleform::GFx::AS3::ConvertUnsafe<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle> >   as3_marshalling.h:1201
namespace f4m_14223dc10 {
extern void AS3_Value_AssignUnsafe(uint64_t, uint64_t);
extern void AS3_RefCountBaseGC_ReleaseInternal(uint64_t);

void GFx_AS3_ConvertUnsafe_12(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  AS3_Value_AssignUnsafe((uint64_t)(argument1), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  AS3_RefCountBaseGC_ReleaseInternal((uint64_t)(value1));
  return;
}
}   // namespace f4m_14223dc10

// @f4 0x14223dc50
// Scaleform::GFx::AS3::ConvertUnsafe<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Scene> >   as3_marshalling.h:1201
namespace f4m_14223dc60 {
extern void AS3_Value_AssignUnsafe(uint64_t, uint64_t);
extern void AS3_RefCountBaseGC_ReleaseInternal(uint64_t);

void GFx_AS3_ConvertUnsafe_13(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  AS3_Value_AssignUnsafe((uint64_t)(argument1), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  AS3_RefCountBaseGC_ReleaseInternal((uint64_t)(value1));
  return;
}
}   // namespace f4m_14223dc60

// @f4 0x14223dca0
// Scaleform::GFx::AS3::ConvertUnsafe<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_media::SoundTransform> >   as3_marshalling.h:1201
namespace f4m_14223dcb0 {
extern void AS3_Value_AssignUnsafe(uint64_t, uint64_t);
extern void AS3_RefCountBaseGC_ReleaseInternal(uint64_t);

void GFx_AS3_ConvertUnsafe_14(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  AS3_Value_AssignUnsafe((uint64_t)(argument1), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  AS3_RefCountBaseGC_ReleaseInternal((uint64_t)(value1));
  return;
}
}   // namespace f4m_14223dcb0

// @f4 0x14223dcf0
// Scaleform::GFx::AS3::ConvertUnsafe<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Sprite> >   as3_marshalling.h:1201
namespace f4m_14223dd00 {
extern void AS3_Value_AssignUnsafe(uint64_t, uint64_t);
extern void AS3_RefCountBaseGC_ReleaseInternal(uint64_t);

void GFx_AS3_ConvertUnsafe_15(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  AS3_Value_AssignUnsafe((uint64_t)(argument1), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  AS3_RefCountBaseGC_ReleaseInternal((uint64_t)(value1));
  return;
}
}   // namespace f4m_14223dd00

// @f4 0x14223dd40
// Scaleform::GFx::AS3::ConvertUnsafe<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Stage> >   as3_marshalling.h:1201
namespace f4m_14223dd50 {
extern void AS3_Value_AssignUnsafe(uint64_t, uint64_t);
extern void AS3_RefCountBaseGC_ReleaseInternal(uint64_t);

void GFx_AS3_ConvertUnsafe_16(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  AS3_Value_AssignUnsafe((uint64_t)(argument1), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  AS3_RefCountBaseGC_ReleaseInternal((uint64_t)(value1));
  return;
}
}   // namespace f4m_14223dd50

// @f4 0x14223dd90
// Scaleform::GFx::AS3::ConvertUnsafe<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot> >   as3_marshalling.h:1201
namespace f4m_14223dda0 {
extern void AS3_Value_AssignUnsafe(uint64_t, uint64_t);
extern void AS3_RefCountBaseGC_ReleaseInternal(uint64_t);

void GFx_AS3_ConvertUnsafe_17(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  AS3_Value_AssignUnsafe((uint64_t)(argument1), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  AS3_RefCountBaseGC_ReleaseInternal((uint64_t)(value1));
  return;
}
}   // namespace f4m_14223dda0

// @f4 0x14223dde0
// Scaleform::GFx::AS3::ConvertUnsafe<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Transform> >   as3_marshalling.h:1201
namespace f4m_14223ddf0 {
extern void AS3_Value_AssignUnsafe(uint64_t, uint64_t);
extern void AS3_RefCountBaseGC_ReleaseInternal(uint64_t);

void GFx_AS3_ConvertUnsafe_18(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  AS3_Value_AssignUnsafe((uint64_t)(argument1), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  AS3_RefCountBaseGC_ReleaseInternal((uint64_t)(value1));
  return;
}
}   // namespace f4m_14223ddf0

// @f4 0x14223de30
// Scaleform::GFx::AS3::ConvertUnsafe<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D> >   as3_marshalling.h:1201
namespace f4m_14223de40 {
extern void AS3_Value_AssignUnsafe(uint64_t, uint64_t);
extern void AS3_RefCountBaseGC_ReleaseInternal(uint64_t);

void GFx_AS3_ConvertUnsafe_19(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  AS3_Value_AssignUnsafe((uint64_t)(argument1), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  AS3_RefCountBaseGC_ReleaseInternal((uint64_t)(value1));
  return;
}
}   // namespace f4m_14223de40

// @f4 0x14223de80
// Scaleform::GFx::AS3::ConvertUnsafe<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint> >   as3_marshalling.h:1201
namespace f4m_14223de90 {
extern void AS3_Value_AssignUnsafe(uint64_t, uint64_t);
extern void AS3_RefCountBaseGC_ReleaseInternal(uint64_t);

void GFx_AS3_ConvertUnsafe_20(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  AS3_Value_AssignUnsafe((uint64_t)(argument1), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  AS3_RefCountBaseGC_ReleaseInternal((uint64_t)(value1));
  return;
}
}   // namespace f4m_14223de90

// @f4 0x14223e360
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_display::BitmapData,20,2,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_14223e370 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_display { 
class BitmapData
{
};
}}

// src: PC_PDB_2019 0x14223e370
template <>
Value Impl::GetMethodDefArg<Instances::fl_display::BitmapData, 20, 2, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace f4m_14223e370

// @f4 0x14223e730
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,20,0,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_14223e740 {
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			class StringManager;
			namespace Instances { namespace fl_display { class DisplayObject; } }

			class Value
			{
			public:
				Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
				{
					uint32_t f = other.Flags;
					if (static_cast<int32_t>(f & 0x1F) > 9) {
						if (other.IsWeakRef())
							other.AddRefWeakRef();
						else
							other.AddRefInternal();
					}
				}

				static const Value& GetUndefined();

				int8_t GetKind() const { return static_cast<int8_t>(Flags & 0x1F); }
				static bool IsRefCounted(int8_t kind) { return kind > 9; }
				bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

				struct VU { void* first; void* second; };

				uint32_t Flags;  // 00
				void* Bonus;     // 08
				VU value;        // 10

			private:
				void AddRefWeakRef() const;
				void AddRefInternal() const;
			};

			namespace Impl
			{
				template <class T, size_t N, size_t M, class R> Value GetMethodDefArg(StringManager& sm);

				// src: PC_PDB_2019 0x14223e740
				template <>
				Value GetMethodDefArg<Instances::fl_display::DisplayObject, 20, 0, const Value&>(StringManager&)
				{
					return Value::GetUndefined();
				}
			}
		}
	}
}
}   // namespace f4m_14223e740

// @f4 0x14223e8a0
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,56,0,Scaleform::GFx::AS3::Instances::fl_geom::Point *>   as3_marshalling.h:195
namespace f4m_1425ac910 {
// Returns zero.
int AS3_Impl_GetMethodDefArg_5() { return 0; }
}   // namespace f4m_1425ac910

// @f4 0x14223e8b0
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,57,0,Scaleform::GFx::AS3::Instances::fl_geom::Point *>   as3_marshalling.h:195
namespace f4m_1425ac920 {
// Returns zero.
int AS3_Impl_GetMethodDefArg_6() { return 0; }
}   // namespace f4m_1425ac920

// @f4 0x14223ee30
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject,1,0,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_14223ee40 {
namespace Scaleform {
namespace GFx { namespace AS3 {
class Value {
public:
    enum KindType { kUndefined, kBoolean, kInt, kUInt, kNumber, kString, kVTableInd, kInstanceTraits, kClassTraits, kFunction, kObject };
    struct HashFunctor {};
    union VU { struct { void* _1; void* _2; } VS; };
    Value(const Value& v) : Flags(v.Flags), Bonus(v.Bonus), value(v.value) {
        if (v.IsRefCounted())
            v.AddRef();
    }
    static const Value& GetNull();
    static const Value& GetUndefined();
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsRefCounted() const { return GetKind() > kFunction; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
private:
    void AddRef() const {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }
    void AddRefWeakRef() const;
    void AddRefInternal() const;
public:
    uint32_t Flags;
    void* Bonus;
    VU value;
};
}}
namespace GFx { namespace AS3 {
class StringManager;
namespace Instances { namespace fl_display { class InteractiveObject; } }
namespace Impl {
template <class T, unsigned N, unsigned M, class R> Value GetMethodDefArg(StringManager& sm);
}
}}
}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x14223ee40
template <>
Value Impl::GetMethodDefArg<Instances::fl_display::InteractiveObject, 1, 0, const Value&>(StringManager&) {
    return Value::GetUndefined();
}
}   // namespace f4m_14223ee40

// @f4 0x14223eea0
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject,5,0,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_14223eeb0 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_display { 
class InteractiveObject
{
};
}}

// src: PC_PDB_2019 0x14223eeb0
template <>
Value Impl::GetMethodDefArg<Instances::fl_display::InteractiveObject, 5, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace f4m_14223eeb0

// @f4 0x14223ef80
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Classes::fl_display::LoaderInfo,0,0,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_14223ef90 {
namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    Value(const Value& src);
    static const Value& GetUndefined();

    bool IsWeakRef() const { return (Flags >> 9) & 1; }

    uint32_t Flags;     // 0x00
    uint32_t pad04;
    uint64_t v1;        // 0x08
    uint64_t v2;        // 0x10
    uint64_t v3;        // 0x18

private:
    void AddRefInternal() const;
    void AddRefWeakRef() const;
    void AddRef() const
    {
        if ((int)(Flags & 0x1f) > 9)
        {
            if (IsWeakRef())
                AddRefWeakRef();
            else
                AddRefInternal();
        }
    }
};

inline Value::Value(const Value& src)
    : Flags(src.Flags), v1(src.v1), v2(src.v2), v3(src.v3)
{
    src.AddRef();
}

namespace Classes { namespace fl_display { class LoaderInfo; } }

namespace Impl {

// src: PC_PDB_2019 0x14223ef90
template <class T, int Ind, int N, class Arg>
Value GetMethodDefArg(StringManager& sm);

template <>
Value GetMethodDefArg<Classes::fl_display::LoaderInfo, 0, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}

}}}
}   // namespace f4m_14223ef90

// @f4 0x14223efe0
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo,7,0,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_14223eff0 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_display { 
class LoaderInfo
{
};
}}

// src: PC_PDB_2019 0x14223eff0
template <>
Value Impl::GetMethodDefArg<Instances::fl_display::LoaderInfo, 7, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace f4m_14223eff0

// @f4 0x14223f040
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo,17,0,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_14223f050 {
namespace Scaleform {
namespace GFx { namespace AS3 {
class Value {
public:
    enum KindType { kUndefined, kBoolean, kInt, kUInt, kNumber, kString, kVTableInd, kInstanceTraits, kClassTraits, kFunction, kObject };
    struct HashFunctor {};
    union VU { struct { void* _1; void* _2; } VS; };
    Value(const Value& v) : Flags(v.Flags), Bonus(v.Bonus), value(v.value) {
        if (v.IsRefCounted())
            v.AddRef();
    }
    static const Value& GetNull();
    static const Value& GetUndefined();
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsRefCounted() const { return GetKind() > kFunction; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
private:
    void AddRef() const {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }
    void AddRefWeakRef() const;
    void AddRefInternal() const;
public:
    uint32_t Flags;
    void* Bonus;
    VU value;
};
}}
namespace GFx { namespace AS3 {
class StringManager;
namespace Instances { namespace fl_display { class LoaderInfo; } }
namespace Impl {
template <class T, unsigned N, unsigned M, class R> Value GetMethodDefArg(StringManager& sm);
}
}}
}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x14223f050
template <>
Value Impl::GetMethodDefArg<Instances::fl_display::LoaderInfo, 17, 0, const Value&>(StringManager&) {
    return Value::GetUndefined();
}
}   // namespace f4m_14223f050

// @f4 0x14223f120
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_display::MovieClip,13,0,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_14223f130 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_display { 
class MovieClip
{
};
}}

// src: PC_PDB_2019 0x14223f130
template <>
Value Impl::GetMethodDefArg<Instances::fl_display::MovieClip, 13, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace f4m_14223f130

// @f4 0x14223f1e0
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_display::MovieClip,14,0,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_14223f1f0 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_display { 
class MovieClip
{
};
}}

// src: PC_PDB_2019 0x14223f1f0
template <>
Value Impl::GetMethodDefArg<Instances::fl_display::MovieClip, 14, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace f4m_14223f1f0

// @f4 0x14223f4a0
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_display::Stage,40,1,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_14223f4b0 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_display { 
class Stage
{
};
}}

// src: PC_PDB_2019 0x14223f4b0
template <>
Value Impl::GetMethodDefArg<Instances::fl_display::Stage, 40, 1, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace f4m_14223f4b0

// @f4 0x14223f5c0
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_display::Stage,47,1,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_14223f5d0 {
namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    Value(const Value& src);
    static const Value& GetUndefined();

    bool IsWeakRef() const { return (Flags >> 9) & 1; }

    uint32_t Flags;     // 0x00
    uint32_t pad04;
    uint64_t v1;        // 0x08
    uint64_t v2;        // 0x10
    uint64_t v3;        // 0x18

private:
    void AddRefInternal() const;
    void AddRefWeakRef() const;
    void AddRef() const
    {
        if ((int)(Flags & 0x1f) > 9)
        {
            if (IsWeakRef())
                AddRefWeakRef();
            else
                AddRefInternal();
        }
    }
};

inline Value::Value(const Value& src)
    : Flags(src.Flags), v1(src.v1), v2(src.v2), v3(src.v3)
{
    src.AddRef();
}

namespace Instances { namespace fl_display { class Stage; } }

namespace Impl {

// src: PC_PDB_2019 0x14223f5d0
template <class T, int Ind, int N, class Arg>
Value GetMethodDefArg(StringManager& sm);

template <>
Value GetMethodDefArg<Instances::fl_display::Stage, 47, 1, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}

}}}
}   // namespace f4m_14223f5d0

// @f4 0x14223f7f0
// Scaleform::Alg::LowerBoundSliced<Scaleform::GFx::AS3::Instances::fl_display::MovieClip::FrameScript::Descr *,Scaleform::GFx::AS3::Instances::fl_display::MovieClip::FrameScript::Descr,bool (__cdecl*)(S   sf_alg.h:515
namespace f4m_14223f800 {
// src: reasoned 0x14223f800
struct Descr_x { char pad[40]; };
struct DescrArray_x { Descr_x* data; };
typedef bool (*Less_x)(const Descr_x&, const void*);
unsigned __int64 Scaleform_Alg_LowerBoundSliced(DescrArray_x* arr, unsigned __int64 start, unsigned __int64 end, const void* val, Less_x less) {
    __int64 len = end - start;
    while (len > 0) {
        __int64 half = len >> 1;
        unsigned __int64 mid = start + half;
        if (less(arr->data[mid], val)) {
            start = mid + 1;
            len = len - half - 1;
        } else {
            len = half;
        }
    }
    return start;
}
}   // namespace f4m_14223f800

// @f4 0x14223f890
// Scaleform::Alg::LowerBoundSliced<Scaleform::GFx::AS3::Instances::fl_display::MovieClip::FrameScript::Descr const *,Scaleform::GFx::AS3::Instances::fl_display::MovieClip::FrameScript::Descr,bool (__cde   sf_alg.h:515
namespace f4m_14223f8a0 {
// src: PC_PDB_2019 0x14223f8a0 (Scaleform::Alg::LowerBoundSliced<const Descr*, Descr, bool (*)(const Descr&, const Descr&)>,
// Scaleform/GFx/AS3/Obj/Display/AS3_Obj_Display_All.cpp): binary search for the first frame script not less than val.

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

    namespace GFx
    {
        namespace AS3
        {
            // src: PC_PDB_2019 (Scaleform::GFx::AS3::Value, 32 bytes)
            class Value
            {
            public:
                unsigned int Flags;     // 00
                unsigned int Bonus;     // 04
                void* VS1;              // 08
                void* VS2;              // 10
                void* VS3;              // 18
            };

            namespace Instances
            {
                namespace fl_display
                {
                    class MovieClip
                    {
                    public:
                        class FrameScript
                        {
                        public:
                            // src: PC_PDB_2019 (MovieClip::FrameScript::Descr)
                            struct Descr
                            {
                                Value Method;          // 00
                                unsigned int Frame;    // 20
                            };
                        };
                    };
                }
            }
        }
    }

    namespace Alg
    {
        // src: Scaleform SDK (Alg::LowerBoundSliced)
        template <class Array, class Value, class Less>
        UPInt LowerBoundSliced(const Array& arr, UPInt start, UPInt end, const Value& val, Less less)
        {
            SPInt first = (SPInt)start;
            SPInt len = (SPInt)(end - start);
            SPInt half;
            SPInt middle;
            while (len > 0) {
                half = len >> 1;
                middle = first + half;
                if (less(arr[middle], val)) {
                    first = middle + 1;
                    len = len - half - 1;
                } else {
                    len = half;
                }
            }
            return (UPInt)first;
        }
    }
}

typedef Scaleform::GFx::AS3::Instances::fl_display::MovieClip::FrameScript::Descr FrameScriptDescr;

template Scaleform::UPInt Scaleform::Alg::LowerBoundSliced<const FrameScriptDescr*, FrameScriptDescr,
    bool (*)(const FrameScriptDescr&, const FrameScriptDescr&)>(const FrameScriptDescr* const& arr, Scaleform::UPInt start,
    Scaleform::UPInt end, const FrameScriptDescr& val, bool (*less)(const FrameScriptDescr&, const FrameScriptDescr&));
}   // namespace f4m_14223f8a0

// @f4 0x14223f930
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::AVM1Movie>   as3_value.h:675
namespace f4m_14223f940 {
// src: PC_PDB_2019 0x14223f940
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::BitmapData>

namespace Scaleform {

template <class T>
class Pickable
{
public:
    T* GetPtr() const
    {
        return pV;
    }

private:
    T* pV;
};

namespace GFx { namespace AS3 {

class Object
{
};

class Value
{
public:
    void Pick(Object* p);

    template <class T>
    void Pick(Pickable<T> v);
};

namespace Instances { namespace fl_display {

class BitmapData : public Object
{
};

} } // namespace Instances::fl_display

} } // namespace GFx::AS3

template <>
void GFx::AS3::Value::Pick<GFx::AS3::Instances::fl_display::BitmapData>(
    Pickable<GFx::AS3::Instances::fl_display::BitmapData> v)
{
    Pick(v.GetPtr());
}

} // namespace Scaleform
}   // namespace f4m_14223f940

// @f4 0x14223f940
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::Bitmap>   as3_value.h:675
namespace f4m_14223f950 {
// src: PC_PDB_2019 0x14223f950
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::Bitmap>

namespace Scaleform {

template <class T>
class Pickable
{
public:
    T* GetPtr() const
    {
        return pV;
    }

private:
    T* pV;
};

namespace GFx { namespace AS3 {

class Object
{
};

class Value
{
public:
    void Pick(Object* p);

    template <class T>
    void Pick(Pickable<T> v);
};

namespace Instances { namespace fl_display {

class Bitmap : public Object
{
};

} } // namespace Instances::fl_display

} } // namespace GFx::AS3

template <>
void GFx::AS3::Value::Pick<GFx::AS3::Instances::fl_display::Bitmap>(
    Pickable<GFx::AS3::Instances::fl_display::Bitmap> v)
{
    Pick(v.GetPtr());
}

} // namespace Scaleform
}   // namespace f4m_14223f950

// @f4 0x14223f950
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::BitmapData>   as3_value.h:675
namespace f4m_14223f960 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Object
{
};

class Value
{
public:
    void Pick(Object* apObject);
};

}
}
}

struct ScaleformPickable
{
    Scaleform::GFx::AS3::Object* pV;
};

// src: PC_PDB_2019 0x14223f960
void AS3_Value_Pick_2(Scaleform::GFx::AS3::Value* apThis, ScaleformPickable aValue)
{
    apThis->Pick(aValue.pV);
}
}   // namespace f4m_14223f960

// @f4 0x14223f960
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject>   as3_value.h:675
namespace f4m_14223f970 {
namespace Scaleform
{

template <class T>
class Pickable
{
public:
    T* GetPtr() const
    {
        return pV;
    }

private:
    T* pV;
};

namespace GFx
{
namespace AS3
{

class Object
{
};

namespace Instances
{
namespace fl_display
{
class DisplayObject : public Object
{
};
}
}

class Value
{
public:
    void Pick(Object* v);

    template <class T>
    void Pick(Pickable<T> v);
};

// src: PC_PDB_2019 0x14223f970
template <class T>
void Value::Pick(Pickable<T> v)
{
    Pick(v.GetPtr());
}

template void Value::Pick<Instances::fl_display::DisplayObject>(Pickable<Instances::fl_display::DisplayObject>);

}
}
}
}   // namespace f4m_14223f970

// @f4 0x14223f970
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer>   as3_value.h:675
namespace f4m_14223f980 {
// src: PC_PDB_2019 0x14223f980
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::Graphics>

namespace Scaleform {

template <class T>
class Pickable
{
public:
    T* GetPtr() const
    {
        return pV;
    }

private:
    T* pV;
};

namespace GFx { namespace AS3 {

class Object
{
};

class Value
{
public:
    void Pick(Object* p);

    template <class T>
    void Pick(Pickable<T> v);
};

namespace Instances { namespace fl_display {

class Graphics : public Object
{
};

} } // namespace Instances::fl_display

} } // namespace GFx::AS3

template <>
void GFx::AS3::Value::Pick<GFx::AS3::Instances::fl_display::Graphics>(
    Pickable<GFx::AS3::Instances::fl_display::Graphics> v)
{
    Pick(v.GetPtr());
}

} // namespace Scaleform
}   // namespace f4m_14223f980

// @f4 0x14223f980
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::FrameLabel>   as3_value.h:675
namespace f4m_14223f990 {
namespace Scaleform
{

template <class T>
class Pickable
{
public:
    T* GetPtr() const
    {
        return pV;
    }

private:
    T* pV;
};

namespace GFx
{
namespace AS3
{

class Object
{
};

namespace Instances
{
namespace fl_display
{
class FrameLabel : public Object
{
};
}
}

class Value
{
public:
    void Pick(Object* v);

    template <class T>
    void Pick(Pickable<T> v);
};

// src: PC_PDB_2019 0x14223f990
template <class T>
void Value::Pick(Pickable<T> v)
{
    Pick(v.GetPtr());
}

template void Value::Pick<Instances::fl_display::FrameLabel>(Pickable<Instances::fl_display::FrameLabel>);

}
}
}
}   // namespace f4m_14223f990

// @f4 0x14223f990
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::Graphics>   as3_value.h:675
namespace f4m_14223f9a0 {
// src: PC_PDB_2019 0x14223f9a0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject>

namespace Scaleform {

template <class T>
class Pickable
{
public:
    T* GetPtr() const
    {
        return pV;
    }

private:
    T* pV;
};

namespace GFx { namespace AS3 {

class Object
{
};

class Value
{
public:
    void Pick(Object* p);

    template <class T>
    void Pick(Pickable<T> v);
};

namespace Instances { namespace fl_display {

class InteractiveObject : public Object
{
};

} } // namespace Instances::fl_display

} } // namespace GFx::AS3

template <>
void GFx::AS3::Value::Pick<GFx::AS3::Instances::fl_display::InteractiveObject>(
    Pickable<GFx::AS3::Instances::fl_display::InteractiveObject> v)
{
    Pick(v.GetPtr());
}

} // namespace Scaleform
}   // namespace f4m_14223f9a0

// @f4 0x14223f9a0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::GraphicsPath>   as3_value.h:675
namespace f4m_14223f9b0 {
// src: PC_PDB_2019 0x14223f9b0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::GraphicsPath>
// Forwards a pickable AS3 instance to the generic Pick.

namespace Scaleform
{

// A pointer wrapper the AS3 instance types are passed in.
template <class T>
class Pickable
{
public:
	Pickable(T* a_ptr) : m_ptr(a_ptr) {}

	T* m_ptr;
};

namespace GFx
{
namespace AS3
{

class Object
{
};

namespace Instances
{
namespace fl_display
{

class GraphicsPath : public Object
{
};

}   // namespace fl_display
}   // namespace Instances

class Value
{
public:
	template <class T>
	void Pick(Pickable<T> v)
	{
		Pick(static_cast<Object*>(v.m_ptr));
	}

	void Pick(Object* p);
};

}   // namespace AS3
}   // namespace GFx
}   // namespace Scaleform

template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::GraphicsPath>(Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_display::GraphicsPath>);
}   // namespace f4m_14223f9b0

// @f4 0x14223f9b0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject>   as3_value.h:675
namespace f4m_14223f9c0 {
namespace Scaleform
{
    template<class T>
    class Pickable
    {
    public:
        T* GetPtr() const { return pV; }

        T* pV;
    };

    namespace GFx { namespace AS3
    {
        class Object
        {
        public:
            virtual ~Object();
        };

        namespace Instances { namespace fl_display
        {
            class LoaderInfo : public Object
            {
            };
        } }

        class Value
        {
        public:
            struct Extra
            {
                void* pWeakProxy;
            };

            struct VU
            {
                void* VS1;
                void* VS2;
            };

            void Pick(Object* v);

            // src: PC_PDB_2019 0x14223f9c0
            template<typename T>
            void Pick(Pickable<T> v)
            {
                Pick(v.GetPtr());
            }

            unsigned long Flags;
            Extra         Bonus;
            VU            value;
        };

        template void Value::Pick<Instances::fl_display::LoaderInfo>(Pickable<Instances::fl_display::LoaderInfo> v);
    } }
}
}   // namespace f4m_14223f9c0

// @f4 0x14223f9c0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::Loader>   as3_value.h:675
namespace f4m_14223f9d0 {
// src: PC_PDB_2019 0x14223f9d0

namespace Scaleform
{
    // A pointer to a reference-counted object that is being picked out of a value.
    template <class T>
    class Pickable
    {
    public:
        T* pV;
    };

    namespace GFx
    {
        namespace AS3
        {
            class Object
            {
            };

            namespace Instances
            {
                namespace fl_display
                {
                    class Loader : public Object
                    {
                    };
                }
            }

            class Value
            {
            public:
                void Pick(Object* p);

                template <class T>
                void Pick(Pickable<T> v);
            };

            // src: PC_PDB_2019 0x14223f9d0
            template <class T>
            void Value::Pick(Pickable<T> v)
            {
                Pick(v.pV);
            }

            template void Value::Pick<Instances::fl_display::Loader>(Pickable<Instances::fl_display::Loader> v);
        }
    }
}
}   // namespace f4m_14223f9d0

// @f4 0x14223f9d0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo>   as3_value.h:675
namespace f4m_14223f9e0 {
// src: PC_PDB_2019 0x14223f9e0

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Object
{
};

// A by-value wrapper that hands a wrapped instance over to a value.
template <typename T>
class Pickable
{
public:
    T* pV;  // 0x00
};

class Value
{
public:
    template <typename T>
    void Pick(Pickable<T> v)
    {
        Pick(v.pV);
    }

    void Pick(Object* pObject);

    unsigned long Flags;  // 0x00
};

namespace Instances
{
namespace fl_display
{

class MovieClip : public Object
{
};

}  // namespace fl_display
}  // namespace Instances

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::MovieClip>(
    Scaleform::GFx::AS3::Pickable<Scaleform::GFx::AS3::Instances::fl_display::MovieClip>);
}   // namespace f4m_14223f9e0

// @f4 0x14223f9e0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::MorphShape>   as3_value.h:675
namespace f4m_14223f9f0 {
namespace Scaleform
{
// Smart pointer the script values take by value.
template <class T>
class Pickable
{
public:
    T* pV;   // 0x00
};

namespace GFx
{
namespace AS3
{
class Object
{
};

class Value
{
public:
    void Pick(Object* p);

    template <class T>
    void Pick(Pickable<T> p);
};

namespace Instances
{
    namespace fl_display
    {
        class MorphShape : public Object
        {
        };
    }
}

template <class T>
void Value::Pick(Pickable<T> p)
{
    Pick(p.pV);
}

// src: PC_PDB_2019 0x14223f9f0
template void Value::Pick<Instances::fl_display::MorphShape>(Pickable<Instances::fl_display::MorphShape> p);
}
}
}
}   // namespace f4m_14223f9f0

// @f4 0x14223f9f0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::MovieClip>   as3_value.h:675
namespace f4m_14223fa00 {
// src: PC_PDB_2019 0x14223fa00
//
// Scaleform::GFx::AS3::Value::Pick<fl_display::Shape>: a pickable instance is
// forwarded to the Object* overload, which is where the value is stored.

namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			class Object
			{
			};

			// A reference to an instance of one known AS3 class.
			template <class T>
			class Pickable
			{
			public:
				T* m_pObject;
			};

			class Value
			{
			public:
				void Pick(Object* a_pObject);

				template <class T>
				void Pick(Pickable<T> a_value);
			};

			namespace Instances
			{
				namespace fl_display
				{
					class Shape : public Object
					{
					};
				}
			}

			template <class T>
			void Value::Pick(Pickable<T> a_value)
			{
				Pick(a_value.m_pObject);
			}
		}
	}
}

template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::Shape>(
	Scaleform::GFx::AS3::Pickable<Scaleform::GFx::AS3::Instances::fl_display::Shape> a_value);
}   // namespace f4m_14223fa00

// @f4 0x14223fa00
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::Scene>   as3_value.h:675
namespace f4m_14223fa10 {
// src: PC_PDB_2019 0x14223fa10

namespace Scaleform
{

// A thin wrapper the generated accessors use to hand one AS3 object over.
template <class T>
class Pickable
{
public:
    T* pObject;
};

namespace GFx
{
namespace AS3
{

class Object;

class Value
{
public:
    void Pick(Object* pObject);

    template <class T>
    void Pick(Scaleform::Pickable<T> v)
    {
        Pick((Object*)v.pObject);
    }
};

namespace Instances
{
namespace fl_display
{
class Scene;
}
} // namespace Instances

template void Value::Pick(Scaleform::Pickable<Instances::fl_display::Scene>);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14223fa10

// @f4 0x14223fa10
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::Shape>   as3_value.h:675
namespace f4m_14223fa20 {
// src: PC_PDB_2019 0x14223fa20

namespace Scaleform
{
    // A pointer to a reference-counted object that is being picked out of a value.
    template <class T>
    class Pickable
    {
    public:
        T* pV;
    };

    namespace GFx
    {
        namespace AS3
        {
            class Object
            {
            };

            namespace Instances
            {
                namespace fl_display
                {
                    class Sprite : public Object
                    {
                    };
                }
            }

            class Value
            {
            public:
                void Pick(Object* p);

                template <class T>
                void Pick(Pickable<T> v);
            };

            // src: PC_PDB_2019 0x14223fa20
            template <class T>
            void Value::Pick(Pickable<T> v)
            {
                Pick(v.pV);
            }

            template void Value::Pick<Instances::fl_display::Sprite>(Pickable<Instances::fl_display::Sprite> v);
        }
    }
}
}   // namespace f4m_14223fa20

// @f4 0x14223fa20
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::SimpleButton>   as3_value.h:675
namespace f4m_14223fa30 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Object
{
};

class Value
{
public:
    void Pick(Object* apObject);
};

}
}
}

struct ScaleformPickable
{
    Scaleform::GFx::AS3::Object* pV;
};

// src: PC_PDB_2019 0x14223fa30
void AS3_Value_Pick_3(Scaleform::GFx::AS3::Value* apThis, ScaleformPickable aValue)
{
    apThis->Pick(aValue.pV);
}
}   // namespace f4m_14223fa30

// @f4 0x14223fa30
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::Sprite>   as3_value.h:675
namespace f4m_14223fa40 {
// src: PC_PDB_2019 0x14223fa40

namespace Scaleform
{

template<class T>
class Pickable
{
public:
    T *pV;   // 0x00
};

namespace GFx
{
namespace AS3
{

class Object
{
};

class Value
{
public:
    void Pick(Object *pobject);

    template<class T>
    void Pick(Pickable<T> v);
};

namespace Instances
{
namespace fl_display
{

class Stage : public Object
{
};

}   // namespace fl_display
}   // namespace Instances

template<class T>
void Value::Pick(Pickable<T> v)
{
    Pick(v.pV);
}

template void Value::Pick<Instances::fl_display::Stage>(Pickable<Instances::fl_display::Stage>);

}   // namespace AS3
}   // namespace GFx
}   // namespace Scaleform
}   // namespace f4m_14223fa40

// @f4 0x14223fa40
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::Stage>   as3_value.h:675
namespace f4m_14223fa50 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Object {};

// A wrapper that carries one AS3 object pointer.
template <class T>
class Pickable {
public:
    T* pV;   // +0x00
};

class Value {
public:
    void Pick(Object* p);

    template <class T>
    void Pick(Pickable<T> v);
};

namespace Instances {
namespace fl_display {

class Stage : public Object {};

} // namespace fl_display
} // namespace Instances

template <class T>
void Value::Pick(Pickable<T> v)
{
    Pick(v.pV);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x14223fa50
template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_display::Stage>(
    Scaleform::GFx::AS3::Pickable<Scaleform::GFx::AS3::Instances::fl_display::Stage>);
}   // namespace f4m_14223fa50

// @f4 0x1422400f0
// Scaleform::GFx::AS3::ReadArg<Scaleform::GFx::AS3::Instances::fl_accessibility::AccessibilityProperties *>   as3_marshalling.h:2617
namespace f4m_142240100 {
// src: PC_PDB_2019 0x142240100
void AS3_Value_ReleaseInternal(void *object) throw();
extern char AS3_fl_accessibility_AccessibilityPropertiesTI[];
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
struct TypeInfo;
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    Value() : Flags(0), Bits(0) {}
    ~Value()
    {
        unsigned int v = Flags;
        if ((int)(v & 0x1f) > 9) {
            unsigned char c = (unsigned char)(v >> 9);
            if ((c & 1) != 0)
                ReleaseWeakRef();
            else
                AS3_Value_ReleaseInternal(this);
        }
    }
private:
    void ReleaseWeakRef() throw();
};
namespace Impl { void CoerceInternal(VM &vm, const TypeInfo &type, Value &result, const Value &value) throw(); }
} } }
using namespace Scaleform::GFx::AS3;
void GFx_AS3_ReadArg(VM &vm, unsigned int n, void *& result, unsigned int argc, const Value *argv)
{
    if (argc > n) {
        Value tmp;
        Impl::CoerceInternal(vm, *reinterpret_cast<const TypeInfo *>(AS3_fl_accessibility_AccessibilityPropertiesTI), tmp, argv[n]);
        result = tmp.Object;
    }
}
}   // namespace f4m_142240100

// @f4 0x142240160
// Scaleform::GFx::AS3::ReadArg<Scaleform::GFx::AS3::Instances::fl_display::BitmapData *>   as3_marshalling.h:2617
namespace f4m_142240170 {
// src: PC_PDB_2019 0x142240170
void AS3_Value_ReleaseInternal(void *object) throw();
extern char AS3_fl_display_BitmapDataTI[];
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
struct TypeInfo;
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    Value() : Flags(0), Bits(0) {}
    ~Value()
    {
        unsigned int v = Flags;
        if ((int)(v & 0x1f) > 9) {
            unsigned char c = (unsigned char)(v >> 9);
            if ((c & 1) != 0)
                ReleaseWeakRef();
            else
                AS3_Value_ReleaseInternal(this);
        }
    }
private:
    void ReleaseWeakRef() throw();
};
namespace Impl { void CoerceInternal(VM &vm, const TypeInfo &type, Value &result, const Value &value) throw(); }
} } }
using namespace Scaleform::GFx::AS3;
void GFx_AS3_ReadArg_2(VM &vm, unsigned int n, void *& result, unsigned int argc, const Value *argv)
{
    if (argc > n) {
        Value tmp;
        Impl::CoerceInternal(vm, *reinterpret_cast<const TypeInfo *>(AS3_fl_display_BitmapDataTI), tmp, argv[n]);
        result = tmp.Object;
    }
}
}   // namespace f4m_142240170

// @f4 0x1422401d0
// Scaleform::GFx::AS3::ReadArg<Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter *>   as3_marshalling.h:2617
namespace f4m_1422401e0 {
// src: PC_PDB_2019 0x1422401e0
void AS3_Value_ReleaseInternal(void *object) throw();
extern char AS3_fl_filters_BitmapFilterTI[];
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
struct TypeInfo;
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    Value() : Flags(0), Bits(0) {}
    ~Value()
    {
        unsigned int v = Flags;
        if ((int)(v & 0x1f) > 9) {
            unsigned char c = (unsigned char)(v >> 9);
            if ((c & 1) != 0)
                ReleaseWeakRef();
            else
                AS3_Value_ReleaseInternal(this);
        }
    }
private:
    void ReleaseWeakRef() throw();
};
namespace Impl { void CoerceInternal(VM &vm, const TypeInfo &type, Value &result, const Value &value) throw(); }
} } }
using namespace Scaleform::GFx::AS3;
void GFx_AS3_ReadArg_3(VM &vm, unsigned int n, void *& result, unsigned int argc, const Value *argv)
{
    if (argc > n) {
        Value tmp;
        Impl::CoerceInternal(vm, *reinterpret_cast<const TypeInfo *>(AS3_fl_filters_BitmapFilterTI), tmp, argv[n]);
        result = tmp.Object;
    }
}
}   // namespace f4m_1422401e0

// @f4 0x142240240
// Scaleform::GFx::AS3::ReadArg<Scaleform::GFx::AS3::Instances::fl_geom::ColorTransform *>   as3_marshalling.h:2617
namespace f4m_142240250 {
// src: PC_PDB_2019 0x142240250
void AS3_Value_ReleaseInternal(void *object) throw();
extern char AS3_fl_geom_ColorTransformTI[];
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
struct TypeInfo;
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    Value() : Flags(0), Bits(0) {}
    ~Value()
    {
        unsigned int v = Flags;
        if ((int)(v & 0x1f) > 9) {
            unsigned char c = (unsigned char)(v >> 9);
            if ((c & 1) != 0)
                ReleaseWeakRef();
            else
                AS3_Value_ReleaseInternal(this);
        }
    }
private:
    void ReleaseWeakRef() throw();
};
namespace Impl { void CoerceInternal(VM &vm, const TypeInfo &type, Value &result, const Value &value) throw(); }
} } }
using namespace Scaleform::GFx::AS3;
void GFx_AS3_ReadArg_4(VM &vm, unsigned int n, void *& result, unsigned int argc, const Value *argv)
{
    if (argc > n) {
        Value tmp;
        Impl::CoerceInternal(vm, *reinterpret_cast<const TypeInfo *>(AS3_fl_geom_ColorTransformTI), tmp, argv[n]);
        result = tmp.Object;
    }
}
}   // namespace f4m_142240250

// @f4 0x1422402b0
// Scaleform::GFx::AS3::ReadArg<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *>   as3_marshalling.h:2617
namespace f4m_1422402c0 {
// src: PC_PDB_2019 0x1422402c0
// Scaleform::GFx::AS3::ReadArg<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject * __ptr64>

namespace Scaleform { namespace GFx { namespace AS3 {

class VM;
class Value;

void AS3_Value_ReleaseWeakRef(Value & v);
void AS3_Value_ReleaseInternal(Value & v);

namespace Instances { namespace fl_display { class DisplayObject; } }

struct TypeInfo
{
    unsigned    Type;
};

union VU
{
    void *      Ptr;
    double      Number;
    bool        Boolean;
    int         Int32;
    unsigned    UInt32;
    __int64     Qwords[2];
};

struct Extra
{
    unsigned __int64    Bits;
};

class Value
{
public:
    enum ValueType
    {
        VT_Undefined    = 0,
        VT_Object       = 9
    };
    enum
    {
        VF_WeakRef      = 0x200
    };

    unsigned long   Flags;
    Extra           Bonus;
    VU              value;

    Value() : Flags(VT_Undefined) { Bonus.Bits = 0; }

    void Release()
    {
        ValueType type = (ValueType)(Flags & 0x1F);
        if (type > VT_Object)
        {
            bool weak = (Flags & VF_WeakRef) != 0;
            if (weak)
                AS3_Value_ReleaseWeakRef(*this);
            else
                AS3_Value_ReleaseInternal(*this);
        }
    }
};

void AS3_Impl_CoerceInternal(VM & vm, const TypeInfo & type, Value & result, const Value & v);

extern const TypeInfo AS3_fl_display_DisplayObjectTI;

template<class T>
void ReadArg(VM & vm, unsigned int n, T & result, unsigned int argc, const Value * argv)
{
    if (argc > n)
    {
        Value v;
        AS3_Impl_CoerceInternal(vm, AS3_fl_display_DisplayObjectTI, v, argv[n]);
        result = static_cast<T>(v.value.Ptr);
        v.Release();
    }
}

template void ReadArg<Instances::fl_display::DisplayObject *>(VM & vm, unsigned int n,
    Instances::fl_display::DisplayObject * & result, unsigned int argc, const Value * argv);

}}}
}   // namespace f4m_1422402c0

// @f4 0x142240320
// Scaleform::GFx::AS3::ReadArg<Scaleform::GFx::AS3::Instances::fl_system::LoaderContext *>   as3_marshalling.h:2617
namespace f4m_142240330 {
// src: PC_PDB_2019 0x142240330
void AS3_Value_ReleaseInternal(void *object) throw();
extern char AS3_fl_system_LoaderContextTI[];
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
struct TypeInfo;
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    Value() : Flags(0), Bits(0) {}
    ~Value()
    {
        unsigned int v = Flags;
        if ((int)(v & 0x1f) > 9) {
            unsigned char c = (unsigned char)(v >> 9);
            if ((c & 1) != 0)
                ReleaseWeakRef();
            else
                AS3_Value_ReleaseInternal(this);
        }
    }
private:
    void ReleaseWeakRef() throw();
};
namespace Impl { void CoerceInternal(VM &vm, const TypeInfo &type, Value &result, const Value &value) throw(); }
} } }
using namespace Scaleform::GFx::AS3;
void GFx_AS3_ReadArg_5(VM &vm, unsigned int n, void *& result, unsigned int argc, const Value *argv)
{
    if (argc > n) {
        Value tmp;
        Impl::CoerceInternal(vm, *reinterpret_cast<const TypeInfo *>(AS3_fl_system_LoaderContextTI), tmp, argv[n]);
        result = tmp.Object;
    }
}
}   // namespace f4m_142240330

// @f4 0x142240390
// Scaleform::GFx::AS3::ReadArg<Scaleform::GFx::AS3::Instances::fl_geom::Matrix *>   as3_marshalling.h:2617
namespace f4m_1422403a0 {
// src: PC_PDB_2019 0x1422403a0
void AS3_Value_ReleaseInternal(void *object) throw();
extern char AS3_fl_geom_MatrixTI[];
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
struct TypeInfo;
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    Value() : Flags(0), Bits(0) {}
    ~Value()
    {
        unsigned int v = Flags;
        if ((int)(v & 0x1f) > 9) {
            unsigned char c = (unsigned char)(v >> 9);
            if ((c & 1) != 0)
                ReleaseWeakRef();
            else
                AS3_Value_ReleaseInternal(this);
        }
    }
private:
    void ReleaseWeakRef() throw();
};
namespace Impl { void CoerceInternal(VM &vm, const TypeInfo &type, Value &result, const Value &value) throw(); }
} } }
using namespace Scaleform::GFx::AS3;
void GFx_AS3_ReadArg_6(VM &vm, unsigned int n, void *& result, unsigned int argc, const Value *argv)
{
    if (argc > n) {
        Value tmp;
        Impl::CoerceInternal(vm, *reinterpret_cast<const TypeInfo *>(AS3_fl_geom_MatrixTI), tmp, argv[n]);
        result = tmp.Object;
    }
}
}   // namespace f4m_1422403a0

// @f4 0x142240480
// Scaleform::GFx::AS3::ReadArg<Scaleform::GFx::AS3::Instances::fl_geom::Point *>   as3_marshalling.h:2617
namespace f4m_142240490 {
// src: PC_PDB_2019 0x142240490
void AS3_Value_ReleaseInternal(void *object) throw();
extern char AS3_fl_geom_PointTI[];
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
struct TypeInfo;
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    Value() : Flags(0), Bits(0) {}
    ~Value()
    {
        unsigned int v = Flags;
        if ((int)(v & 0x1f) > 9) {
            unsigned char c = (unsigned char)(v >> 9);
            if ((c & 1) != 0)
                ReleaseWeakRef();
            else
                AS3_Value_ReleaseInternal(this);
        }
    }
private:
    void ReleaseWeakRef() throw();
};
namespace Impl { void CoerceInternal(VM &vm, const TypeInfo &type, Value &result, const Value &value) throw(); }
} } }
using namespace Scaleform::GFx::AS3;
void GFx_AS3_ReadArg_8(VM &vm, unsigned int n, void *& result, unsigned int argc, const Value *argv)
{
    if (argc > n) {
        Value tmp;
        Impl::CoerceInternal(vm, *reinterpret_cast<const TypeInfo *>(AS3_fl_geom_PointTI), tmp, argv[n]);
        result = tmp.Object;
    }
}
}   // namespace f4m_142240490

// @f4 0x1422404f0
// Scaleform::GFx::AS3::ReadArg<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *>   as3_marshalling.h:2617
namespace f4m_142240500 {
// src: PC_PDB_2019 0x142240500
void AS3_Value_ReleaseInternal(void *object) throw();
extern char AS3_fl_geom_RectangleTI[];
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
struct TypeInfo;
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    Value() : Flags(0), Bits(0) {}
    ~Value()
    {
        unsigned int v = Flags;
        if ((int)(v & 0x1f) > 9) {
            unsigned char c = (unsigned char)(v >> 9);
            if ((c & 1) != 0)
                ReleaseWeakRef();
            else
                AS3_Value_ReleaseInternal(this);
        }
    }
private:
    void ReleaseWeakRef() throw();
};
namespace Impl { void CoerceInternal(VM &vm, const TypeInfo &type, Value &result, const Value &value) throw(); }
} } }
using namespace Scaleform::GFx::AS3;
void GFx_AS3_ReadArg_9(VM &vm, unsigned int n, void *& result, unsigned int argc, const Value *argv)
{
    if (argc > n) {
        Value tmp;
        Impl::CoerceInternal(vm, *reinterpret_cast<const TypeInfo *>(AS3_fl_geom_RectangleTI), tmp, argv[n]);
        result = tmp.Object;
    }
}
}   // namespace f4m_142240500

// @f4 0x142240560
// Scaleform::GFx::AS3::ReadArg<Scaleform::GFx::AS3::Instances::fl_media::SoundTransform *>   as3_marshalling.h:2617
namespace f4m_142240570 {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM;
struct TypeInfo;
extern const TypeInfo AS3_fl_media_SoundTransformTI;

class Value;
void AS3_Value_ReleaseInternal(Value* v) throw();

class Value
{
public:
    enum { kKindMask = 0x1f, kWeakBit = 0x200 };

    Value() : Flags(0) { Bonus.pWeak = 0; }
    ~Value() throw()
    {
        if (GetKind() > 9)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                AS3_Value_ReleaseInternal(this);
        }
    }

    int GetKind() const { return Flags & kKindMask; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }

private:
    void ReleaseWeakRef() throw();

public:

    unsigned long Flags;
    union { void* pWeak; unsigned long long raw; } Bonus;
    void* pObject;
    void* extra;
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value) throw();
}

namespace Instances { namespace fl_media { class SoundTransform; } }

// src: PC_PDB_2019 0x142240570
template <class T>
void ReadArg(VM& vm, unsigned int n, T& result, unsigned int argc, const Value* argv);

template <>
void ReadArg<Instances::fl_media::SoundTransform*>(VM& vm, unsigned int n, Instances::fl_media::SoundTransform*& result, unsigned int argc, const Value* argv)
{
    if (argc > n)
    {
        Value v;
        Impl::CoerceInternal(vm, AS3_fl_media_SoundTransformTI, v, argv[n]);
        result = static_cast<Instances::fl_media::SoundTransform*>(v.pObject);
    }
}

}}}
}   // namespace f4m_142240570

// @f4 0x1422405d0
// Scaleform::GFx::AS3::ReadArg<Scaleform::GFx::AS3::Instances::fl_display::Sprite *>   as3_marshalling.h:2617
namespace f4m_1422405e0 {
// src: PC_PDB_2019 0x1422405e0
void AS3_Value_ReleaseInternal(void *object) throw();
extern char AS3_fl_display_SpriteTI[];
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
struct TypeInfo;
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    Value() : Flags(0), Bits(0) {}
    ~Value()
    {
        unsigned int v = Flags;
        if ((int)(v & 0x1f) > 9) {
            unsigned char c = (unsigned char)(v >> 9);
            if ((c & 1) != 0)
                ReleaseWeakRef();
            else
                AS3_Value_ReleaseInternal(this);
        }
    }
private:
    void ReleaseWeakRef() throw();
};
namespace Impl { void CoerceInternal(VM &vm, const TypeInfo &type, Value &result, const Value &value) throw(); }
} } }
using namespace Scaleform::GFx::AS3;
void GFx_AS3_ReadArg_10(VM &vm, unsigned int n, void *& result, unsigned int argc, const Value *argv)
{
    if (argc > n) {
        Value tmp;
        Impl::CoerceInternal(vm, *reinterpret_cast<const TypeInfo *>(AS3_fl_display_SpriteTI), tmp, argv[n]);
        result = tmp.Object;
    }
}
}   // namespace f4m_1422405e0

// @f4 0x142240640
// Scaleform::GFx::AS3::ReadArg<Scaleform::GFx::AS3::Instances::fl_geom::Transform *>   as3_marshalling.h:2617
namespace f4m_142240650 {
// src: PC_PDB_2019 0x142240650
void AS3_Value_ReleaseInternal(void *object) throw();
extern char AS3_fl_geom_TransformTI[];
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
struct TypeInfo;
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    Value() : Flags(0), Bits(0) {}
    ~Value()
    {
        unsigned int v = Flags;
        if ((int)(v & 0x1f) > 9) {
            unsigned char c = (unsigned char)(v >> 9);
            if ((c & 1) != 0)
                ReleaseWeakRef();
            else
                AS3_Value_ReleaseInternal(this);
        }
    }
private:
    void ReleaseWeakRef() throw();
};
namespace Impl { void CoerceInternal(VM &vm, const TypeInfo &type, Value &result, const Value &value) throw(); }
} } }
using namespace Scaleform::GFx::AS3;
void GFx_AS3_ReadArg_11(VM &vm, unsigned int n, void *& result, unsigned int argc, const Value *argv)
{
    if (argc > n) {
        Value tmp;
        Impl::CoerceInternal(vm, *reinterpret_cast<const TypeInfo *>(AS3_fl_geom_TransformTI), tmp, argv[n]);
        result = tmp.Object;
    }
}
}   // namespace f4m_142240650

// @f4 0x1422406b0
// Scaleform::GFx::AS3::ReadArg<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *>   as3_marshalling.h:2617
namespace f4m_1422406c0 {
// src: PC_PDB_2019 0x1422406c0
void AS3_Value_ReleaseInternal(void *object) throw();
extern char AS3_fl_geom_Vector3DTI[];
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
struct TypeInfo;
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    Value() : Flags(0), Bits(0) {}
    ~Value()
    {
        unsigned int v = Flags;
        if ((int)(v & 0x1f) > 9) {
            unsigned char c = (unsigned char)(v >> 9);
            if ((c & 1) != 0)
                ReleaseWeakRef();
            else
                AS3_Value_ReleaseInternal(this);
        }
    }
private:
    void ReleaseWeakRef() throw();
};
namespace Impl { void CoerceInternal(VM &vm, const TypeInfo &type, Value &result, const Value &value) throw(); }
} } }
using namespace Scaleform::GFx::AS3;
void GFx_AS3_ReadArg_12(VM &vm, unsigned int n, void *& result, unsigned int argc, const Value *argv)
{
    if (argc > n) {
        Value tmp;
        Impl::CoerceInternal(vm, *reinterpret_cast<const TypeInfo *>(AS3_fl_geom_Vector3DTI), tmp, argv[n]);
        result = tmp.Object;
    }
}
}   // namespace f4m_1422406c0

// @f4 0x142240720
// Scaleform::GFx::AS3::ReadArg<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double *>   as3_marshalling.h:2617
namespace f4m_142240730 {
// src: PC_PDB_2019 0x142240730
void AS3_Value_ReleaseInternal(void *object) throw();
extern char AS3_fl_vec_Vector_doubleTI[];
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
struct TypeInfo;
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    Value() : Flags(0), Bits(0) {}
    ~Value()
    {
        unsigned int v = Flags;
        if ((int)(v & 0x1f) > 9) {
            unsigned char c = (unsigned char)(v >> 9);
            if ((c & 1) != 0)
                ReleaseWeakRef();
            else
                AS3_Value_ReleaseInternal(this);
        }
    }
private:
    void ReleaseWeakRef() throw();
};
namespace Impl { void CoerceInternal(VM &vm, const TypeInfo &type, Value &result, const Value &value) throw(); }
} } }
using namespace Scaleform::GFx::AS3;
void GFx_AS3_ReadArg_13(VM &vm, unsigned int n, void *& result, unsigned int argc, const Value *argv)
{
    if (argc > n) {
        Value tmp;
        Impl::CoerceInternal(vm, *reinterpret_cast<const TypeInfo *>(AS3_fl_vec_Vector_doubleTI), tmp, argv[n]);
        result = tmp.Object;
    }
}
}   // namespace f4m_142240730

// @f4 0x142240790
// Scaleform::GFx::AS3::ReadArg<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int *>   as3_marshalling.h:2617
namespace f4m_1422407a0 {
// src: PC_PDB_2019 0x1422407a0
void AS3_Value_ReleaseInternal(void *object) throw();
extern char AS3_fl_vec_Vector_intTI[];
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
struct TypeInfo;
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    Value() : Flags(0), Bits(0) {}
    ~Value()
    {
        unsigned int v = Flags;
        if ((int)(v & 0x1f) > 9) {
            unsigned char c = (unsigned char)(v >> 9);
            if ((c & 1) != 0)
                ReleaseWeakRef();
            else
                AS3_Value_ReleaseInternal(this);
        }
    }
private:
    void ReleaseWeakRef() throw();
};
namespace Impl { void CoerceInternal(VM &vm, const TypeInfo &type, Value &result, const Value &value) throw(); }
} } }
using namespace Scaleform::GFx::AS3;
void GFx_AS3_ReadArg_14(VM &vm, unsigned int n, void *& result, unsigned int argc, const Value *argv)
{
    if (argc > n) {
        Value tmp;
        Impl::CoerceInternal(vm, *reinterpret_cast<const TypeInfo *>(AS3_fl_vec_Vector_intTI), tmp, argv[n]);
        result = tmp.Object;
    }
}
}   // namespace f4m_1422407a0

// @f4 0x142240800
// Scaleform::GFx::AS3::ReadArg<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object *>   as3_marshalling.h:2617
namespace f4m_142240810 {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM;
struct TypeInfo;
extern const TypeInfo AS3_fl_vec_Vector_objectTI;

class Value;
void AS3_Value_ReleaseInternal(Value* v) throw();

class Value
{
public:
    enum { kKindMask = 0x1f, kWeakBit = 0x200 };

    Value() : Flags(0) { Bonus.pWeak = 0; }
    ~Value() throw()
    {
        if (GetKind() > 9)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                AS3_Value_ReleaseInternal(this);
        }
    }

    int GetKind() const { return Flags & kKindMask; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }

private:
    void ReleaseWeakRef() throw();

public:

    unsigned long Flags;
    union { void* pWeak; unsigned long long raw; } Bonus;
    void* pObject;
    void* extra;
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value) throw();
}

namespace Instances { namespace fl_vec { class Vector_object; } }

// src: PC_PDB_2019 0x142240810
template <class T>
void ReadArg(VM& vm, unsigned int n, T& result, unsigned int argc, const Value* argv);

template <>
void ReadArg<Instances::fl_vec::Vector_object*>(VM& vm, unsigned int n, Instances::fl_vec::Vector_object*& result, unsigned int argc, const Value* argv)
{
    if (argc > n)
    {
        Value v;
        Impl::CoerceInternal(vm, AS3_fl_vec_Vector_objectTI, v, argv[n]);
        result = static_cast<Instances::fl_vec::Vector_object*>(v.pObject);
    }
}

}}}
}   // namespace f4m_142240810

// @f4 0x142240870
// Scaleform::GFx::AS3::ReadArg<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint *>   as3_marshalling.h:2617
namespace f4m_142240880 {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM;
struct TypeInfo;
extern const TypeInfo AS3_fl_vec_Vector_uintTI;

class Value;
void AS3_Value_ReleaseInternal(Value* v) throw();

class Value
{
public:
    enum { kKindMask = 0x1f, kWeakBit = 0x200 };

    Value() : Flags(0) { Bonus.pWeak = 0; }
    ~Value() throw()
    {
        if (GetKind() > 9)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                AS3_Value_ReleaseInternal(this);
        }
    }

    int GetKind() const { return Flags & kKindMask; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }

private:
    void ReleaseWeakRef() throw();

public:

    unsigned long Flags;
    union { void* pWeak; unsigned long long raw; } Bonus;
    void* pObject;
    void* extra;
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value) throw();
}

namespace Instances { namespace fl_vec { class Vector_uint; } }

// src: PC_PDB_2019 0x142240880
template <class T>
void ReadArg(VM& vm, unsigned int n, T& result, unsigned int argc, const Value* argv);

template <>
void ReadArg<Instances::fl_vec::Vector_uint*>(VM& vm, unsigned int n, Instances::fl_vec::Vector_uint*& result, unsigned int argc, const Value* argv)
{
    if (argc > n)
    {
        Value v;
        Impl::CoerceInternal(vm, AS3_fl_vec_Vector_uintTI, v, argv[n]);
        result = static_cast<Instances::fl_vec::Vector_uint*>(v.pObject);
    }
}

}}}
}   // namespace f4m_142240880

// @f4 0x142240ea0
// Scaleform::GFx::AS3::Impl::Coerce<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Instances::fl::Object *>::Coerce<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Instances::fl::Object *>   as3_marshalling.h:937
namespace f4m_142240eb0 {
struct Variant_142245810;

struct ResultHolder_142240eb0 {
    uint32_t flags;      
    uint32_t unk04;
    uint64_t value;      
    uint64_t unk10;
};

struct Provider_142240eb0 {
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
    virtual bool unk58(void* arg, ResultHolder_142240eb0* result);
};

struct Owner_142240eb0 {
    uint8_t unk000[0x1d8];
    Provider_142240eb0* provider;   
};
void AS3_Value_ReleaseWeakRef(Variant_142245810*);
void AS3_Value_ReleaseInternal(Variant_142245810*);

Owner_142240eb0* Impl_Coerce_ctor(Owner_142240eb0* owner, Owner_142240eb0* source, uint64_t* outValue, void* arg)
{
    ResultHolder_142240eb0 result;
    result.flags = 0;
    result.value = 0;

    if (source->provider->unk58(arg, &result))
        *outValue = result.unk10;

    uint32_t flags = result.flags;
    if ((int32_t)(flags & 0x1f) > 9)
    {
        if ((uint8_t)((flags >> 9) & 1))
            AS3_Value_ReleaseWeakRef((Variant_142245810*)&result);
        else
            AS3_Value_ReleaseInternal((Variant_142245810*)&result);
    }

    return owner;
}
}   // namespace f4m_142240eb0

// @f4 0x1422411a0
// Scaleform::GFx::AS3::Impl::Coerce<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *>::Coerce<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *   as3_marshalling.h:999
namespace f4m_1422411b0 {
class AS3Value_1422411b0
{
public:
    AS3Value_1422411b0() throw() : flags(0), bonus(0) {}
    ~AS3Value_1422411b0() throw()
    {
        if (IsRefCounted())
            Release();
    }

    enum KindType
    {
        kNamespace = 9
    };

    KindType GetKind() const { return KindType(flags & 0x1F); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (flags >> 9) & 1; }

    void Release()
    {
        if (IsWeakRef())
            AS3_Value_ReleaseWeakRef();
        else
            AS3_Value_ReleaseInternal();
    }

    void AS3_Value_ReleaseInternal() throw();   // ReleaseInternal
    void AS3_Value_ReleaseWeakRef() throw();   // ReleaseWeakRef

    uint32_t flags;     // 0x00
    void* bonus;        // 0x08
    void* object;       // 0x10
    void* extra;        // 0x18
};

extern char AS3_fl_geom_Vector3DTI;   // target type info for the conversion

void AS3_Impl_CoerceInternal(void* vm, void* type, AS3Value_1422411b0* result, const AS3Value_1422411b0* source) throw();

struct Coerce_1422411b0
{
    Coerce_1422411b0(void* vm, void** to, const AS3Value_1422411b0& from);
};

Coerce_1422411b0::Coerce_1422411b0(void* vm, void** to, const AS3Value_1422411b0& from)
{
    AS3Value_1422411b0 r;
    AS3_Impl_CoerceInternal(vm, &AS3_fl_geom_Vector3DTI, &r, &from);
    *to = r.object;
}
}   // namespace f4m_1422411b0

// @f4 0x142241730
// Scaleform::GFx::AS3::Impl::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Graphics>,Scaleform::GFx::AS3::Value>::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<Scaleform:   as3_marshalling.h:683
namespace f4m_142241740 {
// src: PC_PDB_2019 0x142241740

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Value;

namespace Instances
{
namespace fl_display
{

// The AS3 object the smart pointer owns. Only the reference count of its base
// is touched by the release path of this function; the words ahead of it
// belong to the bases (vtable and GC bookkeeping).
class Graphics
{
public:
    void*    pVTable;
    void*    pWeakRef;
    void*    pPrototype;
    void*    pGCState;
    unsigned RefCount;

    void AS3_RefCountBaseGC_ReleaseInternal() const;
};

} // namespace fl_display
} // namespace Instances

void AS3_Value_AssignUnsafe(Value* to, Instances::fl_display::Graphics* pobject);

// Reference counted smart pointer to an AS3 object. A pointer with the lowest
// bit set refers to an immutable object and is released by clearing that bit.
template<class T>
class SPtr
{
public:
    T* pObject;

    SPtr(const SPtr& src) : pObject(src.pObject) {}

    void Release()
    {
        T* pObj = pObject;
        if (pObj)
        {
            if ((uintptr_t)pObj & 1)
                pObject = (T*)((uintptr_t)pObj - 1);
            else if (pObj->RefCount & 0x3fffffu)
            {
                pObj->RefCount = pObj->RefCount - 1;
                pObj->AS3_RefCountBaseGC_ReleaseInternal();
            }
        }
    }
};

namespace Impl
{

template<class T, class U>
class ConvertUnsafe
{
public:
    ConvertUnsafe(U& to, T from)
    {
        AS3_Value_AssignUnsafe(&to, from.pObject);
        from.Release();
    }
};

} // namespace Impl

template class Impl::ConvertUnsafe<SPtr<Instances::fl_display::Graphics>, Value>;

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142241740

// @f4 0x142241880
// Scaleform::GFx::AS3::Impl::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Point>,Scaleform::GFx::AS3::Value>::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::   as3_marshalling.h:683
namespace f4m_142241890 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
class RefCountBaseGC
{
    template <class T> friend class SPtr;
    void ReleaseInternal() const throw();
    char pad[0x20];
public:
    uint32_t RefCount;
};

namespace Instances {
namespace fl_geom {
class Point : public RefCountBaseGC<328>
{
};
}
}

template <class T>
class SPtr
{
public:
    SPtr(const SPtr& other) throw() : pObject(other.pObject) {}
    ~SPtr() throw()
    {
        T* object = pObject;
        if (object)
        {
            if ((uintptr_t)object & 1)
            {
                pObject = (T*)((uintptr_t)object - 1);
            }
            else if (object->RefCount & 0x3FFFFF)
            {
                object->RefCount = object->RefCount - 1;
                object->ReleaseInternal();
            }
        }
    }
    T* pObject;
};

class Value
{
public:
    void AS3_Value_AssignUnsafe(Instances::fl_geom::Point* apObj) throw();
    uint32_t Flags;
    char pad[4];
    void* Bonus;
    void* object;
    char pad2[8];
};

namespace Impl {

class ConvertUnsafe_142241890
{
public:
    ConvertUnsafe_142241890* Impl_ConvertUnsafe_ctor(Value& to, SPtr<Instances::fl_geom::Point> from);
};

// src: PC_PDB_2019 0x142241890
ConvertUnsafe_142241890* ConvertUnsafe_142241890::Impl_ConvertUnsafe_ctor(Value& to, SPtr<Instances::fl_geom::Point> from)
{
    to.AS3_Value_AssignUnsafe(from.pObject);
    return this;
}

}
}
}
}
}   // namespace f4m_142241890

// @f4 0x142241fa0
// Scaleform::GFx::AS3::DefArgs3<Scaleform::GFx::AS3::Instances::fl_geom::Point *,unsigned long,Scaleform::GFx::AS3::Value const &>::DefArgs3<Scaleform::GFx::AS3::Instances::fl_geom::Point *,unsigned lon   as3_marshalling.h:1522
namespace f4m_142241fb0 {
struct Source_142241fb0
{
    uint32_t flags;          
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Dest_142241fb0
{
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

void AS3_Value_AddRefWeakRef(Source_142241fb0* source);
void AS3_Value_AddRefInternal(Source_142241fb0* source);

Dest_142241fb0* AS3_DefArgs3_ctor(Dest_142241fb0* dest, void* arg, uint32_t value, Source_142241fb0* source)
{
    dest->unk00 = arg;
    dest->unk08 = value;
    dest->unk10 = source->flags;
    dest->unk18 = source->unk08;
    dest->unk20 = source->unk10;
    dest->unk28 = source->unk18;

    uint32_t flags = source->flags;
    if ((int)(flags & 0x1f) > 9)
    {
        if ((uint8_t)((flags >> 9) & 1))
            AS3_Value_AddRefWeakRef(source);
        else
            AS3_Value_AddRefInternal(source);
    }
    return dest;
}
}   // namespace f4m_142241fb0

// @f4 0x142242130
// Scaleform::GFx::AS3::DefArgs4<Scaleform::GFx::AS3::Instances::fl_geom::Point *,unsigned long,Scaleform::GFx::AS3::Value const &,Scaleform::GFx::AS3::Instances::fl_geom::Point *>::DefArgs4<Scaleform::G   as3_marshalling.h:1536
namespace f4m_142242140 {
namespace Scaleform { namespace GFx { namespace AS3 {

struct Value {
    uint32_t Flags;
    uint32_t pad;
    uint64_t Bonus;
    uint64_t v0;
    uint64_t v1;

    void AddRef() const;
private:
    void AddRefWeakRef() const;      // src: PDB
    void AddRefInternal() const;     // src: PDB
};

inline void Value::AddRef() const
{
    if ((int)(Flags & 0x1f) > 9) {
        if ((uint8_t)(Flags >> 9) & 1) {
            AddRefWeakRef();
        } else {
            AddRefInternal();
        }
    }
}

struct DefArgs4_x {
    void* a0;
    int a1;
    Value a2;
    void* a3;
};

// src: reasoned 0x142242140
DefArgs4_x* AS3_DefArgs4_ctor(DefArgs4_x* self, void* a0, int a1, const Value& a2, void* a3)
{
    self->a0 = a0;
    self->a1 = a1;
    self->a2.Flags = a2.Flags;
    self->a2.Bonus = a2.Bonus;
    self->a2.v0 = a2.v0;
    self->a2.v1 = a2.v1;
    a2.AddRef();
    self->a3 = a3;
    return self;
}

}}}
}   // namespace f4m_142242140

// @f4 0x1422422a0
// Scaleform::GFx::AS3::DefArgs5<Scaleform::GFx::AS3::Instances::fl_geom::Point *,unsigned long,Scaleform::GFx::AS3::Value const &,Scaleform::GFx::AS3::Instances::fl_geom::Point *,unsigned long>::DefArgs   as3_marshalling.h:1550
namespace f4m_1422422b0 {
struct Source_142241fb0;

struct Variant_1422422b0
{
    int32_t bits;
    uint64_t value;
    uint64_t extra0;
    uint64_t extra1;
};

struct Result_1422422b0
{
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
    int32_t bits;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t unk38;
};
void AS3_Value_AddRefWeakRef(Source_142241fb0*);
void AS3_Value_AddRefInternal(Source_142241fb0*);

Result_1422422b0* AS3_DefArgs5_ctor(Result_1422422b0* self, void* ptr, uint32_t count, Variant_1422422b0* variant, uint64_t extra, uint32_t extraCount)
{
    self->unk00 = ptr;
    self->unk08 = count;
    self->bits = variant->bits;
    self->unk18 = variant->value;
    self->unk20 = variant->extra0;
    self->unk28 = variant->extra1;

    int bitsCopy = variant->bits;
    if ((bitsCopy & 0x1F) > 9)
    {
        if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
            AS3_Value_AddRefWeakRef((Source_142241fb0*)variant);
        else
            AS3_Value_AddRefInternal((Source_142241fb0*)variant);
    }

    self->unk30 = extra;
    self->unk38 = extraCount;
    return self;
}
}   // namespace f4m_1422422b0

// @f4 0x142242e10
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_accessibility::AccessibilityProperties *>::UnboxArgV1<Scaleform::GFx::AS3::Value const ,Scaleform::   as3_marshalling.h:2268
namespace f4m_142242e20 {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM { public: char pad00[0xa8]; bool HandleException; };
struct TypeInfo { char pad[1]; };
extern TypeInfo AS3_fl_accessibility_AccessibilityPropertiesTI;

class Value
{
public:
    Value() throw() : Flags(0), Bonus(0) {}
    ~Value() throw()
    {
        if (IsRefCounted())
            Release();
    }
    enum KindType { kNamespace = 9 };
    KindType GetKind() const { return KindType(Flags & 0x1F); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            AS3_Value_ReleaseInternal();
    }
    void AS3_Value_ReleaseInternal() throw();

    unsigned long Flags;
    void* Bonus;
    void* object;
    void* extra;
private:
    void ReleaseWeakRef() throw();
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value) throw();
}

namespace Instances { namespace fl_accessibility { class AccessibilityProperties; } }

template <class T> struct DefArgs1 { T _0; };

template <class T0, class T1> class UnboxArgV1;

template <>
class UnboxArgV1<const Value, Instances::fl_accessibility::AccessibilityProperties*>
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<Instances::fl_accessibility::AccessibilityProperties*>& da);
    VM& vm;
    Value& result;
    Instances::fl_accessibility::AccessibilityProperties* a0;
};

// src: PC_PDB_2019 0x142242e20
UnboxArgV1<const Value, Instances::fl_accessibility::AccessibilityProperties*>::UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<Instances::fl_accessibility::AccessibilityProperties*>& da)
    : vm(vm), result(result), a0(da._0)
{
    if (argc > 0)
    {
        Value r;
        Impl::CoerceInternal(vm, AS3_fl_accessibility_AccessibilityPropertiesTI, r, argv[0]);
        a0 = (Instances::fl_accessibility::AccessibilityProperties*)r.object;
    }
}

}}}
}   // namespace f4m_142242e20

// @f4 0x142242ea0
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_display::BitmapData *>::UnboxArgV1<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances   as3_marshalling.h:2268
namespace f4m_142242eb0 {
// src: PC_PDB_2019 0x142242eb0 (AS3 UnboxArgV1<Value const, Instances::...>::UnboxArgV1)
void AS3_Value_ReleaseInternal(void *object) throw();
extern char AS3_fl_display_BitmapDataTI[];
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
struct TypeInfo;
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    Value() : Flags(0), Bits(0) {}
    ~Value()
    {
        unsigned int v = Flags;
        if ((int)(v & 0x1f) > 9) {
            unsigned char c = (unsigned char)(v >> 9);
            if ((c & 1) != 0)
                ReleaseWeakRef();
            else
                AS3_Value_ReleaseInternal(this);
        }
    }
private:
    void ReleaseWeakRef() throw();
};
namespace Impl { void CoerceInternal(VM &vm, const TypeInfo &type, Value &result, const Value &value) throw(); }
struct UnboxArg {
    VM *vm;
    void *second;
    void *object;
};
} } }
using namespace Scaleform::GFx::AS3;
UnboxArg *AS3_UnboxArgV1_ctor(UnboxArg *self, VM *vm, void *second, unsigned int hasValue, const Value *value, void *const *initial)
{
    self->vm = vm;
    self->second = second;
    self->object = *initial;
    if (hasValue) {
        Value tmp;
        Impl::CoerceInternal(*vm, *reinterpret_cast<const TypeInfo *>(AS3_fl_display_BitmapDataTI), tmp, *value);
        self->object = tmp.Object;
    }
    return self;
}
}   // namespace f4m_142242eb0

// @f4 0x142242f30
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *>::UnboxArgV1<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instan   as3_marshalling.h:2268
namespace f4m_142242f40 {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM { public: char pad00[0xa8]; bool HandleException; };
struct TypeInfo { char pad[1]; };
extern TypeInfo AS3_fl_display_DisplayObjectTI;

class Value
{
public:
    Value() throw() : Flags(0), Bonus(0) {}
    ~Value() throw()
    {
        if (IsRefCounted())
            Release();
    }
    enum KindType { kNamespace = 9 };
    KindType GetKind() const { return KindType(Flags & 0x1F); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            AS3_Value_ReleaseInternal();
    }
    void AS3_Value_ReleaseInternal() throw();

    unsigned long Flags;
    void* Bonus;
    void* object;
    void* extra;
private:
    void ReleaseWeakRef() throw();
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value) throw();
}

namespace Instances { namespace fl_display { class DisplayObject; } }

template <class T> struct DefArgs1 { T _0; };

template <class T>
class SPtr
{
public:
    SPtr() throw() : pObject(0) {}
    T* pObject;
};

template <class T0, class T1> class UnboxArgV1;

template <>
class UnboxArgV1<const Value, Instances::fl_display::DisplayObject*>
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<Instances::fl_display::DisplayObject*>& da);
    VM& vm;
    Value& result;
    Instances::fl_display::DisplayObject* a0;
};

// src: PC_PDB_2019 0x142242f40
UnboxArgV1<const Value, Instances::fl_display::DisplayObject*>::UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<Instances::fl_display::DisplayObject*>& da)
    : vm(vm), result(result), a0(da._0)
{
    if (argc > 0)
    {
        Value r;
        Impl::CoerceInternal(vm, AS3_fl_display_DisplayObjectTI, r, argv[0]);
        a0 = (Instances::fl_display::DisplayObject*)r.object;
    }
}

}}}
}   // namespace f4m_142242f40

// @f4 0x142243050
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *>::UnboxArgV1<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl   as3_marshalling.h:2268
namespace f4m_142243060 {
// src: PC_PDB_2019 0x142243060 (AS3 UnboxArgV1<Value const, Instances::...>::UnboxArgV1)
void AS3_Value_ReleaseInternal(void *object) throw();
extern char AS3_fl_geom_RectangleTI[];
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
struct TypeInfo;
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    Value() : Flags(0), Bits(0) {}
    ~Value()
    {
        unsigned int v = Flags;
        if ((int)(v & 0x1f) > 9) {
            unsigned char c = (unsigned char)(v >> 9);
            if ((c & 1) != 0)
                ReleaseWeakRef();
            else
                AS3_Value_ReleaseInternal(this);
        }
    }
private:
    void ReleaseWeakRef() throw();
};
namespace Impl { void CoerceInternal(VM &vm, const TypeInfo &type, Value &result, const Value &value) throw(); }
struct UnboxArg {
    VM *vm;
    void *second;
    void *object;
};
} } }
using namespace Scaleform::GFx::AS3;
UnboxArg *AS3_UnboxArgV1_ctor_2(UnboxArg *self, VM *vm, void *second, unsigned int hasValue, const Value *value, void *const *initial)
{
    self->vm = vm;
    self->second = second;
    self->object = *initial;
    if (hasValue) {
        Value tmp;
        Impl::CoerceInternal(*vm, *reinterpret_cast<const TypeInfo *>(AS3_fl_geom_RectangleTI), tmp, *value);
        self->object = tmp.Object;
    }
    return self;
}
}   // namespace f4m_142243060

// @f4 0x142243170
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_display::Sprite *>::UnboxArgV1<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl   as3_marshalling.h:2268
namespace f4m_142243180 {
// src: PC_PDB_2019 0x142243180 (AS3 UnboxArgV1<Value const, Instances::...>::UnboxArgV1)
void AS3_Value_ReleaseInternal(void *object) throw();
extern char AS3_fl_display_SpriteTI[];
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
struct TypeInfo;
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    Value() : Flags(0), Bits(0) {}
    ~Value()
    {
        unsigned int v = Flags;
        if ((int)(v & 0x1f) > 9) {
            unsigned char c = (unsigned char)(v >> 9);
            if ((c & 1) != 0)
                ReleaseWeakRef();
            else
                AS3_Value_ReleaseInternal(this);
        }
    }
private:
    void ReleaseWeakRef() throw();
};
namespace Impl { void CoerceInternal(VM &vm, const TypeInfo &type, Value &result, const Value &value) throw(); }
struct UnboxArg {
    VM *vm;
    void *second;
    void *object;
};
} } }
using namespace Scaleform::GFx::AS3;
UnboxArg *AS3_UnboxArgV1_ctor_3(UnboxArg *self, VM *vm, void *second, unsigned int hasValue, const Value *value, void *const *initial)
{
    self->vm = vm;
    self->second = second;
    self->object = *initial;
    if (hasValue) {
        Value tmp;
        Impl::CoerceInternal(*vm, *reinterpret_cast<const TypeInfo *>(AS3_fl_display_SpriteTI), tmp, *value);
        self->object = tmp.Object;
    }
    return self;
}
}   // namespace f4m_142243180

// @f4 0x142243200
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_geom::Transform *>::UnboxArgV1<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl   as3_marshalling.h:2268
namespace f4m_142243210 {
// src: PC_PDB_2019 0x142243210 (AS3 UnboxArgV1<Value const, Instances::...>::UnboxArgV1)
void AS3_Value_ReleaseInternal(void *object) throw();
extern char AS3_fl_geom_TransformTI[];
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
struct TypeInfo;
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    Value() : Flags(0), Bits(0) {}
    ~Value()
    {
        unsigned int v = Flags;
        if ((int)(v & 0x1f) > 9) {
            unsigned char c = (unsigned char)(v >> 9);
            if ((c & 1) != 0)
                ReleaseWeakRef();
            else
                AS3_Value_ReleaseInternal(this);
        }
    }
private:
    void ReleaseWeakRef() throw();
};
namespace Impl { void CoerceInternal(VM &vm, const TypeInfo &type, Value &result, const Value &value) throw(); }
struct UnboxArg {
    VM *vm;
    void *second;
    void *object;
};
} } }
using namespace Scaleform::GFx::AS3;
UnboxArg *AS3_UnboxArgV1_ctor_4(UnboxArg *self, VM *vm, void *second, unsigned int hasValue, const Value *value, void *const *initial)
{
    self->vm = vm;
    self->second = second;
    self->object = *initial;
    if (hasValue) {
        Value tmp;
        Impl::CoerceInternal(*vm, *reinterpret_cast<const TypeInfo *>(AS3_fl_geom_TransformTI), tmp, *value);
        self->object = tmp.Object;
    }
    return self;
}
}   // namespace f4m_142243210

// @f4 0x142243290
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_vec::Vector_int *>::UnboxArgV1<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl   as3_marshalling.h:2268
namespace f4m_1422432a0 {
// src: PC_PDB_2019 0x1422432a0 (AS3 UnboxArgV1<Value const, Instances::...>::UnboxArgV1)
void AS3_Value_ReleaseInternal(void *object) throw();
extern char AS3_fl_vec_Vector_intTI[];
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
struct TypeInfo;
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    Value() : Flags(0), Bits(0) {}
    ~Value()
    {
        unsigned int v = Flags;
        if ((int)(v & 0x1f) > 9) {
            unsigned char c = (unsigned char)(v >> 9);
            if ((c & 1) != 0)
                ReleaseWeakRef();
            else
                AS3_Value_ReleaseInternal(this);
        }
    }
private:
    void ReleaseWeakRef() throw();
};
namespace Impl { void CoerceInternal(VM &vm, const TypeInfo &type, Value &result, const Value &value) throw(); }
struct UnboxArg {
    VM *vm;
    void *second;
    void *object;
};
} } }
using namespace Scaleform::GFx::AS3;
UnboxArg *AS3_UnboxArgV1_ctor_5(UnboxArg *self, VM *vm, void *second, unsigned int hasValue, const Value *value, void *const *initial)
{
    self->vm = vm;
    self->second = second;
    self->object = *initial;
    if (hasValue) {
        Value tmp;
        Impl::CoerceInternal(*vm, *reinterpret_cast<const TypeInfo *>(AS3_fl_vec_Vector_intTI), tmp, *value);
        self->object = tmp.Object;
    }
    return self;
}
}   // namespace f4m_1422432a0

// @f4 0x142243440
// Scaleform::GFx::AS3::UnboxArgV1<long,Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *>::UnboxArgV1<long,Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *>   as3_marshalling.h:2268
namespace f4m_142243450 {
namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" char AS3_fl_display_DisplayObjectTI;
extern "C" void AS3_Impl_CoerceInternal(void* apVM, const void* apTypeInfo, void* apResult, const void* apValue);
extern "C" void AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);
extern "C" void AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        unsigned int uiValue;
        int iValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
struct DefArgs1
{
    T _0;                                   // +0x00
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

namespace Instances
{
namespace fl_display
{
class DisplayObject
{
};
}
}

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut)
{
    UnboxValue<T>(arValue, arOut);
}

__forceinline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_display::DisplayObject*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    AS3_Impl_CoerceInternal(&arVM, &AS3_fl_display_DisplayObjectTI, &temp, &arValue);
    arOut = static_cast<Instances::fl_display::DisplayObject*>(temp.value.pObject);
    if ((temp.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(temp.Flags) >> 9) & 1;
        if (bWeak)
            AS3_Value_ReleaseWeakRef(&temp);
        else
            AS3_Value_ReleaseInternal(&temp);
    }
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : pVM(&vm), pResult(&result), m_leading(), a0(da._0)
    {
        if (argc != 0)
            UnboxValue(vm, argv[0], a0);
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    Leading m_leading;                      // +0x10
    T1 a0;                                  // +0x18
};

template class UnboxArgV1<long, Instances::fl_display::DisplayObject*>;
}
}
}

// src: PC_PDB_2019 0x142243450
}   // namespace f4m_142243450

// @f4 0x1422434d0
// Scaleform::GFx::AS3::UnboxArgV1<unsigned long,long>::UnboxArgV1<unsigned long,long>   as3_marshalling.h:2268
namespace f4m_1422434e0 {
struct VM {
};

struct Value {
    unsigned long Flags;
    void* Bonus;
    unsigned long long value;
};

struct DefArgs1 {
    long _0;
};

struct UnboxArgV1 {
    void* vm;
    void* result;
    unsigned int argc;
    unsigned int unk14;
    long a0;
    UnboxArgV1(VM& vm_, Value& result_, unsigned int argc_, Value const* argv_, DefArgs1 const& da);
};

struct CheckResult {
};

CheckResult AS3_Value_Convert2Int32(Value const* self, CheckResult* result, long* out);

// src: PC_PDB_2019 0x1422434e0
UnboxArgV1::UnboxArgV1(VM& vm_, Value& result_, unsigned int argc_, Value const* argv_, DefArgs1 const& da)
{
    vm = &vm_;
    result = &result_;
    argc = 0;
    a0 = da._0;
    if (argc_) {
        CheckResult check;
        AS3_Value_Convert2Int32(argv_, &check, &a0);
    }
}
}   // namespace f4m_1422434e0

// @f4 0x142243520
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array>,Scaleform::GFx::AS3::Instances::fl_geom::Point *>::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::   as3_marshalling.h:2268
namespace f4m_142243530 {

namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" char AS3_fl_geom_PointTI;
extern "C" void AS3_Impl_CoerceInternal(void* apVM, const void* apTypeInfo, void* apResult, const void* apValue);
extern "C" void AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);
extern "C" void AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        unsigned int uiValue;
        int iValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
struct DefArgs1
{
    T _0;                                   // +0x00
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}

    T* pObject;                             // +0x00
};

namespace Instances
{
namespace fl
{
class Array
{
};
}

namespace fl_geom
{
class Point
{
};
}
}

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut)
{
    UnboxValue<T>(arValue, arOut);
}

__forceinline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_geom::Point*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    AS3_Impl_CoerceInternal(&arVM, &AS3_fl_geom_PointTI, &temp, &arValue);
    arOut = static_cast<Instances::fl_geom::Point*>(temp.value.pObject);
    if ((temp.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(temp.Flags) >> 9) & 1;
        if (bWeak)
            AS3_Value_ReleaseWeakRef(&temp);
        else
            AS3_Value_ReleaseInternal(&temp);
    }
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : pVM(&vm), pResult(&result), m_leading(), a0(da._0)
    {
        if (argc != 0)
            UnboxValue(vm, argv[0], a0);
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    Leading m_leading;                      // +0x10
    T1 a0;                                  // +0x18
};

template class UnboxArgV1<SPtr<Instances::fl::Array>, Instances::fl_geom::Point*>;
}
}
}

// src: PC_PDB_2019 0x142243530
}   // namespace f4m_142243530

// @f4 0x1422435b0
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray>,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *>::UnboxArgV1<Scaleform::GFx::AS3::SP   as3_marshalling.h:2268
namespace f4m_1422435c0 {

namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" char AS3_fl_geom_RectangleTI;
extern "C" void AS3_Impl_CoerceInternal(void* apVM, const void* apTypeInfo, void* apResult, const void* apValue);
extern "C" void AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);
extern "C" void AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        unsigned int uiValue;
        int iValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
struct DefArgs1
{
    T _0;                                   // +0x00
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}

    T* pObject;                             // +0x00
};

namespace Instances
{
namespace fl_utils
{
class ByteArray
{
};
}

namespace fl_geom
{
class Rectangle
{
};
}
}

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut)
{
    UnboxValue<T>(arValue, arOut);
}

__forceinline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_geom::Rectangle*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    AS3_Impl_CoerceInternal(&arVM, &AS3_fl_geom_RectangleTI, &temp, &arValue);
    arOut = static_cast<Instances::fl_geom::Rectangle*>(temp.value.pObject);
    if ((temp.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(temp.Flags) >> 9) & 1;
        if (bWeak)
            AS3_Value_ReleaseWeakRef(&temp);
        else
            AS3_Value_ReleaseInternal(&temp);
    }
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : pVM(&vm), pResult(&result), m_leading(), a0(da._0)
    {
        if (argc != 0)
            UnboxValue(vm, argv[0], a0);
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    Leading m_leading;                      // +0x10
    T1 a0;                                  // +0x18
};

template class UnboxArgV1<SPtr<Instances::fl_utils::ByteArray>, Instances::fl_geom::Rectangle*>;
}
}
}

// src: PC_PDB_2019 0x1422435c0
}   // namespace f4m_1422435c0

// @f4 0x1422436f0
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject>,long>::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_disp   as3_marshalling.h:2268
namespace f4m_142243700 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

namespace Scaleform {
namespace GFx {
namespace AS3 {
class VM;

class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    bool Result;
};

class Value
{
public:
    CheckResult Convert2Int32(long& result) const;
};
namespace Instances {
namespace fl_display {
class DisplayObject;
}
}

template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    T* pObject;
};

template <class T>
struct DefArgs1
{
    T _0;
};

template <class R>
class UnboxArgV0
{
public:
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result), r() {}
    VM& vm;
    Value& result;
    R r;
};


template <class R, class T1>
class UnboxArgV1 : public UnboxArgV0<R>
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da);
    T1 a0;
};

// src: PC_PDB_2019 0x142243700
template <>
UnboxArgV1<SPtr<Instances::fl_display::DisplayObject>, long>::UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<long>& da)
    : UnboxArgV0<SPtr<Instances::fl_display::DisplayObject>>(vm, result), a0(da._0)
{
    if (argc != 0)
    {
        argv[0].Convert2Int32(a0);
    }
}
}
}
}
}   // namespace f4m_142243700

// @f4 0x142243740
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject>,Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *>::UnboxArgV1<Scaleform:   as3_marshalling.h:2268
namespace f4m_142243750 {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM { public: char pad00[0xa8]; bool HandleException; };
struct TypeInfo { char pad[1]; };
extern TypeInfo AS3_fl_display_DisplayObjectTI;

class Value
{
public:
    Value() throw() : Flags(0), Bonus(0) {}
    ~Value() throw()
    {
        if (IsRefCounted())
            Release();
    }
    enum KindType { kNamespace = 9 };
    KindType GetKind() const { return KindType(Flags & 0x1F); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            AS3_Value_ReleaseInternal();
    }
    void AS3_Value_ReleaseInternal() throw();

    unsigned long Flags;
    void* Bonus;
    void* object;
    void* extra;
private:
    void ReleaseWeakRef() throw();
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value) throw();
}

namespace Instances { namespace fl_display { class DisplayObject; } }

template <class T> struct DefArgs1 { T _0; };

template <class T>
class SPtr
{
public:
    SPtr() throw() : pObject(0) {}
    T* pObject;
};

template <class T0, class T1> class UnboxArgV1;

template <>
class UnboxArgV1<SPtr<Instances::fl_display::DisplayObject>, Instances::fl_display::DisplayObject*>
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<Instances::fl_display::DisplayObject*>& da);
    VM& vm;
    Value& result;
    SPtr<Instances::fl_display::DisplayObject> r;
    Instances::fl_display::DisplayObject* a0;
};

// src: PC_PDB_2019 0x142243750
UnboxArgV1<SPtr<Instances::fl_display::DisplayObject>, Instances::fl_display::DisplayObject*>::UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<Instances::fl_display::DisplayObject*>& da)
    : vm(vm), result(result), a0(da._0)
{
    if (argc > 0)
    {
        Value r;
        Impl::CoerceInternal(vm, AS3_fl_display_DisplayObjectTI, r, argv[0]);
        a0 = (Instances::fl_display::DisplayObject*)r.object;
    }
}

}}}
}   // namespace f4m_142243750

// @f4 0x142243800
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object>,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *>::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scalef   as3_marshalling.h:2268
namespace f4m_142243810 {

namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" char AS3_fl_geom_RectangleTI;
extern "C" void AS3_Impl_CoerceInternal(void* apVM, const void* apTypeInfo, void* apResult, const void* apValue);
extern "C" void AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);
extern "C" void AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        unsigned int uiValue;
        int iValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
struct DefArgs1
{
    T _0;                                   // +0x00
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}

    T* pObject;                             // +0x00
};

namespace Instances
{
namespace fl
{
class Object
{
};
}

namespace fl_geom
{
class Rectangle
{
};
}
}

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut)
{
    UnboxValue<T>(arValue, arOut);
}

__forceinline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_geom::Rectangle*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    AS3_Impl_CoerceInternal(&arVM, &AS3_fl_geom_RectangleTI, &temp, &arValue);
    arOut = static_cast<Instances::fl_geom::Rectangle*>(temp.value.pObject);
    if ((temp.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(temp.Flags) >> 9) & 1;
        if (bWeak)
            AS3_Value_ReleaseWeakRef(&temp);
        else
            AS3_Value_ReleaseInternal(&temp);
    }
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : pVM(&vm), pResult(&result), m_leading(), a0(da._0)
    {
        if (argc != 0)
            UnboxValue(vm, argv[0], a0);
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    Leading m_leading;                      // +0x10
    T1 a0;                                  // +0x18
};

template class UnboxArgV1<SPtr<Instances::fl::Object>, Instances::fl_geom::Rectangle*>;
}
}
}

// src: PC_PDB_2019 0x142243810
}   // namespace f4m_142243810

// @f4 0x142243890
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Point>,Scaleform::GFx::AS3::Instances::fl_geom::Point *>::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scalef   as3_marshalling.h:2268
namespace f4m_1422438a0 {

namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" char AS3_fl_geom_PointTI;
extern "C" void AS3_Impl_CoerceInternal(void* apVM, const void* apTypeInfo, void* apResult, const void* apValue);
extern "C" void AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);
extern "C" void AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        unsigned int uiValue;
        int iValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
struct DefArgs1
{
    T _0;                                   // +0x00
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}

    T* pObject;                             // +0x00
};

namespace Instances
{
namespace fl
{
class Array
{
};
}

namespace fl_geom
{
class Point
{
};
}
}

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut)
{
    UnboxValue<T>(arValue, arOut);
}

__forceinline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_geom::Point*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    AS3_Impl_CoerceInternal(&arVM, &AS3_fl_geom_PointTI, &temp, &arValue);
    arOut = static_cast<Instances::fl_geom::Point*>(temp.value.pObject);
    if ((temp.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(temp.Flags) >> 9) & 1;
        if (bWeak)
            AS3_Value_ReleaseWeakRef(&temp);
        else
            AS3_Value_ReleaseInternal(&temp);
    }
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : pVM(&vm), pResult(&result), m_leading(), a0(da._0)
    {
        if (argc != 0)
            UnboxValue(vm, argv[0], a0);
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    Leading m_leading;                      // +0x10
    T1 a0;                                  // +0x18
};

template class UnboxArgV1<SPtr<Instances::fl_geom::Point>, Instances::fl_geom::Point*>;
}
}
}

// src: PC_PDB_2019 0x1422438a0
}   // namespace f4m_1422438a0

// @f4 0x142243920
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Point>,Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *>::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Sca   as3_marshalling.h:2268
namespace f4m_142243930 {

namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" char AS3_fl_geom_Vector3DTI;
extern "C" void AS3_Impl_CoerceInternal(void* apVM, const void* apTypeInfo, void* apResult, const void* apValue);
extern "C" void AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);
extern "C" void AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        unsigned int uiValue;
        int iValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
struct DefArgs1
{
    T _0;                                   // +0x00
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}

    T* pObject;                             // +0x00
};

namespace Instances
{
namespace fl
{
class Array
{
};
}

namespace fl_geom
{
class Point
{
};
class Vector3D
{
};
}
}

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut)
{
    UnboxValue<T>(arValue, arOut);
}

__forceinline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_geom::Vector3D*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    AS3_Impl_CoerceInternal(&arVM, &AS3_fl_geom_Vector3DTI, &temp, &arValue);
    arOut = static_cast<Instances::fl_geom::Vector3D*>(temp.value.pObject);
    if ((temp.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(temp.Flags) >> 9) & 1;
        if (bWeak)
            AS3_Value_ReleaseWeakRef(&temp);
        else
            AS3_Value_ReleaseInternal(&temp);
    }
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : pVM(&vm), pResult(&result), m_leading(), a0(da._0)
    {
        if (argc != 0)
            UnboxValue(vm, argv[0], a0);
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    Leading m_leading;                      // +0x10
    T1 a0;                                  // +0x18
};

template class UnboxArgV1<SPtr<Instances::fl_geom::Point>, Instances::fl_geom::Vector3D*>;
}
}
}

// src: PC_PDB_2019 0x142243930
}   // namespace f4m_142243930

// @f4 0x1422439b0
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle>,unsigned long>::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_ge   as3_marshalling.h:2268
namespace f4m_1422439c0 {
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			class VM;
			namespace Instances { namespace fl_geom { class Rectangle; } }

			class CheckResult
			{
			public:
				CheckResult(bool r) : Result(r) {}
				bool Result;
			};

			class Value
			{
			public:
				CheckResult Convert2UInt32(unsigned long& result) const;
				uint8_t raw[0x20];
			};

			template <class T>
			class SPtr
			{
			public:
				SPtr() : pObject(0) {}
				T* pObject;
			};

			template <class T1>
			struct DefArgs1
			{
				T1 _1;
			};

			template <class R, class A1>
			class UnboxArgV1
			{
			public:
				UnboxArgV1(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs1<A1>& da);

				VM& Vm;         // 00
				Value& Result;  // 08
				R r;            // 10
				A1 _1;          // 18
			};

			// src: PC_PDB_2019 0x1422439c0
			template <>
			UnboxArgV1<SPtr<Instances::fl_geom::Rectangle>, unsigned long>::UnboxArgV1(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs1<unsigned long>& da)
				: Vm(vm), Result(result), r(), _1(da._1)
			{
				if (argc > 0)
					argv[0].Convert2UInt32(_1);
			}
		}
	}
}
}   // namespace f4m_1422439c0

// @f4 0x142243a90
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle>,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *>::UnboxArgV1<Scaleform::GFx::AS3::SPt   as3_marshalling.h:2268
namespace f4m_142243aa0 {

namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" char AS3_fl_geom_RectangleTI;
extern "C" void AS3_Impl_CoerceInternal(void* apVM, const void* apTypeInfo, void* apResult, const void* apValue);
extern "C" void AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);
extern "C" void AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        unsigned int uiValue;
        int iValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
struct DefArgs1
{
    T _0;                                   // +0x00
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}

    T* pObject;                             // +0x00
};

namespace Instances
{
namespace fl_geom
{
class Rectangle
{
};
}
}

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut)
{
    UnboxValue<T>(arValue, arOut);
}

__forceinline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_geom::Rectangle*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    AS3_Impl_CoerceInternal(&arVM, &AS3_fl_geom_RectangleTI, &temp, &arValue);
    arOut = static_cast<Instances::fl_geom::Rectangle*>(temp.value.pObject);
    if ((temp.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(temp.Flags) >> 9) & 1;
        if (bWeak)
            AS3_Value_ReleaseWeakRef(&temp);
        else
            AS3_Value_ReleaseInternal(&temp);
    }
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : pVM(&vm), pResult(&result), m_leading(), a0(da._0)
    {
        if (argc != 0)
            UnboxValue(vm, argv[0], a0);
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    Leading m_leading;                      // +0x10
    T1 a0;                                  // +0x18
};

template class UnboxArgV1<SPtr<Instances::fl_geom::Rectangle>, Instances::fl_geom::Rectangle*>;
}
}
}

// src: PC_PDB_2019 0x142243aa0
}   // namespace f4m_142243aa0

// @f4 0x142243b20
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D>,Scaleform::GFx::AS3::Instances::fl_geom::Point *>::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Sca   as3_marshalling.h:2268
namespace f4m_142243b30 {

namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" char AS3_fl_geom_PointTI;
extern "C" void AS3_Impl_CoerceInternal(void* apVM, const void* apTypeInfo, void* apResult, const void* apValue);
extern "C" void AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);
extern "C" void AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        unsigned int uiValue;
        int iValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
struct DefArgs1
{
    T _0;                                   // +0x00
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}

    T* pObject;                             // +0x00
};

namespace Instances
{
namespace fl_geom
{
class Point
{
};
class Vector3D
{
};
}
}

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut)
{
    UnboxValue<T>(arValue, arOut);
}

__forceinline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_geom::Point*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    AS3_Impl_CoerceInternal(&arVM, &AS3_fl_geom_PointTI, &temp, &arValue);
    arOut = static_cast<Instances::fl_geom::Point*>(temp.value.pObject);
    if ((temp.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(temp.Flags) >> 9) & 1;
        if (bWeak)
            AS3_Value_ReleaseWeakRef(&temp);
        else
            AS3_Value_ReleaseInternal(&temp);
    }
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : pVM(&vm), pResult(&result), m_leading(), a0(da._0)
    {
        if (argc != 0)
            UnboxValue(vm, argv[0], a0);
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    Leading m_leading;                      // +0x10
    T1 a0;                                  // +0x18
};

template class UnboxArgV1<SPtr<Instances::fl_geom::Vector3D>, Instances::fl_geom::Point*>;
}
}
}

// src: PC_PDB_2019 0x142243b30
}   // namespace f4m_142243b30

// @f4 0x142243bb0
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint>,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *>::UnboxArgV1<Scaleform::GFx::AS3::SP   as3_marshalling.h:2268
namespace f4m_142243bc0 {

namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" char AS3_fl_geom_RectangleTI;
extern "C" void AS3_Impl_CoerceInternal(void* apVM, const void* apTypeInfo, void* apResult, const void* apValue);
extern "C" void AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);
extern "C" void AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        unsigned int uiValue;
        int iValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
struct DefArgs1
{
    T _0;                                   // +0x00
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}

    T* pObject;                             // +0x00
};

namespace Instances
{
namespace fl_vec
{
class Vector_uint
{
};
}

namespace fl_geom
{
class Rectangle
{
};
}
}

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut)
{
    UnboxValue<T>(arValue, arOut);
}

__forceinline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_geom::Rectangle*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    AS3_Impl_CoerceInternal(&arVM, &AS3_fl_geom_RectangleTI, &temp, &arValue);
    arOut = static_cast<Instances::fl_geom::Rectangle*>(temp.value.pObject);
    if ((temp.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(temp.Flags) >> 9) & 1;
        if (bWeak)
            AS3_Value_ReleaseWeakRef(&temp);
        else
            AS3_Value_ReleaseInternal(&temp);
    }
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : pVM(&vm), pResult(&result), m_leading(), a0(da._0)
    {
        if (argc != 0)
            UnboxValue(vm, argv[0], a0);
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    Leading m_leading;                      // +0x10
    T1 a0;                                  // +0x18
};

template class UnboxArgV1<SPtr<Instances::fl_vec::Vector_uint>, Instances::fl_geom::Rectangle*>;
}
}
}

// src: PC_PDB_2019 0x142243bc0
}   // namespace f4m_142243bc0

// @f4 0x142243c40
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Instances::fl_display::BitmapData *>::UnboxArgV1<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Instances::fl_display::   as3_marshalling.h:2268
namespace f4m_142243c50 {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM { public: char pad00[0xa8]; bool HandleException; };
struct TypeInfo { char pad[1]; };
extern TypeInfo AS3_fl_display_BitmapDataTI;

class Value
{
public:
    Value() throw() : Flags(0), Bonus(0) {}
    ~Value() throw()
    {
        if (IsRefCounted())
            Release();
    }
    enum KindType { kNamespace = 9 };
    KindType GetKind() const { return KindType(Flags & 0x1F); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            AS3_Value_ReleaseInternal();
    }
    void AS3_Value_ReleaseInternal() throw();

    unsigned long Flags;
    void* Bonus;
    void* object;
    void* extra;
private:
    void ReleaseWeakRef() throw();
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value) throw();
}

namespace Instances { namespace fl_display { class BitmapData; } }

template <class T> struct DefArgs1 { T _0; };

template <class T0, class T1> class UnboxArgV1;

template <>
class UnboxArgV1<Value, Instances::fl_display::BitmapData*>
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<Instances::fl_display::BitmapData*>& da);
    VM& vm;
    Value& result;
    Instances::fl_display::BitmapData* a0;
};

// src: PC_PDB_2019 0x142243c50
UnboxArgV1<Value, Instances::fl_display::BitmapData*>::UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<Instances::fl_display::BitmapData*>& da)
    : vm(vm), result(result), a0(da._0)
{
    if (argc > 0)
    {
        Value r;
        Impl::CoerceInternal(vm, AS3_fl_display_BitmapDataTI, r, argv[0]);
        a0 = (Instances::fl_display::BitmapData*)r.object;
    }
}

}}}
}   // namespace f4m_142243c50

// @f4 0x142243cd0
// Scaleform::GFx::AS3::UnboxArgV1<bool,Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *>::UnboxArgV1<bool,Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *>   as3_marshalling.h:2268
namespace f4m_142243ce0 {
extern const unsigned char AS3_fl_display_DisplayObjectTI[];

// src: PDB 1.10.155 - Scaleform::GFx::AS3::Value
struct AS3Value
{
    int Flags;         // 0x0
    int pad_04;        // 0x4
    void* pWeakProxy;  // 0x8
    union
    {
        struct
        {
            void* VStr;  // 0x10
            void* VObj;  // 0x18
        } VS;
        double VNumber;  // 0x10
    } value;
};

// src: PDB 1.10.155 - Scaleform::GFx::AS3::DefArgs1<DisplayObject*>
struct DefArgs1_DisplayObjectPtr
{
    void* _0;  // 0x0
};

// src: PDB 1.10.155 - Scaleform::GFx::AS3::UnboxArgV1<bool, DisplayObject*>
struct UnboxArgV1_bool_DisplayObjectPtr
{
    void* Vm;     // 0x0
    AS3Value* Result;  // 0x8
    bool r;       // 0x10
    void* a0;     // 0x18
};

extern "C" void* AS3_Impl_CoerceInternal(void* vm, const unsigned char* typeInfo, AS3Value* result, const AS3Value* from);
extern "C" void AS3_Value_ReleaseInternal(AS3Value* value);
extern "C" void AS3_Value_ReleaseWeakRef(AS3Value* value);

// Scaleform::GFx::AS3::UnboxArgV1<bool,Scaleform::GFx::AS3::Instances::fl_display::DisplayObject*>::UnboxArgV1  // src: PDB 1.10.155
UnboxArgV1_bool_DisplayObjectPtr* AS3_UnboxArgV1_ctor_6(UnboxArgV1_bool_DisplayObjectPtr* this_ptr,
                                                 void* vm,
                                                 AS3Value* result,
                                                 unsigned int argc,
                                                 const AS3Value* argv,
                                                 const DefArgs1_DisplayObjectPtr* da)
{
    this_ptr->Vm = vm;
    this_ptr->Result = result;
    this_ptr->r = false;
    this_ptr->a0 = da->_0;
    if (argc != 0)
    {
        AS3Value to;
        to.Flags = 0;
        to.pWeakProxy = nullptr;
        AS3_Impl_CoerceInternal(vm, AS3_fl_display_DisplayObjectTI, &to, argv);
        int flags = to.Flags;
        this_ptr->a0 = to.value.VS.VStr;
        if ((flags & 0x1f) > 9)
        {
            if (((unsigned char)((unsigned int)flags >> 9)) & 1)
                AS3_Value_ReleaseWeakRef(&to);
            else
                AS3_Value_ReleaseInternal(&to);
        }
    }
    return this_ptr;
}
}   // namespace f4m_142243ce0

// @f4 0x142243d60
// Scaleform::GFx::AS3::UnboxArgV1<bool,Scaleform::GFx::AS3::Instances::fl_geom::Point *>::UnboxArgV1<bool,Scaleform::GFx::AS3::Instances::fl_geom::Point *>   as3_marshalling.h:2268
namespace f4m_142243d70 {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM { public: char pad00[0xa8]; bool HandleException; };
struct TypeInfo { char pad[1]; };
extern TypeInfo AS3_fl_geom_PointTI;

class Value
{
public:
    Value() throw() : Flags(0), Bonus(0) {}
    ~Value() throw()
    {
        if (IsRefCounted())
            Release();
    }
    enum KindType { kNamespace = 9 };
    KindType GetKind() const { return KindType(Flags & 0x1F); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            AS3_Value_ReleaseInternal();
    }
    void AS3_Value_ReleaseInternal() throw();

    unsigned long Flags;
    void* Bonus;
    void* object;
    void* extra;
private:
    void ReleaseWeakRef() throw();
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value) throw();
}

namespace Instances { namespace fl_geom { class Point; } }

template <class T> struct DefArgs1 { T _0; };

template <class T0, class T1> class UnboxArgV1;

template <>
class UnboxArgV1<bool, Instances::fl_geom::Point*>
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<Instances::fl_geom::Point*>& da);
    VM& vm;
    Value& result;
    bool flag;
    Instances::fl_geom::Point* a0;
};

// src: PC_PDB_2019 0x142243d70
UnboxArgV1<bool, Instances::fl_geom::Point*>::UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<Instances::fl_geom::Point*>& da)
    : vm(vm), result(result), flag(false), a0(da._0)
{
    if (argc > 0)
    {
        Value r;
        Impl::CoerceInternal(vm, AS3_fl_geom_PointTI, r, argv[0]);
        a0 = (Instances::fl_geom::Point*)r.object;
    }
}

}}}
}   // namespace f4m_142243d70

// @f4 0x142243df0
// Scaleform::GFx::AS3::UnboxArgV2<Scaleform::GFx::AS3::Value const ,long,long>::UnboxArgV2<Scaleform::GFx::AS3::Value const ,long,long>   as3_marshalling.h:2342
namespace f4m_142243e00 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    unsigned char m18; // +0x18
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
};

struct Object3
{
    int m0; // +0x0
};

struct Object4
{
    int m0; // +0x0
};

struct Object5
{
    uint8_t pad0[0xa8];
    unsigned char ma8; // +0xa8
};

struct Object6
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct StackObj58
{
};

void AS3_Value_Convert2Int32(void*, void*, void*);

Object* AS3_UnboxArgV2_ctor_9(Object* apArg1, Object5* apArg2, void* apArg3, int apArg4, Object6* apArg5, Object2* apArg6)
{
    StackObj58 tmp;
    apArg1->m8 = apArg3;
    apArg1->m0 = apArg2;
    Object3* sub = (Object3*)&apArg1->m10;
    sub->m0 = apArg6->m0;
    if (apArg4 != 0)
    {
        AS3_Value_Convert2Int32(apArg5, &tmp, sub);
    }
    Object4* sub2 = (Object4*)&apArg1->m18;
    sub2->m0 = apArg6->m4;
    if (apArg2->ma8 == 0 && (unsigned int)apArg4 > 1)
    {
        AS3_Value_Convert2Int32(&apArg5->m20, &tmp, sub2);
    }
    return apArg1;
}
}   // namespace f4m_142243e00

// @f4 0x142243e80
// Scaleform::GFx::AS3::UnboxArgV2<Scaleform::GFx::AS3::Value const ,long,unsigned long>::UnboxArgV2<Scaleform::GFx::AS3::Value const ,long,unsigned long>   as3_marshalling.h:2342
namespace f4m_142243e90 {
extern "C" void* AS3_Value_Convert2Int32(const void* apValue, void* apCheckResult, long* apiValue);
extern "C" void* AS3_Value_Convert2UInt32(const void* apValue, void* apCheckResult, unsigned long* apuiValue);
extern "C" void* AS3_Value_Convert2Number(const void* apValue, void* apCheckResult, double* apdValue);
extern "C" bool AS3_Value_Convert2Boolean(const void* apValue);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        unsigned int uiValue;
        int iValue;
        double dValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
struct DefArgs1
{
    T _0;                                   // +0x00
};

template <class T, class U>
struct DefArgs2 : DefArgs1<T>
{
    U _1;                                   // +0x04
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<long>(const Value& arValue, long& arOut)
{
    CheckResult check;
    AS3_Value_Convert2Int32(&arValue, &check, &arOut);
}

template <>
inline void UnboxValue<unsigned long>(const Value& arValue, unsigned long& arOut)
{
    CheckResult check;
    AS3_Value_Convert2UInt32(&arValue, &check, &arOut);
}

template <>
inline void UnboxValue<double>(const Value& arValue, double& arOut)
{
    CheckResult check;
    AS3_Value_Convert2Number(&arValue, &check, &arOut);
}

template <>
inline void UnboxValue<bool>(const Value& arValue, bool& arOut)
{
    arOut = AS3_Value_Convert2Boolean(&arValue);
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : pVM(&vm), pResult(&result), a0(da._0)
    {
        if (argc != 0)
            UnboxValue<T1>(argv[0], a0);
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    T1 a0;                                  // +0x10
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da)
        : UnboxArgV1<Leading, T1>(vm, result, argc, argv, da), a1(da._1)
    {
        if (!vm.HandleException && argc > 1)
            UnboxValue<T2>(argv[1], a1);
    }

    T2 a1;                                  // +0x18
};

template class UnboxArgV2<const Value, long, bool>;
template class UnboxArgV2<const Value, long, unsigned long>;
}
}
}

// src: PC_PDB_2019 0x142243e90
}   // namespace f4m_142243e90

// @f4 0x142243f10
// Scaleform::GFx::AS3::UnboxArgV2<Scaleform::GFx::AS3::Value const ,long,bool>::UnboxArgV2<Scaleform::GFx::AS3::Value const ,long,bool>   as3_marshalling.h:2342
namespace f4m_142243f20 {
extern "C" void* AS3_Value_Convert2Int32(const void* apValue, void* apCheckResult, long* apiValue);
extern "C" bool AS3_Value_Convert2Boolean(const void* apValue);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        unsigned int uiValue;
        int iValue;
        double dValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
struct DefArgs1
{
    T _0;                                   // +0x00
};

template <class T, class U>
struct DefArgs2 : DefArgs1<T>
{
    U _1;                                   // +0x04
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<long>(const Value& arValue, long& arOut)
{
    CheckResult check;
    AS3_Value_Convert2Int32(&arValue, &check, &arOut);
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : pVM(&vm), pResult(&result), a0(da._0)
    {
        if (argc != 0)
            UnboxValue<T1>(argv[0], a0);
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    T1 a0;                                  // +0x10
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da)
        : UnboxArgV1<Leading, T1>(vm, result, argc, argv, da), a1(da._1)
    {
        if (!vm.HandleException && argc > 1)
            a1 = AS3_Value_Convert2Boolean(&argv[1]);
    }

    T2 a1;                                  // +0x18
};

template class UnboxArgV2<const Value, long, bool>;
}
}
}

// src: PC_PDB_2019 0x142243f20
}   // namespace f4m_142243f20

// @f4 0x142243f90
// Scaleform::GFx::AS3::UnboxArgV2<Scaleform::GFx::AS3::Value const ,unsigned long,double>::UnboxArgV2<Scaleform::GFx::AS3::Value const ,unsigned long,double>   as3_marshalling.h:2342
namespace f4m_142243fa0 {
struct Object_142243fa0
{
    uint8_t unk00[0xa8];           
    uint8_t flagA8;                
};

struct Extra_142243fa0
{
    uint32_t value00;              
    uint32_t unk04;                
    uint64_t value08;              
};

struct Slot_142243fa0
{
    uint8_t unk00[0x20];           
};

struct Context_142243fa0
{
    uint8_t unk00[0x20];           
    Slot_142243fa0 slot;           
};

struct Result_142243fa0
{
    Object_142243fa0* object;      
    void* provider;                
    uint32_t value10;              
    uint64_t value18;              
};

void AS3_Value_Convert2UInt32(Context_142243fa0* context, uint32_t* scratch, uint32_t* value);
uint8_t* AS3_Value_Convert2Number(Slot_142243fa0* slot, uint32_t* scratch, uint64_t* value);

Result_142243fa0* AS3_UnboxArgV2_ctor_10(Result_142243fa0* result, Object_142243fa0* object, void* provider, uint32_t count, Context_142243fa0* context, Extra_142243fa0* extra)
{
    uint32_t scratch;

    result->provider = provider;
    result->object = object;
    result->value10 = extra->value00;

    if (count != 0)
        AS3_Value_Convert2UInt32(context, &scratch, &result->value10);

    result->value18 = extra->value08;

    if (object->flagA8 == 0 && count > 1)
        AS3_Value_Convert2Number(&context->slot, &scratch, &result->value18);

    return result;
}
}   // namespace f4m_142243fa0

// @f4 0x142244020
// Scaleform::GFx::AS3::UnboxArgV2<Scaleform::GFx::AS3::Value const ,double,double>::UnboxArgV2<Scaleform::GFx::AS3::Value const ,double,double>   as3_marshalling.h:2342
namespace f4m_142244030 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    unsigned char m18; // +0x18
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object3
{
    void* m0; // +0x0
};

struct Object4
{
    void* m0; // +0x0
};

struct Object5
{
    uint8_t pad0[0xa8];
    unsigned char ma8; // +0xa8
};

struct Object6
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct StackObj58
{
};

void AS3_Value_Convert2Number(void*, void*, void*);

Object* AS3_UnboxArgV2_ctor_11(Object* apArg1, Object5* apArg2, void* apArg3, int apArg4, Object6* apArg5, Object2* apArg6)
{
    StackObj58 tmp;
    apArg1->m8 = apArg3;
    apArg1->m0 = apArg2;
    Object3* sub = (Object3*)&apArg1->m10;
    sub->m0 = apArg6->m0;
    if (apArg4 != 0)
    {
        AS3_Value_Convert2Number(apArg5, &tmp, sub);
    }
    Object4* sub2 = (Object4*)&apArg1->m18;
    sub2->m0 = apArg6->m8;
    if (apArg2->ma8 == 0 && (unsigned int)apArg4 > 1)
    {
        AS3_Value_Convert2Number(&apArg5->m20, &tmp, sub2);
    }
    return apArg1;
}
}   // namespace f4m_142244030

// @f4 0x142244410
// Scaleform::GFx::AS3::UnboxArgV2<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *,long>::UnboxArgV2<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::I   as3_marshalling.h:2342
namespace f4m_142244420 {
namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" char AS3_fl_display_DisplayObjectTI;
extern "C" void* AS3_Value_Convert2Int32(const void* apValue, void* apCheckResult, long* apiValue);
extern "C" void AS3_Impl_CoerceInternal(void* apVM, const void* apTypeInfo, void* apResult, const void* apValue);
extern "C" void AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);
extern "C" void AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        long lValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
struct DefArgs1
{
    T _0;                                   // +0x00
};

template <class T, class U>
struct DefArgs2 : DefArgs1<T>
{
    U _1;                                   // +0x04
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<long>(const Value& arValue, long& arOut)
{
    CheckResult check;
    AS3_Value_Convert2Int32(&arValue, &check, &arOut);
}

namespace Instances
{
namespace fl_display
{
class DisplayObject
{
};
}
}

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut)
{
    UnboxValue<T>(arValue, arOut);
}

inline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_display::DisplayObject*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    AS3_Impl_CoerceInternal(&arVM, &AS3_fl_display_DisplayObjectTI, &temp, &arValue);
    arOut = static_cast<Instances::fl_display::DisplayObject*>(temp.value.pObject);
    if ((temp.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(temp.Flags) >> 9) & 1;
        if (bWeak)
            AS3_Value_ReleaseWeakRef(&temp);
        else
            AS3_Value_ReleaseInternal(&temp);
    }
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1() {}
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : pVM(&vm), pResult(&result), a0(da._0)
    {
        if (argc != 0)
            UnboxValue(vm, argv[0], a0);
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    T1 a0;                                  // +0x10
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da)
    {
        this->pVM = &vm;
        this->pResult = &result;
        this->a0 = da._0;
        if (argc != 0)
            UnboxValue(vm, argv[0], this->a0);
        a1 = da._1;
        if (!vm.HandleException && argc > 1)
            UnboxValue(vm, argv[1], a1);
    }

    T2 a1;                                  // +0x18
};

template class UnboxArgV2<const Value, Instances::fl_display::DisplayObject*, long>;
}
}
}

// src: PC_PDB_2019 0x142244420
}   // namespace f4m_142244420

// @f4 0x142244840
// Scaleform::GFx::AS3::UnboxArgV2<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *,unsigned long>::UnboxArgV2<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3:   as3_marshalling.h:2342
namespace f4m_142244850 {
namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" char AS3_fl_geom_RectangleTI;
extern "C" void* AS3_Value_Convert2UInt32(const void* apValue, void* apCheckResult, unsigned long* apuiValue);
extern "C" void AS3_Impl_CoerceInternal(void* apVM, const void* apTypeInfo, void* apResult, const void* apValue);
extern "C" void AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);
extern "C" void AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        unsigned long ulValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
struct DefArgs1
{
    T _0;                                   // +0x00
};

template <class T, class U>
struct DefArgs2 : DefArgs1<T>
{
    U _1;                                   // +0x04
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<unsigned long>(const Value& arValue, unsigned long& arOut)
{
    CheckResult check;
    AS3_Value_Convert2UInt32(&arValue, &check, &arOut);
}

namespace Instances
{
namespace fl_geom
{
class Rectangle
{
};
}
}

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut)
{
    UnboxValue<T>(arValue, arOut);
}

inline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_geom::Rectangle*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    AS3_Impl_CoerceInternal(&arVM, &AS3_fl_geom_RectangleTI, &temp, &arValue);
    arOut = static_cast<Instances::fl_geom::Rectangle*>(temp.value.pObject);
    if ((temp.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(temp.Flags) >> 9) & 1;
        if (bWeak)
            AS3_Value_ReleaseWeakRef(&temp);
        else
            AS3_Value_ReleaseInternal(&temp);
    }
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1() {}
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : pVM(&vm), pResult(&result), a0(da._0)
    {
        if (argc != 0)
            UnboxValue(vm, argv[0], a0);
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    T1 a0;                                  // +0x10
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da)
    {
        this->pVM = &vm;
        this->pResult = &result;
        this->a0 = da._0;
        if (argc != 0)
            UnboxValue(vm, argv[0], this->a0);
        a1 = da._1;
        if (!vm.HandleException && argc > 1)
            UnboxValue(vm, argv[1], a1);
    }

    T2 a1;                                  // +0x18
};

template class UnboxArgV2<const Value, Instances::fl_geom::Rectangle*, unsigned long>;
}
}
}

// src: PC_PDB_2019 0x142244850
}   // namespace f4m_142244850

// @f4 0x142244eb0
// Scaleform::GFx::AS3::UnboxArgV2<Scaleform::GFx::AS3::Value const ,bool,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *>::UnboxArgV2<Scaleform::GFx::AS3::Value const ,bool,Scaleform::GFx::AS3::Ins   as3_marshalling.h:2342
namespace f4m_142244ec0 {
namespace Scaleform { namespace GFx { namespace AS3 {

class Value;

// src: Scaleform SDK (Value::ReleaseInternal)
void AS3_Value_ReleaseInternal(Value* value) throw();

// src: Scaleform SDK (AS3::Value: kind in the low 5 bits of the flags, weak-reference bit 9, then the payload)
class Value
{
public:
    Value() : flags(0), pWeakProxy(0) {}
    ~Value() throw()
    {
        if ((int)kind > 9) {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                AS3_Value_ReleaseInternal(this);
        }
    }

    bool IsWeakRef() const { return weakRef != 0; }
    void* GetObject() const { return pObject; }
    bool Convert2Boolean() const;

private:
    void ReleaseWeakRef() throw();

    union
    {
        unsigned int flags;     // 00
        struct
        {
            unsigned int kind : 5;
            unsigned int unknown : 4;
            unsigned int weakRef : 1;
        };
    };
    void* pWeakProxy;       // 08
    void* pObject;          // 10
    void* pExtra;           // 18
};

struct TypeInfo;
class VM;

namespace Impl {
// src: Scaleform SDK (Impl::CoerceInternal)
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value) throw();
}

namespace Instances { namespace fl_geom { class Rectangle; } }

// src: Scaleform SDK (fl_geom::RectangleTI)
extern const TypeInfo AS3_fl_geom_RectangleTI;

// src: PC_PDB_2019 (Scaleform::GFx::AS3::VM, reduced to the member used here)
class VM
{
public:
    bool IsException() const { return HandleException; }

    char unk000[0xa8];
    bool HandleException;   // a8
};

// src: Scaleform SDK (DefArgs1<T1> / DefArgs2<T1, T2>: default argument values)
template <class T1>
struct DefArgs1
{
    T1 _1;   // 00
};

template <class T1, class T2>
struct DefArgs2 : public DefArgs1<T1>
{
    T2 _2;   // 08
};

// src: Scaleform SDK (UnboxArgV1<R, T1>: reads the first native argument, keeping the default when it is missing)
template <class R, class T1>
struct UnboxArgV1
{
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da) :
        vm(vm),
        Result(result),
        _1(da._1)
    {
        if (argc > 0)
            _1 = argv[0].Convert2Boolean();
    }

    VM& vm;           // 00
    Value& Result;    // 08
    T1 _1;            // 10
};

// src: Scaleform SDK (UnboxArgV2<R, T1, T2>: also reads the second argument)
template <class R, class T1, class T2>
struct UnboxArgV2 : public UnboxArgV1<R, T1>
{
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);

    T2 _2;            // 18
};

// src: PC_PDB_2019 0x142244ec0
template <>
UnboxArgV2<const Value, bool, Instances::fl_geom::Rectangle*>::UnboxArgV2(
    VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<bool, Instances::fl_geom::Rectangle*>& da) :
    UnboxArgV1<const Value, bool>(vm, result, argc, argv, da),
    _2(da._2)
{
    if (!vm.IsException() && argc > 1) {
        Value v;
        Impl::CoerceInternal(vm, AS3_fl_geom_RectangleTI, v, argv[1]);
        _2 = static_cast<Instances::fl_geom::Rectangle*>(v.GetObject());
    }
}

}}}   // Scaleform::GFx::AS3
}   // namespace f4m_142244ec0

// @f4 0x1422450b0
// Scaleform::GFx::AS3::UnboxArgV2<unsigned long,long,long>::UnboxArgV2<unsigned long,long,long>   as3_marshalling.h:2342
namespace f4m_1422450c0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    uint8_t pad14[0x4];
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    unsigned char m20; // +0x20
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
};

struct Object3
{
    int m0; // +0x0
};

struct Object4
{
    int m0; // +0x0
};

struct Object5
{
    uint8_t pad0[0xa8];
    unsigned char ma8; // +0xa8
};

struct Object6
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct StackObj58
{
};

void AS3_Value_Convert2Int32(void*, void*, void*);

Object* AS3_UnboxArgV2_ctor_13(Object* vm, Object5* a_result, void* argc, int argv, Object6* da, Object2* apArg6)
{
    StackObj58 tmp;
    vm->m8 = argc;
    vm->m0 = a_result;
    vm->m10 = 0;
    Object3* sub = (Object3*)&vm->m18;
    sub->m0 = apArg6->m0;
    if (argv != 0)
    {
        AS3_Value_Convert2Int32(da, &tmp, sub);
    }
    Object4* sub2 = (Object4*)&vm->m20;
    sub2->m0 = apArg6->m4;
    if (a_result->ma8 == 0 && (unsigned int)argv > 1)
    {
        AS3_Value_Convert2Int32(&da->m20, &tmp, sub2);
    }
    return vm;
}
}   // namespace f4m_1422450c0

// @f4 0x142245140
// Scaleform::GFx::AS3::UnboxArgV2<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject>,Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *,long>::UnboxArgV2<Scale   as3_marshalling.h:2342
namespace f4m_142245150 {

namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }
namespace Scaleform { namespace GFx { class ASString; } }

extern "C" char AS3_fl_display_DisplayObjectTI;
extern "C" void* AS3_Value_Convert2Int32(const void* apValue, void* apCheckResult, long* apiValue);
extern "C" void AS3_Impl_CoerceInternal(void* apVM, const void* apTypeInfo, void* apResult, const void* apValue);
extern "C" void AS3_Value_Convert2String(const void* apValue, void* apCheckResult, Scaleform::GFx::ASString* apString);
extern "C" void AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);
extern "C" void AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);

namespace Scaleform
{
namespace GFx
{
class StringManager;

class ASStringNode
{
public:
    void ReleaseNode();

    unsigned char m_pad_0000[8];            // +0x00
    StringManager* pManager;                // +0x08
    unsigned char m_pad_0010[8];            // +0x10
    int RefCount;                           // +0x18
};

class StringManager
{
public:
    unsigned char m_pad_0000[0x68];         // +0x00
    ASStringNode EmptyStringNode;           // +0x68
};

class ASString
{
public:
    ASString() : pNode(0) {}
    ASString(const ASString& arOther) : pNode(arOther.pNode)
    {
        ++pNode->RefCount;
    }

    ASStringNode* pNode;                    // +0x00
};

namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        int iValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}

    T* pObject;                             // +0x00
};

namespace Instances
{
namespace fl_display
{
class DisplayObject
{
};
}
}

template <class T>
struct StoredArg
{
    typedef T Type;
};

template <class T>
struct StoredArg<const T&>
{
    typedef T Type;
};

template <class T>
struct DefArgs1
{
    typename StoredArg<T>::Type _0;         // +0x00
};

template <class T, class U>
struct DefArgs2 : DefArgs1<T>
{
    typename StoredArg<U>::Type _1;         // +0x08
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<long>(const Value& arValue, long& arOut)
{
    CheckResult check;
    AS3_Value_Convert2Int32(&arValue, &check, &arOut);
}

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut);

template <>
__forceinline void UnboxValue<Instances::fl_display::DisplayObject*>(VM& arVM, const Value& arValue,
                                                                   Instances::fl_display::DisplayObject*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    AS3_Impl_CoerceInternal(&arVM, &AS3_fl_display_DisplayObjectTI, &temp, &arValue);
    arOut = static_cast<Instances::fl_display::DisplayObject*>(temp.value.pObject);
    if ((temp.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(temp.Flags) >> 9) & 1;
        if (bWeak)
            AS3_Value_ReleaseWeakRef(&temp);
        else
            AS3_Value_ReleaseInternal(&temp);
    }
}

__forceinline void UnboxValue(const Value& arValue, ASString& arOut)
{
    const unsigned int type = arValue.Flags & 0x1f;
    if (((type >= 0xc && type <= 0xf) || type == 0xa) && arValue.value.pObject == 0)
    {
        ASStringNode* pEmpty = &arOut.pNode->pManager->EmptyStringNode;
        ++pEmpty->RefCount;
        ASStringNode* pOld = arOut.pNode;
        if (--pOld->RefCount == 0)
            pOld->ReleaseNode();
        arOut.pNode = pEmpty;
    }
    else
    {
        CheckResult check;
        AS3_Value_Convert2String(&arValue, &check, &arOut);
    }
}

template <class Leading>
class UnboxArgHeader
{
public:
    UnboxArgHeader(VM& vm, Value& result)
        : pVM(&vm), pResult(&result), m_leading()
    {
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    Leading m_leading;                      // +0x10
};

template <class Leading, class T1>
class UnboxArgV1 : public UnboxArgHeader<Leading>
{
public:
    typedef typename StoredArg<T1>::Type A0;

    __forceinline UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : UnboxArgHeader<Leading>(vm, result), a0(da._0)
    {
        if (argc != 0)
            UnboxValue(vm, argv[0], a0);
    }

    A0 a0;                                  // +0x18
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da)
        : UnboxArgV1<Leading, T1>(vm, result, argc, argv, da), a1(da._1)
    {
        if (!vm.HandleException && argc > 1)
            UnboxValue(argv[1], a1);
    }

    T2 a1;                                  // +0x20
};

template class UnboxArgV2<SPtr<Instances::fl_display::DisplayObject>, Instances::fl_display::DisplayObject*,
                          long>;
}
}
}

// src: PC_PDB_2019 0x142245150
}   // namespace f4m_142245150

// @f4 0x142245210
// Scaleform::GFx::AS3::UnboxArgV2<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle>,unsigned long,unsigned long>::UnboxArgV2<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::In   as3_marshalling.h:2342
namespace f4m_142245220 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    unsigned char m20; // +0x20
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
};

struct Object3
{
    int m0; // +0x0
};

struct Object4
{
    int m0; // +0x0
};

struct Object5
{
    uint8_t pad0[0xa8];
    unsigned char ma8; // +0xa8
};

struct Object6
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct StackObj58
{
};

void* AS3_Value_Convert2UInt32(void*, void*, void*);

Object* AS3_UnboxArgV2_ctor_14(Object* apArg1, Object5* apArg2, void* apArg3, int apArg4, Object6* apArg5, Object2* apArg6)
{
    StackObj58 tmp;
    apArg1->m8 = apArg3;
    apArg1->m0 = apArg2;
    apArg1->m10 = 0;
    Object3* sub = (Object3*)&apArg1->m18;
    sub->m0 = apArg6->m0;
    if (apArg4 != 0)
    {
        AS3_Value_Convert2UInt32(apArg5, &tmp, sub);
    }
    Object4* sub2 = (Object4*)&apArg1->m20;
    sub2->m0 = apArg6->m4;
    if (apArg2->ma8 == 0 && (unsigned int)apArg4 > 1)
    {
        AS3_Value_Convert2UInt32(&apArg5->m20, &tmp, sub2);
    }
    return apArg1;
}
}   // namespace f4m_142245220

// @f4 0x1422452a0
// Scaleform::GFx::AS3::UnboxArgV2<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle>,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *,Scaleform::GFx::AS3::Instances::fl_fi   as3_marshalling.h:2342
namespace f4m_1422452b0 {
namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" char AS3_fl_filters_BitmapFilterTI;
extern "C" char AS3_fl_geom_RectangleTI;
extern "C" void AS3_Impl_CoerceInternal(void* apVM, const void* apTypeInfo, void* apResult, const void* apValue);
extern "C" void AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);
extern "C" void AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        unsigned long ulValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
struct DefArgs1
{
    T _0;                                   // +0x00
};

template <class T, class U>
struct DefArgs2 : DefArgs1<T>
{
    U _1;                                   // +0x08
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}

    T* pObject;                             // +0x00
};

namespace Instances
{
namespace fl_geom
{
class Rectangle
{
};
}

namespace fl_filters
{
class BitmapFilter
{
};
}
}

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut)
{
    UnboxValue<T>(arValue, arOut);
}

__forceinline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_geom::Rectangle*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    AS3_Impl_CoerceInternal(&arVM, &AS3_fl_geom_RectangleTI, &temp, &arValue);
    arOut = static_cast<Instances::fl_geom::Rectangle*>(temp.value.pObject);
    if ((temp.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(temp.Flags) >> 9) & 1;
        if (bWeak)
            AS3_Value_ReleaseWeakRef(&temp);
        else
            AS3_Value_ReleaseInternal(&temp);
    }
}

__forceinline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_filters::BitmapFilter*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    AS3_Impl_CoerceInternal(&arVM, &AS3_fl_filters_BitmapFilterTI, &temp, &arValue);
    arOut = static_cast<Instances::fl_filters::BitmapFilter*>(temp.value.pObject);
    if ((temp.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(temp.Flags) >> 9) & 1;
        if (bWeak)
            AS3_Value_ReleaseWeakRef(&temp);
        else
            AS3_Value_ReleaseInternal(&temp);
    }
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1() {}
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da);

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    Leading m_leading;                      // +0x10
    T1 a0;                                  // +0x18
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da)
    {
        this->pVM = &vm;
        this->pResult = &result;
        this->m_leading.pObject = 0;
        this->a0 = da._0;
        if (argc != 0)
            UnboxValue(vm, argv[0], this->a0);
        a1 = da._1;
        if (!vm.HandleException && argc > 1)
            UnboxValue(vm, argv[1], a1);
    }

    T2 a1;                                  // +0x20
};

template class UnboxArgV2<SPtr<Instances::fl_geom::Rectangle>, Instances::fl_geom::Rectangle*,
                          Instances::fl_filters::BitmapFilter*>;
}
}
}

// src: PC_PDB_2019 0x1422452b0
}   // namespace f4m_1422452b0

// @f4 0x1422453c0
// Scaleform::GFx::AS3::UnboxArgV2<bool,double,double>::UnboxArgV2<bool,double,double>   as3_marshalling.h:2342
namespace f4m_1422453d0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    unsigned char m20; // +0x20
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object3
{
    void* m0; // +0x0
};

struct Object4
{
    void* m0; // +0x0
};

struct Object5
{
    uint8_t pad0[0xa8];
    unsigned char ma8; // +0xa8
};

struct Object6
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct StackObj58
{
};

void AS3_Value_Convert2Number(void*, void*, void*);

Object* AS3_UnboxArgV2_ctor_15(Object* apArg1, Object5* apArg2, void* apArg3, int apArg4, Object6* apArg5, Object2* apArg6)
{
    StackObj58 tmp;
    apArg1->m8 = apArg3;
    apArg1->m0 = apArg2;
    apArg1->m10 = 0;
    Object3* sub = (Object3*)&apArg1->m18;
    sub->m0 = apArg6->m0;
    if (apArg4 != 0)
    {
        AS3_Value_Convert2Number(apArg5, &tmp, sub);
    }
    Object4* sub2 = (Object4*)&apArg1->m20;
    sub2->m0 = apArg6->m8;
    if (apArg2->ma8 == 0 && (unsigned int)apArg4 > 1)
    {
        AS3_Value_Convert2Number(&apArg5->m20, &tmp, sub2);
    }
    return apArg1;
}
}   // namespace f4m_1422453d0

// @f4 0x142245450
// Scaleform::GFx::AS3::UnboxArgV2<bool,Scaleform::GFx::AS3::Instances::fl_geom::Point *,unsigned long>::UnboxArgV2<bool,Scaleform::GFx::AS3::Instances::fl_geom::Point *,unsigned long>   as3_marshalling.h:2342
namespace f4m_142245460 {
namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" char AS3_fl_geom_PointTI;
extern "C" void* AS3_Value_Convert2UInt32(const void* apValue, void* apCheckResult, unsigned long* apuiValue);
extern "C" void AS3_Impl_CoerceInternal(void* apVM, const void* apTypeInfo, void* apResult, const void* apValue);
extern "C" void AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);
extern "C" void AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        unsigned long ulValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
struct DefArgs1
{
    T _0;                                   // +0x00
};

template <class T, class U>
struct DefArgs2 : DefArgs1<T>
{
    U _1;                                   // +0x08
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<unsigned long>(const Value& arValue, unsigned long& arOut)
{
    CheckResult check;
    AS3_Value_Convert2UInt32(&arValue, &check, &arOut);
}

namespace Instances
{
namespace fl_geom
{
class Point
{
};
}
}

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut)
{
    UnboxValue<T>(arValue, arOut);
}

__forceinline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_geom::Point*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    AS3_Impl_CoerceInternal(&arVM, &AS3_fl_geom_PointTI, &temp, &arValue);
    arOut = static_cast<Instances::fl_geom::Point*>(temp.value.pObject);
    if ((temp.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(temp.Flags) >> 9) & 1;
        if (bWeak)
            AS3_Value_ReleaseWeakRef(&temp);
        else
            AS3_Value_ReleaseInternal(&temp);
    }
}

template <class Leading>
class UnboxArgHeader
{
public:
    UnboxArgHeader(VM& vm, Value& result)
        : pVM(&vm), pResult(&result), m_leading(0)
    {
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    Leading m_leading;                      // +0x10
};

template <class Leading, class T1>
class UnboxArgV1 : public UnboxArgHeader<Leading>
{
public:
    __forceinline UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : UnboxArgHeader<Leading>(vm, result), a0(da._0)
    {
        if (argc != 0)
            UnboxValue(vm, argv[0], a0);
    }

    T1 a0;                                  // +0x18
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da)
        : UnboxArgV1<Leading, T1>(vm, result, argc, argv, da), a1(da._1)
    {
        if (!vm.HandleException && argc > 1)
            UnboxValue(argv[1], a1);
    }

    T2 a1;                                  // +0x20
};

template class UnboxArgV2<bool, Instances::fl_geom::Point*, unsigned long>;
}
}
}

// src: PC_PDB_2019 0x142245460
}   // namespace f4m_142245460

// @f4 0x142245520
// Scaleform::GFx::AS3::UnboxArgV3<Scaleform::GFx::AS3::Value const ,long,long,unsigned long>::UnboxArgV3<Scaleform::GFx::AS3::Value const ,long,long,unsigned long>   as3_marshalling.h:2442
namespace f4m_142245530 {
extern "C" void* AS3_Value_Convert2UInt32(const void* apValue, void* apCheckResult, unsigned long* apuiValue);
extern "C" void* AS3_Value_Convert2Int32(const void* apValue, void* apCheckResult, long* apiValue);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        unsigned int uiValue;
        unsigned long ulValue;
        int iValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
struct DefArgs1
{
    T _0;                                   // +0x00
};

template <class T, class U>
struct DefArgs2 : DefArgs1<T>
{
    U _1;                                   // +0x04
};

template <class T, class U, class V>
struct DefArgs3 : DefArgs2<T, U>
{
    V _2;                                   // +0x08
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<long>(const Value& arValue, long& arOut)
{
    CheckResult check;
    AS3_Value_Convert2Int32(&arValue, &check, &arOut);
}

template <>
inline void UnboxValue<unsigned long>(const Value& arValue, unsigned long& arOut)
{
    CheckResult check;
    AS3_Value_Convert2UInt32(&arValue, &check, &arOut);
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da);

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    T1 a0;                                  // +0x10
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);
    T2 a1;                                  // +0x18
};

template <class Leading, class T1, class T2, class T3>
class UnboxArgV3 : public UnboxArgV2<Leading, T1, T2>
{
public:
    UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs3<T1, T2, T3>& da)
        : UnboxArgV2<Leading, T1, T2>(vm, result, argc, argv, da), a2(da._2)
    {
        if (!vm.HandleException && argc > 2)
            UnboxValue<T3>(argv[2], a2);
    }

    T3 a2;                                  // +0x20
};

template class UnboxArgV3<const Value, long, long, unsigned long>;
}
}
}

// src: PC_PDB_2019 0x142245530
}   // namespace f4m_142245530

// @f4 0x1422455a0
// Scaleform::GFx::AS3::UnboxArgV3<Scaleform::GFx::AS3::Value const ,long,unsigned long,unsigned long>::UnboxArgV3<Scaleform::GFx::AS3::Value const ,long,unsigned long,unsigned long>   as3_marshalling.h:2442
namespace f4m_1422455b0 {
extern "C" void* AS3_Value_Convert2UInt32(const void* apValue, void* apCheckResult, unsigned long* apuiValue);
extern "C" void* AS3_Value_Convert2Int32(const void* apValue, void* apCheckResult, long* apiValue);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        unsigned int uiValue;
        unsigned long ulValue;
        int iValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
struct DefArgs1
{
    T _0;                                   // +0x00
};

template <class T, class U>
struct DefArgs2 : DefArgs1<T>
{
    U _1;                                   // +0x04
};

template <class T, class U, class V>
struct DefArgs3 : DefArgs2<T, U>
{
    V _2;                                   // +0x08
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<long>(const Value& arValue, long& arOut)
{
    CheckResult check;
    AS3_Value_Convert2Int32(&arValue, &check, &arOut);
}

template <>
inline void UnboxValue<unsigned long>(const Value& arValue, unsigned long& arOut)
{
    CheckResult check;
    AS3_Value_Convert2UInt32(&arValue, &check, &arOut);
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da);

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    T1 a0;                                  // +0x10
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);
    T2 a1;                                  // +0x18
};

template <class Leading, class T1, class T2, class T3>
class UnboxArgV3 : public UnboxArgV2<Leading, T1, T2>
{
public:
    UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs3<T1, T2, T3>& da)
        : UnboxArgV2<Leading, T1, T2>(vm, result, argc, argv, da), a2(da._2)
    {
        if (!vm.HandleException && argc > 2)
            UnboxValue<T3>(argv[2], a2);
    }

    T3 a2;                                  // +0x20
};

template class UnboxArgV3<const Value, long, unsigned long, unsigned long>;
}
}
}

// src: PC_PDB_2019 0x1422455b0
}   // namespace f4m_1422455b0

// @f4 0x142245620
// Scaleform::GFx::AS3::UnboxArgV3<Scaleform::GFx::AS3::Value const ,long,bool,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *>::UnboxArgV3<Scaleform::GFx::AS3::Value const ,long,bool,Scaleform::GFx   as3_marshalling.h:2442
namespace f4m_142245630 {
struct Context_142245810;
struct Variant_142245810;

struct Result_142245630 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct Context_142245630 {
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
    uint64_t unka0;
    uint8_t flag;   
};

struct Source_142245630 {
    uint64_t unk00;
    uint64_t unk08;
};

struct Frame_142245630 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
};

struct Variant_142245630 {
    int32_t bits;
    uint64_t value;
    uint64_t extra;

    inline void Release();
};

Result_142245630* AS3_UnboxArgV2_ctor_16(Result_142245630* self, Context_142245630* context, void* arg3, uint32_t count, Frame_142245630* frame, Source_142245630* source);
void AS3_Impl_CoerceInternal(Context_142245810*,const void*,Variant_142245810*,uint64_t*);
void AS3_Value_ReleaseWeakRef(Variant_142245810*);
void AS3_Value_ReleaseInternal(Variant_142245810*);
extern char AS3_fl_geom_RectangleTI;

inline void Variant_142245630::Release()
{
    int bitsCopy = bits;
    if ((bitsCopy & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
            AS3_Value_ReleaseWeakRef((Variant_142245810*)this);
        else
            AS3_Value_ReleaseInternal((Variant_142245810*)this);
    }
}

Result_142245630* AS3_UnboxArgV3_ctor(Result_142245630* self, Context_142245630* context, void* arg3, uint32_t count, Frame_142245630* frame, Source_142245630* source)
{
    AS3_UnboxArgV2_ctor_16(self, context, arg3, count, frame, source);
    self->unk20 = source->unk08;
    if (context->flag == 0 && count > 2) {
        Variant_142245630 variant;
        variant.bits = 0;
        variant.value = 0;
        AS3_Impl_CoerceInternal((Context_142245810*)context, &AS3_fl_geom_RectangleTI, (Variant_142245810*)&variant, &frame->unk40);
        self->unk20 = variant.extra;
        variant.Release();
    }
    return self;
}
}   // namespace f4m_142245630

// @f4 0x1422456f0
// Scaleform::GFx::AS3::UnboxArgV3<Scaleform::GFx::AS3::Value const ,double,double,double>::UnboxArgV3<Scaleform::GFx::AS3::Value const ,double,double,double>   as3_marshalling.h:2442
namespace f4m_142245700 {
namespace Scaleform { namespace GFx { namespace AS3 {

// The outcome of a conversion: false when it raised an AS3 exception.
class CheckResult {
public:
    CheckResult(bool r) : Result(r) {}

    bool Result;
};

class Value {
public:
    CheckResult Convert2Number(double& result) const;

    uint8_t unk00[0x20];
};

class VM {
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;   // 0xa8
};

// Default values of the arguments of a thunked call.
template <typename T1, typename T2>
struct DefArgs2 {
    T1 d0;
    T2 d1;
};

template <typename T1, typename T2, typename T3>
struct DefArgs3 : DefArgs2<T1, T2> {
    T3 d2;
};

template <typename R, typename T1, typename T2>
class UnboxArgV2 {
public:
    UnboxArgV2(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs2<T1, T2>& da);

    uint8_t unk00[0x20];
};

// Reads the third argument of a thunked call, or keeps its default when it is missing.
template <typename R, typename T1, typename T2, typename T3>
class UnboxArgV3 : public UnboxArgV2<R, T1, T2> {
public:
    typedef UnboxArgV2<R, T1, T2> TBase;

    UnboxArgV3(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs3<T1, T2, T3>& da)
        : TBase(vm, result, argc, argv, da)
        , a2(da.d2)
    {
        if (!vm.IsException() && argc > 2)
            argv[2].Convert2Number(a2);
    }

    T3 a2;
};

// src: PC_PDB_2019 0x142245700
template UnboxArgV3<const Value, double, double, double>::UnboxArgV3(VM&, Value&, unsigned, const Value*, const DefArgs3<double, double, double>&);

} } }
}   // namespace f4m_142245700

// @f4 0x142245780
// Scaleform::GFx::AS3::UnboxArgV3<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_display::BitmapData *,Scaleform::GFx::AS3::Instances::fl_geom::Matrix *,bool>::UnboxArgV3<Scaleform   as3_marshalling.h:2442
namespace f4m_142245790 {
struct Result_142245790 {
    uint8_t unk00[0x20];
    uint8_t flag;               
};

struct Arg2_142245790 {
    uint8_t unk00[0xa8];
    uint8_t unkA8;              
};

struct Arg6_142245790 {
    uint8_t unk00[0x10];
    uint8_t flag;               
};

struct Arg5_142245790 {
    uint8_t unk00[0x40];
    uint8_t unk40;              
};

void AS3_UnboxArgV2_ctor_17(void* self, void* arg2, void* arg3, uint32_t arg4, void* arg5, void* arg6);
bool AS3_Value_Convert2Boolean(void* arg);

Result_142245790* AS3_UnboxArgV3_ctor_2(Result_142245790* self, Arg2_142245790* arg2, void* arg3, uint32_t arg4, Arg5_142245790* arg5, Arg6_142245790* arg6)
{
    AS3_UnboxArgV2_ctor_17(self, arg2, arg3, arg4, arg5, arg6);
    self->flag = arg6->flag;
    if (arg2->unkA8 == 0 && arg4 > 2)
        self->flag = AS3_Value_Convert2Boolean(&arg5->unk40);
    return self;
}
}   // namespace f4m_142245790

// @f4 0x142245800
// Scaleform::GFx::AS3::UnboxArgV3<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_display::BitmapData *,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *,Scaleform::GFx::AS3::Ins   as3_marshalling.h:2442
namespace f4m_142245810 {
// src: reasoned name
struct Result_142245810 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

// src: reasoned name
struct Context_142245810 {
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
    uint64_t unka0;
    uint8_t flag;   // 0xa8
};

// src: reasoned name
struct Source_142245810 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

// src: reasoned name
struct Frame_142245810 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
};

// src: reasoned name
struct Variant_142245810 {
    int32_t bits;
    uint64_t value;
    uint64_t extra;

    inline void Release();
};

Result_142245810* AS3_UnboxArgV2_ctor_2(Result_142245810* self, Context_142245810* context, void* arg3, uint32_t count, Frame_142245810* frame, Source_142245810* source);
void AS3_Impl_CoerceInternal(Context_142245810* context, const void* name, Variant_142245810* out, uint64_t* slot);
void AS3_Value_ReleaseWeakRef(Variant_142245810* variant);
void AS3_Value_ReleaseInternal(Variant_142245810* variant);
extern char AS3_fl_geom_PointTI;

inline void Variant_142245810::Release()
{
    int bitsCopy = bits;
    if ((bitsCopy & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
            AS3_Value_ReleaseWeakRef(this);
        else
            AS3_Value_ReleaseInternal(this);
    }
}

Result_142245810* AS3_UnboxArgV3_ctor_3(Result_142245810* self, Context_142245810* context, void* arg3, uint32_t count, Frame_142245810* frame, Source_142245810* source)
{
    AS3_UnboxArgV2_ctor_2(self, context, arg3, count, frame, source);
    self->unk20 = source->unk10;
    if (context->flag == 0 && count > 2) {
        Variant_142245810 variant;
        variant.bits = 0;
        variant.value = 0;
        AS3_Impl_CoerceInternal(context, &AS3_fl_geom_PointTI, &variant, &frame->unk40);
        self->unk20 = variant.extra;
        variant.Release();
    }
    return self;
}
}   // namespace f4m_142245810

// @f4 0x1422458d0
// Scaleform::GFx::AS3::UnboxArgV3<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl::Object *,Scaleform::GFx::AS3::Instances::fl_geom::Matrix *,Scaleform::GFx::AS3::Instances::fl_geom   as3_marshalling.h:2442
namespace f4m_1422458e0 {
// src: reasoned name
struct Result_1422458e0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

// src: reasoned name
struct Context_1422458e0 {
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
    uint64_t unka0;
    uint8_t flag;   // 0xa8
};

// src: reasoned name
struct Source_1422458e0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

// src: reasoned name
struct Frame_1422458e0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
};

// src: reasoned name
struct Variant_1422458e0 {
    int32_t bits;
    uint64_t value;
    uint64_t extra;

    inline void Release();
};

Result_1422458e0* AS3_UnboxArgV2_ctor_12(Result_1422458e0* self, Context_1422458e0* context, void* arg3, uint32_t count, Frame_1422458e0* frame, Source_1422458e0* source);
void AS3_Impl_CoerceInternal(Context_1422458e0* context, const void* name, Variant_1422458e0* out, uint64_t* slot);
void AS3_Value_ReleaseWeakRef(Variant_1422458e0* variant);
void AS3_Value_ReleaseInternal(Variant_1422458e0* variant);
extern char AS3_fl_geom_ColorTransformTI;

inline void Variant_1422458e0::Release()
{
    int bitsCopy = bits;
    if ((bitsCopy & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
            AS3_Value_ReleaseWeakRef(this);
        else
            AS3_Value_ReleaseInternal(this);
    }
}

Result_1422458e0* AS3_UnboxArgV3_ctor_4(Result_1422458e0* self, Context_1422458e0* context, void* arg3, uint32_t count, Frame_1422458e0* frame, Source_1422458e0* source)
{
    AS3_UnboxArgV2_ctor_12(self, context, arg3, count, frame, source);
    self->unk20 = source->unk10;
    if (context->flag == 0 && count > 2) {
        Variant_1422458e0 variant;
        variant.bits = 0;
        variant.value = 0;
        AS3_Impl_CoerceInternal(context, &AS3_fl_geom_ColorTransformTI, &variant, &frame->unk40);
        self->unk20 = variant.extra;
        variant.Release();
    }
    return self;
}
}   // namespace f4m_1422458e0

// @f4 0x142245b30
// Scaleform::GFx::AS3::UnboxArgV3<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle>,unsigned long,unsigned long,bool>::UnboxArgV3<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS   as3_marshalling.h:2442
namespace f4m_142245b40 {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM
{
public:
    char pad00[0xa8];
    bool HandleException;       // 0xa8
};

class Value
{
public:
    unsigned long Flags;
    char pad[0x1c];
    bool Convert2Boolean() const;
};

template <class T> class SPtr;
namespace Instances { namespace fl_geom { class Rectangle; } }

template <class T0, class T1> struct DefArgs2
{
    T0 _0;
    T1 _1;
};

template <class T0, class T1, class T2> struct DefArgs3 : public DefArgs2<T0, T1>
{
    T2 _2;
};

template <class T0, class T1, class T2>
class UnboxArgV2
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);
    char pad[0x28];
};

template <class T0, class T1, class T2, class T3>
class UnboxArgV3 : public UnboxArgV2<T0, T1, T2>
{
public:
    UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs3<T1, T2, T3>& da);
    T3 a2;
};

// src: PC_PDB_2019 0x142245b40
template <class T0, class T1, class T2, class T3>
UnboxArgV3<T0, T1, T2, T3>::UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs3<T1, T2, T3>& da)
    : UnboxArgV2<T0, T1, T2>(vm, result, argc, argv, da), a2(da._2)
{
    if (!vm.HandleException && argc > 2)
        a2 = argv[2].Convert2Boolean();
}

template class UnboxArgV3<SPtr<Instances::fl_geom::Rectangle>, unsigned long, unsigned long, bool>;

}}}
}   // namespace f4m_142245b40

// @f4 0x142245bb0
// Scaleform::GFx::AS3::UnboxArgV3<bool,double,double,bool>::UnboxArgV3<bool,double,double,bool>   as3_marshalling.h:2442
namespace f4m_142245bc0 {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM
{
public:
    char pad00[0xa8];
    bool HandleException;       // 0xa8
};

class Value
{
public:
    unsigned long Flags;
    char pad[0x1c];
    bool Convert2Boolean() const;
};

template <class T0, class T1> struct DefArgs2
{
    T0 _0;
    T1 _1;
};

template <class T0, class T1, class T2> struct DefArgs3 : public DefArgs2<T0, T1>
{
    T2 _2;
};

template <class T0, class T1, class T2>
class UnboxArgV2
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);
    char pad[0x28];
};

template <class T0, class T1, class T2, class T3>
class UnboxArgV3 : public UnboxArgV2<T0, T1, T2>
{
public:
    UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs3<T1, T2, T3>& da);
    T3 a2;
};

// src: PC_PDB_2019 0x142245bc0
template <class T0, class T1, class T2, class T3>
UnboxArgV3<T0, T1, T2, T3>::UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs3<T1, T2, T3>& da)
    : UnboxArgV2<T0, T1, T2>(vm, result, argc, argv, da), a2(da._2)
{
    if (!vm.HandleException && argc > 2)
        a2 = argv[2].Convert2Boolean();
}

template class UnboxArgV3<bool, double, double, bool>;

}}}
}   // namespace f4m_142245bc0

// @f4 0x142245c30
// Scaleform::GFx::AS3::UnboxArgV3<bool,Scaleform::GFx::AS3::Instances::fl_geom::Point *,unsigned long,Scaleform::GFx::AS3::Value const &>::UnboxArgV3<bool,Scaleform::GFx::AS3::Instances::fl_geom::Point    as3_marshalling.h:2494
namespace f4m_142245c40 {
struct Object_142245c40
{
    uint8_t unk00[0x28];
    void* unk28;                  
};

void AS3_UnboxArgV2_ctor_18(Object_142245c40* self, void* arg1, void* arg2, uint32_t mode, void* arg4, void* arg5);

Object_142245c40* AS3_UnboxArgV3_ctor_5(Object_142245c40* self, void* arg1, void* arg2, uint32_t mode, void* arg4, void* arg5)
{
    AS3_UnboxArgV2_ctor_18(self, arg1, arg2, mode, arg4, arg5);

    void* result;
    if (mode > 2)
        result = (uint8_t*)arg4 + 0x40;
    else
        result = (uint8_t*)arg5 + 0x10;

    self->unk28 = result;
    return self;
}
}   // namespace f4m_142245c40

// @f4 0x142245c90
// Scaleform::GFx::AS3::UnboxArgV4<Scaleform::GFx::AS3::Value const ,long,unsigned long,unsigned long,unsigned long>::UnboxArgV4<Scaleform::GFx::AS3::Value const ,long,unsigned long,unsigned long,unsigne   as3_marshalling.h:2517
namespace f4m_142245ca0 {
extern "C" void* AS3_Value_Convert2UInt32(const void* apValue, void* apCheckResult, unsigned long* apuiValue);
extern "C" void* AS3_Value_Convert2Int32(const void* apValue, void* apCheckResult, long* apiValue);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        unsigned int uiValue;
        unsigned long ulValue;
        int iValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
struct DefArgs1
{
    T _0;                                   // +0x00
};

template <class T, class U>
struct DefArgs2 : DefArgs1<T>
{
    U _1;                                   // +0x04
};

template <class T, class U, class V>
struct DefArgs3 : DefArgs2<T, U>
{
    V _2;                                   // +0x08
};

template <class T, class U, class V, class W>
struct DefArgs4 : DefArgs3<T, U, V>
{
    W _3;                                   // +0x0c
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<long>(const Value& arValue, long& arOut)
{
    CheckResult check;
    AS3_Value_Convert2Int32(&arValue, &check, &arOut);
}

template <>
inline void UnboxValue<unsigned long>(const Value& arValue, unsigned long& arOut)
{
    CheckResult check;
    AS3_Value_Convert2UInt32(&arValue, &check, &arOut);
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da);

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    T1 a0;                                  // +0x10
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);

    T2 a1;                                  // +0x18
};

template <class Leading, class T1, class T2, class T3>
class UnboxArgV3 : public UnboxArgV2<Leading, T1, T2>
{
public:
    UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs3<T1, T2, T3>& da);

    T3 a2;                                  // +0x20
};

template <class Leading, class T1, class T2, class T3, class T4>
class UnboxArgV4 : public UnboxArgV3<Leading, T1, T2, T3>
{
public:
    UnboxArgV4(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs4<T1, T2, T3, T4>& da)
        : UnboxArgV3<Leading, T1, T2, T3>(vm, result, argc, argv, da), a3(da._3)
    {
        if (!vm.HandleException && argc > 3)
            UnboxValue<T4>(argv[3], a3);
    }

    T4 a3;                                  // +0x28
};

template class UnboxArgV4<const Value, long, unsigned long, unsigned long, unsigned long>;
}
}
}

// src: PC_PDB_2019 0x142245ca0
}   // namespace f4m_142245ca0

// @f4 0x142245d10
// Scaleform::GFx::AS3::UnboxArgV4<Scaleform::GFx::AS3::Value const ,double,double,double,double>::UnboxArgV4<Scaleform::GFx::AS3::Value const ,double,double,double,double>   as3_marshalling.h:2517
namespace f4m_142245d20 {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM
{
public:
    char pad00[0xa8];
    bool HandleException;       // 0xa8
};

class CheckResult { public: bool b; };

class Value
{
public:
    unsigned long Flags;
    char pad[0x1c];
    CheckResult Convert2Number(double& v) const;
};

template <class T0, class T1> struct DefArgs2
{
    T0 _0;
    T1 _1;
};

template <class T0, class T1, class T2> struct DefArgs3 : public DefArgs2<T0, T1>
{
    T2 _2;
};

template <class T0, class T1, class T2, class T3> struct DefArgs4 : public DefArgs3<T0, T1, T2>
{
    T3 _3;
};

template <class T0, class T1, class T2>
class UnboxArgV2
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);
    char pad[0x20];
};

template <class T0, class T1, class T2, class T3>
class UnboxArgV3 : public UnboxArgV2<T0, T1, T2>
{
public:
    UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs3<T1, T2, T3>& da);
    T3 a2;
};

template <class T0, class T1, class T2, class T3, class T4>
class UnboxArgV4 : public UnboxArgV3<T0, T1, T2, T3>
{
public:
    UnboxArgV4(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs4<T1, T2, T3, T4>& da);
    T4 a3;
};

// src: PC_PDB_2019 0x142245d20
template <class T0, class T1, class T2, class T3, class T4>
UnboxArgV4<T0, T1, T2, T3, T4>::UnboxArgV4(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs4<T1, T2, T3, T4>& da)
    : UnboxArgV3<T0, T1, T2, T3>(vm, result, argc, argv, da), a3(da._3)
{
    if (!vm.HandleException && argc > 3)
        argv[3].Convert2Number(a3);
}

template UnboxArgV4<const Value, double, double, double, double>::UnboxArgV4(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs4<double, double, double, double>& da);

}}}
}   // namespace f4m_142245d20

// @f4 0x142245da0
// Scaleform::GFx::AS3::UnboxArgV4<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_display::BitmapData *,Scaleform::GFx::AS3::Instances::fl_geom::Matrix *,bool,bool>::UnboxArgV4<Scal   as3_marshalling.h:2517
namespace f4m_142245db0 {
namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" char AS3_fl_utils_ByteArrayTI;
extern "C" char AS3_fl_geom_RectangleTI;
extern "C" bool AS3_Value_Convert2Boolean(const void* apValue);
extern "C" void AS3_Impl_CoerceInternal(void* apVM, const void* apTypeInfo, void* apResult, const void* apValue);
extern "C" void AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);
extern "C" void AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        unsigned int uiValue;
        unsigned long ulValue;
        int iValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
struct DefArgs1
{
    T _0;                                   // +0x00
};

template <class T, class U>
struct DefArgs2 : DefArgs1<T>
{
    U _1;                                   // +0x08
};

template <class T, class U, class V>
struct DefArgs3 : DefArgs2<T, U>
{
    V _2;                                   // +0x10
};

template <class T, class U, class V, class W>
struct DefArgs4 : DefArgs3<T, U, V>
{
    W _3;                                   // +0x18
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<bool>(const Value& arValue, bool& arOut)
{
    arOut = AS3_Value_Convert2Boolean(&arValue);
}

namespace Instances
{
namespace fl_display
{
class BitmapData
{
};
}

namespace fl_geom
{
class Matrix
{
};
}
}

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut)
{
    UnboxValue<T>(arValue, arOut);
}

inline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_display::BitmapData*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    AS3_Impl_CoerceInternal(&arVM, &AS3_fl_utils_ByteArrayTI, &temp, &arValue);
    arOut = static_cast<Instances::fl_display::BitmapData*>(temp.value.pObject);
    if ((temp.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(temp.Flags) >> 9) & 1;
        if (bWeak)
            AS3_Value_ReleaseWeakRef(&temp);
        else
            AS3_Value_ReleaseInternal(&temp);
    }
}

inline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_geom::Matrix*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    AS3_Impl_CoerceInternal(&arVM, &AS3_fl_geom_RectangleTI, &temp, &arValue);
    arOut = static_cast<Instances::fl_geom::Matrix*>(temp.value.pObject);
    if ((temp.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(temp.Flags) >> 9) & 1;
        if (bWeak)
            AS3_Value_ReleaseWeakRef(&temp);
        else
            AS3_Value_ReleaseInternal(&temp);
    }
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da);

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    T1 a0;                                  // +0x10
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);

    T2 a1;                                  // +0x18
};

template <class Leading, class T1, class T2, class T3>
class UnboxArgV3 : public UnboxArgV2<Leading, T1, T2>
{
public:
    UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs3<T1, T2, T3>& da)
        : UnboxArgV2<Leading, T1, T2>(vm, result, argc, argv, da), a2(da._2)
    {
        if (!vm.HandleException && argc > 2)
            UnboxValue(vm, argv[2], a2);
    }

    T3 a2;                                  // +0x20
};

template <class Leading, class T1, class T2, class T3, class T4>
class UnboxArgV4 : public UnboxArgV3<Leading, T1, T2, T3>
{
public:
    UnboxArgV4(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs4<T1, T2, T3, T4>& da)
        : UnboxArgV3<Leading, T1, T2, T3>(vm, result, argc, argv, da), a3(da._3)
    {
        if (!vm.HandleException && argc > 3)
            UnboxValue(vm, argv[3], a3);
    }

    T4 a3;                                  // +0x28
};

template class UnboxArgV4<const Value, Instances::fl_display::BitmapData*, Instances::fl_geom::Matrix*,
                          bool, bool>;
}
}
}

// src: PC_PDB_2019 0x142245db0
}   // namespace f4m_142245db0

// @f4 0x142245e40
// Scaleform::GFx::AS3::UnboxArgV4<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_display::BitmapData *,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *,Scaleform::GFx::AS3::Ins   as3_marshalling.h:2517
namespace f4m_142245e50 {
extern "C" void* AS3_Value_Convert2UInt32(const void* apValue, void* apCheckResult, unsigned long* apuiValue);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        unsigned int uiValue;
        unsigned long ulValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
struct DefArgs1
{
    T _0;                                   // +0x00
};

template <class T, class U>
struct DefArgs2 : DefArgs1<T>
{
    U _1;                                   // +0x04
};

template <class T, class U, class V>
struct DefArgs3 : DefArgs2<T, U>
{
    V _2;                                   // +0x08
};

template <class T, class U, class V, class W>
struct DefArgs4 : DefArgs3<T, U, V>
{
    W _3;                                   // +0x10
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<unsigned long>(const Value& arValue, unsigned long& arOut)
{
    CheckResult check;
    AS3_Value_Convert2UInt32(&arValue, &check, &arOut);
}

namespace Instances
{
namespace fl_display
{
class BitmapData
{
};
}
namespace fl_geom
{
class Rectangle
{
};
class Point
{
};
}
}

template <class Leading, class T1, class T2, class T3>
class UnboxArgV3
{
public:
    UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs3<T1, T2, T3>& da);

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    T1 a0;                                  // +0x10
    T2 a1;                                  // +0x18
    T3 a2;                                  // +0x20
};

template <class Leading, class T1, class T2, class T3, class T4>
class UnboxArgV4 : public UnboxArgV3<Leading, T1, T2, T3>
{
public:
    UnboxArgV4(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs4<T1, T2, T3, T4>& da)
        : UnboxArgV3<Leading, T1, T2, T3>(vm, result, argc, argv, da), a3(da._3)
    {
        if (!vm.HandleException && argc > 3)
            UnboxValue<T4>(argv[3], a3);
    }

    T4 a3;                                  // +0x28
};

template class UnboxArgV4<const Value, Instances::fl_display::BitmapData*, Instances::fl_geom::Rectangle*,
                          Instances::fl_geom::Point*, unsigned long>;
}
}
}

// src: PC_PDB_2019 0x142245e50
}   // namespace f4m_142245e50

// @f4 0x142245ec0
// Scaleform::GFx::AS3::UnboxArgV4<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_display::BitmapData *,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *,Scaleform::GFx::AS3::Ins   as3_marshalling.h:2517
namespace f4m_142245ed0 {
namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" char AS3_fl_display_BitmapDataTI;
extern "C" void AS3_Impl_CoerceInternal(void* apVM, const void* apTypeInfo, void* apResult, const void* apValue);
extern "C" void AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);
extern "C" void AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        unsigned int uiValue;
        unsigned long ulValue;
        int iValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
struct DefArgs1
{
    T _0;                                   // +0x00
};

template <class T, class U>
struct DefArgs2 : DefArgs1<T>
{
    U _1;                                   // +0x08
};

template <class T, class U, class V>
struct DefArgs3 : DefArgs2<T, U>
{
    V _2;                                   // +0x10
};

template <class T, class U, class V, class W>
struct DefArgs4 : DefArgs3<T, U, V>
{
    W _3;                                   // +0x18
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

namespace Instances
{
namespace fl_display
{
class BitmapData
{
};
}

namespace fl_geom
{
class Rectangle
{
};
class Point
{
};
}
}

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut)
{
    UnboxValue<T>(arValue, arOut);
}

__forceinline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_display::BitmapData*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    AS3_Impl_CoerceInternal(&arVM, &AS3_fl_display_BitmapDataTI, &temp, &arValue);
    arOut = static_cast<Instances::fl_display::BitmapData*>(temp.value.pObject);
    if ((temp.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(temp.Flags) >> 9) & 1;
        if (bWeak)
            AS3_Value_ReleaseWeakRef(&temp);
        else
            AS3_Value_ReleaseInternal(&temp);
    }
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da);

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    T1 a0;                                  // +0x10
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);

    T2 a1;                                  // +0x18
};

template <class Leading, class T1, class T2, class T3>
class UnboxArgV3 : public UnboxArgV2<Leading, T1, T2>
{
public:
    UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs3<T1, T2, T3>& da);

    T3 a2;                                  // +0x20
};

template <class Leading, class T1, class T2, class T3, class T4>
class UnboxArgV4 : public UnboxArgV3<Leading, T1, T2, T3>
{
public:
    UnboxArgV4(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs4<T1, T2, T3, T4>& da)
        : UnboxArgV3<Leading, T1, T2, T3>(vm, result, argc, argv, da), a3(da._3)
    {
        if (!vm.HandleException && argc > 3)
            UnboxValue(vm, argv[3], a3);
    }

    T4 a3;                                  // +0x28
};

template class UnboxArgV4<const Value, Instances::fl_display::BitmapData*, Instances::fl_geom::Rectangle*,
                          Instances::fl_geom::Point*, Instances::fl_display::BitmapData*>;
}
}
}

// src: PC_PDB_2019 0x142245ed0
}   // namespace f4m_142245ed0

// @f4 0x142245f90
// Scaleform::GFx::AS3::UnboxArgV4<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_display::BitmapData *,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *,Scaleform::GFx::AS3::Ins   as3_marshalling.h:2517
namespace f4m_142245fa0 {
namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }

extern "C" char AS3_fl_filters_BitmapFilterTI;
extern "C" void AS3_Impl_CoerceInternal(void* apVM, const void* apTypeInfo, void* apResult, const void* apValue);
extern "C" void AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);
extern "C" void AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        unsigned int uiValue;
        unsigned long ulValue;
        int iValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
struct DefArgs1
{
    T _0;                                   // +0x00
};

template <class T, class U>
struct DefArgs2 : DefArgs1<T>
{
    U _1;                                   // +0x08
};

template <class T, class U, class V>
struct DefArgs3 : DefArgs2<T, U>
{
    V _2;                                   // +0x10
};

template <class T, class U, class V, class W>
struct DefArgs4 : DefArgs3<T, U, V>
{
    W _3;                                   // +0x18
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

namespace Instances
{
namespace fl_display
{
class BitmapData
{
};
}

namespace fl_geom
{
class Rectangle
{
};
class Point
{
};
}

namespace fl_filters
{
class BitmapFilter
{
};
}
}

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut)
{
    UnboxValue<T>(arValue, arOut);
}

__forceinline void UnboxValue(VM& arVM, const Value& arValue, Instances::fl_filters::BitmapFilter*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    AS3_Impl_CoerceInternal(&arVM, &AS3_fl_filters_BitmapFilterTI, &temp, &arValue);
    arOut = static_cast<Instances::fl_filters::BitmapFilter*>(temp.value.pObject);
    if ((temp.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(temp.Flags) >> 9) & 1;
        if (bWeak)
            AS3_Value_ReleaseWeakRef(&temp);
        else
            AS3_Value_ReleaseInternal(&temp);
    }
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da);

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    T1 a0;                                  // +0x10
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);

    T2 a1;                                  // +0x18
};

template <class Leading, class T1, class T2, class T3>
class UnboxArgV3 : public UnboxArgV2<Leading, T1, T2>
{
public:
    UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs3<T1, T2, T3>& da);

    T3 a2;                                  // +0x20
};

template <class Leading, class T1, class T2, class T3, class T4>
class UnboxArgV4 : public UnboxArgV3<Leading, T1, T2, T3>
{
public:
    UnboxArgV4(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs4<T1, T2, T3, T4>& da)
        : UnboxArgV3<Leading, T1, T2, T3>(vm, result, argc, argv, da), a3(da._3)
    {
        if (!vm.HandleException && argc > 3)
            UnboxValue(vm, argv[3], a3);
    }

    T4 a3;                                  // +0x28
};

template class UnboxArgV4<const Value, Instances::fl_display::BitmapData*, Instances::fl_geom::Rectangle*,
                          Instances::fl_geom::Point*, Instances::fl_filters::BitmapFilter*>;
}
}
}

// src: PC_PDB_2019 0x142245fa0
}   // namespace f4m_142245fa0

// @f4 0x142246120
// Scaleform::GFx::AS3::UnboxArgV4<long,Scaleform::GFx::AS3::Instances::fl_display::BitmapData *,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *,Scaleform::GFx::AS3::Instances::fl_geom::Point *,long   as3_marshalling.h:2517
namespace f4m_142246130 {
extern "C" void* AS3_Value_Convert2Int32(const void* apValue, void* apCheckResult, long* apiValue);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        unsigned int uiValue;
        unsigned long ulValue;
        int iValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
struct DefArgs1
{
    T _0;                                   // +0x00
};

template <class T, class U>
struct DefArgs2 : DefArgs1<T>
{
    U _1;                                   // +0x08
};

template <class T, class U, class V>
struct DefArgs3 : DefArgs2<T, U>
{
    V _2;                                   // +0x10
};

template <class T, class U, class V, class W>
struct DefArgs4 : DefArgs3<T, U, V>
{
    W _3;                                   // +0x18
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<long>(const Value& arValue, long& arOut)
{
    CheckResult check;
    AS3_Value_Convert2Int32(&arValue, &check, &arOut);
}

namespace Instances
{
namespace fl_display
{
class BitmapData
{
};
}

namespace fl_geom
{
class Rectangle
{
};
class Point
{
};
}
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da);

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    Leading m_leading;                      // +0x10
    T1 a0;                                  // +0x18
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);

    T2 a1;                                  // +0x20
};

template <class Leading, class T1, class T2, class T3>
class UnboxArgV3 : public UnboxArgV2<Leading, T1, T2>
{
public:
    UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs3<T1, T2, T3>& da);

    T3 a2;                                  // +0x28
};

template <class Leading, class T1, class T2, class T3, class T4>
class UnboxArgV4 : public UnboxArgV3<Leading, T1, T2, T3>
{
public:
    UnboxArgV4(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs4<T1, T2, T3, T4>& da)
        : UnboxArgV3<Leading, T1, T2, T3>(vm, result, argc, argv, da), a3(da._3)
    {
        if (!vm.HandleException && argc > 3)
            UnboxValue<T4>(argv[3], a3);
    }

    T4 a3;                                  // +0x30
};

template class UnboxArgV4<long, Instances::fl_display::BitmapData*, Instances::fl_geom::Rectangle*,
                          Instances::fl_geom::Point*, long>;
}
}
}

// src: PC_PDB_2019 0x142246130
}   // namespace f4m_142246130

// @f4 0x1422461a0
// Scaleform::GFx::AS3::UnboxArgV4<bool,Scaleform::GFx::AS3::Instances::fl_geom::Point *,unsigned long,Scaleform::GFx::AS3::Value const &,Scaleform::GFx::AS3::Instances::fl_geom::Point *>::UnboxArgV4<boo   as3_marshalling.h:2517
namespace f4m_1422461b0 {
struct Context_142245810;
struct Object_142245c40;
struct Variant_142245810;

struct Result_1422461b0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

struct Context_1422461b0 {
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
    uint64_t unka0;
    uint8_t flag;   
};

struct Frame_1422461b0 {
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
};

struct Source_1422461b0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

struct Variant_1422461b0 {
    int32_t bits;
    uint64_t value;
    uint64_t extra;

    inline void Release();
};
void AS3_UnboxArgV2_ctor_18(Object_142245c40*,void*,void*,uint32_t,void*,void*);
void AS3_Impl_CoerceInternal(Context_142245810*,const void*,Variant_142245810*,uint64_t*);
void AS3_Value_ReleaseWeakRef(Variant_142245810*);
void AS3_Value_ReleaseInternal(Variant_142245810*);
extern char AS3_fl_geom_PointTI;

inline void Variant_1422461b0::Release()
{
    int bitsCopy = bits;
    if ((bitsCopy & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
            AS3_Value_ReleaseWeakRef((Variant_142245810*)this);
        else
            AS3_Value_ReleaseInternal((Variant_142245810*)this);
    }
}

Result_1422461b0* AS3_UnboxArgV4_ctor(Result_1422461b0* self, Context_1422461b0* context, void* arg3, uint32_t count, Frame_1422461b0* frame, Source_1422461b0* source)
{
    AS3_UnboxArgV2_ctor_18((Object_142245c40*)self, (void*)context, arg3, count, (void*)frame, (void*)source);
    uint64_t* slot = (count > 2) ? &frame->unk40 : &source->unk10;
    self->unk28 = (uint64_t)slot;
    self->unk30 = source->unk30;
    if (context->flag == 0 && count > 3) {
        Variant_1422461b0 variant;
        variant.bits = 0;
        variant.value = 0;
        AS3_Impl_CoerceInternal((Context_142245810*)context, &AS3_fl_geom_PointTI, (Variant_142245810*)&variant, &frame->unk60);
        self->unk30 = variant.extra;
        variant.Release();
    }
    return self;
}
}   // namespace f4m_1422461b0

// @f4 0x142246280
// Scaleform::GFx::AS3::UnboxArgV5<Scaleform::GFx::AS3::Value const ,long,unsigned long,unsigned long,unsigned long,bool>::UnboxArgV5<Scaleform::GFx::AS3::Value const ,long,unsigned long,unsigned long,un   as3_marshalling.h:2548
namespace f4m_142246290 {
extern "C" void* AS3_Value_Convert2UInt32(const void* apValue, void* apCheckResult, unsigned long* apuiValue);
extern "C" void* AS3_Value_Convert2Int32(const void* apValue, void* apCheckResult, long* apiValue);
extern "C" bool AS3_Value_Convert2Boolean(const void* apValue);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        unsigned int uiValue;
        unsigned long ulValue;
        int iValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
struct DefArgs1
{
    T _0;                                   // +0x00
};

template <class T, class U>
struct DefArgs2 : DefArgs1<T>
{
    U _1;                                   // +0x04
};

template <class T, class U, class V>
struct DefArgs3 : DefArgs2<T, U>
{
    V _2;                                   // +0x08
};

template <class T, class U, class V, class W>
struct DefArgs4 : DefArgs3<T, U, V>
{
    W _3;                                   // +0x0c
};

template <class T, class U, class V, class W, class X>
struct DefArgs5 : DefArgs4<T, U, V, W>
{
    X _4;                                   // +0x10
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<long>(const Value& arValue, long& arOut)
{
    CheckResult check;
    AS3_Value_Convert2Int32(&arValue, &check, &arOut);
}

template <>
inline void UnboxValue<unsigned long>(const Value& arValue, unsigned long& arOut)
{
    CheckResult check;
    AS3_Value_Convert2UInt32(&arValue, &check, &arOut);
}

template <>
inline void UnboxValue<bool>(const Value& arValue, bool& arOut)
{
    arOut = AS3_Value_Convert2Boolean(&arValue);
}

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da);

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    T1 a0;                                  // +0x10
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);

    T2 a1;                                  // +0x18
};

template <class Leading, class T1, class T2, class T3>
class UnboxArgV3 : public UnboxArgV2<Leading, T1, T2>
{
public:
    UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs3<T1, T2, T3>& da);

    T3 a2;                                  // +0x20
};

template <class Leading, class T1, class T2, class T3, class T4>
class UnboxArgV4 : public UnboxArgV3<Leading, T1, T2, T3>
{
public:
    UnboxArgV4(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs4<T1, T2, T3, T4>& da);

    T4 a3;                                  // +0x28
};

template <class Leading, class T1, class T2, class T3, class T4, class T5>
class UnboxArgV5 : public UnboxArgV4<Leading, T1, T2, T3, T4>
{
public:
    UnboxArgV5(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs5<T1, T2, T3, T4, T5>& da)
        : UnboxArgV4<Leading, T1, T2, T3, T4>(vm, result, argc, argv, da), a4(da._4)
    {
        if (!vm.HandleException && argc > 4)
            UnboxValue<T5>(argv[4], a4);
    }

    T5 a4;                                  // +0x30
};

template class UnboxArgV5<const Value, long, unsigned long, unsigned long, unsigned long, bool>;
}
}
}

// src: PC_PDB_2019 0x142246290
}   // namespace f4m_142246290

// @f4 0x142246300
// Scaleform::GFx::AS3::UnboxArgV5<Scaleform::GFx::AS3::Value const ,double,double,double,double,double>::UnboxArgV5<Scaleform::GFx::AS3::Value const ,double,double,double,double,double>   as3_marshalling.h:2548
namespace f4m_142246310 {
extern "C" void* AS3_Value_Convert2UInt32(const void* apValue, void* apCheckResult, unsigned long* apuiValue);
extern "C" void* AS3_Value_Convert2Number(const void* apValue, void* apCheckResult, double* apdValue);
extern "C" void* AS3_Value_Convert2Int32(const void* apValue, void* apCheckResult, long* apiValue);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        unsigned int uiValue;
        unsigned long ulValue;
        int iValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
struct DefArgs1
{
    T _0;                                   // +0x00
};

template <class T, class U>
struct DefArgs2 : DefArgs1<T>
{
    U _1;                                   // +0x04
};

template <class T, class U, class V>
struct DefArgs3 : DefArgs2<T, U>
{
    V _2;                                   // +0x08
};

template <class T, class U, class V, class W>
struct DefArgs4 : DefArgs3<T, U, V>
{
    W _3;                                   // +0x10
};

template <class T, class U, class V, class W, class X>
struct DefArgs5 : DefArgs4<T, U, V, W>
{
    X _4;                                   // +0x18
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<long>(const Value& arValue, long& arOut)
{
    CheckResult check;
    AS3_Value_Convert2Int32(&arValue, &check, &arOut);
}

template <>
inline void UnboxValue<double>(const Value& arValue, double& arOut)
{
    CheckResult check;
    AS3_Value_Convert2Number(&arValue, &check, &arOut);
}

namespace Instances
{
namespace fl_display
{
class BitmapData
{
};
}
namespace fl_geom
{
class Rectangle
{
};
class Point
{
};
}
}

template <class Leading, class T1, class T2, class T3, class T4>
class UnboxArgV4
{
public:
    UnboxArgV4(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs4<T1, T2, T3, T4>& da);

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    T1 a0;                                  // +0x10
    T2 a1;                                  // +0x18
    T3 a2;                                  // +0x20
    T4 a3;                                  // +0x28
};

template <class Leading, class T1, class T2, class T3, class T4, class T5>
class UnboxArgV5 : public UnboxArgV4<Leading, T1, T2, T3, T4>
{
public:
    UnboxArgV5(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs5<T1, T2, T3, T4, T5>& da)
        : UnboxArgV4<Leading, T1, T2, T3, T4>(vm, result, argc, argv, da), a4(da._4)
    {
        if (!vm.HandleException && argc > 4)
            UnboxValue<T5>(argv[4], a4);
    }

    T5 a4;                                  // +0x30
};

template class UnboxArgV5<const Value, double, double, double, double, double>;
}
}
}

// src: PC_PDB_2019 0x142246310
}   // namespace f4m_142246310

// @f4 0x142246390
// Scaleform::GFx::AS3::UnboxArgV5<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_display::BitmapData *,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *,Scaleform::GFx::AS3::Ins   as3_marshalling.h:2548
namespace f4m_1422463a0 {
extern "C" void* AS3_Value_Convert2UInt32(const void* apValue, void* apCheckResult, unsigned long* apuiValue);
extern "C" void* AS3_Value_Convert2Int32(const void* apValue, void* apCheckResult, long* apiValue);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        unsigned int uiValue;
        unsigned long ulValue;
        int iValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
struct DefArgs1
{
    T _0;                                   // +0x00
};

template <class T, class U>
struct DefArgs2 : DefArgs1<T>
{
    U _1;                                   // +0x04
};

template <class T, class U, class V>
struct DefArgs3 : DefArgs2<T, U>
{
    V _2;                                   // +0x08
};

template <class T, class U, class V, class W>
struct DefArgs4 : DefArgs3<T, U, V>
{
    W _3;                                   // +0x10
};

template <class T, class U, class V, class W, class X>
struct DefArgs5 : DefArgs4<T, U, V, W>
{
    X _4;                                   // +0x18
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<long>(const Value& arValue, long& arOut)
{
    CheckResult check;
    AS3_Value_Convert2Int32(&arValue, &check, &arOut);
}

template <>
inline void UnboxValue<unsigned long>(const Value& arValue, unsigned long& arOut)
{
    CheckResult check;
    AS3_Value_Convert2UInt32(&arValue, &check, &arOut);
}

namespace Instances
{
namespace fl_display
{
class BitmapData
{
};
}
namespace fl_geom
{
class Rectangle
{
};
class Point
{
};
}
}

template <class Leading, class T1, class T2, class T3, class T4>
class UnboxArgV4
{
public:
    UnboxArgV4(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs4<T1, T2, T3, T4>& da);

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    T1 a0;                                  // +0x10
    T2 a1;                                  // +0x18
    T3 a2;                                  // +0x20
    T4 a3;                                  // +0x28
};

template <class Leading, class T1, class T2, class T3, class T4, class T5>
class UnboxArgV5 : public UnboxArgV4<Leading, T1, T2, T3, T4>
{
public:
    UnboxArgV5(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs5<T1, T2, T3, T4, T5>& da)
        : UnboxArgV4<Leading, T1, T2, T3, T4>(vm, result, argc, argv, da), a4(da._4)
    {
        if (!vm.HandleException && argc > 4)
            UnboxValue<T5>(argv[4], a4);
    }

    T5 a4;                                  // +0x30
};

template class UnboxArgV5<const Value, Instances::fl_display::BitmapData*, Instances::fl_geom::Rectangle*,
                          Instances::fl_geom::Point*, unsigned long, unsigned long>;
}
}
}

// src: PC_PDB_2019 0x1422463a0
}   // namespace f4m_1422463a0

// @f4 0x142246420
// Scaleform::GFx::AS3::UnboxArgV5<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_display::BitmapData *,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *,Scaleform::GFx::AS3::Ins   as3_marshalling.h:2548
namespace f4m_142246430 {
struct Context_142245810;
struct Variant_142245810;

struct Result_142246430 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

struct Context_142246430 {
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
    uint64_t unka0;
    uint8_t flag;   
};

struct Source_142246430 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct Frame_142246430 {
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
};

struct Variant_142246430 {
    int32_t bits;
    uint64_t value;
    uint64_t extra;

    inline void Release();
};

Result_142246430* AS3_UnboxArgV4_ctor_2(Result_142246430* self, Context_142246430* context, void* arg3, uint32_t count, Frame_142246430* frame, Source_142246430* source);
void AS3_Impl_CoerceInternal(Context_142245810*,const void*,Variant_142245810*,uint64_t*);
void AS3_Value_ReleaseWeakRef(Variant_142245810*);
void AS3_Value_ReleaseInternal(Variant_142245810*);
extern char AS3_fl_geom_PointTI;

inline void Variant_142246430::Release()
{
    int bitsCopy = bits;
    if ((bitsCopy & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
            AS3_Value_ReleaseWeakRef((Variant_142245810*)this);
        else
            AS3_Value_ReleaseInternal((Variant_142245810*)this);
    }
}

Result_142246430* AS3_UnboxArgV5_ctor(Result_142246430* self, Context_142246430* context, void* arg3, uint32_t count, Frame_142246430* frame, Source_142246430* source)
{
    AS3_UnboxArgV4_ctor_2(self, context, arg3, count, frame, source);
    self->unk30 = source->unk20;
    if (context->flag == 0 && count > 4) {
        Variant_142246430 variant;
        variant.bits = 0;
        variant.value = 0;
        AS3_Impl_CoerceInternal((Context_142245810*)context, &AS3_fl_geom_PointTI, (Variant_142245810*)&variant, &frame->unk80);
        self->unk30 = variant.extra;
        variant.Release();
    }
    return self;
}
}   // namespace f4m_142246430

// @f4 0x1422464f0
// Scaleform::GFx::AS3::UnboxArgV5<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl::Object *,Scaleform::GFx::AS3::Instances::fl_geom::Matrix *,Scaleform::GFx::AS3::Instances::fl_geom   as3_marshalling.h:2548
namespace f4m_142246500 {
struct Context_142245810;
struct Variant_142245810;

struct Result_142246500 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

struct Context_142246500 {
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
    uint64_t unka0;
    uint8_t flag;   
};

struct Source_142246500 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct Frame_142246500 {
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
};

struct Variant_142246500 {
    int32_t bits;
    uint64_t value;
    uint64_t extra;

    inline void Release();
};

Result_142246500* AS3_UnboxArgV4_ctor_3(Result_142246500* self, Context_142246500* context, void* arg3, uint32_t count, Frame_142246500* frame, Source_142246500* source);
void AS3_Impl_CoerceInternal(Context_142245810*,const void*,Variant_142245810*,uint64_t*);
void AS3_Value_ReleaseWeakRef(Variant_142245810*);
void AS3_Value_ReleaseInternal(Variant_142245810*);
extern char AS3_fl_geom_RectangleTI;

inline void Variant_142246500::Release()
{
    int bitsCopy = bits;
    if ((bitsCopy & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
            AS3_Value_ReleaseWeakRef((Variant_142245810*)this);
        else
            AS3_Value_ReleaseInternal((Variant_142245810*)this);
    }
}

Result_142246500* AS3_UnboxArgV5_ctor_2(Result_142246500* self, Context_142246500* context, void* arg3, uint32_t count, Frame_142246500* frame, Source_142246500* source)
{
    AS3_UnboxArgV4_ctor_3(self, context, arg3, count, frame, source);
    self->unk30 = source->unk20;
    if (context->flag == 0 && count > 4) {
        Variant_142246500 variant;
        variant.bits = 0;
        variant.value = 0;
        AS3_Impl_CoerceInternal((Context_142245810*)context, &AS3_fl_geom_RectangleTI, (Variant_142245810*)&variant, &frame->unk80);
        self->unk30 = variant.extra;
        variant.Release();
    }
    return self;
}
}   // namespace f4m_142246500

// @f4 0x1422465c0
// Scaleform::GFx::AS3::UnboxArgV5<long,Scaleform::GFx::AS3::Instances::fl_display::BitmapData *,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *,Scaleform::GFx::AS3::Instances::fl_geom::Point *,long   as3_marshalling.h:2548
namespace f4m_1422465d0 {
extern "C" void* AS3_Value_Convert2UInt32(const void* apValue, void* apCheckResult, unsigned long* apuiValue);
extern "C" void* AS3_Value_Convert2Int32(const void* apValue, void* apCheckResult, long* apiValue);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        unsigned int uiValue;
        unsigned long ulValue;
        int iValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
struct DefArgs1
{
    T _0;                                   // +0x00
};

template <class T, class U>
struct DefArgs2 : DefArgs1<T>
{
    U _1;                                   // +0x04
};

template <class T, class U, class V>
struct DefArgs3 : DefArgs2<T, U>
{
    V _2;                                   // +0x08
};

template <class T, class U, class V, class W>
struct DefArgs4 : DefArgs3<T, U, V>
{
    W _3;                                   // +0x10
};

template <class T, class U, class V, class W, class X>
struct DefArgs5 : DefArgs4<T, U, V, W>
{
    X _4;                                   // +0x18
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<long>(const Value& arValue, long& arOut)
{
    CheckResult check;
    AS3_Value_Convert2Int32(&arValue, &check, &arOut);
}

template <>
inline void UnboxValue<unsigned long>(const Value& arValue, unsigned long& arOut)
{
    CheckResult check;
    AS3_Value_Convert2UInt32(&arValue, &check, &arOut);
}

namespace Instances
{
namespace fl_display
{
class BitmapData
{
};
}
namespace fl_geom
{
class Rectangle
{
};
class Point
{
};
}
}

template <class Leading, class T1, class T2, class T3, class T4>
class UnboxArgV4
{
public:
    UnboxArgV4(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs4<T1, T2, T3, T4>& da);

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    Leading m_leadingArgument;              // +0x10
    T1 a0;                                  // +0x18
    T2 a1;                                  // +0x20
    T3 a2;                                  // +0x28
    T4 a3;                                  // +0x30
};

template <class Leading, class T1, class T2, class T3, class T4, class T5>
class UnboxArgV5 : public UnboxArgV4<Leading, T1, T2, T3, T4>
{
public:
    UnboxArgV5(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs5<T1, T2, T3, T4, T5>& da)
        : UnboxArgV4<Leading, T1, T2, T3, T4>(vm, result, argc, argv, da), a4(da._4)
    {
        if (!vm.HandleException && argc > 4)
            UnboxValue<T5>(argv[4], a4);
    }

    T5 a4;                                  // +0x38
};

template class UnboxArgV5<long, Instances::fl_display::BitmapData*, Instances::fl_geom::Rectangle*,
                          Instances::fl_geom::Point*, long, long>;
}
}
}

// src: PC_PDB_2019 0x1422465d0
}   // namespace f4m_1422465d0

// @f4 0x142246650
// Scaleform::GFx::AS3::UnboxArgV5<bool,Scaleform::GFx::AS3::Instances::fl_geom::Point *,unsigned long,Scaleform::GFx::AS3::Value const &,Scaleform::GFx::AS3::Instances::fl_geom::Point *,unsigned long>::   as3_marshalling.h:2548
namespace f4m_142246660 {
// src: PC_PDB_2019 0x142246660

namespace Scaleform { namespace GFx { namespace AS3 {

class Value;
class VM;

namespace Instances { namespace fl_geom { class Point; } }

// Result of a Value conversion.
class CheckResult
{
public:
    unsigned char Code;
};

class Value
{
public:
    unsigned long      Flags;   // 0x00
    unsigned long      Unused;  // 0x04
    unsigned long long Bonus;   // 0x08
    union VU
    {
        void*              Obj;
        long long          Int;
        double             Num;
        unsigned long long Words[2];
    } value;                    // 0x10

    CheckResult Convert2UInt32(unsigned long& result) const;
};

class VM
{
public:
    unsigned char Reserved[0xa8];
    bool HandleException;       // 0xa8
};

// Default-argument store: a const reference parameter is kept as the
// underlying object so a caller can bind the default directly to it.
template <class T>
struct DefArgStore { typedef T Type; };
template <class T>
struct DefArgStore<const T&> { typedef T Type; };

template <class T1>
struct DefArgs1
{
    T1 Arg1;
};

template <class T1, class T2>
struct DefArgs2 : public DefArgs1<T1>
{
    T2 Arg2;
};

template <class T1, class T2, class T3>
struct DefArgs3 : public DefArgs2<T1, T2>
{
    typename DefArgStore<T3>::Type Arg3;
};

template <class T1, class T2, class T3, class T4>
struct DefArgs4 : public DefArgs3<T1, T2, T3>
{
    T4 Arg4;
};

template <class T1, class T2, class T3, class T4, class T5>
struct DefArgs5 : public DefArgs4<T1, T2, T3, T4>
{
    T5 Arg5;
};

// Holds up to four unboxed arguments of one call.
template <class T1, class T2, class T3, class T4, class T5>
class UnboxArgV4
{
public:
    UnboxArgV4(VM& vm, Value& result, unsigned int argc, const Value* argv,
               const DefArgs4<T2, T3, T4, T5>& da);

protected:
    VM*    pVM;      // 0x00
    Value* pResult;  // 0x08
    T1     Result;   // 0x10
    T2     Arg1;     // 0x18
    T3     Arg2;     // 0x20
    T4     Arg3;     // 0x28
    T5     Arg4;     // 0x30
};

// Unboxes the fifth argument of a call.
template <class T1, class T2, class T3, class T4, class T5, class T6>
class UnboxArgV5 : public UnboxArgV4<T1, T2, T3, T4, T5>
{
public:
    UnboxArgV5(VM& vm, Value& result, unsigned int argc, const Value* argv,
               const DefArgs5<T2, T3, T4, T5, T6>& da);

    T6 Arg5;         // 0x38
};

template <class T1, class T2, class T3, class T4, class T5, class T6>
UnboxArgV5<T1, T2, T3, T4, T5, T6>::UnboxArgV5(
    VM& vm, Value& result, unsigned int argc, const Value* argv,
    const DefArgs5<T2, T3, T4, T5, T6>& da)
    : UnboxArgV4<T1, T2, T3, T4, T5>(vm, result, argc, argv, da),
      Arg5(da.Arg5)
{
    if (!vm.HandleException && argc > 4)
        argv[4].Convert2UInt32(Arg5);
}

typedef Instances::fl_geom::Point* PointPtr;

template class UnboxArgV5<bool, PointPtr, unsigned long, const Value&, PointPtr,
                          unsigned long>;

}}}
}   // namespace f4m_142246660

// @f4 0x1422466e0
// Scaleform::GFx::AS3::UnboxArgV6<Scaleform::GFx::AS3::Value const ,double,double,double,double,double,double>::UnboxArgV6<Scaleform::GFx::AS3::Value const ,double,double,double,double,double,double>   as3_marshalling.h:2579
namespace f4m_1422466f0 {
extern "C" void* AS3_Value_Convert2Number(const void* apValue, void* apCheckResult, double* apdValue);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        double dValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
struct DefArgs1
{
    T _0;                                   // +0x00
};

template <class T, class U>
struct DefArgs2 : DefArgs1<T>
{
    U _1;                                   // +0x04
};

template <class T, class U, class V>
struct DefArgs3 : DefArgs2<T, U>
{
    V _2;                                   // +0x08
};

template <class T, class U, class V, class W>
struct DefArgs4 : DefArgs3<T, U, V>
{
    W _3;                                   // +0x10
};

template <class T, class U, class V, class W, class X>
struct DefArgs5 : DefArgs4<T, U, V, W>
{
    X _4;                                   // +0x18
};

template <class T, class U, class V, class W, class X, class Y>
struct DefArgs6 : DefArgs5<T, U, V, W, X>
{
    Y _5;                                   // +0x20
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<double>(const Value& arValue, double& arOut)
{
    CheckResult check;
    AS3_Value_Convert2Number(&arValue, &check, &arOut);
}

template <class Leading, class T1, class T2, class T3, class T4>
class UnboxArgV4
{
public:
    UnboxArgV4(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs4<T1, T2, T3, T4>& da);

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    T1 a0;                                  // +0x10
    T2 a1;                                  // +0x18
    T3 a2;                                  // +0x20
    T4 a3;                                  // +0x28
};

template <class Leading, class T1, class T2, class T3, class T4, class T5>
class UnboxArgV5 : public UnboxArgV4<Leading, T1, T2, T3, T4>
{
public:
    UnboxArgV5(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs5<T1, T2, T3, T4, T5>& da);

    T5 a4;                                  // +0x30
};

template <class Leading, class T1, class T2, class T3, class T4, class T5, class T6>
class UnboxArgV6 : public UnboxArgV5<Leading, T1, T2, T3, T4, T5>
{
public:
    UnboxArgV6(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs6<T1, T2, T3, T4, T5, T6>& da)
        : UnboxArgV5<Leading, T1, T2, T3, T4, T5>(vm, result, argc, argv, da), a5(da._5)
    {
        if (!vm.HandleException && argc > 5)
            UnboxValue<T6>(argv[5], a5);
    }

    T6 a5;                                  // +0x38
};

template class UnboxArgV6<const Value, double, double, double, double, double, double>;
}
}
}

// src: PC_PDB_2019 0x1422466f0
}   // namespace f4m_1422466f0

// @f4 0x142246770
// Scaleform::GFx::AS3::UnboxArgV6<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_display::BitmapData *,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *,Scaleform::GFx::AS3::Ins   as3_marshalling.h:2579
namespace f4m_142246780 {
struct Context_142246430;
struct Frame_142246430;
struct Result_142246430;
struct Source_142246430;

struct Result_142246780 {
    uint8_t unk00[0x38];
    uint8_t flag;                
};

struct Arg1_142246780 {
    uint8_t unk00[0xa8];
    uint8_t flag;                
};

struct Arg4_142246780 {
    uint8_t unk00[0xa0];
    uint8_t unkA0;               
};

struct Arg5_142246780 {
    uint8_t unk00[0x28];
    uint8_t flag;                
};
Result_142246430* AS3_UnboxArgV5_ctor(Result_142246430*, Context_142246430*, void*, uint32_t, Frame_142246430*, Source_142246430*);
bool AS3_Value_Convert2Boolean(void* object);

Result_142246780* AS3_UnboxArgV6_ctor(Result_142246780* result, Arg1_142246780* arg1, void* arg2, uint32_t arg3, Arg4_142246780* arg4, Arg5_142246780* arg5)
{
    AS3_UnboxArgV5_ctor(reinterpret_cast<Result_142246430*>(result), reinterpret_cast<Context_142246430*>(arg1), arg2, arg3, reinterpret_cast<Frame_142246430*>(arg4), reinterpret_cast<Source_142246430*>(arg5));
    result->flag = arg5->flag;
    if (arg1->flag == 0 && arg3 > 5)
        result->flag = AS3_Value_Convert2Boolean(&arg4->unkA0);
    return result;
}
}   // namespace f4m_142246780

// @f4 0x1422467f0
// Scaleform::GFx::AS3::UnboxArgV6<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl::Object *,Scaleform::GFx::AS3::Instances::fl_geom::Matrix *,Scaleform::GFx::AS3::Instances::fl_geom   as3_marshalling.h:2579
namespace f4m_142246800 {
namespace Scaleform { namespace GFx {

class ASString;

namespace AS3 {

class VM
{
public:
    char pad00[0xa8];
    bool HandleException;       // 0xa8
};

class Value
{
public:
    unsigned long Flags;
    char pad[0x1c];
    bool Convert2Boolean() const;
};

namespace Instances {
namespace fl { class Object; }
namespace fl_geom { class Matrix; class ColorTransform; class Rectangle; }
}

template <class T0, class T1, class T2, class T3, class T4> struct DefArgs5
{
    T0 _0;
    T1 _1;
    T2 _2;
    T3 _3;
    T4 _4;
};

template <class T0, class T1, class T2, class T3, class T4, class T5> struct DefArgs6 : public DefArgs5<T0, T1, T2, T3, T4>
{
    T5 _5;
};

template <class T0, class T1, class T2, class T3, class T4, class T5>
class UnboxArgV5
{
public:
    UnboxArgV5(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs5<T1, T2, T3, T4, T5>& da);
    char pad[0x38];
};

template <class T0, class T1, class T2, class T3, class T4, class T5, class T6>
class UnboxArgV6 : public UnboxArgV5<T0, T1, T2, T3, T4, T5>
{
public:
    UnboxArgV6(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs6<T1, T2, T3, T4, T5, T6>& da);
    T6 a5;
};

// src: PC_PDB_2019 0x142246800
template <class T0, class T1, class T2, class T3, class T4, class T5, class T6>
UnboxArgV6<T0, T1, T2, T3, T4, T5, T6>::UnboxArgV6(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs6<T1, T2, T3, T4, T5, T6>& da)
    : UnboxArgV5<T0, T1, T2, T3, T4, T5>(vm, result, argc, argv, da), a5(da._5)
{
    if (!vm.HandleException && argc > 5)
        a5 = argv[5].Convert2Boolean();
}

template class UnboxArgV6<const Value, Instances::fl::Object*, Instances::fl_geom::Matrix*, Instances::fl_geom::ColorTransform*, const ASString&, Instances::fl_geom::Rectangle*, bool>;

}}}
}   // namespace f4m_142246800

// @f4 0x142246870
// Scaleform::GFx::AS3::UnboxArgV6<long,Scaleform::GFx::AS3::Instances::fl_display::BitmapData *,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *,Scaleform::GFx::AS3::Instances::fl_geom::Point *,long   as3_marshalling.h:2579
namespace f4m_142246880 {
extern "C" void* AS3_Value_Convert2UInt32(const void* apValue, void* apCheckResult, unsigned long* apuiValue);
extern "C" void* AS3_Value_Convert2Int32(const void* apValue, void* apCheckResult, long* apiValue);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        unsigned int uiValue;
        unsigned long ulValue;
        int iValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
struct DefArgs1
{
    T _0;                                   // +0x00
};

template <class T, class U>
struct DefArgs2 : DefArgs1<T>
{
    U _1;                                   // +0x04
};

template <class T, class U, class V>
struct DefArgs3 : DefArgs2<T, U>
{
    V _2;                                   // +0x08
};

template <class T, class U, class V, class W>
struct DefArgs4 : DefArgs3<T, U, V>
{
    W _3;                                   // +0x10
};

template <class T, class U, class V, class W, class X>
struct DefArgs5 : DefArgs4<T, U, V, W>
{
    X _4;                                   // +0x18
};

template <class T, class U, class V, class W, class X, class Y>
struct DefArgs6 : DefArgs5<T, U, V, W, X>
{
    Y _5;                                   // +0x20
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<long>(const Value& arValue, long& arOut)
{
    CheckResult check;
    AS3_Value_Convert2Int32(&arValue, &check, &arOut);
}

template <>
inline void UnboxValue<unsigned long>(const Value& arValue, unsigned long& arOut)
{
    CheckResult check;
    AS3_Value_Convert2UInt32(&arValue, &check, &arOut);
}

namespace Instances
{
namespace fl_display
{
class BitmapData
{
};
}
namespace fl_geom
{
class Rectangle
{
};
class Point
{
};
}
}

template <class Leading, class T1, class T2, class T3, class T4>
class UnboxArgV4
{
public:
    UnboxArgV4(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs4<T1, T2, T3, T4>& da);

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    Leading m_leadingArgument;              // +0x10
    T1 a0;                                  // +0x18
    T2 a1;                                  // +0x20
    T3 a2;                                  // +0x28
    T4 a3;                                  // +0x30
};

template <class Leading, class T1, class T2, class T3, class T4, class T5>
class UnboxArgV5 : public UnboxArgV4<Leading, T1, T2, T3, T4>
{
public:
    UnboxArgV5(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs5<T1, T2, T3, T4, T5>& da);

    T5 a4;                                  // +0x38
};

template <class Leading, class T1, class T2, class T3, class T4, class T5, class T6>
class UnboxArgV6 : public UnboxArgV5<Leading, T1, T2, T3, T4, T5>
{
public:
    UnboxArgV6(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs6<T1, T2, T3, T4, T5, T6>& da)
        : UnboxArgV5<Leading, T1, T2, T3, T4, T5>(vm, result, argc, argv, da), a5(da._5)
    {
        if (!vm.HandleException && argc > 5)
            UnboxValue<T6>(argv[5], a5);
    }

    T6 a5;                                  // +0x40
};

template class UnboxArgV6<long, Instances::fl_display::BitmapData*, Instances::fl_geom::Rectangle*,
                          Instances::fl_geom::Point*, long, long, unsigned long>;
}
}
}

// src: PC_PDB_2019 0x142246880
}   // namespace f4m_142246880

// @f4 0x1422480f0
// Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::Ptr<Scaleform::GFx::DisplayObjectBase>,Scaleform::AllocatorDH<Scaleform::Ptr<Scaleform::GFx::DisplayObjectBase>,2>,Scaleform::ArrayDefaultPolicy>
namespace f4m_142248100 {
class Allocator_142248100
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void Free(void* block);     // 0x60
};

extern Allocator_142248100* Scaleform_Memory_pGlobalHeap;
inline Allocator_142248100& GetAllocator_142248100() { return *Scaleform_Memory_pGlobalHeap; }

void Scaleform_RefCountNTSImpl_Release(void* object) throw();

struct ArrayBase_142248100
{
    void** Data;
    uint64_t Size;
    uint64_t Policy;
    uint64_t Pad;

    ~ArrayBase_142248100() throw();
};

// src: PC_PDB_2019 0x142248100
ArrayBase_142248100::~ArrayBase_142248100() throw()
{
    void** p = Data + Size - 1;
    for (uint64_t i = Size; i > 0; i--)
    {
        if (*p)
            Scaleform_RefCountNTSImpl_Release(*p);
        p--;
    }
    GetAllocator_142248100().Free(Data);
}
}   // namespace f4m_142248100

// @f4 0x142248260
// Scaleform::ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::DisplayObjectBase>,Scaleform::AllocatorDH<Scaleform::Ptr<Scaleform::GFx::DisplayObjectBase>,2>,Scaleform::ArrayDefaultPolicy>::~ArrayDataBase<Sc   sf_array.h:94
namespace f4m_142248270 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    unsigned __int64 m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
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
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object3* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountNTSImpl_Release(void*);

void Scaleform_ArrayDataBase_dtor(Object* apArg1)
{
    unsigned __int64 value = apArg1->m8;
    void* value3 = (uint8_t*)apArg1->m0 + (apArg1->m8 - 1) * 8;
    Object2* cur = (Object2*)value3;
    unsigned __int64 cur2 = value;
    while ((cur2) != 0)
    {
        if (cur->m0 != 0)
        {
            Scaleform_RefCountNTSImpl_Release(cur->m0);
        }
        cur = (Object2*)((uint8_t*)cur - 0x8);
        cur2 = cur2 - 1;
    }
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m0);
}
}   // namespace f4m_142248270

// @f4 0x1422482c0
// Scaleform::ArrayDataBase<Scaleform::String,Scaleform::AllocatorGH<Scaleform::String,2>,Scaleform::ArrayDefaultPolicy>::~ArrayDataBase<Scaleform::String,Scaleform::AllocatorGH<Scaleform::String,2>,Scal   sf_array.h:94
namespace f4m_1422482d0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern "C" long _InterlockedDecrement(long* value);

struct ScaleformString
{
    uint64_t data;
};

struct StringData
{
    uint8_t unknown000[8];
    long refCount;
};

struct ArrayDataBase
{
    ScaleformString* elements;
    uint64_t count;
};

struct MemoryManager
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
    virtual void unknown060(void* memory);
};

extern MemoryManager* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayDataBase_dtor_2(ArrayDataBase* object)
{
    uint64_t count = object->count;
    ScaleformString* last = object->elements + (count - 1);
    for (uint64_t remaining = count; remaining != 0; --remaining)
    {
        StringData* data = (StringData*)(last->data & 0xfffffffffffffffcull);
        if (_InterlockedDecrement(&data->refCount) == 0)
            Scaleform_Memory_pGlobalHeap->unknown060(data);
        --last;
    }
    if (object->elements != NULL)
        Scaleform_Memory_pGlobalHeap->unknown060(object->elements);
}
}   // namespace f4m_1422482d0

// @f4 0x142248340
// Scaleform::ArrayDataDH<Scaleform::Ptr<Scaleform::GFx::DisplayObjectBase>,Scaleform::AllocatorDH<Scaleform::Ptr<Scaleform::GFx::DisplayObjectBase>,2>,Scaleform::ArrayDefaultPolicy>::~ArrayDataDH<Scalef
namespace f4m_142248350 {
namespace Scaleform {

class RefCountNTSImpl {
public:
    void Release() const;
};

namespace GFx {

class DisplayObjectBase : public RefCountNTSImpl {
};

}  // namespace GFx

template <class T>
class Ptr {
public:
    T* pObject;
};

template <class T, int N>
struct AllocatorDH;

struct ArrayDefaultPolicy;

template <class T, class Allocator, class Policy>
class ArrayDataDH {
public:
    // src: PC_PDB_2019 0x142248350
    ~ArrayDataDH() {
        size_t count = Size;
        T* element = Data + (count - 1);
        while (count != 0) {
            if (element->pObject) {
                element->pObject->Release();
            }
            --element;
            --count;
        }
        void* heap = Scaleform_Memory_pGlobalHeap;
        void** vtable = *reinterpret_cast<void***>(heap);
        reinterpret_cast<void (*)(void*, void*)>(vtable[12])(heap, Data);
    }

    T* Data;
    size_t Size;
};

}  // namespace Scaleform

extern void* Scaleform_Memory_pGlobalHeap;

template class Scaleform::ArrayDataDH<Scaleform::Ptr<Scaleform::GFx::DisplayObjectBase>,
                                      Scaleform::AllocatorDH<Scaleform::Ptr<Scaleform::GFx::DisplayObjectBase>, 2>,
                                      Scaleform::ArrayDefaultPolicy>;
}   // namespace f4m_142248350

// @f4 0x1422488c0
// Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_accessibility::AccessibilityProperties> >::~UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Insta   as3_marshalling.h:2156
namespace f4m_1422488d0 {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void AS3_Value_AssignUnsafe(void* dest, RCntPtr* p);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);

void target_1422488d0(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        AS3_Value_AssignUnsafe(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(q);
        }
    }
}
}   // namespace f4m_1422488d0

// @f4 0x142248960
// Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_system::ApplicationDomain> >::~UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_syst   as3_marshalling.h:2156
namespace f4m_142248970 {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void AS3_Value_AssignUnsafe(void* dest, RCntPtr* p);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);

void target_142248970(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        AS3_Value_AssignUnsafe(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(q);
        }
    }
}
}   // namespace f4m_142248970

// @f4 0x142248a00
// Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::BitmapData> >::~UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::B   as3_marshalling.h:2156
namespace f4m_142248a10 {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void AS3_Value_AssignUnsafe(void* dest, RCntPtr* p);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);

void target_142248a10(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        AS3_Value_AssignUnsafe(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(q);
        }
    }
}
}   // namespace f4m_142248a10

// @f4 0x142248b40
// Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject> >::~UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display   as3_marshalling.h:2156
namespace f4m_142248b50 {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void AS3_Value_AssignUnsafe(void* dest, RCntPtr* p);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);

void target_142248b50(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        AS3_Value_AssignUnsafe(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(q);
        }
    }
}
}   // namespace f4m_142248b50

// @f4 0x142248be0
// Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer> >::~UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::f   as3_marshalling.h:2156
namespace f4m_142248bf0 {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void AS3_Value_AssignUnsafe(void* dest, RCntPtr* p);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);

void target_142248bf0(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        AS3_Value_AssignUnsafe(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(q);
        }
    }
}
}   // namespace f4m_142248bf0

// @f4 0x142248c80
// Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher> >::~UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events   as3_marshalling.h:2156
namespace f4m_142248c90 {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void AS3_Value_AssignUnsafe(void* dest, RCntPtr* p);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);

void target_142248c90(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        AS3_Value_AssignUnsafe(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(q);
        }
    }
}
}   // namespace f4m_142248c90

// @f4 0x142248d20
// Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Graphics> >::~UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Gra   as3_marshalling.h:2156
namespace f4m_142248d30 {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void AS3_Value_AssignUnsafe(void* dest, RCntPtr* p);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);

void target_142248d30(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        AS3_Value_AssignUnsafe(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(q);
        }
    }
}
}   // namespace f4m_142248d30

// @f4 0x142248dc0
// Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Loader> >::~UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Loade   as3_marshalling.h:2156
namespace f4m_142248dd0 {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void AS3_Value_AssignUnsafe(void* dest, RCntPtr* p);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);

void target_142248dd0(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        AS3_Value_AssignUnsafe(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(q);
        }
    }
}
}   // namespace f4m_142248dd0

// @f4 0x142248e60
// Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo> >::~UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::L   as3_marshalling.h:2156
namespace f4m_142248e70 {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void AS3_Value_AssignUnsafe(void* dest, RCntPtr* p);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);

void target_142248e70(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        AS3_Value_AssignUnsafe(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(q);
        }
    }
}
}   // namespace f4m_142248e70

// @f4 0x142248f00
// Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Point> >::~UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Point> >   as3_marshalling.h:2156
namespace f4m_142248f10 {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void AS3_Value_AssignUnsafe(void* dest, RCntPtr* p);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);

void target_142248f10(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        AS3_Value_AssignUnsafe(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(q);
        }
    }
}
}   // namespace f4m_142248f10

// @f4 0x142249040
// Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Scene> >::~UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Scene>   as3_marshalling.h:2156
namespace f4m_142249050 {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void AS3_Value_AssignUnsafe(void* dest, RCntPtr* p);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);

void target_142249050(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        AS3_Value_AssignUnsafe(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(q);
        }
    }
}
}   // namespace f4m_142249050

// @f4 0x142249180
// Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Sprite> >::~UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Sprit   as3_marshalling.h:2156
namespace f4m_142249190 {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void AS3_Value_AssignUnsafe(void* dest, RCntPtr* p);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);

void target_142249190(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        AS3_Value_AssignUnsafe(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(q);
        }
    }
}
}   // namespace f4m_142249190

// @f4 0x142249220
// Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Stage> >::~UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Stage>   as3_marshalling.h:2156
namespace f4m_142249230 {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void AS3_Value_AssignUnsafe(void* dest, RCntPtr* p);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);

void target_142249230(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        AS3_Value_AssignUnsafe(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(q);
        }
    }
}
}   // namespace f4m_142249230

// @f4 0x1422492c0
// Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot> >::~UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextS   as3_marshalling.h:2156
namespace f4m_1422492d0 {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void AS3_Value_AssignUnsafe(void* dest, RCntPtr* p);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);

void target_1422492d0(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        AS3_Value_AssignUnsafe(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(q);
        }
    }
}
}   // namespace f4m_1422492d0

// @f4 0x142249360
// Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Transform> >::~UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Transfor   as3_marshalling.h:2156
namespace f4m_142249370 {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void AS3_Value_AssignUnsafe(void* dest, RCntPtr* p);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);

void target_142249370(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        AS3_Value_AssignUnsafe(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(q);
        }
    }
}
}   // namespace f4m_142249370

// @f4 0x142249400
// Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D> >::~UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D>   as3_marshalling.h:2156
namespace f4m_142249410 {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void AS3_Value_AssignUnsafe(void* dest, RCntPtr* p);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);

void target_142249410(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        AS3_Value_AssignUnsafe(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(q);
        }
    }
}
}   // namespace f4m_142249410

// @f4 0x1422494a0
// Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint> >::~UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_u   as3_marshalling.h:2156
namespace f4m_1422494b0 {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void AS3_Value_AssignUnsafe(void* dest, RCntPtr* p);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);

void target_1422494b0(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        AS3_Value_AssignUnsafe(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            AS3_RefCountBaseGC_ReleaseInternal(q);
        }
    }
}
}   // namespace f4m_1422494b0

// @f4 0x1422495e0
// Scaleform::GFx::AS3::UnboxArgV1<long,Scaleform::GFx::AS3::Instances::fl_display::BitmapData *>::~UnboxArgV1<long,Scaleform::GFx::AS3::Instances::fl_display::BitmapData *>
namespace f4m_1422495f0 {
// src: PC_PDB_2019 0x1422495f0

struct VM_1422495f0 {
    uint8_t unk00[0xA8];
    uint8_t m_exception;
};

union VU_1422495f0 {
    int32_t VInt;
    struct {
        uint64_t lo;
        uint64_t hi;
    };
};

struct Value_1422495f0 {
    uint32_t Flags;
    uint8_t unk04[0xC];
    VU_1422495f0 value;
};

struct Unbox_1422495f0 {
    VM_1422495f0* vm;
    Value_1422495f0* result;
    int32_t val;
};

void target_1422495f0(Unbox_1422495f0* self) {
    if (!self->vm->m_exception) {
        Value_1422495f0* r = self->result;
        int32_t v = self->val;
        r->Flags = (r->Flags & 0xFFFFFFE2u) | 2u;
        VU_1422495f0 vu;
        vu.VInt = v;
        r->value = vu;
    }
}
}   // namespace f4m_1422495f0

// @f4 0x142249620
// Scaleform::GFx::AS3::UnboxArgV1<long,Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *>::~UnboxArgV1<long,Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *>
namespace f4m_142249630 {
// src: PC_PDB_2019 0x142249630
struct Obj { char m_gap[0xa8]; unsigned char m_flag; };
struct Target
{
    unsigned int m_flags;
    char m_gap0[0xc];
    unsigned __int64 m_a;
    unsigned __int64 m_b;
};
struct Source
{
    Obj* m_obj;
    Target* m_target;
    unsigned int m_value;
};
union Local { unsigned int m_u; unsigned __int64 m_q; };

void AS3_UnboxArgV1_dtor_2(Source* s)
{
    if (s->m_obj->m_flag != 0) return;
    Target* t = s->m_target;
    unsigned int v = s->m_value;
    t->m_flags = (t->m_flags & 0xffffffe2u) | 2u;
    unsigned __int64 raw[2];
    *(unsigned int*)raw = v;
    t->m_a = raw[0];
    t->m_b = raw[1];
}
}   // namespace f4m_142249630

// @f4 0x142249660
// Scaleform::GFx::AS3::UnboxArgV1<unsigned long,long>::~UnboxArgV1<unsigned long,long>
namespace f4m_142249670 {
// src: PC_PDB_2019 0x142249670
namespace Scaleform { namespace GFx { namespace AS3 {

namespace Instances { namespace fl_display { class BitmapData; } namespace fl_geom { class Rectangle; class Point; } }

class VM
{
public:
    char pad[0xa8];
    bool HandleException;
    bool IsException() const { return HandleException; }
};

class Value
{
public:
    union VU
    {
        bool VBool;
        int VS32;
        unsigned int VU32;
        double VNumber;
        struct { void* p1; void* p2; } VPair;
        VU() {}
        VU(bool v) { VBool = v; }
        VU(int v) { VS32 = v; }
        VU(unsigned int v) { VU32 = v; }
    };
    unsigned int Flags;
    void* Bonus;
    VU value;

    void SetBool(bool v) { Flags = (Flags & ~0x1Fu) | 1; value = VU(v); }
    void SetSInt32(int v) { Flags = (Flags & ~0x1Fu) | 2; value = VU(v); }
    void SetUInt32(unsigned int v) { Flags = (Flags & ~0x1Fu) | 3; value = VU(v); }
    void Set(bool v) { SetBool(v); }
    void Set(long v) { SetSInt32(v); }
    void Set(unsigned long v) { SetUInt32(v); }
};

template <typename R> class UnboxArgV0
{
public:
    VM& vm;
    Value& result;
    R r;
    ~UnboxArgV0()
    {
        if (!vm.IsException())
        {
            Value& res = result;
            res.Set(r);
        }
    }
};

template <typename R, typename A0> class UnboxArgV1 : public UnboxArgV0<R> { public: A0 a0; ~UnboxArgV1(); };
template <typename R, typename A0, typename A1> class UnboxArgV2 : public UnboxArgV1<R, A0> { public: A1 a1; ~UnboxArgV2(); };
template <typename R, typename A0, typename A1, typename A2> class UnboxArgV3 : public UnboxArgV2<R, A0, A1> { public: A2 a2; ~UnboxArgV3(); };
template <typename R, typename A0, typename A1, typename A2, typename A3> class UnboxArgV4 : public UnboxArgV3<R, A0, A1, A2> { public: A3 a3; ~UnboxArgV4(); };
template <typename R, typename A0, typename A1, typename A2, typename A3, typename A4> class UnboxArgV5 : public UnboxArgV4<R, A0, A1, A2, A3> { public: A4 a4; ~UnboxArgV5(); };
template <typename R, typename A0, typename A1, typename A2, typename A3, typename A4, typename A5> class UnboxArgV6 : public UnboxArgV5<R, A0, A1, A2, A3, A4> { public: A5 a5; ~UnboxArgV6(); };

}}}

template <> Scaleform::GFx::AS3::UnboxArgV1<unsigned long,long>::~UnboxArgV1()
{
}
}   // namespace f4m_142249670

// @f4 0x142249f80
// Scaleform::GFx::AS3::UnboxArgV1<bool,Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *>::~UnboxArgV1<bool,Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *>
namespace f4m_142249f90 {
// src: PC_PDB_2019 0x142249f90 (AS3 UnboxArgV1/V2/V3<bool, ...>::~UnboxArg)
// Destructor: unless the VM is in exception state, store the converted boolean into the result Value.
namespace Scaleform { namespace GFx { namespace AS3 {
struct ValueUnion {
    ValueUnion(bool v) { VBool = v; }
    union { bool VBool; unsigned int VUInt; void *Object; };
    void *second;
};
struct Value {
    unsigned int Flags; int pad; unsigned long long Bits; ValueUnion value;
    void SetBool(bool b)
    {
        Flags = (Flags & ~0x1eu) | 1;
        value = ValueUnion(b);
    }
};
struct VM {
    char pad[0xa8];
    bool HandleException;
};
struct UnboxArgV1Bool {
    VM *vm;
    Value *result;
    bool r;
};
} } }
using namespace Scaleform::GFx::AS3;

void AS3_UnboxArgV1_dtor_3(UnboxArgV1Bool *self)
{
    if (!self->vm->HandleException) {
        Value *out = self->result;
        bool converted = self->r;
        out->SetBool(converted);
    }
}
}   // namespace f4m_142249f90

// @f4 0x142249fc0
// Scaleform::GFx::AS3::UnboxArgV1<bool,Scaleform::GFx::AS3::Instances::fl_geom::Point *>::~UnboxArgV1<bool,Scaleform::GFx::AS3::Instances::fl_geom::Point *>
namespace f4m_142249fd0 {
// src: PC_PDB_2019 0x142249fd0
namespace Scaleform { namespace GFx { namespace AS3 {

namespace Instances { namespace fl_display { class BitmapData; } namespace fl_geom { class Rectangle; class Point; } }

class VM
{
public:
    char pad[0xa8];
    bool HandleException;
    bool IsException() const { return HandleException; }
};

class Value
{
public:
    union VU
    {
        bool VBool;
        int VS32;
        unsigned int VU32;
        double VNumber;
        struct { void* p1; void* p2; } VPair;
        VU() {}
        VU(bool v) { VBool = v; }
        VU(int v) { VS32 = v; }
        VU(unsigned int v) { VU32 = v; }
    };
    unsigned int Flags;
    void* Bonus;
    VU value;

    void SetBool(bool v) { Flags = (Flags & ~0x1Fu) | 1; value = VU(v); }
    void SetSInt32(int v) { Flags = (Flags & ~0x1Fu) | 2; value = VU(v); }
    void SetUInt32(unsigned int v) { Flags = (Flags & ~0x1Fu) | 3; value = VU(v); }
    void Set(bool v) { SetBool(v); }
    void Set(long v) { SetSInt32(v); }
    void Set(unsigned long v) { SetUInt32(v); }
};

template <typename R> class UnboxArgV0
{
public:
    VM& vm;
    Value& result;
    R r;
    ~UnboxArgV0()
    {
        if (!vm.IsException())
        {
            Value& res = result;
            res.Set(r);
        }
    }
};

template <typename R, typename A0> class UnboxArgV1 : public UnboxArgV0<R> { public: A0 a0; ~UnboxArgV1(); };
template <typename R, typename A0, typename A1> class UnboxArgV2 : public UnboxArgV1<R, A0> { public: A1 a1; ~UnboxArgV2(); };
template <typename R, typename A0, typename A1, typename A2> class UnboxArgV3 : public UnboxArgV2<R, A0, A1> { public: A2 a2; ~UnboxArgV3(); };
template <typename R, typename A0, typename A1, typename A2, typename A3> class UnboxArgV4 : public UnboxArgV3<R, A0, A1, A2> { public: A3 a3; ~UnboxArgV4(); };
template <typename R, typename A0, typename A1, typename A2, typename A3, typename A4> class UnboxArgV5 : public UnboxArgV4<R, A0, A1, A2, A3> { public: A4 a4; ~UnboxArgV5(); };
template <typename R, typename A0, typename A1, typename A2, typename A3, typename A4, typename A5> class UnboxArgV6 : public UnboxArgV5<R, A0, A1, A2, A3, A4> { public: A5 a5; ~UnboxArgV6(); };

}}}

template <> Scaleform::GFx::AS3::UnboxArgV1<bool,Scaleform::GFx::AS3::Instances::fl_geom::Point*>::~UnboxArgV1()
{
}
}   // namespace f4m_142249fd0

// @f4 0x14224a130
// Scaleform::GFx::AS3::UnboxArgV2<long,Scaleform::GFx::AS3::Instances::fl_display::BitmapData *,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *>::~UnboxArgV2<long,Scaleform::GFx::AS3::Instances::fl
namespace f4m_14224a140 {
namespace Scaleform { namespace GFx { namespace AS3 {
struct VM { char unk00[0xa8]; bool bHandleException; };
struct VUnion { int VInt; int u4; long long u8; };
struct Value
{
    unsigned int Flags;
    unsigned int unk04;
    unsigned long long unk08;
    VUnion value;
};
struct UnboxArgV0long
{
    VM* vm;
    Value* pResult;
    int Result;
    void AS3_UnboxArgV2_dtor();
};
void UnboxArgV0long::AS3_UnboxArgV2_dtor()
{
    if (!vm->bHandleException)
    {
        Value* p = pResult;
        int r = Result;
        p->Flags = (p->Flags & ~0x1du) | 2;
        VUnion u;
        u.VInt = r;
        p->value = u;
    }
}
}}}
}   // namespace f4m_14224a140

// @f4 0x14224a170
// Scaleform::GFx::AS3::UnboxArgV2<unsigned long,long,long>::~UnboxArgV2<unsigned long,long,long>
namespace f4m_14224a180 {
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class VM
            {
            public:
                bool IsException() const { return HandleException; }

                uint8_t unk00[0xa8];
                bool HandleException;
            };

            class Value
            {
            public:
                enum KindType
                {
                    kUInt = 3,
                    kKindMask = 0x1F
                };

                union V1U
                {
                    uint32_t VUInt;
                    int32_t VInt;
                    double VNumber;
                    void* VObj;
                };

                union VU
                {
                    V1U _1;
                    struct
                    {
                        void* p1;
                        void* p2;
                    } VS;
                    VU() {}
                    VU(uint32_t v) { _1.VUInt = v; }
                };

                void SetKind(KindType k) { Flags = (Flags & ~kKindMask) | k; }
                void SetUInt32(uint32_t v)
                {
                    SetKind(kUInt);
                    value = VU(v);
                }

                uint32_t Flags;
                void* Bonus;
                VU value;
            };

            inline void ToValue(uint32_t v, Value& result) { result.SetUInt32(v); }

            template <class R>
            class UnboxArgV0
            {
            public:
                ~UnboxArgV0()
                {
                    if (!vm.IsException())
                        ToValue(r, result);
                }

                VM& vm;
                Value& result;
                R r;
            };

            template <class R, class A0>
            class UnboxArgV1 : public UnboxArgV0<R>
            {
            public:
                A0 a0;
            };

            template <class R, class A0, class A1>
            class UnboxArgV2 : public UnboxArgV1<R, A0>
            {
            public:
                ~UnboxArgV2();

                A1 a1;
            };

            // src: PC_PDB_2019 0x14224a180
            template <>
            UnboxArgV2<unsigned long, long, long>::~UnboxArgV2()
            {
            }
        }
    }
}
}   // namespace f4m_14224a180

// @f4 0x14224a1e0
// Scaleform::GFx::AS3::UnboxArgV2<bool,double,double>::~UnboxArgV2<bool,double,double>
namespace f4m_14224a1f0 {
// src: PC_PDB_2019 0x14224a1f0 (AS3 UnboxArgV1/V2/V3<bool, ...>::~UnboxArg)
// Destructor: unless the VM is in exception state, store the converted boolean into the result Value.
namespace Scaleform { namespace GFx { namespace AS3 {
struct ValueUnion {
    ValueUnion(bool v) { VBool = v; }
    union { bool VBool; unsigned int VUInt; void *Object; };
    void *second;
};
struct Value {
    unsigned int Flags; int pad; unsigned long long Bits; ValueUnion value;
    void SetBool(bool b)
    {
        Flags = (Flags & ~0x1eu) | 1;
        value = ValueUnion(b);
    }
};
struct VM {
    char pad[0xa8];
    bool HandleException;
};
struct UnboxArgV1Bool {
    VM *vm;
    Value *result;
    bool r;
};
} } }
using namespace Scaleform::GFx::AS3;

void AS3_UnboxArgV2_dtor_2(UnboxArgV1Bool *self)
{
    if (!self->vm->HandleException) {
        Value *out = self->result;
        bool converted = self->r;
        out->SetBool(converted);
    }
}
}   // namespace f4m_14224a1f0

// @f4 0x14224a220
// Scaleform::GFx::AS3::UnboxArgV2<bool,Scaleform::GFx::AS3::Instances::fl_geom::Point *,unsigned long>::~UnboxArgV2<bool,Scaleform::GFx::AS3::Instances::fl_geom::Point *,unsigned long>
namespace f4m_14224a230 {
// src: PC_PDB_2019 0x14224a230
namespace Scaleform { namespace GFx { namespace AS3 {

namespace Instances { namespace fl_display { class BitmapData; } namespace fl_geom { class Rectangle; class Point; } }

class VM
{
public:
    char pad[0xa8];
    bool HandleException;
    bool IsException() const { return HandleException; }
};

class Value
{
public:
    union VU
    {
        bool VBool;
        int VS32;
        unsigned int VU32;
        double VNumber;
        struct { void* p1; void* p2; } VPair;
        VU() {}
        VU(bool v) { VBool = v; }
        VU(int v) { VS32 = v; }
        VU(unsigned int v) { VU32 = v; }
    };
    unsigned int Flags;
    void* Bonus;
    VU value;

    void SetBool(bool v) { Flags = (Flags & ~0x1Fu) | 1; value = VU(v); }
    void SetSInt32(int v) { Flags = (Flags & ~0x1Fu) | 2; value = VU(v); }
    void SetUInt32(unsigned int v) { Flags = (Flags & ~0x1Fu) | 3; value = VU(v); }
    void Set(bool v) { SetBool(v); }
    void Set(long v) { SetSInt32(v); }
    void Set(unsigned long v) { SetUInt32(v); }
};

template <typename R> class UnboxArgV0
{
public:
    VM& vm;
    Value& result;
    R r;
    ~UnboxArgV0()
    {
        if (!vm.IsException())
        {
            Value& res = result;
            res.Set(r);
        }
    }
};

template <typename R, typename A0> class UnboxArgV1 : public UnboxArgV0<R> { public: A0 a0; ~UnboxArgV1() {} };
template <typename R, typename A0, typename A1> class UnboxArgV2 : public UnboxArgV1<R, A0> { public: A1 a1; ~UnboxArgV2() {} };
template <typename R, typename A0, typename A1, typename A2> class UnboxArgV3 : public UnboxArgV2<R, A0, A1> { public: A2 a2; ~UnboxArgV3() {} };
template <typename R, typename A0, typename A1, typename A2, typename A3> class UnboxArgV4 : public UnboxArgV3<R, A0, A1, A2> { public: A3 a3; ~UnboxArgV4() {} };
template <typename R, typename A0, typename A1, typename A2, typename A3, typename A4> class UnboxArgV5 : public UnboxArgV4<R, A0, A1, A2, A3> { public: A4 a4; ~UnboxArgV5() {} };
template <typename R, typename A0, typename A1, typename A2, typename A3, typename A4, typename A5> class UnboxArgV6 : public UnboxArgV5<R, A0, A1, A2, A3, A4> { public: A5 a5; ~UnboxArgV6() {} };

}}}

void AS3_UnboxArgV2_dtor_3(Scaleform::GFx::AS3::UnboxArgV2<bool,Scaleform::GFx::AS3::Instances::fl_geom::Point*,unsigned long>* p)
{
    p->~UnboxArgV2();
}
}   // namespace f4m_14224a230

// @f4 0x14224a2e0
// Scaleform::GFx::AS3::UnboxArgV3<long,Scaleform::GFx::AS3::Instances::fl_display::BitmapData *,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *,Scaleform::GFx::AS3::Instances::fl_geom::Point *>::~U
namespace f4m_14224a2f0 {
// src: PC_PDB_2019 0x14224a2f0
// Scaleform AS3 UnboxArgV3<long, Scaleform::GFx::AS3::Instances::fl_display::BitmapData*, Scaleform::GFx::AS3::Instances::fl_geom::Rectangle*, Scaleform::GFx::AS3::Instances::fl_geom::Point*>'s destructor: unless the VM is handling an exception, stores the returned long into
// the result value (kind set, the value union copied whole from a temporary).

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl_display
{
class BitmapData;
}
}

namespace Instances
{
namespace fl_geom
{
class Point;
}
}

namespace Instances
{
namespace fl_geom
{
class Rectangle;
}
}

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

class Value
{
public:
    enum
    {
        kThisKind = 2,
        kKindMask = 0x1f
    };

    struct VU
    {
        long V1;
        void* V2;
    };

    void SetKind(unsigned k) { Flags = (Flags & ~kKindMask) | k; }
    void AssignUnsafe(long v)
    {
        SetKind(kThisKind);
        VU u;
        u.V1 = v;
        value = u;
    }

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    VU value;
};

template <class T>
inline void BoxArgV(Value& arResult, const T& arValue)
{
    Value& rResult = arResult;
    rResult.AssignUnsafe(arValue);
}

template <class R>
struct UnboxArgV0
{
    __forceinline ~UnboxArgV0()
    {
        if (!vm.IsException())
            BoxArgV(result, r);
    }

    VM& vm;
    Value& result;
    R r;
};

template <class R, class A0, class A1, class A2>
struct UnboxArgV3 : public UnboxArgV0<R>
{
    ~UnboxArgV3();

    A0 a0;
    A1 a1;
    A2 a2;
};

template <>
UnboxArgV3<long, Scaleform::GFx::AS3::Instances::fl_display::BitmapData*, Scaleform::GFx::AS3::Instances::fl_geom::Rectangle*, Scaleform::GFx::AS3::Instances::fl_geom::Point*>::~UnboxArgV3()
{
}
}
}
}
}   // namespace f4m_14224a2f0

// @f4 0x14224a330
// Scaleform::GFx::AS3::UnboxArgV3<bool,double,double,bool>::~UnboxArgV3<bool,double,double,bool>
namespace f4m_14224a340 {
// src: PC_PDB_2019 0x14224a340 (AS3 UnboxArgV1/V2/V3<bool, ...>::~UnboxArg)
// Destructor: unless the VM is in exception state, store the converted boolean into the result Value.
namespace Scaleform { namespace GFx { namespace AS3 {
struct ValueUnion {
    ValueUnion(bool v) { VBool = v; }
    union { bool VBool; unsigned int VUInt; void *Object; };
    void *second;
};
struct Value {
    unsigned int Flags; int pad; unsigned long long Bits; ValueUnion value;
    void SetBool(bool b)
    {
        Flags = (Flags & ~0x1eu) | 1;
        value = ValueUnion(b);
    }
};
struct VM {
    char pad[0xa8];
    bool HandleException;
};
struct UnboxArgV1Bool {
    VM *vm;
    Value *result;
    bool r;
};
} } }
using namespace Scaleform::GFx::AS3;

void AS3_UnboxArgV3_dtor(UnboxArgV1Bool *self)
{
    if (!self->vm->HandleException) {
        Value *out = self->result;
        bool converted = self->r;
        out->SetBool(converted);
    }
}
}   // namespace f4m_14224a340

// @f4 0x14224a370
// Scaleform::GFx::AS3::UnboxArgV3<bool,Scaleform::GFx::AS3::Instances::fl_geom::Point *,unsigned long,Scaleform::GFx::AS3::Value const &>::~UnboxArgV3<bool,Scaleform::GFx::AS3::Instances::fl_geom::Point
namespace f4m_14224a380 {
// src: PC_PDB_2019 0x14224a380
namespace Scaleform { namespace GFx { namespace AS3 {

namespace Instances { namespace fl_display { class BitmapData; } namespace fl_geom { class Rectangle; class Point; } }

class VM
{
public:
    char pad[0xa8];
    bool HandleException;
    bool IsException() const { return HandleException; }
};

class Value
{
public:
    union VU
    {
        bool VBool;
        int VS32;
        unsigned int VU32;
        double VNumber;
        struct { void* p1; void* p2; } VPair;
        VU() {}
        VU(bool v) { VBool = v; }
        VU(int v) { VS32 = v; }
        VU(unsigned int v) { VU32 = v; }
    };
    unsigned int Flags;
    void* Bonus;
    VU value;

    void SetBool(bool v) { Flags = (Flags & ~0x1Fu) | 1; value = VU(v); }
    void SetSInt32(int v) { Flags = (Flags & ~0x1Fu) | 2; value = VU(v); }
    void SetUInt32(unsigned int v) { Flags = (Flags & ~0x1Fu) | 3; value = VU(v); }
    void Set(bool v) { SetBool(v); }
    void Set(long v) { SetSInt32(v); }
    void Set(unsigned long v) { SetUInt32(v); }
};

template <typename R> class UnboxArgV0
{
public:
    VM& vm;
    Value& result;
    R r;
    ~UnboxArgV0()
    {
        if (!vm.IsException())
        {
            Value& res = result;
            res.Set(r);
        }
    }
};

template <typename R, typename A0> class UnboxArgV1 : public UnboxArgV0<R> { public: A0 a0; ~UnboxArgV1() {} };
template <typename R, typename A0, typename A1> class UnboxArgV2 : public UnboxArgV1<R, A0> { public: A1 a1; ~UnboxArgV2() {} };
template <typename R, typename A0, typename A1, typename A2> class UnboxArgV3 : public UnboxArgV2<R, A0, A1> { public: A2 a2; ~UnboxArgV3() {} };
template <typename R, typename A0, typename A1, typename A2, typename A3> class UnboxArgV4 : public UnboxArgV3<R, A0, A1, A2> { public: A3 a3; ~UnboxArgV4() {} };
template <typename R, typename A0, typename A1, typename A2, typename A3, typename A4> class UnboxArgV5 : public UnboxArgV4<R, A0, A1, A2, A3> { public: A4 a4; ~UnboxArgV5() {} };
template <typename R, typename A0, typename A1, typename A2, typename A3, typename A4, typename A5> class UnboxArgV6 : public UnboxArgV5<R, A0, A1, A2, A3, A4> { public: A5 a5; ~UnboxArgV6() {} };

}}}

void AS3_UnboxArgV3_dtor_2(Scaleform::GFx::AS3::UnboxArgV3<bool,Scaleform::GFx::AS3::Instances::fl_geom::Point*,unsigned long,Scaleform::GFx::AS3::Value const &>* p)
{
    p->~UnboxArgV3();
}
}   // namespace f4m_14224a380

// @f4 0x14224a420
// Scaleform::GFx::AS3::UnboxArgV4<long,Scaleform::GFx::AS3::Instances::fl_display::BitmapData *,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *,Scaleform::GFx::AS3::Instances::fl_geom::Point *,long
namespace f4m_14224a430 {
// src: PC_PDB_2019 0x14224a430
namespace Scaleform { namespace GFx { namespace AS3 {

namespace Instances { namespace fl_display { class BitmapData; } namespace fl_geom { class Rectangle; class Point; } }

class VM
{
public:
    char pad[0xa8];
    bool HandleException;
    bool IsException() const { return HandleException; }
};

class Value
{
public:
    union VU
    {
        bool VBool;
        int VS32;
        unsigned int VU32;
        double VNumber;
        struct { void* p1; void* p2; } VPair;
        VU() {}
        VU(bool v) { VBool = v; }
        VU(int v) { VS32 = v; }
        VU(unsigned int v) { VU32 = v; }
    };
    unsigned int Flags;
    void* Bonus;
    VU value;

    void SetBool(bool v) { Flags = (Flags & ~0x1Fu) | 1; value = VU(v); }
    void SetSInt32(int v) { Flags = (Flags & ~0x1Fu) | 2; value = VU(v); }
    void SetUInt32(unsigned int v) { Flags = (Flags & ~0x1Fu) | 3; value = VU(v); }
    void Set(bool v) { SetBool(v); }
    void Set(long v) { SetSInt32(v); }
    void Set(unsigned long v) { SetUInt32(v); }
};

template <typename R> class UnboxArgV0
{
public:
    VM& vm;
    Value& result;
    R r;
    ~UnboxArgV0()
    {
        if (!vm.IsException())
        {
            Value& res = result;
            res.Set(r);
        }
    }
};

template <typename R, typename A0> class UnboxArgV1 : public UnboxArgV0<R> { public: A0 a0; ~UnboxArgV1() {} };
template <typename R, typename A0, typename A1> class UnboxArgV2 : public UnboxArgV1<R, A0> { public: A1 a1; ~UnboxArgV2() {} };
template <typename R, typename A0, typename A1, typename A2> class UnboxArgV3 : public UnboxArgV2<R, A0, A1> { public: A2 a2; ~UnboxArgV3() {} };
template <typename R, typename A0, typename A1, typename A2, typename A3> class UnboxArgV4 : public UnboxArgV3<R, A0, A1, A2> { public: A3 a3; ~UnboxArgV4() {} };
template <typename R, typename A0, typename A1, typename A2, typename A3, typename A4> class UnboxArgV5 : public UnboxArgV4<R, A0, A1, A2, A3> { public: A4 a4; ~UnboxArgV5() {} };
template <typename R, typename A0, typename A1, typename A2, typename A3, typename A4, typename A5> class UnboxArgV6 : public UnboxArgV5<R, A0, A1, A2, A3, A4> { public: A5 a5; ~UnboxArgV6() {} };

}}}

void AS3_UnboxArgV4_dtor(Scaleform::GFx::AS3::UnboxArgV4<long,Scaleform::GFx::AS3::Instances::fl_display::BitmapData*,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle*,Scaleform::GFx::AS3::Instances::fl_geom::Point*,long>* p)
{
    p->~UnboxArgV4();
}
}   // namespace f4m_14224a430

// @f4 0x14224a460
// Scaleform::GFx::AS3::UnboxArgV4<bool,Scaleform::GFx::AS3::Instances::fl_geom::Point *,unsigned long,Scaleform::GFx::AS3::Value const &,Scaleform::GFx::AS3::Instances::fl_geom::Point *>::~UnboxArgV4<bo
namespace f4m_14224a470 {
// src: PC_PDB_2019 0x14224a470
namespace Scaleform { namespace GFx { namespace AS3 {

namespace Instances { namespace fl_display { class BitmapData; } namespace fl_geom { class Rectangle; class Point; } }

class VM
{
public:
    char pad[0xa8];
    bool HandleException;
    bool IsException() const { return HandleException; }
};

class Value
{
public:
    union VU
    {
        bool VBool;
        int VS32;
        unsigned int VU32;
        double VNumber;
        struct { void* p1; void* p2; } VPair;
        VU() {}
        VU(bool v) { VBool = v; }
        VU(int v) { VS32 = v; }
        VU(unsigned int v) { VU32 = v; }
    };
    unsigned int Flags;
    void* Bonus;
    VU value;

    void SetBool(bool v) { Flags = (Flags & ~0x1Fu) | 1; value = VU(v); }
    void SetSInt32(int v) { Flags = (Flags & ~0x1Fu) | 2; value = VU(v); }
    void SetUInt32(unsigned int v) { Flags = (Flags & ~0x1Fu) | 3; value = VU(v); }
    void Set(bool v) { SetBool(v); }
    void Set(long v) { SetSInt32(v); }
    void Set(unsigned long v) { SetUInt32(v); }
};

template <typename R> class UnboxArgV0
{
public:
    VM& vm;
    Value& result;
    R r;
    ~UnboxArgV0()
    {
        if (!vm.IsException())
        {
            Value& res = result;
            res.Set(r);
        }
    }
};

template <typename R, typename A0> class UnboxArgV1 : public UnboxArgV0<R> { public: A0 a0; ~UnboxArgV1() {} };
template <typename R, typename A0, typename A1> class UnboxArgV2 : public UnboxArgV1<R, A0> { public: A1 a1; ~UnboxArgV2() {} };
template <typename R, typename A0, typename A1, typename A2> class UnboxArgV3 : public UnboxArgV2<R, A0, A1> { public: A2 a2; ~UnboxArgV3() {} };
template <typename R, typename A0, typename A1, typename A2, typename A3> class UnboxArgV4 : public UnboxArgV3<R, A0, A1, A2> { public: A3 a3; ~UnboxArgV4() {} };
template <typename R, typename A0, typename A1, typename A2, typename A3, typename A4> class UnboxArgV5 : public UnboxArgV4<R, A0, A1, A2, A3> { public: A4 a4; ~UnboxArgV5() {} };
template <typename R, typename A0, typename A1, typename A2, typename A3, typename A4, typename A5> class UnboxArgV6 : public UnboxArgV5<R, A0, A1, A2, A3, A4> { public: A5 a5; ~UnboxArgV6() {} };

}}}

void AS3_UnboxArgV4_dtor_2(Scaleform::GFx::AS3::UnboxArgV4<bool,Scaleform::GFx::AS3::Instances::fl_geom::Point*,unsigned long,Scaleform::GFx::AS3::Value const &,Scaleform::GFx::AS3::Instances::fl_geom::Point*>* p)
{
    p->~UnboxArgV4();
}
}   // namespace f4m_14224a470

// @f4 0x14224a4f0
// Scaleform::GFx::AS3::UnboxArgV5<long,Scaleform::GFx::AS3::Instances::fl_display::BitmapData *,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *,Scaleform::GFx::AS3::Instances::fl_geom::Point *,long
namespace f4m_14224a500 {
// src: PC_PDB_2019 0x14224a500
namespace Scaleform { namespace GFx { namespace AS3 {

namespace Instances { namespace fl_display { class BitmapData; } namespace fl_geom { class Rectangle; class Point; } }

class VM
{
public:
    char pad[0xa8];
    bool HandleException;
    bool IsException() const { return HandleException; }
};

class Value
{
public:
    union VU
    {
        bool VBool;
        int VS32;
        unsigned int VU32;
        double VNumber;
        struct { void* p1; void* p2; } VPair;
        VU() {}
        VU(bool v) { VBool = v; }
        VU(int v) { VS32 = v; }
        VU(unsigned int v) { VU32 = v; }
    };
    unsigned int Flags;
    void* Bonus;
    VU value;

    void SetBool(bool v) { Flags = (Flags & ~0x1Fu) | 1; value = VU(v); }
    void SetSInt32(int v) { Flags = (Flags & ~0x1Fu) | 2; value = VU(v); }
    void SetUInt32(unsigned int v) { Flags = (Flags & ~0x1Fu) | 3; value = VU(v); }
    void Set(bool v) { SetBool(v); }
    void Set(long v) { SetSInt32(v); }
    void Set(unsigned long v) { SetUInt32(v); }
};

template <typename R> class UnboxArgV0
{
public:
    VM& vm;
    Value& result;
    R r;
    ~UnboxArgV0()
    {
        if (!vm.IsException())
        {
            Value& res = result;
            res.Set(r);
        }
    }
};

template <typename R, typename A0> class UnboxArgV1 : public UnboxArgV0<R> { public: A0 a0; ~UnboxArgV1() {} };
template <typename R, typename A0, typename A1> class UnboxArgV2 : public UnboxArgV1<R, A0> { public: A1 a1; ~UnboxArgV2() {} };
template <typename R, typename A0, typename A1, typename A2> class UnboxArgV3 : public UnboxArgV2<R, A0, A1> { public: A2 a2; ~UnboxArgV3() {} };
template <typename R, typename A0, typename A1, typename A2, typename A3> class UnboxArgV4 : public UnboxArgV3<R, A0, A1, A2> { public: A3 a3; ~UnboxArgV4() {} };
template <typename R, typename A0, typename A1, typename A2, typename A3, typename A4> class UnboxArgV5 : public UnboxArgV4<R, A0, A1, A2, A3> { public: A4 a4; ~UnboxArgV5() {} };
template <typename R, typename A0, typename A1, typename A2, typename A3, typename A4, typename A5> class UnboxArgV6 : public UnboxArgV5<R, A0, A1, A2, A3, A4> { public: A5 a5; ~UnboxArgV6() {} };

}}}

void AS3_UnboxArgV5_dtor(Scaleform::GFx::AS3::UnboxArgV5<long,Scaleform::GFx::AS3::Instances::fl_display::BitmapData*,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle*,Scaleform::GFx::AS3::Instances::fl_geom::Point*,long,long>* p)
{
    p->~UnboxArgV5();
}
}   // namespace f4m_14224a500

// @f4 0x14224a530
// Scaleform::GFx::AS3::UnboxArgV5<bool,Scaleform::GFx::AS3::Instances::fl_geom::Point *,unsigned long,Scaleform::GFx::AS3::Value const &,Scaleform::GFx::AS3::Instances::fl_geom::Point *,unsigned long>::
namespace f4m_14224a540 {
// src: PC_PDB_2019 0x14224a540
namespace Scaleform { namespace GFx { namespace AS3 {

namespace Instances { namespace fl_display { class BitmapData; } namespace fl_geom { class Rectangle; class Point; } }

class VM
{
public:
    char pad[0xa8];
    bool HandleException;
    bool IsException() const { return HandleException; }
};

class Value
{
public:
    union VU
    {
        bool VBool;
        int VS32;
        unsigned int VU32;
        double VNumber;
        struct { void* p1; void* p2; } VPair;
        VU() {}
        VU(bool v) { VBool = v; }
        VU(int v) { VS32 = v; }
        VU(unsigned int v) { VU32 = v; }
    };
    unsigned int Flags;
    void* Bonus;
    VU value;

    void SetBool(bool v) { Flags = (Flags & ~0x1Fu) | 1; value = VU(v); }
    void SetSInt32(int v) { Flags = (Flags & ~0x1Fu) | 2; value = VU(v); }
    void SetUInt32(unsigned int v) { Flags = (Flags & ~0x1Fu) | 3; value = VU(v); }
    void Set(bool v) { SetBool(v); }
    void Set(long v) { SetSInt32(v); }
    void Set(unsigned long v) { SetUInt32(v); }
};

template <typename R> class UnboxArgV0
{
public:
    VM& vm;
    Value& result;
    R r;
    ~UnboxArgV0()
    {
        if (!vm.IsException())
        {
            Value& res = result;
            res.Set(r);
        }
    }
};

template <typename R, typename A0> class UnboxArgV1 : public UnboxArgV0<R> { public: A0 a0; ~UnboxArgV1() {} };
template <typename R, typename A0, typename A1> class UnboxArgV2 : public UnboxArgV1<R, A0> { public: A1 a1; ~UnboxArgV2() {} };
template <typename R, typename A0, typename A1, typename A2> class UnboxArgV3 : public UnboxArgV2<R, A0, A1> { public: A2 a2; ~UnboxArgV3() {} };
template <typename R, typename A0, typename A1, typename A2, typename A3> class UnboxArgV4 : public UnboxArgV3<R, A0, A1, A2> { public: A3 a3; ~UnboxArgV4() {} };
template <typename R, typename A0, typename A1, typename A2, typename A3, typename A4> class UnboxArgV5 : public UnboxArgV4<R, A0, A1, A2, A3> { public: A4 a4; ~UnboxArgV5() {} };
template <typename R, typename A0, typename A1, typename A2, typename A3, typename A4, typename A5> class UnboxArgV6 : public UnboxArgV5<R, A0, A1, A2, A3, A4> { public: A5 a5; ~UnboxArgV6() {} };

}}}

void AS3_UnboxArgV5_dtor_2(Scaleform::GFx::AS3::UnboxArgV5<bool,Scaleform::GFx::AS3::Instances::fl_geom::Point*,unsigned long,Scaleform::GFx::AS3::Value const &,Scaleform::GFx::AS3::Instances::fl_geom::Point*,unsigned long>* p)
{
    p->~UnboxArgV5();
}
}   // namespace f4m_14224a540

// @f4 0x14224a5a0
// Scaleform::GFx::AS3::UnboxArgV6<long,Scaleform::GFx::AS3::Instances::fl_display::BitmapData *,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *,Scaleform::GFx::AS3::Instances::fl_geom::Point *,long
namespace f4m_14224a5b0 {
// src: PC_PDB_2019 0x14224a5b0
namespace Scaleform { namespace GFx { namespace AS3 {

namespace Instances { namespace fl_display { class BitmapData; } namespace fl_geom { class Rectangle; class Point; } }

class VM
{
public:
    char pad[0xa8];
    bool HandleException;
    bool IsException() const { return HandleException; }
};

class Value
{
public:
    union VU
    {
        bool VBool;
        int VS32;
        unsigned int VU32;
        double VNumber;
        struct { void* p1; void* p2; } VPair;
        VU() {}
        VU(bool v) { VBool = v; }
        VU(int v) { VS32 = v; }
        VU(unsigned int v) { VU32 = v; }
    };
    unsigned int Flags;
    void* Bonus;
    VU value;

    void SetBool(bool v) { Flags = (Flags & ~0x1Fu) | 1; value = VU(v); }
    void SetSInt32(int v) { Flags = (Flags & ~0x1Fu) | 2; value = VU(v); }
    void SetUInt32(unsigned int v) { Flags = (Flags & ~0x1Fu) | 3; value = VU(v); }
    void Set(bool v) { SetBool(v); }
    void Set(long v) { SetSInt32(v); }
    void Set(unsigned long v) { SetUInt32(v); }
};

template <typename R> class UnboxArgV0
{
public:
    VM& vm;
    Value& result;
    R r;
    ~UnboxArgV0()
    {
        if (!vm.IsException())
        {
            Value& res = result;
            res.Set(r);
        }
    }
};

template <typename R, typename A0> class UnboxArgV1 : public UnboxArgV0<R> { public: A0 a0; ~UnboxArgV1() {} };
template <typename R, typename A0, typename A1> class UnboxArgV2 : public UnboxArgV1<R, A0> { public: A1 a1; ~UnboxArgV2() {} };
template <typename R, typename A0, typename A1, typename A2> class UnboxArgV3 : public UnboxArgV2<R, A0, A1> { public: A2 a2; ~UnboxArgV3() {} };
template <typename R, typename A0, typename A1, typename A2, typename A3> class UnboxArgV4 : public UnboxArgV3<R, A0, A1, A2> { public: A3 a3; ~UnboxArgV4() {} };
template <typename R, typename A0, typename A1, typename A2, typename A3, typename A4> class UnboxArgV5 : public UnboxArgV4<R, A0, A1, A2, A3> { public: A4 a4; ~UnboxArgV5() {} };
template <typename R, typename A0, typename A1, typename A2, typename A3, typename A4, typename A5> class UnboxArgV6 : public UnboxArgV5<R, A0, A1, A2, A3, A4> { public: A5 a5; ~UnboxArgV6() {} };

}}}

void AS3_UnboxArgV6_dtor(Scaleform::GFx::AS3::UnboxArgV6<long,Scaleform::GFx::AS3::Instances::fl_display::BitmapData*,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle*,Scaleform::GFx::AS3::Instances::fl_geom::Point*,long,long,unsigned long>* p)
{
    p->~UnboxArgV6();
}
}   // namespace f4m_14224a5b0

// @f4 0x14224bf20
// Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl,328>::operator new   sf_refcount.h:223
namespace f4m_14224bf30 {
struct Object;

struct Object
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
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14(void*, void*, void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;

void Scaleform_RefCountBaseStatImpl_op_new(void* apArg1, void* apArg2)
{
    int tmp;
    tmp = 0x148;
    Scaleform_Memory_pGlobalHeap->vf14(apArg2, apArg1, &tmp);
}
}   // namespace f4m_14224bf30

// @f4 0x14224bff0
// Scaleform::Ptr<Scaleform::GFx::AS3::PtrReleaseProxy<328> >::operator=   sf_refcount.h:462
namespace f4m_14224c000 {
// src: PC_PDB_2019 0x14224c000
namespace Scaleform
{
	class Unnamed_14224c000;
	void Scaleform_RefCountImpl_Release(void* apObject);

	template <typename T>
	class Ptr
	{
	public:
		T* m_p;

		const Ptr& operator=(T& arObject);
	};

	template <typename T>
	const Ptr<T>& Ptr<T>::operator=(T& arObject)
	{
		if (m_p != 0)
			Scaleform_RefCountImpl_Release(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<Unnamed_14224c000>;
}
}   // namespace f4m_14224c000

// @f4 0x14224c030
// Scaleform::Ptr<Scaleform::GFx::DisplayObject>::operator=   sf_refcount.h:462
namespace f4m_14224c040 {
// src: PC_PDB_2019 0x14224c040
namespace Scaleform
{
	class Unnamed_14224c040;
	void Scaleform_RefCountNTSImpl_Release(void* apObject);

	template <typename T>
	class Ptr
	{
	public:
		T* m_p;

		const Ptr& operator=(T& arObject);
	};

	template <typename T>
	const Ptr<T>& Ptr<T>::operator=(T& arObject)
	{
		if (m_p != 0)
			Scaleform_RefCountNTSImpl_Release(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<Unnamed_14224c040>;
}
}   // namespace f4m_14224c040

// @f4 0x14224c070
// Scaleform::Ptr<Scaleform::GFx::DrawingContext>::operator=   sf_refcount.h:455
namespace f4m_14224c080 {
struct RefCounted
{
    uint8_t unknown000[8];
    int32_t refCount;
};

struct Holder
{
    RefCounted* object;
};

void Scaleform_RefCountNTSImpl_Release(RefCounted* object);

Holder* Scaleform_Ptr_op_assign_2(Holder* holder, RefCounted* replacement)
{
    if (replacement != NULL)
        ++replacement->refCount;

    RefCounted* previous = holder->object;
    if (previous != NULL)
        Scaleform_RefCountNTSImpl_Release(previous);

    holder->object = replacement;
    return holder;
}
}   // namespace f4m_14224c080

// @f4 0x14224c0c0
// Scaleform::Ptr<Scaleform::Render::Filter>::operator=   sf_refcount.h:455
namespace f4m_14224c0d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_op_assign_3(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg2, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = apArg2;
    return apArg1;
}
}   // namespace f4m_14224c0d0

// @f4 0x14224c100
// Scaleform::Ptr<Scaleform::Render::GradientData>::operator=   sf_refcount.h:462
namespace f4m_14224c110 {
// src: PC_PDB_2019 0x14224c110
namespace Scaleform
{
	namespace Render
	{
		class GradientData;
	}
	void Scaleform_RefCountImpl_Release(void* apObject);

	template <typename T>
	class Ptr
	{
	public:
		T* m_p;

		const Ptr& operator=(T& arObject);
	};

	template <typename T>
	const Ptr<T>& Ptr<T>::operator=(T& arObject)
	{
		if (m_p != 0)
			Scaleform_RefCountImpl_Release(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<Render::GradientData>;
}
}   // namespace f4m_14224c110

// @f4 0x14224c140
// Scaleform::Ptr<Scaleform::Render::ImageBase>::operator=   sf_refcount.h:462
namespace f4m_14224c150 {
struct RefTarget_14224c150 {
    virtual void unk00();
    virtual void unk08();
    virtual void Release();
};

struct RefHolder_14224c150 {
    RefTarget_14224c150* target;
};

RefHolder_14224c150* Scaleform_Ptr_op_assign_4(RefHolder_14224c150* holder, RefTarget_14224c150* value)
{
    RefTarget_14224c150* current = holder->target;
    if (current)
        current->Release();
    holder->target = value;
    return holder;
}
}   // namespace f4m_14224c150

// @f4 0x14224c180
// Scaleform::Ptr<Scaleform::Render::ImageBase>::operator=   sf_refcount.h:455
namespace f4m_14224c190 {
struct ManagedObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
};

struct ObjectSlot
{
    ManagedObject* object;
};

ObjectSlot* Scaleform_Ptr_op_assign_5(ObjectSlot* slot, ManagedObject* object)
{
    if (object)
        object->unknown008();
    ManagedObject* previous = slot->object;
    if (previous)
        previous->unknown010();
    slot->object = object;
    return slot;
}
}   // namespace f4m_14224c190

// @f4 0x14224c240
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::BitmapData>::operator=   as3_abc_type.h:193
namespace f4m_14224c250 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);

RCntPtr** target_14224c250(RCntPtr** self, RCntPtr** other) {
    if (other != self) {
        RCntPtr* p = *other;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        RCntPtr* old = *self;
        if (old) {
            if (reinterpret_cast<uintptr_t>(old) & 1) {
                *self = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(old) - 1);
            } else if ((old->refCount20 & 0x3fffff) != 0) {
                --old->refCount20;
                AS3_RefCountBaseGC_ReleaseInternal(old);
            }
        }
        *self = *other;
    }
    return self;
}
}   // namespace f4m_14224c250

// @f4 0x14224c330
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Graphics>::operator=   as3_abc_type.h:193
namespace f4m_14224c340 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);

RCntPtr** target_14224c340(RCntPtr** self, RCntPtr** other) {
    if (other != self) {
        RCntPtr* p = *other;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        RCntPtr* old = *self;
        if (old) {
            if (reinterpret_cast<uintptr_t>(old) & 1) {
                *self = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(old) - 1);
            } else if ((old->refCount20 & 0x3fffff) != 0) {
                --old->refCount20;
                AS3_RefCountBaseGC_ReleaseInternal(old);
            }
        }
        *self = *other;
    }
    return self;
}
}   // namespace f4m_14224c340

// @f4 0x14224c3a0
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Loader>::operator=   as3_abc_type.h:193
namespace f4m_14224c3b0 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);

RCntPtr** target_14224c3b0(RCntPtr** self, RCntPtr** other) {
    if (other != self) {
        RCntPtr* p = *other;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        RCntPtr* old = *self;
        if (old) {
            if (reinterpret_cast<uintptr_t>(old) & 1) {
                *self = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(old) - 1);
            } else if ((old->refCount20 & 0x3fffff) != 0) {
                --old->refCount20;
                AS3_RefCountBaseGC_ReleaseInternal(old);
            }
        }
        *self = *other;
    }
    return self;
}
}   // namespace f4m_14224c3b0

// @f4 0x14224c410
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo>::operator=   as3_abc_type.h:193
namespace f4m_14224c420 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);

RCntPtr** target_14224c420(RCntPtr** self, RCntPtr** other) {
    if (other != self) {
        RCntPtr* p = *other;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        RCntPtr* old = *self;
        if (old) {
            if (reinterpret_cast<uintptr_t>(old) & 1) {
                *self = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(old) - 1);
            } else if ((old->refCount20 & 0x3fffff) != 0) {
                --old->refCount20;
                AS3_RefCountBaseGC_ReleaseInternal(old);
            }
        }
        *self = *other;
    }
    return self;
}
}   // namespace f4m_14224c420

// @f4 0x14224c4b0
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Scene>::operator=   as3_abc_type.h:193
namespace f4m_14224c4c0 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);

RCntPtr** target_14224c4c0(RCntPtr** self, RCntPtr** other) {
    if (other != self) {
        RCntPtr* p = *other;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        RCntPtr* old = *self;
        if (old) {
            if (reinterpret_cast<uintptr_t>(old) & 1) {
                *self = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(old) - 1);
            } else if ((old->refCount20 & 0x3fffff) != 0) {
                --old->refCount20;
                AS3_RefCountBaseGC_ReleaseInternal(old);
            }
        }
        *self = *other;
    }
    return self;
}
}   // namespace f4m_14224c4c0

// @f4 0x14224c550
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot>::operator=   as3_abc_type.h:193
namespace f4m_14224c560 {
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			template <int Stat>
			class RefCountBaseGC
			{
			public:
				void AddRef() { RefCount = (RefCount + 1) & 0x8FBFFFFF; }
				void Release()
				{
					if ((RefCount & 0x3FFFFF) != 0) {
						--RefCount;
						ReleaseInternal();
					}
				}
				uint8_t unk00[0x20];
				uint32_t RefCount;  // 20

			private:
				void ReleaseInternal() const;
			};

			namespace Instances
			{
				namespace fl { class Object : public RefCountBaseGC<328> {}; }
				namespace fl_text { class TextSnapshot : public fl::Object {}; }
			}

			template <class T>
			class SPtr
			{
			public:
				SPtr(const SPtr& other) : pObject(other.pObject)
				{
					if (pObject)
						pObject->AddRef();
				}
				~SPtr()
				{
					if (pObject) {
						if (reinterpret_cast<uintptr_t>(pObject) & 1)
							pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
						else
							pObject->Release();
					}
				}
				T* GetPtr() const { return pObject; }
				SPtr& operator=(const SPtr& other);
				T* pObject;
			};

			// src: PC_PDB_2019 0x14224c560
			template <>
			SPtr<Instances::fl_text::TextSnapshot>& SPtr<Instances::fl_text::TextSnapshot>::operator=(const SPtr<Instances::fl_text::TextSnapshot>& other)
			{
				if (&other != this) {
					if (other.pObject)
						other.pObject->AddRef();
					if (pObject) {
						if (reinterpret_cast<uintptr_t>(pObject) & 1)
							pObject = reinterpret_cast<Instances::fl_text::TextSnapshot*>(reinterpret_cast<uintptr_t>(pObject) - 1);
						else
							pObject->Release();
					}
					pObject = other.pObject;
				}
				return *this;
			}
		}
	}
}
}   // namespace f4m_14224c560

// @f4 0x14224c5c0
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Transform>::operator=   as3_abc_type.h:193
namespace f4m_14224c5d0 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);

RCntPtr** target_14224c5d0(RCntPtr** self, RCntPtr** other) {
    if (other != self) {
        RCntPtr* p = *other;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        RCntPtr* old = *self;
        if (old) {
            if (reinterpret_cast<uintptr_t>(old) & 1) {
                *self = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(old) - 1);
            } else if ((old->refCount20 & 0x3fffff) != 0) {
                --old->refCount20;
                AS3_RefCountBaseGC_ReleaseInternal(old);
            }
        }
        *self = *other;
    }
    return self;
}
}   // namespace f4m_14224c5d0

// @f4 0x14224f0f0
// Scaleform::GFx::AS3::RefCountCollector<328>::AddDelayedReleaseProxy   as3_gc.h:797
namespace f4m_14224f100 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x98];
    void* m98; // +0x98
};

struct Object2
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

void* Scaleform_RefCountImpl_AddRef(void*);
void* Scaleform_RefCountImpl_Release(void*);

void AS3_RefCountCollector_AddDelayedReleaseProxy(Object* apArg1, Object2* apArg2)
{
    if (apArg2 != 0)
    {
        if (apArg1->m98 == 0)
        {
            Scaleform_RefCountImpl_AddRef(apArg2);
            if (apArg1->m98 != 0)
            {
                Scaleform_RefCountImpl_Release(apArg1->m98);
            }
            apArg1->m98 = apArg2;
            if (apArg2->m20 != 0)
            {
                Scaleform_RefCountImpl_Release(apArg2->m20);
            }
            apArg2->m20 = 0;
            return;
        }
        Scaleform_RefCountImpl_AddRef(apArg1->m98);
        if (apArg2->m20 != 0)
        {
            Scaleform_RefCountImpl_Release(apArg2->m20);
        }
        apArg2->m20 = apArg1->m98;
        Scaleform_RefCountImpl_AddRef(apArg2);
        if (apArg1->m98 != 0)
        {
            Scaleform_RefCountImpl_Release(apArg1->m98);
        }
        apArg1->m98 = apArg2;
    }
}
}   // namespace f4m_14224f100

// @f4 0x14224f3e0
// Scaleform::GFx::AS3::Value::Assign   as3_value.h:519
namespace f4m_14224f3f0 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value;
void AS3_Value_ReleaseInternal(Value* value);

class Value
{
public:
    void Assign(long v);

private:
    enum Kind
    {
        kInteger = 2,
        kLastPrimitive = 9,
        kKindMask = 0x1f
    };

    union Extra
    {
        void* pointer;
        uint64_t bits;
    };

    union VU
    {
        explicit VU(long v) : VInt(v) {}
        long VInt;
        double VNumber;
        double words[2];
    };

    void ReleaseWeakRef();

    unsigned long Flags;
    Extra Bonus;
    VU value;
};

// src: PC_PDB_2019 0x14224f3f0
void Value::Assign(long v)
{
    const unsigned long flags = Flags;
    const Kind kind = static_cast<Kind>(flags & kKindMask);
    if (kind > kLastPrimitive)
    {
        if (static_cast<unsigned char>(flags >> 9) & 1)
            ReleaseWeakRef();
        else
            AS3_Value_ReleaseInternal(this);
    }
    Flags = (Flags & ~kKindMask) | kInteger;
    const VU number(v);
    value = number;
}
}
}
}
}   // namespace f4m_14224f3f0

// @f4 0x14224f440
// Scaleform::GFx::AS3::Value::Assign   as3_value.h:536
namespace f4m_14224f450 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value;
void AS3_Value_ReleaseInternal(Value* value);

class Value
{
public:
    void Assign(unsigned long v);

private:
    enum Kind
    {
        kUnsignedInteger = 3,
        kLastPrimitive = 9,
        kKindMask = 0x1f
    };

    union Extra
    {
        void* pointer;
        uint64_t bits;
    };

    union VU
    {
        explicit VU(unsigned long v) : VUInt(v) {}
        unsigned long VUInt;
        double VNumber;
        double words[2];
    };

    void ReleaseWeakRef();

    unsigned long Flags;
    Extra Bonus;
    VU value;
};

// src: PC_PDB_2019 0x14224f450
void Value::Assign(unsigned long v)
{
    const unsigned long flags = Flags;
    const Kind kind = static_cast<Kind>(flags & kKindMask);
    if (kind > kLastPrimitive)
    {
        if (static_cast<unsigned char>(flags >> 9) & 1)
            ReleaseWeakRef();
        else
            AS3_Value_ReleaseInternal(this);
    }
    Flags = (Flags & ~kKindMask) | kUnsignedInteger;
    const VU number(v);
    value = number;
}
}
}
}
}   // namespace f4m_14224f450

// @f4 0x14224f4a0
// Scaleform::GFx::AS3::Value::Assign   as3_value.h:572
namespace f4m_14224f4b0 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value;
void AS3_Value_ReleaseInternal(Value* value);

class Value
{
public:
    void Assign(double v);

private:
    enum Kind
    {
        kNumber = 4,
        kLastPrimitive = 9,
        kKindMask = 0x1f
    };

    union Extra
    {
        void* pointer;
        uint64_t bits;
    };

    union VU
    {
        explicit VU(double number) : VNumber(number) {}
        double VNumber;
        double words[2];
    };

    void ReleaseWeakRef();

    unsigned long Flags;
    Extra Bonus;
    VU value;
};

// src: PC_PDB_2019 0x14224f4b0
void Value::Assign(double v)
{
    const VU number(v);
    const unsigned long flags = Flags;
    const Kind kind = static_cast<Kind>(flags & kKindMask);
    if (kind > kLastPrimitive)
    {
        if (static_cast<unsigned char>(flags >> 9) & 1)
            ReleaseWeakRef();
        else
            AS3_Value_ReleaseInternal(this);
    }
    Flags = (Flags & ~kKindMask) | kNumber;
    value = number;
}
}
}
}
}   // namespace f4m_14224f4b0

// @f4 0x14224f6b0
// Scaleform::ConstructorMov<Scaleform::String>::ConstructArray   sf_allocator.h:338
namespace f4m_14224f6c0 {
extern void Scaleform_String_ctor(uint64_t);

void Scaleform_ConstructorMov_ConstructArray(int64_t argument1,int64_t argument2)
{
  if (argument2 != 0) {
    do {
      if (argument1 != 0) {
        Scaleform_String_ctor((uint64_t)(argument1));
      }
      argument1 = argument1 + 8;
      argument2 = argument2 + -1;
    } while (argument2 != 0);
  }
  return;
}
}   // namespace f4m_14224f6c0

// @f4 0x142250900
// Scaleform::ConstructorCPP<Scaleform::GFx::AS3::Instances::fl_display::MovieClip::FrameScript::Descr>::DestructArray   sf_allocator.h:438
namespace f4m_142250910 {
struct Item_142250910
{
    uint32_t flags;               
    uint8_t unk04[0x24];          
};

void AS3_Value_ReleaseWeakRef(Item_142250910* item);
void AS3_Value_ReleaseInternal(Item_142250910* item);

void Scaleform_ConstructorCPP_DestructArray(Item_142250910* items, uint64_t count)
{
    Item_142250910* item = &items[count - 1];

    if (count == 0)
        return;

    while (count != 0)
    {
        uint32_t flags = item->flags;
        if ((int)(flags & 0x1F) > 9)
        {
            if (((uint8_t)(flags >> 9) & 1) != 0)
                AS3_Value_ReleaseWeakRef(item);
            else
                AS3_Value_ReleaseInternal(item);
        }
        --item;
        --count;
    }
}
}   // namespace f4m_142250910

// @f4 0x1422513d0
// Scaleform::GFx::AS3::VectorBase<long>::Get   as3_obj_vec_vectorbase.h:451
namespace f4m_1422513e0 {
namespace Scaleform { namespace GFx { namespace AS3 {

union ValuePayload {
    uint32_t u;
    uint64_t q[2];
};

struct Value {
    uint32_t Flags;
    uint32_t pad[3];
    ValuePayload payload;

    void Release(uint32_t flags);
private:
    void ReleaseWeakRef();      // src: PDB
public:
};

void AS3_Value_ReleaseInternal(Value* v);   // src: reasoned

inline void Value::Release(uint32_t flags)
{
    if ((int)(flags & 0x1f) > 9) {
        if ((uint8_t)(flags >> 9) & 1) {
            ReleaseWeakRef();
        } else {
            AS3_Value_ReleaseInternal(this);
        }
    }
}

struct VectorU32 {
    char pad[0x18];
    uint32_t* data;     // src: reasoned
    uint32_t size;      // src: reasoned (+0x20)
};

// src: PC_PDB_2019 0x1422513e0
void AS3_VectorBase_Get(const VectorU32* self, uint32_t ind, Value& v)
{
    if (ind < self->size) {
        uint32_t val = self->data[ind];
        v.Release(v.Flags);
        v.Flags = (v.Flags & 0xffffffe2) | 2;
        ValuePayload tmp;
        tmp.u = val;
        v.payload = tmp;
    }
}

}}}
}   // namespace f4m_1422513e0

// @f4 0x142251440
// Scaleform::GFx::AS3::VectorBase<unsigned long>::Get   as3_obj_vec_vectorbase.h:451
namespace f4m_142251450 {
namespace Scaleform { namespace GFx { namespace AS3 {

union ValuePayload {
    uint32_t u;
    uint64_t q[2];
};

struct Value {
    uint32_t Flags;
    uint32_t pad[3];
    ValuePayload payload;

    void Release(uint32_t flags);
private:
    void ReleaseWeakRef();      // src: PDB
public:
};

void AS3_Value_ReleaseInternal(Value* v);   // src: reasoned

inline void Value::Release(uint32_t flags)
{
    if ((int)(flags & 0x1f) > 9) {
        if ((uint8_t)(flags >> 9) & 1) {
            ReleaseWeakRef();
        } else {
            AS3_Value_ReleaseInternal(this);
        }
    }
}

struct VectorU32 {
    char pad[0x18];
    uint32_t* data;     // src: reasoned
    uint32_t size;      // src: reasoned (+0x20)
};

// src: PC_PDB_2019 0x142251450
void AS3_VectorBase_Get_2(const VectorU32* self, uint32_t ind, Value& v)
{
    if (ind < self->size) {
        uint32_t val = self->data[ind];
        v.Release(v.Flags);
        v.Flags = (v.Flags & 0xffffffe3) | 3;
        ValuePayload tmp;
        tmp.u = val;
        v.payload = tmp;
    }
}

}}}
}   // namespace f4m_142251450

// @f4 0x1422514b0
// Scaleform::GFx::AS3::VectorBase<double>::Get   as3_obj_vec_vectorbase.h:451
namespace f4m_1422514c0 {
namespace Scaleform { namespace GFx { namespace AS3 {

class Value
{
public:
    union VU
    {
        double NValue;
        void* VObj[2];
    };

    enum KindType { kNumber = 4, kNamespace = 9 };
    KindType GetKind() const { return KindType(Flags & 0x1F); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            AS3_Value_ReleaseInternal();
    }
    void AS3_Value_ReleaseInternal() throw();

    void SetNumber(double n)
    {
        if (IsRefCounted())
            Release();
        Flags &= ~0x1b;
        Flags |= kNumber;
        VU v;
        v.NValue = n;
        value = v;
    }

    uint32_t Flags;
    char pad[4];
    void* Bonus;
    VU value;
private:
    void ReleaseWeakRef() throw();
};

class ArrayBase { public: virtual void v0(); char pad[0x10]; };

template <class T>
class VectorBase : public ArrayBase
{
public:
    void Get(unsigned long ind, Value& v) const;

    T* Data;            // 0x18
    uint32_t Size;      // 0x20
};

// src: PC_PDB_2019 0x1422514c0
template <>
void VectorBase<double>::Get(unsigned long ind, Value& v) const
{
    if (ind < Size)
        v.SetNumber(Data[ind]);
}

} } }
}   // namespace f4m_1422514c0

// @f4 0x142251660
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::Get   as3_obj_vec_vector_double.h:128
namespace f4m_142251670 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value {
public:
    enum KindType {
        kUndefined = 0,
        kNumber = 4,
        kInt = 2,
        kUInt = 3,
        kNamespace = 10
    };

    struct VU { double VNumber; double VPad; };
    unsigned int Flags;
    unsigned int pad04;
    void* Bonus;
    VU value;

private:
    void ReleaseWeakRef();
    void ReleaseInternal();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
    bool IsRefCounted() const { return GetKind() > 9; }
    bool IsWeakRef() const { return (Flags & 0x200) != 0; }
    void Release() {
        if (IsRefCounted()) {
            if (IsWeakRef()) ReleaseWeakRef();
            else ReleaseInternal();
        }
    }
    void SetNumber(double v) {
        Release();
        Flags = (Flags & ~0x1Fu) | kNumber;
        VU u; u.VNumber = v; value = u;
    }
};

struct DoubleVector {
    char pad00[0x58];
    double* Data;
    unsigned int Size;
};

void fl_vec_Vector_double_Get(DoubleVector* apThis, unsigned int aiIndex, Value& arResult) {
    if (aiIndex < apThis->Size) {
        arResult.SetNumber(apThis->Data[aiIndex]);
    }
}

}
}
}
}   // namespace f4m_142251670

// @f4 0x1422516d0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_int::Get   as3_obj_vec_vector_int.h:129
namespace f4m_1422516e0 {
namespace Scaleform { namespace GFx { namespace AS3 {

union ValuePayload {
    uint32_t u;
    uint64_t q[2];
};

struct Value {
    uint32_t Flags;
    uint32_t pad[3];
    ValuePayload payload;

    void Release(uint32_t flags);
private:
    void ReleaseWeakRef();      // src: PDB
public:
};

void AS3_Value_ReleaseInternal(Value* v);   // src: reasoned

inline void Value::Release(uint32_t flags)
{
    if ((int)(flags & 0x1f) > 9) {
        if ((uint8_t)(flags >> 9) & 1) {
            ReleaseWeakRef();
        } else {
            AS3_Value_ReleaseInternal(this);
        }
    }
}

struct VectorU32 {
    char pad[0x58];
    uint32_t* data;     // src: reasoned
    uint32_t size;      // src: reasoned (+0x20)
};

// src: PC_PDB_2019 0x1422516e0
void fl_vec_Vector_int_Get(const VectorU32* self, uint32_t ind, Value& v)
{
    if (ind < self->size) {
        uint32_t val = self->data[ind];
        v.Release(v.Flags);
        v.Flags = (v.Flags & 0xffffffe2) | 2;
        ValuePayload tmp;
        tmp.u = val;
        v.payload = tmp;
    }
}

}}}
}   // namespace f4m_1422516e0

// @f4 0x142251740
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint::Get   as3_obj_vec_vector_uint.h:129
namespace f4m_142251750 {
namespace Scaleform { namespace GFx { namespace AS3 {

union ValuePayload {
    uint32_t u;
    uint64_t q[2];
};

struct Value {
    uint32_t Flags;
    uint32_t pad[3];
    ValuePayload payload;

    void Release(uint32_t flags);
private:
    void ReleaseWeakRef();      // src: PDB
public:
};

void AS3_Value_ReleaseInternal(Value* v);   // src: reasoned

inline void Value::Release(uint32_t flags)
{
    if ((int)(flags & 0x1f) > 9) {
        if ((uint8_t)(flags >> 9) & 1) {
            ReleaseWeakRef();
        } else {
            AS3_Value_ReleaseInternal(this);
        }
    }
}

struct VectorU32 {
    char pad[0x58];
    uint32_t* data;     // src: reasoned
    uint32_t size;      // src: reasoned (+0x20)
};

// src: PC_PDB_2019 0x142251750
void fl_vec_Vector_uint_Get(const VectorU32* self, uint32_t ind, Value& v)
{
    if (ind < self->size) {
        uint32_t val = self->data[ind];
        v.Release(v.Flags);
        v.Flags = (v.Flags & 0xffffffe3) | 3;
        ValuePayload tmp;
        tmp.u = val;
        v.payload = tmp;
    }
}

}}}
}   // namespace f4m_142251750

// @f4 0x142251b70
// Scaleform::GFx::AS3::Stage::GetCurrentStageOrientation   as3_avmstage.h:112
namespace f4m_142251b80 {
namespace Scaleform { namespace GFx {

class ASString
{
public:
    void* pNode;
};

namespace AS3 {

class Stage
{
public:
    const ASString& GetCurrentStageOrientation() const;

    char DisplayObjContainerBase[272];
    void* pRoot;
    void* FrameCounterObj;
    ASString CurrentStageOrientation;
    unsigned int MouseCursorEventCnt;
};

// src: PC_PDB_2019 0x142251b80
// Returns the orientation string kept in the stage.
const ASString& Stage::GetCurrentStageOrientation() const
{
    return CurrentStageOrientation;
}

} } }
}   // namespace f4m_142251b80

// @f4 0x142251b80
// Scaleform::GFx::AS3::VectorBase<unsigned long>::GetDefaultValue   as3_obj_vec_vectorbase.h:356
namespace f4m_142251b90 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int AS3_VectorBase_GetDefaultValue();
};

int BGSActionData::AS3_VectorBase_GetDefaultValue() {
    return 0;
}
}   // namespace f4m_142251b90

// @f4 0x142251be0
// Scaleform::GFx::MovieImpl::GetDeviceOrientation   gfx_playerimpl.h:1219
namespace f4m_142251bf0 {
namespace Scaleform
{
namespace GFx
{
// The orientation values the player reports to ActionScript.
namespace OrientationEvent
{
enum OrientationType : int;
}

class MovieImpl
{
public:
    OrientationEvent::OrientationType GetDeviceOrientation() const;
};
}
}

// src: PC_PDB_2019 0x142251bf0
Scaleform::GFx::OrientationEvent::OrientationType Scaleform::GFx::MovieImpl::GetDeviceOrientation() const
{
    // The orientation word sits at 0x3120 of the movie object; its layout is
    // not part of this unit.
    return *(const OrientationEvent::OrientationType*)((const char*)this + 0x3120);
}
}   // namespace f4m_142251bf0

// @f4 0x142251c20
// Scaleform::GFx::AS3::ArrayBase::GetFixed   as3_obj_vec_vectorbase.h:148
namespace f4m_142251c30 {
struct Record_142251c30
{
    unsigned __int64 unk00;
    unsigned char value;
};
unsigned char AS3_ArrayBase_GetFixed(const Record_142251c30* record)
{
    return record->value;
}
}   // namespace f4m_142251c30

// @f4 0x142251c30
// Scaleform::GFx::Sprite::GetFrameCount   gfx_sprite.h:285
namespace f4m_142251c40 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x110];
    Object2* m110; // +0x110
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
    virtual void vf10();
};


void GFx_Sprite_GetFrameCount(Object* apArg1)
{
    apArg1->m110->vf10();
}
}   // namespace f4m_142251c40

// @f4 0x142251ca0
// Scaleform::GFx::AS3::Instances::fl_display::Sprite::GetFrameScript   as3_obj_display_sprite.h:123
namespace f4m_142251cb0 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool fl_display_Sprite_GetFrameScript()
{
    return false;
}
}   // namespace f4m_142251cb0

// @f4 0x142251cb0
// Scaleform::GFx::AS3::Instances::fl_geom::Rectangle::GetHeight   as3_obj_geom_rectangle.h:105
namespace f4m_142251cc0 {
// A Rectangle's data: an fl::Object base subobject followed by four doubles.
struct RectangleData {
    char base[0x40];
    double height;
    double width;
    double x;
    double y;
};

// Returns the rectangle's height.
double fl_geom_Rectangle_GetHeight(const RectangleData* self) {
    return self->height;
}
}   // namespace f4m_142251cc0

// @f4 0x142252890
// Scaleform::GFx::AS3::Instances::fl_display::Sprite::HasFrameScript   as3_obj_display_sprite.h:122
namespace f4m_1422528a0 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool fl_display_Sprite_HasFrameScript()
{
    return false;
}
}   // namespace f4m_1422528a0

// @f4 0x1422528b0
// Scaleform::Render::Rect<long>::Height   render_types2d.h:447
namespace f4m_1422528c0 {
// src: PC_PDB_2019 0x1422528c0

namespace Scaleform
{
    namespace Render
    {
        // An axis-aligned rectangle.
        template <class T>
        class Rect
        {
        public:
            // src: PC_PDB_2019 0x1422528c0
            T Height() const
            {
                return y2 - y1;
            }

        private:
            T x1;
            T y1;
            T x2;
            T y2;
        };

        template class Rect<long>;
    }
}
}   // namespace f4m_1422528c0

// @f4 0x142252b10
// Scaleform::GFx::AS3::Instances::fl_display::MovieClip::IsMovieClip   as3_obj_display_movieclip.h:122
namespace f4m_142252b20 {
// Constant affirmative answer for the interior-cell world location query.
bool fl_display_MovieClip_IsMovieClip()
{
    return true;
}
}   // namespace f4m_142252b20

// @f4 0x142252b20
// Scaleform::GFx::AS3::Instances::fl_display::Sprite::IsMovieClip   as3_obj_display_sprite.h:124
namespace f4m_142252b30 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool fl_display_Sprite_IsMovieClip()
{
    return false;
}
}   // namespace f4m_142252b30

// @f4 0x142252b30
// Scaleform::GFx::AS3::RefCountCollector<328>::IsReleaseOp   as3_gc.h:559
namespace f4m_142252b40 {
void AS3_RefCountBaseGC_ReleaseCall();

bool AS3_RefCountCollector_IsReleaseOp(void* ptr)
{
    return ptr == (void*)&AS3_RefCountBaseGC_ReleaseCall;
}
}   // namespace f4m_142252b40

// @f4 0x142252b60
// Scaleform::GFx::InteractiveObject::IsUseHandCursorFlagTrue   gfx_interactiveobject.h:175
namespace f4m_142252b70 {
struct Object;

struct Object
{
    uint8_t pad0[0xb8];
    int mb8; // +0xb8
};


bool GFx_InteractiveObject_IsUseHandCursorFlagTrue(Object* apArg1)
{
    return ((apArg1->mb8 & 0x600) == 0x600);
}
}   // namespace f4m_142252b70

// @f4 0x142253c90
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_system::ApplicationDomain>::Pick   as3_abc_type.h:223
namespace f4m_142253ca0 {
// src: PC_PDB_2019 0x142253ca0
namespace Scaleform
{
	template <class T>
	class Pickable
	{
	public:
		T* pV;
	};

	namespace GFx
	{
		namespace AS3
		{
			// src: PC_PDB_2019 (RefCountBaseGC<328>: the GC reference count at +0x20)
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char pad[0x20];
				mutable unsigned int uiRefCount;

				void Release() const
				{
					if ((uiRefCount & 0x3FFFFF) != 0)
					{
						--uiRefCount;
						ReleaseInternal();
					}
				}

			private:
				void ReleaseInternal() const;
			};

			namespace Instances
			{
				namespace fl_system
				{
					class ApplicationDomain : public RefCountBaseGC<328>
					{
					};
				}
			}

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				SPtr& Pick(Pickable<T> v)
				{
					if (v.pV != pObject)
					{
						if (pObject)
						{
							if (reinterpret_cast<uintptr_t>(pObject) & 1)
								pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
							else
								pObject->Release();
						}
						pObject = v.pV;
					}
					return *this;
				}
			};

			template class SPtr<Scaleform::GFx::AS3::Instances::fl_system::ApplicationDomain>;
		}
	}
}
}   // namespace f4m_142253ca0

// @f4 0x142253cf0
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::BitmapData>::Pick   as3_abc_type.h:223
namespace f4m_142253d00 {
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat>
class RefCountBaseGC {
public:
    void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffff; }
    void Release() {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }
private:
    void ReleaseInternal() const;
    uint64_t unk00, unk08, unk10, unk18;
public:
    uint32_t RefCount;   // 20
};
class Object : public RefCountBaseGC<328> {};
template <class T> class Pickable { public: Pickable(T* p) : pV(p) {} T* GetPtr() const { return pV; } T* pV; };
template <class T>
class SPtr {
public:
    SPtr(const SPtr& o) : pObject(o.pObject) { if (pObject) pObject->AddRef(); }
    ~SPtr() { Release(); }
    SPtr& operator=(const Pickable<T>& v) {
        if (v.GetPtr() != pObject) {
            Release();
            pObject = v.GetPtr();
        }
        return *this;
    }
    SPtr& Pick(Pickable<T> v);
    T* GetPtr() const { return pObject; }
    T& operator*() const { return *pObject; }
    T* pObject;
private:
    void Release() {
        if (pObject) {
            if (reinterpret_cast<uintptr_t>(pObject) & 1)
                pObject = reinterpret_cast<T*>(reinterpret_cast<char*>(pObject) - 1);
            else
                pObject->Release();
        }
    }
};
namespace Instances { namespace fl_display { class BitmapData : public Object {}; } }
}}}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x142253d00
template <>
SPtr<Instances::fl_display::BitmapData>& SPtr<Instances::fl_display::BitmapData>::Pick(Pickable<Instances::fl_display::BitmapData> v) {
    if (v.GetPtr() != pObject) {
        Release();
        pObject = v.GetPtr();
    }
    return *this;
}
}   // namespace f4m_142253d00

// @f4 0x142254ab0
// Scaleform::ArrayData<Scaleform::String,Scaleform::AllocatorGH<Scaleform::String,2>,Scaleform::ArrayDefaultPolicy>::Resize   sf_array.h:234
namespace f4m_142254ac0 {
void Scaleform_ArrayDataBase_ResizeNoConstruct_2(void* array, void* self, uint64_t count);
void Scaleform_String_ctor(void* element);

struct Object_142254ac0
{
    void** data;      
    uint64_t size;    
};

void Scaleform_ArrayData_Resize(Object_142254ac0* self, uint64_t count)
{
    uint64_t oldSize = self->size;
    Scaleform_ArrayDataBase_ResizeNoConstruct_2(self, self, count);

    if (count > oldSize)
    {
        void** element = &self->data[oldSize];
        uint64_t remaining = count - oldSize;
        while (remaining != 0)
        {
            if (element != 0)
                Scaleform_String_ctor(element);
            ++element;
            --remaining;
        }
    }
}
}   // namespace f4m_142254ac0

// @f4 0x142254d40
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::BitmapData>::Set   as3_abc_type.h:265
namespace f4m_142254d50 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);

RCntPtr** target_142254d50(RCntPtr** self, RCntPtr** other) {
    if (other != self) {
        RCntPtr* p = *other;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        RCntPtr* old = *self;
        if (old) {
            if (reinterpret_cast<uintptr_t>(old) & 1) {
                *self = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(old) - 1);
            } else if ((old->refCount20 & 0x3fffff) != 0) {
                --old->refCount20;
                AS3_RefCountBaseGC_ReleaseInternal(old);
            }
        }
        *self = *other;
    }
    return self;
}
}   // namespace f4m_142254d50

// @f4 0x142254db0
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Graphics>::Set   as3_abc_type.h:265
namespace f4m_142254dc0 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);

RCntPtr** target_142254dc0(RCntPtr** self, RCntPtr** other) {
    if (other != self) {
        RCntPtr* p = *other;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        RCntPtr* old = *self;
        if (old) {
            if (reinterpret_cast<uintptr_t>(old) & 1) {
                *self = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(old) - 1);
            } else if ((old->refCount20 & 0x3fffff) != 0) {
                --old->refCount20;
                AS3_RefCountBaseGC_ReleaseInternal(old);
            }
        }
        *self = *other;
    }
    return self;
}
}   // namespace f4m_142254dc0

// @f4 0x142254e20
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Loader>::Set   as3_abc_type.h:265
namespace f4m_142254e30 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);

RCntPtr** target_142254e30(RCntPtr** self, RCntPtr** other) {
    if (other != self) {
        RCntPtr* p = *other;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        RCntPtr* old = *self;
        if (old) {
            if (reinterpret_cast<uintptr_t>(old) & 1) {
                *self = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(old) - 1);
            } else if ((old->refCount20 & 0x3fffff) != 0) {
                --old->refCount20;
                AS3_RefCountBaseGC_ReleaseInternal(old);
            }
        }
        *self = *other;
    }
    return self;
}
}   // namespace f4m_142254e30

// @f4 0x142254e90
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo>::Set   as3_abc_type.h:265
namespace f4m_142254ea0 {
namespace Scaleform {

template <int Stat> class NewOverrideBase {};

namespace GFx {
namespace AS3 {

template <int Stat> class RefCountBaseGC : public NewOverrideBase<Stat> {
public:
    void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffff; }
    void Release() {
        if ((RefCount & 0x3fffff) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }

    const void* const* vtable; // +0x00
    void* unk08;               // +0x08
    void* unk10;               // +0x10
    void* unk18;               // +0x18
    uint32_t RefCount;         // +0x20

private:
    void ReleaseInternal() const;
};

class Object : public RefCountBaseGC<328> {};

namespace Instances {
namespace fl_display {
class LoaderInfo : public Object {};
} // namespace fl_display
} // namespace Instances

template <class T> class SPtr {
public:
    SPtr& Set(const SPtr& other);

    T* pObject;
};

// Takes a reference on the other object, drops this one (a tagged pointer is only untagged) and copies the pointer.
template <> SPtr<Instances::fl_display::LoaderInfo>& SPtr<Instances::fl_display::LoaderInfo>::Set(const SPtr& other)
// src: PC_PDB_2019 0x142254ea0
{
    if (&other != this) {
        if (other.pObject) {
            other.pObject->AddRef();
        }
        if (pObject) {
            if (reinterpret_cast<uintptr_t>(pObject) & 1) {
                pObject = reinterpret_cast<Instances::fl_display::LoaderInfo*>(reinterpret_cast<uintptr_t>(pObject) - 1);
            } else {
                pObject->Release();
            }
        }
        pObject = other.pObject;
    }
    return *this;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142254ea0

// @f4 0x142254f00
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Scene>::Set   as3_abc_type.h:265
namespace f4m_142254f10 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);

RCntPtr** target_142254f10(RCntPtr** self, RCntPtr** other) {
    if (other != self) {
        RCntPtr* p = *other;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        RCntPtr* old = *self;
        if (old) {
            if (reinterpret_cast<uintptr_t>(old) & 1) {
                *self = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(old) - 1);
            } else if ((old->refCount20 & 0x3fffff) != 0) {
                --old->refCount20;
                AS3_RefCountBaseGC_ReleaseInternal(old);
            }
        }
        *self = *other;
    }
    return self;
}
}   // namespace f4m_142254f10

// @f4 0x142254f70
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot>::Set   as3_abc_type.h:265
namespace f4m_142254f80 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);

RCntPtr** target_142254f80(RCntPtr** self, RCntPtr** other) {
    if (other != self) {
        RCntPtr* p = *other;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        RCntPtr* old = *self;
        if (old) {
            if (reinterpret_cast<uintptr_t>(old) & 1) {
                *self = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(old) - 1);
            } else if ((old->refCount20 & 0x3fffff) != 0) {
                --old->refCount20;
                AS3_RefCountBaseGC_ReleaseInternal(old);
            }
        }
        *self = *other;
    }
    return self;
}
}   // namespace f4m_142254f80

// @f4 0x142254fe0
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Transform>::Set   as3_abc_type.h:265
namespace f4m_142254ff0 {
struct RCntPtr {
    uint8_t unk00[0x20];
    uint32_t refCount20;
};

extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RCntPtr* p);

RCntPtr** target_142254ff0(RCntPtr** self, RCntPtr** other) {
    if (other != self) {
        RCntPtr* p = *other;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        RCntPtr* old = *self;
        if (old) {
            if (reinterpret_cast<uintptr_t>(old) & 1) {
                *self = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(old) - 1);
            } else if ((old->refCount20 & 0x3fffff) != 0) {
                --old->refCount20;
                AS3_RefCountBaseGC_ReleaseInternal(old);
            }
        }
        *self = *other;
    }
    return self;
}
}   // namespace f4m_142254ff0

// @f4 0x1422557b0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint::Set   as3_obj_vec_vector_uint.h:128
namespace f4m_1422557c0 {
// src: PC_PDB_2019 0x1422557c0

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Value;

class CheckResult
{
public:
    unsigned char m_ok;   // 0x00
};

class ClassTraits
{
public:
    class Traits
    {
    };
};

template<class T>
class VectorBase
{
public:
    CheckResult Set(unsigned long ind, const Value &cons, const ClassTraits::Traits &tr);
};

namespace Instances
{
namespace fl_vec
{

class VectorCommon
{
private:
    __int64 m_unknown00[8];   // 0x00 - 0x3f
};

class Vector_uint : public VectorCommon, public VectorBase<unsigned long>
{
public:
    CheckResult Set(unsigned long ind, const Value &cons, const ClassTraits::Traits &tr);
};

CheckResult Vector_uint::Set(unsigned long ind, const Value &cons, const ClassTraits::Traits &tr)
{
    return VectorBase<unsigned long>::Set(ind, cons, tr);
}

}   // namespace fl_vec
}   // namespace Instances
}   // namespace AS3
}   // namespace GFx
}   // namespace Scaleform
}   // namespace f4m_1422557c0

// @f4 0x1422557e0
// Scaleform::GFx::AS3::MovieRoot::ActionEntry::SetAction   as3_movieroot.h:1103
namespace f4m_1422557f0 {
// src: PC_PDB_2019 0x1422557f0

class DisplayObject {
public:
    char m_pad[8];
    long m_refCount;
};

class ActionEntry;

extern void Scaleform_RefCountNTSImpl_Release(void* object);
extern void AS3_SPtr_SetPtr_2(void* object, void* value);
extern void AS3_Value_ReleaseWeakRef(void* value);
extern void AS3_Value_ReleaseInternal(void* value);
extern void Scaleform_RefCountImpl_Release(void* object);

class EntryValue {
public:
    unsigned int m_type;
    char m_rest[0x1c];

    void SetUndefined();
};

inline void EntryValue::SetUndefined() {
    if (static_cast<int>(m_type & 0x1f) > 9) {
        if (static_cast<unsigned char>(m_type >> 9) & 1)
            AS3_Value_ReleaseWeakRef(this);
        else
            AS3_Value_ReleaseInternal(this);
    }
    m_type &= ~0x1fu;
}

class LoadInitPtr {
public:
    void* m_object;

    void SetNull();
};

inline void LoadInitPtr::SetNull() {
    if (m_object)
        Scaleform_RefCountImpl_Release(m_object);
    m_object = 0;
}

class ActionEntry {
public:
    ActionEntry* pNextEntry;
    int Type;
    char m_pad0[4];
    DisplayObject* pCharacter;
    void* pAS3Obj;
    char m_eventId[0x18];
    EntryValue Function;
    void (*CFunction)(ActionEntry const&);
    LoadInitPtr pNLoadInitCL;
};

void MovieRoot_ActionEntry_SetAction(ActionEntry* self, DisplayObject* pcharacter, void* pas3,
    void (*func)(ActionEntry const&)) {
    self->Type = 3;
    if (pcharacter)
        pcharacter->m_refCount++;
    if (self->pCharacter)
        Scaleform_RefCountNTSImpl_Release(self->pCharacter);
    self->pCharacter = pcharacter;
    AS3_SPtr_SetPtr_2(&self->pAS3Obj, pas3);
    self->CFunction = func;
    self->Function.SetUndefined();
    self->pNLoadInitCL.SetNull();
}
}   // namespace f4m_1422557f0

// @f4 0x142255ae0
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray>::SetPtr   as3_abc_type.h:250
namespace f4m_142255af0 {
void AS3_RefCountBaseGC_ReleaseInternal(void);

uint64_t* AS3_SPtr_SetPtr_4(uint64_t* arg1, uint64_t arg2)
{
    uint64_t value1;
    if (arg2 != *arg1) {
        if (arg2 != 0) {
            *(uint32_t*)(arg2 + 0x20) = *(int*)(arg2 + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *arg1;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *arg1 = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                AS3_RefCountBaseGC_ReleaseInternal();
            }
        }
        *arg1 = arg2;
    }
    return arg1;
}
}   // namespace f4m_142255af0

// @f4 0x142255b60
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer>::SetPtr   as3_abc_type.h:250
namespace f4m_142255b70 {
void AS3_RefCountBaseGC_ReleaseInternal(void);

uint64_t* AS3_SPtr_SetPtr_5(uint64_t* arg1, uint64_t arg2)
{
    uint64_t value1;
    if (arg2 != *arg1) {
        if (arg2 != 0) {
            *(uint32_t*)(arg2 + 0x20) = *(int*)(arg2 + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *arg1;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *arg1 = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                AS3_RefCountBaseGC_ReleaseInternal();
            }
        }
        *arg1 = arg2;
    }
    return arg1;
}
}   // namespace f4m_142255b70

// @f4 0x142255be0
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo>::SetPtr   as3_abc_type.h:250
namespace f4m_142255bf0 {
void AS3_RefCountBaseGC_ReleaseInternal(void);

uint64_t* AS3_SPtr_SetPtr_3(uint64_t* arg1, uint64_t arg2)
{
    uint64_t value1;
    if (arg2 != *arg1) {
        if (arg2 != 0) {
            *(uint32_t*)(arg2 + 0x20) = *(int*)(arg2 + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *arg1;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *arg1 = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                AS3_RefCountBaseGC_ReleaseInternal();
            }
        }
        *arg1 = arg2;
    }
    return arg1;
}
}   // namespace f4m_142255bf0

// @f4 0x142255ce0
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle>::SetPtr   as3_abc_type.h:250
namespace f4m_142255cf0 {
void AS3_RefCountBaseGC_ReleaseInternal(void);

uint64_t* AS3_SPtr_SetPtr_7(uint64_t* arg1, uint64_t arg2)
{
    uint64_t value1;
    if (arg2 != *arg1) {
        if (arg2 != 0) {
            *(uint32_t*)(arg2 + 0x20) = *(int*)(arg2 + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *arg1;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *arg1 = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                AS3_RefCountBaseGC_ReleaseInternal();
            }
        }
        *arg1 = arg2;
    }
    return arg1;
}
}   // namespace f4m_142255cf0

// @f4 0x142255d60
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Scene>::SetPtr   as3_abc_type.h:250
namespace f4m_142255d70 {
void AS3_RefCountBaseGC_ReleaseInternal(void);

uint64_t* AS3_SPtr_SetPtr_8(uint64_t* arg1, uint64_t arg2)
{
    uint64_t value1;
    if (arg2 != *arg1) {
        if (arg2 != 0) {
            *(uint32_t*)(arg2 + 0x20) = *(int*)(arg2 + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *arg1;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *arg1 = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                AS3_RefCountBaseGC_ReleaseInternal();
            }
        }
        *arg1 = arg2;
    }
    return arg1;
}
}   // namespace f4m_142255d70

// @f4 0x142255de0
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::Sprite>::SetPtr   as3_abc_type.h:250
namespace f4m_142255df0 {
void AS3_RefCountBaseGC_ReleaseInternal(void);

uint64_t* AS3_SPtr_SetPtr_9(uint64_t* arg1, uint64_t arg2)
{
    uint64_t value1;
    if (arg2 != *arg1) {
        if (arg2 != 0) {
            *(uint32_t*)(arg2 + 0x20) = *(int*)(arg2 + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *arg1;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *arg1 = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                AS3_RefCountBaseGC_ReleaseInternal();
            }
        }
        *arg1 = arg2;
    }
    return arg1;
}
}   // namespace f4m_142255df0

// @f4 0x142255ee0
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D>::SetPtr   as3_abc_type.h:250
namespace f4m_142255ef0 {
void AS3_RefCountBaseGC_ReleaseInternal(void);

uint64_t* AS3_SPtr_SetPtr_11(uint64_t* arg1, uint64_t arg2)
{
    uint64_t value1;
    if (arg2 != *arg1) {
        if (arg2 != 0) {
            *(uint32_t*)(arg2 + 0x20) = *(int*)(arg2 + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *arg1;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *arg1 = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                AS3_RefCountBaseGC_ReleaseInternal();
            }
        }
        *arg1 = arg2;
    }
    return arg1;
}
}   // namespace f4m_142255ef0

// @f4 0x142255f60
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double>::SetPtr   as3_abc_type.h:250
namespace f4m_142255f70 {
void AS3_RefCountBaseGC_ReleaseInternal(void);

uint64_t* AS3_SPtr_SetPtr_12(uint64_t* arg1, uint64_t arg2)
{
    uint64_t value1;
    if (arg2 != *arg1) {
        if (arg2 != 0) {
            *(uint32_t*)(arg2 + 0x20) = *(int*)(arg2 + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *arg1;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *arg1 = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                AS3_RefCountBaseGC_ReleaseInternal();
            }
        }
        *arg1 = arg2;
    }
    return arg1;
}
}   // namespace f4m_142255f70

// @f4 0x142255fe0
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int>::SetPtr   as3_abc_type.h:250
namespace f4m_142255ff0 {
void AS3_RefCountBaseGC_ReleaseInternal(void);

uint64_t* AS3_SPtr_SetPtr_13(uint64_t* arg1, uint64_t arg2)
{
    uint64_t value1;
    if (arg2 != *arg1) {
        if (arg2 != 0) {
            *(uint32_t*)(arg2 + 0x20) = *(int*)(arg2 + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *arg1;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *arg1 = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                AS3_RefCountBaseGC_ReleaseInternal();
            }
        }
        *arg1 = arg2;
    }
    return arg1;
}
}   // namespace f4m_142255ff0

// @f4 0x142256060
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint>::SetPtr   as3_abc_type.h:250
namespace f4m_142256070 {
void AS3_RefCountBaseGC_ReleaseInternal(void);

uint64_t* AS3_SPtr_SetPtr_14(uint64_t* arg1, uint64_t arg2)
{
    uint64_t value1;
    if (arg2 != *arg1) {
        if (arg2 != 0) {
            *(uint32_t*)(arg2 + 0x20) = *(int*)(arg2 + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *arg1;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *arg1 = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                AS3_RefCountBaseGC_ReleaseInternal();
            }
        }
        *arg1 = arg2;
    }
    return arg1;
}
}   // namespace f4m_142256070

// @f4 0x14225f6d0
// Scaleform::GFx::AS3::Instances::fl::Array::lengthGet   as3_obj_array.h:587
namespace f4m_14225f6e0 {
void fl_Array_lengthGet(void*, void*);

int fl_Array_lengthGet_2(void* apArg1)
{
    int tmp;
    fl_Array_lengthGet(apArg1, &tmp);
    return tmp;
}
}   // namespace f4m_14225f6e0

// @f4 0x14225f6f0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::lengthGet   as3_obj_vec_vector_double.h:199
namespace f4m_14225f700 {
void fl_vec_Vector_double_lengthGet(void*, void*);

int fl_vec_Vector_double_lengthGet_2(void* apArg1)
{
    int tmp;
    fl_vec_Vector_double_lengthGet(apArg1, &tmp);
    return tmp;
}
}   // namespace f4m_14225f700

// @f4 0x14225f710
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_int::lengthGet   as3_obj_vec_vector_int.h:197
namespace f4m_14225f720 {
void fl_vec_Vector_int_lengthGet(void*, void*);

int fl_vec_Vector_int_lengthGet_2(void* apArg1)
{
    int tmp;
    fl_vec_Vector_int_lengthGet(apArg1, &tmp);
    return tmp;
}
}   // namespace f4m_14225f720

// @f4 0x14225f730
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint::lengthGet   as3_obj_vec_vector_uint.h:197
namespace f4m_14225f740 {
void fl_vec_Vector_uint_lengthGet(void*, void*);

int fl_vec_Vector_uint_lengthGet_2(void* apArg1)
{
    int tmp;
    fl_vec_Vector_uint_lengthGet(apArg1, &tmp);
    return tmp;
}
}   // namespace f4m_14225f740

// @f4 0x14225f750
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint::lengthSet   as3_obj_vec_vector_uint.h:203
namespace f4m_14225f760 {
extern uint64_t AS3_Value_GetUndefined(void);
extern void fl_vec_Vector_uint_lengthSet(uint64_t, uint64_t, uint64_t);

void fl_vec_Vector_uint_lengthSet_2(uint64_t argument1,uint32_t argument2)
{
  uint64_t value1;

  value1 = AS3_Value_GetUndefined();
  fl_vec_Vector_uint_lengthSet((uint64_t)(argument1), (uint64_t)(value1), (uint64_t)(argument2));
  return;
}
}   // namespace f4m_14225f760

// @f4 0x142261d00
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::readUnsignedInt   as3_obj_utils_bytearray.h:405
namespace f4m_142261d10 {
void fl_utils_ByteArray_readUnsignedInt(void*, void*);

int fl_utils_ByteArray_readUnsignedInt_2(void* apArg1)
{
    int tmp;
    fl_utils_ByteArray_readUnsignedInt(apArg1, &tmp);
    return tmp;
}
}   // namespace f4m_142261d10

// @f4 0x142265010
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::writeUnsignedInt   as3_obj_utils_bytearray.h:471
namespace f4m_142265020 {
extern uint64_t AS3_Value_GetUndefined(void);
extern void fl_utils_ByteArray_writeUnsignedInt(uint64_t, uint64_t, uint64_t);

void fl_utils_ByteArray_writeUnsignedInt_2(uint64_t argument1,uint32_t argument2)
{
  uint64_t value1;

  value1 = AS3_Value_GetUndefined();
  fl_utils_ByteArray_writeUnsignedInt((uint64_t)(argument1), (uint64_t)(value1), (uint64_t)(argument2));
  return;
}
}   // namespace f4m_142265020
