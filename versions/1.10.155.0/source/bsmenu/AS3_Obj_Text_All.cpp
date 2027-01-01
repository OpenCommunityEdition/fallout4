#include "f4_common.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include <atomic>
#include <string.h>
#include <new>

// @f4 0x1423a2070
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_text::TextField,82,Scaleform::GFx::AS3::Value const ,long,long>::Func   as3_marshalling.h:2653
namespace f4m_1423a2080 {
// src: PC_PDB_2019 0x1423a2080
// Scaleform AS3 thunk for TextField method 82 (int and int arguments, returns a value): unboxes the arguments (defaults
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
namespace fl_text
{
class __multiple_inheritance TextField;
}
}

class Value;

typedef void (Instances::fl_text::TextField::*TextFieldMethod1423a2080)(Value& result, long a0, long a1);
extern TextFieldMethod1423a2080 AS3_ThunkFunc2_Method;   // the thunk's method pointer (code, this adjustment)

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
void ThunkFunc2<Instances::fl_text::TextField, 82, const Value, long, long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                    Value& result, unsigned int argc,
                                                                    const Value* argv)
{
    Instances::fl_text::TextField* self = reinterpret_cast<Instances::fl_text::TextField*>(obj.GetObject());
    UnboxArgV2<const Value, long, long> args(
        vm, result, argc, argv,
        DefArgs2<long, long>(0, 0));
    if (!vm.IsException())
        (self->*AS3_ThunkFunc2_Method)(args.r, args.a0, args.a1);
}
}
}
}
}   // namespace f4m_1423a2080

// @f4 0x1423a2120
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField,42,Scaleform::GFx::AS3::Value const ,long>::Func   as3_marshalling.h:2636
namespace f4m_1423a2130 {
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
namespace fl_text {
// class key unknown (no RTTI)
class __multiple_inheritance TextField;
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
extern void (Instances::fl_text::TextField::*AS3_ThunkFunc1_Method)(Value& result, long a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_text::TextField, 42, Value, long>::Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_text::TextField* object = static_cast<Instances::fl_text::TextField*>(thisValue.GetObject());
    UnboxArgV1<Value, long> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*AS3_ThunkFunc1_Method)(args.result, args.a0);
    }
}

}
}
}
}   // namespace f4m_1423a2130

// @f4 0x1423a2190
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField,1,Scaleform::GFx::AS3::Value const ,bool>::Func   as3_marshalling.h:2636
namespace f4m_1423a21a0 {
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
extern int32_t DAT_146591ce8;
extern void (*AS3_ThunkFunc1_Method_2)(uint64_t target, void* context, uint32_t flag);

void AS3_ThunkFunc1_Func(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = AS3_Value_Convert2Boolean(buffer);
    if (condition->unknown0a8 == 0)
        AS3_ThunkFunc1_Method_2(target + DAT_146591ce8, context, flag);
}
}   // namespace f4m_1423a21a0

// @f4 0x1423a21f0
// Scaleform::GFx::AS3::ClassTraits::fl_text::TextFormat::MakeClassTraits   as3_obj_text_textformat.cpp:822
namespace f4m_1423a2200 {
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
extern const ClassInfo AS3_fl_text_TextFormatCI;
extern const void* const DAT_142f04760[];
extern const void* const DAT_142f046e0[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_text {
class TextFormat
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    TextFormat(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor(this, vm, ci);
        vtable = DAT_142f04760;
    }
    static Pickable<TextFormat> MakeClassTraits(VM& vm);
};
}}
namespace InstanceTraits { namespace fl_text {
class TextFormat
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    TextFormat(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor_2(this, vm, ci);
        vtable = DAT_142f046e0;
    }
};
}}
}}}

// src: Scaleform AS3 ClassInfo at 0x142f010f0 (TypeInfo "TextFormat", package "flash.text"; its factory slot is this function)
Pickable<ClassTraits::fl_text::TextFormat> ClassTraits::fl_text::TextFormat::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<TextFormat> ctr(new (mh) TextFormat(vm, AS3_fl_text_TextFormatCI));
    Pickable<InstanceTraits::fl_text::TextFormat> itr(new (mh) InstanceTraits::fl_text::TextFormat(vm, AS3_fl_text_TextFormatCI));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_1423a2200

// @f4 0x1423a22d0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextFormat,18,Scaleform::GFx::AS3::Value>::Func   as3_marshalling.h:2626
namespace f4m_1423a22e0 {
extern int DAT_146592338;
extern void (*AS3_ThunkFunc0_Method)(void*, void*);

void AS3_ThunkFunc0_Func(void* apA, void* apB, char* apC, void* apD)
{
	AS3_ThunkFunc0_Method(*reinterpret_cast<char**>(apC + 0x10) + DAT_146592338, apD);
}
}   // namespace f4m_1423a22e0

// @f4 0x1423a22f0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField,43,long>::Func   as3_marshalling.h:2626
namespace f4m_1423a2300 {
extern int DAT_146591f88;
extern void (*AS3_ThunkFunc0_Method_2)(long long, unsigned int*);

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
void AS3_ThunkFunc0_Func_2(void* unused, Context* context, Source* source, Record* record)
{
    Lookup lookup;
    lookup.context = context;
    lookup.record = record;
    lookup.code = 0;
    AS3_ThunkFunc0_Method_2(static_cast<long long>(DAT_146591f88) + source->offset, &lookup.code);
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
}   // namespace f4m_1423a2300

// @f4 0x1423a24a0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField,2,Scaleform::GFx::ASString>::Func   as3_marshalling.h:2626
namespace f4m_1423a24b0 {
extern void (*AS3_ThunkFunc0_Method_3)(void* target, void* slot);
extern int32_t DAT_146591cf8;

void AS3_Value_AssignUnsafe(void* target, void* slot);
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

void AS3_ThunkFunc0_Func_3(void* owner, SceneObject* object, AnimationContext* context, void* target) {
    char* anchor = context->anchor;
    Frame frame;
    frame.object = object;
    frame.target = target;
    frame.ref = &frame.object->node->attachment->object;
    ++frame.ref->refCount;
    AS3_ThunkFunc0_Method_3(anchor + DAT_146591cf8, &frame.ref);
    if (!frame.object->visible)
        AS3_Value_AssignUnsafe(frame.target, &frame.ref);
    frame.ref->Release();
}
}   // namespace f4m_1423a24b0

// @f4 0x1423a2650
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField,44,Scaleform::GFx::AS3::Value const ,long>::Func   as3_marshalling.h:2636
namespace f4m_1423a2660 {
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
namespace fl_text {
// class key unknown (no RTTI)
class __multiple_inheritance TextField;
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
extern void (Instances::fl_text::TextField::*AS3_ThunkFunc1_Method_3)(Value& result, long a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_text::TextField, 44, Value, long>::Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_text::TextField* object = static_cast<Instances::fl_text::TextField*>(thisValue.GetObject());
    UnboxArgV1<Value, long> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*AS3_ThunkFunc1_Method_3)(args.result, args.a0);
    }
}

}
}
}
}   // namespace f4m_1423a2660

// @f4 0x1423a27c0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextFormat,20,Scaleform::GFx::AS3::Value>::Func   as3_marshalling.h:2626
namespace f4m_1423a27d0 {
extern int DAT_146592358;
extern void (*AS3_ThunkFunc0_Method_4)(void*, void*);

void AS3_ThunkFunc0_Func_4(void* apA, void* apB, char* apC, void* apD)
{
	AS3_ThunkFunc0_Method_4(*reinterpret_cast<char**>(apC + 0x10) + DAT_146592358, apD);
}
}   // namespace f4m_1423a27d0

// @f4 0x1423a27e0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField,45,bool>::Func   as3_marshalling.h:2626
namespace f4m_1423a27f0 {
// Bound native method: the target object derives from two bases, so the stored member pointer carries a this adjustment.
struct NativeBaseA_1423a27f0
{
    virtual ~NativeBaseA_1423a27f0();
};

struct NativeBaseB_1423a27f0
{
    virtual ~NativeBaseB_1423a27f0();
};

struct NativeTarget_1423a27f0 : NativeBaseA_1423a27f0, NativeBaseB_1423a27f0
{
};

extern void (NativeTarget_1423a27f0::*AS3_ThunkFunc0_Method_5)(bool& result);

struct CallState_1423a27f0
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

struct CallArgs_1423a27f0
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget_1423a27f0* target;  // 0x10
};

struct ResultValue_1423a27f0
{
    bool flag;
    uint64_t extra;

    explicit ResultValue_1423a27f0(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot_1423a27f0
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue_1423a27f0 value;  // 0x10
};

// The call keeps its inputs and the returned flag together; the method writes the flag through a reference.
struct CallContext
{
    CallState_1423a27f0* state;
    ResultSlot_1423a27f0* out;
    bool result;
};

void AS3_ThunkFunc0_Func_5(void* self, CallState_1423a27f0* state, CallArgs_1423a27f0* args, ResultSlot_1423a27f0* out)
{
    CallContext context = { state, out, false };
    (args->target->*AS3_ThunkFunc0_Method_5)(context.result);
    if (!context.state->failed)
    {
        ResultSlot_1423a27f0* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue_1423a27f0(flag);
    }
}
}   // namespace f4m_1423a27f0

// @f4 0x1423a2850
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField,4,Scaleform::GFx::ASString>::Func   as3_marshalling.h:2626
namespace f4m_1423a2860 {
struct ScriptObject;
struct ScriptNode
{
    void* interface;
    ScriptObject* owner;
    ScriptNode* parent;
    uint32_t references;
};

struct ScriptObject
{
    uint8_t objectState[0x40];
    ScriptNode root;
};

struct MovieState
{
    uint8_t movieState[0x208];
    ScriptObject* scriptObject;
};

struct Movie
{
    uint64_t movieHeader[2];
    MovieState* state;
    uint8_t scriptState[0x90];
    bool suppressResult;
};

struct CallbackTarget
{
    uint64_t targetState[2];
    char* receiver;
};

struct ScriptResult;
struct CallbackBinding;

struct ScriptNodePtr
{
    ScriptNode* node;

    void Acquire(ScriptNode& root)
    {
        node = &root;
        ++node->references;
    }
};

void AS3_Value_AssignUnsafe(ScriptResult* result, const ScriptNodePtr& node);
void GFx_ASStringNode_ReleaseNode(ScriptNode* node);
extern void (*AS3_ThunkFunc0_Method_6)(void* receiver, ScriptNodePtr& node, CallbackTarget* target, ScriptResult* result);
extern int32_t DAT_146591d18;

struct CallbackInvocation
{
    Movie* movie;
    ScriptResult* result;
    ScriptNodePtr node;

    void Invoke(char* receiver, CallbackTarget* target, ScriptResult* output)
    {

        node.Acquire(movie->state->scriptObject->root);
        AS3_ThunkFunc0_Method_6(receiver + DAT_146591d18, node, target, output);
        if (!movie->suppressResult)
            AS3_Value_AssignUnsafe(result, node);
        ScriptNode* acquired = node.node;
        if (--acquired->references == 0)
            GFx_ASStringNode_ReleaseNode(acquired);
    }
};

void AS3_ThunkFunc0_Func_6(CallbackBinding* binding, Movie* movie, CallbackTarget* target, ScriptResult* result)
{
    char* receiver = target->receiver;
    CallbackInvocation invocation;
    invocation.movie = movie;
    invocation.result = result;
    invocation.Invoke(receiver, target, result);
}
}   // namespace f4m_1423a2860

// @f4 0x1423a2a00
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField,46,Scaleform::GFx::AS3::Value const ,bool>::Func   as3_marshalling.h:2636
namespace f4m_1423a2a10 {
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
extern int DAT_146591fb8;
extern void (*AS3_ThunkFunc1_Method_4)(char* destination, char* text, bool flag);

void AS3_ThunkFunc1_Func_2(void* unused, Source* source, Entry* entry, char* text, unsigned int count, Unknown* arg) {
    char* data = entry->data;
    bool flag = false;
    if (count > 0)
        flag = AS3_Value_Convert2Boolean(arg);
    if (!source->locked)
        AS3_ThunkFunc1_Method_4(data + DAT_146591fb8, text, flag);
}
}   // namespace f4m_1423a2a10

// @f4 0x1423a2b60
// Scaleform::GFx::AS3::ClassTraits::fl_text::StaticText::MakeClassTraits   as3_obj_text_statictext.cpp:110
namespace f4m_1423a2b70 {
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

extern "C" void fl_display_DisplayObject_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void fl_display_DisplayObject_ctor_2(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void AS3_Class_ctor(void* cls, void* classTraits);
extern const ClassInfo AS3_fl_text_StaticTextCI;
extern const void* const DAT_142f04420[];
extern const void* const DAT_142f043a0[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_text {
class StaticText
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    StaticText(VM& vm, const ClassInfo& ci)
    {
        fl_display_DisplayObject_ctor(this, vm, ci);
        vtable = DAT_142f04420;
    }
    static Pickable<StaticText> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_text {
class StaticText
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    StaticText(VM& vm, const ClassInfo& ci)
    {
        fl_display_DisplayObject_ctor_2(this, vm, ci);
        vtable = DAT_142f043a0;
    }
};
}}

namespace Classes { namespace fl_text {
class StaticText;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f03180 (TypeInfo "StaticText", package "flash.text"; its factory slot is this function)
Pickable<ClassTraits::fl_text::StaticText> ClassTraits::fl_text::StaticText::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<StaticText> ctr(new (mh) StaticText(vm, AS3_fl_text_StaticTextCI));
    Pickable<InstanceTraits::fl_text::StaticText> itr(new (mh) InstanceTraits::fl_text::StaticText(vm, AS3_fl_text_StaticTextCI));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_1423a2b70

// @f4 0x1423a2c40
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextFormat,22,Scaleform::GFx::AS3::Value>::Func   as3_marshalling.h:2626
namespace f4m_1423a2c50 {
extern int DAT_146592378;
extern void (*AS3_ThunkFunc0_Method_7)(void*, void*);

void AS3_ThunkFunc0_Func_7(void* apA, void* apB, char* apC, void* apD)
{
	AS3_ThunkFunc0_Method_7(*reinterpret_cast<char**>(apC + 0x10) + DAT_146592378, apD);
}
}   // namespace f4m_1423a2c50

// @f4 0x1423a2c60
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField,47,long>::Func   as3_marshalling.h:2626
namespace f4m_1423a2c70 {
extern int DAT_146591fc8;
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
void AS3_ThunkFunc0_Func_8(void* unused, Context* context, Source* source, Record* record)
{
    Lookup lookup;
    lookup.context = context;
    lookup.record = record;
    lookup.code = 0;
    AS3_ThunkFunc0_Method_8(static_cast<long long>(DAT_146591fc8) + source->offset, &lookup.code);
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
}   // namespace f4m_1423a2c70

// @f4 0x1423a2cd0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::Font,0,Scaleform::GFx::AS3::Value>::Func   as3_marshalling.h:2626
namespace f4m_1423a2ce0 {
extern int DAT_146591c08;
extern void (*AS3_ThunkFunc0_Method_9)(void*, void*);

void AS3_ThunkFunc0_Func_9(void* apA, void* apB, char* apC, void* apD)
{
	AS3_ThunkFunc0_Method_9(*reinterpret_cast<char**>(apC + 0x10) + DAT_146591c08, apD);
}
}   // namespace f4m_1423a2ce0

// @f4 0x1423a2cf0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField,6,bool>::Func   as3_marshalling.h:2626
namespace f4m_1423a2d00 {
// Bound native method: the target object derives from two bases, so the stored member pointer carries a this adjustment.
struct NativeBaseA_1423a2d00
{
    virtual ~NativeBaseA_1423a2d00();
};

struct NativeBaseB_1423a2d00
{
    virtual ~NativeBaseB_1423a2d00();
};

struct NativeTarget_1423a2d00 : NativeBaseA_1423a2d00, NativeBaseB_1423a2d00
{
};

extern void (NativeTarget_1423a2d00::*AS3_ThunkFunc0_Method_10)(bool& result);

struct CallState_1423a2d00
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

struct CallArgs_1423a2d00
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget_1423a2d00* target;  // 0x10
};

struct ResultValue_1423a2d00
{
    bool flag;
    uint64_t extra;

    explicit ResultValue_1423a2d00(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot_1423a2d00
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue_1423a2d00 value;  // 0x10
};

// The call keeps its inputs and the returned flag together; the method writes the flag through a reference.
struct CallContext
{
    CallState_1423a2d00* state;
    ResultSlot_1423a2d00* out;
    bool result;
};

void AS3_ThunkFunc0_Func_10(void* self, CallState_1423a2d00* state, CallArgs_1423a2d00* args, ResultSlot_1423a2d00* out)
{
    CallContext context = { state, out, false };
    (args->target->*AS3_ThunkFunc0_Method_10)(context.result);
    if (!context.state->failed)
    {
        ResultSlot_1423a2d00* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue_1423a2d00(flag);
    }
}
}   // namespace f4m_1423a2d00

// @f4 0x1423a2d60
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::StaticText,0,Scaleform::GFx::ASString>::Func   as3_marshalling.h:2626
namespace f4m_1423a2d70 {
extern void (*AS3_ThunkFunc0_Method_11)(void* target, void* slot);
extern int32_t DAT_146591c68;

void AS3_Value_AssignUnsafe(void* target, void* slot);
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

void AS3_ThunkFunc0_Func_11(void* owner, SceneObject* object, AnimationContext* context, void* target) {
    char* anchor = context->anchor;
    Frame frame;
    frame.object = object;
    frame.target = target;
    frame.ref = &frame.object->node->attachment->object;
    ++frame.ref->refCount;
    AS3_ThunkFunc0_Method_11(anchor + DAT_146591c68, &frame.ref);
    if (!frame.object->visible)
        AS3_Value_AssignUnsafe(frame.target, &frame.ref);
    frame.ref->Release();
}
}   // namespace f4m_1423a2d70

// @f4 0x1423a2f10
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField,48,long>::Func   as3_marshalling.h:2626
namespace f4m_1423a2f20 {
extern int DAT_146591fd8;
extern void (*AS3_ThunkFunc0_Method_12)(long long, unsigned int*);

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
void AS3_ThunkFunc0_Func_12(void* unused, Context* context, Source* source, Record* record)
{
    Lookup lookup;
    lookup.context = context;
    lookup.record = record;
    lookup.code = 0;
    AS3_ThunkFunc0_Method_12(static_cast<long long>(DAT_146591fd8) + source->offset, &lookup.code);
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
}   // namespace f4m_1423a2f20

// @f4 0x1423a2f80
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField,7,Scaleform::GFx::AS3::Value const ,bool>::Func   as3_marshalling.h:2636
namespace f4m_1423a2f90 {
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
extern int DAT_146591d48;
extern void (*AS3_ThunkFunc1_Method_5)(char* destination, char* text, bool flag);

void AS3_ThunkFunc1_Func_3(void* unused, Source* source, Entry* entry, char* text, unsigned int count, Unknown* arg) {
    char* data = entry->data;
    bool flag = false;
    if (count > 0)
        flag = AS3_Value_Convert2Boolean(arg);
    if (!source->locked)
        AS3_ThunkFunc1_Method_5(data + DAT_146591d48, text, flag);
}
}   // namespace f4m_1423a2f90

// @f4 0x1423a2fe0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextFormat,24,Scaleform::GFx::AS3::Value>::Func   as3_marshalling.h:2626
namespace f4m_1423a2ff0 {
extern int DAT_146592398;
extern void (*AS3_ThunkFunc0_Method_13)(void*, void*);

void AS3_ThunkFunc0_Func_13(void* apA, void* apB, char* apC, void* apD)
{
	AS3_ThunkFunc0_Method_13(*reinterpret_cast<char**>(apC + 0x10) + DAT_146592398, apD);
}
}   // namespace f4m_1423a2ff0

// @f4 0x1423a3000
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField,49,double>::Func   as3_marshalling.h:2626
namespace f4m_1423a3010 {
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
void CallNumberMethodThunk_1423a3010(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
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
}   // namespace f4m_1423a3010

// @f4 0x1423a3070
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::Font,1,Scaleform::GFx::AS3::Value>::Func   as3_marshalling.h:2626
namespace f4m_1423a3080 {
extern int DAT_146591c18;
extern void (*AS3_ThunkFunc0_Method_15)(void*, void*);

void AS3_ThunkFunc0_Func_14(void* apA, void* apB, char* apC, void* apD)
{
	AS3_ThunkFunc0_Method_15(*reinterpret_cast<char**>(apC + 0x10) + DAT_146591c18, apD);
}
}   // namespace f4m_1423a3080

// @f4 0x1423a3090
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField,8,unsigned long>::Func   as3_marshalling.h:2626
namespace f4m_1423a30a0 {
extern int DAT_146591d58;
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
void AS3_ThunkFunc0_Func_15(void* unused, Context* context, Source* source, Record* record)
{
    Lookup lookup;
    lookup.context = context;
    lookup.record = record;
    lookup.code = 0;
    AS3_ThunkFunc0_Method_16(static_cast<long long>(DAT_146591d58) + source->offset, &lookup.code);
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
}   // namespace f4m_1423a30a0

// @f4 0x1423a3100
// Scaleform::GFx::AS3::ClassTraits::fl_text::TextRenderer::MakeClassTraits   as3_obj_text_textrenderer.cpp:83
namespace f4m_1423a3110 {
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
extern const ClassInfo AS3_fl_text_TextRendererCI;
extern const void* const DAT_142f05460[];
extern const void* const DAT_142f054c0[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_text {
class TextRenderer
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    TextRenderer(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor(this, vm, ci);
        vtable = DAT_142f05460;
    }
    static Pickable<TextRenderer> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_text {
class TextRenderer;
}}

namespace Classes { namespace fl_text {
class TextRenderer
{
public:
    const void* const* vtable;
    char body[0x48];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    TextRenderer(ClassTraits::fl_text::TextRenderer& traits)
    {
        AS3_Class_ctor(this, &traits);
        vtable = DAT_142f054c0;
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f00df0 (TypeInfo "TextRenderer", package "flash.text"; its factory slot is this function)
Pickable<ClassTraits::fl_text::TextRenderer> ClassTraits::fl_text::TextRenderer::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<TextRenderer> ctr(new (mh) TextRenderer(vm, AS3_fl_text_TextRendererCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_text::TextRenderer> itr(static_cast<InstanceTraits::fl_text::TextRenderer*>(itrMemory ? fl_Object_ctor_2(itrMemory, vm, AS3_fl_text_TextRendererCI) : 0));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_text::TextRenderer> cl(new (mh) Classes::fl_text::TextRenderer(*ctr.pV));
    return ctr;
}
}   // namespace f4m_1423a3110

// @f4 0x1423a3330
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField,50,Scaleform::GFx::AS3::Value const ,double>::Func   as3_marshalling.h:2636
namespace f4m_1423a3340 {
// AS3_ThunkFunc1_Func_4: the script-side entry of a native method that takes one number: reads the first argument as a
// number (GFx_NumberUtil_NaN's value when there is none), and unless the call has raised an exception calls the method
// held in AS3_ThunkFunc1_Method_6 on the target object. Written after the Scaleform GFx source (private reference); every
// type is a private stand-in with names of our own.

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
};

struct ScriptMachine
{
    uint8_t unknown000[0xa8];
    bool exceptionPending;
};

struct CallInfo;

extern void (ScriptObject::*AS3_ThunkFunc1_Method_6)(ScriptValue& result, double argument);

double GFx_NumberUtil_NaN();

struct NumberArgument
{
    NumberArgument(ScriptMachine& machine, ScriptValue& result, double value)
        : machine(machine), result(result), value(value)
    {
    }

    ScriptMachine& machine;
    ScriptValue& result;
    double value;
};

void AS3_ThunkFunc1_Func_4(const CallInfo& info, ScriptMachine& machine, const ScriptValue& self, ScriptValue& result,
                   uint32_t count, const ScriptValue* arguments)
{
    ScriptObject* object = self.object;
    NumberArgument argument(machine, result, GFx_NumberUtil_NaN());
    if (count > 0)
        arguments[0].AS3_Value_Convert2Number(argument.value);
    if (!machine.exceptionPending)
        (object->*AS3_ThunkFunc1_Method_6)(argument.result, argument.value);
}
}   // namespace f4m_1423a3340

// @f4 0x1423a33c0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::Font,2,Scaleform::GFx::AS3::Value>::Func   as3_marshalling.h:2626
namespace f4m_1423a33d0 {
extern int DAT_146591c28;
extern void (*AS3_ThunkFunc0_Method_17)(void*, void*);

void AS3_ThunkFunc0_Func_16(void* apA, void* apB, char* apC, void* apD)
{
	AS3_ThunkFunc0_Method_17(*reinterpret_cast<char**>(apC + 0x10) + DAT_146591c28, apD);
}
}   // namespace f4m_1423a33d0

// @f4 0x1423a33e0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField,9,Scaleform::GFx::AS3::Value const ,unsigned long>::Func   as3_marshalling.h:2636
namespace f4m_1423a33f0 {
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
namespace fl_text {
// class key unknown (no RTTI)
class __multiple_inheritance TextField;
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
extern void (Instances::fl_text::TextField::*AS3_ThunkFunc1_Method_7)(Value& result, unsigned long a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_text::TextField, 9, Value, unsigned long>::Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_text::TextField* object = static_cast<Instances::fl_text::TextField*>(thisValue.GetObject());
    UnboxArgV1<Value, unsigned long> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*AS3_ThunkFunc1_Method_7)(args.result, args.a0);
    }
}

}
}
}
}   // namespace f4m_1423a33f0

// @f4 0x1423a3450
// Scaleform::GFx::AS3::ClassTraits::fl_text::TextFieldAutoSize::MakeClassTraits   as3_obj_text_textfieldautosize.cpp:68
namespace f4m_1423a3460 {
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
extern const ClassInfo AS3_fl_text_TextFieldAutoSizeCI;
extern const void* const DAT_142f050d0[];
extern const void* const DAT_142f05130[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_text {
class TextFieldAutoSize
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    TextFieldAutoSize(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor(this, vm, ci);
        vtable = DAT_142f050d0;
    }
    static Pickable<TextFieldAutoSize> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_text {
class TextFieldAutoSize;
}}

namespace Classes { namespace fl_text {
class TextFieldAutoSize
{
public:
    const void* const* vtable;
    char pad08[0x48];
    const char* CENTER;
    const char* LEFT;
    const char* NONE;
    const char* RIGHT;

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    TextFieldAutoSize(ClassTraits::fl_text::TextFieldAutoSize& traits)
    {
        AS3_Class_ctor(this, &traits);
        vtable = DAT_142f05130;
        CENTER = "center";
        LEFT = "left";
        NONE = "none";
        RIGHT = "right";
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f00e50 (TypeInfo "TextFieldAutoSize", package "flash.text"; its factory slot is this function)
Pickable<ClassTraits::fl_text::TextFieldAutoSize> ClassTraits::fl_text::TextFieldAutoSize::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<TextFieldAutoSize> ctr(new (mh) TextFieldAutoSize(vm, AS3_fl_text_TextFieldAutoSizeCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_text::TextFieldAutoSize> itr(static_cast<InstanceTraits::fl_text::TextFieldAutoSize*>(itrMemory ? fl_Object_ctor_2(itrMemory, vm, AS3_fl_text_TextFieldAutoSizeCI) : 0));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_text::TextFieldAutoSize> cl(new (mh) Classes::fl_text::TextFieldAutoSize(*ctr.pV));
    return ctr;
}
}   // namespace f4m_1423a3460

// @f4 0x1423a3560
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextFormat,26,Scaleform::GFx::AS3::Value>::Func   as3_marshalling.h:2626
namespace f4m_1423a3570 {
// Scaleform AS3 thunk for a method that writes its result: calls the bound member-function pointer on the object
// held by the `this` value, passing the result value through.

class Value;

// Two bases, as the script object classes have, so its member-function pointers carry an adjustor.
class FirstBase {
public:
    void* unk00;
};

class SecondBase {
public:
    void* unk00;
};

class Instance : public FirstBase, public SecondBase {
};

// A script value: kind flags, bonus pointer, payload.
class Value {
public:
    uint32_t flags;
    void* bonus;       // 08
    Instance* object;  // 10
};

class ThunkInfo;
class VM;

extern void (Instance::*AS3_ThunkFunc0_Method_18)(Value& result);

void AS3_ThunkFunc0_Func_17(const ThunkInfo& info, VM& vm, const Value& self, Value& result, unsigned argc, const Value* argv)
{
    (self.object->*AS3_ThunkFunc0_Method_18)(result);
}
}   // namespace f4m_1423a3570

// @f4 0x1423a3780
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField,10,bool>::Func   as3_marshalling.h:2626
namespace f4m_1423a3790 {
// Bound native method: the target object derives from two bases, so the stored member pointer carries a this adjustment.
struct NativeBaseA_1423a3790
{
    virtual ~NativeBaseA_1423a3790();
};

struct NativeBaseB_1423a3790
{
    virtual ~NativeBaseB_1423a3790();
};

struct NativeTarget_1423a3790 : NativeBaseA_1423a3790, NativeBaseB_1423a3790
{
};

extern void (NativeTarget_1423a3790::*AS3_ThunkFunc0_Method_19)(bool& result);

struct CallState_1423a3790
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

struct CallArgs_1423a3790
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget_1423a3790* target;  // 0x10
};

struct ResultValue_1423a3790
{
    bool flag;
    uint64_t extra;

    explicit ResultValue_1423a3790(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot_1423a3790
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue_1423a3790 value;  // 0x10
};

// The call keeps its inputs and the returned flag together; the method writes the flag through a reference.
struct CallContext
{
    CallState_1423a3790* state;
    ResultSlot_1423a3790* out;
    bool result;
};

void AS3_ThunkFunc0_Func_18(void* self, CallState_1423a3790* state, CallArgs_1423a3790* args, ResultSlot_1423a3790* out)
{
    CallContext context = { state, out, false };
    (args->target->*AS3_ThunkFunc0_Method_19)(context.result);
    if (!context.state->failed)
    {
        ResultSlot_1423a3790* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue_1423a3790(flag);
    }
}
}   // namespace f4m_1423a3790

// @f4 0x1423a37f0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet,0,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array> >::Func   as3_marshalling.h:2626
namespace f4m_1423a3800 {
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

extern LookupFn AS3_ThunkFunc0_Method_20;
extern int32_t DAT_146591c78;

void AS3_Value_AssignUnsafe_2(void* target, RefObject* obj);
void AS3_RefCountBaseGC_ReleaseInternal(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        AS3_RefCountBaseGC_ReleaseInternal(obj);
    }
}

void AS3_ThunkFunc0_Func_19(void* unused, Context* ctx, Holder* holder, void* target)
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
    AS3_ThunkFunc0_Method_20(holder->unk10 + DAT_146591c78, &l.obj);
    if (!l.ctx->unkA8) {
        void* t = l.target;
        RefObject* arg = l.obj;
        if (arg) {
            arg->refCount++;
            arg->refCount &= 0x8FBFFFFF;
        }
        AS3_Value_AssignUnsafe_2(t, arg);
        ReleaseRef(arg);
    }
    ReleaseRef(l.obj);
}
}   // namespace f4m_1423a3800

// @f4 0x1423a3a90
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField,11,Scaleform::GFx::AS3::Value const ,bool>::Func   as3_marshalling.h:2636
namespace f4m_1423a3aa0 {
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
extern int DAT_146591d88;
extern void (*AS3_ThunkFunc1_Method_8)(char* destination, char* text, bool flag);

void AS3_ThunkFunc1_Func_5(void* unused, Source* source, Entry* entry, char* text, unsigned int count, Unknown* arg) {
    char* data = entry->data;
    bool flag = false;
    if (count > 0)
        flag = AS3_Value_Convert2Boolean(arg);
    if (!source->locked)
        AS3_ThunkFunc1_Method_8(data + DAT_146591d88, text, flag);
}
}   // namespace f4m_1423a3aa0

// @f4 0x1423a3af0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet,1,Scaleform::GFx::AS3::Value const >::Func   as3_marshalling.h:2626
namespace f4m_1423a3b00 {
extern int DAT_146591c88;
extern void (*AS3_ThunkFunc0_Method_21)(void*, void*);

void AS3_ThunkFunc0_Func_20(void* apA, void* apB, char* apC, void* apD)
{
	AS3_ThunkFunc0_Method_21(*reinterpret_cast<char**>(apC + 0x10) + DAT_146591c88, apD);
}
}   // namespace f4m_1423a3b00

// @f4 0x1423a3b10
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextFormat,28,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array> >::Func   as3_marshalling.h:2626
namespace f4m_1423a3b20 {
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
extern int32_t DAT_1465923d8;

void AS3_Value_AssignUnsafe_2(void* target, RefObject* obj);
void AS3_RefCountBaseGC_ReleaseInternal(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        AS3_RefCountBaseGC_ReleaseInternal(obj);
    }
}

void AS3_ThunkFunc0_Func_21(void* unused, Context* ctx, Holder* holder, void* target)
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
    AS3_ThunkFunc0_Method_22(holder->unk10 + DAT_1465923d8, &l.obj);
    if (!l.ctx->unkA8) {
        void* t = l.target;
        RefObject* arg = l.obj;
        if (arg) {
            arg->refCount++;
            arg->refCount &= 0x8FBFFFFF;
        }
        AS3_Value_AssignUnsafe_2(t, arg);
        ReleaseRef(arg);
    }
    ReleaseRef(l.obj);
}
}   // namespace f4m_1423a3b20

// @f4 0x1423a3bc0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField,53,Scaleform::GFx::ASString>::Func   as3_marshalling.h:2626
namespace f4m_1423a3bd0 {
extern void (*AS3_ThunkFunc0_Method_23)(void* target, void* slot);
extern int32_t DAT_146592028;

void AS3_Value_AssignUnsafe(void* target, void* slot);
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

void AS3_ThunkFunc0_Func_22(void* owner, SceneObject* object, AnimationContext* context, void* target) {
    char* anchor = context->anchor;
    Frame frame;
    frame.object = object;
    frame.target = target;
    frame.ref = &frame.object->node->attachment->object;
    ++frame.ref->refCount;
    AS3_ThunkFunc0_Method_23(anchor + DAT_146592028, &frame.ref);
    if (!frame.object->visible)
        AS3_Value_AssignUnsafe(frame.target, &frame.ref);
    frame.ref->Release();
}
}   // namespace f4m_1423a3bd0

// @f4 0x1423a3c30
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField,12,unsigned long>::Func   as3_marshalling.h:2626
namespace f4m_1423a3c40 {
extern int DAT_146591d98;
extern void (*AS3_ThunkFunc0_Method_24)(long long, unsigned int*);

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
void AS3_ThunkFunc0_Func_23(void* unused, Context* context, Source* source, Record* record)
{
    Lookup lookup;
    lookup.context = context;
    lookup.record = record;
    lookup.code = 0;
    AS3_ThunkFunc0_Method_24(static_cast<long long>(DAT_146591d98) + source->offset, &lookup.code);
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
}   // namespace f4m_1423a3c40

// @f4 0x1423a3f60
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField,13,Scaleform::GFx::AS3::Value const ,unsigned long>::Func   as3_marshalling.h:2636
namespace f4m_1423a3f70 {
struct ConvertResult
{
    bool ok;
    ConvertResult() {}
};

struct GFxValue
{
    ConvertResult AS3_Value_Convert2UInt32(uint32_t* out) const;
};

struct HandlerBaseA
{
    virtual ~HandlerBaseA();
};

struct HandlerBaseB
{
    virtual ~HandlerBaseB();
};

struct Handler : public HandlerBaseA, public HandlerBaseB
{
};

typedef void (Handler::*HandlerMethod)(void* data, uint32_t value);

extern HandlerMethod AS3_ThunkFunc1_Method_9;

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

struct CallArgs
{
    Caller* caller;
    void* data;
    uint32_t value;
};

void AS3_ThunkFunc1_Func_6(void* self, Caller* caller, Owner* owner, void* data, uint32_t argCount, const GFxValue* args)
{
    Handler* handler = owner->handler;
    CallArgs call = { caller, data, 0 };
    if (argCount > 0)
    {
        args->AS3_Value_Convert2UInt32(&call.value);
    }
    if (!caller->disabled)
    {
        (handler->*AS3_ThunkFunc1_Method_9)(call.data, call.value);
    }
}
}   // namespace f4m_1423a3f70

// @f4 0x1423a40d0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextFormat,30,Scaleform::GFx::ASString>::Func   as3_marshalling.h:2626
namespace f4m_1423a40e0 {
extern void (*AS3_ThunkFunc0_Method_25)(void* target, void* slot);
extern int32_t DAT_1465923f8;

void AS3_Value_AssignUnsafe(void* target, void* slot);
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

void AS3_ThunkFunc0_Func_24(void* owner, SceneObject* object, AnimationContext* context, void* target) {
    char* anchor = context->anchor;
    Frame frame;
    frame.object = object;
    frame.target = target;
    frame.ref = &frame.object->node->attachment->object;
    ++frame.ref->refCount;
    AS3_ThunkFunc0_Method_25(anchor + DAT_1465923f8, &frame.ref);
    if (!frame.object->visible)
        AS3_Value_AssignUnsafe(frame.target, &frame.ref);
    frame.ref->Release();
}
}   // namespace f4m_1423a40e0

// @f4 0x1423a4140
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField,55,unsigned long>::Func   as3_marshalling.h:2626
namespace f4m_1423a4150 {
extern int DAT_146592048;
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
void AS3_ThunkFunc0_Func_25(void* unused, Context* context, Source* source, Record* record)
{
    Lookup lookup;
    lookup.context = context;
    lookup.record = record;
    lookup.code = 0;
    AS3_ThunkFunc0_Method_26(static_cast<long long>(DAT_146592048) + source->offset, &lookup.code);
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
}   // namespace f4m_1423a4150

// @f4 0x1423a41b0
// Scaleform::GFx::AS3::ClassTraits::fl_text::TextFieldType::MakeClassTraits   as3_obj_text_textfieldtype.cpp:64
namespace f4m_1423a41c0 {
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
extern const ClassInfo AS3_fl_text_TextFieldTypeCI;
extern const void* const DAT_142f05200[];
extern const void* const DAT_142f05260[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_text {
class TextFieldType
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    TextFieldType(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor(this, vm, ci);
        vtable = DAT_142f05200;
    }
    static Pickable<TextFieldType> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_text {
class TextFieldType;
}}

namespace Classes { namespace fl_text {
class TextFieldType
{
public:
    const void* const* vtable;
    char pad08[0x48];
    const char* DYNAMIC;
    const char* INPUT;

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    TextFieldType(ClassTraits::fl_text::TextFieldType& traits)
    {
        AS3_Class_ctor(this, &traits);
        vtable = DAT_142f05260;
        DYNAMIC = "dynamic";
        INPUT = "input";
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f01000 (TypeInfo "TextFieldType", package "flash.text"; its factory slot is this function)
Pickable<ClassTraits::fl_text::TextFieldType> ClassTraits::fl_text::TextFieldType::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<TextFieldType> ctr(new (mh) TextFieldType(vm, AS3_fl_text_TextFieldTypeCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_text::TextFieldType> itr(static_cast<InstanceTraits::fl_text::TextFieldType*>(itrMemory ? fl_Object_ctor_2(itrMemory, vm, AS3_fl_text_TextFieldTypeCI) : 0));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_text::TextFieldType> cl(new (mh) Classes::fl_text::TextFieldType(*ctr.pV));
    return ctr;
}
}   // namespace f4m_1423a41c0

// @f4 0x1423a42b0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField,14,long>::Func   as3_marshalling.h:2626
namespace f4m_1423a42c0 {
struct MovieVM
{
    uint8_t runtimeState[0xa8];
    bool hasException;
};

struct NativeCallTarget
{
    void* dispatchTable;
    void* method;
    uint8_t* receiver;
};

union ValuePayload
{
    int32_t integer;
    uintptr_t storage[2];
};

struct MovieValue
{
    uint32_t flags;
    void* traits;
    ValuePayload payload;

};

inline void SetInteger(int32_t integer, MovieValue* result)
{
    ValuePayload value;

    result->flags = (result->flags & ~0x1du) | 2u;
    value.integer = integer;
    result->payload = value;
}

struct NativeCallState
{
    MovieVM* vm;
    MovieValue* result;
    int32_t integer;
};

extern void (*AS3_ThunkFunc0_Method_27)(void* receiver, int32_t* result);
extern int32_t DAT_146591db8;

void AS3_ThunkFunc0_Func_26(const void* binding, MovieVM* vm, NativeCallTarget* target, MovieValue* result)
{
    NativeCallState state = { vm, result, 0 };
    AS3_ThunkFunc0_Method_27(target->receiver + DAT_146591db8, &state.integer);
    if (!state.vm->hasException)
        SetInteger(state.integer, state.result);
}
}   // namespace f4m_1423a42c0

// @f4 0x1423a4610
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField,56,Scaleform::GFx::AS3::Value const ,unsigned long>::Func   as3_marshalling.h:2636
namespace f4m_1423a4620 {

struct ConvertResult_1423a4620
{
    bool ok;
    ConvertResult_1423a4620() {}
};

struct GFxValue
{
    ConvertResult_1423a4620 AS3_Value_Convert2UInt32(uint32_t* out) const;
};

struct HandlerBaseA_1423a4620
{
    virtual ~HandlerBaseA_1423a4620();
};

struct HandlerBaseB_1423a4620
{
    virtual ~HandlerBaseB_1423a4620();
};

struct Handler : public HandlerBaseA_1423a4620, public HandlerBaseB_1423a4620
{
};

typedef void (Handler::*HandlerMethod)(void* data, uint32_t value);

extern HandlerMethod AS3_ThunkFunc1_Method_10;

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

struct CallArgs_1423a4620
{
    Caller* caller;
    void* data;
    uint32_t value;
};

void AS3_ThunkFunc1_Func_7(void* self, Caller* caller, Owner* owner, void* data, uint32_t argCount, const GFxValue* args)
{
    Handler* handler = owner->handler;
    CallArgs_1423a4620 call = { caller, data, 0 };
    if (argCount > 0)
    {
        args->AS3_Value_Convert2UInt32(&call.value);
    }
    if (!caller->disabled)
    {
        (handler->*AS3_ThunkFunc1_Method_10)(call.data, call.value);
    }
}
}   // namespace f4m_1423a4620

// @f4 0x1423a4680
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField,15,long>::Func   as3_marshalling.h:2626
namespace f4m_1423a4690 {
extern int DAT_146591dc8;
extern void (*AS3_ThunkFunc0_Method_28)(long long, unsigned int*);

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
void AS3_ThunkFunc0_Func_27(void* unused, Context* context, Source* source, Record* record)
{
    Lookup lookup;
    lookup.context = context;
    lookup.record = record;
    lookup.code = 0;
    AS3_ThunkFunc0_Method_28(static_cast<long long>(DAT_146591dc8) + source->offset, &lookup.code);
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
}   // namespace f4m_1423a4690

// @f4 0x1423a48d0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextFormat,32,Scaleform::GFx::AS3::Value>::Func   as3_marshalling.h:2626
namespace f4m_1423a48e0 {
extern int DAT_146592418;
extern void (*AS3_ThunkFunc0_Method_29)(void*, void*);

void AS3_ThunkFunc0_Func_28(void* apA, void* apB, char* apC, void* apD)
{
	AS3_ThunkFunc0_Method_29(*reinterpret_cast<char**>(apC + 0x10) + DAT_146592418, apD);
}
}   // namespace f4m_1423a48e0

// @f4 0x1423a48f0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField,57,double>::Func   as3_marshalling.h:2626
namespace f4m_1423a4900 {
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

extern NumberSetterMethod AS3_ThunkFunc0_Method_30;
double GFx_NumberUtil_NaN(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_1423a4900(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = GFx_NumberUtil_NaN(context);
    (object->*AS3_ThunkFunc0_Method_30)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423a4900

// @f4 0x1423a4960
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField,16,bool>::Func   as3_marshalling.h:2626
namespace f4m_1423a4970 {
// Bound native method: the target object derives from two bases, so the stored member pointer carries a this adjustment.
struct NativeBaseA_1423a4970
{
    virtual ~NativeBaseA_1423a4970();
};

struct NativeBaseB_1423a4970
{
    virtual ~NativeBaseB_1423a4970();
};

struct NativeTarget_1423a4970 : NativeBaseA_1423a4970, NativeBaseB_1423a4970
{
};

extern void (NativeTarget_1423a4970::*AS3_ThunkFunc0_Method_31)(bool& result);

struct CallState_1423a4970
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

struct CallArgs_1423a4970
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget_1423a4970* target;  // 0x10
};

struct ResultValue_1423a4970
{
    bool flag;
    uint64_t extra;

    explicit ResultValue_1423a4970(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot_1423a4970
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue_1423a4970 value;  // 0x10
};

// The call keeps its inputs and the returned flag together; the method writes the flag through a reference.
struct CallContext
{
    CallState_1423a4970* state;
    ResultSlot_1423a4970* out;
    bool result;
};

void AS3_ThunkFunc0_Func_29(void* self, CallState_1423a4970* state, CallArgs_1423a4970* args, ResultSlot_1423a4970* out)
{
    CallContext context = { state, out, false };
    (args->target->*AS3_ThunkFunc0_Method_31)(context.result);
    if (!context.state->failed)
    {
        ResultSlot_1423a4970* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue_1423a4970(flag);
    }
}
}   // namespace f4m_1423a4970

// @f4 0x1423a49d0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField,58,double>::Func   as3_marshalling.h:2626
namespace f4m_1423a49e0 {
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

extern NumberSetterMethod AS3_ThunkFunc0_Method_32;
double GFx_NumberUtil_NaN(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_1423a49e0(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = GFx_NumberUtil_NaN(context);
    (object->*AS3_ThunkFunc0_Method_32)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423a49e0

// @f4 0x1423a4b80
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField,17,Scaleform::GFx::AS3::Value const ,bool>::Func   as3_marshalling.h:2636
namespace f4m_1423a4b90 {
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
extern int DAT_146591de8;
extern void (*AS3_ThunkFunc1_Method_11)(char* destination, char* text, bool flag);

void AS3_ThunkFunc1_Func_8(void* unused, Source* source, Entry* entry, char* text, unsigned int count, Unknown* arg) {
    char* data = entry->data;
    bool flag = false;
    if (count > 0)
        flag = AS3_Value_Convert2Boolean(arg);
    if (!source->locked)
        AS3_ThunkFunc1_Method_11(data + DAT_146591de8, text, flag);
}
}   // namespace f4m_1423a4b90

// @f4 0x1423a4be0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField,59,double>::Func   as3_marshalling.h:2626
namespace f4m_1423a4bf0 {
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

extern NumberSetterMethod AS3_ThunkFunc0_Method_33;
double GFx_NumberUtil_NaN(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_1423a4bf0(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = GFx_NumberUtil_NaN(context);
    (object->*AS3_ThunkFunc0_Method_33)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423a4bf0

// @f4 0x1423a4c50
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextFormat,34,Scaleform::GFx::ASString>::Func   as3_marshalling.h:2626
namespace f4m_1423a4c60 {
extern void (*AS3_ThunkFunc0_Method_34)(void* target, void* slot);
extern int32_t DAT_146592438;

void AS3_Value_AssignUnsafe(void* target, void* slot);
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

void AS3_ThunkFunc0_Func_30(void* owner, SceneObject* object, AnimationContext* context, void* target) {
    char* anchor = context->anchor;
    Frame frame;
    frame.object = object;
    frame.target = target;
    frame.ref = &frame.object->node->attachment->object;
    ++frame.ref->refCount;
    AS3_ThunkFunc0_Method_34(anchor + DAT_146592438, &frame.ref);
    if (!frame.object->visible)
        AS3_Value_AssignUnsafe(frame.target, &frame.ref);
    frame.ref->Release();
}
}   // namespace f4m_1423a4c60

// @f4 0x1423a4cc0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField,60,Scaleform::GFx::AS3::Value const ,double>::Func   as3_marshalling.h:2636
namespace f4m_1423a4cd0 {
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
extern int DAT_146592098;
extern void (*AS3_ThunkFunc1_Method_12)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void AS3_ThunkFunc1_Func_9(void* first, Object* object, Source* source, void* target, uint32_t count, void* context)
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
        AS3_ThunkFunc1_Method_12(DAT_146592098 + base, request.target, request.amount);
    }
}
}   // namespace f4m_1423a4cd0

// @f4 0x1423a4e50
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField,19,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextFormat> >::Func   as3_marshalling.h:2626
namespace f4m_1423a4e60 {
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

extern LookupFn AS3_ThunkFunc0_Method_35;
extern int32_t DAT_146591e08;

void AS3_Value_AssignUnsafe_2(void* target, RefObject* obj);
void AS3_RefCountBaseGC_ReleaseInternal(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        AS3_RefCountBaseGC_ReleaseInternal(obj);
    }
}

void AS3_ThunkFunc0_Func_31(void* unused, Context* ctx, Holder* holder, void* target)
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
    AS3_ThunkFunc0_Method_35(holder->unk10 + DAT_146591e08, &l.obj);
    if (!l.ctx->unkA8) {
        void* t = l.target;
        RefObject* arg = l.obj;
        if (arg) {
            arg->refCount++;
            arg->refCount &= 0x8FBFFFFF;
        }
        AS3_Value_AssignUnsafe_2(t, arg);
        ReleaseRef(arg);
    }
    ReleaseRef(l.obj);
}
}   // namespace f4m_1423a4e60

// @f4 0x1423a4f00
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField,61,Scaleform::GFx::ASString>::Func   as3_marshalling.h:2626
namespace f4m_1423a4f10 {
extern void (*AS3_ThunkFunc0_Method_36)(void* target, void* slot);
extern int32_t DAT_1465920a8;

void AS3_Value_AssignUnsafe(void* target, void* slot);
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

void AS3_ThunkFunc0_Func_32(void* owner, SceneObject* object, AnimationContext* context, void* target) {
    char* anchor = context->anchor;
    Frame frame;
    frame.object = object;
    frame.target = target;
    frame.ref = &frame.object->node->attachment->object;
    ++frame.ref->refCount;
    AS3_ThunkFunc0_Method_36(anchor + DAT_1465920a8, &frame.ref);
    if (!frame.object->visible)
        AS3_Value_AssignUnsafe(frame.target, &frame.ref);
    frame.ref->Release();
}
}   // namespace f4m_1423a4f10

// @f4 0x1423a5120
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField,21,bool>::Func   as3_marshalling.h:2626
namespace f4m_1423a5130 {
// Bound native method: the target object derives from two bases, so the stored member pointer carries a this adjustment.
struct NativeBaseA_1423a5130
{
    virtual ~NativeBaseA_1423a5130();
};

struct NativeBaseB_1423a5130
{
    virtual ~NativeBaseB_1423a5130();
};

struct NativeTarget_1423a5130 : NativeBaseA_1423a5130, NativeBaseB_1423a5130
{
};

extern void (NativeTarget_1423a5130::*AS3_ThunkFunc0_Method_37)(bool& result);

struct CallState_1423a5130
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

struct CallArgs_1423a5130
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget_1423a5130* target;  // 0x10
};

struct ResultValue_1423a5130
{
    bool flag;
    uint64_t extra;

    explicit ResultValue_1423a5130(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot_1423a5130
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue_1423a5130 value;  // 0x10
};

// The call keeps its inputs and the returned flag together; the method writes the flag through a reference.
struct CallContext
{
    CallState_1423a5130* state;
    ResultSlot_1423a5130* out;
    bool result;
};

void AS3_ThunkFunc0_Func_33(void* self, CallState_1423a5130* state, CallArgs_1423a5130* args, ResultSlot_1423a5130* out)
{
    CallContext context = { state, out, false };
    (args->target->*AS3_ThunkFunc0_Method_37)(context.result);
    if (!context.state->failed)
    {
        ResultSlot_1423a5130* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue_1423a5130(flag);
    }
}
}   // namespace f4m_1423a5130

// @f4 0x1423a5190
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField,63,bool>::Func   as3_marshalling.h:2626
namespace f4m_1423a51a0 {
// Bound native method: the target object derives from two bases, so the stored member pointer carries a this adjustment.
struct NativeBaseA_1423a51a0
{
    virtual ~NativeBaseA_1423a51a0();
};

struct NativeBaseB_1423a51a0
{
    virtual ~NativeBaseB_1423a51a0();
};

struct NativeTarget_1423a51a0 : NativeBaseA_1423a51a0, NativeBaseB_1423a51a0
{
};

extern void (NativeTarget_1423a51a0::*AS3_ThunkFunc0_Method_38)(bool& result);

struct CallState_1423a51a0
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

struct CallArgs_1423a51a0
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget_1423a51a0* target;  // 0x10
};

struct ResultValue_1423a51a0
{
    bool flag;
    uint64_t extra;

    explicit ResultValue_1423a51a0(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot_1423a51a0
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue_1423a51a0 value;  // 0x10
};

// The call keeps its inputs and the returned flag together; the method writes the flag through a reference.
struct CallContext
{
    CallState_1423a51a0* state;
    ResultSlot_1423a51a0* out;
    bool result;
};

void AS3_ThunkFunc0_Func_34(void* self, CallState_1423a51a0* state, CallArgs_1423a51a0* args, ResultSlot_1423a51a0* out)
{
    CallContext context = { state, out, false };
    (args->target->*AS3_ThunkFunc0_Method_38)(context.result);
    if (!context.state->failed)
    {
        ResultSlot_1423a51a0* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue_1423a51a0(flag);
    }
}
}   // namespace f4m_1423a51a0

// @f4 0x1423a5200
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField,22,Scaleform::GFx::AS3::Value const ,bool>::Func   as3_marshalling.h:2636
namespace f4m_1423a5210 {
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
extern int DAT_146591e38;
extern void (*AS3_ThunkFunc1_Method_13)(char* destination, char* text, bool flag);

void AS3_ThunkFunc1_Func_10(void* unused, Source* source, Entry* entry, char* text, unsigned int count, Unknown* arg) {
    char* data = entry->data;
    bool flag = false;
    if (count > 0)
        flag = AS3_Value_Convert2Boolean(arg);
    if (!source->locked)
        AS3_ThunkFunc1_Method_13(data + DAT_146591e38, text, flag);
}
}   // namespace f4m_1423a5210

// @f4 0x1423a5260
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Classes::fl_text::Font,0,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array>,bool>::Func   as3_marshalling.h:2636
namespace f4m_1423a5270 {
struct CheckResult_1423a5270 { bool ok; };
struct RefCount_1423a5270 { uint8_t pad00[0x20]; uint32_t refCount; };
struct Value_1423a5270 { uint32_t flags; uint32_t pad04; void* bonus; uint64_t val0; uint64_t val1; };
struct VM_1423a5270 { uint8_t pad00[0xa8]; bool exception; };
struct BaseA_1423a5270 { void* a; };
struct BaseB_1423a5270 { void* b; };
struct Obj_1423a5270 : BaseA_1423a5270, BaseB_1423a5270 {};

extern "C" bool AS3_Value_Convert2Boolean(const Value_1423a5270* self);
extern "C" void AS3_Value_AssignUnsafe_2(Value_1423a5270* dst, RefCount_1423a5270* obj);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RefCount_1423a5270* obj);

struct SPtr_1423a5270 {
    RefCount_1423a5270* pObject;
    SPtr_1423a5270() : pObject(nullptr) {}
    void Release() {
        RefCount_1423a5270* p = pObject;
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1u)) {
            uint32_t rc = p->refCount;
            if (rc & 0x3fffffu) {
                p->refCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(p);
            }
        }
    }
};

typedef void (Obj_1423a5270::*Method_1423a5270)(SPtr_1423a5270&, bool);
extern "C" Method_1423a5270 AS3_ThunkFunc1_Method_14;

struct CallState_1423a5270 {
    VM_1423a5270& vm;
    Value_1423a5270& result;
    SPtr_1423a5270 resVal;
    bool a1;
    CallState_1423a5270(VM_1423a5270& v, Value_1423a5270& r) : vm(v), result(r), resVal(), a1(false) {}
};

// Dispatches a 1-argument Scaleform AS3 method returning a smart pointer.
// src: PC_PDB_2019 0x1423a5270
void Func_1423a5270(
    const void* ti,
    VM_1423a5270& vm,
    const Value_1423a5270& selfVal,
    Value_1423a5270& result,
    uint32_t argc,
    const Value_1423a5270* argv)
{
    (void)ti;
    Obj_1423a5270* obj = reinterpret_cast<Obj_1423a5270*>(selfVal.val0);
    CallState_1423a5270 st(vm, result);
    if (argc > 0) {
        st.a1 = AS3_Value_Convert2Boolean(&argv[0]);
    }
    if (!vm.exception) {
        (obj->*AS3_ThunkFunc1_Method_14)(st.resVal, st.a1);
    }
    if (!st.vm.exception) {
        Value_1423a5270* r = &st.result;
        RefCount_1423a5270* p = st.resVal.pObject;
        if (p) {
            p->refCount++;
            p->refCount &= 0x8fbfffffu;
        }
        AS3_Value_AssignUnsafe_2(r, p);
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
}   // namespace f4m_1423a5270

// @f4 0x1423a5350
// Scaleform::GFx::AS3::ClassTraits::fl_text::TextSnapshot::MakeClassTraits   as3_obj_text_textsnapshot.cpp:336
namespace f4m_1423a5360 {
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
extern const ClassInfo AS3_fl_text_TextSnapshotCI;
extern const void* const DAT_142f056b0[];
extern const void* const DAT_142f05630[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_text {
class TextSnapshot
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    TextSnapshot(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor(this, vm, ci);
        vtable = DAT_142f056b0;
    }
    static Pickable<TextSnapshot> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_text {
class TextSnapshot
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    TextSnapshot(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor_2(this, vm, ci);
        vtable = DAT_142f05630;
    }
};
}}

namespace Classes { namespace fl_text {
class TextSnapshot;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f00fa0 (TypeInfo "TextSnapshot", package "flash.text"; its factory slot is this function)
Pickable<ClassTraits::fl_text::TextSnapshot> ClassTraits::fl_text::TextSnapshot::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<TextSnapshot> ctr(new (mh) TextSnapshot(vm, AS3_fl_text_TextSnapshotCI));
    Pickable<InstanceTraits::fl_text::TextSnapshot> itr(new (mh) InstanceTraits::fl_text::TextSnapshot(vm, AS3_fl_text_TextSnapshotCI));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_1423a5360

// @f4 0x1423a5430
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField,64,Scaleform::GFx::AS3::Value const ,bool>::Func   as3_marshalling.h:2636
namespace f4m_1423a5440 {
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
extern int DAT_1465920d8;
extern void (*AS3_ThunkFunc1_Method_15)(char* destination, char* text, bool flag);

void AS3_ThunkFunc1_Func_11(void* unused, Source* source, Entry* entry, char* text, unsigned int count, Unknown* arg) {
    char* data = entry->data;
    bool flag = false;
    if (count > 0)
        flag = AS3_Value_Convert2Boolean(arg);
    if (!source->locked)
        AS3_ThunkFunc1_Method_15(data + DAT_1465920d8, text, flag);
}
}   // namespace f4m_1423a5440

// @f4 0x1423a5490
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField,23,bool>::Func   as3_marshalling.h:2626
namespace f4m_1423a54a0 {
// Bound native method: the target object derives from two bases, so the stored member pointer carries a this adjustment.
struct NativeBaseA_1423a54a0
{
    virtual ~NativeBaseA_1423a54a0();
};

struct NativeBaseB_1423a54a0
{
    virtual ~NativeBaseB_1423a54a0();
};

struct NativeTarget_1423a54a0 : NativeBaseA_1423a54a0, NativeBaseB_1423a54a0
{
};

extern void (NativeTarget_1423a54a0::*AS3_ThunkFunc0_Method_39)(bool& result);

struct CallState_1423a54a0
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

struct CallArgs_1423a54a0
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget_1423a54a0* target;  // 0x10
};

struct ResultValue_1423a54a0
{
    bool flag;
    uint64_t extra;

    explicit ResultValue_1423a54a0(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot_1423a54a0
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue_1423a54a0 value;  // 0x10
};

// The call keeps its inputs and the returned flag together; the method writes the flag through a reference.
struct CallContext
{
    CallState_1423a54a0* state;
    ResultSlot_1423a54a0* out;
    bool result;
};

void AS3_ThunkFunc0_Func_35(void* self, CallState_1423a54a0* state, CallArgs_1423a54a0* args, ResultSlot_1423a54a0* out)
{
    CallContext context = { state, out, false };
    (args->target->*AS3_ThunkFunc0_Method_39)(context.result);
    if (!context.state->failed)
    {
        ResultSlot_1423a54a0* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue_1423a54a0(flag);
    }
}
}   // namespace f4m_1423a54a0

// @f4 0x1423a55b0
// Scaleform::GFx::AS3::ClassTraits::fl_text::StyleSheet::MakeClassTraits   as3_obj_text_stylesheet.cpp:645
namespace f4m_1423a55c0 {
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

extern "C" void fl_events_EventDispatcher_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void fl_events_EventDispatcher_ctor_2(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void AS3_Class_ctor(void* cls, void* classTraits);
extern const ClassInfo AS3_fl_text_StyleSheetCI;
extern const void* const DAT_142f045e0[];
extern const void* const DAT_142f04560[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_text {
class StyleSheet
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    StyleSheet(VM& vm, const ClassInfo& ci)
    {
        fl_events_EventDispatcher_ctor(this, vm, ci);
        vtable = DAT_142f045e0;
    }
    static Pickable<StyleSheet> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_text {
class StyleSheet
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    StyleSheet(VM& vm, const ClassInfo& ci)
    {
        fl_events_EventDispatcher_ctor_2(this, vm, ci);
        vtable = DAT_142f04560;
    }
};
}}

namespace Classes { namespace fl_text {
class StyleSheet;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f01090 (TypeInfo "StyleSheet", package "flash.text"; its factory slot is this function)
Pickable<ClassTraits::fl_text::StyleSheet> ClassTraits::fl_text::StyleSheet::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<StyleSheet> ctr(new (mh) StyleSheet(vm, AS3_fl_text_StyleSheetCI));
    Pickable<InstanceTraits::fl_text::StyleSheet> itr(new (mh) InstanceTraits::fl_text::StyleSheet(vm, AS3_fl_text_StyleSheetCI));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_1423a55c0

// @f4 0x1423a5690
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField,65,bool>::Func   as3_marshalling.h:2626
namespace f4m_1423a56a0 {
struct MovieVM
{
    uint8_t runtimeState[0xa8];
    bool hasException;
};

struct NativeCallTarget
{
    void* dispatchTable;
    void* method;
    uint8_t* receiver;
};

union ValuePayload
{
    bool boolean;
    uintptr_t storage[2];
};

struct MovieValue
{
    uint32_t flags;
    void* traits;
    ValuePayload payload;

};

inline void SetBoolean(bool boolean, MovieValue* result)
{
    ValuePayload value;

    result->flags = (result->flags & ~0x1eu) | 1u;
    value.boolean = boolean;
    result->payload = value;
}

struct NativeCallState
{
    MovieVM* vm;
    MovieValue* result;
    bool boolean;
};

extern void (*AS3_ThunkFunc0_Method_40)(void* receiver, bool* result);
extern int32_t DAT_1465920e8;

void AS3_ThunkFunc0_Func_36(const void* binding, MovieVM* vm, NativeCallTarget* target, MovieValue* result)
{
    NativeCallState state = { vm, result, 0 };
    AS3_ThunkFunc0_Method_40(target->receiver + DAT_1465920e8, &state.boolean);
    if (!state.vm->hasException)
        SetBoolean(state.boolean, state.result);
}
}   // namespace f4m_1423a56a0

// @f4 0x1423a5700
// Scaleform::GFx::AS3::ClassTraits::fl_text::Font::MakeClassTraits   as3_obj_text_font.cpp:397
namespace f4m_1423a5710 {
struct SubObject {
    void* vtable;
};

struct ObjectAllocator {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual SubObject* Allocate(uint32_t size, uint32_t alignment);
};

struct ConstructionParams {
    uint8_t unknown_00[0x30];
    ObjectAllocator* allocator;
};

// Owning pointer to the object this function builds; returned by value.
struct ObjectHolder {
    explicit ObjectHolder(SubObject* object) : primary(object) {}

    SubObject* primary;
};

extern char AS3_fl_text_FontCI;
extern char DAT_142f03da0;
extern char DAT_142f03d20;
extern char DAT_142f03e00;

void fl_Object_ctor(SubObject* object, ConstructionParams* params, void* baseTable);
void fl_Object_ctor_2(SubObject* object, ConstructionParams* params, void* baseTable);
void ClassTraits_Traits_SetInstanceTraits(SubObject* primary, SubObject* secondary);
void AS3_Class_ctor(SubObject* object, SubObject* primary);

// Builds the primary object and attaches two helper objects to it, all from the caller's allocator.
ObjectHolder fl_text_Font_MakeClassTraits(ConstructionParams* params)
{
    ObjectAllocator* allocator = params->allocator;

    SubObject* primary = allocator->Allocate(0xd0, 0);
    if (primary) {
        fl_Object_ctor(primary, params, &AS3_fl_text_FontCI);
        primary->vtable = &DAT_142f03da0;
    }
    else
        primary = 0;
    ObjectHolder holder(primary);

    SubObject* secondary = allocator->Allocate(0xf0, 0);
    if (secondary) {
        fl_Object_ctor_2(secondary, params, &AS3_fl_text_FontCI);
        secondary->vtable = &DAT_142f03d20;
    }
    else
        secondary = 0;
    ClassTraits_Traits_SetInstanceTraits(holder.primary, secondary);

    SubObject* detail = allocator->Allocate(0x50, 0);
    if (detail) {
        AS3_Class_ctor(detail, holder.primary);
        detail->vtable = &DAT_142f03e00;
    }
    return holder;
}
}   // namespace f4m_1423a5710

// @f4 0x1423a57f0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField,24,Scaleform::GFx::AS3::Value const ,bool>::Func   as3_marshalling.h:2636
namespace f4m_1423a5800 {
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
extern int DAT_146591e58;
extern void (*AS3_ThunkFunc1_Method_16)(char* destination, char* text, bool flag);

void AS3_ThunkFunc1_Func_12(void* unused, Source* source, Entry* entry, char* text, unsigned int count, Unknown* arg) {
    char* data = entry->data;
    bool flag = false;
    if (count > 0)
        flag = AS3_Value_Convert2Boolean(arg);
    if (!source->locked)
        AS3_ThunkFunc1_Method_16(data + DAT_146591e58, text, flag);
}
}   // namespace f4m_1423a5800

// @f4 0x1423a5850
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextFormat,0,Scaleform::GFx::ASString>::Func   as3_marshalling.h:2626
namespace f4m_1423a5860 {
extern void (*AS3_ThunkFunc0_Method_41)(void* target, void* slot);
extern int32_t DAT_146592218;

void AS3_Value_AssignUnsafe(void* target, void* slot);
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

void AS3_ThunkFunc0_Func_37(void* owner, SceneObject* object, AnimationContext* context, void* target) {
    char* anchor = context->anchor;
    Frame frame;
    frame.object = object;
    frame.target = target;
    frame.ref = &frame.object->node->attachment->object;
    ++frame.ref->refCount;
    AS3_ThunkFunc0_Method_41(anchor + DAT_146592218, &frame.ref);
    if (!frame.object->visible)
        AS3_Value_AssignUnsafe(frame.target, &frame.ref);
    frame.ref->Release();
}
}   // namespace f4m_1423a5860

// @f4 0x1423a58c0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField,66,Scaleform::GFx::AS3::Value const ,bool>::Func   as3_marshalling.h:2636
namespace f4m_1423a58d0 {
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
extern int DAT_1465920f8;
extern void (*AS3_ThunkFunc1_Method_17)(char* destination, char* text, bool flag);

void AS3_ThunkFunc1_Func_13(void* unused, Source* source, Entry* entry, char* text, unsigned int count, Unknown* arg) {
    char* data = entry->data;
    bool flag = false;
    if (count > 0)
        flag = AS3_Value_Convert2Boolean(arg);
    if (!source->locked)
        AS3_ThunkFunc1_Method_17(data + DAT_1465920f8, text, flag);
}
}   // namespace f4m_1423a58d0

// @f4 0x1423a5920
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField,25,Scaleform::GFx::ASString>::Func   as3_marshalling.h:2626
namespace f4m_1423a5930 {
extern void (*AS3_ThunkFunc0_Method_42)(void* target, void* slot);
extern int32_t DAT_146591e68;

void AS3_Value_AssignUnsafe(void* target, void* slot);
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

void AS3_ThunkFunc0_Func_38(void* owner, SceneObject* object, AnimationContext* context, void* target) {
    char* anchor = context->anchor;
    Frame frame;
    frame.object = object;
    frame.target = target;
    frame.ref = &frame.object->node->attachment->object;
    ++frame.ref->refCount;
    AS3_ThunkFunc0_Method_42(anchor + DAT_146591e68, &frame.ref);
    if (!frame.object->visible)
        AS3_Value_AssignUnsafe(frame.target, &frame.ref);
    frame.ref->Release();
}
}   // namespace f4m_1423a5930

// @f4 0x1423a5b90
// Scaleform::GFx::AS3::ClassTraits::fl_text::FontStyle::MakeClassTraits   as3_obj_text_fontstyle.cpp:68
namespace f4m_1423a5ba0 {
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
extern const ClassInfo AS3_fl_text_FontStyleCI;
extern const void* const DAT_142f03f40[];
extern const void* const DAT_142f03fa0[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_text {
class FontStyle
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    FontStyle(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor(this, vm, ci);
        vtable = DAT_142f03f40;
    }
    static Pickable<FontStyle> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_text {
class FontStyle;
}}

namespace Classes { namespace fl_text {
class FontStyle
{
public:
    const void* const* vtable;
    char pad08[0x48];
    const char* BOLD;
    const char* BOLD_ITALIC;
    const char* ITALIC;
    const char* REGULAR;

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    FontStyle(ClassTraits::fl_text::FontStyle& traits)
    {
        AS3_Class_ctor(this, &traits);
        vtable = DAT_142f03fa0;
        BOLD = "bold";
        BOLD_ITALIC = "boldItalic";
        ITALIC = "italic";
        REGULAR = "regular";
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f015b0 (TypeInfo "FontStyle", package "flash.text"; its factory slot is this function)
Pickable<ClassTraits::fl_text::FontStyle> ClassTraits::fl_text::FontStyle::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<FontStyle> ctr(new (mh) FontStyle(vm, AS3_fl_text_FontStyleCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_text::FontStyle> itr(static_cast<InstanceTraits::fl_text::FontStyle*>(itrMemory ? fl_Object_ctor_2(itrMemory, vm, AS3_fl_text_FontStyleCI) : 0));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_text::FontStyle> cl(new (mh) Classes::fl_text::FontStyle(*ctr.pV));
    return ctr;
}
}   // namespace f4m_1423a5ba0

// @f4 0x1423a5da0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextFormat,2,Scaleform::GFx::AS3::Value>::Func   as3_marshalling.h:2626
namespace f4m_1423a5db0 {
extern int DAT_146592238;
extern void (*AS3_ThunkFunc0_Method_43)(void*, void*);

void AS3_ThunkFunc0_Func_39(void* apA, void* apB, char* apC, void* apD)
{
	AS3_ThunkFunc0_Method_43(*reinterpret_cast<char**>(apC + 0x10) + DAT_146592238, apD);
}
}   // namespace f4m_1423a5db0

// @f4 0x1423a5dc0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField,68,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle>,long>::Func   as3_marshalling.h:2636
namespace f4m_1423a5dd0 {
// Scaleform GFx AS3 value thunk for TextField slot 68: unboxes one long
// argument, calls the engine method that returns an SPtr<Rectangle> and
// stores the returned reference into the destination value.

// ActionScript value: type flags followed by a 16-byte payload. // src: PDB 1.10.155
struct AS3Value
{
    char pad00[0x10];
    void* pObject; // +0x10
    char pad18[0x08];
};

// The virtual machine sets HandleException while a script exception is pending. // src: PDB 1.10.155
struct AS3VM
{
    char pad00[0xa8];
    unsigned char HandleException; // +0xa8
};

// Garbage-collected object: the low 22 bits of RefCount are the reference count. // src: PDB 1.10.155
struct AS3GCObject
{
    char pad00[0x20];
    volatile unsigned int RefCount; // +0x20
};

// Storage the method thunk writes its result into. // src: PDB 1.10.155
struct UnboxArgV0
{
    AS3VM* Vm;        // +0x00
    AS3Value* Result; // +0x08
    AS3GCObject* r;   // +0x10
};

struct UnboxArgV1 : UnboxArgV0
{
    long a0; // +0x18
};

extern "C" {
extern void AS3_Value_Convert2Int32(const AS3Value* value, int* checkResult, long* out); // src: PDB 1.10.155 Value::Convert2Int32
extern void AS3_Value_AssignUnsafe_2(AS3Value* result, AS3GCObject* object);              // src: PDB 1.10.155 Value::AssignUnsafe
extern void AS3_RefCountBaseGC_ReleaseInternal(AS3GCObject* object);                                // src: PDB 1.10.155 RefCountBaseGC<328>::ReleaseInternal

extern void (*AS3_ThunkFunc1_Method_18)(void* instance, AS3GCObject** outObject, long arg0); // method thunk entry
extern int DAT_146592118;                                                        // this-adjust delta for the method thunk
}

// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField,68,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle>,long>::Func
// src: PC_PDB_2019 0x1423a5dd0
void AS3_ThunkFunc1_Func_14(const void* formal, AS3VM* vm, const AS3Value* obj, AS3Value* result,
                   unsigned int argc, const AS3Value* argv)
{
    void* instancePtr = obj->pObject;
    AS3GCObject* pObject = nullptr;

    UnboxArgV1 args;
    args.Vm = vm;
    args.Result = result;
    args.r = nullptr;
    long a0 = 0;
    args.a0 = 0;

    if (argc > 0)
    {
        int checkResult;
        AS3_Value_Convert2Int32(argv, &checkResult, &args.a0);
        a0 = (unsigned int)args.a0;
        pObject = args.r;
    }

    if (!vm->HandleException)
    {
        AS3_ThunkFunc1_Method_18((char*)instancePtr + DAT_146592118, &args.r, a0);
        pObject = args.r;
    }

    if (!args.Vm->HandleException)
    {
        AS3Value* out = args.Result;
        if (pObject != nullptr)
        {
            ++pObject->RefCount;
            pObject->RefCount &= 0x8FBFFFFF;
        }
        AS3_Value_AssignUnsafe_2(out, pObject);
        if (pObject != nullptr && ((uintptr_t)pObject & 1) == 0)
        {
            unsigned int refCount = pObject->RefCount;
            if ((refCount & 0x3FFFFF) != 0)
            {
                pObject->RefCount = refCount - 1;
                AS3_RefCountBaseGC_ReleaseInternal(pObject);
            }
        }
        pObject = args.r;
    }

    if (pObject != nullptr && ((uintptr_t)args.r & 1) == 0)
    {
        unsigned int refCount = pObject->RefCount;
        if ((refCount & 0x3FFFFF) != 0)
        {
            pObject->RefCount = refCount - 1;
            AS3_RefCountBaseGC_ReleaseInternal(pObject);
        }
    }
}
}   // namespace f4m_1423a5dd0

// @f4 0x1423a5ec0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField,27,Scaleform::GFx::ASString>::Func   as3_marshalling.h:2626
namespace f4m_1423a5ed0 {
extern void (*AS3_ThunkFunc0_Method_44)(void* target, void* slot);
extern int32_t DAT_146591e88;

void AS3_Value_AssignUnsafe(void* target, void* slot);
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

void AS3_ThunkFunc0_Func_40(void* owner, SceneObject* object, AnimationContext* context, void* target) {
    char* anchor = context->anchor;
    Frame frame;
    frame.object = object;
    frame.target = target;
    frame.ref = &frame.object->node->attachment->object;
    ++frame.ref->refCount;
    AS3_ThunkFunc0_Method_44(anchor + DAT_146591e88, &frame.ref);
    if (!frame.object->visible)
        AS3_Value_AssignUnsafe(frame.target, &frame.ref);
    frame.ref->Release();
}
}   // namespace f4m_1423a5ed0

// @f4 0x1423a62a0
// Scaleform::GFx::AS3::ClassTraits::fl_text::TextColorType::MakeClassTraits   as3_obj_text_textcolortype.cpp:64
namespace f4m_1423a62b0 {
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
extern const ClassInfo AS3_fl_text_TextColorTypeCI;
extern const void* const DAT_142f048e0[];
extern const void* const DAT_142f04940[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_text {
class TextColorType
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    TextColorType(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor(this, vm, ci);
        vtable = DAT_142f048e0;
    }
    static Pickable<TextColorType> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_text {
class TextColorType;
}}

namespace Classes { namespace fl_text {
class TextColorType
{
public:
    const void* const* vtable;
    char pad08[0x48];
    const char* DARK;
    const char* LIGHT;

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    TextColorType(ClassTraits::fl_text::TextColorType& traits)
    {
        AS3_Class_ctor(this, &traits);
        vtable = DAT_142f04940;
        DARK = "dark";
        LIGHT = "light";
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f01670 (TypeInfo "TextColorType", package "flash.text"; its factory slot is this function)
Pickable<ClassTraits::fl_text::TextColorType> ClassTraits::fl_text::TextColorType::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<TextColorType> ctr(new (mh) TextColorType(vm, AS3_fl_text_TextColorTypeCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_text::TextColorType> itr(static_cast<InstanceTraits::fl_text::TextColorType*>(itrMemory ? fl_Object_ctor_2(itrMemory, vm, AS3_fl_text_TextColorTypeCI) : 0));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_text::TextColorType> cl(new (mh) Classes::fl_text::TextColorType(*ctr.pV));
    return ctr;
}
}   // namespace f4m_1423a62b0

// @f4 0x1423a63a0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextFormat,4,Scaleform::GFx::AS3::Value>::Func   as3_marshalling.h:2626
namespace f4m_1423a63b0 {
extern int DAT_146592258;
extern void (*AS3_ThunkFunc0_Method_45)(void*, void*);

void AS3_ThunkFunc0_Func_41(void* apA, void* apB, char* apC, void* apD)
{
	AS3_ThunkFunc0_Method_45(*reinterpret_cast<char**>(apC + 0x10) + DAT_146592258, apD);
}
}   // namespace f4m_1423a63b0

// @f4 0x1423a6480
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField,29,long>::Func   as3_marshalling.h:2626
namespace f4m_1423a6490 {
extern int DAT_146591ea8;
extern void (*AS3_ThunkFunc0_Method_46)(long long, unsigned int*);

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
void AS3_ThunkFunc0_Func_42(void* unused, Context* context, Source* source, Record* record)
{
    Lookup lookup;
    lookup.context = context;
    lookup.record = record;
    lookup.code = 0;
    AS3_ThunkFunc0_Method_46(static_cast<long long>(DAT_146591ea8) + source->offset, &lookup.code);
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
}   // namespace f4m_1423a6490

// @f4 0x1423a6630
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot,0,long>::Func   as3_marshalling.h:2626
namespace f4m_1423a6640 {
extern int DAT_146592458;
extern void (*AS3_ThunkFunc0_Method_47)(long long, unsigned int*);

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
void AS3_ThunkFunc0_Func_43(void* unused, Context* context, Source* source, Record* record)
{
    Lookup lookup;
    lookup.context = context;
    lookup.record = record;
    lookup.code = 0;
    AS3_ThunkFunc0_Method_47(static_cast<long long>(DAT_146592458) + source->offset, &lookup.code);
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
}   // namespace f4m_1423a6640

// @f4 0x1423a66a0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField,30,long>::Func   as3_marshalling.h:2626
namespace f4m_1423a66b0 {
struct SrcInfo { char pad[0x10]; long long base; };
struct Owner { char pad[0xa8]; bool locked; };
struct Packed { int lo; int hi; long long extra; };
struct Result { unsigned int flags; char pad[0x0c]; Packed value; };
extern int DAT_146591eb8;
extern void (*AS3_ThunkFunc0_Method_48)(long long address, int* out);
struct Frame { Owner* owner; Result* out; int slot; };

void AS3_ThunkFunc0_Func_44(void* unused, Owner* owner, SrcInfo* src, Result* out)
{
    Frame f;
    f.owner = owner;
    f.out = out;
    f.slot = 0;
    AS3_ThunkFunc0_Method_48(DAT_146591eb8 + src->base, &f.slot);
    if (!f.owner->locked) {
        Result* r = f.out;
        int v = f.slot;
        r->flags = (r->flags & 0xFFFFFFE2) | 2;
        Packed tmp;
        tmp.lo = v;
        r->value = tmp;
    }
}
}   // namespace f4m_1423a66b0

// @f4 0x1423a6820
// Scaleform::GFx::AS3::ClassTraits::fl_text::FontType::MakeClassTraits   as3_obj_text_fonttype.cpp:64
namespace f4m_1423a6830 {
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
extern const ClassInfo AS3_fl_text_FontTypeCI;
extern const void* const DAT_142f04070[];
extern const void* const DAT_142f040d0[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_text {
class FontType
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    FontType(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor(this, vm, ci);
        vtable = DAT_142f04070;
    }
    static Pickable<FontType> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_text {
class FontType;
}}

namespace Classes { namespace fl_text {
class FontType
{
public:
    const void* const* vtable;
    char pad08[0x48];
    const char* DEVICE;
    const char* EMBEDDED;

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    FontType(ClassTraits::fl_text::FontType& traits)
    {
        AS3_Class_ctor(this, &traits);
        vtable = DAT_142f040d0;
        DEVICE = "device";
        EMBEDDED = "embedded";
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f02748 (TypeInfo "FontType", package "flash.text"; its factory slot is this function)
Pickable<ClassTraits::fl_text::FontType> ClassTraits::fl_text::FontType::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<FontType> ctr(new (mh) FontType(vm, AS3_fl_text_FontTypeCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_text::FontType> itr(static_cast<InstanceTraits::fl_text::FontType*>(itrMemory ? fl_Object_ctor_2(itrMemory, vm, AS3_fl_text_FontTypeCI) : 0));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_text::FontType> cl(new (mh) Classes::fl_text::FontType(*ctr.pV));
    return ctr;
}
}   // namespace f4m_1423a6830

// @f4 0x1423a6920
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextFormat,6,Scaleform::GFx::AS3::Value>::Func   as3_marshalling.h:2626
namespace f4m_1423a6930 {
extern int DAT_146592278;
extern void (*AS3_ThunkFunc0_Method_49)(void*, void*);

void AS3_ThunkFunc0_Func_45(void* apA, void* apB, char* apC, void* apD)
{
	AS3_ThunkFunc0_Method_49(*reinterpret_cast<char**>(apC + 0x10) + DAT_146592278, apD);
}
}   // namespace f4m_1423a6930

// @f4 0x1423a6940
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField,31,Scaleform::GFx::AS3::Value const ,long>::Func   as3_marshalling.h:2636
namespace f4m_1423a6950 {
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
namespace fl_text {
// class key unknown (no RTTI)
class __multiple_inheritance TextField;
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
extern void (Instances::fl_text::TextField::*AS3_ThunkFunc1_Method_19)(Value& result, long a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_text::TextField, 31, Value, long>::Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_text::TextField* object = static_cast<Instances::fl_text::TextField*>(thisValue.GetObject());
    UnboxArgV1<Value, long> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*AS3_ThunkFunc1_Method_19)(args.result, args.a0);
    }
}

}
}
}
}   // namespace f4m_1423a6950

// @f4 0x1423a6dc0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField,32,long>::Func   as3_marshalling.h:2626
namespace f4m_1423a6dd0 {
extern int DAT_146591ed8;
extern void (*AS3_ThunkFunc0_Method_50)(long long, unsigned int*);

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
void AS3_ThunkFunc0_Func_46(void* unused, Context* context, Source* source, Record* record)
{
    Lookup lookup;
    lookup.context = context;
    lookup.record = record;
    lookup.code = 0;
    AS3_ThunkFunc0_Method_50(static_cast<long long>(DAT_146591ed8) + source->offset, &lookup.code);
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
}   // namespace f4m_1423a6dd0

// @f4 0x1423a6ff0
// Scaleform::GFx::AS3::ClassTraits::fl_text::TextDisplayMode::MakeClassTraits   as3_obj_text_textdisplaymode.cpp:66
namespace f4m_1423a7000 {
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
extern const ClassInfo AS3_fl_text_TextDisplayModeCI;
extern const void* const DAT_142f04a20[];
extern const void* const DAT_142f04a80[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_text {
class TextDisplayMode
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    TextDisplayMode(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor(this, vm, ci);
        vtable = DAT_142f04a20;
    }
    static Pickable<TextDisplayMode> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_text {
class TextDisplayMode;
}}

namespace Classes { namespace fl_text {
class TextDisplayMode
{
public:
    const void* const* vtable;
    char pad08[0x48];
    const char* CRT;
    const char* DEFAULT;
    const char* LCD;

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    TextDisplayMode(ClassTraits::fl_text::TextDisplayMode& traits)
    {
        AS3_Class_ctor(this, &traits);
        vtable = DAT_142f04a80;
        CRT = "crt";
        DEFAULT = "default";
        LCD = "lcd";
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f027d8 (TypeInfo "TextDisplayMode", package "flash.text"; its factory slot is this function)
Pickable<ClassTraits::fl_text::TextDisplayMode> ClassTraits::fl_text::TextDisplayMode::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<TextDisplayMode> ctr(new (mh) TextDisplayMode(vm, AS3_fl_text_TextDisplayModeCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_text::TextDisplayMode> itr(static_cast<InstanceTraits::fl_text::TextDisplayMode*>(itrMemory ? fl_Object_ctor_2(itrMemory, vm, AS3_fl_text_TextDisplayModeCI) : 0));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_text::TextDisplayMode> cl(new (mh) Classes::fl_text::TextDisplayMode(*ctr.pV));
    return ctr;
}
}   // namespace f4m_1423a7000

// @f4 0x1423a7100
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextFormat,8,Scaleform::GFx::AS3::Value>::Func   as3_marshalling.h:2626
namespace f4m_1423a7110 {
extern int DAT_146592298;
extern void (*AS3_ThunkFunc0_Method_51)(void*, void*);

void AS3_ThunkFunc0_Func_47(void* apA, void* apB, char* apC, void* apD)
{
	AS3_ThunkFunc0_Method_51(*reinterpret_cast<char**>(apC + 0x10) + DAT_146592298, apD);
}
}   // namespace f4m_1423a7110

// @f4 0x1423a7120
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField,33,long>::Func   as3_marshalling.h:2626
namespace f4m_1423a7130 {
extern int DAT_146591ee8;
extern void (*AS3_ThunkFunc0_Method_52)(long long, unsigned int*);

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
void AS3_ThunkFunc0_Func_48(void* unused, Context* context, Source* source, Record* record)
{
    Lookup lookup;
    lookup.context = context;
    lookup.record = record;
    lookup.code = 0;
    AS3_ThunkFunc0_Method_52(static_cast<long long>(DAT_146591ee8) + source->offset, &lookup.code);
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
}   // namespace f4m_1423a7130

// @f4 0x1423a7190
// Scaleform::GFx::AS3::ClassTraits::fl_text::TextField::MakeClassTraits   as3_obj_text_textfield.cpp:1503
namespace f4m_1423a71a0 {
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

extern "C" void fl_display_InteractiveObject_ctor(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void fl_display_InteractiveObject_ctor_2(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void ClassTraits_Traits_SetInstanceTraits(void* classTraits, void* instanceTraits);
extern "C" void AS3_Class_ctor(void* cls, void* classTraits);
extern const ClassInfo AS3_fl_text_TextFieldCI;
extern const void* const DAT_142f04ca0[];
extern const void* const DAT_142f04c20[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_text {
class TextField
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    TextField(VM& vm, const ClassInfo& ci)
    {
        fl_display_InteractiveObject_ctor(this, vm, ci);
        vtable = DAT_142f04ca0;
    }
    static Pickable<TextField> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_text {
class TextField
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    TextField(VM& vm, const ClassInfo& ci)
    {
        fl_display_InteractiveObject_ctor_2(this, vm, ci);
        vtable = DAT_142f04c20;
    }
};
}}

namespace Classes { namespace fl_text {
class TextField;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f03240 (TypeInfo "TextField", package "flash.text"; its factory slot is this function)
Pickable<ClassTraits::fl_text::TextField> ClassTraits::fl_text::TextField::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<TextField> ctr(new (mh) TextField(vm, AS3_fl_text_TextFieldCI));
    Pickable<InstanceTraits::fl_text::TextField> itr(new (mh) InstanceTraits::fl_text::TextField(vm, AS3_fl_text_TextFieldCI));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_1423a71a0

// @f4 0x1423a7270
// Scaleform::GFx::AS3::ClassTraits::fl_text::AntiAliasType::MakeClassTraits   as3_obj_text_antialiastype.cpp:64
namespace f4m_1423a7280 {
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
extern const ClassInfo AS3_fl_text_AntiAliasTypeCI;
extern const void* const DAT_142f039c0[];
extern const void* const DAT_142f03a20[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_text {
class AntiAliasType
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    AntiAliasType(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor(this, vm, ci);
        vtable = DAT_142f039c0;
    }
    static Pickable<AntiAliasType> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_text {
class AntiAliasType;
}}

namespace Classes { namespace fl_text {
class AntiAliasType
{
public:
    const void* const* vtable;
    char pad08[0x48];
    const char* ADVANCED;
    const char* NORMAL;

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    AntiAliasType(ClassTraits::fl_text::AntiAliasType& traits)
    {
        AS3_Class_ctor(this, &traits);
        vtable = DAT_142f03a20;
        ADVANCED = "advanced";
        NORMAL = "normal";
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f02838 (TypeInfo "AntiAliasType", package "flash.text"; its factory slot is this function)
Pickable<ClassTraits::fl_text::AntiAliasType> ClassTraits::fl_text::AntiAliasType::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<AntiAliasType> ctr(new (mh) AntiAliasType(vm, AS3_fl_text_AntiAliasTypeCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_text::AntiAliasType> itr(static_cast<InstanceTraits::fl_text::AntiAliasType*>(itrMemory ? fl_Object_ctor_2(itrMemory, vm, AS3_fl_text_AntiAliasTypeCI) : 0));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_text::AntiAliasType> cl(new (mh) Classes::fl_text::AntiAliasType(*ctr.pV));
    return ctr;
}
}   // namespace f4m_1423a7280

// @f4 0x1423a7620
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField,34,bool>::Func   as3_marshalling.h:2626
namespace f4m_1423a7630 {
// Bound native method: the target object derives from two bases, so the stored member pointer carries a this adjustment.
struct NativeBaseA_1423a7630
{
    virtual ~NativeBaseA_1423a7630();
};

struct NativeBaseB_1423a7630
{
    virtual ~NativeBaseB_1423a7630();
};

struct NativeTarget_1423a7630 : NativeBaseA_1423a7630, NativeBaseB_1423a7630
{
};

extern void (NativeTarget_1423a7630::*AS3_ThunkFunc0_Method_53)(bool& result);

struct CallState_1423a7630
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

struct CallArgs_1423a7630
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget_1423a7630* target;  // 0x10
};

struct ResultValue_1423a7630
{
    bool flag;
    uint64_t extra;

    explicit ResultValue_1423a7630(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot_1423a7630
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue_1423a7630 value;  // 0x10
};

// The call keeps its inputs and the returned flag together; the method writes the flag through a reference.
struct CallContext
{
    CallState_1423a7630* state;
    ResultSlot_1423a7630* out;
    bool result;
};

void AS3_ThunkFunc0_Func_49(void* self, CallState_1423a7630* state, CallArgs_1423a7630* args, ResultSlot_1423a7630* out)
{
    CallContext context = { state, out, false };
    (args->target->*AS3_ThunkFunc0_Method_53)(context.result);
    if (!context.state->failed)
    {
        ResultSlot_1423a7630* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue_1423a7630(flag);
    }
}
}   // namespace f4m_1423a7630

// @f4 0x1423a7690
// Scaleform::GFx::AS3::ClassTraits::fl_text::CSMSettings::MakeClassTraits   as3_obj_text_csmsettings.cpp:91
namespace f4m_1423a76a0 {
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
extern const ClassInfo AS3_fl_text_CSMSettingsCI;
extern const void* const DAT_142f03c10[];
extern const void* const DAT_142f03b90[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_text {
class CSMSettings
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    CSMSettings(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor(this, vm, ci);
        vtable = DAT_142f03c10;
    }
    static Pickable<CSMSettings> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_text {
class CSMSettings
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    CSMSettings(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor_2(this, vm, ci);
        vtable = DAT_142f03b90;
    }
};
}}

namespace Classes { namespace fl_text {
class CSMSettings;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f016d0 (TypeInfo "CSMSettings", package "flash.text"; its factory slot is this function)
Pickable<ClassTraits::fl_text::CSMSettings> ClassTraits::fl_text::CSMSettings::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<CSMSettings> ctr(new (mh) CSMSettings(vm, AS3_fl_text_CSMSettingsCI));
    Pickable<InstanceTraits::fl_text::CSMSettings> itr(new (mh) InstanceTraits::fl_text::CSMSettings(vm, AS3_fl_text_CSMSettingsCI));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_1423a76a0

// @f4 0x1423a7770
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField,75,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextLineMetrics>,long>::Func   as3_marshalling.h:2636
namespace f4m_1423a7780 {
struct CheckResult_1423a7780 { bool ok; };
struct RefCount_1423a7780 { uint8_t pad00[0x20]; uint32_t refCount; };
struct Value_1423a7780 { uint32_t flags; uint32_t pad04; void* bonus; uint64_t val0; uint64_t val1; };
struct VM_1423a7780 { uint8_t pad00[0xa8]; bool exception; };
struct BaseA_1423a7780 { void* a; };
struct BaseB_1423a7780 { void* b; };
struct Obj_1423a7780 : BaseA_1423a7780, BaseB_1423a7780 {};

extern "C" CheckResult_1423a7780* AS3_Value_Convert2Int32(const Value_1423a7780* self, CheckResult_1423a7780* outRet, int32_t* outVal);
extern "C" void AS3_Value_AssignUnsafe_2(Value_1423a7780* dst, RefCount_1423a7780* obj);
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(RefCount_1423a7780* obj);

struct SPtr_1423a7780 {
    RefCount_1423a7780* pObject;
    SPtr_1423a7780() : pObject(nullptr) {}
    void Release() {
        RefCount_1423a7780* p = pObject;
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1u)) {
            uint32_t rc = p->refCount;
            if (rc & 0x3fffffu) {
                p->refCount = rc - 1;
                AS3_RefCountBaseGC_ReleaseInternal(p);
            }
        }
    }
};

typedef void (Obj_1423a7780::*Method_1423a7780)(SPtr_1423a7780&, int32_t);
extern "C" Method_1423a7780 AS3_ThunkFunc1_Method_20;

struct CallState_1423a7780 {
    VM_1423a7780& vm;
    Value_1423a7780& result;
    SPtr_1423a7780 resVal;
    int32_t a1;
    CallState_1423a7780(VM_1423a7780& v, Value_1423a7780& r) : vm(v), result(r), resVal(), a1(0) {}
};

// Dispatches a 1-argument Scaleform AS3 method returning a smart pointer.
// src: PC_PDB_2019 0x1423a7780
void Func_1423a7780(
    const void* ti,
    VM_1423a7780& vm,
    const Value_1423a7780& selfVal,
    Value_1423a7780& result,
    uint32_t argc,
    const Value_1423a7780* argv)
{
    (void)ti;
    Obj_1423a7780* obj = reinterpret_cast<Obj_1423a7780*>(selfVal.val0);
    CallState_1423a7780 st(vm, result);
    if (argc > 0) {
        CheckResult_1423a7780 cr; AS3_Value_Convert2Int32(&argv[0], &cr, &st.a1);
    }
    if (!vm.exception) {
        (obj->*AS3_ThunkFunc1_Method_20)(st.resVal, st.a1);
    }
    if (!st.vm.exception) {
        Value_1423a7780* r = &st.result;
        RefCount_1423a7780* p = st.resVal.pObject;
        if (p) {
            p->refCount++;
            p->refCount &= 0x8fbfffffu;
        }
        AS3_Value_AssignUnsafe_2(r, p);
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
}   // namespace f4m_1423a7780

// @f4 0x1423a7990
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextFormat,10,Scaleform::GFx::ASString>::Func   as3_marshalling.h:2626
namespace f4m_1423a79a0 {
struct ScriptResult;
struct CallbackTarget;

struct ScriptObject
{
    void* dispatch;
    void* owner;
    ScriptObject* prototype;
    uint32_t references;
};

void GFx_ASStringNode_ReleaseNode(ScriptObject* object);

struct CallbackOwner
{
    uint8_t ownerState[0x40];
    ScriptObject object;
};

struct ScriptEnvironment
{
    uint8_t environmentState[0x208];
    CallbackOwner* owner;
};

struct ScriptCall
{
    uint64_t callState;
    uint64_t argumentCount;
    ScriptEnvironment* environment;
    uint8_t argumentState[0x90];
    bool hasExplicitResult;
};

struct CallbackSource
{
    uint64_t sourceState;
    uint64_t callbackState;
    CallbackTarget* target;
};

typedef void (*InvokeCallback)(void*, ScriptObject**);
extern InvokeCallback AS3_ThunkFunc0_Method_54;
extern int32_t DAT_1465922b8;

void AS3_Value_AssignUnsafe(ScriptResult* result, ScriptObject** object);

void AS3_ThunkFunc0_Func_50(void*, ScriptCall* call, CallbackSource* source, ScriptResult* result)
{
    CallbackTarget* target = source->target;
    struct Context
    {
        ScriptCall* call;
        ScriptResult* result;
        ScriptObject* object;
    };
    Context context;
    context.call = call;
    context.result = result;
    context.object = &context.call->environment->owner->object;
    ++context.object->references;

    AS3_ThunkFunc0_Method_54(reinterpret_cast<uint8_t*>(target) + DAT_1465922b8, &context.object);
    if (!context.call->hasExplicitResult)
        AS3_Value_AssignUnsafe(context.result, &context.object);
    ScriptObject* object = context.object;
    if (--object->references == 0)
        GFx_ASStringNode_ReleaseNode(object);
}
}   // namespace f4m_1423a79a0

// @f4 0x1423a7a00
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField,35,Scaleform::GFx::AS3::Value const ,bool>::Func   as3_marshalling.h:2636
namespace f4m_1423a7a10 {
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
extern int DAT_146591f08;
extern void (*AS3_ThunkFunc1_Method_21)(char* destination, char* text, bool flag);

void AS3_ThunkFunc1_Func_15(void* unused, Source* source, Entry* entry, char* text, unsigned int count, Unknown* arg) {
    char* data = entry->data;
    bool flag = false;
    if (count > 0)
        flag = AS3_Value_Convert2Boolean(arg);
    if (!source->locked)
        AS3_ThunkFunc1_Method_21(data + DAT_146591f08, text, flag);
}
}   // namespace f4m_1423a7a10

// @f4 0x1423a7a60
// Scaleform::GFx::AS3::ClassTraits::fl_text::GridFitType::MakeClassTraits   as3_obj_text_gridfittype.cpp:66
namespace f4m_1423a7a70 {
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
extern const ClassInfo AS3_fl_text_GridFitTypeCI;
extern const void* const DAT_142f041a0[];
extern const void* const DAT_142f04200[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_text {
class GridFitType
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    GridFitType(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor(this, vm, ci);
        vtable = DAT_142f041a0;
    }
    static Pickable<GridFitType> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_text {
class GridFitType;
}}

namespace Classes { namespace fl_text {
class GridFitType
{
public:
    const void* const* vtable;
    char pad08[0x48];
    const char* NONE;
    const char* PIXEL;
    const char* SUBPIXEL;

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    GridFitType(ClassTraits::fl_text::GridFitType& traits)
    {
        AS3_Class_ctor(this, &traits);
        vtable = DAT_142f04200;
        NONE = "none";
        PIXEL = "pixel";
        SUBPIXEL = "subpixel";
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f02918 (TypeInfo "GridFitType", package "flash.text"; its factory slot is this function)
Pickable<ClassTraits::fl_text::GridFitType> ClassTraits::fl_text::GridFitType::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<GridFitType> ctr(new (mh) GridFitType(vm, AS3_fl_text_GridFitTypeCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_text::GridFitType> itr(static_cast<InstanceTraits::fl_text::GridFitType*>(itrMemory ? fl_Object_ctor_2(itrMemory, vm, AS3_fl_text_GridFitTypeCI) : 0));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_text::GridFitType> cl(new (mh) Classes::fl_text::GridFitType(*ctr.pV));
    return ctr;
}
}   // namespace f4m_1423a7a70

// @f4 0x1423a7e70
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField,36,bool>::Func   as3_marshalling.h:2626
namespace f4m_1423a7e80 {
// Bound native method: the target object derives from two bases, so the stored member pointer carries a this adjustment.
struct NativeBaseA_1423a7e80
{
    virtual ~NativeBaseA_1423a7e80();
};

struct NativeBaseB_1423a7e80
{
    virtual ~NativeBaseB_1423a7e80();
};

struct NativeTarget_1423a7e80 : NativeBaseA_1423a7e80, NativeBaseB_1423a7e80
{
};

extern void (NativeTarget_1423a7e80::*AS3_ThunkFunc0_Method_55)(bool& result);

struct CallState_1423a7e80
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

struct CallArgs_1423a7e80
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget_1423a7e80* target;  // 0x10
};

struct ResultValue_1423a7e80
{
    bool flag;
    uint64_t extra;

    explicit ResultValue_1423a7e80(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot_1423a7e80
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue_1423a7e80 value;  // 0x10
};

// The call keeps its inputs and the returned flag together; the method writes the flag through a reference.
struct CallContext
{
    CallState_1423a7e80* state;
    ResultSlot_1423a7e80* out;
    bool result;
};

void AS3_ThunkFunc0_Func_51(void* self, CallState_1423a7e80* state, CallArgs_1423a7e80* args, ResultSlot_1423a7e80* out)
{
    CallContext context = { state, out, false };
    (args->target->*AS3_ThunkFunc0_Method_55)(context.result);
    if (!context.state->failed)
    {
        ResultSlot_1423a7e80* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue_1423a7e80(flag);
    }
}
}   // namespace f4m_1423a7e80

// @f4 0x1423a80f0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextFormat,12,Scaleform::GFx::AS3::Value>::Func   as3_marshalling.h:2626
namespace f4m_1423a8100 {
extern int DAT_1465922d8;
extern void (*AS3_ThunkFunc0_Method_56)(void*, void*);

void AS3_ThunkFunc0_Func_52(void* apA, void* apB, char* apC, void* apD)
{
	AS3_ThunkFunc0_Method_56(*reinterpret_cast<char**>(apC + 0x10) + DAT_1465922d8, apD);
}
}   // namespace f4m_1423a8100

// @f4 0x1423a8110
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField,37,Scaleform::GFx::AS3::Value const ,bool>::Func   as3_marshalling.h:2636
namespace f4m_1423a8120 {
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
extern int DAT_146591f28;
extern void (*AS3_ThunkFunc1_Method_22)(char* destination, char* text, bool flag);

void AS3_ThunkFunc1_Func_16(void* unused, Source* source, Entry* entry, char* text, unsigned int count, Unknown* arg) {
    char* data = entry->data;
    bool flag = false;
    if (count > 0)
        flag = AS3_Value_Convert2Boolean(arg);
    if (!source->locked)
        AS3_ThunkFunc1_Method_22(data + DAT_146591f28, text, flag);
}
}   // namespace f4m_1423a8120

// @f4 0x1423a8230
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot,7,Scaleform::GFx::AS3::Value const ,unsigned long>::Func   as3_marshalling.h:2636
namespace f4m_1423a8240 {
struct ThunkInfo;

struct CheckResult
{
    bool result;

    CheckResult(bool r) : result(r) {}
};

struct VM
{
    uint8_t unk00[0xa8];
    bool exceptionPending;

    bool IsException() const { return exceptionPending; }
};

struct InstanceBase0
{
    void* unk00;
};

struct InstanceBase1
{
    void* unk00;
};

struct Instance : InstanceBase0, InstanceBase1
{
};

struct Value
{
    uint32_t flags;
    uint32_t bonus;
    void* extra;
    Instance* object;
    void* unk18;

    CheckResult AS3_Value_Convert2UInt32(uint32_t& out) const;
};

extern void (Instance::*AS3_ThunkFunc1_Method_23)(Value& result, uint32_t argument);

struct UnboxArgs0
{
    VM& vm;
    Value& result;

    UnboxArgs0(VM& v, Value& r) : vm(v), result(r) {}
};

struct UnboxArgs1 : UnboxArgs0
{
    uint32_t a0;

    UnboxArgs1(VM& v, Value& r, unsigned argc, const Value* argv, uint32_t defaultA0) : UnboxArgs0(v, r), a0(defaultA0)
    {
        if (argc > 0)
            argv[0].AS3_Value_Convert2UInt32(a0);
    }
};

// AS3 thunk: unboxes one uint argument (default 0xFFFF00) and calls the bound method.
void AS3_ThunkFunc1_Func_17(const ThunkInfo& info, VM& vm, const Value& self, Value& result, unsigned argc, const Value* argv)
{
    Instance* object = self.object;
    UnboxArgs1 args(vm, result, argc, argv, 0xffff00);
    if (!vm.IsException())
        (object->*AS3_ThunkFunc1_Method_23)(args.result, args.a0);
}
}   // namespace f4m_1423a8240

// @f4 0x1423a83f0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField,38,long>::Func   as3_marshalling.h:2626
namespace f4m_1423a8400 {
extern int DAT_146591f38;
extern void (*AS3_ThunkFunc0_Method_57)(long long, unsigned int*);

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
void AS3_ThunkFunc0_Func_53(void* unused, Context* context, Source* source, Record* record)
{
    Lookup lookup;
    lookup.context = context;
    lookup.record = record;
    lookup.code = 0;
    AS3_ThunkFunc0_Method_57(static_cast<long long>(DAT_146591f38) + source->offset, &lookup.code);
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
}   // namespace f4m_1423a8400

// @f4 0x1423a8460
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_text::TextField,79,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextFormat>,long,long>::Func   as3_marshalling.h:2653
namespace f4m_1423a8470 {
// Scaleform GFx AS3 thunk support types. Only the fields this function touches
// are modeled; layouts follow the PDB class definitions.

struct AS3Value {
    char pad_00[0x10];
    void* pObject;  // +0x10: object payload (obj->value._1)
    char pad_18[0x08];
};
static_assert(sizeof(AS3Value) == 0x20, "AS3Value size");

struct AS3VM {
    char pad_00[0xa8];
    unsigned char HandleException;  // +0xa8
};

// Scaleform::GFx::AS3::RefCountBaseGC keeps refCount at +0x20.
struct AS3GCObject {
    char pad_00[0x20];
    volatile unsigned int refCount;  // +0x20
};

// Unboxed argument/result block passed to the method thunk. Each scalar
// argument occupies an 8-byte slot (object pointer or scalar value).
struct UnboxArgV2 {
    AS3VM* Vm;                        // +0x00
    AS3Value* Result;                 // +0x08
    AS3GCObject* object;              // +0x10: SPtr<TextFormat>::object
    union {
        long a0;
        void* pObject0;
    };                                // +0x18
    union {
        long a1;
        void* pObject1;
    };                                // +0x20
};
static_assert(sizeof(UnboxArgV2) == 0x28, "UnboxArgV2 size");

void AS3_Value_AssignUnsafe_2(void* result, void* object);  // Value::AssignUnsafe        // src: PDB 1.10.155
void AS3_Value_Convert2Int32(const void* value, int* checkResult, long* out);  // Value::Convert2Int32  // src: PDB 1.10.155
void AS3_RefCountBaseGC_ReleaseInternal(void* object);  // RefCountBaseGC<328>::ReleaseInternal       // src: PDB 1.10.155

extern void (*AS3_ThunkFunc2_Method_2)(void* self, void* outObject, long a0, long a1);  // method thunk entry  // src: PDB 1.10.155
extern int DAT_1465921c8;  // this-adjust delta for the method thunk          // src: PDB 1.10.155

// Scaleform::GFx::AS3::ThunkFunc2<Instances::fl_text::TextField,79,
// SPtr<Instances::fl_text::TextFormat>,long,long>::Func  // src: PDB 1.10.155
void AS3_ThunkFunc2_Func(const void* formal, AS3VM* vm, const AS3Value* obj, AS3Value* result, unsigned int argc, const AS3Value* argv)
{
    AS3GCObject* pObject = nullptr;
    long a1 = -1;
    void* instance = obj->pObject;

    UnboxArgV2 args;
    args.Vm = vm;
    args.Result = result;
    args.object = nullptr;
    args.a0 = -1;

    if (argc > 0) {
        int checkResult;
        AS3_Value_Convert2Int32(argv, &checkResult, &args.a0);
        pObject = args.object;
    }

    args.a1 = -1;
    if (vm->HandleException == 0) {
        if (argc > 1) {
            int checkResult;
            AS3_Value_Convert2Int32(argv + 1, &checkResult, &args.a1);
            a1 = args.a1;
            pObject = args.object;
        }
        if (vm->HandleException == 0) {
            AS3_ThunkFunc2_Method_2((char*)instance + DAT_1465921c8, &args.object, args.a0, a1);
            pObject = args.object;
        }
    }

    if (args.Vm->HandleException == 0) {
        AS3Value* out = args.Result;
        if (pObject != nullptr) {
            ++pObject->refCount;
            pObject->refCount &= 0x8FBFFFFF;
        }
        AS3_Value_AssignUnsafe_2(out, pObject);
        if (pObject != nullptr && ((uintptr_t)pObject & 1) == 0) {
            unsigned int refCount = pObject->refCount;
            if ((refCount & 0x3FFFFF) != 0) {
                pObject->refCount = refCount - 1;
                AS3_RefCountBaseGC_ReleaseInternal(pObject);
            }
        }
        pObject = args.object;
    }

    if (pObject != nullptr && ((uintptr_t)args.object & 1) == 0) {
        unsigned int refCount = pObject->refCount;
        if ((refCount & 0x3FFFFF) != 0) {
            pObject->refCount = refCount - 1;
            AS3_RefCountBaseGC_ReleaseInternal(pObject);
        }
    }
}
}   // namespace f4m_1423a8470

// @f4 0x1423a85a0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextFormat,14,Scaleform::GFx::AS3::Value>::Func   as3_marshalling.h:2626
namespace f4m_1423a85b0 {
extern int DAT_1465922f8;
extern void (*AS3_ThunkFunc0_Method_58)(void*, void*);

void AS3_ThunkFunc0_Func_54(void* apA, void* apB, char* apC, void* apD)
{
	AS3_ThunkFunc0_Method_58(*reinterpret_cast<char**>(apC + 0x10) + DAT_1465922f8, apD);
}
}   // namespace f4m_1423a85b0

// @f4 0x1423a85c0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField,39,Scaleform::GFx::ASString>::Func   as3_marshalling.h:2626
namespace f4m_1423a85d0 {
extern void (*AS3_ThunkFunc0_Method_59)(void* target, void* slot);
extern int32_t DAT_146591f48;

void AS3_Value_AssignUnsafe(void* target, void* slot);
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

void AS3_ThunkFunc0_Func_55(void* owner, SceneObject* object, AnimationContext* context, void* target) {
    char* anchor = context->anchor;
    Frame frame;
    frame.object = object;
    frame.target = target;
    frame.ref = &frame.object->node->attachment->object;
    ++frame.ref->refCount;
    AS3_ThunkFunc0_Method_59(anchor + DAT_146591f48, &frame.ref);
    if (!frame.object->visible)
        AS3_Value_AssignUnsafe(frame.target, &frame.ref);
    frame.ref->Release();
}
}   // namespace f4m_1423a85d0

// @f4 0x1423a8630
// Scaleform::GFx::AS3::ThunkFunc3<Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot,8,Scaleform::GFx::AS3::Value const ,long,long,bool>::Func   as3_marshalling.h:2671
namespace f4m_1423a8640 {
struct CheckResult_1423a8640 { bool ok; };
struct Value_1423a8640 { uint32_t flags; uint32_t pad04; void* bonus; uint64_t val0; uint64_t val1; };
struct VM_1423a8640 { uint8_t pad00[0xa8]; bool exception; };
struct BaseA_1423a8640 { void* a; };
struct BaseB_1423a8640 { void* b; };
struct Obj_1423a8640 : BaseA_1423a8640, BaseB_1423a8640 {};

typedef void (Obj_1423a8640::*Method_1423a8640)(const Value_1423a8640&, int32_t, int32_t, bool);
extern "C" Method_1423a8640 AS3_ThunkFunc3_Method;
extern "C" CheckResult_1423a8640* AS3_Value_Convert2Int32(const Value_1423a8640* self, CheckResult_1423a8640* outRet, int32_t* outVal);
extern "C" bool AS3_Value_Convert2Boolean(const Value_1423a8640* self);

struct CallState_1423a8640 {
    VM_1423a8640& vm;
    Value_1423a8640& result;
    int32_t a1;
    uint32_t pad14;
    int32_t a2;
    uint32_t pad1c;
    bool a3;
    CallState_1423a8640(VM_1423a8640& v, Value_1423a8640& r) : vm(v), result(r), a1(0) {}
};

// Dispatches a 3-argument Scaleform AS3 method with a const Value result reference.
// src: PC_PDB_2019 0x1423a8640
void Func_1423a8640(
    const void* ti,
    VM_1423a8640& vm,
    const Value_1423a8640& selfVal,
    Value_1423a8640& result,
    uint32_t argc,
    const Value_1423a8640* argv)
{
    (void)ti;
    Obj_1423a8640* obj = reinterpret_cast<Obj_1423a8640*>(selfVal.val0);
    CallState_1423a8640 st(vm, result);
    if (argc > 0) {
        CheckResult_1423a8640 cr;
        AS3_Value_Convert2Int32(&argv[0], &cr, &st.a1);
    }
    st.a2 = 0;
    if (!vm.exception && argc > 1) {
        CheckResult_1423a8640 cr;
        AS3_Value_Convert2Int32(&argv[1], &cr, &st.a2);
    }
    st.a3 = false;
    if (!vm.exception && argc > 2) {
        st.a3 = AS3_Value_Convert2Boolean(&argv[2]);
    }
    if (!vm.exception) {
        (obj->*AS3_ThunkFunc3_Method)(st.result, st.a1, st.a2, st.a3);
    }
}
}   // namespace f4m_1423a8640

// @f4 0x1423a8950
// Scaleform::GFx::AS3::ClassTraits::fl_text::TextLineMetrics::MakeClassTraits   as3_obj_text_textlinemetrics.cpp:109
namespace f4m_1423a8960 {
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
extern const ClassInfo AS3_fl_text_TextLineMetricsCI;
extern const void* const DAT_142f04e20[];
extern const void* const DAT_142f04da0[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_text {
class TextLineMetrics
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    TextLineMetrics(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor(this, vm, ci);
        vtable = DAT_142f04e20;
    }
    static Pickable<TextLineMetrics> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_text {
class TextLineMetrics
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    TextLineMetrics(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor_2(this, vm, ci);
        vtable = DAT_142f04da0;
    }
};
}}

namespace Classes { namespace fl_text {
class TextLineMetrics;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f032a0 (TypeInfo "TextLineMetrics", package "flash.text"; its factory slot is this function)
Pickable<ClassTraits::fl_text::TextLineMetrics> ClassTraits::fl_text::TextLineMetrics::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<TextLineMetrics> ctr(new (mh) TextLineMetrics(vm, AS3_fl_text_TextLineMetricsCI));
    Pickable<InstanceTraits::fl_text::TextLineMetrics> itr(new (mh) InstanceTraits::fl_text::TextLineMetrics(vm, AS3_fl_text_TextLineMetricsCI));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_1423a8960

// @f4 0x1423a8b30
// Scaleform::GFx::AS3::ClassTraits::fl_text::TextFormatAlign::MakeClassTraits   as3_obj_text_textformatalign.cpp:68
namespace f4m_1423a8b40 {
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
extern const ClassInfo AS3_fl_text_TextFormatAlignCI;
extern const void* const DAT_142f05330[];
extern const void* const DAT_142f05390[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_text {
class TextFormatAlign
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    TextFormatAlign(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor(this, vm, ci);
        vtable = DAT_142f05330;
    }
    static Pickable<TextFormatAlign> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_text {
class TextFormatAlign;
}}

namespace Classes { namespace fl_text {
class TextFormatAlign
{
public:
    const void* const* vtable;
    char pad08[0x48];
    const char* CENTER;
    const char* JUSTIFY;
    const char* LEFT;
    const char* RIGHT;

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    TextFormatAlign(ClassTraits::fl_text::TextFormatAlign& traits)
    {
        AS3_Class_ctor(this, &traits);
        vtable = DAT_142f05390;
        CENTER = "center";
        JUSTIFY = "justify";
        LEFT = "left";
        RIGHT = "right";
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f03120 (TypeInfo "TextFormatAlign", package "flash.text"; its factory slot is this function)
Pickable<ClassTraits::fl_text::TextFormatAlign> ClassTraits::fl_text::TextFormatAlign::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<TextFormatAlign> ctr(new (mh) TextFormatAlign(vm, AS3_fl_text_TextFormatAlignCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_text::TextFormatAlign> itr(static_cast<InstanceTraits::fl_text::TextFormatAlign*>(itrMemory ? fl_Object_ctor_2(itrMemory, vm, AS3_fl_text_TextFormatAlignCI) : 0));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_text::TextFormatAlign> cl(new (mh) Classes::fl_text::TextFormatAlign(*ctr.pV));
    return ctr;
}
}   // namespace f4m_1423a8b40

// @f4 0x1423a8c40
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextFormat,16,Scaleform::GFx::AS3::Value>::Func   as3_marshalling.h:2626
namespace f4m_1423a8c50 {
extern int DAT_146592318;
extern void (*AS3_ThunkFunc0_Method_60)(void *adjusted, void *value);

void AS3_ThunkFunc0_Func_56(void *, void *, void *context, void *value) {
  const char *bytes = static_cast<const char *>(context);
  char *base = *reinterpret_cast<char *const *>(bytes + 0x10);
  AS3_ThunkFunc0_Method_60(base + DAT_146592318, value);
}
}   // namespace f4m_1423a8c50

// @f4 0x1423a8de0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField,41,long>::Func   as3_marshalling.h:2626
namespace f4m_1423a8df0 {
struct MovieVM
{
    uint8_t runtimeState[0xa8];
    bool hasException;
};

struct NativeCallTarget
{
    void* dispatchTable;
    void* method;
    uint8_t* receiver;
};

union ValuePayload
{
    int32_t integer;
    uintptr_t storage[2];
    explicit ValuePayload(int32_t value) : integer(value) {}
};

struct MovieValue
{
    uint32_t flags;
    void* traits;
    ValuePayload payload;
};

inline void SetInteger(MovieValue* result, int32_t integer)
{
    result->flags = (result->flags & ~0x1du) | 2u;
    result->payload = ValuePayload(integer);
}

struct NativeCallState
{
    MovieVM* vm;
    MovieValue* result;
    int32_t integer;
};

extern void (*AS3_ThunkFunc0_Method_61)(void* receiver, int32_t* result);
extern int32_t DAT_146591f68;

void AS3_ThunkFunc0_Func_57(const void* binding, MovieVM* vm, NativeCallTarget* target, MovieValue* result)
{
    NativeCallState state = { vm, result, 0 };
    AS3_ThunkFunc0_Method_61(target->receiver + DAT_146591f68, &state.integer);
    if (!state.vm->hasException)
        SetInteger(state.result, state.integer);
}
}   // namespace f4m_1423a8df0

// @f4 0x1423a8e50
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField,0,bool>::Func   as3_marshalling.h:2626
namespace f4m_1423a8e60 {
// Bound native method: the target object derives from two bases, so the stored member pointer carries a this adjustment.
struct NativeBaseA_1423a8e60
{
    virtual ~NativeBaseA_1423a8e60();
};

struct NativeBaseB_1423a8e60
{
    virtual ~NativeBaseB_1423a8e60();
};

struct NativeTarget_1423a8e60 : NativeBaseA_1423a8e60, NativeBaseB_1423a8e60
{
};

extern void (NativeTarget_1423a8e60::*AS3_ThunkFunc0_Method_62)(bool& result);

struct CallState_1423a8e60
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

struct CallArgs_1423a8e60
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget_1423a8e60* target;  // 0x10
};

struct ResultValue_1423a8e60
{
    bool flag;
    uint64_t extra;

    explicit ResultValue_1423a8e60(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot_1423a8e60
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue_1423a8e60 value;  // 0x10
};

// The call keeps its inputs and the returned flag together; the method writes the flag through a reference.
struct CallContext
{
    CallState_1423a8e60* state;
    ResultSlot_1423a8e60* out;
    bool result;
};

void AS3_ThunkFunc0_Func_58(void* self, CallState_1423a8e60* state, CallArgs_1423a8e60* args, ResultSlot_1423a8e60* out)
{
    CallContext context = { state, out, false };
    (args->target->*AS3_ThunkFunc0_Method_62)(context.result);
    if (!context.state->failed)
    {
        ResultSlot_1423a8e60* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue_1423a8e60(flag);
    }
}
}   // namespace f4m_1423a8e60

// @f4 0x1423a8ec0
// Scaleform::GFx::AS3::Value::Value<Scaleform::GFx::AS3::Instances::fl_text::Font>   as3_value.h:396
namespace f4m_1423a8ed0 {
struct Object;
struct Arg1;

struct Object
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
};

struct Arg1
{
	unsigned __int64 u0;
};

void AS3_Value_AssignUnsafe_2(Object*, unsigned __int64);

Object* AS3_Value_ctor(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = 0;
	apThis->u8 = 0;
	AS3_Value_AssignUnsafe_2(apThis, apArg1->u0);
	return apThis;
}
}   // namespace f4m_1423a8ed0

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

// @f4 0x1423a9030
// Scaleform::GFx::AS3::VM::ConstructBuiltinObject<Scaleform::GFx::AS3::Instances::fl_text::TextFormat>   as3_vm.h:2400
namespace f4m_1423a9040 {
void AS3_VM_constructBuiltinObject(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int, unsigned __int64);

unsigned __int64 AS3_VM_ConstructBuiltinObject(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned int auiArg4, unsigned __int64 auiArg5)
{
	AS3_VM_constructBuiltinObject(auiArg0, auiArg1, auiArg2, auiArg3, (unsigned int)auiArg4, auiArg5);
	return auiArg1;
}
}   // namespace f4m_1423a9040

// @f4 0x1423a9090
// Scaleform::GFx::AS3::Convert<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet *,Scaleform::GFx::AS3::Value>   as3_marshalling.h:1209
namespace f4m_1423a90a0 {
// The key the lookup is performed with.  src: reasoned name
extern "C" char AS3_fl_text_StyleSheetTI[];

// Fills the result block.  src: reasoned name
extern "C" void AS3_Impl_CoerceInternal(void* self, void* key, void* result, void* argument);

// Destroy the result block's payload, for the two payload kinds.  src: reasoned name
extern "C" void AS3_Value_ReleaseWeakRef(void* result);
extern "C" void AS3_Value_ReleaseInternal(void* result);

// A lookup result: a small flag word and two pointer-sized values.  src: reasoned name
struct Result {
    uint32_t m_uiFlags;   // 0x00
    uint32_t m_uiPad;     // 0x04
    uint64_t m_uValue8;   // 0x08
    uint64_t m_uValue10;  // 0x10
};

// Looks the argument up, hands its value to the caller and releases the payload
// unless it is one of the plain value kinds.  src: reasoned name
void GFx_AS3_Convert(void* self, uint64_t* out, void* argument)
{
    Result result;
    result.m_uiFlags = 0;
    result.m_uValue8 = 0;

    AS3_Impl_CoerceInternal(self, AS3_fl_text_StyleSheetTI, &result, argument);

    *out = result.m_uValue10;

    int32_t flags = (int32_t)result.m_uiFlags;
    if ((flags & 0x1F) <= 9)
        return;

    uint32_t uflags = (uint32_t)flags;
    bool kind = (uflags >> 9) & 1;
    if (kind)
        AS3_Value_ReleaseWeakRef(&result);
    else
        AS3_Value_ReleaseInternal(&result);
}
}   // namespace f4m_1423a90a0

// @f4 0x1423a90f0
// Scaleform::GFx::AS3::Convert<Scaleform::GFx::AS3::Instances::fl_text::TextFormat *,Scaleform::GFx::AS3::Value>   as3_marshalling.h:1209
namespace f4m_1423a9100 {
struct Var_1423a9100
{
    uint32_t type;      // 0x00
    uint64_t value;     // 0x08
    uint64_t result;    // 0x10

    int8_t GetType() const { return (int8_t)(type & 0x1f); }
    bool IsHeap() const { return (type >> 9) & 1; }
};

void AS3_Impl_CoerceInternal(void* a, void* table, Var_1423a9100* out, void* c);
void AS3_Value_ReleaseWeakRef(Var_1423a9100* v);
void AS3_Value_ReleaseInternal(Var_1423a9100* v);
extern char AS3_fl_text_TextFormatTI;

void GFx_AS3_Convert_2(void* a, uint64_t* dst, void* c)
{
    Var_1423a9100 v;
    v.type = 0;
    v.value = 0;
    AS3_Impl_CoerceInternal(a, &AS3_fl_text_TextFormatTI, &v, c);
    *dst = v.result;
    if ((int)(v.type & 0x1f) > 9)
    {
        if (v.IsHeap()) AS3_Value_ReleaseWeakRef(&v); else AS3_Value_ReleaseInternal(&v);
    }
}
}   // namespace f4m_1423a9100

// @f4 0x1423a9150
// Scaleform::GFx::AS3::ConvertUnsafe<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet> >   as3_marshalling.h:1201
namespace f4m_1423a9160 {
struct GCObject1423a9160;
extern void AS3_RefCountBaseGC_ReleaseInternal(GCObject1423a9160* object) throw();

// A garbage-collected object: the low 22 bits of refCount count references, the high bits are collector flags.
struct GCObject1423a9160 {
    char header[0x20];
    uint32_t refCount;

    void AddRef() { refCount = (refCount + 1) & 0x8fbfffff; }
    void Release()
    {
        if ((refCount & 0x3fffff) == 0) {
            return;
        }
        --refCount;
        AS3_RefCountBaseGC_ReleaseInternal(this);
    }
};

// Strong pointer; a set low bit marks a pointer that holds no reference.
struct GCPtr1423a9160 {
    GCObject1423a9160* object;

    GCPtr1423a9160(const GCPtr1423a9160& other) : object(other.object)
    {
        if (object) {
            object->AddRef();
        }
    }
    ~GCPtr1423a9160()
    {
        if (object && !(reinterpret_cast<uintptr_t>(object) & 1)) {
            object->Release();
        }
    }
};

struct GCHolder1423a9160;
extern void AS3_Value_AssignUnsafe_2(GCHolder1423a9160* holder, GCObject1423a9160* object) throw();

// src: reasoned name (holds a reference to the object across the call)
void GCHolder1423a9160_Set(GCHolder1423a9160* holder, const GCPtr1423a9160& value)
{
    GCPtr1423a9160 held(value);
    AS3_Value_AssignUnsafe_2(holder, held.object);
}
}   // namespace f4m_1423a9160

// @f4 0x1423a91a0
// Scaleform::GFx::AS3::ConvertUnsafe<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextFormat> >   as3_marshalling.h:1201
namespace f4m_1423a91b0 {
struct GCObject1423a91b0;
extern void AS3_RefCountBaseGC_ReleaseInternal(GCObject1423a91b0* object) throw();

// A garbage-collected object: the low 22 bits of refCount count references, the high bits are collector flags.
struct GCObject1423a91b0 {
    char header[0x20];
    uint32_t refCount;

    void AddRef() { refCount = (refCount + 1) & 0x8fbfffff; }
    void Release()
    {
        if ((refCount & 0x3fffff) == 0) {
            return;
        }
        --refCount;
        AS3_RefCountBaseGC_ReleaseInternal(this);
    }
};

// Strong pointer; a set low bit marks a pointer that holds no reference.
struct GCPtr1423a91b0 {
    GCObject1423a91b0* object;

    GCPtr1423a91b0(const GCPtr1423a91b0& other) : object(other.object)
    {
        if (object) {
            object->AddRef();
        }
    }
    ~GCPtr1423a91b0()
    {
        if (object && !(reinterpret_cast<uintptr_t>(object) & 1)) {
            object->Release();
        }
    }
};

struct GCHolder1423a91b0;
extern void AS3_Value_AssignUnsafe_2(GCHolder1423a91b0* holder, GCObject1423a91b0* object) throw();

// src: reasoned name (holds a reference to the object across the call)
void GCHolder1423a91b0_Set(GCHolder1423a91b0* holder, const GCPtr1423a91b0& value)
{
    GCPtr1423a91b0 held(value);
    AS3_Value_AssignUnsafe_2(holder, held.object);
}
}   // namespace f4m_1423a91b0

// @f4 0x1423a91f0
// Scaleform::GFx::AS3::ConvertUnsafe<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextLineMetrics> >   as3_marshalling.h:1201
namespace f4m_1423a9200 {
struct GCObject1423a9200;
extern void AS3_RefCountBaseGC_ReleaseInternal(GCObject1423a9200* object) throw();

// A garbage-collected object: the low 22 bits of refCount count references, the high bits are collector flags.
struct GCObject1423a9200 {
    char header[0x20];
    uint32_t refCount;

    void AddRef() { refCount = (refCount + 1) & 0x8fbfffff; }
    void Release()
    {
        if ((refCount & 0x3fffff) == 0) {
            return;
        }
        --refCount;
        AS3_RefCountBaseGC_ReleaseInternal(this);
    }
};

// Strong pointer; a set low bit marks a pointer that holds no reference.
struct GCPtr1423a9200 {
    GCObject1423a9200* object;

    GCPtr1423a9200(const GCPtr1423a9200& other) : object(other.object)
    {
        if (object) {
            object->AddRef();
        }
    }
    ~GCPtr1423a9200()
    {
        if (object && !(reinterpret_cast<uintptr_t>(object) & 1)) {
            object->Release();
        }
    }
};

struct GCHolder1423a9200;
extern void AS3_Value_AssignUnsafe_2(GCHolder1423a9200* holder, GCObject1423a9200* object) throw();

// src: reasoned name (holds a reference to the object across the call)
void GCHolder1423a9200_Set(GCHolder1423a9200* holder, const GCPtr1423a9200& value)
{
    GCPtr1423a9200 held(value);
    AS3_Value_AssignUnsafe_2(holder, held.object);
}
}   // namespace f4m_1423a9200

// @f4 0x1423a9310
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet,4,1,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_1423a9320 {
struct Entry {
    uint32_t flags;
    uint32_t field_04;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

const Entry* AS3_Value_GetUndefined();
void AS3_Value_AddRefInternal(const Entry* entry);
void AS3_Value_AddRefWeakRef(const Entry* entry);

// Copies the shared entry into the object, then dispatches on its flags.
Entry* AS3_Impl_GetMethodDefArg(Entry* object) {
    const Entry* source = AS3_Value_GetUndefined();
    uint64_t field_08 = source->field_08;
    uint32_t flags = source->flags;
    object->field_08 = field_08;
    uint64_t field_10 = source->field_10;
    object->flags = flags;
    object->field_10 = field_10;
    object->field_18 = source->field_18;
    if (static_cast<int>(flags & 0x1f) > 9) {
        if (static_cast<uint8_t>(flags >> 9) & 1) {
            AS3_Value_AddRefWeakRef(source);
        } else {
            AS3_Value_AddRefInternal(source);
        }
    }
    return object;
}
}   // namespace f4m_1423a9320

// @f4 0x1423a9390
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet,5,0,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_1423a93a0 {
struct Entry {
    uint32_t flags;
    uint32_t field_04;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

const Entry* AS3_Value_GetUndefined();
void AS3_Value_AddRefInternal(const Entry* entry);
void AS3_Value_AddRefWeakRef(const Entry* entry);

// Copies the shared entry into the object, then dispatches on its flags.
Entry* AS3_Impl_GetMethodDefArg_2(Entry* object) {
    const Entry* source = AS3_Value_GetUndefined();
    uint64_t field_08 = source->field_08;
    uint32_t flags = source->flags;
    object->field_08 = field_08;
    uint64_t field_10 = source->field_10;
    object->flags = flags;
    object->field_10 = field_10;
    object->field_18 = source->field_18;
    if (static_cast<int>(flags & 0x1f) > 9) {
        if (static_cast<uint8_t>(flags >> 9) & 1) {
            AS3_Value_AddRefWeakRef(source);
        } else {
            AS3_Value_AddRefInternal(source);
        }
    }
    return object;
}
}   // namespace f4m_1423a93a0

// @f4 0x1423a9810
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextFormat,3,0,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_1423a9820 {
struct Entry {
    uint32_t flags;
    uint32_t field_04;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

const Entry* AS3_Value_GetUndefined();
void AS3_Value_AddRefInternal(const Entry* entry);
void AS3_Value_AddRefWeakRef(const Entry* entry);

// Copies the shared entry into the object, then dispatches on its flags.
Entry* AS3_Impl_GetMethodDefArg_3(Entry* object) {
    const Entry* source = AS3_Value_GetUndefined();
    uint64_t field_08 = source->field_08;
    uint32_t flags = source->flags;
    object->field_08 = field_08;
    uint64_t field_10 = source->field_10;
    object->flags = flags;
    object->field_10 = field_10;
    object->field_18 = source->field_18;
    if (static_cast<int>(flags & 0x1f) > 9) {
        if (static_cast<uint8_t>(flags >> 9) & 1) {
            AS3_Value_AddRefWeakRef(source);
        } else {
            AS3_Value_AddRefInternal(source);
        }
    }
    return object;
}
}   // namespace f4m_1423a9820

// @f4 0x1423a9870
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextFormat,5,0,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_1423a9880 {
struct Entry {
    uint32_t flags;
    uint32_t field_04;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

const Entry* AS3_Value_GetUndefined();
void AS3_Value_AddRefInternal(const Entry* entry);
void AS3_Value_AddRefWeakRef(const Entry* entry);

// Copies the shared entry into the object, then dispatches on its flags.
Entry* AS3_Impl_GetMethodDefArg_4(Entry* object) {
    const Entry* source = AS3_Value_GetUndefined();
    uint64_t field_08 = source->field_08;
    uint32_t flags = source->flags;
    object->field_08 = field_08;
    uint64_t field_10 = source->field_10;
    object->flags = flags;
    object->field_10 = field_10;
    object->field_18 = source->field_18;
    if (static_cast<int>(flags & 0x1f) > 9) {
        if (static_cast<uint8_t>(flags >> 9) & 1) {
            AS3_Value_AddRefWeakRef(source);
        } else {
            AS3_Value_AddRefInternal(source);
        }
    }
    return object;
}
}   // namespace f4m_1423a9880

// @f4 0x1423a98d0
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextFormat,7,0,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_1423a98e0 {
struct Entry {
    uint32_t flags;
    uint32_t field_04;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

const Entry* AS3_Value_GetUndefined();
void AS3_Value_AddRefInternal(const Entry* entry);
void AS3_Value_AddRefWeakRef(const Entry* entry);

// Copies the shared entry into the object, then dispatches on its flags.
Entry* AS3_Impl_GetMethodDefArg_5(Entry* object) {
    const Entry* source = AS3_Value_GetUndefined();
    uint64_t field_08 = source->field_08;
    uint32_t flags = source->flags;
    object->field_08 = field_08;
    uint64_t field_10 = source->field_10;
    object->flags = flags;
    object->field_10 = field_10;
    object->field_18 = source->field_18;
    if (static_cast<int>(flags & 0x1f) > 9) {
        if (static_cast<uint8_t>(flags >> 9) & 1) {
            AS3_Value_AddRefWeakRef(source);
        } else {
            AS3_Value_AddRefInternal(source);
        }
    }
    return object;
}
}   // namespace f4m_1423a98e0

// @f4 0x1423a9930
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextFormat,9,0,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_1423a9940 {
struct Entry {
    uint32_t flags;
    uint32_t field_04;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

const Entry* AS3_Value_GetUndefined();
void AS3_Value_AddRefInternal(const Entry* entry);
void AS3_Value_AddRefWeakRef(const Entry* entry);

// Copies the shared entry into the object, then dispatches on its flags.
Entry* AS3_Impl_GetMethodDefArg_6(Entry* object) {
    const Entry* source = AS3_Value_GetUndefined();
    uint64_t field_08 = source->field_08;
    uint32_t flags = source->flags;
    object->field_08 = field_08;
    uint64_t field_10 = source->field_10;
    object->flags = flags;
    object->field_10 = field_10;
    object->field_18 = source->field_18;
    if (static_cast<int>(flags & 0x1f) > 9) {
        if (static_cast<uint8_t>(flags >> 9) & 1) {
            AS3_Value_AddRefWeakRef(source);
        } else {
            AS3_Value_AddRefInternal(source);
        }
    }
    return object;
}
}   // namespace f4m_1423a9940

// @f4 0x1423a9990
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextFormat,17,0,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_1423a99a0 {
struct Entry {
    uint32_t flags;
    uint32_t field_04;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

const Entry* AS3_Value_GetUndefined();
void AS3_Value_AddRefInternal(const Entry* entry);
void AS3_Value_AddRefWeakRef(const Entry* entry);

// Copies the shared entry into the object, then dispatches on its flags.
Entry* AS3_Impl_GetMethodDefArg_7(Entry* object) {
    const Entry* source = AS3_Value_GetUndefined();
    uint64_t field_08 = source->field_08;
    uint32_t flags = source->flags;
    object->field_08 = field_08;
    uint64_t field_10 = source->field_10;
    object->flags = flags;
    object->field_10 = field_10;
    object->field_18 = source->field_18;
    if (static_cast<int>(flags & 0x1f) > 9) {
        if (static_cast<uint8_t>(flags >> 9) & 1) {
            AS3_Value_AddRefWeakRef(source);
        } else {
            AS3_Value_AddRefInternal(source);
        }
    }
    return object;
}
}   // namespace f4m_1423a99a0

// @f4 0x1423a99f0
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextFormat,19,0,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_1423a9a00 {
struct Value_FUN_1423a9a00
{
    uint32_t type;      // 0x00
    uint32_t pad;
    uint64_t a;         // 0x08
    uint64_t b;         // 0x10
    uint64_t c;         // 0x18

    Value_FUN_1423a9a00* AS3_Impl_GetMethodDefArg_8();
};

Value_FUN_1423a9a00* AS3_Value_GetUndefined(Value_FUN_1423a9a00* self);
void AS3_Value_AddRefInternal(Value_FUN_1423a9a00* v);
void AS3_Value_AddRefWeakRef(Value_FUN_1423a9a00* v);

static char TypeOf(uint32_t t) { return t & 0x1f; }
Value_FUN_1423a9a00* Value_FUN_1423a9a00::AS3_Impl_GetMethodDefArg_8()
{
    Value_FUN_1423a9a00* src = AS3_Value_GetUndefined(this);
    uint64_t av = src->a;
    uint32_t t = src->type;
    a = av;
    uint64_t bv = src->b;
    type = t;
    b = bv;
    c = src->c;
    unsigned k = t & 0x1f;
    if ((int)k > 9)
    {
        bool owned = (t >> 9) & 1;
        if (owned)
            AS3_Value_AddRefWeakRef(src);
        else
            AS3_Value_AddRefInternal(src);
    }
    return this;
}
}   // namespace f4m_1423a9a00

// @f4 0x1423a9a50
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextFormat,21,0,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_1423a9a60 {
struct Entry {
    uint32_t flags;
    uint32_t field_04;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

const Entry* AS3_Value_GetUndefined();
void AS3_Value_AddRefInternal(const Entry* entry);
void AS3_Value_AddRefWeakRef(const Entry* entry);

// Copies the shared entry into the object, then dispatches on its flags.
Entry* AS3_Impl_GetMethodDefArg_9(Entry* object) {
    const Entry* source = AS3_Value_GetUndefined();
    uint64_t field_08 = source->field_08;
    uint32_t flags = source->flags;
    object->field_08 = field_08;
    uint64_t field_10 = source->field_10;
    object->flags = flags;
    object->field_10 = field_10;
    object->field_18 = source->field_18;
    if (static_cast<int>(flags & 0x1f) > 9) {
        if (static_cast<uint8_t>(flags >> 9) & 1) {
            AS3_Value_AddRefWeakRef(source);
        } else {
            AS3_Value_AddRefInternal(source);
        }
    }
    return object;
}
}   // namespace f4m_1423a9a60

// @f4 0x1423a9ab0
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextFormat,23,0,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_1423a9ac0 {
struct Entry {
    uint32_t flags;
    uint32_t field_04;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

const Entry* AS3_Value_GetUndefined();
void AS3_Value_AddRefInternal(const Entry* entry);
void AS3_Value_AddRefWeakRef(const Entry* entry);

// Copies the shared entry into the object, then dispatches on its flags.
Entry* AS3_Impl_GetMethodDefArg_10(Entry* object) {
    const Entry* source = AS3_Value_GetUndefined();
    uint64_t field_08 = source->field_08;
    uint32_t flags = source->flags;
    object->field_08 = field_08;
    uint64_t field_10 = source->field_10;
    object->flags = flags;
    object->field_10 = field_10;
    object->field_18 = source->field_18;
    if (static_cast<int>(flags & 0x1f) > 9) {
        if (static_cast<uint8_t>(flags >> 9) & 1) {
            AS3_Value_AddRefWeakRef(source);
        } else {
            AS3_Value_AddRefInternal(source);
        }
    }
    return object;
}
}   // namespace f4m_1423a9ac0

// @f4 0x1423a9b10
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextFormat,25,0,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_1423a9b20 {
struct Entry {
    uint32_t flags;
    uint32_t field_04;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

const Entry* AS3_Value_GetUndefined();
void AS3_Value_AddRefInternal(const Entry* entry);
void AS3_Value_AddRefWeakRef(const Entry* entry);

// Copies the shared entry into the object, then dispatches on its flags.
Entry* AS3_Impl_GetMethodDefArg_11(Entry* object) {
    const Entry* source = AS3_Value_GetUndefined();
    uint64_t field_08 = source->field_08;
    uint32_t flags = source->flags;
    object->field_08 = field_08;
    uint64_t field_10 = source->field_10;
    object->flags = flags;
    object->field_10 = field_10;
    object->field_18 = source->field_18;
    if (static_cast<int>(flags & 0x1f) > 9) {
        if (static_cast<uint8_t>(flags >> 9) & 1) {
            AS3_Value_AddRefWeakRef(source);
        } else {
            AS3_Value_AddRefInternal(source);
        }
    }
    return object;
}
}   // namespace f4m_1423a9b20

// @f4 0x1423a9b70
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextFormat,27,0,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_1423a9b80 {
struct Entry {
    uint32_t flags;
    uint32_t field_04;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

const Entry* AS3_Value_GetUndefined();
void AS3_Value_AddRefInternal(const Entry* entry);
void AS3_Value_AddRefWeakRef(const Entry* entry);

// Copies the shared entry into the object, then dispatches on its flags.
Entry* AS3_Impl_GetMethodDefArg_12(Entry* object) {
    const Entry* source = AS3_Value_GetUndefined();
    uint64_t field_08 = source->field_08;
    uint32_t flags = source->flags;
    object->field_08 = field_08;
    uint64_t field_10 = source->field_10;
    object->flags = flags;
    object->field_10 = field_10;
    object->field_18 = source->field_18;
    if (static_cast<int>(flags & 0x1f) > 9) {
        if (static_cast<uint8_t>(flags >> 9) & 1) {
            AS3_Value_AddRefWeakRef(source);
        } else {
            AS3_Value_AddRefInternal(source);
        }
    }
    return object;
}
}   // namespace f4m_1423a9b80

// @f4 0x1423a9c00
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextFormat,33,0,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_1423a9c10 {
struct Entry {
    uint32_t flags;
    uint32_t field_04;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

const Entry* AS3_Value_GetUndefined();
void AS3_Value_AddRefInternal(const Entry* entry);
void AS3_Value_AddRefWeakRef(const Entry* entry);

// Copies the shared entry into the object, then dispatches on its flags.
Entry* AS3_Impl_GetMethodDefArg_13(Entry* object) {
    const Entry* source = AS3_Value_GetUndefined();
    uint64_t field_08 = source->field_08;
    uint32_t flags = source->flags;
    object->field_08 = field_08;
    uint64_t field_10 = source->field_10;
    object->flags = flags;
    object->field_10 = field_10;
    object->field_18 = source->field_18;
    if (static_cast<int>(flags & 0x1f) > 9) {
        if (static_cast<uint8_t>(flags >> 9) & 1) {
            AS3_Value_AddRefWeakRef(source);
        } else {
            AS3_Value_AddRefInternal(source);
        }
    }
    return object;
}
}   // namespace f4m_1423a9c10

// @f4 0x1423a9ca0
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextFormat,13,0,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_1423a9cb0 {
struct Entry {
    uint32_t flags;
    uint32_t field_04;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

const Entry* AS3_Value_GetUndefined();
void AS3_Value_AddRefInternal(const Entry* entry);
void AS3_Value_AddRefWeakRef(const Entry* entry);

// Copies the shared entry into the object, then dispatches on its flags.
Entry* AS3_Impl_GetMethodDefArg_14(Entry* object) {
    const Entry* source = AS3_Value_GetUndefined();
    uint64_t field_08 = source->field_08;
    uint32_t flags = source->flags;
    object->field_08 = field_08;
    uint64_t field_10 = source->field_10;
    object->flags = flags;
    object->field_10 = field_10;
    object->field_18 = source->field_18;
    if (static_cast<int>(flags & 0x1f) > 9) {
        if (static_cast<uint8_t>(flags >> 9) & 1) {
            AS3_Value_AddRefWeakRef(source);
        } else {
            AS3_Value_AddRefInternal(source);
        }
    }
    return object;
}
}   // namespace f4m_1423a9cb0

// @f4 0x1423a9d00
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_text::TextFormat,15,0,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_1423a9d10 {
struct Entry {
    uint32_t flags;
    uint32_t field_04;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

const Entry* AS3_Value_GetUndefined();
void AS3_Value_AddRefInternal(const Entry* entry);
void AS3_Value_AddRefWeakRef(const Entry* entry);

// Copies the shared entry into the object, then dispatches on its flags.
Entry* AS3_Impl_GetMethodDefArg_15(Entry* object) {
    const Entry* source = AS3_Value_GetUndefined();
    uint64_t field_08 = source->field_08;
    uint32_t flags = source->flags;
    object->field_08 = field_08;
    uint64_t field_10 = source->field_10;
    object->flags = flags;
    object->field_10 = field_10;
    object->field_18 = source->field_18;
    if (static_cast<int>(flags & 0x1f) > 9) {
        if (static_cast<uint8_t>(flags >> 9) & 1) {
            AS3_Value_AddRefWeakRef(source);
        } else {
            AS3_Value_AddRefInternal(source);
        }
    }
    return object;
}
}   // namespace f4m_1423a9d10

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

// @f4 0x1423a9f10
// Scaleform::GFx::AS3::ReadArg<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet *>   as3_marshalling.h:2617
namespace f4m_1423a9f20 {
struct Result {
    uint32_t flags;    // +0x00
    uint32_t pad_04;
    void* field_08;    // +0x08
    void* field_10;    // +0x10
}; // sizeof 0x18

extern void AS3_Impl_CoerceInternal(void* a, void* descriptor, Result* out, uint64_t key);
extern void AS3_Value_ReleaseWeakRef(Result* r);
extern void AS3_Value_ReleaseInternal(Result* r);
extern char AS3_fl_text_StyleSheetTI;

void GFx_AS3_ReadArg(void* a, uint32_t b, void** c, uint32_t d, uint64_t e)
{
    if (d <= b)
        return;

    Result result;
    result.flags = 0;
    result.field_08 = 0;
    AS3_Impl_CoerceInternal(a, &AS3_fl_text_StyleSheetTI, &result, e + ((uint64_t)b << 5));

    *c = result.field_10;

    uint32_t flags = result.flags;
    int kind = flags & 0x1f;
    if (kind > 9) {
        if (((uint8_t)(flags >> 9) & 1) != 0)
            AS3_Value_ReleaseWeakRef(&result);
        else
            AS3_Value_ReleaseInternal(&result);
    }
}
}   // namespace f4m_1423a9f20

// @f4 0x1423a9f80
// Scaleform::GFx::AS3::ReadArg<Scaleform::GFx::AS3::Instances::fl_text::TextFormat *>   as3_marshalling.h:2617
namespace f4m_1423a9f90 {

struct Result {
    uint32_t flags;    // +0x00
    uint32_t pad_04;
    void* field_08;    // +0x08
    void* field_10;    // +0x10
}; // sizeof 0x18

extern void AS3_Impl_CoerceInternal(void* a, void* descriptor, Result* out, uint64_t key);
extern void AS3_Value_ReleaseWeakRef(Result* r);
extern void AS3_Value_ReleaseInternal(Result* r);
extern char AS3_fl_text_TextFormatTI;

void GFx_AS3_ReadArg_2(void* a, uint32_t b, void** c, uint32_t d, uint64_t e)
{
    if (d <= b)
        return;

    Result result;
    result.flags = 0;
    result.field_08 = 0;
    AS3_Impl_CoerceInternal(a, &AS3_fl_text_TextFormatTI, &result, e + ((uint64_t)b << 5));

    *c = result.field_10;

    uint32_t flags = result.flags;
    int kind = flags & 0x1f;
    if (kind > 9) {
        if (((uint8_t)(flags >> 9) & 1) != 0)
            AS3_Value_ReleaseWeakRef(&result);
        else
            AS3_Value_ReleaseInternal(&result);
    }
}
}   // namespace f4m_1423a9f90

// @f4 0x1423aa0a0
// Scaleform::GFx::AS3::Impl::Coerce<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Instances::fl_text::StyleSheet *>::Coerce<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Instances::fl_text::StyleShe   as3_marshalling.h:999
namespace f4m_1423aa0b0 {
// Reads a named weak-handle variant member into an output slot; the temporary variant releases its value on scope exit.

struct Variant;
void AS3_Value_ReleaseWeakRef(Variant* v) throw();
void AS3_Value_ReleaseInternal(Variant* v) throw();

struct Variant
{
    unsigned int type;
    unsigned __int64 data;
    unsigned __int64 aux;

    Variant() : type(0), data(0) {}
    ~Variant()
    {
        const unsigned int flags = type;
        if ((int)(flags & 0x1F) > 9)
        {
            if ((char)(flags >> 9) & 1)
                AS3_Value_ReleaseWeakRef(this);
            else
                AS3_Value_ReleaseInternal(this);
        }
    }
};

extern const char AS3_fl_text_StyleSheetTI[];
void AS3_Impl_CoerceInternal(void* source, const char* name, Variant* out) throw();

void* Impl_Coerce_ctor(void* self, void* source, unsigned __int64* out)
{
    Variant value;
    AS3_Impl_CoerceInternal(source, AS3_fl_text_StyleSheetTI, &value);
    *out = value.aux;
    return self;
}
}   // namespace f4m_1423aa0b0

// @f4 0x1423aa120
// Scaleform::GFx::AS3::Impl::Coerce<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Instances::fl_text::TextFormat *>::Coerce<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Instances::fl_text::TextForm   as3_marshalling.h:999
namespace f4m_1423aa130 {
// Reads a named weak-handle variant member into an output slot; the temporary variant releases its value on scope exit.

struct Variant_1423aa130;
void AS3_Value_ReleaseWeakRef(Variant_1423aa130* v) throw();
void AS3_Value_ReleaseInternal(Variant_1423aa130* v) throw();

struct Variant_1423aa130
{
    unsigned int type;
    unsigned __int64 data;
    unsigned __int64 aux;

    Variant_1423aa130() : type(0), data(0) {}
    ~Variant_1423aa130()
    {
        const unsigned int flags = type;
        if ((int)(flags & 0x1F) > 9)
        {
            if ((char)(flags >> 9) & 1)
                AS3_Value_ReleaseWeakRef(this);
            else
                AS3_Value_ReleaseInternal(this);
        }
    }
};

extern const char AS3_fl_text_TextFormatTI[];
void AS3_Impl_CoerceInternal(void* source, const char* name, Variant_1423aa130* out) throw();

void* Impl_Coerce_ctor_2(void* self, void* source, unsigned __int64* out)
{
    Variant_1423aa130 value;
    AS3_Impl_CoerceInternal(source, AS3_fl_text_TextFormatTI, &value);
    *out = value.aux;
    return self;
}
}   // namespace f4m_1423aa130

// @f4 0x1423aa200
// Scaleform::GFx::AS3::Impl::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet>,Scaleform::GFx::AS3::Value>::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<Scaleform::   as3_marshalling.h:683
namespace f4m_1423aa210 {
// Forwards a tagged handle to a setter, then releases the by-value handle.

struct HandleEntry
{
    void* vtable;
    void* owner;
    void* data;
    unsigned long long flags;
    unsigned int refCount;
};

void AS3_Value_AssignUnsafe_2(void* target, HandleEntry* entry) throw();
void AS3_RefCountBaseGC_ReleaseInternal(HandleEntry* entry);

struct TaggedHandle
{
    HandleEntry* entry;

    TaggedHandle(const TaggedHandle& other) : entry(other.entry) {}

    ~TaggedHandle()
    {
        HandleEntry* current = entry;
        if (current) {
            if ((unsigned long long)current & 1) {
                entry = (HandleEntry*)((char*)current - 1);
            } else {
                unsigned int count = current->refCount;
                if (count & 0x3FFFFF) {
                    current->refCount = count - 1;
                    AS3_RefCountBaseGC_ReleaseInternal(current);
                }
            }
        }
    }
};

struct HandleSink
{
    HandleSink* Impl_ConvertUnsafe_ctor(void* target, TaggedHandle handle);
};

HandleSink* HandleSink::Impl_ConvertUnsafe_ctor(void* target, TaggedHandle handle)
{
    AS3_Value_AssignUnsafe_2(target, handle.entry);
    return this;
}
}   // namespace f4m_1423aa210

// @f4 0x1423aa270
// Scaleform::GFx::AS3::Impl::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextFormat>,Scaleform::GFx::AS3::Value>::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<Scaleform::   as3_marshalling.h:683
namespace f4m_1423aa280 {
struct GcObject
{
    void* dispatch;
    uintptr_t collectorAndFlags;
    GcObject* next;
    GcObject* previous;
    uint32_t referenceState;
};

void AS3_RefCountBaseGC_ReleaseInternal(GcObject* object);

struct ObjectReference
{
    uintptr_t taggedObject;

    void Release()
    {
        if (taggedObject)
        {
            if (taggedObject & 1)
            {
                taggedObject -= 1;
            }
            else
            {
                GcObject* object = reinterpret_cast<GcObject*>(taggedObject);
                uint32_t state = object->referenceState;
                if (state & 0x3fffff)
                {
                    object->referenceState = state - 1;
                    AS3_RefCountBaseGC_ReleaseInternal(object);
                }
            }
        }
    }
};

struct ScriptValue;
struct NativeCall;
void AS3_Value_AssignUnsafe_2(ScriptValue* result, ObjectReference object);

NativeCall* Impl_ConvertUnsafe_ctor_2(NativeCall* call, ScriptValue* result, ObjectReference* object)
{
    AS3_Value_AssignUnsafe_2(result, *object);
    object->Release();
    return call;
}
}   // namespace f4m_1423aa280

// @f4 0x1423aa2e0
// Scaleform::GFx::AS3::Impl::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextLineMetrics>,Scaleform::GFx::AS3::Value>::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<Scalef   as3_marshalling.h:683
namespace f4m_1423aa2f0 {
// Forwards a tagged handle to a setter, then releases the by-value handle.

struct HandleEntry_1423aa2f0
{
    void* vtable;
    void* owner;
    void* data;
    unsigned long long flags;
    unsigned int refCount;
};

void AS3_Value_AssignUnsafe_2(void* target, HandleEntry_1423aa2f0* entry) throw();
void AS3_RefCountBaseGC_ReleaseInternal(HandleEntry_1423aa2f0* entry);

struct TaggedHandle_1423aa2f0
{
    HandleEntry_1423aa2f0* entry;

    TaggedHandle_1423aa2f0(const TaggedHandle_1423aa2f0& other) : entry(other.entry) {}

    ~TaggedHandle_1423aa2f0()
    {
        HandleEntry_1423aa2f0* current = entry;
        if (current) {
            if ((unsigned long long)current & 1) {
                entry = (HandleEntry_1423aa2f0*)((char*)current - 1);
            } else {
                unsigned int count = current->refCount;
                if (count & 0x3FFFFF) {
                    current->refCount = count - 1;
                    AS3_RefCountBaseGC_ReleaseInternal(current);
                }
            }
        }
    }
};

struct HandleSink_1423aa2f0
{
    HandleSink_1423aa2f0* Impl_ConvertUnsafe_ctor_3(void* target, TaggedHandle_1423aa2f0 handle);
};

HandleSink_1423aa2f0* HandleSink_1423aa2f0::Impl_ConvertUnsafe_ctor_3(void* target, TaggedHandle_1423aa2f0 handle)
{
    AS3_Value_AssignUnsafe_2(target, handle.entry);
    return this;
}
}   // namespace f4m_1423aa2f0

// @f4 0x1423aa670
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Class *>::UnboxArgV1<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Class *>   as3_marshalling.h:2268
namespace f4m_1423aa680 {
// Generic stand-in layouts: a three-word record and a small result filled by a callee.
struct Record {
    uint64_t first;
    uint64_t second;
    uint64_t third;
};

struct Result {
    int flags;
    uint32_t field_0x04;
    uint64_t key;
    uint64_t value;
};

extern char AS3_fl_ClassTI;
void AS3_Impl_CoerceInternal(uint64_t first, void* table, Result* result, uint64_t extra);
void AS3_Value_ReleaseInternal(Result* result);
void AS3_Value_ReleaseWeakRef(Result* result);

// Fills the record from its arguments; when the flag is set, asks a callee for a result and
// reports it through the second callee when its low flag bits are high.
Record* AS3_UnboxArgV1_ctor(Record* self, uint64_t first, uint64_t second, int flag, uint64_t extra, uint64_t* source) {
    self->first = first;
    self->second = second;
    self->third = *source;
    if (flag != 0) {
        Result result;
        result.flags = 0;
        result.key = 0;
        AS3_Impl_CoerceInternal(first, &AS3_fl_ClassTI, &result, extra);
        self->third = result.value;
        if ((result.flags & 0x1f) > 9) {
            const bool reported = ((static_cast<uint32_t>(result.flags) >> 9) & 1) != 0;
            if (reported) {
                AS3_Value_ReleaseWeakRef(&result);
            } else {
                AS3_Value_ReleaseInternal(&result);
            }
        }
    }
    return self;
}
}   // namespace f4m_1423aa680

// @f4 0x1423aa700
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_text::StyleSheet *>::UnboxArgV1<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::f   as3_marshalling.h:2268
namespace f4m_1423aa710 {
// Generic stand-in layouts: a three-word record and a small result filled by a callee.
struct Record {
    uint64_t first;
    uint64_t second;
    uint64_t third;
};

struct Result {
    int flags;
    uint32_t field_0x04;
    uint64_t key;
    uint64_t value;
};

extern char AS3_fl_text_StyleSheetTI;
void AS3_Impl_CoerceInternal(uint64_t first, void* table, Result* result, uint64_t extra);
void AS3_Value_ReleaseInternal(Result* result);
void AS3_Value_ReleaseWeakRef(Result* result);

// Fills the record from its arguments; when the flag is set, asks a callee for a result and
// reports it through the second callee when its low flag bits are high.
Record* AS3_UnboxArgV1_ctor_2(Record* self, uint64_t first, uint64_t second, int flag, uint64_t extra, uint64_t* source) {
    self->first = first;
    self->second = second;
    self->third = *source;
    if (flag != 0) {
        Result result;
        result.flags = 0;
        result.key = 0;
        AS3_Impl_CoerceInternal(first, &AS3_fl_text_StyleSheetTI, &result, extra);
        self->third = result.value;
        if ((result.flags & 0x1f) > 9) {
            const bool reported = ((static_cast<uint32_t>(result.flags) >> 9) & 1) != 0;
            if (reported) {
                AS3_Value_ReleaseWeakRef(&result);
            } else {
                AS3_Value_ReleaseInternal(&result);
            }
        }
    }
    return self;
}
}   // namespace f4m_1423aa710

// @f4 0x1423aa790
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_text::TextFormat *>::UnboxArgV1<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::f   as3_marshalling.h:2268
namespace f4m_1423aa7a0 {
// Generic stand-in layouts: a three-word record and a small result filled by a callee.
struct Record {
    uint64_t first;
    uint64_t second;
    uint64_t third;
};

struct Result {
    int flags;
    uint32_t field_0x04;
    uint64_t key;
    uint64_t value;
};

extern char AS3_fl_text_TextFormatTI;
void AS3_Impl_CoerceInternal(uint64_t first, void* table, Result* result, uint64_t extra);
void AS3_Value_ReleaseInternal(Result* result);
void AS3_Value_ReleaseWeakRef(Result* result);

// Fills the record from its arguments; when the flag is set, asks a callee for a result and
// reports it through the second callee when its low flag bits are high.
Record* AS3_UnboxArgV1_ctor_3(Record* self, uint64_t first, uint64_t second, int flag, uint64_t extra, uint64_t* source) {
    self->first = first;
    self->second = second;
    self->third = *source;
    if (flag != 0) {
        Result result;
        result.flags = 0;
        result.key = 0;
        AS3_Impl_CoerceInternal(first, &AS3_fl_text_TextFormatTI, &result, extra);
        self->third = result.value;
        if ((result.flags & 0x1f) > 9) {
            const bool reported = ((static_cast<uint32_t>(result.flags) >> 9) & 1) != 0;
            if (reported) {
                AS3_Value_ReleaseWeakRef(&result);
            } else {
                AS3_Value_ReleaseInternal(&result);
            }
        }
    }
    return self;
}
}   // namespace f4m_1423aa7a0

// @f4 0x1423aa820
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array>,bool>::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array>,bool>   as3_marshalling.h:2268
namespace f4m_1423aa830 {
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
    Value() : flags(0), bonus(0) {}  // src: reasoned (undefined: kind 0)

    ~Value()
    {
        if (IsRefCounted()) {
            Release();
        }
    }

    bool IsRefCounted() const { return static_cast<KindType>(flags & kKindMask) > kThunkClosure; }
    bool IsWeakRef() const { return (flags & kWeakRef) != 0; }

    void Release()
    {
        if (IsWeakRef()) {
            AS3_Value_ReleaseWeakRef();
        } else {
            AS3_Value_ReleaseInternal();
        }
    }

    // Scaleform::GFx::AS3::Value::ReleaseWeakRef  // src: modding community (Buffout 4 PDB)
    void AS3_Value_ReleaseWeakRef();
    // Scaleform::GFx::AS3::Value::ReleaseInternal  // src: modding community (Buffout 4 PDB)
    void AS3_Value_ReleaseInternal();
    // Scaleform::GFx::AS3::Value::Convert2Boolean  // src: modding community (Buffout 4 PDB)
    bool AS3_Value_Convert2Boolean() const;

    void* GetObject() const { return value.VObj; }

    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kWeakRef = 0x200 };
    // src: reasoned (9 is the last kind without a counted object)
    enum KindType { kThunkClosure = 9 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    uint32_t flags;  // src: reasoned (the value is at +0x10)
    void* bonus;
    VU value;
};

// The ActionScript 3 virtual machine.  src: RTTI
class VM {
public:
    bool IsException() const { return exceptionPending; }

    uint8_t pad000[0xA8];
    bool exceptionPending;  // src: reasoned (tested before the call)
};

// The type of an ActionScript 3 class.  src: modding community (Buffout 4 PDB)
class TypeInfo;

namespace Impl {
// Scaleform::GFx::AS3::Impl::CoerceInternal  // src: modding community (Buffout 4 PDB)
void AS3_Impl_CoerceInternal(VM& vm, TypeInfo& type, Value& result, Value& value);
}

namespace Instances {
namespace fl {
class Array;
}
}

// A counted pointer to a script object.  src: modding community (Buffout 4 PDB)
template <class T>
class SPtr {
public:
    SPtr() : pObject(0) {}

    T* pObject;
};

// The default values of a method's arguments.  src: modding community (Buffout 4 PDB)
template <class A0>
struct DefArgs1 {
    A0 a0;
};

template <class A0, class A1>
struct DefArgs2 : DefArgs1<A0> {
    A1 a1;
};

template <class A0, class A1, class A2>
struct DefArgs3 : DefArgs2<A0, A1> {
    A2 a2;
};

// A bool argument: Value::Convert2Boolean.  src: modding community (Buffout 4 PDB)
inline void Unbox(VM& vm, Value& value, bool& out)
{
    out = value.AS3_Value_Convert2Boolean();
}

// The script result of a native method and the native value it is set from.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result), r() {}

    VM& vm;
    Value& result;
    R r;
};

// A method that sets the script result itself.  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV0<Value> {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result) {}

    VM& vm;
    Value& result;
};

// The arguments of a one-argument method: argv[0] when there is one, else the default.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 : UnboxArgV0<R> {
    UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs1<A0>& defaults)
        : UnboxArgV0<R>(vm, result), a0(defaults.a0)
    {
        if (argc > 0) {
            Unbox(vm, argv[0], a0);
        }
    }

    A0 a0;
};

// The arguments of a two-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1>
struct UnboxArgV2 : UnboxArgV1<R, A0> {
    UnboxArgV2(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs2<A0, A1>& defaults)
        : UnboxArgV1<R, A0>(vm, result, argc, argv, defaults), a1(defaults.a1)
    {
        if (!vm.IsException() && argc > 1) {
            Unbox(vm, argv[1], a1);
        }
    }

    A1 a1;
};

// The arguments of a three-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1, class A2>
struct UnboxArgV3 : UnboxArgV2<R, A0, A1> {
    UnboxArgV3(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs3<A0, A1, A2>& defaults)
        : UnboxArgV2<R, A0, A1>(vm, result, argc, argv, defaults), a2(defaults.a2)
    {
        if (!vm.IsException() && argc > 2) {
            Unbox(vm, argv[2], a2);
        }
    }

    A2 a2;
};

// The holder's constructor.  src: modding community (Buffout 4 PDB)
template UnboxArgV1<SPtr<Instances::fl::Array>, bool>::UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs1<bool>& defaults);

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1423aa830

// @f4 0x1423aa860
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle>,long>::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Recta   as3_marshalling.h:2268
namespace f4m_1423aa870 {
// An empty object passed by value to pick the registration's behaviour.
struct RegistrationTag {
    RegistrationTag() {}
    RegistrationTag(const RegistrationTag&) {}
};

// Where values are registered.
struct Registry {
    void AS3_Value_Convert2Int32(RegistrationTag tag, uint32_t& value);
};

// Two pointers and a value, optionally registered with a registry when built.
struct Binding {
    Binding(void* owner, void* context, uint32_t registerIt, Registry* registry, const uint32_t& value);

    void* owner;
    void* context;
    void* unk10;
    uint32_t value;
};

Binding::Binding(void* owner, void* context, uint32_t registerIt, Registry* registry, const uint32_t& value)
    : owner(owner), context(context), unk10(0), value(value)
{
    if (registerIt) {
        registry->AS3_Value_Convert2Int32(RegistrationTag(), this->value);
    }
}
}   // namespace f4m_1423aa870

// @f4 0x1423aa8e0
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextFormat>,long>::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::Text   as3_marshalling.h:2268
namespace f4m_1423aa8f0 {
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
    Value() : flags(0), bonus(0) {}  // src: reasoned (undefined: kind 0)

    ~Value()
    {
        if (IsRefCounted()) {
            Release();
        }
    }

    bool IsRefCounted() const { return static_cast<KindType>(flags & kKindMask) > kThunkClosure; }
    bool IsWeakRef() const { return (flags & kWeakRef) != 0; }

    void Release()
    {
        if (IsWeakRef()) {
            AS3_Value_ReleaseWeakRef();
        } else {
            AS3_Value_ReleaseInternal();
        }
    }

    // Scaleform::GFx::AS3::Value::ReleaseWeakRef  // src: modding community (Buffout 4 PDB)
    void AS3_Value_ReleaseWeakRef();
    // Scaleform::GFx::AS3::Value::ReleaseInternal  // src: modding community (Buffout 4 PDB)
    void AS3_Value_ReleaseInternal();
    // Scaleform::GFx::AS3::Value::Convert2Int32  // src: modding community (Buffout 4 PDB)
    CheckResult AS3_Value_Convert2Int32(long& result) const;

    void* GetObject() const { return value.VObj; }

    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kWeakRef = 0x200 };
    // src: reasoned (9 is the last kind without a counted object)
    enum KindType { kThunkClosure = 9 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    uint32_t flags;  // src: reasoned (the value is at +0x10)
    void* bonus;
    VU value;
};

// The ActionScript 3 virtual machine.  src: RTTI
class VM {
public:
    bool IsException() const { return exceptionPending; }

    uint8_t pad000[0xA8];
    bool exceptionPending;  // src: reasoned (tested before the call)
};

// The type of an ActionScript 3 class.  src: modding community (Buffout 4 PDB)
class TypeInfo;

namespace Impl {
// Scaleform::GFx::AS3::Impl::CoerceInternal  // src: modding community (Buffout 4 PDB)
void AS3_Impl_CoerceInternal(VM& vm, TypeInfo& type, Value& result, Value& value);
}

namespace Instances {
namespace fl_text {
class TextFormat;
}
}

// A counted pointer to a script object.  src: modding community (Buffout 4 PDB)
template <class T>
class SPtr {
public:
    SPtr() : pObject(0) {}

    T* pObject;
};

// The default values of a method's arguments.  src: modding community (Buffout 4 PDB)
template <class A0>
struct DefArgs1 {
    A0 a0;
};

template <class A0, class A1>
struct DefArgs2 : DefArgs1<A0> {
    A1 a1;
};

template <class A0, class A1, class A2>
struct DefArgs3 : DefArgs2<A0, A1> {
    A2 a2;
};

// A long argument: Value::Convert2Int32.  src: modding community (Buffout 4 PDB)
inline void Unbox(VM& vm, Value& value, long& out)
{
    value.AS3_Value_Convert2Int32(out);
}

// The script result of a native method and the native value it is set from.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result), r() {}

    VM& vm;
    Value& result;
    R r;
};

// A method that sets the script result itself.  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV0<Value> {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result) {}

    VM& vm;
    Value& result;
};

// The arguments of a one-argument method: argv[0] when there is one, else the default.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 : UnboxArgV0<R> {
    UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs1<A0>& defaults)
        : UnboxArgV0<R>(vm, result), a0(defaults.a0)
    {
        if (argc > 0) {
            Unbox(vm, argv[0], a0);
        }
    }

    A0 a0;
};

// The arguments of a two-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1>
struct UnboxArgV2 : UnboxArgV1<R, A0> {
    UnboxArgV2(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs2<A0, A1>& defaults)
        : UnboxArgV1<R, A0>(vm, result, argc, argv, defaults), a1(defaults.a1)
    {
        if (!vm.IsException() && argc > 1) {
            Unbox(vm, argv[1], a1);
        }
    }

    A1 a1;
};

// The arguments of a three-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1, class A2>
struct UnboxArgV3 : UnboxArgV2<R, A0, A1> {
    UnboxArgV3(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs3<A0, A1, A2>& defaults)
        : UnboxArgV2<R, A0, A1>(vm, result, argc, argv, defaults), a2(defaults.a2)
    {
        if (!vm.IsException() && argc > 2) {
            Unbox(vm, argv[2], a2);
        }
    }

    A2 a2;
};

// The holder's constructor.  src: modding community (Buffout 4 PDB)
template UnboxArgV1<SPtr<Instances::fl_text::TextFormat>, long>::UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs1<long>& defaults);

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1423aa8f0

// @f4 0x1423aa930
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextLineMetrics>,long>::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text:   as3_marshalling.h:2268
namespace f4m_1423aa940 {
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
    Value() : flags(0), bonus(0) {}  // src: reasoned (undefined: kind 0)

    ~Value()
    {
        if (IsRefCounted()) {
            Release();
        }
    }

    bool IsRefCounted() const { return static_cast<KindType>(flags & kKindMask) > kThunkClosure; }
    bool IsWeakRef() const { return (flags & kWeakRef) != 0; }

    void Release()
    {
        if (IsWeakRef()) {
            AS3_Value_ReleaseWeakRef();
        } else {
            AS3_Value_ReleaseInternal();
        }
    }

    // Scaleform::GFx::AS3::Value::ReleaseWeakRef  // src: modding community (Buffout 4 PDB)
    void AS3_Value_ReleaseWeakRef();
    // Scaleform::GFx::AS3::Value::ReleaseInternal  // src: modding community (Buffout 4 PDB)
    void AS3_Value_ReleaseInternal();
    // Scaleform::GFx::AS3::Value::Convert2Int32  // src: modding community (Buffout 4 PDB)
    CheckResult AS3_Value_Convert2Int32(long& result) const;

    void* GetObject() const { return value.VObj; }

    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kWeakRef = 0x200 };
    // src: reasoned (9 is the last kind without a counted object)
    enum KindType { kThunkClosure = 9 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    uint32_t flags;  // src: reasoned (the value is at +0x10)
    void* bonus;
    VU value;
};

// The ActionScript 3 virtual machine.  src: RTTI
class VM {
public:
    bool IsException() const { return exceptionPending; }

    uint8_t pad000[0xA8];
    bool exceptionPending;  // src: reasoned (tested before the call)
};

// The type of an ActionScript 3 class.  src: modding community (Buffout 4 PDB)
class TypeInfo;

namespace Impl {
// Scaleform::GFx::AS3::Impl::CoerceInternal  // src: modding community (Buffout 4 PDB)
void AS3_Impl_CoerceInternal(VM& vm, TypeInfo& type, Value& result, Value& value);
}

namespace Instances {
namespace fl_text {
class TextLineMetrics;
}
}

// A counted pointer to a script object.  src: modding community (Buffout 4 PDB)
template <class T>
class SPtr {
public:
    SPtr() : pObject(0) {}

    T* pObject;
};

// The default values of a method's arguments.  src: modding community (Buffout 4 PDB)
template <class A0>
struct DefArgs1 {
    A0 a0;
};

template <class A0, class A1>
struct DefArgs2 : DefArgs1<A0> {
    A1 a1;
};

template <class A0, class A1, class A2>
struct DefArgs3 : DefArgs2<A0, A1> {
    A2 a2;
};

// A long argument: Value::Convert2Int32.  src: modding community (Buffout 4 PDB)
inline void Unbox(VM& vm, Value& value, long& out)
{
    value.AS3_Value_Convert2Int32(out);
}

// The script result of a native method and the native value it is set from.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result), r() {}

    VM& vm;
    Value& result;
    R r;
};

// A method that sets the script result itself.  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV0<Value> {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result) {}

    VM& vm;
    Value& result;
};

// The arguments of a one-argument method: argv[0] when there is one, else the default.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 : UnboxArgV0<R> {
    UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs1<A0>& defaults)
        : UnboxArgV0<R>(vm, result), a0(defaults.a0)
    {
        if (argc > 0) {
            Unbox(vm, argv[0], a0);
        }
    }

    A0 a0;
};

// The arguments of a two-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1>
struct UnboxArgV2 : UnboxArgV1<R, A0> {
    UnboxArgV2(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs2<A0, A1>& defaults)
        : UnboxArgV1<R, A0>(vm, result, argc, argv, defaults), a1(defaults.a1)
    {
        if (!vm.IsException() && argc > 1) {
            Unbox(vm, argv[1], a1);
        }
    }

    A1 a1;
};

// The arguments of a three-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1, class A2>
struct UnboxArgV3 : UnboxArgV2<R, A0, A1> {
    UnboxArgV3(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs3<A0, A1, A2>& defaults)
        : UnboxArgV2<R, A0, A1>(vm, result, argc, argv, defaults), a2(defaults.a2)
    {
        if (!vm.IsException() && argc > 2) {
            Unbox(vm, argv[2], a2);
        }
    }

    A2 a2;
};

// The holder's constructor.  src: modding community (Buffout 4 PDB)
template UnboxArgV1<SPtr<Instances::fl_text::TextLineMetrics>, long>::UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs1<long>& defaults);

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1423aa940

// @f4 0x1423aa980
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::ASString,bool>::UnboxArgV1<Scaleform::GFx::ASString,bool>   as3_marshalling.h:2268
namespace f4m_1423aa990 {
namespace Scaleform {
namespace GFx {

class ASString;

namespace AS3 {

class Value {
public:
    bool Convert2Boolean() const;
    char reserved[32];
};

struct CountedThing {
    char reserved[0x18];
    unsigned int refCount;
};

struct StringManager {
    char reserved[0x208];
    CountedThing* object;
};

class VM {
public:
    char reserved[0x10];
    StringManager* stringManager;
};

template <typename T>
struct DefArgs1;

template <>
struct DefArgs1<bool> {
    bool _0;
};

template <typename T, typename U>
class UnboxArgV1 {
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, Value const* argv, DefArgs1<U> const& da);

    VM* vm;
    Value* result;
    CountedThing* thing;
    bool a0;
};

// src: PC_PDB_2019 0x1423aa990
template <typename T, typename U>
UnboxArgV1<T, U>::UnboxArgV1(VM& vm, Value& result, unsigned int argc, Value const* argv,
                             DefArgs1<U> const& da)
{
    this->vm = &vm;
    this->result = &result;
    CountedThing* thing = reinterpret_cast<CountedThing*>(reinterpret_cast<char*>(vm.stringManager->object) + 0x40);
    this->thing = thing;
    ++thing->refCount;
    this->a0 = da._0;
    if (argc != 0)
        this->a0 = argv[0].Convert2Boolean();
}

template class UnboxArgV1<ASString, bool>;

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1423aa990

// @f4 0x1423aa9d0
// Scaleform::GFx::AS3::UnboxArgV1<bool,long>::UnboxArgV1<bool,long>   as3_marshalling.h:2268
namespace f4m_1423aa9e0 {
extern "C" void AS3_Value_Convert2Int32(void* context, void* scratch, uint32_t* value);

struct Result
{
    void* first;
    void* second;
    uint8_t unknown010;
    uint8_t unknown011[0x7];
    uint32_t value;
};

Result* AS3_UnboxArgV1_ctor_4(Result* result, void* first, void* second, uint32_t flag, void* context, const uint32_t& source)
{
    result->second = second;
    result->first = first;
    result->unknown010 = 0;
    uint32_t loadedValue = source;
    uint32_t* value = &result->value;
    *value = loadedValue;
    if (flag != 0)
    {
        uint32_t scratch;
        AS3_Value_Convert2Int32(context, &scratch, value);
    }
    return result;
}
}   // namespace f4m_1423aa9e0

// @f4 0x1423aaae0
// Scaleform::GFx::AS3::UnboxArgV2<long,long,Scaleform::GFx::ASString const &>::UnboxArgV2<long,long,Scaleform::GFx::ASString const &>   as3_marshalling.h:2342
namespace f4m_1423aaaf0 {

namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }
namespace Scaleform { namespace GFx { class ASString; } }

extern "C" void* AS3_Value_Convert2Int32(const void* apValue, void* apCheckResult, long* apiValue);
extern "C" void* AS3_Value_Convert2String(const void* apValue, void* apCheckResult, Scaleform::GFx::ASString* apString);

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
        long lValue;
        char m_bytes[16];
    };

    unsigned long Flags;                    // +0x00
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
    typedef typename StoredArg<T1>::Type A0;

    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : UnboxArgHeader<Leading>(vm, result), a0(da._0)
    {
        if (argc != 0)
            UnboxValue(argv[0], a0);
    }

    A0 a0;                                  // +0x18
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    typedef typename StoredArg<T2>::Type A1;

    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da)
        : UnboxArgV1<Leading, T1>(vm, result, argc, argv, da), a1(da._1)
    {
        if (!vm.HandleException && argc > 1)
            UnboxValue(argv[1], a1);
    }

    A1 a1;                                  // +0x20
};

template class UnboxArgV2<long, long, const ASString&>;
}
}
}

// src: PC_PDB_2019 0x1423aaaf0
}   // namespace f4m_1423aaaf0

// @f4 0x1423aabc0
// Scaleform::GFx::AS3::UnboxArgV2<long,double,double>::UnboxArgV2<long,double,double>   as3_marshalling.h:2342
namespace f4m_1423aabd0 {
struct CallbackObject;

struct MovieContext {
    uint64_t movieState[21];
    bool suppressCallback;
};

struct ScriptValue {
    uint64_t valueState[4];
};

bool* AS3_Value_Convert2Number(const ScriptValue* value, bool* converted, double* number);

struct CallbackArguments {
    MovieContext* movie;
    CallbackObject* callback;
    uint32_t state;
    double first;
    double second;

    CallbackArguments* AS3_UnboxArgV2_ctor(MovieContext* context, CallbackObject* target,
                                    uint32_t argumentCount, const ScriptValue* arguments,
                                    const double* defaults);
};

CallbackArguments* CallbackArguments::AS3_UnboxArgV2_ctor(MovieContext* context, CallbackObject* target,
                                                   uint32_t argumentCount, const ScriptValue* arguments,
                                                   const double* defaults)
{
    movie = context;
    callback = target;
    state = 0;
    first = defaults[0];
    if (argumentCount > 0) {
        bool converted;
        AS3_Value_Convert2Number(arguments, &converted, &first);
    }

    second = defaults[1];
    if (!context->suppressCallback && argumentCount > 1) {
        bool converted;
        AS3_Value_Convert2Number(arguments + 1, &converted, &second);
    }
    return this;
}
}   // namespace f4m_1423aabd0

// @f4 0x1423aac50
// Scaleform::GFx::AS3::UnboxArgV2<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextFormat>,long,long>::UnboxArgV2<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text:   as3_marshalling.h:2342
namespace f4m_1423aac60 {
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
    Value() : flags(0), bonus(0) {}  // src: reasoned (undefined: kind 0)

    ~Value()
    {
        if (IsRefCounted()) {
            Release();
        }
    }

    bool IsRefCounted() const { return static_cast<KindType>(flags & kKindMask) > kThunkClosure; }
    bool IsWeakRef() const { return (flags & kWeakRef) != 0; }

    void Release()
    {
        if (IsWeakRef()) {
            AS3_Value_ReleaseWeakRef();
        } else {
            AS3_Value_ReleaseInternal();
        }
    }

    // Scaleform::GFx::AS3::Value::ReleaseWeakRef  // src: modding community (Buffout 4 PDB)
    void AS3_Value_ReleaseWeakRef();
    // Scaleform::GFx::AS3::Value::ReleaseInternal  // src: modding community (Buffout 4 PDB)
    void AS3_Value_ReleaseInternal();
    // Scaleform::GFx::AS3::Value::Convert2Int32  // src: modding community (Buffout 4 PDB)
    CheckResult AS3_Value_Convert2Int32(long& result) const;

    void* GetObject() const { return value.VObj; }

    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kWeakRef = 0x200 };
    // src: reasoned (9 is the last kind without a counted object)
    enum KindType { kThunkClosure = 9 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    uint32_t flags;  // src: reasoned (the value is at +0x10)
    void* bonus;
    VU value;
};

// The ActionScript 3 virtual machine.  src: RTTI
class VM {
public:
    bool IsException() const { return exceptionPending; }

    uint8_t pad000[0xA8];
    bool exceptionPending;  // src: reasoned (tested before the call)
};

// The type of an ActionScript 3 class.  src: modding community (Buffout 4 PDB)
class TypeInfo;

namespace Impl {
// Scaleform::GFx::AS3::Impl::CoerceInternal  // src: modding community (Buffout 4 PDB)
void AS3_Impl_CoerceInternal(VM& vm, TypeInfo& type, Value& result, Value& value);
}

namespace Instances {
namespace fl_text {
class TextFormat;
}
}

// A counted pointer to a script object.  src: modding community (Buffout 4 PDB)
template <class T>
class SPtr {
public:
    SPtr() : pObject(0) {}

    T* pObject;
};

// The default values of a method's arguments.  src: modding community (Buffout 4 PDB)
template <class A0>
struct DefArgs1 {
    A0 a0;
};

template <class A0, class A1>
struct DefArgs2 : DefArgs1<A0> {
    A1 a1;
};

template <class A0, class A1, class A2>
struct DefArgs3 : DefArgs2<A0, A1> {
    A2 a2;
};

// A long argument: Value::Convert2Int32.  src: modding community (Buffout 4 PDB)
inline void Unbox(VM& vm, Value& value, long& out)
{
    value.AS3_Value_Convert2Int32(out);
}

// The script result of a native method and the native value it is set from.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result), r() {}

    VM& vm;
    Value& result;
    R r;
};

// A method that sets the script result itself.  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV0<Value> {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result) {}

    VM& vm;
    Value& result;
};

// The arguments of a one-argument method: argv[0] when there is one, else the default.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 : UnboxArgV0<R> {
    UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs1<A0>& defaults)
        : UnboxArgV0<R>(vm, result), a0(defaults.a0)
    {
        if (argc > 0) {
            Unbox(vm, argv[0], a0);
        }
    }

    A0 a0;
};

// The arguments of a two-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1>
struct UnboxArgV2 : UnboxArgV1<R, A0> {
    UnboxArgV2(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs2<A0, A1>& defaults)
        : UnboxArgV1<R, A0>(vm, result, argc, argv, defaults), a1(defaults.a1)
    {
        if (!vm.IsException() && argc > 1) {
            Unbox(vm, argv[1], a1);
        }
    }

    A1 a1;
};

// The arguments of a three-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1, class A2>
struct UnboxArgV3 : UnboxArgV2<R, A0, A1> {
    UnboxArgV3(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs3<A0, A1, A2>& defaults)
        : UnboxArgV2<R, A0, A1>(vm, result, argc, argv, defaults), a2(defaults.a2)
    {
        if (!vm.IsException() && argc > 2) {
            Unbox(vm, argv[2], a2);
        }
    }

    A2 a2;
};

// The holder's constructor.  src: modding community (Buffout 4 PDB)
template UnboxArgV2<SPtr<Instances::fl_text::TextFormat>, long, long>::UnboxArgV2(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs2<long, long>& defaults);

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1423aac60

// @f4 0x1423aace0
// Scaleform::GFx::AS3::UnboxArgV2<Scaleform::GFx::ASString,long,long>::UnboxArgV2<Scaleform::GFx::ASString,long,long>   as3_marshalling.h:2342
namespace f4m_1423aacf0 {
namespace Scaleform { namespace GFx { namespace AS3 {

struct ASStringNode
{
    char pad[0x18];
    int RefCount;
};

struct StringBuiltins
{
    char pad[0x40];
    ASStringNode emptyNode;
};

class StringManager
{
public:
    char pad[0x208];
    StringBuiltins* Builtins;
};

class ASString
{
public:
    ASStringNode* pNode;
    ASString(ASStringNode& node) : pNode(&node) { ++node.RefCount; }
};

class VM
{
public:
    char pad00[0x10];
    StringManager* StringManagerRef;
    char pad18[0xa8 - 0x18];
    bool HandleException;       // 0xa8
};

class CheckResult { public: bool b; };

class Value
{
public:
    unsigned long Flags;
    char pad[0x1c];
    CheckResult Convert2Int32(long& v) const;
};

template <class T0, class T1> struct DefArgs1 { T1 _0; };
template <class T0, class T1> struct DefArgs2;
template <> struct DefArgs2<long, long> : DefArgs1<long, long> { long _1; };

template <class T0, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1(VM& v, Value& r, unsigned int argc, const Value* argv, const DefArgs1<T1, T1>& da)
        : vm(v), result(r), str(v.StringManagerRef->Builtins->emptyNode), a0(da._0)
    {
        if (argc > 0)
            argv[0].Convert2Int32(a0);
    }
    VM& vm;
    Value& result;
    ASString str;
    T1 a0;
};

template <class T0, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<T0, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);
    T2 a1;
};

// src: PC_PDB_2019 0x1423aacf0
template <>
UnboxArgV2<ASString, long, long>::UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<long, long>& da)
    : UnboxArgV1<ASString, long>(vm, result, argc, argv, da), a1(da._1)
{
    if (!vm.HandleException && argc > 1)
        argv[1].Convert2Int32(a1);
}

}}}
}   // namespace f4m_1423aacf0

// @f4 0x1423aad80
// Scaleform::GFx::AS3::UnboxArgV2<bool,long,long>::UnboxArgV2<bool,long,long>   as3_marshalling.h:2342
namespace f4m_1423aad90 {
// AS3_UnboxArgV2_ctor_2: initializes a value holder from two descriptor words.
// The name is unknown; the original is kept as the address-derived name.

struct ArgValues
{
    uint32_t first;
    uint32_t second;
};

struct ValueHolder
{
    void* source;
    void* context;
    bool resolved;
    unsigned char padding[7];
    uint32_t valueA;
    uint32_t reserved;
    uint32_t valueB;
};

struct SourceInfo
{
    unsigned char unused[0xa8];
    bool skipExtra;
};

extern "C" void AS3_Value_Convert2Int32(void* object, bool* out, uint32_t* value);

ValueHolder* AS3_UnboxArgV2_ctor_2(ValueHolder* holder, SourceInfo* source, void* context,
                           uint32_t mode, void* parser, ArgValues* values)
{
    holder->source = source;
    holder->context = context;
    holder->resolved = false;

    bool scratch;
    holder->valueA = values->first;
    if (mode != 0)
        AS3_Value_Convert2Int32(parser, &scratch, &holder->valueA);

    holder->valueB = values->second;
    if (!source->skipExtra && mode > 1)
        AS3_Value_Convert2Int32((unsigned char*)parser + 0x20, &scratch, &holder->valueB);

    return holder;
}
}   // namespace f4m_1423aad90

// @f4 0x1423aae10
// Scaleform::GFx::AS3::UnboxArgV3<Scaleform::GFx::AS3::Value const ,long,long,Scaleform::GFx::ASString const &>::UnboxArgV3<Scaleform::GFx::AS3::Value const ,long,long,Scaleform::GFx::ASString const &>   as3_marshalling.h:2442
namespace f4m_1423aae20 {
// A reference-counted object (count at +0x18).
struct CountedObject
{
	uint64_t m_unk00;
	uint64_t m_unk08;
	uint64_t m_unk10;
	uint32_t m_refCount;
};

void GFx_ASStringNode_ReleaseNode(CountedObject* a_object);

// The object whose embedded counted part at +0x68 can replace the reference.
struct OwnerObject
{
	uint64_t m_unk00;
	uint64_t m_unk08;
	uint64_t m_unk10;
	uint64_t m_unk18;
	uint64_t m_unk20;
	uint64_t m_unk28;
	uint64_t m_unk30;
	uint64_t m_unk38;
	uint64_t m_unk40;
	uint64_t m_unk48;
	uint64_t m_unk50;
	uint64_t m_unk58;
	uint64_t m_unk60;
	CountedObject m_counted;
};

// A counted object whose owner is at +8.
struct OwnedCounted
{
	uint64_t m_unk00;
	OwnerObject* m_owner;
	uint64_t m_unk10;
	uint32_t m_refCount;
};

// The context the object is built in.
struct BuildContext
{
	uint64_t m_unk00;
	CountedObject* m_counted;
};

struct BuildSource;

// The typed descriptor inside the source.
struct SourceType
{
	uint32_t m_flags;
	uint32_t m_unk04;
	uint64_t m_unk08;
	uint64_t m_link;

	void AS3_Value_Convert2String(BuildContext** a_context, CountedObject** a_target);
};

// What the object is built from.
struct BuildSource
{
	uint64_t m_unk00;
	uint64_t m_unk08;
	uint64_t m_unk10;
	uint64_t m_unk18;
	uint64_t m_unk20;
	uint64_t m_unk28;
	uint64_t m_unk30;
	uint64_t m_unk38;
	SourceType m_type;
};

// The settings of the build.
struct BuildSettings
{
	uint64_t m_unk00;
	uint64_t m_unk08;
	uint64_t m_unk10;
	uint64_t m_unk18;
	uint64_t m_unk20;
	uint64_t m_unk28;
	uint64_t m_unk30;
	uint64_t m_unk38;
	uint64_t m_unk40;
	uint64_t m_unk48;
	uint64_t m_unk50;
	uint64_t m_unk58;
	uint64_t m_unk60;
	uint64_t m_unk68;
	uint64_t m_unk70;
	uint64_t m_unk78;
	uint64_t m_unk80;
	uint64_t m_unk88;
	uint64_t m_unk90;
	uint64_t m_unk98;
	uint64_t m_unka0;
	bool m_locked;
};

// The object being built.
struct BuiltObject_1423aae20
{
	uint64_t m_unk00;
	uint64_t m_unk08;
	uint64_t m_unk10;
	uint64_t m_unk18;
	CountedObject* m_counted;

	void AS3_UnboxArgV2_ctor_3(BuildSettings* a_settings, void* a_extra, uint32_t a_level, BuildSource* a_source, BuildContext* a_context);
	BuiltObject_1423aae20* AS3_UnboxArgV3_ctor(BuildSettings* a_settings, void* a_extra, uint32_t a_level, BuildSource* a_source, BuildContext* a_context);
};

BuiltObject_1423aae20* BuiltObject_1423aae20::AS3_UnboxArgV3_ctor(BuildSettings* a_settings, void* a_extra, uint32_t a_level, BuildSource* a_source, BuildContext* a_context)
{
	BuildContext* context = a_context;
	AS3_UnboxArgV2_ctor_3(a_settings, a_extra, a_level, a_source, context);
	m_counted = context->m_counted;
	++m_counted->m_refCount;
	if (!a_settings->m_locked && a_level > 2)
	{
		SourceType& type = a_source->m_type;
		uint32_t kind = type.m_flags & 0x1f;
		if ((kind - 12 <= 3 || kind == 10) && type.m_link == 0)
		{
			CountedObject* replacement = &((OwnedCounted*)m_counted)->m_owner->m_counted;
			++replacement->m_refCount;
			CountedObject* previous = m_counted;
			if (--previous->m_refCount == 0)
				GFx_ASStringNode_ReleaseNode(previous);
			m_counted = replacement;
		}
		else
		{
			type.AS3_Value_Convert2String(&a_context, &m_counted);
		}
	}
	return this;
}
}   // namespace f4m_1423aae20

// @f4 0x1423aaed0
// Scaleform::GFx::AS3::UnboxArgV3<Scaleform::GFx::AS3::Value const ,long,long,bool>::UnboxArgV3<Scaleform::GFx::AS3::Value const ,long,long,bool>   as3_marshalling.h:2442
namespace f4m_1423aaee0 {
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
    char pad[0x20];
};

template <class T0, class T1, class T2, class T3>
class UnboxArgV3 : public UnboxArgV2<T0, T1, T2>
{
public:
    UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs3<T1, T2, T3>& da);
    T3 a2;
};

// src: PC_PDB_2019 0x1423aaee0
template <class T0, class T1, class T2, class T3>
UnboxArgV3<T0, T1, T2, T3>::UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs3<T1, T2, T3>& da)
    : UnboxArgV2<T0, T1, T2>(vm, result, argc, argv, da), a2(da._2)
{
    if (!vm.HandleException && argc > 2)
        a2 = argv[2].Convert2Boolean();
}

template class UnboxArgV3<const Value, long, long, bool>;

}}}
}   // namespace f4m_1423aaee0

// @f4 0x1423aaf50
// Scaleform::GFx::AS3::UnboxArgV3<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_text::TextFormat *,long,long>::UnboxArgV3<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::In   as3_marshalling.h:2442
namespace f4m_1423aaf60 {
// Unboxes the third default argument (a TextFormat pointer's long fallback)
// for an ActionScript call: Scaleform::GFx::AS3::UnboxArgV3<F, S1, S2, S3>::UnboxArgV3<F, S1, S2, S3>. // src: PDB 1.10.155

// src: PDB 1.10.155
struct Value
{
    char data[0x20];
};

// src: PDB 1.10.155
struct DefArgs3
{
    char pad[0x10];
    long _2;
};

// src: PDB 1.10.155
struct VM
{
    char pad[0xa8];
    bool HandleException;
};

// src: PDB 1.10.155
struct UnboxArgV3
{
    char pad[0x20];
    long a2;
};

extern "C" void AS3_UnboxArgV2_ctor_4(UnboxArgV3* self, VM* vm, Value* result, unsigned int argc, const Value* argv, const DefArgs3* da);
extern "C" void AS3_Value_Convert2Int32(const Value* value, bool* ok, long* outNum);

extern "C" UnboxArgV3* AS3_UnboxArgV3_ctor_2(UnboxArgV3* self, VM* vm, Value* result, unsigned int argc, const Value* argv, const DefArgs3* da)
{
    AS3_UnboxArgV2_ctor_4(self, vm, result, argc, argv, da);
    self->a2 = da->_2;
    if (!vm->HandleException && argc > 2)
    {
        bool ok;
        AS3_Value_Convert2Int32(argv + 2, &ok, &self->a2);
    }
    return self;
}
}   // namespace f4m_1423aaf60

// @f4 0x1423aafd0
// Scaleform::GFx::AS3::UnboxArgV3<long,long,Scaleform::GFx::ASString const &,bool>::UnboxArgV3<long,long,Scaleform::GFx::ASString const &,bool>   as3_marshalling.h:2442
namespace f4m_1423aafe0 {
// The updated object: a byte-sized flag at offset 0x28.
struct ResultObject {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    bool updated;
};

// The source object: a byte-sized flag at offset 0xa8.
struct SourceObject {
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
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    bool flag;
};

struct ExtraObject {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    BSSpinLock lock;
};

struct FlagObject {
    void* unk00;
    void* unk08;
    bool flag;
};

extern "C" {
void AS3_UnboxArgV2_ctor_5(ResultObject* a, SourceObject* b, void* c, uint32_t d, ExtraObject* e, FlagObject* f);
bool AS3_Value_Convert2Boolean(BSSpinLock* lock);
}

ResultObject* AS3_UnboxArgV3_ctor_3(ResultObject* a, SourceObject* b, void* c, uint32_t d, ExtraObject* e, FlagObject* f)
{
    AS3_UnboxArgV2_ctor_5(a, b, c, d, e, f);
    a->updated = f->flag;
    if (!b->flag && d > 2)
        a->updated = AS3_Value_Convert2Boolean(&e->lock);
    return a;
}
}   // namespace f4m_1423aafe0

// @f4 0x1423ab050
// Scaleform::GFx::AS3::UnboxArgV3<double,double,double,double>::UnboxArgV3<double,double,double,double>   as3_marshalling.h:2442
namespace f4m_1423ab060 {
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			class CheckResult  // src: Scaleform SDK
			{
			public:
				bool result;
			};

			class VM  // src: Scaleform SDK
			{
			public:
				bool IsException() const { return exception; }

				uint8_t unk00[0xA8];
				bool    exception;  // A8
			};

			class Value  // src: Scaleform SDK
			{
			public:
				CheckResult Convert2Number(double& a_result) const;

				uint8_t raw[0x20];
			};

			template <class T1, class T2>
			struct DefArgs2  // src: Scaleform SDK
			{
				T1 _1;  // 00
				T2 _2;  // 08
			};

			template <class T1, class T2, class T3>
			struct DefArgs3 : public DefArgs2<T1, T2>  // src: Scaleform SDK
			{
				T3 _3;  // 10
			};

			template <class R, class T1, class T2>
			class UnboxArgV2  // src: Scaleform SDK
			{
			public:
				UnboxArgV2(VM& a_vm, Value& a_result, unsigned a_argc, const Value* a_argv, const DefArgs2<T1, T2>& a_defaults);

				VM*    vm;      // 00
				Value* result;  // 08
				R      r;       // 10
				T1     _1;      // 18
				T2     _2;      // 20
			};

			template <class R, class T1, class T2, class T3>
			class UnboxArgV3 : public UnboxArgV2<R, T1, T2>  // src: Scaleform SDK
			{
			public:
				UnboxArgV3(VM& a_vm, Value& a_result, unsigned a_argc, const Value* a_argv, const DefArgs3<T1, T2, T3>& a_defaults);

				T3 _3;  // 28
			};
		}
	}
}

using namespace Scaleform::GFx::AS3;

template <>
UnboxArgV3<double, double, double, double>::UnboxArgV3(VM& a_vm, Value& a_result, unsigned a_argc, const Value* a_argv, const DefArgs3<double, double, double>& a_defaults) :
	UnboxArgV2<double, double, double>(a_vm, a_result, a_argc, a_argv, a_defaults),
	_3(a_defaults._3)
{
	if (!a_vm.IsException() && a_argc > 2)
		a_argv[2].Convert2Number(_3);
}
}   // namespace f4m_1423ab060

// @f4 0x1423ab0e0
// Scaleform::GFx::AS3::UnboxArgV3<Scaleform::GFx::ASString,long,long,bool>::UnboxArgV3<Scaleform::GFx::ASString,long,long,bool>   as3_marshalling.h:2442
namespace f4m_1423ab0f0 {
struct Source {
    uint8_t unk00[0xa8];
    bool locked;
};

struct Settings {
    uint64_t unk00;
    bool enabled;
};

struct Context {
    uint8_t unk00[0x40];
    uint8_t options[8];
};

bool AS3_Value_Convert2Boolean(void* options);

struct Request {
    Request* AS3_UnboxArgV2_ctor_6(Source* source, void* target, uint32_t mode, Context* context, Settings* settings);
    Request* AS3_UnboxArgV3_ctor_4(Source* source, void* target, uint32_t mode, Context* context, Settings* settings);

    uint8_t unk00[0x28];
    bool enabled;
};

// Initialises the request and resolves whether it is enabled.
Request* Request::AS3_UnboxArgV3_ctor_4(Source* source, void* target, uint32_t mode, Context* context, Settings* settings) {
    AS3_UnboxArgV2_ctor_6(source, target, mode, context, settings);
    enabled = settings->enabled;
    if (!source->locked && mode > 2) {
        enabled = AS3_Value_Convert2Boolean(context->options);
    }
    return this;
}
}   // namespace f4m_1423ab0f0

// @f4 0x1423ab160
// Scaleform::GFx::AS3::ClassTraits::fl_text::AntiAliasType::AntiAliasType   as3_obj_text_antialiastype.cpp:57
namespace f4m_1423ab170 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f039c0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_text_AntiAliasType_ctor();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_text_AntiAliasType_ctor()
{
    fl_Object_ctor(this);
    vftable = DAT_142f039c0;
    return this;
}
}   // namespace f4m_1423ab170

// @f4 0x1423ab190
// Scaleform::GFx::AS3::Classes::fl_text::AntiAliasType::AntiAliasType   as3_obj_text_antialiastype.cpp:37
namespace f4m_1423ab1a0 {
struct Object
{
	void** pVtable;
	char pad08[0x48];
	void** pVtable50;
	void** pVtable58;
};
extern void* DAT_142f03a20[];
void AS3_Class_ctor(Object* apThis);
extern void* DAT_142de34d0[];
extern void* DAT_142c9d3f8[];

Object* fl_text_AntiAliasType_ctor_2(Object* apThis)
{
	AS3_Class_ctor(apThis);
	apThis->pVtable = DAT_142f03a20;
	apThis->pVtable50 = DAT_142de34d0;
	apThis->pVtable58 = DAT_142c9d3f8;
	return apThis;
}
}   // namespace f4m_1423ab1a0

// @f4 0x1423ab1d0
// Scaleform::GFx::AS3::ClassTraits::fl_text::CSMSettings::CSMSettings   as3_obj_text_csmsettings.cpp:84
namespace f4m_1423ab1e0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f03c10[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_text_CSMSettings_ctor();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_text_CSMSettings_ctor()
{
    fl_Object_ctor(this);
    vftable = DAT_142f03c10;
    return this;
}
}   // namespace f4m_1423ab1e0

// @f4 0x1423ab200
// Scaleform::GFx::AS3::InstanceTraits::fl_text::CSMSettings::CSMSettings   as3_obj_text_csmsettings.cpp:62
namespace f4m_1423ab210 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f03b90[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_text_CSMSettings_ctor_2();
};
// Base class constructor.
void fl_Object_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_text_CSMSettings_ctor_2()
{
    fl_Object_ctor_2(this);
    vftable = DAT_142f03b90;
    return this;
}
}   // namespace f4m_1423ab210

// @f4 0x1423ab230
// Scaleform::GFx::AS3::Instances::fl_text::CSMSettings::CSMSettings   as3_obj_text_csmsettings.cpp:40
namespace f4m_1423ab240 {
struct Object
{
	void** pVtable;
	char pad08[0x38];
	unsigned __int64 u40;
	unsigned __int64 u48;
	unsigned __int64 u50;
};
extern void* DAT_142f03af0[];
void fl_Object_ctor_3(Object* apThis);

Object* fl_text_CSMSettings_ctor_3(Object* apThis)
{
	fl_Object_ctor_3(apThis);
	apThis->pVtable = DAT_142f03af0;
	apThis->u40 = 0;
	apThis->u48 = 0;
	apThis->u50 = 0;
	return apThis;
}
}   // namespace f4m_1423ab240

// @f4 0x1423ab2f0
// Scaleform::GFx::AS3::ClassTraits::fl_text::Font::Font   as3_obj_text_font.cpp:390
namespace f4m_1423ab300 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f03da0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_text_Font_ctor();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_text_Font_ctor()
{
    fl_Object_ctor(this);
    vftable = DAT_142f03da0;
    return this;
}
}   // namespace f4m_1423ab300

// @f4 0x1423ab320
// Scaleform::GFx::AS3::Classes::fl_text::Font::Font   as3_obj_text_font.cpp:223
namespace f4m_1423ab330 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f03e00[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_text_Font_ctor_2();
};
// Base class constructor.
void AS3_Class_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_text_Font_ctor_2()
{
    AS3_Class_ctor(this);
    vftable = DAT_142f03e00;
    return this;
}
}   // namespace f4m_1423ab330

// @f4 0x1423ab350
// Scaleform::GFx::AS3::InstanceTraits::fl_text::Font::Font   as3_obj_text_font.cpp:203
namespace f4m_1423ab360 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f03d20[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_text_Font_ctor_3();
};
// Base class constructor.
void fl_Object_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_text_Font_ctor_3()
{
    fl_Object_ctor_2(this);
    vftable = DAT_142f03d20;
    return this;
}
}   // namespace f4m_1423ab360

// @f4 0x1423ab380
// Scaleform::GFx::AS3::Instances::fl_text::Font::Font   as3_obj_text_font.cpp:51
namespace f4m_1423ab390 {
struct SharedRefBase
{
    void* unk00;
    void* unk08;
    void* unk10;
    uint32_t refCount;          
};

struct Subsystem208
{
    uint8_t unk000[0x208];
    SharedRefBase* shared;      
};

struct ParentNode
{
    uint8_t unk00[0x10];
    Subsystem208* subsystem;    
};

struct OwnerObject
{
    uint8_t unk00[0x80];
    ParentNode* parent;         
};

struct ContextObject
{
    void* vtable;               
    uint8_t unk08[0x38];
    SharedRefBase* ref40;       
    SharedRefBase* ref48;       
    SharedRefBase* ref50;       
    SharedRefBase* ref58;       
};

void fl_Object_ctor_3(ContextObject* context, OwnerObject* owner, void* unused);
extern void* DAT_142f03c70[];

ContextObject* fl_text_Font_ctor_4(ContextObject* context, OwnerObject* owner, void* unused)
{
    fl_Object_ctor_3(context, owner, unused);
    context->vtable = DAT_142f03c70;
    (&context->ref40)[0] = 0;

    SharedRefBase* ref = (SharedRefBase*)((uint8_t*)owner->parent->subsystem->shared + 0x40);
    context->ref48 = ref;
    ref->refCount++;

    ref = (SharedRefBase*)((uint8_t*)owner->parent->subsystem->shared + 0x40);
    context->ref50 = ref;
    ref->refCount++;

    ref = (SharedRefBase*)((uint8_t*)owner->parent->subsystem->shared + 0x40);
    context->ref58 = ref;
    ref->refCount++;

    return context;
}
}   // namespace f4m_1423ab390

// @f4 0x1423ab410
// Scaleform::GFx::AS3::ClassTraits::fl_text::FontStyle::FontStyle   as3_obj_text_fontstyle.cpp:61
namespace f4m_1423ab420 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f03f40[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_text_FontStyle_ctor();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_text_FontStyle_ctor()
{
    fl_Object_ctor(this);
    vftable = DAT_142f03f40;
    return this;
}
}   // namespace f4m_1423ab420

// @f4 0x1423ab440
// Scaleform::GFx::AS3::Classes::fl_text::FontStyle::FontStyle   as3_obj_text_fontstyle.cpp:39
namespace f4m_1423ab450 {
struct Object
{
	void** pVtable;
	char pad08[0x48];
	void** pVtable50;
	void** pVtable58;
	void** pVtable60;
	void** pVtable68;
};
extern void* DAT_142f03fa0[];
void AS3_Class_ctor(Object* apThis);
extern void* DAT_142f03728[];
extern void* DAT_142f03ec8[];
extern void* DAT_142f03730[];
extern void* DAT_142f03ed8[];

Object* fl_text_FontStyle_ctor_2(Object* apThis)
{
	AS3_Class_ctor(apThis);
	apThis->pVtable = DAT_142f03fa0;
	apThis->pVtable50 = DAT_142f03728;
	apThis->pVtable58 = DAT_142f03ec8;
	apThis->pVtable60 = DAT_142f03730;
	apThis->pVtable68 = DAT_142f03ed8;
	return apThis;
}
}   // namespace f4m_1423ab450

// @f4 0x1423ab490
// Scaleform::GFx::AS3::ClassTraits::fl_text::FontType::FontType   as3_obj_text_fonttype.cpp:57
namespace f4m_1423ab4a0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f04070[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_text_FontType_ctor();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_text_FontType_ctor()
{
    fl_Object_ctor(this);
    vftable = DAT_142f04070;
    return this;
}
}   // namespace f4m_1423ab4a0

// @f4 0x1423ab4c0
// Scaleform::GFx::AS3::Classes::fl_text::FontType::FontType   as3_obj_text_fonttype.cpp:37
namespace f4m_1423ab4d0 {
struct Object
{
	void** pVtable;
	char pad08[0x48];
	void** pVtable50;
	void** pVtable58;
};
extern void* DAT_142f040d0[];
void AS3_Class_ctor(Object* apThis);
extern void* DAT_142f03ee0[];
extern void* DAT_142f03ee8[];

Object* fl_text_FontType_ctor_2(Object* apThis)
{
	AS3_Class_ctor(apThis);
	apThis->pVtable = DAT_142f040d0;
	apThis->pVtable50 = DAT_142f03ee0;
	apThis->pVtable58 = DAT_142f03ee8;
	return apThis;
}
}   // namespace f4m_1423ab4d0

// @f4 0x1423ab560
// Scaleform::GFx::AS3::ClassTraits::fl_text::GridFitType::GridFitType   as3_obj_text_gridfittype.cpp:59
namespace f4m_1423ab570 {
// Base-object initialiser for this record.
void fl_Object_ctor(void* self);

// Static description object this record points at.
extern uint8_t DAT_142f041a0;

// Record whose first field is the static description it belongs to.
struct DescribedObject
{
    void* unk00;   // 0x00
};

// Initialises the base part and points the record at its description.
DescribedObject* fl_text_GridFitType_ctor(DescribedObject* self)
{
    fl_Object_ctor(self);
    self->unk00 = &DAT_142f041a0;
    return self;
}
}   // namespace f4m_1423ab570

// @f4 0x1423ab590
// Scaleform::GFx::AS3::Classes::fl_text::GridFitType::GridFitType   as3_obj_text_gridfittype.cpp:38
namespace f4m_1423ab5a0 {
extern unsigned char DAT_142f04200[];

struct Object
{
    unsigned char* unknown000;
    uint8_t unknown008[0x48];
    const char* none;
    const char* pixel;
    const char* subpixel;
};

void AS3_Class_ctor(Object* object);

Object* fl_text_GridFitType_ctor_2(Object* object)
{
    AS3_Class_ctor(object);
    object->unknown000 = DAT_142f04200;
    object->none = "none";
    object->pixel = "pixel";
    object->subpixel = "subpixel";
    return object;
}
}   // namespace f4m_1423ab5a0

// @f4 0x1423ab620
// Scaleform::GFx::AS3::ClassTraits::fl_text::StaticText::StaticText   as3_obj_text_statictext.cpp:103
namespace f4m_1423ab630 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f04420[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_text_StaticText_ctor();
};
// Base class constructor.
void fl_display_DisplayObject_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_text_StaticText_ctor()
{
    fl_display_DisplayObject_ctor(this);
    vftable = DAT_142f04420;
    return this;
}
}   // namespace f4m_1423ab630

// @f4 0x1423ab650
// Scaleform::GFx::AS3::InstanceTraits::fl_text::StaticText::StaticText   as3_obj_text_statictext.cpp:81
namespace f4m_1423ab660 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f043a0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_text_StaticText_ctor_2();
};
// Base class constructor.
void fl_display_DisplayObject_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_text_StaticText_ctor_2()
{
    fl_display_DisplayObject_ctor_2(this);
    vftable = DAT_142f043a0;
    return this;
}
}   // namespace f4m_1423ab660

// @f4 0x1423ab680
// Scaleform::GFx::AS3::Instances::fl_text::StaticText::StaticText   as3_obj_text_statictext.cpp:42
namespace f4m_1423ab690 {
// The base-class constructor allocates and initialises the Scaleform ref-count object.
extern "C" void* fl_display_DisplayObject_ctor_3(void* object);

// The vtable installed on the fully constructed object.
extern "C" char DAT_142f042f0;

// Construct a Scaleform ref-counted object: delegate to its base constructor,
// then install the derived vtable and return the object pointer.
// src: reasoned name from the base ctor's Scaleform RefCountImplCore vtable and the vtable write.
void* ConstructScaleformRefCountObject(void* object)
{
    fl_display_DisplayObject_ctor_3(object);
    *(char**)object = &DAT_142f042f0;
    return object;
}
}   // namespace f4m_1423ab690

// @f4 0x1423ab6b0
// Scaleform::GFx::Text::StyleKey::StyleKey   text_stylesheet.h:53
namespace f4m_1423ab6c0 {
struct Member8
{
	char data[0x8];
};

struct Object
{
	unsigned int u0;
	char pad04[0x4];
	Member8 k8;
};
void Scaleform_StringLH_ctor(void* apThis);

Object* Text_StyleKey_ctor(Object* apThis)
{
	apThis->u0 = 2;
	Scaleform_StringLH_ctor(&apThis->k8);
	return apThis;
}
}   // namespace f4m_1423ab6c0

// @f4 0x1423ab6e0
// Scaleform::GFx::Text::StyleManager::StyleManager   text_stylesheet.h:133
namespace f4m_1423ab6f0 {
extern void* DAT_142f044a0;

namespace Scaleform {
class StringLH {
public:
    StringLH();
    void* data;
};

namespace GFx {
namespace Text {
struct StyleHash {
    void* pTable;
    StyleHash() : pTable(0) {}
};

class StyleManager {
public:
    void* vtable;
    StyleHash styles;
    int state;
    int pad14;
    StringLH text;
    void* pad20;
    int flags;

    StyleManager();
};

// src: PDB 1.10.155
StyleManager::StyleManager()
    : vtable(&DAT_142f044a0)
    , styles()
    , state(2)
    , text()
    , flags(0)
{
}
}
}
}
}   // namespace f4m_1423ab6f0

// @f4 0x1423ab730
// Scaleform::GFx::AS3::ClassTraits::fl_text::StyleSheet::StyleSheet   as3_obj_text_stylesheet.cpp:638
namespace f4m_1423ab740 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f045e0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_text_StyleSheet_ctor();
};
// Base class constructor.
void fl_events_EventDispatcher_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_text_StyleSheet_ctor()
{
    fl_events_EventDispatcher_ctor(this);
    vftable = DAT_142f045e0;
    return this;
}
}   // namespace f4m_1423ab740

// @f4 0x1423ab760
// Scaleform::GFx::AS3::InstanceTraits::fl_text::StyleSheet::StyleSheet   as3_obj_text_stylesheet.cpp:616
namespace f4m_1423ab770 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f04560[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_text_StyleSheet_ctor_2();
};
// Base class constructor.
void fl_events_EventDispatcher_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_text_StyleSheet_ctor_2()
{
    fl_events_EventDispatcher_ctor_2(this);
    vftable = DAT_142f04560;
    return this;
}
}   // namespace f4m_1423ab770

// @f4 0x1423ab790
// Scaleform::GFx::AS3::Instances::fl_text::StyleSheet::StyleSheet   as3_obj_text_stylesheet.cpp:230
namespace f4m_1423ab7a0 {
struct Member70
{
	char data[0x10];
};

struct Object
{
	void** pVtable;
	char pad08[0x50];
	void** pVtable58;
	volatile unsigned __int64 u60;
	volatile unsigned int u68;
	char pad6c[0x4];
	Member70 k70;
	volatile unsigned int u80;
};
void fl_events_EventDispatcher_ctor_3(Object* apThis);
extern void* DAT_142f044c0[];
extern void* DAT_142f044a0[];
void Scaleform_StringLH_ctor(void* apThis);

Object* fl_text_StyleSheet_ctor_3(Object* apThis)
{
	fl_events_EventDispatcher_ctor_3(apThis);
	apThis->pVtable = DAT_142f044c0;
	apThis->pVtable58 = DAT_142f044a0;
	apThis->u60 = 0;
	apThis->u68 = 2;
	Scaleform_StringLH_ctor(&apThis->k70);
	apThis->u80 = 0;
	return apThis;
}
}   // namespace f4m_1423ab7a0

// @f4 0x1423ab7e0
// Scaleform::GFx::AS3::ClassTraits::fl_text::TextColorType::TextColorType   as3_obj_text_textcolortype.cpp:57
namespace f4m_1423ab7f0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f048e0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_text_TextColorType_ctor();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_text_TextColorType_ctor()
{
    fl_Object_ctor(this);
    vftable = DAT_142f048e0;
    return this;
}
}   // namespace f4m_1423ab7f0

// @f4 0x1423ab810
// Scaleform::GFx::AS3::Classes::fl_text::TextColorType::TextColorType   as3_obj_text_textcolortype.cpp:37
namespace f4m_1423ab820 {
struct Object
{
	void** pVtable;
	char pad08[0x48];
	void** pVtable50;
	void** pVtable58;
};
extern void* DAT_142f04940[];
void AS3_Class_ctor(Object* apThis);
extern void* DAT_142f04a08[];
extern void* DAT_142f04a10[];

Object* fl_text_TextColorType_ctor_2(Object* apThis)
{
	AS3_Class_ctor(apThis);
	apThis->pVtable = DAT_142f04940;
	apThis->pVtable50 = DAT_142f04a08;
	apThis->pVtable58 = DAT_142f04a10;
	return apThis;
}
}   // namespace f4m_1423ab820

// @f4 0x1423ab850
// Scaleform::GFx::AS3::ClassTraits::fl_text::TextDisplayMode::TextDisplayMode   as3_obj_text_textdisplaymode.cpp:59
namespace f4m_1423ab860 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f04a20[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_text_TextDisplayMode_ctor();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_text_TextDisplayMode_ctor()
{
    fl_Object_ctor(this);
    vftable = DAT_142f04a20;
    return this;
}
}   // namespace f4m_1423ab860

// @f4 0x1423ab880
// Scaleform::GFx::AS3::Classes::fl_text::TextDisplayMode::TextDisplayMode   as3_obj_text_textdisplaymode.cpp:38
namespace f4m_1423ab890 {
struct Object
{
	void** pVtable;
	char pad08[0x48];
	void** pVtable50;
	void** pVtable58;
	void** pVtable60;
};
extern void* DAT_142f04a80[];
void AS3_Class_ctor(Object* apThis);
extern void* DAT_142f04b48[];
extern void* DAT_142c9d0e8[];
extern void* DAT_142f04b4c[];

Object* fl_text_TextDisplayMode_ctor_2(Object* apThis)
{
	AS3_Class_ctor(apThis);
	apThis->pVtable = DAT_142f04a80;
	apThis->pVtable50 = DAT_142f04b48;
	apThis->pVtable58 = DAT_142c9d0e8;
	apThis->pVtable60 = DAT_142f04b4c;
	return apThis;
}
}   // namespace f4m_1423ab890

// @f4 0x1423ab8d0
// Scaleform::GFx::AS3::ClassTraits::fl_text::TextField::TextField   as3_obj_text_textfield.cpp:1496
namespace f4m_1423ab8e0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f04ca0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_text_TextField_ctor();
};
// Base class constructor.
void fl_display_InteractiveObject_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_text_TextField_ctor()
{
    fl_display_InteractiveObject_ctor(this);
    vftable = DAT_142f04ca0;
    return this;
}
}   // namespace f4m_1423ab8e0

// @f4 0x1423ab900
// Scaleform::GFx::AS3::InstanceTraits::fl_text::TextField::TextField   as3_obj_text_textfield.cpp:1474
namespace f4m_1423ab910 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f04c20[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_text_TextField_ctor_2();
};
// Base class constructor.
void fl_display_InteractiveObject_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_text_TextField_ctor_2()
{
    fl_display_InteractiveObject_ctor_2(this);
    vftable = DAT_142f04c20;
    return this;
}
}   // namespace f4m_1423ab910

// @f4 0x1423ab930
// Scaleform::GFx::AS3::Instances::fl_text::TextField::TextField   as3_obj_text_textfield.cpp:254
namespace f4m_1423ab940 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f04b70[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_text_TextField_ctor_3();
};
// Base class constructor.
void fl_display_InteractiveObject_ctor_3(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_text_TextField_ctor_3()
{
    fl_display_InteractiveObject_ctor_3(this);
    vftable = DAT_142f04b70;
    return this;
}
}   // namespace f4m_1423ab940

// @f4 0x1423ab960
// Scaleform::GFx::AS3::ClassTraits::fl_text::TextFieldAutoSize::TextFieldAutoSize   as3_obj_text_textfieldautosize.cpp:61
namespace f4m_1423ab970 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f050d0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_text_TextFieldAutoSize_ctor();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_text_TextFieldAutoSize_ctor()
{
    fl_Object_ctor(this);
    vftable = DAT_142f050d0;
    return this;
}
}   // namespace f4m_1423ab970

// @f4 0x1423ab990
// Scaleform::GFx::AS3::Classes::fl_text::TextFieldAutoSize::TextFieldAutoSize   as3_obj_text_textfieldautosize.cpp:39
namespace f4m_1423ab9a0 {
struct Object
{
	void** pVtable;
	char pad08[0x48];
	void** pVtable50;
	void** pVtable58;
	void** pVtable60;
	void** pVtable68;
};
extern void* DAT_142f05130[];
void AS3_Class_ctor(Object* apThis);
extern void* DAT_142d149a8[];
extern void* DAT_142c969bc[];
extern void* DAT_142c9c200[];
extern void* DAT_142c969c4[];

Object* fl_text_TextFieldAutoSize_ctor_2(Object* apThis)
{
	AS3_Class_ctor(apThis);
	apThis->pVtable = DAT_142f05130;
	apThis->pVtable50 = DAT_142d149a8;
	apThis->pVtable58 = DAT_142c969bc;
	apThis->pVtable60 = DAT_142c9c200;
	apThis->pVtable68 = DAT_142c969c4;
	return apThis;
}
}   // namespace f4m_1423ab9a0

// @f4 0x1423ab9e0
// Scaleform::GFx::AS3::ClassTraits::fl_text::TextFieldType::TextFieldType   as3_obj_text_textfieldtype.cpp:57
namespace f4m_1423ab9f0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f05200[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_text_TextFieldType_ctor();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_text_TextFieldType_ctor()
{
    fl_Object_ctor(this);
    vftable = DAT_142f05200;
    return this;
}
}   // namespace f4m_1423ab9f0

// @f4 0x1423aba10
// Scaleform::GFx::AS3::Classes::fl_text::TextFieldType::TextFieldType   as3_obj_text_textfieldtype.cpp:37
namespace f4m_1423aba20 {
struct Object
{
	void** pVtable;
	char pad08[0x48];
	void** pVtable50;
	void** pVtable58;
};
extern void* DAT_142f05260[];
void AS3_Class_ctor(Object* apThis);
extern void* DAT_142ca0560[];
extern void* DAT_142df60b4[];

Object* fl_text_TextFieldType_ctor_2(Object* apThis)
{
	AS3_Class_ctor(apThis);
	apThis->pVtable = DAT_142f05260;
	apThis->pVtable50 = DAT_142ca0560;
	apThis->pVtable58 = DAT_142df60b4;
	return apThis;
}
}   // namespace f4m_1423aba20

// @f4 0x1423aba50
// Scaleform::GFx::AS3::ClassTraits::fl_text::TextFormat::TextFormat   as3_obj_text_textformat.cpp:815
namespace f4m_1423aba60 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f04760[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_text_TextFormat_ctor();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_text_TextFormat_ctor()
{
    fl_Object_ctor(this);
    vftable = DAT_142f04760;
    return this;
}
}   // namespace f4m_1423aba60

// @f4 0x1423aba80
// Scaleform::GFx::AS3::InstanceTraits::fl_text::TextFormat::TextFormat   as3_obj_text_textformat.cpp:793
namespace f4m_1423aba90 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f046e0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_text_TextFormat_ctor_2();
};
// Base class constructor.
void fl_Object_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_text_TextFormat_ctor_2()
{
    fl_Object_ctor_2(this);
    vftable = DAT_142f046e0;
    return this;
}
}   // namespace f4m_1423aba90

// @f4 0x1423abdb0
// Scaleform::GFx::AS3::ClassTraits::fl_text::TextFormatAlign::TextFormatAlign   as3_obj_text_textformatalign.cpp:61
namespace f4m_1423abdc0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f05330[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_text_TextFormatAlign_ctor();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_text_TextFormatAlign_ctor()
{
    fl_Object_ctor(this);
    vftable = DAT_142f05330;
    return this;
}
}   // namespace f4m_1423abdc0

// @f4 0x1423abde0
// Scaleform::GFx::AS3::Classes::fl_text::TextFormatAlign::TextFormatAlign   as3_obj_text_textformatalign.cpp:39
namespace f4m_1423abdf0 {
struct Object
{
	void** pVtable;
	char pad08[0x48];
	void** pVtable50;
	void** pVtable58;
	void** pVtable60;
	void** pVtable68;
};
extern void* DAT_142f05390[];
void AS3_Class_ctor(Object* apThis);
extern void* DAT_142d149a8[];
extern void* DAT_142f048d0[];
extern void* DAT_142c969bc[];
extern void* DAT_142c969c4[];

Object* fl_text_TextFormatAlign_ctor_2(Object* apThis)
{
	AS3_Class_ctor(apThis);
	apThis->pVtable = DAT_142f05390;
	apThis->pVtable50 = DAT_142d149a8;
	apThis->pVtable58 = DAT_142f048d0;
	apThis->pVtable60 = DAT_142c969bc;
	apThis->pVtable68 = DAT_142c969c4;
	return apThis;
}
}   // namespace f4m_1423abdf0

// @f4 0x1423abe30
// Scaleform::GFx::AS3::ClassTraits::fl_text::TextLineMetrics::TextLineMetrics   as3_obj_text_textlinemetrics.cpp:102
namespace f4m_1423abe40 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f04e20[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_text_TextLineMetrics_ctor();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_text_TextLineMetrics_ctor()
{
    fl_Object_ctor(this);
    vftable = DAT_142f04e20;
    return this;
}
}   // namespace f4m_1423abe40

// @f4 0x1423abe60
// Scaleform::GFx::AS3::InstanceTraits::fl_text::TextLineMetrics::TextLineMetrics   as3_obj_text_textlinemetrics.cpp:80
namespace f4m_1423abe70 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f04da0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_text_TextLineMetrics_ctor_2();
};
// Base class constructor.
void fl_Object_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_text_TextLineMetrics_ctor_2()
{
    fl_Object_ctor_2(this);
    vftable = DAT_142f04da0;
    return this;
}
}   // namespace f4m_1423abe70

// @f4 0x1423abe90
// Scaleform::GFx::AS3::Instances::fl_text::TextLineMetrics::TextLineMetrics   as3_obj_text_textlinemetrics.cpp:43
namespace f4m_1423abea0 {
struct Object
{
	void** pVtable;
	char pad08[0x38];
	unsigned __int64 u40;
	unsigned __int64 u48;
	unsigned __int64 u50;
	unsigned __int64 u58;
	unsigned __int64 u60;
	unsigned __int64 u68;
};
extern void* DAT_142f04d00[];
void fl_Object_ctor_3(Object* apThis);

Object* fl_text_TextLineMetrics_ctor_3(Object* apThis)
{
	fl_Object_ctor_3(apThis);
	apThis->pVtable = DAT_142f04d00;
	apThis->u40 = 0;
	apThis->u48 = 0;
	apThis->u50 = 0;
	apThis->u58 = 0;
	apThis->u60 = 0;
	apThis->u68 = 0;
	return apThis;
}
}   // namespace f4m_1423abea0

// @f4 0x1423abed0
// Scaleform::GFx::AS3::ClassTraits::fl_text::TextRenderer::TextRenderer   as3_obj_text_textrenderer.cpp:76
namespace f4m_1423abee0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f05460[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_text_TextRenderer_ctor();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_text_TextRenderer_ctor()
{
    fl_Object_ctor(this);
    vftable = DAT_142f05460;
    return this;
}
}   // namespace f4m_1423abee0

// @f4 0x1423abf00
// Scaleform::GFx::AS3::Classes::fl_text::TextRenderer::TextRenderer   as3_obj_text_textrenderer.cpp:52
namespace f4m_1423abf10 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f054c0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_text_TextRenderer_ctor_2();
};
// Base class constructor.
void AS3_Class_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_text_TextRenderer_ctor_2()
{
    AS3_Class_ctor(this);
    vftable = DAT_142f054c0;
    return this;
}
}   // namespace f4m_1423abf10

// @f4 0x1423abf30
// Scaleform::GFx::AS3::ClassTraits::fl_text::TextSnapshot::TextSnapshot   as3_obj_text_textsnapshot.cpp:329
namespace f4m_1423abf40 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f056b0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_text_TextSnapshot_ctor();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_text_TextSnapshot_ctor()
{
    fl_Object_ctor(this);
    vftable = DAT_142f056b0;
    return this;
}
}   // namespace f4m_1423abf40

// @f4 0x1423abf60
// Scaleform::GFx::AS3::InstanceTraits::fl_text::TextSnapshot::TextSnapshot   as3_obj_text_textsnapshot.cpp:307
namespace f4m_1423abf70 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f05630[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_text_TextSnapshot_ctor_2();
};
// Base class constructor.
void fl_Object_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_text_TextSnapshot_ctor_2()
{
    fl_Object_ctor_2(this);
    vftable = DAT_142f05630;
    return this;
}
}   // namespace f4m_1423abf70

// @f4 0x1423abf90
// Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot::TextSnapshot   as3_obj_text_textsnapshot.cpp:153
namespace f4m_1423abfa0 {
struct Member40
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x38];
	Member40 k40;
};
void fl_Object_ctor_3(Object* apThis);
extern void* DAT_142f05590[];
void GFx_StaticTextSnapshotData_ctor(void* apThis);

Object* fl_text_TextSnapshot_ctor_3(Object* apThis)
{
	fl_Object_ctor_3(apThis);
	apThis->pVtable = DAT_142f05590;
	GFx_StaticTextSnapshotData_ctor(&apThis->k40);
	return apThis;
}
}   // namespace f4m_1423abfa0

// @f4 0x1423ac030
// Scaleform::ArrayDataBase<Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone>,Scaleform::AllocatorGH<Scaleform::RangeData<Scaleform::GFx::TextField::CSSHolderBase::UrlZone>,2>,Scale   sf_array.h:94
namespace f4m_1423ac040 {
// src: PC_PDB_2019 0x1423ac040
class MemMgr_1423ac040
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
	virtual void Free(void* p);
};

extern MemMgr_1423ac040* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
	class RefCountNTSImpl
	{
	public:
		void Release() const;
	};
}

struct Elem_1423ac040
{
	char m_pad0[0x10];
	Scaleform::RefCountNTSImpl* m_p;
	char m_pad1[8];

	~Elem_1423ac040()
	{
		if (m_p != 0)
			m_p->Release();
	}
};

class Array_1423ac040
{
public:
	Elem_1423ac040* m_pData;
	unsigned __int64 m_uiSize;

	~Array_1423ac040();
};

// src: PC_PDB_2019 0x1423ac040
Array_1423ac040::~Array_1423ac040()
{
	Elem_1423ac040* pData = m_pData;
	unsigned __int64 uiCount = m_uiSize;
	Elem_1423ac040* p = &pData[uiCount - 1];
	if (uiCount != 0)
	{
		do
		{
			p->~Elem_1423ac040();
			--p;
		} while (--uiCount != 0);
	}

	if (m_pData != 0)
	{
		MemMgr_1423ac040& mgr = *Scaleform_Memory_pGlobalHeap;
		mgr.Free(m_pData);
	}
}
}   // namespace f4m_1423ac040

// @f4 0x1423ac0b0
// Scaleform::ConstPtr<Scaleform::Render::Text::ParagraphFormat>::~ConstPtr<Scaleform::Render::Text::ParagraphFormat>
namespace f4m_1423ac0c0 {
// src: reasoned name. Decrements a reference count and releases through a global manager.
void Text_ParagraphFormat_dtor(void* obj);

struct RefObj
{
    uint8_t pad[8];    // 0x00
    int32_t refCount;  // 0x08
};
struct Self { RefObj* obj; };
struct Manager { void** vtbl; };
extern Manager* Scaleform_Memory_pGlobalHeap;

void Scaleform_ConstPtr_dtor(Self* self)
{
    RefObj* o = self->obj;
    if (!o)
        return;
    if (--o->refCount != 0)
        return;
    Text_ParagraphFormat_dtor(o);
    Manager* m = Scaleform_Memory_pGlobalHeap;
    ((void(*)(Manager*, RefObj*))m->vtbl[12])(m, o);
}
}   // namespace f4m_1423ac0c0

// @f4 0x1423ac0f0
// Scaleform::ConstPtr<Scaleform::Render::Text::TextFormat>::~ConstPtr<Scaleform::Render::Text::TextFormat>
namespace f4m_1423ac100 {
extern unsigned __int64 Scaleform_Memory_pGlobalHeap; // Scaleform::Memory::pGlobalHeap // src: PDB 1.10.155

void Text_TextFormat_dtor(void* pObject); // Scaleform::Render::Text::TextFormat::~TextFormat // src: PDB 1.10.155

struct TextFormat
{
    void* vtable;   // 0x00
    int refCount;   // 0x08
};

// Scaleform::ConstPtr<Scaleform::Render::Text::TextFormat>::~ConstPtr // src: PDB 1.10.155
void Scaleform_ConstPtr_dtor_2(TextFormat** thisptr)
{
    TextFormat* object = *thisptr;
    if (object != nullptr && --object->refCount == 0)
    {
        Text_TextFormat_dtor(object);
        void** heap = (void**)Scaleform_Memory_pGlobalHeap;
        void** vtable = (void**)*heap;
        ((void(*)(void*, void*))vtable[0xC])(heap, object);
    }
}
}   // namespace f4m_1423ac100

// @f4 0x1423ac1e0
// Scaleform::HashSetBase<Scaleform::HashNode<Scaleform::GFx::Text::StyleKey,Scaleform::Render::Text::Style *,Scaleform::GFx::Text::StyleHashFunc<Scaleform::GFx::Text::StyleKey> >,Scaleform::HashNode<Sca   sf_hash.h:202
namespace f4m_1423ac1f0 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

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
        virtual void vf50();
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    class String
    {
    public:
        struct DataDesc
        {
            void Release()
            {
                const long old = _InterlockedExchangeAdd(reinterpret_cast<long*>(&RefCount), -1);
                if (old - 1 == 0)
                    Scaleform_Memory_pGlobalHeap->Free(this);
            }

            UPInt Size;
            int RefCount;
            char Data[1];
        };

        struct NoCaseHashFunctor
        {
        };

        ~String() { GetData()->Release(); }
        DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(UPInt)3); }

        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
    };

    class StringLH : public String
    {
    };

    template <class C, class HashF>
    struct StringLH_HashNode
    {
        struct NodeHashF
        {
        };
        struct NodeAltHashF
        {
        };

        StringLH First;
        C Second;
    };

    template <class T, int SID>
    struct AllocatorLH
    {
        static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    };

    template <class C, class HashF>
    class HashsetCachedNodeEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        void Free()
        {
            Value.~C();
            NextInChain = -2;
        }

        SPInt NextInChain;
        UPInt HashValue;
        C Value;
    };

    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    class HashSetBase
    {
    public:
        ~HashSetBase();
        __forceinline void Clear()
        {
            if (pTable)
        {
            UPInt i, n = pTable->SizeMask;
            for (i = 0; i <= n; i++)
            {
                Entry* e = &E(i);
                if (!e->IsEmpty())
                    e->Free();
            }
            Allocator::Free(pTable);
            pTable = 0;
        }
        }

        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        Entry& E(UPInt index)
        {
            return *(((Entry*)(pTable + 1)) + index);
        }

        TableType* pTable;
    };

    namespace Render
    {
        namespace Text
        {
            struct Style;
        }
    }

    namespace GFx
    {
        namespace Text
        {
            struct StyleKey
            {
                int Type;
                StringLH Value;
                UPInt HashValue;
            };

            template <class C>
            class StyleHashFunc
            {
            };
        }
    }

    template <class C, class U, class HashF>
    struct HashNode
    {
        struct NodeHashF
        {
        };
        struct NodeAltHashF
        {
        };

        C First;
        U Second;
    };

    template <class C, class HashF>
    class HashsetNodeEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        void Free()
        {
            Value.~C();
            NextInChain = -2;
        }

        SPInt NextInChain;
        C Value;
    };

    typedef HashNode<GFx::Text::StyleKey, Render::Text::Style*, GFx::Text::StyleHashFunc<GFx::Text::StyleKey> > NodeT;
    typedef HashSetBase<NodeT, NodeT::NodeHashF, NodeT::NodeAltHashF, AllocatorLH<GFx::Text::StyleKey, 325>, HashsetNodeEntry<NodeT, NodeT::NodeHashF> > HashT;

    // src: PC_PDB_2019 0x1423ac1f0
    template <>
    HashT::~HashSetBase()
    {
        Clear();
    }
}
}   // namespace f4m_1423ac1f0

// @f4 0x1423ac370
// Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet> >::~UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::StyleSh   as3_marshalling.h:2156
namespace f4m_1423ac380 {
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

extern void AS3_Value_AssignUnsafe_2(void* target, Object* object);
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
        AS3_Value_AssignUnsafe_2(target, object);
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
}   // namespace f4m_1423ac380

// @f4 0x1423ac410
// Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextFormat> >::~UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextFor   as3_marshalling.h:2156
namespace f4m_1423ac420 {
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

extern void AS3_Value_AssignUnsafe_2(void* target, Object* object);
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
void AS3_UnboxArgV0_dtor_2(Holder* holder)
{
    if (!holder->context->skip) {
        void* target = holder->target;
        Object* object = holder->object;
        if (object) {
            object->refs = (object->refs + 1) & 0x8fbfffff;
        }
        AS3_Value_AssignUnsafe_2(target, object);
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
}   // namespace f4m_1423ac420

// @f4 0x1423ac4b0
// Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextLineMetrics> >::~UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::Te   as3_marshalling.h:2156
namespace f4m_1423ac4c0 {
struct Movie;

// Garbage-collected object: reference count in the low 22 bits of the word at 0x20, flags above.
struct CollectedObject
{
    uint8_t headerData[0x20];
    uint32_t refCount;  // 0x20

    void AddRef() { refCount = (refCount + 1) & 0x8fbfffff; }
};

void AS3_RefCountBaseGC_ReleaseInternal(CollectedObject* object);

// Drops one reference and hands the object to the collector.
inline void ReleaseObject(CollectedObject* object)
{
    if ((object->refCount & 0x3fffff) == 0)
        return;
    --object->refCount;
    AS3_RefCountBaseGC_ReleaseInternal(object);
}

// True when the pointer carries the weak tag in bit 0.
inline bool IsTagged(CollectedObject* object)
{
    return (reinterpret_cast<uintptr_t>(object) & 1) != 0;
}

// Host state; set once the movie is shutting down.
struct MovieHost
{
    uint8_t headerData[0xa8];
    bool shuttingDown;  // 0xa8
};

// Pending notification: the host, the movie to notify and the object it concerns.
struct PendingNotify
{
    MovieHost* host;
    Movie* movie;              // 0x08
    CollectedObject* object;   // 0x10 (tagged pointer)

    void AS3_UnboxArgV0_dtor_3();
};

void AS3_Value_AssignUnsafe_2(Movie* movie, CollectedObject* object);

// Delivers the notification unless the host is shutting down, then drops the object reference.
void PendingNotify::AS3_UnboxArgV0_dtor_3()
{
    if (!host->shuttingDown)
    {
        Movie* target = movie;
        CollectedObject* held = object;
        if (held)
            held->AddRef();
        AS3_Value_AssignUnsafe_2(target, held);
        if (held && !IsTagged(held))
            ReleaseObject(held);
    }
    if (object)
    {
        if (IsTagged(object))
            object = reinterpret_cast<CollectedObject*>(reinterpret_cast<uintptr_t>(object) - 1);
        else
            ReleaseObject(object);
    }
}
}   // namespace f4m_1423ac4c0

// @f4 0x1423ac580
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array>,bool>::~UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array>,bool>
namespace f4m_1423ac590 {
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

extern void AS3_Value_AssignUnsafe_2(void* target, Object* object);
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
void AS3_UnboxArgV1_dtor(Holder* holder)
{
    if (!holder->context->skip) {
        void* target = holder->target;
        Object* object = holder->object;
        if (object) {
            object->refs = (object->refs + 1) & 0x8fbfffff;
        }
        AS3_Value_AssignUnsafe_2(target, object);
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
}   // namespace f4m_1423ac590

// @f4 0x1423ac620
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle>,long>::~UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rect
namespace f4m_1423ac630 {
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

extern void AS3_Value_AssignUnsafe_2(void* target, Object* object);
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
void AS3_UnboxArgV1_dtor_2(Holder* holder)
{
    if (!holder->context->skip) {
        void* target = holder->target;
        Object* object = holder->object;
        if (object) {
            object->refs = (object->refs + 1) & 0x8fbfffff;
        }
        AS3_Value_AssignUnsafe_2(target, object);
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
}   // namespace f4m_1423ac630

// @f4 0x1423ac6c0
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextFormat>,Scaleform::GFx::AS3::Value const &>::~UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx
namespace f4m_1423ac6d0 {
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

extern void AS3_Value_AssignUnsafe_2(void* target, Object* object);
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
void AS3_UnboxArgV1_dtor_3(Holder* holder)
{
    if (!holder->context->skip) {
        void* target = holder->target;
        Object* object = holder->object;
        if (object) {
            object->refs = (object->refs + 1) & 0x8fbfffff;
        }
        AS3_Value_AssignUnsafe_2(target, object);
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
}   // namespace f4m_1423ac6d0

// @f4 0x1423ac760
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextFormat>,long>::~UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::Tex
namespace f4m_1423ac770 {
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

extern void AS3_Value_AssignUnsafe_2(void* target, Object* object);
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
void AS3_UnboxArgV1_dtor_4(Holder* holder)
{
    if (!holder->context->skip) {
        void* target = holder->target;
        Object* object = holder->object;
        if (object) {
            object->refs = (object->refs + 1) & 0x8fbfffff;
        }
        AS3_Value_AssignUnsafe_2(target, object);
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
}   // namespace f4m_1423ac770

// @f4 0x1423ac800
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextLineMetrics>,long>::~UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text
namespace f4m_1423ac810 {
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

extern void AS3_Value_AssignUnsafe_2(void* target, Object* object);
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
void AS3_UnboxArgV1_dtor_5(Holder* holder)
{
    if (!holder->context->skip) {
        void* target = holder->target;
        Object* object = holder->object;
        if (object) {
            object->refs = (object->refs + 1) & 0x8fbfffff;
        }
        AS3_Value_AssignUnsafe_2(target, object);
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
}   // namespace f4m_1423ac810

// @f4 0x1423ac8a0
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::ASString,bool>::~UnboxArgV1<Scaleform::GFx::ASString,bool>
namespace f4m_1423ac8b0 {
struct Source
{
    uint8_t unknown000[0xa8];
    uint8_t unknown0a8;
};

struct Counter
{
    uint8_t unknown000[0x18];
    uint32_t unknown018;
};

struct Object
{
    Source* unknown000;
    void* unknown008;
    Counter* unknown010;
};

void AS3_Value_AssignUnsafe(void* object, Counter** counter);
void GFx_ASStringNode_ReleaseNode(Counter* counter);

void AS3_UnboxArgV1_dtor_6(Object* object)
{
    if (object->unknown000->unknown0a8 == 0)
    {
        AS3_Value_AssignUnsafe(object->unknown008, &object->unknown010);
    }
    Counter* counter = object->unknown010;
    if (--counter->unknown018 == 0)
    {
        GFx_ASStringNode_ReleaseNode(counter);
    }
}
}   // namespace f4m_1423ac8b0

// @f4 0x1423ac8e0
// Scaleform::GFx::AS3::UnboxArgV1<bool,long>::~UnboxArgV1<bool,long>
namespace f4m_1423ac8f0 {
// Stores a boolean into a typed value slot unless the owner is locked (reasoned name kept as FUN_).

struct ValueOwner
{
    void* vtable;
    unsigned long long fields[20];
    bool locked;
};

struct ValuePayload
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
    ValuePayload payload;
};

struct SetBoolContext
{
    ValueOwner* owner;
    ValueSlot* slot;
    bool value;
};

inline void StoreBool(ValueSlot* slot, bool value)
{
    slot->typeFlags = (slot->typeFlags & ~0x1eu) | 1u;
    ValuePayload p;
    p.b = value;
    slot->payload = p;
}

void AS3_UnboxArgV1_dtor_7(SetBoolContext* ctx)
{
    if (!ctx->owner->locked)
    {
        ValueSlot* slot = ctx->slot;
        bool value = ctx->value;
        StoreBool(slot, value);
    }
}
}   // namespace f4m_1423ac8f0

// @f4 0x1423ac930
// Scaleform::GFx::AS3::UnboxArgV2<long,long,Scaleform::GFx::ASString const &>::~UnboxArgV2<long,long,Scaleform::GFx::ASString const &>
namespace f4m_1423ac940 {
// src: PC_PDB_2019 0x1423ac940  UnboxArgV2<...>::~UnboxArgV2
struct Ctx { uint8_t pad[0x18]; int32_t refCount; };
void GFx_ASStringNode_ReleaseNode(Ctx*);
struct Owner { uint8_t pad[0xa8]; uint8_t skip; };
struct Payload { uint32_t value; uint32_t pad04; uint64_t extra; };
struct Target { uint32_t flags; uint8_t pad[0xc]; Payload payload; };
struct Guard {
    Owner* owner; Target* target; uint32_t value; uint32_t pad14;
    uint64_t pad18; Ctx* context;
    void FUN();
};
void Guard::FUN()
{
    Ctx* ctx = context;
    if (--ctx->refCount == 0) GFx_ASStringNode_ReleaseNode(ctx);
    if (!owner->skip) {
        Target* t = target;
        uint32_t v = value;
        uint32_t f = t->flags;
        f = (f & 0xffffffe2) | 2;
        t->flags = f;
        Payload p; p.value = v;
        t->payload = p;
    }
}
}   // namespace f4m_1423ac940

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

// @f4 0x1423ac9d0
// Scaleform::GFx::AS3::UnboxArgV2<Scaleform::GFx::ASString,long,long>::~UnboxArgV2<Scaleform::GFx::ASString,long,long>
namespace f4m_1423ac9e0 {
struct Source
{
    uint8_t unknown000[0xa8];
    uint8_t unknown0a8;
};

struct Counter
{
    uint8_t unknown000[0x18];
    uint32_t unknown018;
};

struct Object
{
    Source* unknown000;
    void* unknown008;
    Counter* unknown010;
};

void AS3_Value_AssignUnsafe(void* object, Counter** counter);
void GFx_ASStringNode_ReleaseNode(Counter* counter);

void AS3_UnboxArgV2_dtor_2(Object* object)
{
    if (object->unknown000->unknown0a8 == 0)
    {
        AS3_Value_AssignUnsafe(object->unknown008, &object->unknown010);
    }
    Counter* counter = object->unknown010;
    if (--counter->unknown018 == 0)
    {
        GFx_ASStringNode_ReleaseNode(counter);
    }
}
}   // namespace f4m_1423ac9e0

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

// @f4 0x1423acb10
// Scaleform::GFx::AS3::UnboxArgV3<Scaleform::GFx::ASString,long,long,bool>::~UnboxArgV3<Scaleform::GFx::ASString,long,long,bool>
namespace f4m_1423acb20 {
struct Source
{
    uint8_t unknown000[0xa8];
    uint8_t unknown0a8;
};

struct Counter
{
    uint8_t unknown000[0x18];
    uint32_t unknown018;
};

struct Object
{
    Source* unknown000;
    void* unknown008;
    Counter* unknown010;
};

void AS3_Value_AssignUnsafe(void* object, Counter** counter);
void GFx_ASStringNode_ReleaseNode(Counter* counter);

void AS3_UnboxArgV3_dtor_2(Object* object)
{
    if (object->unknown000->unknown0a8 == 0)
    {
        AS3_Value_AssignUnsafe(object->unknown008, &object->unknown010);
    }
    Counter* counter = object->unknown010;
    if (--counter->unknown018 == 0)
    {
        GFx_ASStringNode_ReleaseNode(counter);
    }
}
}   // namespace f4m_1423acb20

// @f4 0x1423acb50
// Scaleform::GFx::AS3::ClassTraits::fl_text::AntiAliasType::~AntiAliasType
namespace f4m_1423acb60 {
struct Ref1423acb60 {
    uint8_t pad00[0x20];
    uint32_t refCount;   // 20, low 22 bits
};
// Release a reference that dropped.
void AS3_RefCountBaseGC_ReleaseInternal(Ref1423acb60* ref);

struct Object1423acb60 {
    uint8_t pad00[0xc8];
    uintptr_t handle;   // c8: a pointer, or a tagged count when bit 0 is set
    void fl_text_AntiAliasType_dtor();
};
// Finish the object's release.
void AS3_Traits_dtor(Object1423acb60* object);

void Object1423acb60::fl_text_AntiAliasType_dtor()
{
    uintptr_t value = handle;
    if (value != 0)
    {
        if (value & 1)
        {
            handle = value - 1;
        }
        else
        {
            Ref1423acb60* ref = reinterpret_cast<Ref1423acb60*>(value);
            uint32_t count = ref->refCount;
            if (count & 0x3fffff)
            {
                ref->refCount = count - 1;
                AS3_RefCountBaseGC_ReleaseInternal(ref);
            }
        }
    }
    AS3_Traits_dtor(this);
}
}   // namespace f4m_1423acb60

// @f4 0x1423acbc0
// Scaleform::GFx::AS3::ClassTraits::fl_text::CSMSettings::~CSMSettings
namespace f4m_1423acbd0 {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void AS3_Traits_dtor(HandleOwner* object);
void AS3_RefCountBaseGC_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void fl_text_CSMSettings_dtor(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            AS3_RefCountBaseGC_ReleaseInternal(target);
        }
    }
    AS3_Traits_dtor(object);
}
}   // namespace f4m_1423acbd0

// @f4 0x1423acc40
// Scaleform::GFx::AS3::AvmTextField::CSSHolder::~CSSHolder
namespace f4m_1423acc50 {
uint64_t Scaleform_ArrayDataBase_dtor(uint64_t);
uint64_t AS3_RefCountBaseGC_ReleaseInternal(uint64_t);

extern unsigned char DAT_142f04b50[];

uint64_t AvmTextField_CSSHolder_dtor(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    if (!(value1 == 0)) {
        if (!((static_cast<uint8_t>(value1) & 1) == 0)) {
            *reinterpret_cast<uint64_t*>(arg1 + 0x28) = value1 - 0x1;
            *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142f04b50);
            return Scaleform_ArrayDataBase_dtor(arg1 + 0x8);
        }
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x20);
        if (!((value2 & 0x3fffff) == 0)) {
            *reinterpret_cast<uint32_t*>(value1 + 0x20) = (value2 - 1);
            AS3_RefCountBaseGC_ReleaseInternal(value1);
            *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142f04b50);
            return Scaleform_ArrayDataBase_dtor(arg1 + 0x8);
        }
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142f04b50);
        return Scaleform_ArrayDataBase_dtor(arg1 + 0x8);
    }
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142f04b50);
    return Scaleform_ArrayDataBase_dtor(arg1 + 0x8);
}
}   // namespace f4m_1423acc50

// @f4 0x1423accb0
// Scaleform::GFx::AS3::ClassTraits::fl_text::Font::~Font
namespace f4m_1423accc0 {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void AS3_Traits_dtor(HandleOwner* object);
void AS3_RefCountBaseGC_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void fl_text_Font_dtor(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            AS3_RefCountBaseGC_ReleaseInternal(target);
        }
    }
    AS3_Traits_dtor(object);
}
}   // namespace f4m_1423accc0

// @f4 0x1423acd30
// Scaleform::GFx::AS3::Instances::fl_text::Font::~Font
namespace f4m_1423acd40 {
extern void GFx_ASStringNode_ReleaseNode(void* object);
extern void Scaleform_RefCountImpl_Release(void* object);
extern void AS3_Instance_dtor(void* object);
inline void ReleaseOwnedResource(void* object)
{
    unsigned int* references = reinterpret_cast<unsigned int*>(static_cast<char*>(object) + 0x18);
    if (--*references == 0)
        GFx_ASStringNode_ReleaseNode(object);
}
// src: reasoned name; releases three retained resources and an optional owned object before base cleanup.
void DestroyThreeResourceOwner(void* object)
{
    char* state = static_cast<char*>(object);
    ReleaseOwnedResource(*reinterpret_cast<void**>(state + 0x58));
    ReleaseOwnedResource(*reinterpret_cast<void**>(state + 0x50));
    ReleaseOwnedResource(*reinterpret_cast<void**>(state + 0x48));
    void* owned = *reinterpret_cast<void**>(state + 0x40);
    if (owned)
        Scaleform_RefCountImpl_Release(owned);
    AS3_Instance_dtor(object);
}
}   // namespace f4m_1423acd40

// @f4 0x1423acd80
// Scaleform::GFx::AS3::ClassTraits::fl_text::FontStyle::~FontStyle
namespace f4m_1423acd90 {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void AS3_Traits_dtor(HandleOwner* object);
void AS3_RefCountBaseGC_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void fl_text_FontStyle_dtor(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            AS3_RefCountBaseGC_ReleaseInternal(target);
        }
    }
    AS3_Traits_dtor(object);
}
}   // namespace f4m_1423acd90

// @f4 0x1423acdf0
// Scaleform::GFx::AS3::ClassTraits::fl_text::FontType::~FontType
namespace f4m_1423ace00 {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void AS3_Traits_dtor(HandleOwner* object);
void AS3_RefCountBaseGC_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void fl_text_FontType_dtor(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            AS3_RefCountBaseGC_ReleaseInternal(target);
        }
    }
    AS3_Traits_dtor(object);
}
}   // namespace f4m_1423ace00

// @f4 0x1423ace80
// Scaleform::GFx::AS3::ClassTraits::fl_text::GridFitType::~GridFitType
namespace f4m_1423ace90 {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void AS3_Traits_dtor(HandleOwner* object);
void AS3_RefCountBaseGC_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void fl_text_GridFitType_dtor(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            AS3_RefCountBaseGC_ReleaseInternal(target);
        }
    }
    AS3_Traits_dtor(object);
}
}   // namespace f4m_1423ace90

// @f4 0x1423acef0
// Scaleform::GFx::AS3::ClassTraits::fl_text::StaticText::~StaticText
namespace f4m_1423acf00 {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void AS3_Traits_dtor(HandleOwner* object);
void AS3_RefCountBaseGC_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void fl_text_StaticText_dtor(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            AS3_RefCountBaseGC_ReleaseInternal(target);
        }
    }
    AS3_Traits_dtor(object);
}
}   // namespace f4m_1423acf00

// @f4 0x1423acf70
// Scaleform::GFx::StaticTextSnapshotData::~StaticTextSnapshotData
namespace f4m_1423acf80 {
struct Allocator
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
    virtual void unknown060(void* refCounted);
};

struct Owner
{
    uint8_t unknown000[0x18];
    void* target;
};

extern Allocator* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayDataBase_dtor_2(Owner* object);

void GFx_StaticTextSnapshotData_dtor(Owner* object)
{
    void* target = object->target;
    uintptr_t alignedBits = (uintptr_t)target & ~(uintptr_t)3;
    if (_InterlockedDecrement((long*)(alignedBits + 8)) == 0)
        Scaleform_Memory_pGlobalHeap->unknown060((void*)alignedBits);
    Scaleform_ArrayDataBase_dtor_2(object);
}
}   // namespace f4m_1423acf80

// @f4 0x1423acfe0
// Scaleform::GFx::AS3::ClassTraits::fl_text::StyleSheet::~StyleSheet
namespace f4m_1423acff0 {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void AS3_Traits_dtor(HandleOwner* object);
void AS3_RefCountBaseGC_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void fl_text_StyleSheet_dtor(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            AS3_RefCountBaseGC_ReleaseInternal(target);
        }
    }
    AS3_Traits_dtor(object);
}
}   // namespace f4m_1423acff0

// @f4 0x1423ad050
// Scaleform::GFx::AS3::Instances::fl_text::StyleSheet::~StyleSheet
namespace f4m_1423ad060 {
// fl_text_StyleSheet_dtor_2: runs Text_StyleManager_dtor on its part at +0x58, then fl_events_EventDispatcher_dtor on itself.
// src: reasoned (name unknown)
struct Inner_1423ad060 {
    uint64_t unk00;  // 00

    void Text_StyleManager_dtor();
};

struct Object_1423ad060 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    Inner_1423ad060 part;  // 58

    void fl_events_EventDispatcher_dtor();
    void fl_text_StyleSheet_dtor_2();
};

void Object_1423ad060::fl_text_StyleSheet_dtor_2()
{
    part.Text_StyleManager_dtor();
    fl_events_EventDispatcher_dtor();
}
}   // namespace f4m_1423ad060

// @f4 0x1423ad070
// Scaleform::GFx::AS3::ClassTraits::fl_text::TextColorType::~TextColorType
namespace f4m_1423ad080 {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void AS3_Traits_dtor(HandleOwner* object);
void AS3_RefCountBaseGC_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void fl_text_TextColorType_dtor(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            AS3_RefCountBaseGC_ReleaseInternal(target);
        }
    }
    AS3_Traits_dtor(object);
}
}   // namespace f4m_1423ad080

// @f4 0x1423ad0e0
// Scaleform::GFx::AS3::ClassTraits::fl_text::TextDisplayMode::~TextDisplayMode
namespace f4m_1423ad0f0 {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void AS3_Traits_dtor(HandleOwner* object);
void AS3_RefCountBaseGC_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void fl_text_TextDisplayMode_dtor(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            AS3_RefCountBaseGC_ReleaseInternal(target);
        }
    }
    AS3_Traits_dtor(object);
}
}   // namespace f4m_1423ad0f0

// @f4 0x1423ad150
// Scaleform::GFx::AS3::ClassTraits::fl_text::TextField::~TextField
namespace f4m_1423ad160 {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void AS3_Traits_dtor(HandleOwner* object);
void AS3_RefCountBaseGC_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void fl_text_TextField_dtor(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            AS3_RefCountBaseGC_ReleaseInternal(target);
        }
    }
    AS3_Traits_dtor(object);
}
}   // namespace f4m_1423ad160

// @f4 0x1423ad1d0
// Scaleform::GFx::AS3::ClassTraits::fl_text::TextFieldAutoSize::~TextFieldAutoSize
namespace f4m_1423ad1e0 {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void AS3_Traits_dtor(HandleOwner* object);
void AS3_RefCountBaseGC_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void fl_text_TextFieldAutoSize_dtor(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            AS3_RefCountBaseGC_ReleaseInternal(target);
        }
    }
    AS3_Traits_dtor(object);
}
}   // namespace f4m_1423ad1e0

// @f4 0x1423ad240
// Scaleform::GFx::AS3::ClassTraits::fl_text::TextFieldType::~TextFieldType
namespace f4m_1423ad250 {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void AS3_Traits_dtor(HandleOwner* object);
void AS3_RefCountBaseGC_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void fl_text_TextFieldType_dtor(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            AS3_RefCountBaseGC_ReleaseInternal(target);
        }
    }
    AS3_Traits_dtor(object);
}
}   // namespace f4m_1423ad250

// @f4 0x1423ad2b0
// Scaleform::GFx::AS3::ClassTraits::fl_text::TextFormat::~TextFormat
namespace f4m_1423ad2c0 {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void AS3_Traits_dtor(HandleOwner* object);
void AS3_RefCountBaseGC_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void fl_text_TextFormat_dtor(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            AS3_RefCountBaseGC_ReleaseInternal(target);
        }
    }
    AS3_Traits_dtor(object);
}
}   // namespace f4m_1423ad2c0

// @f4 0x1423ad320
// Scaleform::GFx::AS3::Instances::fl_text::TextFormat::~TextFormat
namespace f4m_1423ad330 {
struct Self_1423ad7e0;

struct Value_1423ad330
{
    uint32_t flags;       
    uint8_t unk04[0x1c];  
};

void AS3_Value_ReleaseWeakRef(Value_1423ad330* value);
void AS3_Value_ReleaseInternal(Value_1423ad330* value);

static inline void releaseValue_1423ad330(Value_1423ad330* value)
{
    uint32_t flags = value->flags;
    int32_t type = (int32_t)(flags & 0x1f);
    if (type > 9)
    {
        if ((uint8_t)(flags >> 9) & 1)
            AS3_Value_ReleaseWeakRef(value);
        else
            AS3_Value_ReleaseInternal(value);
    }
}

struct RefObject_1423ad330
{
    uint64_t unk00;     
    uint64_t unk08;     
    uint64_t unk10;     
    uint64_t unk18;     
    uint32_t refCount;  
};

void AS3_RefCountBaseGC_ReleaseInternal(RefObject_1423ad330* object);

struct TextFormat_1423ad330
{
    uint8_t unk00[0x40];       
    Value_1423ad330 value40;   
    Value_1423ad330 value60;   
    Value_1423ad330 value80;   
    Value_1423ad330 valuea0;   
    Value_1423ad330 valuec0;   
    Value_1423ad330 valuee0;   
    Value_1423ad330 value100;  
    Value_1423ad330 value120;  
    Value_1423ad330 value140;  
    Value_1423ad330 value160;  
    Value_1423ad330 value180;  
    Value_1423ad330 value1a0;  
    Value_1423ad330 value1c0;  
    Value_1423ad330 value1e0;  
    uintptr_t weakTarget;      
    Value_1423ad330 value208;  
    Value_1423ad330 value228;  
    Value_1423ad330 value248;  
};
void AS3_Instance_dtor(Self_1423ad7e0*);

void fl_text_TextFormat_dtor_2(TextFormat_1423ad330* self)
{
    releaseValue_1423ad330(&self->value248);
    releaseValue_1423ad330(&self->value228);
    releaseValue_1423ad330(&self->value208);

    uintptr_t target = self->weakTarget;
    if (target != 0)
    {
        if ((target & 1) != 0)
        {
            self->weakTarget = target - 1;
        }
        else
        {
            RefObject_1423ad330* object = (RefObject_1423ad330*)target;
            uint32_t count = object->refCount;
            if ((count & 0x3fffff) != 0)
            {
                object->refCount = count - 1;
                AS3_RefCountBaseGC_ReleaseInternal(object);
            }
        }
    }

    releaseValue_1423ad330(&self->value1e0);
    releaseValue_1423ad330(&self->value1c0);
    releaseValue_1423ad330(&self->value1a0);
    releaseValue_1423ad330(&self->value180);
    releaseValue_1423ad330(&self->value160);
    releaseValue_1423ad330(&self->value140);
    releaseValue_1423ad330(&self->value120);
    releaseValue_1423ad330(&self->value100);
    releaseValue_1423ad330(&self->valuee0);
    releaseValue_1423ad330(&self->valuec0);
    releaseValue_1423ad330(&self->valuea0);
    releaseValue_1423ad330(&self->value80);
    releaseValue_1423ad330(&self->value60);
    releaseValue_1423ad330(&self->value40);

    AS3_Instance_dtor((Self_1423ad7e0*)self);
}
}   // namespace f4m_1423ad330

// @f4 0x1423ad600
// Scaleform::GFx::AS3::ClassTraits::fl_text::TextFormatAlign::~TextFormatAlign
namespace f4m_1423ad610 {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void AS3_Traits_dtor(HandleOwner* object);
void AS3_RefCountBaseGC_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void fl_text_TextFormatAlign_dtor(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            AS3_RefCountBaseGC_ReleaseInternal(target);
        }
    }
    AS3_Traits_dtor(object);
}
}   // namespace f4m_1423ad610

// @f4 0x1423ad670
// Scaleform::GFx::AS3::ClassTraits::fl_text::TextLineMetrics::~TextLineMetrics
namespace f4m_1423ad680 {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void AS3_Traits_dtor(HandleOwner* object);
void AS3_RefCountBaseGC_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void fl_text_TextLineMetrics_dtor(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            AS3_RefCountBaseGC_ReleaseInternal(target);
        }
    }
    AS3_Traits_dtor(object);
}
}   // namespace f4m_1423ad680

// @f4 0x1423ad6f0
// Scaleform::GFx::AS3::ClassTraits::fl_text::TextRenderer::~TextRenderer
namespace f4m_1423ad700 {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void AS3_Traits_dtor(HandleOwner* object);
void AS3_RefCountBaseGC_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void fl_text_TextRenderer_dtor(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            AS3_RefCountBaseGC_ReleaseInternal(target);
        }
    }
    AS3_Traits_dtor(object);
}
}   // namespace f4m_1423ad700

// @f4 0x1423ad760
// Scaleform::GFx::AS3::ClassTraits::fl_text::TextSnapshot::~TextSnapshot
namespace f4m_1423ad770 {
// Object that holds a tagged handle at offset 0xc8.
struct HandleOwner {
    uint8_t leadingBytes[0xc8];
    uintptr_t handle;
};

// Reference-counted target of a handle; the count sits at offset 0x20.
struct HandleTarget {
    uint8_t leadingBytes[0x20];
    uint32_t refCount;
};

void AS3_Traits_dtor(HandleOwner* object);
void AS3_RefCountBaseGC_ReleaseInternal(HandleTarget* target);

// Releases the handle held by the object, then runs the object's follow-up routine.
void fl_text_TextSnapshot_dtor(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            AS3_Traits_dtor(object);
            return;
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            AS3_RefCountBaseGC_ReleaseInternal(target);
        }
    }
    AS3_Traits_dtor(object);
}
}   // namespace f4m_1423ad770

// @f4 0x1423ad7d0
// Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot::~TextSnapshot
namespace f4m_1423ad7e0 {
struct Manager_1423ad7e0 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
};

extern Manager_1423ad7e0* Scaleform_Memory_pGlobalHeap;

struct RefTarget_1423ad7e0 {
    void* unk00;               
    long refCount;             
};

struct Self_1423ad7e0 {
    void* unk00;               
    void* unk08;               
    void* unk10;               
    void* unk18;               
    void* unk20;               
    void* unk28;               
    void* unk30;               
    void* unk38;               
    uint64_t unk40;            
    void* unk48;               
    void* unk50;               
    uintptr_t taggedRef;       
};

void Scaleform_ArrayDataBase_dtor_2(void* self);
void AS3_Instance_dtor(Self_1423ad7e0* self);

void fl_text_TextSnapshot_dtor_2(Self_1423ad7e0* self)
{
    RefTarget_1423ad7e0* target = (RefTarget_1423ad7e0*)(self->taggedRef & ~3ull);
    void* slot = &self->unk40;
    if (_InterlockedDecrement(&target->refCount) == 0) {
        Scaleform_Memory_pGlobalHeap->unk60();
    }
    Scaleform_ArrayDataBase_dtor_2(slot);
    AS3_Instance_dtor(self);
}
}   // namespace f4m_1423ad7e0

// @f4 0x1423ad850
// Scaleform::ConstPtr<Scaleform::Render::Text::ParagraphFormat>::operator=
namespace f4m_1423ad860 {
// Scaleform::ConstPtr<Scaleform::Render::Text::ParagraphFormat>::operator= // src: PDB 1.10.155

struct Scaleform_Render_Text_ParagraphFormat // src: PDB 1.10.155
{
    void *vtable;       // +0x0
    int RefCount;       // +0x8
};

struct ConstPtr_ParagraphFormat // src: PDB 1.10.155
{
    Scaleform_Render_Text_ParagraphFormat *pObject;
};

typedef void (__fastcall *FreeFunc)(void *heap, void *pObj);

struct Scaleform_Memory_Heap // src: reasoned
{
    void *vtable;
};

extern void __fastcall Text_ParagraphFormat_dtor(Scaleform_Render_Text_ParagraphFormat *pObj);
extern Scaleform_Memory_Heap *Scaleform_Memory_pGlobalHeap;

ConstPtr_ParagraphFormat *__fastcall Scaleform_ConstPtr_op_assign(
    ConstPtr_ParagraphFormat *thisPtr,
    const ConstPtr_ParagraphFormat *__that)
{
    if (__that->pObject != nullptr)
        ++__that->pObject->RefCount;
    Scaleform_Render_Text_ParagraphFormat *pObject = thisPtr->pObject;
    if (thisPtr->pObject != nullptr && --pObject->RefCount == 0)
    {
        Text_ParagraphFormat_dtor(pObject);
        FreeFunc freeFn = (FreeFunc)((void **)Scaleform_Memory_pGlobalHeap->vtable)[0x60 / 8];
        freeFn(Scaleform_Memory_pGlobalHeap, pObject);
    }
    thisPtr->pObject = __that->pObject;
    return thisPtr;
}
}   // namespace f4m_1423ad860

// @f4 0x1423ad8b0
// Scaleform::ConstPtr<Scaleform::Render::Text::TextFormat>::operator=
namespace f4m_1423ad8c0 {
struct Heap_1423ad8c0
{
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);   // 0x60
};

struct Object_1423ad8c0
{
    uint64_t pad;
    uint32_t refCount;
};

extern Heap_1423ad8c0* Scaleform_Memory_pGlobalHeap;

void Text_TextFormat_dtor(Object_1423ad8c0* object);

struct Ref_1423ad8c0
{
    Object_1423ad8c0* ptr;
    Ref_1423ad8c0* Scaleform_ConstPtr_op_assign_2(Ref_1423ad8c0* other);
};

Ref_1423ad8c0* Ref_1423ad8c0::Scaleform_ConstPtr_op_assign_2(Ref_1423ad8c0* other)
{
    Object_1423ad8c0* p = other->ptr;
    if (p)
        ++p->refCount;
    Object_1423ad8c0* old = ptr;
    if (old && --old->refCount == 0) {
        Text_TextFormat_dtor(old);
        Scaleform_Memory_pGlobalHeap->Free(old);
    }
    ptr = other->ptr;
    return this;
}
}   // namespace f4m_1423ad8c0

// @f4 0x1423ad910
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet>::operator=   as3_abc_type.h:193
namespace f4m_1423ad920 {
// Object whose reference count and flag bits share one word at offset 0x20.
struct CountedObject {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint32_t refCountAndFlags;
};

// Handle holding one counted object, or a tagged value that is not a counted object.
struct CountedHandle {
    CountedObject* object;
};

// Releases the reference held on an object (out of line).
void AS3_RefCountBaseGC_ReleaseInternal(CountedObject* object);

// Copy-assigns a handle: retains the new object, releases the old one unless it is tagged, then stores the new pointer.
CountedHandle* AS3_SPtr_op_assign(CountedHandle* destination, const CountedHandle* source) {
    if (source != destination) {
        CountedObject* newObject = source->object;
        if (newObject) {
            newObject->refCountAndFlags = (newObject->refCountAndFlags + 1) & 0x8fbfffff;
        }
        CountedObject* previous = destination->object;
        if (previous) {
            if (reinterpret_cast<uintptr_t>(previous) & 1) {
                destination->object = reinterpret_cast<CountedObject*>(reinterpret_cast<uintptr_t>(previous) - 1);
            } else {
                uint32_t count = previous->refCountAndFlags;
                if (count & 0x3fffff) {
                    previous->refCountAndFlags = count - 1;
                    AS3_RefCountBaseGC_ReleaseInternal(previous);
                }
            }
        }
        destination->object = source->object;
    }
    return destination;
}
}   // namespace f4m_1423ad920

// @f4 0x1423ad990
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextFormat>::operator=   as3_abc_type.h:193
namespace f4m_1423ad9a0 {
// Object whose reference count and flag bits share one word at offset 0x20.
struct CountedObject {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint32_t refCountAndFlags;
};

// Handle holding one counted object, or a tagged value that is not a counted object.
struct CountedHandle {
    CountedObject* object;
};

// Releases the reference held on an object (out of line).
void AS3_RefCountBaseGC_ReleaseInternal(CountedObject* object);

// Copy-assigns a handle: retains the new object, releases the old one unless it is tagged, then stores the new pointer.
CountedHandle* AS3_SPtr_op_assign_2(CountedHandle* destination, const CountedHandle* source) {
    if (source != destination) {
        CountedObject* newObject = source->object;
        if (newObject) {
            newObject->refCountAndFlags = (newObject->refCountAndFlags + 1) & 0x8fbfffff;
        }
        CountedObject* previous = destination->object;
        if (previous) {
            if (reinterpret_cast<uintptr_t>(previous) & 1) {
                destination->object = reinterpret_cast<CountedObject*>(reinterpret_cast<uintptr_t>(previous) - 1);
            } else {
                uint32_t count = previous->refCountAndFlags;
                if (count & 0x3fffff) {
                    previous->refCountAndFlags = count - 1;
                    AS3_RefCountBaseGC_ReleaseInternal(previous);
                }
            }
        }
        destination->object = source->object;
    }
    return destination;
}
}   // namespace f4m_1423ad9a0

// @f4 0x1423addf0
// Scaleform::HashNode<Scaleform::GFx::Text::StyleKey,Scaleform::Render::Text::Style *,Scaleform::GFx::Text::StyleHashFunc<Scaleform::GFx::Text::StyleKey> >::`scalar deleting destructor'
namespace f4m_1423ade00 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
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
    virtual void vf12(Object2*);
};


extern Object3* Scaleform_Memory_pGlobalHeap;
void op_delete(Object*);

Object* Scaleform_HashNode_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    Object2* sub = (Object2*)(((unsigned __int64)apArg1->m8) & 0xfffffffffffffffc);
    if (_InterlockedDecrement((long*)&sub->m8) == 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(sub);
    }
    if ((apArg2 & 1) != 0)
    {
        op_delete(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1423ade00

// @f4 0x1423ade40
// Scaleform::GFx::AS3::ClassTraits::fl_text::AntiAliasType::`scalar deleting destructor'
namespace f4m_1423ade50 {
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
Object* fl_text_AntiAliasType_scalar_deleting_destructor(Object* object, uint32_t flags)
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
}   // namespace f4m_1423ade50

// @f4 0x1423adeb0
// Scaleform::GFx::AS3::Classes::fl_text::AntiAliasType::`scalar deleting destructor'
namespace f4m_1423adec0 {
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

void* fl_text_AntiAliasType_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423adec0

// @f4 0x1423adef0
// Scaleform::GFx::AS3::ClassTraits::fl_text::CSMSettings::`scalar deleting destructor'
namespace f4m_1423adf00 {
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
Object* fl_text_CSMSettings_scalar_deleting_destructor(Object* object, uint32_t flags)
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
}   // namespace f4m_1423adf00

// @f4 0x1423adf60
// Scaleform::GFx::AS3::InstanceTraits::fl_text::CSMSettings::`scalar deleting destructor'
namespace f4m_1423adf70 {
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
void* Owner_Destroy_1423adf70(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1423adf70

// @f4 0x1423adfa0
// Scaleform::GFx::AS3::Instances::fl_text::CSMSettings::`scalar deleting destructor'
namespace f4m_1423adfb0 {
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
void AS3_Instance_dtor(void* apThis);

void* fl_text_CSMSettings_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	AS3_Instance_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423adfb0

// @f4 0x1423adfe0
// Scaleform::GFx::AS3::AvmTextField::CSSHolder::`scalar deleting destructor'
namespace f4m_1423adff0 {
// Releases the pointed-to shared object.  src: reasoned name
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(void* p);

// Destroys the member at +8.  src: reasoned name
extern "C" void Scaleform_ArrayDataBase_dtor(void* member);

// Vtable installed by this destructor.  src: RTTI (class key)
extern "C" char DAT_142f04b50[];

// Allocator singleton used for the deleting destructor.  src: reasoned name
extern "C" void* Scaleform_Memory_pGlobalHeap;

// Allocator vtable: the release slot is at +0x60.  src: reasoned name
struct ManagerVtbl {
    void* pad000[12];
    void (*release)(void* self, void* obj);     // +0x60
};

struct Manager {
    ManagerVtbl* vtable;
};

// Object destroyed here.  src: reasoned name
struct Obj {
    void* vtable;       // +0
    char pad008[0x20];
    void* ptr28;        // +0x28
};

// Scalar deleting destructor.  src: reasoned name
void* AvmTextField_CSSHolder_scalar_deleting_destructor(Obj* self, uint32_t flags)
{
    void* p = self->ptr28;
    if (p) {
        if ((uintptr_t)p & 1) {
            self->ptr28 = (char*)p - 1;
        } else {
            uint32_t count = *(uint32_t*)((char*)p + 0x20);
            if (count & 0x3fffff) {
                *(uint32_t*)((char*)p + 0x20) = count - 1;
                AS3_RefCountBaseGC_ReleaseInternal(p);
            }
        }
    }

    *(void**)self = DAT_142f04b50;
    Scaleform_ArrayDataBase_dtor((char*)self + 8);

    if (flags & 1) {
        Manager* mgr = (Manager*)Scaleform_Memory_pGlobalHeap;
        mgr->vtable->release(mgr, self);
    }
    return self;
}
}   // namespace f4m_1423adff0

// @f4 0x1423ae060
// Scaleform::GFx::TextField::CSSHolderBase::`scalar deleting destructor'
namespace f4m_1423ae070 {
struct Object;
class Type_146577eb0;

struct Member8_Object
{
	char data[0x8];
};

struct Object
{
	char* p0;
	Member8_Object k8;
};

class Type_146577eb0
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
	virtual void V12(Object*);
};

extern char DAT_142f04b50[];
extern Type_146577eb0* Scaleform_Memory_pGlobalHeap;
void Scaleform_ArrayDataBase_dtor(void*);

Object* TextField_CSSHolderBase_scalar_deleting_destructor(Object* apThis, unsigned int auiArg1)
{
	apThis->p0 = DAT_142f04b50;
	Scaleform_ArrayDataBase_dtor(&apThis->k8);
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	Scaleform_Memory_pGlobalHeap->V12(apThis);
	}
	return apThis;
}
}   // namespace f4m_1423ae070

// @f4 0x1423ae0b0
// Scaleform::GFx::AS3::ClassTraits::fl_text::Font::`scalar deleting destructor'
namespace f4m_1423ae0c0 {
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
Object* fl_text_Font_scalar_deleting_destructor(Object* object, uint32_t flags)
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
}   // namespace f4m_1423ae0c0

// @f4 0x1423ae120
// Scaleform::GFx::AS3::Classes::fl_text::Font::`scalar deleting destructor'
namespace f4m_1423ae130 {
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

void* fl_text_Font_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423ae130

// @f4 0x1423ae160
// Scaleform::GFx::AS3::InstanceTraits::fl_text::Font::`scalar deleting destructor'
namespace f4m_1423ae170 {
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
void* Owner_Destroy_1423ae170(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1423ae170

// @f4 0x1423ae1a0
// Scaleform::GFx::AS3::Instances::fl_text::Font::`scalar deleting destructor'
namespace f4m_1423ae1b0 {
class MemoryHeap_1423ae1b0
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

extern MemoryHeap_1423ae1b0* Scaleform_Memory_pGlobalHeap;

namespace Scaleform { namespace GFx {

struct ASStringNode
{
    void ReleaseNode() throw();
    char pad00[0x18];
    int32_t RefCount;           // 0x18
};

struct ASString
{
    ~ASString() throw()
    {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0)
            node->ReleaseNode();
    }
    ASStringNode* pNode;
};

} }

using Scaleform::GFx::ASString;

struct RenderFont_1423ae1b0;
void Scaleform_RefCountImpl_Release(RenderFont_1423ae1b0* font);   // Scaleform::RefCountVImpl::Release

// Stand-in for Instances::fl::Object; its destructor is AS3_Instance_dtor.
class Object_FUN_14206c290
{
public:
    ~Object_FUN_14206c290() throw();
    char pad00[0x40];
};

struct FontPtr_1423ae1b0
{
    ~FontPtr_1423ae1b0() throw()
    {
        if (pObject)
            Scaleform_RefCountImpl_Release(pObject);
    }
    RenderFont_1423ae1b0* pObject;
};

class Font_1423ae1b0 : public Object_FUN_14206c290
{
public:

    static void operator delete(void* memory)
    {
        Scaleform_Memory_pGlobalHeap->Free(memory);
    }

    void* fl_text_Font_scalar_deleting_destructor_3(uint32_t flags);

    FontPtr_1423ae1b0 pFont;        // 0x40
    ASString fontName;              // 0x48
    ASString fontStyle;             // 0x50
    ASString fontType;              // 0x58
};

void* Font_1423ae1b0::fl_text_Font_scalar_deleting_destructor_3(uint32_t flags)
{
    this->Font_1423ae1b0::~Font_1423ae1b0();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1423ae1b0

// @f4 0x1423ae220
// Scaleform::GFx::AS3::ClassTraits::fl_text::FontStyle::`scalar deleting destructor'
namespace f4m_1423ae230 {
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
Object* fl_text_FontStyle_scalar_deleting_destructor(Object* object, uint32_t flags)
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
}   // namespace f4m_1423ae230

// @f4 0x1423ae290
// Scaleform::GFx::AS3::Classes::fl_text::FontStyle::`scalar deleting destructor'
namespace f4m_1423ae2a0 {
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

void* fl_text_FontStyle_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423ae2a0

// @f4 0x1423ae2d0
// Scaleform::GFx::AS3::ClassTraits::fl_text::FontType::`scalar deleting destructor'
namespace f4m_1423ae2e0 {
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
Object* fl_text_FontType_scalar_deleting_destructor(Object* object, uint32_t flags)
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
}   // namespace f4m_1423ae2e0

// @f4 0x1423ae340
// Scaleform::GFx::AS3::Classes::fl_text::FontType::`scalar deleting destructor'
namespace f4m_1423ae350 {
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

void* fl_text_FontType_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423ae350

// @f4 0x1423ae380
// `Scaleform::GFx::AS3::Classes::fl_text::Font::enumerateFonts'::`2'::FontsVisitor::`scalar deleting destructor'
namespace f4m_1423ae390 {
extern void* DAT_142eca150[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** f_2_FontsVisitor_scalar_deleting_destructor(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_142eca150;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_1423ae390

// @f4 0x1423ae3b0
// Scaleform::GFx::StaticTextSnapshotData::GlyphVisitor::`scalar deleting destructor'
namespace f4m_1423ae3c0 {
extern void* DAT_142f042e0[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** StaticTextSnapshotData_GlyphVisitor_scalar_deleting_destructor(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_142f042e0;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_1423ae3c0

// @f4 0x1423ae3e0
// Scaleform::GFx::AS3::ClassTraits::fl_text::GridFitType::`scalar deleting destructor'
namespace f4m_1423ae3f0 {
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
Object* fl_text_GridFitType_scalar_deleting_destructor(Object* object, uint32_t flags)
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
}   // namespace f4m_1423ae3f0

// @f4 0x1423ae450
// Scaleform::GFx::AS3::Classes::fl_text::GridFitType::`scalar deleting destructor'
namespace f4m_1423ae460 {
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

void* fl_text_GridFitType_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423ae460

// @f4 0x1423ae490
// Scaleform::GFx::AS3::ClassTraits::fl_text::StaticText::`scalar deleting destructor'
namespace f4m_1423ae4a0 {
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
Object* fl_text_StaticText_scalar_deleting_destructor(Object* object, uint32_t flags)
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
}   // namespace f4m_1423ae4a0

// @f4 0x1423ae500
// Scaleform::GFx::AS3::InstanceTraits::fl_text::StaticText::`scalar deleting destructor'
namespace f4m_1423ae510 {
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
void* Owner_Destroy_1423ae510(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1423ae510

// @f4 0x1423ae540
// Scaleform::GFx::AS3::Instances::fl_text::StaticText::`scalar deleting destructor'
namespace f4m_1423ae550 {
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
void fl_display_DisplayObject_dtor(void* apThis);

void* fl_text_StaticText_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	fl_display_DisplayObject_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423ae550

// @f4 0x1423ae5e0
// Scaleform::GFx::Text::StyleManager::`scalar deleting destructor'
namespace f4m_1423ae5f0 {
void Text_StyleManager_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* Text_StyleManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    Text_StyleManager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1423ae5f0

// @f4 0x1423ae610
// Scaleform::Render::Text::StyleManagerBase::`scalar deleting destructor'
namespace f4m_1423ae620 {
extern void* DAT_142f04480[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** Text_StyleManagerBase_scalar_deleting_destructor(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_142f04480;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_1423ae620

// @f4 0x1423ae640
// Scaleform::GFx::AS3::ClassTraits::fl_text::StyleSheet::`scalar deleting destructor'
namespace f4m_1423ae650 {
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
Object* fl_text_StyleSheet_scalar_deleting_destructor(Object* object, uint32_t flags)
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
}   // namespace f4m_1423ae650

// @f4 0x1423ae6b0
// Scaleform::GFx::AS3::InstanceTraits::fl_text::StyleSheet::`scalar deleting destructor'
namespace f4m_1423ae6c0 {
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
void* Owner_Destroy_1423ae6c0(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1423ae6c0

// @f4 0x1423ae6f0
// Scaleform::GFx::AS3::Instances::fl_text::StyleSheet::`scalar deleting destructor'
namespace f4m_1423ae700 {
struct Object;
class Type_146577eb0;

struct Member58_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x58];
	Member58_Object k58;
};

class Type_146577eb0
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
	virtual void V12(Object*);
};

extern Type_146577eb0* Scaleform_Memory_pGlobalHeap;
void Text_StyleManager_dtor(void*);
void fl_events_EventDispatcher_dtor(Object*);

Object* fl_text_StyleSheet_scalar_deleting_destructor_2(Object* apThis, unsigned int auiArg1)
{
	Text_StyleManager_dtor(&apThis->k58);
	fl_events_EventDispatcher_dtor(apThis);
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	Scaleform_Memory_pGlobalHeap->V12(apThis);
	}
	return apThis;
}
}   // namespace f4m_1423ae700

// @f4 0x1423ae740
// Scaleform::GFx::AS3::ClassTraits::fl_text::TextColorType::`scalar deleting destructor'
namespace f4m_1423ae750 {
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
Object* fl_text_TextColorType_scalar_deleting_destructor(Object* object, uint32_t flags)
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
}   // namespace f4m_1423ae750

// @f4 0x1423ae7b0
// Scaleform::GFx::AS3::Classes::fl_text::TextColorType::`scalar deleting destructor'
namespace f4m_1423ae7c0 {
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

void* fl_text_TextColorType_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423ae7c0

// @f4 0x1423ae7f0
// Scaleform::GFx::AS3::ClassTraits::fl_text::TextDisplayMode::`scalar deleting destructor'
namespace f4m_1423ae800 {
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
Object* fl_text_TextDisplayMode_scalar_deleting_destructor(Object* object, uint32_t flags)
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
}   // namespace f4m_1423ae800

// @f4 0x1423ae860
// Scaleform::GFx::AS3::Classes::fl_text::TextDisplayMode::`scalar deleting destructor'
namespace f4m_1423ae870 {
// The Scaleform global memory heap; only the slot this file needs is named.
class ScaleformMemoryHeap {
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void Free(void* block);  // 12
};

extern ScaleformMemoryHeap* Scaleform_Memory_pGlobalHeap;  // Scaleform::Memory::pGlobalHeap

struct ScaleformAS3Object;

void AS3_Class_dtor(ScaleformAS3Object* object) throw();  // base class destructor

// src: reasoned; the class has no RTTI, so the placeholder name stays.
// Scalar deleting destructor: runs the base destructor, then frees the block from the Scaleform heap.
ScaleformAS3Object* fl_text_TextDisplayMode_scalar_deleting_destructor_2(ScaleformAS3Object* object, unsigned int flags)
{
    AS3_Class_dtor(object);
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1423ae870

// @f4 0x1423ae8a0
// Scaleform::GFx::AS3::ClassTraits::fl_text::TextField::`scalar deleting destructor'
namespace f4m_1423ae8b0 {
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

// The library's memory heap.
class MemoryHeap {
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
    virtual void Free(void* block);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct ScriptInstance {
    ~ScriptInstance()
    {
        reference.Release();
        AS3_Traits_dtor();
    }

    void AS3_Traits_dtor();
    ScriptInstance* fl_text_TextField_scalar_deleting_destructor(uint32_t flags);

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

// Destroys the instance (its reference at 0xC8, then the base class's teardown) and, when bit 0 of `flags` is set,
// returns its memory to the global heap; returns the instance's address.
ScriptInstance* ScriptInstance::fl_text_TextField_scalar_deleting_destructor(uint32_t flags)
{
    this->~ScriptInstance();
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(this);
    }
    return this;
}
}   // namespace f4m_1423ae8b0

// @f4 0x1423ae910
// Scaleform::GFx::AS3::InstanceTraits::fl_text::TextField::`scalar deleting destructor'
namespace f4m_1423ae920 {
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
void* Owner_Destroy_1423ae920(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1423ae920

// @f4 0x1423ae950
// Scaleform::GFx::AS3::Instances::fl_text::TextField::`scalar deleting destructor'
namespace f4m_1423ae960 {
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
void fl_display_InteractiveObject_dtor(void* apThis);

void* fl_text_TextField_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	fl_display_InteractiveObject_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423ae960

// @f4 0x1423ae990
// Scaleform::GFx::AS3::ClassTraits::fl_text::TextFieldAutoSize::`scalar deleting destructor'
namespace f4m_1423ae9a0 {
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
Object* fl_text_TextFieldAutoSize_scalar_deleting_destructor(Object* object, uint32_t flags)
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
}   // namespace f4m_1423ae9a0

// @f4 0x1423aea00
// Scaleform::GFx::AS3::Classes::fl_text::TextFieldAutoSize::`scalar deleting destructor'
namespace f4m_1423aea10 {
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

void* fl_text_TextFieldAutoSize_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423aea10

// @f4 0x1423aea40
// Scaleform::GFx::AS3::ClassTraits::fl_text::TextFieldType::`scalar deleting destructor'
namespace f4m_1423aea50 {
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
Object* fl_text_TextFieldType_scalar_deleting_destructor(Object* object, uint32_t flags)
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
}   // namespace f4m_1423aea50

// @f4 0x1423aeab0
// Scaleform::GFx::AS3::Classes::fl_text::TextFieldType::`scalar deleting destructor'
namespace f4m_1423aeac0 {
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

void* fl_text_TextFieldType_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423aeac0

// @f4 0x1423aeaf0
// Scaleform::GFx::AS3::ClassTraits::fl_text::TextFormat::`scalar deleting destructor'
namespace f4m_1423aeb00 {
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
Object* fl_text_TextFormat_scalar_deleting_destructor(Object* object, uint32_t flags)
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
}   // namespace f4m_1423aeb00

// @f4 0x1423aeb60
// Scaleform::GFx::AS3::InstanceTraits::fl_text::TextFormat::`scalar deleting destructor'
namespace f4m_1423aeb70 {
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
void* Owner_Destroy_1423aeb70(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1423aeb70

// @f4 0x1423aeba0
// Scaleform::GFx::AS3::Instances::fl_text::TextFormat::`scalar deleting destructor'
namespace f4m_1423aebb0 {
// Scaleform::GFx::AS3::Instances::fl_text::TextFormat::`scalar deleting destructor' // src: PDB 1.10.155

extern unsigned __int64 Scaleform_Memory_pGlobalHeap; // Scaleform::Memory::pGlobalHeap // src: PDB 1.10.155

void __fastcall fl_text_TextFormat_dtor_2(void *thisPtr); // Scaleform::GFx::AS3::Instances::fl_text::TextFormat::~TextFormat // src: PDB 1.10.155

void * __fastcall fl_text_TextFormat_scalar_deleting_destructor_2(void *thisPtr, int shouldFree) // src: PDB 1.10.155
{
    fl_text_TextFormat_dtor_2(thisPtr);
    if ((shouldFree & 1) != 0)
    {
        void *heapPtr = (void *)Scaleform_Memory_pGlobalHeap;
        void **vtable = (void **)*(void **)heapPtr;
        ((void(__fastcall **)(void *, void *))vtable)[0x60 / 8](heapPtr, thisPtr);
    }
    return thisPtr;
}
}   // namespace f4m_1423aebb0

// @f4 0x1423aebe0
// Scaleform::GFx::AS3::ClassTraits::fl_text::TextFormatAlign::`scalar deleting destructor'
namespace f4m_1423aebf0 {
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
Object* fl_text_TextFormatAlign_scalar_deleting_destructor(Object* object, uint32_t flags)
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
}   // namespace f4m_1423aebf0

// @f4 0x1423aec50
// Scaleform::GFx::AS3::Classes::fl_text::TextFormatAlign::`scalar deleting destructor'
namespace f4m_1423aec60 {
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

void* fl_text_TextFormatAlign_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423aec60

// @f4 0x1423aec90
// Scaleform::GFx::AS3::ClassTraits::fl_text::TextLineMetrics::`scalar deleting destructor'
namespace f4m_1423aeca0 {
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
Object* fl_text_TextLineMetrics_scalar_deleting_destructor(Object* object, uint32_t flags)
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
}   // namespace f4m_1423aeca0

// @f4 0x1423aed00
// Scaleform::GFx::AS3::InstanceTraits::fl_text::TextLineMetrics::`scalar deleting destructor'
namespace f4m_1423aed10 {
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
void* Owner_Destroy_1423aed10(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1423aed10

// @f4 0x1423aed40
// Scaleform::GFx::AS3::Instances::fl_text::TextLineMetrics::`scalar deleting destructor'
namespace f4m_1423aed50 {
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
void AS3_Instance_dtor(void* apThis);

void* fl_text_TextLineMetrics_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	AS3_Instance_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423aed50

// @f4 0x1423aed80
// Scaleform::GFx::AS3::ClassTraits::fl_text::TextRenderer::`scalar deleting destructor'
namespace f4m_1423aed90 {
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
Object* fl_text_TextRenderer_scalar_deleting_destructor(Object* object, uint32_t flags)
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
}   // namespace f4m_1423aed90

// @f4 0x1423aedf0
// Scaleform::GFx::AS3::Classes::fl_text::TextRenderer::`scalar deleting destructor'
namespace f4m_1423aee00 {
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

void* fl_text_TextRenderer_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423aee00

// @f4 0x1423aee30
// Scaleform::GFx::AS3::ClassTraits::fl_text::TextSnapshot::`scalar deleting destructor'
namespace f4m_1423aee40 {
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
Object* fl_text_TextSnapshot_scalar_deleting_destructor(Object* object, uint32_t flags)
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
}   // namespace f4m_1423aee40

// @f4 0x1423aeea0
// Scaleform::GFx::AS3::InstanceTraits::fl_text::TextSnapshot::`scalar deleting destructor'
namespace f4m_1423aeeb0 {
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
void* Owner_Destroy_1423aeeb0(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1423aeeb0

// @f4 0x1423aef50
// Scaleform::GFx::AS3::TextSnapshotGlyphVisitor::`scalar deleting destructor'
namespace f4m_1423aef60 {
extern void* DAT_142f042e0[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** AS3_TextSnapshotGlyphVisitor_scalar_deleting_destructor(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_142f042e0;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_1423aef60

// @f4 0x1423aef80
// Scaleform::GFx::AS3::Instances::fl_text::TextFormat::AS3Constructor   as3_obj_text_textformat.cpp:675
namespace f4m_1423aef90 {
struct Arg2;
struct Object;

struct Member20_Arg2
{
	char data[0x20];
};

struct Member40_Arg2
{
	char data[0x20];
};

struct Member60_Arg2
{
	char data[0x20];
};

struct Member80_Arg2
{
	char data[0x20];
};

struct Membera0_Arg2
{
	char data[0x20];
};

struct Memberc0_Arg2
{
	char data[0x20];
};

struct Membere0_Arg2
{
	char data[0x20];
};

struct Member100_Arg2
{
	char data[0x20];
};

struct Member120_Arg2
{
	char data[0x20];
};

struct Member140_Arg2
{
	char data[0x20];
};

struct Member160_Arg2
{
	char data[0x20];
};

struct Member180_Arg2
{
	char data[0x8];
};

struct Arg2
{
	char pad00[0x20];
	Member20_Arg2 k20;
	Member40_Arg2 k40;
	Member60_Arg2 k60;
	Member80_Arg2 k80;
	Membera0_Arg2 ka0;
	Memberc0_Arg2 kc0;
	Membere0_Arg2 ke0;
	Member100_Arg2 k100;
	Member120_Arg2 k120;
	Member140_Arg2 k140;
	Member160_Arg2 k160;
	Member180_Arg2 k180;
};

struct Member40_Object
{
	char data[0x60];
};

struct Membera0_Object
{
	char data[0x20];
};

struct Memberc0_Object
{
	char data[0x20];
};

struct Membere0_Object
{
	char data[0x20];
};

struct Member100_Object
{
	char data[0x20];
};

struct Member120_Object
{
	char data[0x40];
};

struct Member160_Object
{
	char data[0x20];
};

struct Member180_Object
{
	char data[0x20];
};

struct Member1a0_Object
{
	char data[0x40];
};

struct Member1e0_Object
{
	char data[0x28];
};

struct Member208_Object
{
	char data[0x20];
};

struct Member228_Object
{
	char data[0x20];
};

struct Member248_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x40];
	Member40_Object k40;
	Membera0_Object ka0;
	Memberc0_Object kc0;
	Membere0_Object ke0;
	Member100_Object k100;
	Member120_Object k120;
	Member160_Object k160;
	Member180_Object k180;
	Member1a0_Object k1a0;
	Member1e0_Object k1e0;
	Member208_Object k208;
	Member228_Object k228;
	Member248_Object k248;
};

void AS3_Object_AS3Constructor();
void AS3_Value_Assign(void*, void*);

void fl_text_TextFormat_AS3Constructor(Object* apThis, unsigned int auiArg1, Arg2* apArg2)
{
	AS3_Object_AS3Constructor();
	if ((unsigned int)auiArg1 >= 1)
	{
	AS3_Value_Assign(&apThis->ke0, apArg2);
	}
	if ((unsigned int)auiArg1 >= 2)
	{
	AS3_Value_Assign(&apThis->k1e0, &apArg2->k20);
	}
	if ((unsigned int)auiArg1 >= 3)
	{
	AS3_Value_Assign(&apThis->kc0, &apArg2->k40);
	}
	if ((unsigned int)auiArg1 >= 4)
	{
	AS3_Value_Assign(&apThis->ka0, &apArg2->k60);
	}
	if ((unsigned int)auiArg1 >= 5)
	{
	AS3_Value_Assign(&apThis->k100, &apArg2->k80);
	}
	if ((unsigned int)auiArg1 >= 6)
	{
	AS3_Value_Assign(&apThis->k228, &apArg2->ka0);
	}
	if ((unsigned int)auiArg1 >= 7)
	{
	AS3_Value_Assign(&apThis->k248, &apArg2->kc0);
	}
	if ((unsigned int)auiArg1 >= 8)
	{
	AS3_Value_Assign(&apThis->k208, &apArg2->ke0);
	}
	if ((unsigned int)auiArg1 >= 9)
	{
	AS3_Value_Assign(&apThis->k40, &apArg2->k100);
	}
	if ((unsigned int)auiArg1 >= 0xa)
	{
	AS3_Value_Assign(&apThis->k180, &apArg2->k120);
	}
	if ((unsigned int)auiArg1 >= 0xb)
	{
	AS3_Value_Assign(&apThis->k1a0, &apArg2->k140);
	}
	if ((unsigned int)auiArg1 >= 0xc)
	{
	AS3_Value_Assign(&apThis->k120, &apArg2->k160);
	}
	if ((unsigned int)auiArg1 >= 0xd)
	{
	AS3_Value_Assign(&apThis->k160, &apArg2->k180);
	}
}
}   // namespace f4m_1423aef90

// @f4 0x1423af0e0
// Scaleform::GFx::AS3::Instances::fl_text::TextLineMetrics::AS3Constructor   as3_obj_text_textlinemetrics.cpp:51
namespace f4m_1423af0f0 {
struct Slot_1423af0f0 {
    uint8_t unk00[0x20];
};

struct Owner_1423af0f0 {
    uint8_t unk00[0x40];
    uint64_t value40;
    uint64_t value48;
    uint64_t value50;
    uint64_t value58;
    uint64_t value60;
    uint64_t value68;
};

uint8_t* AS3_Value_Convert2Number(Slot_1423af0f0* slot, uint32_t* scratch, uint64_t* value);

void fl_text_TextLineMetrics_AS3Constructor(Owner_1423af0f0* owner, uint32_t count, Slot_1423af0f0* slots)
{
    uint32_t scratch;
    if (count == 0)
        return;
    if (count >= 1)
        AS3_Value_Convert2Number(&slots[0], &scratch, &owner->value40);
    if (count >= 2)
        AS3_Value_Convert2Number(&slots[1], &scratch, &owner->value48);
    if (count >= 3)
        AS3_Value_Convert2Number(&slots[2], &scratch, &owner->value50);
    if (count >= 4)
        AS3_Value_Convert2Number(&slots[3], &scratch, &owner->value58);
    if (count >= 5)
        AS3_Value_Convert2Number(&slots[4], &scratch, &owner->value60);
    if (count >= 6)
        AS3_Value_Convert2Number(&slots[5], &scratch, &owner->value68);
}
}   // namespace f4m_1423af0f0

// @f4 0x1423af220
// Scaleform::GFx::TextField::AppendText   gfx_textfield.h:354
namespace f4m_1423af230 {
struct Object;

struct Object
{
	char pad00[0xe0];
	unsigned __int64 ue0;
	char pade8[0x14];
	unsigned int ufc;
};

unsigned __int64 Text_DocView_AppendText(unsigned __int64);

void GFx_TextField_AppendText(Object* apThis)
{
	unsigned __int64 r0 = Text_DocView_AppendText(apThis->ue0);
	unsigned __int64 v0 = r0;
	apThis->ufc = apThis->ufc | 0x10000;
}
}   // namespace f4m_1423af230

// @f4 0x1423af3d0
// Scaleform::HashsetNodeEntry<Scaleform::HashNode<Scaleform::GFx::Text::StyleKey,Scaleform::Render::Text::Style *,Scaleform::GFx::Text::StyleHashFunc<Scaleform::GFx::Text::StyleKey> >,Scaleform::HashNod   sf_hash.h:1209
namespace f4m_1423af3e0 {
struct Block_1423af3e0
{
    char pad00[8];
    volatile long refCount;     // 0x08
};

class Pool_1423af3e0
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
    virtual void Release(Block_1423af3e0* block);   // slot 12
};

extern Pool_1423af3e0* Scaleform_Memory_pGlobalHeap;

struct Handle_1423af3e0
{
    int64_t id;                 // 0x00
    char pad08[8];
    uint64_t taggedBlock;       // 0x10

    void Scaleform_HashsetNodeEntry_Clear();
};

void Handle_1423af3e0::Scaleform_HashsetNodeEntry_Clear()
{
    Block_1423af3e0* block = (Block_1423af3e0*)(taggedBlock & ~3ull);
    if (_InterlockedDecrement(&block->refCount) == 0)
        Scaleform_Memory_pGlobalHeap->Release(block);
    id = -2;
}
}   // namespace f4m_1423af3e0

// @f4 0x1423af6e0
// Scaleform::GFx::AS3::Instances::fl_text::TextField::CreateStageObject   as3_obj_text_textfield.cpp:1245
namespace f4m_1423af6f0 {
namespace Scaleform {
class RefCountNTSImpl {
public:
    virtual ~RefCountNTSImpl();
    void Release() const;

protected:
    long RefCount;
};

class WeakPtrProxy;
class RefCountWeakSupportImpl : public RefCountNTSImpl {
    WeakPtrProxy* pWeakProxy;
};

template <class T> class Ptr {
public:
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
    void Pick(T* object)
    {
        if (pObject)
            pObject->Release();
        pObject = object;
    }

private:
    T* pObject;
};

template <class T, unsigned PageShift, unsigned PagePoolSize, unsigned Stat> class ArrayPagedCC {
public:
    size_t GetSize() const { return Size; }
    const T& Back() const
    {
        const size_t index = Size - 1;
        return Pages[index >> PageShift][index & ((size_t(1) << PageShift) - 1)];
    }

private:
    void* pHeap;
    size_t Size;
    size_t NumPages;
    size_t MaxPages;
    T** Pages;
};

namespace GFx {
class ASIMEManager;
class MemoryContext;
struct MemoryParams;
class InteractiveObject;
class MovieDefImpl;
class Resource;
class CharacterDef;
class AvmDisplayObjBase;
struct CharacterCreateInfo;

class ResourceId {
public:
    enum IdType {
        Id_EmptyTextField = 0x10002
    };

    explicit ResourceId(IdType id) : Id(id) {}
    ResourceId(const ResourceId& other) : Id(other.Id) {}

private:
    unsigned Id;
};

class CharacterDef {
public:
    enum CharacterDefType { Character_Unknown };
};

struct CharacterCreateInfo {
    CharacterDef* pCharDef;
    MovieDefImpl* pBindDefImpl;
    Resource* pResource;
};

class MovieDefImpl {
public:
    CharacterCreateInfo GetCharacterCreateInfo(ResourceId id);
};

class MovieImpl {
public:
    MovieDefImpl* GetMovieDefImpl() const { return pMovieDef; }

private:
    unsigned char movieState[0x48];
    MovieDefImpl* pMovieDef;
};

template <class T> class LogBase {
public:
    virtual ~LogBase();
};

class AvmDisplayObjBase {
public:
    virtual ~AvmDisplayObjBase();
};

class DisplayObjectBase : public RefCountWeakSupportImpl, public LogBase<DisplayObjectBase> {
public:
    AvmDisplayObjBase* GetAvmObj()
    {
        return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned char*>(this) +
                                                    sizeof(uint32_t) * AvmObjOffset);
    }

private:
    unsigned char displayState[0x4d];
    unsigned char AvmObjOffset;
};

class DisplayObject : public DisplayObjectBase {};

class ASSupport {
public:
    virtual ~ASSupport();
    virtual MovieImpl* CreateMovie(MemoryContext*);
    virtual Ptr<ASIMEManager> CreateASIMEManager();
    virtual MemoryContext* CreateMemoryContext(const char*, const MemoryParams&, bool);
    virtual DisplayObjectBase* CreateCharacterInstance(MovieImpl*, const CharacterCreateInfo&, InteractiveObject*,
                                                       ResourceId, CharacterDef::CharacterDefType);
};

namespace AS3 {
class VMAppDomain;
class VMAbcFile;
class AvmDisplayObj;
namespace Instances { namespace fl_display { class DisplayObject; } }

class MovieRoot {
public:
    MovieImpl* GetMovieImpl() const { return pMovieImpl; }
    ASSupport* GetASSupport() const { return pASSupport; }

private:
    unsigned char rootState[0x10];
    MovieImpl* pMovieImpl;
    ASSupport* pASSupport;
};

namespace Abc {
class File {
public:
    MovieDefImpl* GetMovieDefImpl() const { return pMovieDef; }

private:
    unsigned char fileState[0x170];
    MovieDefImpl* pMovieDef;
};
}

class VMAbcFile {
public:
    const Abc::File& GetAbcFile() const { return *pFile; }

private:
    unsigned char vmFileState[0x98];
    Abc::File* pFile;
};

class CallFrame {
public:
    const VMAbcFile& GetFile() const { return *pFile; }

private:
    unsigned char frameState[0x28];
    VMAbcFile* pFile;
    unsigned char executionState[0x58];
};

class VM {
public:
    typedef ArrayPagedCC<CallFrame, 6, 64, 329> CallStackType;
    const CallStackType& GetCallStack() const { return CallStack; }

private:
    unsigned char vmState[0xe8];
    CallStackType CallStack;
    unsigned char runtimeState[0x1c0];
};

class ASVM : public VM {
public:
    MovieRoot* GetMovieRoot() const { return pMovieRoot; }

private:
    MovieRoot* pMovieRoot;
};

class Traits {
public:
    VM& GetVM() const { return *pVM; }
    VMAppDomain& GetAppDomain() const;

private:
    unsigned char traitsState[0x80];
    VM* pVM;
};

class AvmDisplayObj : public AvmDisplayObjBase {
public:
    void AssignAS3Obj(Instances::fl_display::DisplayObject* object);
    void SetAppDomain(VMAppDomain& domain);
};

inline AvmDisplayObj* ToAvmDisplayObj(GFx::DisplayObject* object)
{
    if (!object)
        return nullptr;
    return static_cast<AvmDisplayObj*>(object->GetAvmObj());
}

namespace Instances {
namespace fl_display {
class DisplayObject {
public:
    virtual GFx::DisplayObject* CreateStageObject();

protected:
    const Traits& GetTraits() const { return *pTraits; }

    unsigned char objectState[0x20];
    const Traits* pTraits;
    unsigned char displayState[0x30];
    Ptr<GFx::DisplayObject> pDispObj;
};
}

namespace fl_text {
class TextField : public fl_display::DisplayObject {
protected:
    virtual GFx::DisplayObject* CreateStageObject();
};

// src: PC_PDB_2019 0x1423af6f0
GFx::DisplayObject* TextField::CreateStageObject()
{
    if (!pDispObj) {
        MovieRoot* root = static_cast<ASVM&>(GetTraits().GetVM()).GetMovieRoot();
        CharacterCreateInfo info = root->GetMovieImpl()->GetMovieDefImpl()->GetCharacterCreateInfo(
            ResourceId(ResourceId::Id_EmptyTextField));
        if (GetTraits().GetVM().GetCallStack().GetSize() > 0)
            info.pBindDefImpl = GetTraits().GetVM().GetCallStack().Back().GetFile().GetAbcFile().GetMovieDefImpl();
        pDispObj.Pick(static_cast<GFx::DisplayObject*>(root->GetASSupport()->CreateCharacterInstance(
            root->GetMovieImpl(), info, nullptr, ResourceId(ResourceId::Id_EmptyTextField),
            CharacterDef::Character_Unknown)));
        AvmDisplayObj* avm = ToAvmDisplayObj(pDispObj);
        avm->AssignAS3Obj(this);
        avm->SetAppDomain(GetTraits().GetAppDomain());
    }
    return pDispObj;
}
}
}
}
}
}
}   // namespace f4m_1423af6f0

// @f4 0x1423af8b0
// Scaleform::GFx::AS3::Instances::fl_text::TextFormat::ForEachChild_GC   as3_obj_text_textformat.cpp:402
namespace f4m_1423af8c0 {
// src: PC_PDB_2019 0x1423af8c0

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            template <int Stat>
            class RefCountCollector;

            template <int Stat>
            class RefCountBaseGC;

            // A dynamically typed AS3 value: a tag at the front, the payload
            // behind it.
            class Value
            {
            public:
                // True when the value holds a reference counted object that
                // the collector has to visit.
                bool IsCollectible() const
                {
                    return (int)(Flags & 0x1f) > 10 && ((unsigned char)(Flags >> 9) & 1) == 0;
                }

                unsigned int Flags;     // +0x00
                char         m_payload[0x1c];
            };

            void ForEachChild_GC_Internal(RefCountCollector<328>* prcc, const Value& value,
                void (*pfnForEach)(RefCountCollector<328>*, const RefCountBaseGC<328>**));

            class Object
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<328>* prcc,
                    void (*pfnForEach)(RefCountCollector<328>*, const RefCountBaseGC<328>**)) const;

            private:
                char m_padObject[0x38];     // +0x08
            };

            namespace Instances
            {
                namespace fl_text
                {
                    class TextFormat : public Object
                    {
                    public:
                        virtual void ForEachChild_GC(RefCountCollector<328>* prcc,
                            void (*pfnForEach)(RefCountCollector<328>*, const RefCountBaseGC<328>**)) const;

                    private:
                        Value                      mAlign;          // +0x40
                        Value                      mBlockIndent;    // +0x60
                        Value                      mBullet;         // +0x80
                        Value                      mBold;           // +0xa0
                        Value                      mColor;          // +0xc0
                        Value                      mFont;           // +0xe0
                        Value                      mItalic;         // +0x100
                        Value                      mIndent;         // +0x120
                        Value                      mKerning;        // +0x140
                        Value                      mLeading;        // +0x160
                        Value                      mLeftMargin;     // +0x180
                        Value                      mRightMargin;    // +0x1a0
                        Value                      mLetterSpacing;  // +0x1c0
                        Value                      mSize;           // +0x1e0
                        const RefCountBaseGC<328>* m_pTabStops;     // +0x200
                        Value                      mTarget;         // +0x208
                        Value                      mUnderline;      // +0x228
                        Value                      mUrl;            // +0x248
                    };
                }
            }
        }
    }
}

// Hands the object references this format owns to the collector, after the
// references of the base class.
void Scaleform::GFx::AS3::Instances::fl_text::TextFormat::ForEachChild_GC(
    Scaleform::GFx::AS3::RefCountCollector<328>* prcc,
    void (*pfnForEach)(Scaleform::GFx::AS3::RefCountCollector<328>*,
        const Scaleform::GFx::AS3::RefCountBaseGC<328>**)) const
{
    Object::ForEachChild_GC(prcc, pfnForEach);

    if (mAlign.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, mAlign, pfnForEach);

    if (mBlockIndent.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, mBlockIndent, pfnForEach);

    if (mBullet.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, mBullet, pfnForEach);

    if (mBold.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, mBold, pfnForEach);

    if (mColor.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, mColor, pfnForEach);

    if (mFont.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, mFont, pfnForEach);

    if (mItalic.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, mItalic, pfnForEach);

    if (mIndent.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, mIndent, pfnForEach);

    if (mKerning.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, mKerning, pfnForEach);

    if (mLeading.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, mLeading, pfnForEach);

    if (mLeftMargin.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, mLeftMargin, pfnForEach);

    if (mRightMargin.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, mRightMargin, pfnForEach);

    if (mLetterSpacing.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, mLetterSpacing, pfnForEach);

    if (mSize.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, mSize, pfnForEach);

    if (m_pTabStops)
        pfnForEach(prcc, (const Scaleform::GFx::AS3::RefCountBaseGC<328>**)&m_pTabStops);

    if (mTarget.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, mTarget, pfnForEach);

    if (mUnderline.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, mUnderline, pfnForEach);

    if (mUrl.IsCollectible())
        Scaleform::GFx::AS3::ForEachChild_GC_Internal(prcc, mUrl, pfnForEach);
}
}   // namespace f4m_1423af8c0

// @f4 0x1423afb90
// Scaleform::HashsetNodeEntry<Scaleform::HashNode<Scaleform::GFx::Text::StyleKey,Scaleform::Render::Text::Style *,Scaleform::GFx::Text::StyleHashFunc<Scaleform::GFx::Text::StyleKey> >,Scaleform::HashNod   sf_hash.h:1215
namespace f4m_1423afba0 {
class DispatchInterface1423afba0_21 {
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

extern uint64_t Scaleform_Memory_pGlobalHeap;

void Scaleform_HashsetNodeEntry_Free(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const uint32_t atomicValue2 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>((value1 & 0xfffffffffffffffcULL) + 0x8)->fetch_sub(1) - 1);
    if (!(atomicValue2 != 0)) {
        const uint64_t value3 = Scaleform_Memory_pGlobalHeap;
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3);
        reinterpret_cast<DispatchInterface1423afba0_21*>(value3)->Invoke((value1 & 0xfffffffffffffffcULL));
        *reinterpret_cast<uint64_t*>(arg1) = 0xfffffffffffffffeULL;
        return;
    }
    *reinterpret_cast<uint64_t*>(arg1) = 0xfffffffffffffffeULL;
    return;
}
}   // namespace f4m_1423afba0

// @f4 0x1423afcb0
// Scaleform::GFx::TextField::GetHScrollOffset   gfx_textfield.h:436
namespace f4m_1423afcc0 {
struct Object
{
    uint8_t unknown000[0xe0];
    uint64_t unknown0e0;
};

extern double DAT_142d46b20;

uint32_t Text_DocView_GetHScrollOffset(uint64_t value);

double GFx_TextField_GetHScrollOffset(Object* object)
{
    return (double)Text_DocView_GetHScrollOffset(object->unknown0e0) * DAT_142d46b20;
}
}   // namespace f4m_1423afcc0

// @f4 0x1423afd70
// Scaleform::GFx::TextField::GetMaxHScroll   gfx_textfield.h:440
namespace f4m_1423afd80 {
struct PlaybackTimer;
uint32_t Text_DocView_GetMaxHScroll(PlaybackTimer* timer);

struct PlaybackState {
    unsigned char playbackData[0xe0];
    PlaybackTimer* timer;

    double GFx_TextField_GetMaxHScroll();
};

double PlaybackState::GFx_TextField_GetMaxHScroll()
{
    const uint32_t remainingTicks = Text_DocView_GetMaxHScroll(timer);
    return remainingTicks * 0.05;
}
}   // namespace f4m_1423afd80

// @f4 0x1423aff20
// Scaleform::GFx::AS3::Instances::fl_text::TextFormat::GetTextFormat   as3_obj_text_textformat.cpp:482
namespace f4m_1423aff30 {
extern const float DAT_142c5b754;
extern const float DAT_142edf9e8;
extern const double DAT_142f05810;
extern const double DAT_142f05818;

struct ASStringNode {
    const char* pData;
    char metadata[0x10];
    unsigned RefCount;
};

struct StringManager {
    char storage[0x40];
    ASStringNode EmptyStringNode;
};

struct AS3StringManager {
    char builtins[0x208];
    StringManager* pStringManager;
};

struct TextVM {
    char header[0x10];
    AS3StringManager* StringManagerRef;
};

struct TextTraits {
    char header[0x80];
    TextVM* pVM;
};

struct TextValue {
    unsigned Flags;
    char details[0xc];
    void* object;
    char extra[8];

    bool HasValue() const
    {
        unsigned kind = Flags & 31;
        return kind != 0 && ((kind - 12 > 3 && kind != 10) || object != nullptr);
    }
};

struct ParagraphFormat {
    char tabStopsAndMetrics[0x18];
    unsigned short BlockIndent;
    short Indent;
    short Leading;
    unsigned short LeftMargin, RightMargin, PresentMask;
};

struct RenderTextFormat {
    char fontListAndHandle[0x20];
    void* Url;
    char fontData[0x18];
    unsigned Color;
    short LetterSpacing;
    unsigned short FontSize;
    unsigned char FormatFlags;
    unsigned short PresentMask;
};

struct SparseTabStops {
    size_t Length;
};

struct TabStopsArray {
    char objectHeader[0x40];
    SparseTabStops values;
};

struct TextFormat {
    char objectHeader[0x28];
    TextTraits* pTraits;
    char instanceData[0x10];
    TextValue mAlign, mBlockIndent, mBullet, mBold, mColor, mFont, mItalic;
    TextValue mIndent, mKerning, mLeading, mLeftMargin, mRightMargin, mLetterSpacing, mSize;
    TabStopsArray* mTabStops;
    TextValue mTarget, mUnderline, mUrl;
};

struct CheckResult {
    bool success;
};

extern bool AS3_Value_Convert2Boolean(const TextValue*);
extern void AS3_Value_Convert2Int32(const TextValue*, CheckResult*, int*);
extern void AS3_Value_Convert2Number(const TextValue*, CheckResult*, double*);
extern void AS3_Value_Convert2String(const TextValue*, CheckResult*, ASStringNode**);
extern void AS3_Value_Convert2UInt32(const TextValue*, CheckResult*, unsigned*);
extern void Scaleform_String_Clear(void**);
extern const TextValue* Impl_SparseArray_At(const SparseTabStops*, size_t);
extern void GFx_ASStringNode_ReleaseNode(ASStringNode*);
extern void Text_ParagraphFormat_AllocTabStops(ParagraphFormat*, unsigned);
extern void Text_ParagraphFormat_FreeTabStops(ParagraphFormat*);
extern void Text_TextFormat_SetBold(RenderTextFormat*, bool);
extern void Text_TextFormat_SetFontList(RenderTextFormat*, const char*, size_t);
extern void Text_TextFormat_SetItalic(RenderTextFormat*, bool);
extern void Text_TextFormat_SetKerning(RenderTextFormat*, bool);
extern void Text_ParagraphFormat_SetTabStopsElement(ParagraphFormat*, unsigned, size_t);
extern void Text_TextFormat_SetUnderline(RenderTextFormat*, bool);
extern void Text_TextFormat_SetUrl(RenderTextFormat*, const char*, size_t);

// Scaleform::GFx::AS3::Instances::fl_text::TextFormat::GetTextFormat
// src: PC_PDB_2019 0x1423aff30
void fl_text_TextFormat_GetTextFormat(TextFormat* format, ParagraphFormat* parafmt, RenderTextFormat* fmt)
{
    size_t tabIndex = 0;
    AS3StringManager* strings = format->pTraits->pVM->StringManagerRef;
    CheckResult result;
    if (format->mAlign.HasValue()) {
        ASStringNode* value = &strings->pStringManager->EmptyStringNode;
        ++value->RefCount;
        AS3_Value_Convert2String(&format->mAlign, &result, &value);
        ASStringNode* node = value;
        const char* text = node->pData;
        if (strcmp(text, "left") == 0) {
            parafmt->PresentMask &= 0xf9ff;
            parafmt->PresentMask |= 1;
        } else if (strcmp(text, "right") == 0) {
            parafmt->PresentMask &= 0xfbff;
            parafmt->PresentMask |= 0x201;
        } else if (strcmp(text, "center") == 0) {
            parafmt->PresentMask |= 0x601;
        } else if (strcmp(text, "justify") == 0) {
            parafmt->PresentMask &= 0xfdff;
            parafmt->PresentMask |= 0x401;
        } else {
            parafmt->PresentMask &= 0xf9fe;
        }
        if (--node->RefCount == 0)
            GFx_ASStringNode_ReleaseNode(node);
    }

    const int maximumIndent = 720;
    const int minimumIndent = -720;
    if (format->mBlockIndent.HasValue()) {
        int value;
        AS3_Value_Convert2Int32(&format->mBlockIndent, &result, &value);
        const int clamped = value < 0 ? 0 : (value > maximumIndent ? maximumIndent : value);
        parafmt->PresentMask |= 2;
        parafmt->BlockIndent = static_cast<unsigned short>(clamped);
    } else {
        parafmt->PresentMask &= 0xfffd;
        parafmt->BlockIndent = 0;
    }

    if (format->mBold.HasValue())
        Text_TextFormat_SetBold(fmt, AS3_Value_Convert2Boolean(&format->mBold));
    else {
        fmt->FormatFlags &= 0xfe;
        fmt->PresentMask &= 0xffef;
    }
    if (format->mItalic.HasValue())
        Text_TextFormat_SetItalic(fmt, AS3_Value_Convert2Boolean(&format->mItalic));
    else {
        fmt->FormatFlags &= 0xfd;
        fmt->PresentMask &= 0xffdf;
    }
    if (format->mUnderline.HasValue())
        Text_TextFormat_SetUnderline(fmt, AS3_Value_Convert2Boolean(&format->mUnderline));
    else {
        fmt->FormatFlags &= 0xfb;
        fmt->PresentMask &= 0xffbf;
    }
    if (format->mBullet.HasValue()) {
        if (AS3_Value_Convert2Boolean(&format->mBullet))
            parafmt->PresentMask |= 0x8000;
        else
            parafmt->PresentMask &= 0x7fff;
        parafmt->PresentMask |= 0x80;
    } else {
        parafmt->PresentMask &= 0x7f7f;
    }
    if (format->mColor.HasValue()) {
        unsigned value;
        AS3_Value_Convert2UInt32(&format->mColor, &result, &value);
        fmt->Color &= 0xff000000;
        fmt->Color |= value & 0xffffff;
        fmt->PresentMask |= 1;
    } else {
        fmt->Color = 0xff000000;
        fmt->PresentMask &= 0xfffe;
    }
    if (format->mFont.HasValue()) {
        ASStringNode* value = &strings->pStringManager->EmptyStringNode;
        ++value->RefCount;
        AS3_Value_Convert2String(&format->mFont, &result, &value);
        Text_TextFormat_SetFontList(fmt, value->pData, size_t(-1));
        ASStringNode* node = value;
        if (--node->RefCount == 0)
            GFx_ASStringNode_ReleaseNode(node);
    } else {
        fmt->PresentMask &= 0xeffb;
    }
    if (format->mIndent.HasValue()) {
        int value;
        AS3_Value_Convert2Int32(&format->mIndent, &result, &value);
        const int clamped = value < minimumIndent ? minimumIndent : (value > maximumIndent ? maximumIndent : value);
        parafmt->PresentMask |= 4;
        parafmt->Indent = static_cast<short>(clamped);
    } else {
        parafmt->Indent = 0;
        parafmt->PresentMask &= 0xfffb;
    }
    if (format->mLeading.HasValue()) {
        int value;
        AS3_Value_Convert2Int32(&format->mLeading, &result, &value);
        int leading = minimumIndent;
        if (value >= minimumIndent)
            leading = value > maximumIndent ? maximumIndent : value;
        parafmt->PresentMask |= 8;
        parafmt->Leading = static_cast<short>(leading);
    } else {
        parafmt->PresentMask &= 0xfff7;
        parafmt->Leading = 0;
    }
    if (format->mLeftMargin.HasValue()) {
        int value;
        AS3_Value_Convert2Int32(&format->mLeftMargin, &result, &value);
        const int clamped = value < 0 ? 0 : (value > maximumIndent ? maximumIndent : value);
        parafmt->PresentMask |= 0x10;
        parafmt->LeftMargin = static_cast<unsigned short>(clamped);
    } else {
        parafmt->LeftMargin = 0;
        parafmt->PresentMask &= 0xffef;
    }
    if (format->mRightMargin.HasValue()) {
        int value;
        AS3_Value_Convert2Int32(&format->mRightMargin, &result, &value);
        const int clamped = value < 0 ? 0 : (value > maximumIndent ? maximumIndent : value);
        parafmt->PresentMask |= 0x20;
        parafmt->RightMargin = static_cast<unsigned short>(clamped);
    } else {
        parafmt->RightMargin = 0;
        parafmt->PresentMask &= 0xffdf;
    }
    if (format->mSize.HasValue()) {
        int value;
        AS3_Value_Convert2Int32(&format->mSize, &result, &value);
        if (value >= 0) {
            if (value < 128) {
                float pixels = static_cast<float>(static_cast<unsigned>(value));
                __int64 twips = pixels < DAT_142edf9e8 ? static_cast<__int64>(pixels * 20.0f) : 65535;
                fmt->PresentMask |= 8;
                fmt->FontSize = static_cast<unsigned short>(twips);
            } else {
                fmt->PresentMask |= 8;
                fmt->FontSize = 127 * 20;
            }
        }
    } else {
        fmt->FontSize = 0;
        fmt->PresentMask &= 0xfff7;
    }
    if (format->mUrl.HasValue()) {
        ASStringNode* value = &strings->pStringManager->EmptyStringNode;
        ++value->RefCount;
        AS3_Value_Convert2String(&format->mUrl, &result, &value);
        Text_TextFormat_SetUrl(fmt, value->pData, size_t(-1));
        ASStringNode* node = value;
        if (--node->RefCount == 0)
            GFx_ASStringNode_ReleaseNode(node);
    } else {
        Scaleform_String_Clear(&fmt->Url);
        fmt->PresentMask &= 0xfeff;
    }
    if (format->mLetterSpacing.HasValue()) {
        double value;
        AS3_Value_Convert2Number(&format->mLetterSpacing, &result, &value);
        const double minimum = DAT_142f05818;
        double pixels = value;
        if (minimum > pixels)
            pixels = minimum;
        else if (pixels > DAT_142f05810)
            pixels = DAT_142f05810;
        fmt->PresentMask |= 2;
        fmt->LetterSpacing = static_cast<short>(static_cast<float>(pixels) * DAT_142c5b754);
    } else {
        fmt->LetterSpacing = 0;
        fmt->PresentMask &= 0xfffd;
    }
    if (format->mKerning.HasValue())
        Text_TextFormat_SetKerning(fmt, AS3_Value_Convert2Boolean(&format->mKerning));
    else {
        fmt->FormatFlags &= 0xf7;
        fmt->PresentMask &= 0xff7f;
    }
    if (format->mTabStops) {
        size_t length = format->mTabStops->values.Length;
        Text_ParagraphFormat_AllocTabStops(parafmt, static_cast<unsigned>(length));
        parafmt->PresentMask |= 0x40;
        for (; tabIndex < length; ++tabIndex) {
            double value;
            AS3_Value_Convert2Number(Impl_SparseArray_At(&format->mTabStops->values, tabIndex), &result, &value);
            Text_ParagraphFormat_SetTabStopsElement(parafmt, static_cast<unsigned>(tabIndex), static_cast<__int64>(value));
        }
    } else {
        Text_ParagraphFormat_FreeTabStops(parafmt);
        parafmt->PresentMask &= 0xffbf;
    }
}
}   // namespace f4m_1423aff30

// @f4 0x1423b06d0
// Scaleform::GFx::AS3::AvmTextField::CSSHolder::GetTextStyleManager   as3_avmtextfield.h:62
namespace f4m_1423b06e0 {
struct LinkedState
{
    uint8_t pad00[0x58];
    uint8_t settings[0x10];  // 0x58
};

struct StateHolder
{
    uint8_t pad00[0x28];
    LinkedState* state;  // 0x28

    void* AvmTextField_CSSHolder_GetTextStyleManager();
};

// Returns the linked state's settings block, or null when there is no state.
void* StateHolder::AvmTextField_CSSHolder_GetTextStyleManager()
{
    return state ? state->settings : 0;
}
}   // namespace f4m_1423b06e0

// @f4 0x1423b06e0
// Scaleform::GFx::AS3::Instances::fl_text::StyleSheet::GetTypeInfo   as3_obj_text_stylesheet.h:89
namespace f4m_1423b06f0 {
extern char AS3_fl_text_StyleSheetTI;

class BGSProcedureRangeExecState
{
public:
    const void* fl_text_StyleSheet_GetTypeInfo() const;
};

const void* BGSProcedureRangeExecState::fl_text_StyleSheet_GetTypeInfo() const
{
    return &AS3_fl_text_StyleSheetTI;
}
}   // namespace f4m_1423b06f0

// @f4 0x1423b06f0
// Scaleform::GFx::AS3::Instances::fl_text::TextFormat::GetTypeInfo   as3_obj_text_textformat.h:80
namespace f4m_1423b0700 {
extern char AS3_fl_text_TextFormatTI;

class BGSProcedureRangeExecState
{
public:
    const void* fl_text_TextFormat_GetTypeInfo() const;
};

const void* BGSProcedureRangeExecState::fl_text_TextFormat_GetTypeInfo() const
{
    return &AS3_fl_text_TextFormatTI;
}
}   // namespace f4m_1423b0700

// @f4 0x1423b0700
// Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet> >::GetVM   as3_marshalling.h:2165
namespace f4m_1423b0710 {
__int64 AS3_UnboxArgV0_GetVM(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1423b0710

// @f4 0x1423b0710
// Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextFormat> >::GetVM   as3_marshalling.h:2165
namespace f4m_1423b0720 {
__int64 AS3_UnboxArgV0_GetVM_2(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1423b0720

// @f4 0x1423b0720
// Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextLineMetrics> >::GetVM   as3_marshalling.h:2165
namespace f4m_1423b0730 {
__int64 AS3_UnboxArgV0_GetVM_3(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1423b0730

// @f4 0x1423b0730
// Scaleform::GFx::TextField::GetVScrollOffset   gfx_textfield.h:512
namespace f4m_1423b0740 {
// GFx_TextField_GetVScrollOffset: passes the call on to the object held at +0xE0.
// src: reasoned (name unknown)
struct Inner_1423b0740 {
    uint64_t unk00;  // 00

    void Text_DocView_GetVScrollOffset();
};

struct Object_1423b0740 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    Inner_1423b0740* inner;  // E0

    void GFx_TextField_GetVScrollOffset();
};

void Object_1423b0740::GFx_TextField_GetVScrollOffset()
{
    inner->Text_DocView_GetVScrollOffset();
}
}   // namespace f4m_1423b0740

// @f4 0x1423b0740
// Scaleform::GFx::AS3::AvmTextField::CSSHolder::HasASStyleSheet   as3_avmtextfield.h:58
namespace f4m_1423b0750 {
struct Object
{
    void *field00;
    void *field08;
    void *field10;
    void *field18;
    void *field20;
    void *value;
};

int AvmTextField_CSSHolder_HasASStyleSheet(Object *object)
{
    return object->value != 0;
}
}   // namespace f4m_1423b0750

// @f4 0x1423b0750
// Scaleform::GFx::TextField::HasBackground   gfx_textfield.h:513
namespace f4m_1423b0760 {
struct FUN_1423b0760_Data
{
    uint8_t  unk000[0x13c];
    volatile uint32_t flags; // 0x13c, updated by other threads
};

// Reasoned: whether the top byte of the data's flags is nonzero.
struct FUN_1423b0760_Owner
{
    bool GFx_TextField_HasBackground() const;

    uint8_t             unk00[0xe0];
    FUN_1423b0760_Data* data; // 0xe0
};

bool FUN_1423b0760_Owner::GFx_TextField_HasBackground() const
{
    return (uint8_t)(data->flags >> 24) != 0;
}
}   // namespace f4m_1423b0760

// @f4 0x1423b0770
// Scaleform::GFx::TextField::HasBorder   gfx_textfield.h:514
namespace f4m_1423b0780 {
// src: reasoned
struct Data_1423b0780
{
    uint8_t  unk000[0x138];
    volatile uint32_t packed; // 0x138, shared state; the top byte is a count
};

// src: reasoned
struct Owner_1423b0780
{
    bool GFx_TextField_HasBorder() const;

    uint8_t         unk00[0xE0];
    Data_1423b0780* data; // 0xE0
};

// Whether the data's top-byte count is non-zero.
bool Owner_1423b0780::GFx_TextField_HasBorder() const
{
    return (uint8_t)(data->packed >> 24) != 0;
}
}   // namespace f4m_1423b0780

// @f4 0x1423b0790
// Scaleform::GFx::TextField::HasMaxLength   gfx_textfield.h:516
namespace f4m_1423b07a0 {
struct FUN_1423b07a0_Data
{
    uint8_t  unk00[0xc8];
    uint32_t count; // 0xc8
};

// Reasoned: whether the data at 0xe0 has a nonzero count.
struct FUN_1423b07a0_Owner
{
    bool GFx_TextField_HasMaxLength() const;

    uint8_t             unk00[0xe0];
    FUN_1423b07a0_Data* data; // 0xe0
};

bool FUN_1423b07a0_Owner::GFx_TextField_HasMaxLength() const
{
    return data->count != 0;
}
}   // namespace f4m_1423b07a0

// @f4 0x1423b07b0
// Scaleform::GFx::AS3::Instances::fl_text::Font::InitInstance   as3_obj_text_font.cpp:136
namespace f4m_1423b07c0 {
extern bool fl_text_Font_CreateLibraryObject(void* context);

void fl_text_Font_InitInstance(void* context, bool enabled)
{
    if (!enabled)
        fl_text_Font_CreateLibraryObject(context);
}
}   // namespace f4m_1423b07c0

// @f4 0x1423b07c0
// Scaleform::GFx::AS3::Instances::fl_text::TextField::InitInstance   as3_obj_text_textfield.cpp:1233
namespace f4m_1423b07d0 {
void fl_text_TextField_CreateStageObject(void* self);
void GFx_TextField_SetTextValue(void* target, const char* name, uint8_t flag, uint8_t value);
extern const char DAT_142c4bb83[];
extern double DAT_142c68008;

struct Node_1423b07d0
{
    unsigned char unk00[0x60];
    struct Target_1423b07d0* target;
};

struct Target_1423b07d0
{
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
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168(double value) = 0;
    virtual void unk170();
    virtual void unk178(double value) = 0;
};

void fl_text_TextField_InitInstance(Node_1423b07d0* node, uint8_t flag)
{
    if (flag != 0)
        return;
    fl_text_TextField_CreateStageObject(node);
    Target_1423b07d0* target = node->target;
    target->unk168(DAT_142c68008);
    target->unk178(DAT_142c68008);
    GFx_TextField_SetTextValue(target, DAT_142c4bb83, 1, 1);
}
}   // namespace f4m_1423b07d0

// @f4 0x1423b0900
// Scaleform::GFx::AS3::InstanceTraits::fl_text::CSMSettings::MakeInstance   as3_obj_text_csmsettings.h:112
namespace f4m_1423b0910 {
namespace Scaleform {
template <class T>
class Pickable_3b0910
{
public:
    Pickable_3b0910(T* p) : pV(p) {}
    T* pV;
};

namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_text {
class CSMSettings;
}
}

namespace InstanceTraits {
class Traits
{
public:
    void* Alloc() const;
};

namespace fl_text {
class CSMSettings : public Traits
{
public:
    static Pickable_3b0910<Instances::fl_text::CSMSettings> MakeInstance(CSMSettings& t);
};
}
}
}
}
}

extern char DAT_142f03af0;

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_text {
class CSMSettings
{
public:
    void* vtable;
    uint8_t pad08[0x38];
    void* m40;
    void* m48;
    void* m50;
};
}
}
}
}
}

void* AS3_Traits_Alloc(void* source);
void fl_Object_ctor_3(Scaleform::GFx::AS3::Instances::fl_text::CSMSettings* created, void* source);

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace InstanceTraits {
namespace fl_text {
// src: PC_PDB_2019 0x1423b0910
Pickable_3b0910<Instances::fl_text::CSMSettings> CSMSettings::MakeInstance(CSMSettings& t)
{
    void* mem = AS3_Traits_Alloc(&t);
    Instances::fl_text::CSMSettings* created = (Instances::fl_text::CSMSettings*)mem;
    if (mem != 0)
    {
        fl_Object_ctor_3(created, &t);
        created->vtable = &DAT_142f03af0;
        created->m40 = 0;
        created->m48 = 0;
        created->m50 = 0;
    }
    return Pickable_3b0910<Instances::fl_text::CSMSettings>(created);
}
}
}
}
}
}
}   // namespace f4m_1423b0910

// @f4 0x1423b0980
// Scaleform::GFx::AS3::InstanceTraits::fl_text::Font::MakeInstance   as3_obj_text_font.h:168
namespace f4m_1423b0990 {
void* AS3_Traits_Alloc(void* object);
void* fl_text_Font_ctor_4(void* object, void* source);

struct ResultHolder
{
    void* unknown000;
};

ResultHolder* fl_text_Font_MakeInstance(ResultHolder* output, void* source)
{
    void* found = AS3_Traits_Alloc(source);
    if (found)
    {
        output->unknown000 = fl_text_Font_ctor_4(found, source);
        return output;
    }
    output->unknown000 = 0;
    return output;
}
}   // namespace f4m_1423b0990

// @f4 0x1423b09d0
// Scaleform::GFx::AS3::InstanceTraits::fl_text::StaticText::MakeInstance   as3_obj_text_statictext.h:134
namespace f4m_1423b09e0 {
extern unsigned char DAT_142f042f0[];

struct CreatedObject
{
    unsigned char* unknown000;
};

struct ObjectOutput
{
    CreatedObject* object;
};

CreatedObject* AS3_Traits_Alloc(void* source);
void fl_display_DisplayObject_ctor_3(CreatedObject* object, void* source);

ObjectOutput* fl_text_StaticText_MakeInstance(ObjectOutput* output, void* source)
{
    CreatedObject* object = AS3_Traits_Alloc(source);
    if (object != NULL)
    {
        fl_display_DisplayObject_ctor_3(object, source);
        output->object = object;
        object->unknown000 = DAT_142f042f0;
        return output;
    }
    output->object = NULL;
    return output;
}
}   // namespace f4m_1423b09e0

// @f4 0x1423b0a40
// Scaleform::GFx::AS3::InstanceTraits::fl_text::StyleSheet::MakeInstance   as3_obj_text_stylesheet.h:174
namespace f4m_1423b0a50 {
extern "C" const void* const DAT_142f044c0[];
extern "C" const void* const DAT_142f044a0[];
extern "C" void Scaleform_StringLH_ctor(void* self);

namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}

private:
    T* pV;
};

namespace GFx
{
namespace Text
{
struct StyleManagerBase
{
    const void* const* baseState;
};

struct StyleKey
{
    int kind;
    char keyState[4];
    char name[8];
    char keyTail[8];
};

struct StyleManager
{
    StyleManagerBase base;
    void* styles;
    StyleKey tempKey;
    int state;
    char managerTail[4];
};
}

namespace AS3
{
class Traits
{
public:
    void* Alloc() const;
};

namespace InstanceTraits
{
class Traits : public AS3::Traits {};
namespace fl
{
class Object : public Traits {};
}
namespace fl_events
{
class Event : public fl::Object {};
class EventDispatcher : public Event {};
}
}

namespace Instances
{
namespace fl_events
{
class EventDispatcher
{
public:
protected:
    __declspec(nothrow) explicit EventDispatcher(InstanceTraits::Traits& traits);

    const void* const* vtable;

private:
    char objectState[0x50];
};
}
namespace fl_text
{
class StyleSheet : public fl_events::EventDispatcher
{
public:
    explicit StyleSheet(InstanceTraits::Traits& traits) : EventDispatcher(traits)
    {
        ((const void**)this)[0] = DAT_142f044c0;
        const void* const** base = &cssBase;
        *base = DAT_142f044a0;
        cssStyles = 0;
        cssKind = 2;
        Scaleform_StringLH_ctor(cssName);
        cssState = 0;
    }

private:
    const void* const* cssBase;
    void* cssStyles;
    int cssKind;
    char cssPad[4];
    char cssName[8];
    char cssKeyTail[8];
    int cssState;
};
}
}

namespace InstanceTraits
{
namespace fl_text
{
class StyleSheet : public fl_events::EventDispatcher
{
public:
    static Pickable<Instances::fl_text::StyleSheet> MakeInstance(StyleSheet& t);
};

// src: PC_PDB_2019 0x1423b0a50
Pickable<Instances::fl_text::StyleSheet> StyleSheet::MakeInstance(StyleSheet& t)
{
    void* storage = t.Alloc();
    return Pickable<Instances::fl_text::StyleSheet>(
        storage ? new (storage) Instances::fl_text::StyleSheet(t) : 0);
}
}
}
}
}
}
}   // namespace f4m_1423b0a50

// @f4 0x1423b0ad0
// Scaleform::GFx::AS3::InstanceTraits::fl_text::TextField::MakeInstance   as3_obj_text_textfield.h:739
namespace f4m_1423b0ae0 {
extern unsigned char DAT_142f04b70[];

struct CreatedObject
{
    unsigned char* unknown000;
};

struct ObjectOutput
{
    CreatedObject* object;
};

CreatedObject* AS3_Traits_Alloc(void* source);
void fl_display_InteractiveObject_ctor_3(CreatedObject* object, void* source);

ObjectOutput* fl_text_TextField_MakeInstance(ObjectOutput* output, void* source)
{
    CreatedObject* object = AS3_Traits_Alloc(source);
    if (object != NULL)
    {
        fl_display_InteractiveObject_ctor_3(object, source);
        output->object = object;
        object->unknown000 = DAT_142f04b70;
        return output;
    }
    output->object = NULL;
    return output;
}
}   // namespace f4m_1423b0ae0

// @f4 0x1423b0b40
// Scaleform::GFx::AS3::InstanceTraits::fl_text::TextFormat::MakeInstance   as3_obj_text_textformat.h:396
namespace f4m_1423b0b50 {
void *AS3_Traits_Alloc(void *key);
void *fl_text_TextFormat_ctor_3(void *parent, void *key);

void **fl_text_TextFormat_MakeInstance(void **slot, void *key)
{
    void *parent = AS3_Traits_Alloc(key);
    if (parent)
        *slot = fl_text_TextFormat_ctor_3(parent, key);
    else
        *slot = 0;
    return slot;
}
}   // namespace f4m_1423b0b50

// @f4 0x1423b0b90
// Scaleform::GFx::AS3::InstanceTraits::fl_text::TextLineMetrics::MakeInstance   as3_obj_text_textlinemetrics.h:116
namespace f4m_1423b0ba0 {
struct TargetObj {
    void* vtable;
    uint8_t unk_08[0x38];
    uint64_t unk_40;
    uint64_t unk_48;
    uint64_t unk_50;
    uint64_t unk_58;
    uint64_t unk_60;
    uint64_t unk_68;
};

struct OutHolder {
    TargetObj* ptr;
    OutHolder(TargetObj* p) : ptr(p) {}
};

extern void* DAT_142f04d00;
TargetObj* AS3_Traits_Alloc(void* arg);
void fl_Object_ctor_3(TargetObj* obj, void* arg);

OutHolder fl_text_TextLineMetrics_MakeInstance(void* arg) {
    TargetObj* obj = AS3_Traits_Alloc(arg);
    if (obj) {
        fl_Object_ctor_3(obj, arg);
        obj->vtable = &DAT_142f04d00;
        obj->unk_40 = 0;
        obj->unk_48 = 0;
        obj->unk_50 = 0;
        obj->unk_58 = 0;
        obj->unk_60 = 0;
        obj->unk_68 = 0;
    }
    return OutHolder(obj);
}
}   // namespace f4m_1423b0ba0

// @f4 0x1423b0c10
// Scaleform::GFx::AS3::InstanceTraits::fl_text::TextSnapshot::MakeInstance   as3_obj_text_textsnapshot.h:206
namespace f4m_1423b0c20 {
// src: PDB 1.10.155

// Head of an AS3 instance object: the vtable pointer and the traits pointer come
// from the AS3 object base; the dynamic-attribute hash and the user-data holder
// follow it. The derived instance data starts right after this part.
struct AS3ObjectHeader
{
    const void *__vftable;
    void *pTraits;
    int64_t dynAttrs[5];
    void *pUserDataHolder;
};

void *AS3_Traits_Alloc(void *traits);                     // Scaleform::GFx::AS3::Traits::Alloc
void fl_Object_ctor_3(void *object, void *traits);        // Scaleform::GFx::AS3::Instances::fl::Object::Object
void GFx_StaticTextSnapshotData_ctor(void *snapshotData);                // Scaleform::GFx::StaticTextSnapshotData::StaticTextSnapshotData

extern const void *DAT_142f05590[];                    // TextSnapshot vtable

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl_text
{
struct TextSnapshot;
}
}

template <class T>
struct Pickable
{
    T *pV;
};

namespace InstanceTraits
{
namespace fl_text
{
struct TextSnapshot
{
    static Scaleform::GFx::AS3::Pickable<Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot> *
    MakeInstance(Scaleform::GFx::AS3::Pickable<Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot> *result,
                 TextSnapshot *t);
};
}
}
}
}
}

Scaleform::GFx::AS3::Pickable<Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot> *
Scaleform::GFx::AS3::InstanceTraits::fl_text::TextSnapshot::MakeInstance(
    Scaleform::GFx::AS3::Pickable<Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot> *result,
    Scaleform::GFx::AS3::InstanceTraits::fl_text::TextSnapshot *t)
{
    AS3ObjectHeader *instance = (AS3ObjectHeader *)AS3_Traits_Alloc(t);

    if (instance != nullptr)
    {
        fl_Object_ctor_3(instance, t);
        instance->__vftable = DAT_142f05590;
        GFx_StaticTextSnapshotData_ctor((char *)instance + sizeof(AS3ObjectHeader));
        result->pV = (Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot *)instance;
    }
    else
    {
        result->pV = nullptr;
    }
    return result;
}
}   // namespace f4m_1423b0c20

// @f4 0x1423b0c90
// Scaleform::GFx::AS3::InstanceTraits::fl_text::CSMSettings::MakeObject   as3_obj_text_csmsettings.cpp:69
namespace f4m_1423b0ca0 {
struct Traits;

extern const void* DAT_142f03af0[];

struct Instance
{
    const void* const* vtable;
    uint8_t unk08[0x38];
    void* unk40;
    void* unk48;
    void* unk50;
};

void* AS3_Traits_Alloc(Traits& traits);
void fl_Object_ctor_3(Instance* object, Traits& traits);

struct InstancePointer
{
    Instance* object;

    void AS3_Value_Pick(Instance* other);
};

struct InstanceTraits
{
    void fl_text_CSMSettings_MakeObject(InstancePointer& result, Traits& traits);
};

void InstanceTraits::fl_text_CSMSettings_MakeObject(InstancePointer& result, Traits& traits)
{
    void* memory = AS3_Traits_Alloc(traits);
    Instance* object;
    if (memory)
    {
        object = static_cast<Instance*>(memory);
        fl_Object_ctor_3(object, traits);
        object->vtable = DAT_142f03af0;
        object->unk40 = 0;
        object->unk48 = 0;
        object->unk50 = 0;
    }
    else
    {
        object = 0;
    }
    result.AS3_Value_Pick(object);
}
}   // namespace f4m_1423b0ca0

// @f4 0x1423b0d00
// Scaleform::GFx::AS3::InstanceTraits::fl_text::Font::MakeObject   as3_obj_text_font.cpp:210
namespace f4m_1423b0d10 {
void* AS3_Traits_Alloc(void* object);
void* fl_text_Font_ctor_4(void* object, void* source);
void* AS3_Value_Pick(void* destination, void* value);

void* fl_text_Font_MakeObject(void* object, void* destination, void* source)
{
    void* found = AS3_Traits_Alloc(source);
    if (found)
        found = fl_text_Font_ctor_4(found, source);
    return AS3_Value_Pick(destination, found);
}
}   // namespace f4m_1423b0d10

// @f4 0x1423b0d40
// Scaleform::GFx::AS3::InstanceTraits::fl_text::StaticText::MakeObject   as3_obj_text_statictext.cpp:88
namespace f4m_1423b0d50 {
extern unsigned char DAT_142f042f0[];

struct CreatedObject
{
    unsigned char* unknown000;
};

CreatedObject* AS3_Traits_Alloc(void* source);
void fl_display_DisplayObject_ctor_3(CreatedObject* object, void* source);
void* AS3_Value_Pick(void* output, CreatedObject* object);

void* fl_text_StaticText_MakeObject(void* object, void* output, void* source)
{
    CreatedObject* created = AS3_Traits_Alloc(source);
    if (created != NULL)
    {
        fl_display_DisplayObject_ctor_3(created, source);
        created->unknown000 = DAT_142f042f0;
    }
    else
    {
        created = NULL;
    }
    return AS3_Value_Pick(output, created);
}
}   // namespace f4m_1423b0d50

// @f4 0x1423b0da0
// Scaleform::GFx::AS3::InstanceTraits::fl_text::StyleSheet::MakeObject   as3_obj_text_stylesheet.cpp:623
namespace f4m_1423b0db0 {
// src: PC_PDB_2019 0x1423b0db0 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142f044a0[];
extern uint8_t DAT_142f044c0[];
uint8_t* AS3_Traits_Alloc(uint8_t*);
void AS3_Value_Pick(uint8_t*, uint8_t*);
void Scaleform_StringLH_ctor(uint8_t*);
void fl_events_EventDispatcher_ctor_3(uint8_t*, uint8_t*);

void fl_text_StyleSheet_MakeObject(uint8_t* self, uint8_t* a1, uint8_t* a2)
{
    uint8_t* v0;
    uint8_t* r0;
    r0 = AS3_Traits_Alloc(a2);
    if (((uint64_t)r0 != (uint64_t)0)) {
        fl_events_EventDispatcher_ctor_3(r0, a2);
        *(uint64_t*)(r0) = (uint64_t)DAT_142f044c0;
        *(uint64_t*)(r0 + 0x58) = (uint64_t)DAT_142f044a0;
        ((uint64_t*)(r0 + 0x60))[0] = (uint64_t)0;
        *(uint32_t*)(r0 + 0x68) = 2;
        Scaleform_StringLH_ctor((r0 + 0x70));
        *(uint32_t*)(r0 + 0x80) = 0;
        v0 = r0;
    } else {
        v0 = 0;
    }
    AS3_Value_Pick(a1, v0);
}
}   // namespace f4m_1423b0db0

// @f4 0x1423b0e30
// Scaleform::GFx::AS3::InstanceTraits::fl_text::TextField::MakeObject   as3_obj_text_textfield.cpp:1481
namespace f4m_1423b0e40 {
extern unsigned char DAT_142f04b70[];

struct CreatedObject
{
    unsigned char* unknown000;
};

CreatedObject* AS3_Traits_Alloc(void* source);
void fl_display_InteractiveObject_ctor_3(CreatedObject* object, void* source);
void* AS3_Value_Pick(void* output, CreatedObject* object);

void* fl_text_TextField_MakeObject(void* object, void* output, void* source)
{
    CreatedObject* created = AS3_Traits_Alloc(source);
    if (created != NULL)
    {
        fl_display_InteractiveObject_ctor_3(created, source);
        created->unknown000 = DAT_142f04b70;
    }
    else
    {
        created = NULL;
    }
    return AS3_Value_Pick(output, created);
}
}   // namespace f4m_1423b0e40

// @f4 0x1423b0e90
// Scaleform::GFx::AS3::InstanceTraits::fl_text::TextFormat::MakeObject   as3_obj_text_textformat.cpp:800
namespace f4m_1423b0ea0 {
struct Owner;
struct Target;
struct Node;

Node* AS3_Traits_Alloc(Target* target);
Node* fl_text_TextFormat_ctor_3(Node* node, Target* target);
void* AS3_Value_Pick(Owner* owner, Node* node);

// Finds the target's node, resolves it against the target, and hands the result to the owner.
void* fl_text_TextFormat_MakeObject(void* context, Owner* owner, Target* target)
{
    Node* node = AS3_Traits_Alloc(target);
    if (node)
    {
        node = fl_text_TextFormat_ctor_3(node, target);
    }
    return AS3_Value_Pick(owner, node);
}
}   // namespace f4m_1423b0ea0

// @f4 0x1423b0ed0
// Scaleform::GFx::AS3::InstanceTraits::fl_text::TextLineMetrics::MakeObject   as3_obj_text_textlinemetrics.cpp:87
namespace f4m_1423b0ee0 {
extern unsigned char DAT_142f04d00[];

struct CreatedObject
{
    unsigned char* unknown000;
    uint8_t unknown008[0x38];
    uint64_t unknown040;
    uint64_t unknown048;
    uint64_t unknown050;
    uint64_t unknown058;
    uint64_t unknown060;
    uint64_t unknown068;
};

CreatedObject* AS3_Traits_Alloc(void* context);
void fl_Object_ctor_3(CreatedObject* object, void* context);
void* AS3_Value_Pick(void* source, CreatedObject* object);

void* fl_text_TextLineMetrics_MakeObject(void* output, void* source, void* context)
{
    CreatedObject* created = AS3_Traits_Alloc(context);
    if (created != NULL)
    {
        fl_Object_ctor_3(created, context);
        created->unknown000 = DAT_142f04d00;
        created->unknown040 = 0;
        created->unknown048 = 0;
        created->unknown050 = 0;
        created->unknown058 = 0;
        created->unknown060 = 0;
        created->unknown068 = 0;
    }
    else
    {
        created = NULL;
    }
    return AS3_Value_Pick(source, created);
}
}   // namespace f4m_1423b0ee0

// @f4 0x1423b0f50
// Scaleform::GFx::AS3::InstanceTraits::fl_text::TextSnapshot::MakeObject   as3_obj_text_textsnapshot.cpp:314
namespace f4m_1423b0f60 {
struct Result0;

struct Member40_Result0
{
	char data[0x8];
};

struct Result0
{
	char* p0;
	char pad08[0x38];
	Member40_Result0 k40;
};

extern char DAT_142f05590[];
Result0* AS3_Traits_Alloc(unsigned __int64);
void fl_Object_ctor_3(Result0*, unsigned __int64);
void GFx_StaticTextSnapshotData_ctor(void*);
void AS3_Value_Pick(unsigned __int64, Result0*);

void fl_text_TextSnapshot_MakeObject(void*, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	Result0* r0 = AS3_Traits_Alloc(auiArg2);
	Result0* v0;
	if (r0)
	{
	fl_Object_ctor_3(r0, auiArg2);
	r0->p0 = DAT_142f05590;
	GFx_StaticTextSnapshotData_ctor(&r0->k40);
	v0 = r0;
	}
	else
	{
	v0 = 0;
	}
	AS3_Value_Pick(auiArg1, v0);
}
}   // namespace f4m_1423b0f60

// @f4 0x1423b1e30
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet>::Set   as3_abc_type.h:265
namespace f4m_1423b1e40 {

// Object whose reference count and flag bits share one word at offset 0x20.
struct CountedObject {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint32_t refCountAndFlags;
};

// Handle holding one counted object, or a tagged value that is not a counted object.
struct CountedHandle {
    CountedObject* object;
};

// Releases the reference held on an object (out of line).
void AS3_RefCountBaseGC_ReleaseInternal(CountedObject* object);

// Copy-assigns a handle: retains the new object, releases the old one unless it is tagged, then stores the new pointer.
CountedHandle* AS3_SPtr_Set(CountedHandle* destination, const CountedHandle* source) {
    if (source != destination) {
        CountedObject* newObject = source->object;
        if (newObject) {
            newObject->refCountAndFlags = (newObject->refCountAndFlags + 1) & 0x8fbfffff;
        }
        CountedObject* previous = destination->object;
        if (previous) {
            if (reinterpret_cast<uintptr_t>(previous) & 1) {
                destination->object = reinterpret_cast<CountedObject*>(reinterpret_cast<uintptr_t>(previous) - 1);
            } else {
                uint32_t count = previous->refCountAndFlags;
                if (count & 0x3fffff) {
                    previous->refCountAndFlags = count - 1;
                    AS3_RefCountBaseGC_ReleaseInternal(previous);
                }
            }
        }
        destination->object = source->object;
    }
    return destination;
}
}   // namespace f4m_1423b1e40

// @f4 0x1423b1ea0
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextFormat>::Set   as3_abc_type.h:265
namespace f4m_1423b1eb0 {

// Object whose reference count and flag bits share one word at offset 0x20.
struct CountedObject {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint32_t refCountAndFlags;
};

// Handle holding one counted object, or a tagged value that is not a counted object.
struct CountedHandle {
    CountedObject* object;
};

// Releases the reference held on an object (out of line).
void AS3_RefCountBaseGC_ReleaseInternal(CountedObject* object);

// Copy-assigns a handle: retains the new object, releases the old one unless it is tagged, then stores the new pointer.
CountedHandle* AS3_SPtr_Set_2(CountedHandle* destination, const CountedHandle* source) {
    if (source != destination) {
        CountedObject* newObject = source->object;
        if (newObject) {
            newObject->refCountAndFlags = (newObject->refCountAndFlags + 1) & 0x8fbfffff;
        }
        CountedObject* previous = destination->object;
        if (previous) {
            if (reinterpret_cast<uintptr_t>(previous) & 1) {
                destination->object = reinterpret_cast<CountedObject*>(reinterpret_cast<uintptr_t>(previous) - 1);
            } else {
                uint32_t count = previous->refCountAndFlags;
                if (count & 0x3fffff) {
                    previous->refCountAndFlags = count - 1;
                    AS3_RefCountBaseGC_ReleaseInternal(previous);
                }
            }
        }
        destination->object = source->object;
    }
    return destination;
}
}   // namespace f4m_1423b1eb0

// @f4 0x1423b2020
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet>::SetPtr   as3_abc_type.h:250
namespace f4m_1423b2030 {
void AS3_RefCountBaseGC_ReleaseInternal(void);

uint64_t* AS3_SPtr_SetPtr(uint64_t* arg1, uint64_t arg2)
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
}   // namespace f4m_1423b2030

// @f4 0x1423b20b0
// Scaleform::Render::Text::ParagraphFormat::SetTabStopsNum   text_core.h:487
namespace f4m_1423b20c0 {
struct Object;

struct Object
{
	char pad00[0x22];
	unsigned short u22;
};

unsigned __int64 Text_ParagraphFormat_AllocTabStops();

void Text_ParagraphFormat_SetTabStopsNum(Object* apThis)
{
	unsigned __int64 r0 = Text_ParagraphFormat_AllocTabStops();
	unsigned __int64 v0 = r0;
	apThis->u22 = apThis->u22 | 0x40;
}
}   // namespace f4m_1423b20c0

// @f4 0x1423b30a0
// Scaleform::GFx::AS3::ToAvmTextField   as3_avmtextfield.h:191
namespace f4m_1423b30b0 {
class DispatchInterface1423b30b0_f {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t GFx_AS3_ToAvmTextField(uint64_t arg1)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x6d);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface1423b30b0_f*>(arg1 + (static_cast<uint64_t>(static_cast<uint32_t>(value1)) * 4))->Invoke();
    if (!(callResult1 == 0)) {
        return (callResult1 + 0xffffffffffffffc8ULL);
    }
    return callResult1;
}
}   // namespace f4m_1423b30b0

// @f4 0x1423b30d0
// Scaleform::GFx::AS3::Instances::fl_text::TextField::UpdateAutosizeSettings   as3_obj_text_textfield.cpp:1274
namespace f4m_1423b30e0 {
namespace Scaleform {
namespace Render { namespace Text { class DocView; } }
extern "C" void Text_DocView_SetAutoSizeX(Render::Text::DocView*);
extern "C" void Text_DocView_SetAutoSizeY(Render::Text::DocView*);

namespace Render { namespace Text {
class DocView {
public:
    unsigned char& FormatFlags() { return *(reinterpret_cast<unsigned char*>(this) + 0x148); }
    bool IsWordWrap() { return (FormatFlags() & 8) != 0; }
};
} }

namespace GFx {
class TextField {
public:
    Render::Text::DocView* Document() {
        return *reinterpret_cast<Render::Text::DocView**>(reinterpret_cast<char*>(this) + 0xe0);
    }
    unsigned& Flags() { return *reinterpret_cast<unsigned*>(reinterpret_cast<char*>(this) + 0xfc); }
    void SetAutoSizeX(bool enable) {
        if (enable) Text_DocView_SetAutoSizeX(Document());
        else Document()->FormatFlags() &= ~1;
    }
    void SetAutoSizeY(bool enable) {
        if (enable) Text_DocView_SetAutoSizeY(Document());
        else Document()->FormatFlags() &= ~2;
    }
    void SetDirtyFlag();
};

namespace AS3 { namespace Instances { namespace fl_text {
class TextField {
protected:
    void UpdateAutosizeSettings();
    GFx::TextField* DisplayField() {
        return *reinterpret_cast<GFx::TextField**>(reinterpret_cast<char*>(this) + 0x60);
    }
};

// src: PC_PDB_2019 0x1423b30e0
void TextField::UpdateAutosizeSettings() {
    GFx::TextField* field = DisplayField();
    bool autosize = (field->Flags() & 1) != 0;
    // Q14: Fetch the horizontal setter receiver separately from the flag checks.
    DisplayField()->SetAutoSizeX(autosize && !field->Document()->IsWordWrap());
    field->SetAutoSizeY(autosize);
    field->Flags() |= 0x2000;
    field->SetDirtyFlag();
}
} } }
} }
}   // namespace f4m_1423b30e0

// @f4 0x1423b3160
// `Scaleform::GFx::AS3::Classes::fl_text::Font::enumerateFonts'::`2'::FontsVisitor::Visit   as3_obj_text_font.cpp:246
namespace f4m_1423b3170 {
// The interface the kind is read from.  src: reasoned name
struct KindSourceVtable;

struct KindSource
{
    KindSourceVtable* m_pVtable;  // +0x00
    char pad08[0x10];        // +0x08
    unsigned long long m_uiField18;  // +0x18
};

// The part of the vtable this function uses.  src: reasoned name
struct KindSourceVtable
{
    void* m_pUnused[0x10 / 8];
    unsigned int (*m_pGetKind)(KindSource* aSelf);
};

// The owner whose field is forwarded.  src: reasoned name
struct KindOwner
{
    char pad0[8];
    void* m_pField8;  // +0x08
};

void Scaleform_HashSetBase_Set(void* aTarget, void* aTarget2, unsigned long long* aValue);

// Forwards the value when the source reports the expected kind.
// src: reasoned name
void f_2_FontsVisitor_Visit(KindOwner* aOwner, void* aArg2, KindSource* aSource)
{
    if ((aSource->m_pVtable->m_pGetKind(aSource) & 0xFF00) != 0x200)
        return;

    unsigned long long value = aSource->m_uiField18;
    Scaleform_HashSetBase_Set(aOwner->m_pField8, aOwner->m_pField8, &value);
}
}   // namespace f4m_1423b3170

// @f4 0x1423b31b0
// Scaleform::GFx::AS3::Instances::fl_text::TextFormat::alignGet   as3_obj_text_textformat.cpp:142
namespace f4m_1423b31c0 {
namespace Scaleform
{
namespace GFx
{
class ASStringManager;
struct ASStringNode
{
    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned RefCount;
    unsigned HashFlags;
    unsigned Size;
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }


    void ReleaseNode();
};

class ASStringManager
{
public:
    ASStringNode* GetNullStringNode() { return &NullStringNode; }

private:
    unsigned char allocatorState[0x40];
    ASStringNode EmptyStringNode;
    ASStringNode NullStringNode;
};

class ASConstString
{
protected:
    ASStringNode* pNode;
};

namespace AS3 { class Value; }

class ASString : public ASConstString
{
public:
    ASStringManager* GetManager() const { return pNode->pManager; }
    void operator=(const AS3::Value& value);


    void AssignNode(ASStringNode* node)
    {
        ++node->RefCount;
        pNode->Release();
        pNode = node;
    }
};

namespace AS3
{
class Value
{
public:
    bool IsNull() const
    {
        const unsigned kind = Flags & KindMask;
        return ((kind >= kObject && kind <= kThunkFunction) || kind == kString) && value.VStr == nullptr;
    }

    ASStringNode* GetStringNode() const { return value.VStr; }

private:
    enum KindType { kString = 10, kObject = 12, kThunkFunction = 15, KindMask = 0x1f };

    unsigned Flags;
    uintptr_t Bonus;
    union
    {
        ASStringNode* VStr;
        uintptr_t words[2];
    } value;
};
} // namespace AS3

inline void ASString::operator=(const AS3::Value& value)
{
    if (value.IsNull())
        AssignNode(GetManager()->GetNullStringNode());
    else
        AssignNode(value.GetStringNode());
}

namespace AS3
{

namespace Instances
{
namespace fl_text
{
class TextFormat
{
public:
    void alignGet(ASString& result);

private:
    unsigned char objectState[0x40];
    Value Align;
};

// src: PC_PDB_2019 0x1423b31c0
void TextFormat::alignGet(ASString& result)
{
    result = Align;
}
} // namespace fl_text
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1423b31c0

// @f4 0x1423b3210
// Scaleform::GFx::AS3::Instances::fl_text::TextFormat::alignSet   as3_obj_text_textformat.cpp:149
namespace f4m_1423b3220 {
namespace Scaleform {
namespace GFx {

class ASString;

namespace AS3 {

class Value
{
public:
    void Assign(const Value& other);
    void Assign(const ASString& text);

    uint64_t unk00, unk08, unk10, unk18;
};

namespace Instances {
namespace fl_text {

class TextFormat
{
public:
    void alignSet(const Value& result, const ASString& value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    Value align;
};

// src: STRING "align" (property setter of the ActionScript class flash.text.TextFormat)
void TextFormat::alignSet(const Value&, const ASString& value)
{
    align.Assign(value);
}

}
}
}
}
}
}   // namespace f4m_1423b3220

// @f4 0x1423b3220
// Scaleform::GFx::AS3::Instances::fl_text::TextField::alwaysShowSelectionGet   as3_obj_text_textfield.cpp:260
namespace f4m_1423b3230 {
struct Data_1423b3230 { unsigned char unknown[0xfc]; unsigned flags; };
struct Binding_1423b3230 { unsigned char unknown[0x60]; Data_1423b3230* data; };

void fl_text_TextField_alwaysShowSelectionGet(const Binding_1423b3230* self, unsigned char* result)
{
    *result = (self->data->flags & 0x200u) != 0;
}
}   // namespace f4m_1423b3230

// @f4 0x1423b3240
// Scaleform::GFx::AS3::Instances::fl_text::TextField::alwaysShowSelectionSet   as3_obj_text_textfield.cpp:266
namespace f4m_1423b3250 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_1423b3250;
struct Object2_1423b3250;

struct Object_1423b3250
{
    uint8_t pad0[0x60];
    Object2_1423b3250* m60; // +0x60
};

struct Object2_1423b3250
{
    uint8_t pad0[0xfc];
    int mfc; // +0xfc
};


void* fl_text_TextField_alwaysShowSelectionSet(Object_1423b3250* apArg1, void* apArg2, unsigned char apArg3)
{
    if (apArg3 != 0)
    {
        void* value = apArg1->m60;
        apArg1->m60->mfc |= 0x200;
        return value;
    }
    void* value2 = apArg1->m60;
    apArg1->m60->mfc &= -0x201;
    return value2;
}
}   // namespace f4m_1423b3250

// @f4 0x1423b32f0
// Scaleform::GFx::AS3::Instances::fl_text::TextField::antiAliasTypeSet   as3_obj_text_textfield.cpp:280
namespace f4m_1423b3300 {
struct Flags_1423b3300 {
    char pad[0x148];
    uint8_t flags;
};

struct Target_1423b3300 {
    char pad[0xe0];
    Flags_1423b3300* data;
};

struct Owner_1423b3300 {
    char pad[0x60];
    Target_1423b3300* target;
};

struct StrRef_1423b3300 {
    const char* str;
};

void GFx_TextField_SetDirtyFlag(Target_1423b3300* t);

void fl_text_TextField_antiAliasTypeSet(Owner_1423b3300* self, void* unused, StrRef_1423b3300** name)
{
    Target_1423b3300* t = self->target;
    const char* s = (*name)->str;
    if (strcmp(s, "normal") == 0) {
        t->data->flags &= 0xbf;
    } else if (strcmp(s, "advanced") == 0) {
        t->data->flags |= 0x40;
    }
    GFx_TextField_SetDirtyFlag(t);
}
}   // namespace f4m_1423b3300

// @f4 0x1423b3370
// Scaleform::GFx::AS3::Instances::fl_text::TextField::appendText   as3_obj_text_textfield.cpp:885
namespace f4m_1423b3380 {
extern "C" bool GFx_TextField_HasStyleSheet(void* self);
extern "C" void Text_DocView_AppendText(void* self, void* ptr, int64_t count);
extern "C" void GFx_TextField_SetDirtyFlag(void* self);

struct Cls_1423b3380 {
    uint8_t unk00[0x60];
    void* field60;
};

extern "C" void fl_text_TextField_appendText(Cls_1423b3380* self, void* arg2, void** arg3)
{
    void* rbx = self->field60;
    void** rdi = arg3;
    if (!GFx_TextField_HasStyleSheet(rbx)) {
        void* rdx = *rdi;
        void* rcx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) + 0xe0);
        rdx = *reinterpret_cast<void**>(rdx);
        Text_DocView_AppendText(rcx, rdx, -1);
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rbx) + 0xfc) |= 0x10000U;
        GFx_TextField_SetDirtyFlag(rbx);
    }
}
}   // namespace f4m_1423b3380

// @f4 0x1423b33c0
// Scaleform::GFx::AS3::Instances::fl_text::TextField::autoSizeGet   as3_obj_text_textfield.cpp:292
namespace f4m_1423b33d0 {
struct RefObj_1423b33d0 {
    uint8_t unk00[0x18];
    int32_t refCount;
};

struct Heap_1423b33d0 {
    uint8_t unk00[0x208];
    void* unk208;
};

struct Env_1423b33d0 {
    uint8_t unk00[0x10];
    Heap_1423b33d0* unk10;
};

struct Owner_1423b33d0 {
    uint8_t unk00[0x80];
    Env_1423b33d0* unk80;
};

struct Style_1423b33d0 {
    uint8_t unk00[0x149];
    uint8_t unk149;
};

struct Source_1423b33d0 {
    uint8_t unk00[0xe0];
    Style_1423b33d0* unkE0;
};

struct Node_1423b33d0 {
    uint8_t unk00[0xe0];
    Style_1423b33d0* unkE0;
    uint8_t unkE8[0x14];
    uint8_t unkFC;
};

struct Widget_1423b33d0 {
    uint8_t unk00[0x28];
    Owner_1423b33d0* unk28;
    uint8_t unk30[0x30];
    Node_1423b33d0* unk60;
};

RefObj_1423b33d0* GFx_ASStringManager_CreateConstStringNode(void* heap, const char* text, uint32_t length, uint32_t flags);
void GFx_ASStringNode_ReleaseNode(RefObj_1423b33d0* object);

static inline RefObj_1423b33d0* MakeText_1423b33d0(Widget_1423b33d0* widget, const char* text, uint32_t length)
{
    Heap_1423b33d0* heap = widget->unk28->unk80->unk10;
    void* pool = heap->unk208;
    return GFx_ASStringManager_CreateConstStringNode(pool, text, length, 0);
}
struct TextRef_1423b33d0 {
    RefObj_1423b33d0* object;
};

static inline void AssignText_1423b33d0(Widget_1423b33d0* widget, RefObj_1423b33d0** out, const char* text, uint32_t length)
{
    TextRef_1423b33d0 result;
    result.object = MakeText_1423b33d0(widget, text, length);
    result.object->refCount += 2;
    RefObj_1423b33d0* previous = *out;
    if (--previous->refCount == 0)
        GFx_ASStringNode_ReleaseNode(previous);
    *out = result.object;
    if (--result.object->refCount == 0)
        GFx_ASStringNode_ReleaseNode(result.object);
}

void fl_text_TextField_autoSizeGet(Widget_1423b33d0* widget, RefObj_1423b33d0** out)
{
    if (!(widget->unk60->unkFC & 1)) {
        AssignText_1423b33d0(widget, out, "none", 4);
        return;
    }
    switch (widget->unk60->unkE0->unk149 & 3) {
    case 0:
        AssignText_1423b33d0(widget, out, "left", 4);
        break;
    case 1:
        AssignText_1423b33d0(widget, out, "right", 5);
        break;
    case 2:
        AssignText_1423b33d0(widget, out, "center", 6);
        break;
    }
}
}   // namespace f4m_1423b33d0

// @f4 0x1423b3490
// Scaleform::GFx::AS3::Instances::fl_text::TextField::autoSizeSet   as3_obj_text_textfield.cpp:316
namespace f4m_1423b34a0 {
namespace Scaleform {
namespace Render {
namespace Text {
class DocView {
    enum {
        Flag_AutoSizeX = 1,
        Flag_AutoSizeY = 2,
        Flag_WordWrap = 8,
        AlignmentMask = 3,
        Reformat_Required = 1
    };

    unsigned char reserved[0x148];
    unsigned char layoutFlags;
    unsigned char alignmentFlags;
    unsigned char reservedTextFlags;
    unsigned char reformatFlags;

public:
    enum ViewAlignment { Align_Left, Align_Right, Align_Center };

    ViewAlignment GetAlignment() const
    {
        return static_cast<ViewAlignment>(alignmentFlags & AlignmentMask);
    }
    void SetAlignment(ViewAlignment alignment)
    {
        alignmentFlags = (alignmentFlags & ~AlignmentMask) | alignment;
        reformatFlags |= Reformat_Required;
    }
    bool IsWordWrap() const { return (layoutFlags & Flag_WordWrap) != 0; }
    void ClearAutoSizeX() { layoutFlags &= ~Flag_AutoSizeX; }
    void ClearAutoSizeY() { layoutFlags &= ~Flag_AutoSizeY; }
    void Text_DocView_SetAutoSizeX();
    void Text_DocView_SetAutoSizeY();
};
}
}

namespace GFx {
struct ASStringNode {
    const char* pData;
};

class ASString {
    ASStringNode* pNode;

public:
    const char* ToCStr() const { return pNode->pData; }
    bool operator==(const char* other) const { return strcmp(ToCStr(), other) == 0; }
};

class TextField {
    enum {
        Flag_AutoSize = 1,
        Flag_NeedUpdateLayout = 0x2000
    };

    unsigned char reserved[0xe0];

public:
    Render::Text::DocView* pDocument;

private:
    unsigned char reservedAfterDocument[0x14];
    unsigned int flags;

public:
    bool IsAutoSize() const { return (flags & Flag_AutoSize) != 0; }
    bool IsWordWrap() const { return pDocument->IsWordWrap(); }
    void SetAutoSize(bool enable)
    {
        if (enable)
            flags |= Flag_AutoSize;
        else
            flags &= ~Flag_AutoSize;
    }
    void SetAutoSizeX(bool enable)
    {
        if (enable)
            pDocument->Text_DocView_SetAutoSizeX();
        else
            pDocument->ClearAutoSizeX();
    }
    void SetDirtyFlag();
    void SetNeedUpdateLayoutFlag() { flags |= Flag_NeedUpdateLayout; }
};

namespace AS3 {
class Value;
namespace Instances {
namespace fl_text {
class TextField {
    unsigned char reserved[0x60];
    GFx::TextField* pTextField;

protected:
    void UpdateAutosizeSettings();

public:
    void autoSizeSet(const Value& result, const ASString& value);
};

// src: symbol map, Scaleform AS3 TextField autoSize setter
void TextField::autoSizeSet(const Value&, const ASString& value)
{
    typedef Render::Text::DocView DocView;
    GFx::TextField* field = pTextField;
    const bool oldAutoSize = field->IsAutoSize();
    const DocView::ViewAlignment oldAlignment = field->pDocument->GetAlignment();

    if (value == "none") {
        field->SetAutoSize(false);
        field->pDocument->SetAlignment(DocView::Align_Left);
    } else {
        field->SetAutoSize(true);
        if (value == "left")
            field->pDocument->SetAlignment(DocView::Align_Left);
        else if (value == "right")
            field->pDocument->SetAlignment(DocView::Align_Right);
        else if (value == "center")
            field->pDocument->SetAlignment(DocView::Align_Center);
    }

    if (oldAlignment != field->pDocument->GetAlignment() || oldAutoSize != field->IsAutoSize())
        UpdateAutosizeSettings();
    field->SetDirtyFlag();
}

inline void TextField::UpdateAutosizeSettings()
{
    GFx::TextField* field = pTextField;
    const bool autoSize = field->IsAutoSize();
    pTextField->SetAutoSizeX(autoSize && !field->IsWordWrap());
    if (autoSize)
        field->pDocument->Text_DocView_SetAutoSizeY();
    else
        field->pDocument->ClearAutoSizeY();
    field->SetNeedUpdateLayoutFlag();
    field->SetDirtyFlag();
}
}
}
}
}
}
}   // namespace f4m_1423b34a0

// @f4 0x1423b3670
// Scaleform::GFx::AS3::Instances::fl_text::TextField::backgroundColorGet   as3_obj_text_textfield.cpp:356
namespace f4m_1423b3680 {
namespace Scaleform {
typedef unsigned long UInt32;
namespace GFx {

// Lays out and draws the text of a text field.
class TextDocumentView
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130;
    uint32_t unk138;
    uint32_t backgroundColor;   // alpha in the top byte
};

// The text field on the stage that belongs to the ActionScript object.
class TextField
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8;
    TextDocumentView* pDocument;
};

namespace AS3 {

namespace Instances {
namespace fl_text {

class TextField
{
public:
    void backgroundColorGet(UInt32& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    GFx::TextField* pTextField;
};

// src: STRING "backgroundColor" (property getter of the ActionScript class flash.text.TextField)
void TextField::backgroundColorGet(UInt32& result)
{
    result = pTextField->pDocument->backgroundColor & 0xFFFFFF;
}

}
}
}
}
}
}   // namespace f4m_1423b3680

// @f4 0x1423b3690
// Scaleform::GFx::AS3::Instances::fl_text::TextField::backgroundColorSet   as3_obj_text_textfield.cpp:362
#pragma push_macro("F4_TEXT_FIELD_DECL")
namespace f4m_1423b36a0 {
#ifndef F4_TEXT_FIELD_DECL
#define F4_TEXT_FIELD_DECL
namespace Scaleform { namespace GFx {
class TextField
{
public:
    void SetBackgroundColor(unsigned long);
    void SetBorderColor(unsigned long);
    void SetTextColor(unsigned long);
};
}}
#endif
struct Binding_1423b36a0 { unsigned char unknown[0x60]; Scaleform::GFx::TextField* field; };

void fl_text_TextField_backgroundColorSet(Binding_1423b36a0* self, void*, unsigned long color)
{
    self->field->SetBackgroundColor(color);
}
}   // namespace f4m_1423b36a0
#pragma pop_macro("F4_TEXT_FIELD_DECL")

// @f4 0x1423b36a0
// Scaleform::GFx::AS3::Instances::fl_text::TextField::backgroundGet   as3_obj_text_textfield.cpp:343
namespace f4m_1423b36b0 {
namespace Scaleform {
namespace GFx {

// A colour: its four channels, or all of them as one number.
union Color
{
    uint8_t GetAlpha() const { return channels.alpha; }

    struct
    {
        uint8_t blue, green, red, alpha;
    } channels;
    uint32_t raw;
};

// Layout and look of the text.
class TextDocView
{
public:
    Color GetBackgroundColor() const { return backgroundColor; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130;
    uint32_t unk138;
    Color backgroundColor;
};

class TextField
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8;
    TextDocView* pDocument;
};

namespace AS3 {

namespace Instances {
namespace fl_text {

class TextField
{
public:
    void backgroundGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    GFx::TextField* pField;
};

// src: STRING "background" (property getter of the ActionScript class flash.text.TextField)
void TextField::backgroundGet(bool& result)
{
    result = pField->pDocument->GetBackgroundColor().GetAlpha() != 0;
}

}
}
}
}
}
}   // namespace f4m_1423b36b0

// @f4 0x1423b36c0
// Scaleform::GFx::AS3::Instances::fl_text::TextField::backgroundSet   as3_obj_text_textfield.cpp:349
namespace f4m_1423b36d0 {
namespace Scaleform {
namespace GFx {

// The text field on the stage that belongs to the ActionScript object.
class TextField
{
public:
    void SetBackground(bool value);
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_text {

class TextField
{
public:
    void backgroundSet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    GFx::TextField* pTextField;
};

// src: STRING "background" (property setter of the ActionScript class flash.text.TextField)
void TextField::backgroundSet(const Value&, bool value)
{
    pTextField->SetBackground(value);
}

}
}
}
}
}
}   // namespace f4m_1423b36d0

// @f4 0x1423b36d0
// Scaleform::GFx::AS3::Instances::fl_text::TextFormat::blockIndentGet   as3_obj_text_textformat.cpp:156
#pragma push_macro("AS3_VALUE_ASSIGN_DECL")
namespace f4m_1423b36e0 {
#ifndef AS3_VALUE_ASSIGN_DECL
#define AS3_VALUE_ASSIGN_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value
{
public:
    void Assign_142080fd0(const Value&);
};
}}}
#endif
struct Binding_1423b36e0
{
    unsigned char unknown[0x60];
    Scaleform::GFx::AS3::Value value;
};

void fl_text_TextFormat_blockIndentGet(const Binding_1423b36e0* self, Scaleform::GFx::AS3::Value& result)
{
    result.Assign_142080fd0(self->value);
}
}   // namespace f4m_1423b36e0
#pragma pop_macro("AS3_VALUE_ASSIGN_DECL")

// @f4 0x1423b36e0
// Scaleform::GFx::AS3::Instances::fl_text::TextFormat::blockIndentSet   as3_obj_text_textformat.cpp:163
#pragma push_macro("AS3_VALUE_ASSIGN_DECL")
namespace f4m_1423b36f0 {
#ifndef AS3_VALUE_ASSIGN_DECL
#define AS3_VALUE_ASSIGN_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value
{
public:
    void Assign_142080fd0(const Value&);
};
}}}
#endif
struct Binding_1423b36f0
{
    unsigned char unknown[0x60];
    Scaleform::GFx::AS3::Value value;
};

void fl_text_TextFormat_blockIndentSet(Binding_1423b36f0* self, void*, const Scaleform::GFx::AS3::Value& source)
{
    self->value.Assign_142080fd0(source);
}
}   // namespace f4m_1423b36f0
#pragma pop_macro("AS3_VALUE_ASSIGN_DECL")

// @f4 0x1423b36f0
// Scaleform::GFx::AS3::Instances::fl_text::TextFormat::boldGet   as3_obj_text_textformat.cpp:170
#pragma push_macro("AS3_VALUE_ASSIGN_DECL")
namespace f4m_1423b3700 {
#ifndef AS3_VALUE_ASSIGN_DECL
#define AS3_VALUE_ASSIGN_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value
{
public:
    void Assign_142080fd0(const Value&);
};
}}}
#endif
struct Binding_1423b3700
{
    unsigned char unknown[0xa0];
    Scaleform::GFx::AS3::Value value;
};

void fl_text_TextFormat_boldGet(const Binding_1423b3700* self, Scaleform::GFx::AS3::Value& result)
{
    result.Assign_142080fd0(self->value);
}
}   // namespace f4m_1423b3700
#pragma pop_macro("AS3_VALUE_ASSIGN_DECL")

// @f4 0x1423b3710
// Scaleform::GFx::AS3::Instances::fl_text::TextFormat::boldSet   as3_obj_text_textformat.cpp:177
#pragma push_macro("AS3_VALUE_ASSIGN_DECL")
namespace f4m_1423b3720 {
#ifndef AS3_VALUE_ASSIGN_DECL
#define AS3_VALUE_ASSIGN_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value
{
public:
    void Assign_142080fd0(const Value&);
};
}}}
#endif
struct Binding_1423b3720
{
    unsigned char unknown[0xa0];
    Scaleform::GFx::AS3::Value value;
};

void fl_text_TextFormat_boldSet(Binding_1423b3720* self, void*, const Scaleform::GFx::AS3::Value& source)
{
    self->value.Assign_142080fd0(source);
}
}   // namespace f4m_1423b3720
#pragma pop_macro("AS3_VALUE_ASSIGN_DECL")

// @f4 0x1423b3720
// Scaleform::GFx::AS3::Instances::fl_text::TextField::borderColorGet   as3_obj_text_textfield.cpp:382
namespace f4m_1423b3730 {
namespace Scaleform {
typedef unsigned long UInt32;
namespace GFx {

// Lays out and draws the text of a text field.
class TextDocumentView
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130;
    uint32_t borderColor;   // alpha in the top byte
};

// The text field on the stage that belongs to the ActionScript object.
class TextField
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8;
    TextDocumentView* pDocument;
};

namespace AS3 {

namespace Instances {
namespace fl_text {

class TextField
{
public:
    void borderColorGet(UInt32& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    GFx::TextField* pTextField;
};

// src: STRING "borderColor" (property getter of the ActionScript class flash.text.TextField)
void TextField::borderColorGet(UInt32& result)
{
    result = pTextField->pDocument->borderColor & 0xFFFFFF;
}

}
}
}
}
}
}   // namespace f4m_1423b3730

// @f4 0x1423b3740
// Scaleform::GFx::AS3::Instances::fl_text::TextField::borderColorSet   as3_obj_text_textfield.cpp:388
#pragma push_macro("F4_TEXT_FIELD_DECL")
namespace f4m_1423b3750 {
#ifndef F4_TEXT_FIELD_DECL
#define F4_TEXT_FIELD_DECL
namespace Scaleform { namespace GFx {
class TextField
{
public:
    void SetBackgroundColor(unsigned long);
    void SetBorderColor(unsigned long);
    void SetTextColor(unsigned long);
};
}}
#endif
struct Binding_1423b3750 { unsigned char unknown[0x60]; Scaleform::GFx::TextField* field; };

void fl_text_TextField_borderColorSet(Binding_1423b3750* self, void*, unsigned long color)
{
    self->field->SetBorderColor(color);
}
}   // namespace f4m_1423b3750
#pragma pop_macro("F4_TEXT_FIELD_DECL")

// @f4 0x1423b3750
// Scaleform::GFx::AS3::Instances::fl_text::TextField::borderGet   as3_obj_text_textfield.cpp:369
namespace f4m_1423b3760 {
namespace Scaleform {
namespace GFx {

// A colour: its four channels, or all of them as one number.
union Color
{
    uint8_t GetAlpha() const { return channels.alpha; }

    struct
    {
        uint8_t blue, green, red, alpha;
    } channels;
    uint32_t raw;
};

// Layout and look of the text.
class TextDocView
{
public:
    Color GetBorderColor() const { return borderColor; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130;
    Color borderColor;
};

class TextField
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8;
    TextDocView* pDocument;
};

namespace AS3 {

namespace Instances {
namespace fl_text {

class TextField
{
public:
    void borderGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    GFx::TextField* pField;
};

// src: STRING "border" (property getter of the ActionScript class flash.text.TextField)
void TextField::borderGet(bool& result)
{
    result = pField->pDocument->GetBorderColor().GetAlpha() != 0;
}

}
}
}
}
}
}   // namespace f4m_1423b3760

// @f4 0x1423b3770
// Scaleform::GFx::AS3::Instances::fl_text::TextField::borderSet   as3_obj_text_textfield.cpp:375
namespace f4m_1423b3780 {
namespace Scaleform {
namespace GFx {

// The text field on the stage that belongs to the ActionScript object.
class TextField
{
public:
    void SetBorder(bool value);
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_text {

class TextField
{
public:
    void borderSet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    GFx::TextField* pTextField;
};

// src: STRING "border" (property setter of the ActionScript class flash.text.TextField)
void TextField::borderSet(const Value&, bool value)
{
    pTextField->SetBorder(value);
}

}
}
}
}
}
}   // namespace f4m_1423b3780

// @f4 0x1423b3780
// Scaleform::GFx::AS3::Instances::fl_text::TextField::bottomScrollVGet   as3_obj_text_textfield.cpp:395
namespace f4m_1423b3790 {
extern "C" {
    uint32_t Text_DocView_GetBottomVScroll(void* param1);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    void* unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_a;
    uint64_t unk_field_b;
    uint64_t unk_field_c;
    uint64_t unk_field_d;
    uint64_t unk_field_e;
    void* unk_field_f;
};

void fl_text_TextField_bottomScrollVGet(TargetObject* self, uint32_t* out_param) {
    void* unk_ptr = *(void**)((uint8_t*)self + 0x60);
    void* arg_rcx = *(void**)((uint8_t*)unk_ptr + 0xe0);
    
    uint32_t result = Text_DocView_GetBottomVScroll(arg_rcx);
    
    out_param[0] = result + 1;
}
}   // namespace f4m_1423b3790

// @f4 0x1423b37b0
// Scaleform::GFx::AS3::Instances::fl_text::TextFormat::bulletGet   as3_obj_text_textformat.cpp:184
namespace f4m_1423b37c0 {
// Same code as 0x14165a310 (matched). Original name unknown.

struct Object;

struct Object
{
    uint8_t pad0[0x80];
    unsigned char m80;
};

void AS3_Value_Assign(void*, void*);

void fl_text_TextFormat_bulletGet(Object* apArg1, void* apArg2)
{
    AS3_Value_Assign(apArg2, &apArg1->m80);
}
}   // namespace f4m_1423b37c0

// @f4 0x1423b37d0
// Scaleform::GFx::AS3::Instances::fl_text::TextFormat::bulletSet   as3_obj_text_textformat.cpp:191
#pragma push_macro("AS3_VALUE_ASSIGN_DECL")
namespace f4m_1423b37e0 {
#ifndef AS3_VALUE_ASSIGN_DECL
#define AS3_VALUE_ASSIGN_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value
{
public:
    void Assign_142080fd0(const Value&);
};
}}}
#endif
struct Binding_1423b37e0
{
    unsigned char unknown[0x80];
    Scaleform::GFx::AS3::Value value;
};

void fl_text_TextFormat_bulletSet(Binding_1423b37e0* self, void*, const Scaleform::GFx::AS3::Value& source)
{
    self->value.Assign_142080fd0(source);
}
}   // namespace f4m_1423b37e0
#pragma pop_macro("AS3_VALUE_ASSIGN_DECL")

// @f4 0x1423b37e0
// Scaleform::GFx::AS3::Instances::fl_text::TextField::caretIndexGet   as3_obj_text_textfield.cpp:401
namespace f4m_1423b37f0 {
extern "C" {
    int32_t GFx_TextField_GetCaretIndex(void* param);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    void* member;
};

void fl_text_TextField_caretIndexGet(TargetObject* self, void* out_ptr) {
    void* target = *(void**)((uint8_t*)self + 0x60);
    int32_t result = GFx_TextField_GetCaretIndex(target);
    *(int32_t*)out_ptr = result;
}
}   // namespace f4m_1423b37f0

// @f4 0x1423b3800
// Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot::charCountGet   as3_obj_text_textsnapshot.cpp:159
namespace f4m_1423b3810 {
struct Arg1;

struct Arg1
{
	unsigned int u0;
};

unsigned int GFx_StaticTextSnapshotData_GetCharCount(unsigned __int64);

void fl_text_TextSnapshot_charCountGet(unsigned __int64 auiArg0, Arg1* apArg1)
{
	unsigned int r0 = GFx_StaticTextSnapshotData_GetCharCount(auiArg0 + 0x40);
	unsigned __int64 v0 = r0;
	apArg1->u0 = (unsigned int)v0;
}
}   // namespace f4m_1423b3810

// @f4 0x1423b3820
// Scaleform::GFx::AS3::Instances::fl_text::StyleSheet::clear   as3_obj_text_stylesheet.cpp:267
namespace f4m_1423b3830 {
// Same code as 0x1417d9220 (matched). Original name unknown.

struct Object;

struct Object
{
    uint8_t pad0[0x58];
    unsigned char m58;
};

void Text_StyleManager_ClearStyles(void*);

void fl_text_StyleSheet_clear(Object* apArg1)
{
    Text_StyleManager_ClearStyles(&apArg1->m58);
}
}   // namespace f4m_1423b3830

// @f4 0x1423b3830
// Scaleform::GFx::AS3::Instances::fl_text::TextFormat::colorGet   as3_obj_text_textformat.cpp:198
#pragma push_macro("AS3_VALUE_ASSIGN_DECL")
namespace f4m_1423b3840 {
#ifndef AS3_VALUE_ASSIGN_DECL
#define AS3_VALUE_ASSIGN_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value
{
public:
    void Assign_142080fd0(const Value&);
};
}}}
#endif
struct Binding_1423b3840
{
    unsigned char unknown[0xc0];
    Scaleform::GFx::AS3::Value value;
};

void fl_text_TextFormat_colorGet(const Binding_1423b3840* self, Scaleform::GFx::AS3::Value& result)
{
    result.Assign_142080fd0(self->value);
}
}   // namespace f4m_1423b3840
#pragma pop_macro("AS3_VALUE_ASSIGN_DECL")

// @f4 0x1423b3850
// Scaleform::GFx::AS3::Instances::fl_text::TextFormat::colorSet   as3_obj_text_textformat.cpp:205
#pragma push_macro("AS3_VALUE_ASSIGN_DECL")
namespace f4m_1423b3860 {
#ifndef AS3_VALUE_ASSIGN_DECL
#define AS3_VALUE_ASSIGN_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value
{
public:
    void Assign_142080fd0(const Value&);
};
}}}
#endif
struct Binding_1423b3860
{
    unsigned char unknown[0xc0];
    Scaleform::GFx::AS3::Value value;
};

void fl_text_TextFormat_colorSet(Binding_1423b3860* self, void*, const Scaleform::GFx::AS3::Value& source)
{
    self->value.Assign_142080fd0(source);
}
}   // namespace f4m_1423b3860
#pragma pop_macro("AS3_VALUE_ASSIGN_DECL")

// @f4 0x1423b3860
// Scaleform::GFx::AS3::Instances::fl_text::TextField::condenseWhiteGet   as3_obj_text_textfield.cpp:407
namespace f4m_1423b3870 {
struct Data_1423b3870 { unsigned char unknown[0xfc]; unsigned flags; };
struct Binding_1423b3870 { unsigned char unknown[0x60]; Data_1423b3870* data; };

void fl_text_TextField_condenseWhiteGet(const Binding_1423b3870* self, unsigned char* result)
{
    *result = (self->data->flags & 0x10u) != 0;
}
}   // namespace f4m_1423b3870

// @f4 0x1423b3880
// Scaleform::GFx::AS3::Instances::fl_text::TextField::condenseWhiteSet   as3_obj_text_textfield.cpp:413
namespace f4m_1423b3890 {
struct Flags_1423b3890 { unsigned char unknown[0xfc]; unsigned bits; };
struct Owner_1423b3890 { unsigned char unknown[0x60]; Flags_1423b3890* flags; };

void fl_text_TextField_condenseWhiteSet(Owner_1423b3890* self, void*, bool enabled)
{
    if (enabled)
        self->flags->bits |= 0x10u;
    else
        self->flags->bits &= ~0x10u;
}
}   // namespace f4m_1423b3890

// @f4 0x1423b38a0
// Scaleform::GFx::AS3::Instances::fl_text::TextField::contextMenuGet   as3_obj_text_textfield.cpp:420
namespace f4m_1423b38b0 {
struct Log_1423b38b0
{
    virtual ~Log_1423b38b0();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1423b38b0 { unsigned char unknown[0x20]; Log_1423b38b0* log; };
struct Runtime_1423b38b0 { unsigned char unknown[0x80]; Services_1423b38b0* services; };
struct Binding_1423b38b0 { unsigned char unknown[0x28]; Runtime_1423b38b0* runtime; };
extern const char DAT_142f04ea0[];

void fl_text_TextField_contextMenuGet(const Binding_1423b38b0* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f04ea0);
}
}   // namespace f4m_1423b38b0

// @f4 0x1423b38d0
// Scaleform::GFx::AS3::Instances::fl_text::TextField::defaultTextFormatGet   as3_obj_text_textfield.cpp:1196
namespace f4m_1423b38e0 {
struct Arg1;
struct Object;
struct Type2_60;
struct Type3_e0;
struct Type4_10;
struct Type5_28;
struct Type6_80;

struct Arg1
{
	unsigned __int64 u0;
};

struct Object
{
	char pad00[0x28];
	Type5_28* p28;
	char pad30[0x30];
	Type2_60* p60;
};

struct Type2_60
{
	char pad00[0xe0];
	Type3_e0* pe0;
};

struct Type3_e0
{
	char pad00[0x10];
	Type4_10* p10;
};

struct Type4_10
{
	char pad00[0x30];
	unsigned __int64 u30;
	unsigned __int64 u38;
};

struct Type5_28
{
	char pad00[0x80];
	Type6_80* p80;
};

struct Type6_80
{
	char pad00[0x3a0];
	unsigned __int64 u3a0;
};

void AS3_ASVM_constructInstance(Type6_80*, Arg1*, unsigned __int64, unsigned int, unsigned __int64);
void fl_text_TextFormat_SetTextFormat(unsigned __int64, unsigned __int64, unsigned __int64);

Arg1* fl_text_TextField_defaultTextFormatGet(Object* apThis, Arg1* apArg1)
{
	apArg1->u0 = 0;
	unsigned __int64 v0 = apThis->p60->pe0->p10->u38;
	unsigned __int64 v1 = apThis->p60->pe0->p10->u30;
	AS3_ASVM_constructInstance(apThis->p28->p80, apArg1, apThis->p28->p80->u3a0, 0, 0);
	fl_text_TextFormat_SetTextFormat(apArg1->u0, v1, v0);
	return apArg1;
}
}   // namespace f4m_1423b38e0

// @f4 0x1423b3950
// Scaleform::GFx::AS3::Instances::fl_text::TextField::defaultTextFormatGet   as3_obj_text_textfield.cpp:427
namespace f4m_1423b3960 {
struct Object;
struct Type1_60;
struct Type2_e0;
struct Type3_10;
struct Type4_28;
struct Type5_80;
struct Arg1;

struct Object
{
	char pad00[0x28];
	Type4_28* p28;
	char pad30[0x30];
	Type1_60* p60;
};

struct Type1_60
{
	char pad00[0xe0];
	Type2_e0* pe0;
};

struct Type2_e0
{
	char pad00[0x10];
	Type3_10* p10;
};

struct Type3_10
{
	char pad00[0x30];
	unsigned __int64 u30;
	unsigned __int64 u38;
};

struct Type4_28
{
	char pad00[0x80];
	Type5_80* p80;
};

struct Type5_80
{
	char pad00[0x3a0];
	unsigned __int64 u3a0;
};

struct Arg1
{
	unsigned __int64 u0;
};

void AS3_ASVM_constructInstance(Type5_80*, Arg1*, unsigned __int64, unsigned int, unsigned __int64);
void fl_text_TextFormat_SetTextFormat(unsigned __int64, unsigned __int64, unsigned __int64);

void fl_text_TextField_defaultTextFormatGet_2(Object* apThis, Arg1* apArg1)
{
	unsigned __int64 v0 = apThis->p60->pe0->p10->u38;
	unsigned __int64 v1 = apThis->p60->pe0->p10->u30;
	AS3_ASVM_constructInstance(apThis->p28->p80, apArg1, apThis->p28->p80->u3a0, 0, 0);
	fl_text_TextFormat_SetTextFormat(apArg1->u0, v1, v0);
}
}   // namespace f4m_1423b3960

// @f4 0x1423b3b00
// Scaleform::GFx::AS3::Instances::fl_text::TextField::displayAsPasswordGet   as3_obj_text_textfield.cpp:462
namespace f4m_1423b3b10 {
struct Data_1423b3b10 { unsigned char unknown[0xfc]; unsigned flags; };
struct Binding_1423b3b10 { unsigned char unknown[0x60]; Data_1423b3b10* data; };

void fl_text_TextField_displayAsPasswordGet(const Binding_1423b3b10* self, unsigned char* result)
{
    *result = (self->data->flags & 0x4u) != 0;
}
}   // namespace f4m_1423b3b10

// @f4 0x1423b3b20
// Scaleform::GFx::AS3::Instances::fl_text::TextField::displayAsPasswordSet   as3_obj_text_textfield.cpp:468
namespace f4m_1423b3b30 {
namespace Scaleform {
namespace GFx {

// Layout and look of the text.
class TextDocView
{
public:
    enum { Mode_Password = 0x10 };
    enum { Change_Reformat = 0x02 };

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140;
    uint8_t modeFlags;
    uint8_t unk149, unk14A;
    uint8_t changeFlags;
};

class TextField
{
public:
    enum { Flag_Password = 0x04 };

    void SetDirtyFlag();
    bool IsPassword() const { return (flags >> 2) & 1; }
    void SetPassword(bool password)
    {
        TextDocView* const document = pDocument;
        if (password)
        {
            flags |= Flag_Password;
            document->modeFlags |= TextDocView::Mode_Password;
        }
        else
        {
            flags &= ~Flag_Password;
            document->modeFlags &= ~TextDocView::Mode_Password;
        }
    }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8;
    TextDocView* pDocument;
    uint64_t unkE8, unkF0;
    uint32_t unkF8;
    uint32_t flags;
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_text {

class TextField
{
public:
    void displayAsPasswordSet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    GFx::TextField* pField;
};

// src: STRING "displayAsPassword" (property setter of the ActionScript class flash.text.TextField)
void TextField::displayAsPasswordSet(const Value&, bool value)
{
    GFx::TextField* const field = pField;
    if (field->IsPassword() != value)
    {
        field->SetPassword(value);
        field->pDocument->changeFlags |= TextDocView::Change_Reformat;
    }
    field->SetDirtyFlag();
}

}
}
}
}
}
}   // namespace f4m_1423b3b30

// @f4 0x1423b3b80
// Scaleform::GFx::AS3::Instances::fl_text::TextField::embedFontsGet   as3_obj_text_textfield.cpp:486
namespace f4m_1423b3b90 {
struct Style_1423b3b90 { unsigned char unknown[0x148]; unsigned char value; };
struct Field_1423b3b90 { unsigned char unknown[0xe0]; Style_1423b3b90* style; };
struct Entry_1423b3b90 { unsigned char unknown[0x60]; Field_1423b3b90* field; };

void fl_text_TextField_embedFontsGet(const Entry_1423b3b90* self, bool* result)
{
    *result = (self->field->style->value & 32) == 0;
}
}   // namespace f4m_1423b3b90

// @f4 0x1423b3ba0
// Scaleform::GFx::AS3::Instances::fl_text::TextField::embedFontsSet   as3_obj_text_textfield.cpp:492
namespace f4m_1423b3bb0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_1423b3bb0;
struct Object2_1423b3bb0;
struct Object3_1423b3bb0;

struct Object_1423b3bb0
{
    uint8_t pad0[0x60];
    Object2_1423b3bb0* m60; // +0x60
};

struct Object2_1423b3bb0
{
    uint8_t pad0[0xe0];
    Object3_1423b3bb0* me0; // +0xe0
};

struct Object3_1423b3bb0
{
    uint8_t pad0[0x148];
    unsigned char m148; // +0x148
};


void* fl_text_TextField_embedFontsSet(Object_1423b3bb0* apArg1, void* apArg2, unsigned char apArg3)
{
    if (apArg3 != 0)
    {
        void* value = apArg1->m60;
        apArg1->m60->me0->m148 &= -0x21;
        return value;
    }
    void* value3 = apArg1->m60;
    apArg1->m60->me0->m148 |= 0x20;
    return value3;
}
}   // namespace f4m_1423b3bb0

// @f4 0x1423b40e0
// Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot::findText   as3_obj_text_textsnapshot.cpp:169
namespace f4m_1423b40f0 {
// Scaleform AS3 text snapshot: findText over the snapshot's recorded string.
// The 8-byte Scaleform::String holds a pointer to a refcounted block whose text
// follows the header at offset 0xC; the low two bits of the pointer are flags.
// src: PDB 1.10.155

struct StringDataDesc
{
    unsigned __int64 Size;
    long RefCount;
    char Data[1];
};

struct String
{
    union
    {
        StringDataDesc* pData;
        unsigned __int64 HeapTypeBits;
    };

    StringDataDesc* GetData() const { return (StringDataDesc*)(HeapTypeBits & ~(unsigned __int64)3); }
    const char* ToCStr() const { return GetData()->Data; }
};

struct ASStringNode
{
    const char* pData;
    void* pManager;
    union
    {
        ASStringNode* pLower;
        ASStringNode* pNextAlloc;
    };
    unsigned int RefCount;
    unsigned int HashFlags;
    unsigned int Size;
};

struct ASString
{
    ASStringNode* pNode;
};

class MemoryHeap
{
public:
    virtual void Destructor();
    virtual void CreateArena(unsigned __int64 arena, void* sysAlloc);
    virtual void DestroyArena(unsigned __int64 arena);
    virtual bool ArenaIsEmpty(unsigned __int64 arena);
    virtual MemoryHeap* CreateHeap(const char* name, const void* desc);
    virtual void SetLimitHandler(void* handler);
    virtual void SetLimit(unsigned __int64 limit);
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(unsigned __int64 size, unsigned __int64 align, const void* info);
    virtual void* Alloc_2(unsigned __int64 size, const void* info);
    virtual void* Realloc(void* ptr, unsigned __int64 size);
    virtual void Free(void* ptr);
};

// Scaleform::GFx::StaticTextSnapshotData, only used here by reference.
struct StaticTextSnapshotData
{
    void* StaticTextCharRefs[3];
    unsigned __int64 SnapshotString;
    unsigned int SelectColor;
};

// AS3 instance base of TextSnapshot; the snapshot data follows it.
struct TextSnapshotBase
{
    unsigned char Object[0x40];
};

struct TextSnapshot : TextSnapshotBase
{
    StaticTextSnapshotData SnapshotData;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;  // src: PDB 1.10.155 Scaleform::Memory::pGlobalHeap

extern void Scaleform_String_ctor(String* self, const char* pstr, unsigned int size);
extern int GFx_StaticTextSnapshotData_FindTextA(StaticTextSnapshotData* self, unsigned __int64 beginIndex, const char* ptext,
                         bool caseSensitive);

// Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot::findText  // src: PDB 1.10.155
void fl_text_TextSnapshot_findText(TextSnapshot* self, int* result, int beginIndex, const ASString* textToFind, bool caseSensitive)
{
    String query;
    Scaleform_String_ctor(&query, textToFind->pNode->pData, textToFind->pNode->Size);
    int found = GFx_StaticTextSnapshotData_FindTextA(&self->SnapshotData, (unsigned __int64)beginIndex, query.ToCStr(), caseSensitive);
    *result = found;

    StringDataDesc* pdata = query.GetData();
    if (_InterlockedDecrement(&pdata->RefCount) == 0)
        Scaleform_Memory_pGlobalHeap->Free(pdata);
}
}   // namespace f4m_1423b40f0

// @f4 0x1423b4160
// Scaleform::GFx::AS3::Instances::fl_text::TextFormat::fontGet   as3_obj_text_textformat.cpp:212
namespace f4m_1423b4170 {
// Stores the object held by the AS3 value at +0xe0 into the counted pointer `result`; when the value is an object
// kind (10, or 12..15) without an object, the fallback object embedded at +0x68 of the current result's owner (+8) is
// used instead. The new object is referenced before the old one is released (GFx_ASStringNode_ReleaseNode on the last release).
// Real names unknown. src: Scaleform SDK (AS3::Value kinds in the low 5 bits).

struct Owner1423b4170;

struct GCObject1423b4170
{
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            GFx_ASStringNode_ReleaseNode();
    }
    void GFx_ASStringNode_ReleaseNode() throw();

    void* vtable;              // 00
    Owner1423b4170* owner;     // 08
    char unk10[0x18 - 0x10];
    int32_t RefCount;          // 18
};

struct Owner1423b4170
{
    char unk00[0x68];
    GCObject1423b4170 fallback;   // 68
};

struct ObjectRef1423b4170
{
    ObjectRef1423b4170& operator=(GCObject1423b4170* p)
    {
        p->AddRef();
        pObject->Release();
        pObject = p;
        return *this;
    }

    GCObject1423b4170* pObject;
};

struct Holder1423b4170
{
    void GetObject(ObjectRef1423b4170& result);

    char unk00[0xe0];
    uint32_t valueFlags;            // e0: kind in the low 5 bits
    char unke4[0xf0 - 0xe4];
    GCObject1423b4170* valueObject; // f0
};

void Holder1423b4170::GetObject(ObjectRef1423b4170& result)
{
    uint32_t kind = valueFlags & 0x1f;
    if ((kind - 12 <= 3 || kind == 10) && !valueObject)
        result = &result.pObject->owner->fallback;
    else
        result = valueObject;
}
}   // namespace f4m_1423b4170

// @f4 0x1423b41c0
// Scaleform::GFx::AS3::Instances::fl_text::Font::fontNameGet   as3_obj_text_font.cpp:57
namespace f4m_1423b41d0 {
struct ASStringNode
{
    const char* pData;
    void* pManager;
    void* pLowerOrNext;
    unsigned int RefCount;
    unsigned int HashFlags;
    unsigned int Size;
};

struct ASString
{
    ASStringNode* pNode;
};

struct RenderFont
{
    virtual void Reserved() = 0;
    virtual const char* GetName() = 0;
};

struct FontTraits
{
    char pad0[0x80];
    void* pVM;
};

struct FontVM
{
    char pad0[0x10];
    void* pStringManagerRef;
};

struct StringManagerRefObj
{
    char pad0[0x208];
    void* pStringManager;
};

struct Font
{
    char pad0[0x28];
    FontTraits* pTraits;
    char pad1[0x10];
    RenderFont* pFont;
    ASString fontName;
};

union ValueRef
{
    void* VObj;
    const void* pTraits;
};

struct ScratchRef
{
    ValueRef padding;
    ValueRef ref;
    ScratchRef() {}
};

struct ValueStruct
{
    void* VStr;
    ValueRef V2;
};

struct Value
{
    int Flags;
    char pad0[4];
    void* Bonus;
    union
    {
        double VNumber;
        ValueStruct VS;
    } value;
};

extern "C"
{
    void AS3_Value_Assign_2(Value* result, const ASString* value);
    void AS3_Value_ReleaseInternal(Value* result);
    void AS3_Value_ReleaseWeakRef(Value* result);
    ASStringNode* GFx_ASStringManager_CreateStringNode(void* pStringManager, const char* name);
    unsigned int GFx_ASConstString_GetLength(const ASString* str);
    void GFx_ASStringNode_ReleaseNode(ASStringNode* node);
}

// Scaleform::GFx::AS3::Instances::fl_text::Font::fontNameGet  // src: PDB 1.10.155
void fl_text_Font_fontNameGet(Font* self, Value* result)
{
    RenderFont* pFont = self->pFont;
    ScratchRef scratch;
    ValueRef* scratchRef = &scratch.ref;
    if (pFont != nullptr)
    {
        StringManagerRefObj* manager = (StringManagerRefObj*)((FontVM*)self->pTraits->pVM)->pStringManagerRef;
        const char* name = pFont->GetName();
        ASString node;
        node.pNode = GFx_ASStringManager_CreateStringNode(manager->pStringManager, name);
        ++node.pNode->RefCount;
        AS3_Value_Assign_2(result, &node);
        ASStringNode* allocated = node.pNode;
        if (--allocated->RefCount == 0)
            GFx_ASStringNode_ReleaseNode(allocated);
    }
    else
    {
        ASString* fontName = &self->fontName;
        if (GFx_ASConstString_GetLength(fontName) != 0)
        {
            AS3_Value_Assign_2(result, fontName);
            return;
        }
        ValueRef saved = *scratchRef;
        int flags = result->Flags;
        if ((flags & 0x1F) > 9)
        {
            unsigned char weak = (unsigned char)((unsigned int)flags >> 9);
            if (weak & 1)
                AS3_Value_ReleaseWeakRef(result);
            else
                AS3_Value_ReleaseInternal(result);
        }
        ValueStruct emptyString;
        emptyString.VStr = nullptr;
        emptyString.V2 = saved;
        result->Flags &= 0xFFFFFFEC;
        result->Flags |= 0xC;
        result->value.VS = emptyString;
    }
}
}   // namespace f4m_1423b41d0

// @f4 0x1423b42a0
// Scaleform::GFx::AS3::Instances::fl_text::TextFormat::fontSet   as3_obj_text_textformat.cpp:219
namespace f4m_1423b42b0 {
namespace Scaleform {
namespace GFx {

class ASString;

namespace AS3 {

class Value
{
public:
    void Assign(const Value& other);
    void Assign(const ASString& text);

    uint64_t unk00, unk08, unk10, unk18;
};

namespace Instances {
namespace fl_text {

class TextFormat
{
public:
    void fontSet(const Value& result, const ASString& value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8;
    Value font;
};

// src: STRING "font" (property setter of the ActionScript class flash.text.TextFormat)
void TextFormat::fontSet(const Value&, const ASString& value)
{
    font.Assign(value);
}

}
}
}
}
}
}   // namespace f4m_1423b42b0

// @f4 0x1423b44f0
// Scaleform::GFx::AS3::Instances::fl_text::TextField::getCharBoundaries   as3_obj_text_textfield.cpp:1208
namespace f4m_1423b4500 {
void fl_text_TextField_getCharBoundaries(void* context, uint64_t* result);

uint64_t* fl_text_TextField_getCharBoundaries_2(void* context, uint64_t* result)
{
    *result = 0;
    fl_text_TextField_getCharBoundaries(context, result);
    return result;
}
}   // namespace f4m_1423b4500

// @f4 0x1423b4720
// Scaleform::GFx::AS3::Instances::fl_text::TextField::getCharIndexAtPoint   as3_obj_text_textfield.cpp:915
namespace f4m_1423b4730 {
// src: Scaleform GFx 4 (Instances::fl_text::TextField::getCharIndexAtPoint, the AS3 TextField.getCharIndexAtPoint
// method): converts the pixel point to twips and asks the text field's document view for the character index.


namespace Scaleform { namespace Render { namespace Text {
    class DocView
    {
    public:
        size_t Text_DocView_GetCharIndexAtPoint(float x, float y);   // GetCharIndexAtPoint
    };
}}}

namespace Scaleform { namespace GFx {
    template <class C> class Ptr
    {
    public:
        C* GetPtr() const { return pObject; }
        C* operator->() const { return pObject; }
        C* pObject;
    };

    template <typename T> inline T PixelsToTwips(T pixels) { return T(pixels * 20); }

    class DisplayObjectBase
    {
    public:
        char unk00[0xe0];
    };

    class TextField : public DisplayObjectBase
    {
    public:
        size_t GetCharIndexAtPoint(float x, float y) { return pDocument->Text_DocView_GetCharIndexAtPoint(x, y); }

        Ptr<Render::Text::DocView> pDocument;   // e0
    };

namespace AS3 { namespace Instances { namespace fl_text {
    class TextField
    {
    public:
        GFx::TextField* GetTextField() const { return static_cast<GFx::TextField*>(pDispObj.GetPtr()); }
        void getCharIndexAtPoint(int32_t& result, double x, double y);

        char unk00[0x60];
        Ptr<GFx::DisplayObjectBase> pDispObj;   // 60
    };

    void TextField::getCharIndexAtPoint(int32_t& result, double x, double y)
    {
        size_t pos = GetTextField()->GetCharIndexAtPoint(float(PixelsToTwips(x)), float(PixelsToTwips(y)));
        result = (pos != (size_t)-1) ? (int32_t)pos : -1;
    }
}}}
}}
}   // namespace f4m_1423b4730

// @f4 0x1423b4770
// Scaleform::GFx::AS3::Instances::fl_text::TextField::getFirstCharInParagraph   as3_obj_text_textfield.cpp:925
namespace f4m_1423b4780 {
struct Inner_1423b4780
{
    char pad0[0xe0];
    void* lookup;       // 0xe0
};

struct Owner_1423b4780
{
    void fl_text_TextField_getFirstCharInParagraph(int* result, int index);

    char pad0[0x60];
    Inner_1423b4780* inner;     // 0x60
};

int64_t Text_DocView_GetFirstCharInParagraph(void* lookup, int index);

void Owner_1423b4780::fl_text_TextField_getFirstCharInParagraph(int* result, int index)
{
    if (index < 0) { *result = -1; return; }
    void* lookup = inner->lookup;
    int64_t found = Text_DocView_GetFirstCharInParagraph(lookup, index);
    *result = (found != -1) ? (int)found : -1;
}
}   // namespace f4m_1423b4780

// @f4 0x1423b47f0
// Scaleform::GFx::AS3::Instances::fl_text::TextField::getImageReference   as3_obj_text_textfield.cpp:939
namespace f4m_1423b4800 {
struct Log_1423b4800
{
    virtual ~Log_1423b4800();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1423b4800 { unsigned char unknown[0x20]; Log_1423b4800* log; };
struct Runtime_1423b4800 { unsigned char unknown[0x80]; Services_1423b4800* services; };
struct Binding_1423b4800 { unsigned char unknown[0x28]; Runtime_1423b4800* runtime; };
extern const char DAT_142f05068[];

void fl_text_TextField_getImageReference(const Binding_1423b4800* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f05068);
}
}   // namespace f4m_1423b4800

// @f4 0x1423b4820
// Scaleform::GFx::AS3::Instances::fl_text::TextField::getLineIndexAtPoint   as3_obj_text_textfield.cpp:946
namespace f4m_1423b4830 {
namespace Scaleform {
namespace Render {
namespace Text {
// src: PC_PDB_2019 0x1423b4830
class DocView {
public:
    unsigned GetLineIndexAtPoint(float x, float y);
};
}
}

namespace GFx {
// src: reasoned (field offset only)
class TextField {
public:
    char pad[0xe0];
    Render::Text::DocView* pDocument;
    Render::Text::DocView* GetDocument() const { return pDocument; }
};

namespace AS3 {
namespace Instances {
namespace fl_text {

// src: PC_PDB_2019 0x1423b4830
class TextField {
public:
    void getLineIndexAtPoint(long& result, double x, double y);

    char pad[0x60];
    GFx::TextField* pDispObj;
    GFx::TextField* GetTextField() const { return pDispObj; }
};

static inline double PixelsToTwips(double v) { return v * 20.0; } // src: reasoned

void TextField::getLineIndexAtPoint(long& result, double x, double y)
{
    GFx::TextField* ptxtDisp = GetTextField();
    unsigned i = ptxtDisp->GetDocument()->GetLineIndexAtPoint(float(PixelsToTwips(x)), float(PixelsToTwips(y)));
    result = (i != ~0u) ? (long)i : -1;
}

}
}
}
}
}
}   // namespace f4m_1423b4830

// @f4 0x1423b4870
// Scaleform::GFx::AS3::Instances::fl_text::TextField::getLineIndexOfChar   as3_obj_text_textfield.cpp:956
namespace f4m_1423b4880 {
extern "C" int32_t Text_DocView_GetLineIndexOfChar(void* self, uint32_t index);

extern "C" void fl_text_TextField_getLineIndexOfChar(void* self, uint32_t* out, int32_t index)
{
    if (index < 0) {
        *out = 0xFFFFFFFFU;
        return;
    }
    void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x60);
    void* q = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0xE0);
    int32_t r = Text_DocView_GetLineIndexOfChar(q, static_cast<uint32_t>(index));
    uint32_t v = 0xFFFFFFFFU;
    if (r != -1) {
        v = static_cast<uint32_t>(r);
    }
    *out = v;
}
}   // namespace f4m_1423b4880

// @f4 0x1423b48b0
// Scaleform::GFx::AS3::Instances::fl_text::TextField::getLineLength   as3_obj_text_textfield.cpp:970
namespace f4m_1423b48c0 {
extern "C" uint64_t Text_DocView_GetLineLength(void* self, uint32_t index, uint32_t unused);

extern "C" void fl_text_TextField_getLineLength(void* self, uint32_t* out, int32_t index)
{
    if (index < 0) {
        *out = 0xFFFFFFFF;
        return;
    }
    void* inner = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x60);
    void* target = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(inner) + 0xE0);
    uint64_t result = Text_DocView_GetLineLength(target, static_cast<uint32_t>(index), 0);
    *out = (result != 0xFFFFFFFFFFFFFFFFULL) ? static_cast<uint32_t>(result) : 0xFFFFFFFF;
}
}   // namespace f4m_1423b48c0

// @f4 0x1423b4900
// Scaleform::GFx::AS3::Instances::fl_text::TextField::getLineMetrics   as3_obj_text_textfield.cpp:1220
namespace f4m_1423b4910 {
struct Self;
struct Result;
void fl_text_TextField_getLineMetrics(Self* self, Result** out);

// Clears the out pointer, lets the helper fill it, and returns it.
Result** fl_text_TextField_getLineMetrics_2(Self* self, Result** out)
{
    *out = 0;
    fl_text_TextField_getLineMetrics(self, out);
    return out;
}
}   // namespace f4m_1423b4910

// @f4 0x1423b4c30
// Scaleform::GFx::AS3::Instances::fl_text::TextField::getLineOffset   as3_obj_text_textfield.cpp:1006
namespace f4m_1423b4c40 {
extern "C" uint64_t Text_DocView_GetLineOffset(void* self, uint32_t index);

extern "C" void fl_text_TextField_getLineOffset(void* self, uint32_t* out, int32_t index)
{
    if (index < 0) {
        *out = 0xFFFFFFFFU;
        return;
    }
    void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x60);
    void* q = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0xE0);
    uint64_t r = Text_DocView_GetLineOffset(q, static_cast<uint32_t>(index));
    uint32_t v = 0xFFFFFFFFU;
    if (r != 0xFFFFFFFFFFFFFFFFULL) {
        v = static_cast<uint32_t>(r);
    }
    *out = v;
}
}   // namespace f4m_1423b4c40

// @f4 0x1423b4dc0
// Scaleform::GFx::AS3::Instances::fl_text::TextField::getParagraphLength   as3_obj_text_textfield.cpp:1036
namespace f4m_1423b4dd0 {
uint64_t Text_DocView_GetParagraphLength(uint64_t, int64_t);

uint64_t fl_text_TextField_getParagraphLength(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x60);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0xe0);
    const uint64_t callResult1 = Text_DocView_GetParagraphLength(value2, static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg3))));
    *reinterpret_cast<uint32_t*>(arg2) = static_cast<uint32_t>(callResult1);
    return callResult1;
}
}   // namespace f4m_1423b4dd0

// @f4 0x1423b4df0
// Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot::getSelected   as3_obj_text_textsnapshot.cpp:181
namespace f4m_1423b4e00 {
// Applies the count to the owner's sub-object.  src: reasoned name
extern "C" bool GFx_StaticTextSnapshotData_IsSelected(void* aSub, long long a3, long long aCount);

// The owner.  src: reasoned name
struct Self
{
    char pad000[0x40];
};

// Applies the requested count and stores the result.
// src: reasoned name
void fl_text_TextSnapshot_getSelected(Self* self, bool* a2, int a3, int a4)
{
    int count = (a4 > a3) ? a4 : (a3 + 1);
    *a2 = GFx_StaticTextSnapshotData_IsSelected((char*)self + 0x40, a3, count);
}
}   // namespace f4m_1423b4e00

// @f4 0x1423b4e20
// Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot::getSelectedText   as3_obj_text_textsnapshot.cpp:194
namespace f4m_1423b4e30 {
struct Counted_1423b4e30
{
    char pad00[0x18];
    int32_t refCount;               // 0x18
};

struct Allocator_1423b4e30
{
    virtual void Unused00();
    virtual void Unused08();
    virtual void Unused10();
    virtual void Unused18();
    virtual void Unused20();
    virtual void Unused28();
    virtual void Unused30();
    virtual void Unused38();
    virtual void Unused40();
    virtual void Unused48();
    virtual void Unused50();
    virtual void Unused58();
    virtual void Free(void* block);     // 0x60
};

struct Buffer_1423b4e30
{
    uint64_t length;                // 0x00 (top bit is a flag)
    volatile long refCount;         // 0x08
    char data[1];                   // 0x0c
};

struct Pool_1423b4e30
{
    char pad00[0x208];
    void* strings;                  // 0x208
};

struct Level2_1423b4e30
{
    char pad00[0x10];
    Pool_1423b4e30* pool;           // 0x10
};

struct Level1_1423b4e30
{
    char pad00[0x80];
    Level2_1423b4e30* inner;        // 0x80
};

struct Owner_1423b4e30
{
    char pad00[0x28];
    Level1_1423b4e30* context;      // 0x28
    char pad30[0x10];
    char source[1];                 // 0x40
};

extern Allocator_1423b4e30* Scaleform_Memory_pGlobalHeap;

// StaticTextSnapshotData::GetSelectedText (returns a Scaleform::String by hidden pointer)
void GFx_StaticTextSnapshotData_GetSelectedText(void* source, uint64_t* result, bool includeLineEndings);
Counted_1423b4e30* GFx_ASStringManager_CreateStringNode_2(void* strings, const char* data, uint64_t length);
void GFx_ASStringNode_ReleaseNode(Counted_1423b4e30* object);

// TextSnapshot::getSelectedText(ASString& result, bool includeLineEndings) (PC_PDB_2019 0x1423b4e30)
void fl_text_TextSnapshot_getSelectedText(Owner_1423b4e30* self, Counted_1423b4e30** dst, bool includeLineEndings)
{
    uint64_t tagged;
    GFx_StaticTextSnapshotData_GetSelectedText(self->source, &tagged, includeLineEndings);
    void* strings = self->context->inner->pool->strings;
    Buffer_1423b4e30* buf = (Buffer_1423b4e30*)(tagged & ~3ull);
    Counted_1423b4e30* created = GFx_ASStringManager_CreateStringNode_2(strings, buf->data, buf->length & 0x7fffffffffffffffull);
    created->refCount += 2;
    Counted_1423b4e30* old = *dst;
    if (--old->refCount == 0)
        GFx_ASStringNode_ReleaseNode(old);
    *dst = created;
    if (--created->refCount == 0)
        GFx_ASStringNode_ReleaseNode(created);
    buf = (Buffer_1423b4e30*)(tagged & ~3ull);
    if (_InterlockedDecrement(&buf->refCount) == 0)
        Scaleform_Memory_pGlobalHeap->Free(buf);
}
}   // namespace f4m_1423b4e30

// @f4 0x1423b62f0
// Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot::getText   as3_obj_text_textsnapshot.cpp:204
namespace f4m_1423b6300 {
struct RefObj_1423b33d0;

struct IntermediateC_1423b6300;
struct IntermediateB_1423b6300;
struct IntermediateA_1423b6300;

struct Manager_1423b6300 {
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
    virtual void unk60(void* handle);
};

extern Manager_1423b6300* Scaleform_Memory_pGlobalHeap;

struct IntermediateC_1423b6300 {
    uint8_t unk00[0x208];                
    void* unk208;                        
};

struct IntermediateB_1423b6300 {
    uint8_t unk00[0x10];                 
    IntermediateC_1423b6300* unk10;      
};

struct IntermediateA_1423b6300 {
    uint8_t unk00[0x80];                 
    IntermediateB_1423b6300* unk80;      
};

struct Context_1423b6300 {
    uint64_t unk00;                      
    uint64_t unk08;                      
    uint64_t unk10;                      
    uint64_t unk18;                      
    uint64_t unk20;                      
    IntermediateA_1423b6300* unk28;      
    uint64_t unk30;                      
    uint64_t unk38;                      
    uint8_t unk40;                       
};

struct HandleData_1423b6300 {
    uint64_t value;                      
    long refCount;                       
    uint8_t unk0c;                       
};

struct LocalState_1423b6300 {
    uint64_t handle;                     
};

struct RefObject_1423b6300 {
    uint8_t unk00[0x18];                 
    long refCount;                       
};

void GFx_StaticTextSnapshotData_GetSubString(void* arg, LocalState_1423b6300* state, int64_t index, int64_t maxIndex, uint8_t flag);

RefObject_1423b6300* GFx_ASStringManager_CreateStringNode_2(void* arg1, void* arg2, uint64_t arg3);
void GFx_ASStringNode_ReleaseNode(RefObj_1423b33d0*);

void fl_text_TextSnapshot_getText(Context_1423b6300* context, RefObject_1423b6300** slot, int index1, int index2, uint8_t flag)
{
    int adjusted = index2 > index1 ? index2 : index1 + 1;

    LocalState_1423b6300 state;
    GFx_StaticTextSnapshotData_GetSubString(&context->unk40, &state, (int64_t)index1, (int64_t)adjusted, flag);

    HandleData_1423b6300* base = (HandleData_1423b6300*)(state.handle & ~3ull);
    void* target = context->unk28->unk80->unk10->unk208;
    RefObject_1423b6300* result = GFx_ASStringManager_CreateStringNode_2(target, &base->unk0c, base->value & 0x7FFFFFFFFFFFFFFFULL);

    result->refCount += 2;

    RefObject_1423b6300* previous = *slot;
    if (--previous->refCount == 0)
        GFx_ASStringNode_ReleaseNode((RefObj_1423b33d0*)previous);

    *slot = result;
    if (--result->refCount == 0)
        GFx_ASStringNode_ReleaseNode((RefObj_1423b33d0*)result);

    HandleData_1423b6300* finalHandle = (HandleData_1423b6300*)(state.handle & ~3ull);
    if (_InterlockedDecrement(&finalHandle->refCount) == 0)
        Scaleform_Memory_pGlobalHeap->unk60(finalHandle);
}
}   // namespace f4m_1423b6300

// @f4 0x1423b63b0
// Scaleform::GFx::AS3::Instances::fl_text::TextField::getTextFormat   as3_obj_text_textfield.cpp:1226
namespace f4m_1423b63c0 {
struct Self;
struct Result;
void fl_text_TextField_getTextFormat(Self* self, Result** out);

// Clears the out pointer, lets the helper fill it, and returns it.
Result** fl_text_TextField_getTextFormat_2(Self* self, Result** out)
{
    *out = 0;
    fl_text_TextField_getTextFormat(self, out);
    return out;
}
}   // namespace f4m_1423b63c0

// @f4 0x1423b6560
// Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot::getTextRunInfo   as3_obj_text_textsnapshot.cpp:263
namespace f4m_1423b6570 {
struct Self;
struct Result;
void fl_text_TextSnapshot_getTextRunInfo(Self* self, Result** out);

// Clears the out pointer, lets the helper fill it, and returns it.
Result** fl_text_TextSnapshot_getTextRunInfo_2(Self* self, Result** out)
{
    *out = 0;
    fl_text_TextSnapshot_getTextRunInfo(self, out);
    return out;
}
}   // namespace f4m_1423b6570

// @f4 0x1423b66b0
// Scaleform::GFx::AS3::Instances::fl_text::TextField::gridFitTypeGet   as3_obj_text_textfield.cpp:502
namespace f4m_1423b66c0 {
struct Log_1423b66c0
{
    virtual ~Log_1423b66c0();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1423b66c0 { unsigned char unknown[0x20]; Log_1423b66c0* log; };
struct Runtime_1423b66c0 { unsigned char unknown[0x80]; Services_1423b66c0* services; };
struct Binding_1423b66c0 { unsigned char unknown[0x28]; Runtime_1423b66c0* runtime; };
extern const char DAT_142f04ee8[];

void fl_text_TextField_gridFitTypeGet(const Binding_1423b66c0* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f04ee8);
}
}   // namespace f4m_1423b66c0

// @f4 0x1423b66e0
// Scaleform::GFx::AS3::Instances::fl_text::TextField::gridFitTypeSet   as3_obj_text_textfield.cpp:509
namespace f4m_1423b66f0 {
struct Log_1423b66f0
{
    virtual ~Log_1423b66f0();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1423b66f0 { unsigned char unknown[0x20]; Log_1423b66f0* log; };
struct Runtime_1423b66f0 { unsigned char unknown[0x80]; Services_1423b66f0* services; };
struct Binding_1423b66f0 { unsigned char unknown[0x28]; Runtime_1423b66f0* runtime; };
extern const char DAT_142f04f28[];

void fl_text_TextField_gridFitTypeSet(const Binding_1423b66f0* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f04f28);
}
}   // namespace f4m_1423b66f0

// @f4 0x1423b6710
// Scaleform::GFx::AS3::Instances::fl_text::Font::hasGlyphs   as3_obj_text_font.cpp:110
namespace f4m_1423b6720 {
namespace Scaleform {
namespace UTF8Util { unsigned long DecodeNextChar_Advance0(const char** putf8Buffer); }
namespace Render {
class Font {
public:
    virtual ~Font();
    virtual void v1();
    virtual int GetGlyphIndex(uint16_t code);
};
}
template <class C> class Ptr {
public:
    C* operator->() const { return pObject; }
    operator C*() const { return pObject; }
    C* pObject;
};
namespace GFx {
struct ASStringNode {
    const char* pData;   // 00
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t Size;       // 20
};
class ASString {
public:
    const char* ToCStr() const { return pNode->pData; }
    uint32_t GetSize() const { return pNode->Size; }
    ASStringNode* pNode;
};
namespace AS3 { namespace Instances { namespace fl_text {
class Font {
public:
    void hasGlyphs(bool& result, const ASString& str);
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    Ptr<Render::Font> pFont;   // 40
};
}}}
}
}

using namespace Scaleform;

// src: PC_PDB_2019 0x1423b6720
void Scaleform::GFx::AS3::Instances::fl_text::Font::hasGlyphs(bool& result, const ASString& str) {
    if (pFont) {
        const char* pstr = str.ToCStr();
        const char* pend = pstr + str.GetSize();
        result = true;
        while (pstr < pend) {
            unsigned long ch = UTF8Util::DecodeNextChar_Advance0(&pstr);
            if (ch == 0)
                --pstr;
            if (pFont->GetGlyphIndex(static_cast<uint16_t>(ch)) < 0) {
                result = false;
                return;
            }
        }
    } else {
        result = false;
    }
}
}   // namespace f4m_1423b6720

// @f4 0x1423b67b0
// Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot::hitTestTextNearPos   as3_obj_text_textsnapshot.cpp:229
namespace f4m_1423b67c0 {
struct PhysicsWorld
{
    void* vtable;
};

struct PhysicsScene
{
    uint8_t sceneState[0x40];
    PhysicsWorld world;
};

int32_t GFx_StaticTextSnapshotData_HitTestTextNearPos(PhysicsWorld* world, float x, float y, float z);

void fl_text_TextSnapshot_hitTestTextNearPos(PhysicsScene* scene, double* result, double x, double y, double z)
{
    const double unitsPerCoordinate = 20.0;
    *result = static_cast<double>(GFx_StaticTextSnapshotData_HitTestTextNearPos(&scene->world,
        static_cast<float>(x * unitsPerCoordinate),
        static_cast<float>(y * unitsPerCoordinate),
        static_cast<float>(z * unitsPerCoordinate)));
}
}   // namespace f4m_1423b67c0

// @f4 0x1423b6810
// Scaleform::GFx::AS3::Instances::fl_text::TextField::htmlTextGet   as3_obj_text_textfield.cpp:516
namespace f4m_1423b6820 {
// ASStringNode: ref-counted string node // src: PDB 1.10.155
struct ASStringNode {
    int32_t pad0;       // 0x00
    int32_t pad4;       // 0x04
    int32_t pad8;       // 0x08
    int32_t padC;       // 0x0C
    int32_t pad10;      // 0x10
    int32_t pad14;      // 0x14
    int32_t RefCount;   // 0x18
};

// ASString: holds pointer to ASStringNode // src: PDB 1.10.155
struct ASString {
    ASStringNode *pNode;
};

// Forward declarations of callees
ASString * __fastcall GFx_TextField_GetHtml(void *pDispObj, ASString *outStr);  // TextField::GetHtml // src: PDB 1.10.155
void __fastcall GFx_ASStringNode_ReleaseNode(ASStringNode *pNode);  // ASStringNode::ReleaseNode // src: PDB 1.10.155

// Scaleform::GFx::AS3::Instances::fl_text::TextField::htmlTextGet // src: PDB 1.10.155
void __fastcall fl_text_TextField_htmlTextGet(void *pTextField, ASString *result) {
    ASString tempStr;
    ASString *htmlStr = GFx_TextField_GetHtml(*(void **)((uint8_t *)pTextField + 0x60), &tempStr);
    ASStringNode *pNode = htmlStr->pNode;
    pNode->RefCount++;
    ASStringNode *oldNode = result->pNode;
    if (--oldNode->RefCount == 0) {
        GFx_ASStringNode_ReleaseNode(oldNode);
    }
    result->pNode = pNode;
    ASStringNode *tempNode = tempStr.pNode;
    if (--tempNode->RefCount == 0) {
        GFx_ASStringNode_ReleaseNode(tempNode);
    }
}
}   // namespace f4m_1423b6820

// @f4 0x1423b6860
// Scaleform::GFx::AS3::Instances::fl_text::TextField::htmlTextSet   as3_obj_text_textfield.cpp:522
namespace f4m_1423b6870 {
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

    ASStringNode* pNode;
};

class TextField
{
public:
    enum { Flag_Html = 0x02 };

    bool SetTextValue(const char* text, bool html, bool notifyVariable);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0;
    uint32_t unkF8;
    uint32_t flags;
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_text {

class TextField
{
public:
    void htmlTextSet(const Value& result, const ASString& value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    GFx::TextField* pField;
};

// src: STRING "htmlText" (property setter of the ActionScript class flash.text.TextField)
void TextField::htmlTextSet(const Value&, const ASString& value)
{
    GFx::TextField* const field = pField;
    field->flags |= GFx::TextField::Flag_Html;
    field->SetTextValue(value.ToCStr(), true, true);
}

}
}
}
}
}
}   // namespace f4m_1423b6870

// @f4 0x1423b6880
// Scaleform::GFx::AS3::Instances::fl_text::TextFormat::indentGet   as3_obj_text_textformat.cpp:226
namespace f4m_1423b6890 {
// Same code as 0x141f92bb0 (matched). Original name unknown.

struct Object;

struct Object
{
    uint8_t pad0[0x120];
    unsigned char m120;
};

void AS3_Value_Assign(void*, void*);

void fl_text_TextFormat_indentGet(Object* apArg1, void* apArg2)
{
    AS3_Value_Assign(apArg2, &apArg1->m120);
}
}   // namespace f4m_1423b6890

// @f4 0x1423b68a0
// Scaleform::GFx::AS3::Instances::fl_text::TextFormat::indentSet   as3_obj_text_textformat.cpp:233
#pragma push_macro("AS3_VALUE_ASSIGN_DECL")
namespace f4m_1423b68b0 {
#ifndef AS3_VALUE_ASSIGN_DECL
#define AS3_VALUE_ASSIGN_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value
{
public:
    void Assign_142080fd0(const Value&);
};
}}}
#endif
struct Binding_1423b68b0
{
    unsigned char unknown[0x120];
    Scaleform::GFx::AS3::Value value;
};

void fl_text_TextFormat_indentSet(Binding_1423b68b0* self, void*, const Scaleform::GFx::AS3::Value& source)
{
    self->value.Assign_142080fd0(source);
}
}   // namespace f4m_1423b68b0
#pragma pop_macro("AS3_VALUE_ASSIGN_DECL")

// @f4 0x1423b68b0
// Scaleform::GFx::AS3::Instances::fl_text::TextFormat::italicGet   as3_obj_text_textformat.cpp:240
#pragma push_macro("AS3_VALUE_ASSIGN_DECL")
namespace f4m_1423b68c0 {
#ifndef AS3_VALUE_ASSIGN_DECL
#define AS3_VALUE_ASSIGN_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value
{
public:
    void Assign_142080fd0(const Value&);
};
}}}
#endif
struct Binding_1423b68c0
{
    unsigned char unknown[0x100];
    Scaleform::GFx::AS3::Value value;
};

void fl_text_TextFormat_italicGet(const Binding_1423b68c0* self, Scaleform::GFx::AS3::Value& result)
{
    result.Assign_142080fd0(self->value);
}
}   // namespace f4m_1423b68c0
#pragma pop_macro("AS3_VALUE_ASSIGN_DECL")

// @f4 0x1423b68d0
// Scaleform::GFx::AS3::Instances::fl_text::TextFormat::italicSet   as3_obj_text_textformat.cpp:247
#pragma push_macro("AS3_VALUE_ASSIGN_DECL")
namespace f4m_1423b68e0 {
#ifndef AS3_VALUE_ASSIGN_DECL
#define AS3_VALUE_ASSIGN_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value
{
public:
    void Assign_142080fd0(const Value&);
};
}}}
#endif
struct Binding_1423b68e0
{
    unsigned char unknown[0x100];
    Scaleform::GFx::AS3::Value value;
};

void fl_text_TextFormat_italicSet(Binding_1423b68e0* self, void*, const Scaleform::GFx::AS3::Value& source)
{
    self->value.Assign_142080fd0(source);
}
}   // namespace f4m_1423b68e0
#pragma pop_macro("AS3_VALUE_ASSIGN_DECL")

// @f4 0x1423b68e0
// Scaleform::GFx::AS3::Instances::fl_text::TextFormat::kerningGet   as3_obj_text_textformat.cpp:254
#pragma push_macro("AS3_VALUE_ASSIGN_DECL")
namespace f4m_1423b68f0 {
#ifndef AS3_VALUE_ASSIGN_DECL
#define AS3_VALUE_ASSIGN_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value
{
public:
    void Assign_142080fd0(const Value&);
};
}}}
#endif
struct Binding_1423b68f0
{
    unsigned char unknown[0x140];
    Scaleform::GFx::AS3::Value value;
};

void fl_text_TextFormat_kerningGet(const Binding_1423b68f0* self, Scaleform::GFx::AS3::Value& result)
{
    result.Assign_142080fd0(self->value);
}
}   // namespace f4m_1423b68f0
#pragma pop_macro("AS3_VALUE_ASSIGN_DECL")

// @f4 0x1423b6900
// Scaleform::GFx::AS3::Instances::fl_text::TextFormat::kerningSet   as3_obj_text_textformat.cpp:261
#pragma push_macro("AS3_VALUE_ASSIGN_DECL")
namespace f4m_1423b6910 {
#ifndef AS3_VALUE_ASSIGN_DECL
#define AS3_VALUE_ASSIGN_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value
{
public:
    void Assign_142080fd0(const Value&);
};
}}}
#endif
struct Binding_1423b6910
{
    unsigned char unknown[0x140];
    Scaleform::GFx::AS3::Value value;
};

void fl_text_TextFormat_kerningSet(Binding_1423b6910* self, void*, const Scaleform::GFx::AS3::Value& source)
{
    self->value.Assign_142080fd0(source);
}
}   // namespace f4m_1423b6910
#pragma pop_macro("AS3_VALUE_ASSIGN_DECL")

// @f4 0x1423b6910
// Scaleform::GFx::AS3::Instances::fl_text::TextFormat::leadingGet   as3_obj_text_textformat.cpp:268
#pragma push_macro("AS3_VALUE_ASSIGN_DECL")
namespace f4m_1423b6920 {
#ifndef AS3_VALUE_ASSIGN_DECL
#define AS3_VALUE_ASSIGN_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value
{
public:
    void Assign_142080fd0(const Value&);
};
}}}
#endif
struct Binding_1423b6920
{
    unsigned char unknown[0x160];
    Scaleform::GFx::AS3::Value value;
};

void fl_text_TextFormat_leadingGet(const Binding_1423b6920* self, Scaleform::GFx::AS3::Value& result)
{
    result.Assign_142080fd0(self->value);
}
}   // namespace f4m_1423b6920
#pragma pop_macro("AS3_VALUE_ASSIGN_DECL")

// @f4 0x1423b6930
// Scaleform::GFx::AS3::Instances::fl_text::TextFormat::leadingSet   as3_obj_text_textformat.cpp:275
#pragma push_macro("AS3_VALUE_ASSIGN_DECL")
namespace f4m_1423b6940 {
#ifndef AS3_VALUE_ASSIGN_DECL
#define AS3_VALUE_ASSIGN_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value
{
public:
    void Assign_142080fd0(const Value&);
};
}}}
#endif
struct Binding_1423b6940
{
    unsigned char unknown[0x160];
    Scaleform::GFx::AS3::Value value;
};

void fl_text_TextFormat_leadingSet(Binding_1423b6940* self, void*, const Scaleform::GFx::AS3::Value& source)
{
    self->value.Assign_142080fd0(source);
}
}   // namespace f4m_1423b6940
#pragma pop_macro("AS3_VALUE_ASSIGN_DECL")

// @f4 0x1423b6940
// Scaleform::GFx::AS3::Instances::fl_text::TextFormat::leftMarginGet   as3_obj_text_textformat.cpp:282
#pragma push_macro("AS3_VALUE_ASSIGN_DECL")
namespace f4m_1423b6950 {
#ifndef AS3_VALUE_ASSIGN_DECL
#define AS3_VALUE_ASSIGN_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value
{
public:
    void Assign_142080fd0(const Value&);
};
}}}
#endif
struct Binding_1423b6950
{
    unsigned char unknown[0x180];
    Scaleform::GFx::AS3::Value value;
};

void fl_text_TextFormat_leftMarginGet(const Binding_1423b6950* self, Scaleform::GFx::AS3::Value& result)
{
    result.Assign_142080fd0(self->value);
}
}   // namespace f4m_1423b6950
#pragma pop_macro("AS3_VALUE_ASSIGN_DECL")

// @f4 0x1423b6960
// Scaleform::GFx::AS3::Instances::fl_text::TextFormat::leftMarginSet   as3_obj_text_textformat.cpp:289
#pragma push_macro("AS3_VALUE_ASSIGN_DECL")
namespace f4m_1423b6970 {
#ifndef AS3_VALUE_ASSIGN_DECL
#define AS3_VALUE_ASSIGN_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value
{
public:
    void Assign_142080fd0(const Value&);
};
}}}
#endif
struct Binding_1423b6970
{
    unsigned char unknown[0x180];
    Scaleform::GFx::AS3::Value value;
};

void fl_text_TextFormat_leftMarginSet(Binding_1423b6970* self, void*, const Scaleform::GFx::AS3::Value& source)
{
    self->value.Assign_142080fd0(source);
}
}   // namespace f4m_1423b6970
#pragma pop_macro("AS3_VALUE_ASSIGN_DECL")

// @f4 0x1423b6970
// Scaleform::GFx::AS3::Instances::fl_text::TextField::lengthGet   as3_obj_text_textfield.cpp:531
namespace f4m_1423b6980 {
struct Object;
struct Type1_60;
struct Type2_e0;
struct Arg1;

struct Object
{
	char pad00[0x60];
	Type1_60* p60;
};

struct Type1_60
{
	char pad00[0xe0];
	Type2_e0* pe0;
};

struct Type2_e0
{
	char pad00[0x10];
	unsigned __int64 u10;
};

struct Arg1
{
	unsigned int u0;
};

unsigned int Text_StyledText_GetLength(unsigned __int64);

void fl_text_TextField_lengthGet(Object* apThis, Arg1* apArg1)
{
	Type1_60* v0 = apThis->p60;
	unsigned int r0 = Text_StyledText_GetLength(apThis->p60->pe0->u10);
	unsigned __int64 v1 = r0;
	apArg1->u0 = (unsigned int)v1;
}
}   // namespace f4m_1423b6980

// @f4 0x1423b69a0
// Scaleform::GFx::AS3::Instances::fl_text::TextFormat::letterSpacingGet   as3_obj_text_textformat.cpp:296
#pragma push_macro("AS3_VALUE_ASSIGN_DECL")
namespace f4m_1423b69b0 {
#ifndef AS3_VALUE_ASSIGN_DECL
#define AS3_VALUE_ASSIGN_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value
{
public:
    void Assign_142080fd0(const Value&);
};
}}}
#endif
struct Binding_1423b69b0
{
    unsigned char unknown[0x1c0];
    Scaleform::GFx::AS3::Value value;
};

void fl_text_TextFormat_letterSpacingGet(const Binding_1423b69b0* self, Scaleform::GFx::AS3::Value& result)
{
    result.Assign_142080fd0(self->value);
}
}   // namespace f4m_1423b69b0
#pragma pop_macro("AS3_VALUE_ASSIGN_DECL")

// @f4 0x1423b69c0
// Scaleform::GFx::AS3::Instances::fl_text::TextFormat::letterSpacingSet   as3_obj_text_textformat.cpp:303
#pragma push_macro("AS3_VALUE_ASSIGN_DECL")
namespace f4m_1423b69d0 {
#ifndef AS3_VALUE_ASSIGN_DECL
#define AS3_VALUE_ASSIGN_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value
{
public:
    void Assign_142080fd0(const Value&);
};
}}}
#endif
struct Binding_1423b69d0
{
    unsigned char unknown[0x1c0];
    Scaleform::GFx::AS3::Value value;
};

void fl_text_TextFormat_letterSpacingSet(Binding_1423b69d0* self, void*, const Scaleform::GFx::AS3::Value& source)
{
    self->value.Assign_142080fd0(source);
}
}   // namespace f4m_1423b69d0
#pragma pop_macro("AS3_VALUE_ASSIGN_DECL")

// @f4 0x1423b69d0
// Scaleform::GFx::AS3::Instances::fl_text::TextField::maxCharsGet   as3_obj_text_textfield.cpp:537
namespace f4m_1423b69e0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_1423b69e0;
struct Object2_1423b69e0;
struct Object3_1423b69e0;
struct Object4_1423b69e0;

struct Object_1423b69e0
{
    uint8_t pad0[0x60];
    Object3_1423b69e0* m60; // +0x60
};

struct Object2_1423b69e0
{
    int m0; // +0x0
};

struct Object3_1423b69e0
{
    uint8_t pad0[0xe0];
    Object4_1423b69e0* me0; // +0xe0
};

struct Object4_1423b69e0
{
    uint8_t pad0[0xc8];
    int mc8; // +0xc8
};


void fl_text_TextField_maxCharsGet(Object_1423b69e0* apArg1, Object2_1423b69e0* apArg2)
{
    Object3_1423b69e0* value = apArg1->m60;
    apArg2->m0 = 0;
    if (value->me0->mc8 != 0)
    {
        apArg2->m0 = value->me0->mc8;
    }
}
}   // namespace f4m_1423b69e0

// @f4 0x1423b69f0
// Scaleform::GFx::AS3::Instances::fl_text::TextField::maxCharsSet   as3_obj_text_textfield.cpp:546
namespace f4m_1423b6a00 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_1423b6a00;
struct Object2_1423b6a00;
struct Object3_1423b6a00;

struct Object_1423b6a00
{
    uint8_t pad0[0x60];
    Object2_1423b6a00* m60; // +0x60
};

struct Object2_1423b6a00
{
    uint8_t pad0[0xe0];
    Object3_1423b6a00* me0; // +0xe0
};

struct Object3_1423b6a00
{
    uint8_t pad0[0xc8];
    int mc8; // +0xc8
};


void fl_text_TextField_maxCharsSet(Object_1423b6a00* apArg1, void* apArg2, int apArg3)
{
    if (apArg3 >= 0)
    {
        apArg1->m60->me0->mc8 = apArg3;
    }
}
}   // namespace f4m_1423b6a00

// @f4 0x1423b6a10
// Scaleform::GFx::AS3::Instances::fl_text::TextField::maxScrollHGet   as3_obj_text_textfield.cpp:554
namespace f4m_1423b6a20 {
uint64_t Text_DocView_GetMaxHScroll(uint64_t);

extern double DAT_142d46b20;

int32_t fl_text_TextField_maxScrollHGet(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x60);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0xe0);
    const uint64_t callResult1 = Text_DocView_GetMaxHScroll(value2);
    const double value4 = DAT_142d46b20;
    *reinterpret_cast<uint32_t*>(arg2) = static_cast<uint32_t>(static_cast<int32_t>((static_cast<double>(static_cast<int64_t>(static_cast<uint64_t>(static_cast<uint32_t>(callResult1)))) * value4)));
    return static_cast<int32_t>((static_cast<double>(static_cast<int64_t>(static_cast<uint64_t>(static_cast<uint32_t>(callResult1)))) * value4));
}
}   // namespace f4m_1423b6a20

// @f4 0x1423b6a50
// Scaleform::GFx::AS3::Instances::fl_text::TextField::maxScrollVGet   as3_obj_text_textfield.cpp:560
namespace f4m_1423b6a60 {
extern "C" {
    uint32_t Text_DocView_GetMaxVScroll(void* param1);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    void* unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_a;
    uint64_t unk_field_b;
    uint64_t unk_field_c;
    uint64_t unk_field_d;
    uint64_t unk_field_e;
    void* unk_field_f;
};

void fl_text_TextField_maxScrollVGet(TargetObject* self, uint32_t* out_param) {
    void* unk_ptr = *(void**)((uint8_t*)self + 0x60);
    void* arg_rcx = *(void**)((uint8_t*)unk_ptr + 0xe0);
    
    uint32_t result = Text_DocView_GetMaxVScroll(arg_rcx);
    
    out_param[0] = result + 1;
}
}   // namespace f4m_1423b6a60

// @f4 0x1423b6a80
// Scaleform::GFx::AS3::Instances::fl_text::TextField::mouseWheelEnabledGet   as3_obj_text_textfield.cpp:566
namespace f4m_1423b6a90 {
struct Data_1423b6a90 { unsigned char unknown[0xfc]; unsigned flags; };
struct Binding_1423b6a90 { unsigned char unknown[0x60]; Data_1423b6a90* data; };

void fl_text_TextField_mouseWheelEnabledGet(const Binding_1423b6a90* self, unsigned char* result)
{
    *result = (self->data->flags & 0x80u) != 0;
}
}   // namespace f4m_1423b6a90

// @f4 0x1423b6aa0
// Scaleform::GFx::AS3::Instances::fl_text::TextField::mouseWheelEnabledSet   as3_obj_text_textfield.cpp:572
namespace f4m_1423b6ab0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_1423b6ab0;
struct Object2_1423b6ab0;

struct Object_1423b6ab0
{
    uint8_t pad0[0x60];
    Object2_1423b6ab0* m60; // +0x60
};

struct Object2_1423b6ab0
{
    uint8_t pad0[0xfc];
    int mfc; // +0xfc
};


void* fl_text_TextField_mouseWheelEnabledSet(Object_1423b6ab0* apArg1, void* apArg2, unsigned char apArg3)
{
    if (apArg3 != 0)
    {
        void* value = apArg1->m60;
        apArg1->m60->mfc |= 0x80;
        return value;
    }
    void* value2 = apArg1->m60;
    apArg1->m60->mfc &= -0x81;
    return value2;
}
}   // namespace f4m_1423b6ab0

// @f4 0x1423b6ac0
// Scaleform::GFx::AS3::Instances::fl_text::TextField::multilineGet   as3_obj_text_textfield.cpp:579
namespace f4m_1423b6ad0 {
namespace Scaleform {
namespace GFx {

// Lays out and draws the text of a text field.
class TextDocumentView
{
public:
    enum { Flag_Multiline = 0x04 };
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140;
    uint8_t flags;
};

// The text field on the stage that belongs to the ActionScript object.
class TextField
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8;
    TextDocumentView* pDocument;
};

namespace AS3 {

namespace Instances {
namespace fl_text {

class TextField
{
public:
    void multilineGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    GFx::TextField* pTextField;
};

// src: STRING "multiline" (property getter of the ActionScript class flash.text.TextField)
void TextField::multilineGet(bool& result)
{
    result = (pTextField->pDocument->flags & TextDocumentView::Flag_Multiline) != 0;
}

}
}
}
}
}
}   // namespace f4m_1423b6ad0

// @f4 0x1423b6ae0
// Scaleform::GFx::AS3::Instances::fl_text::TextField::multilineSet   as3_obj_text_textfield.cpp:585
namespace f4m_1423b6af0 {
// rewrite: vol (insights L0646)

// src: PC_PDB_2019 0x1423b6af0 (declaration types; members are read and written at byte offsets)

void GFx_TextField_SetDirtyFlag(uint8_t*);
void fl_text_TextField_UpdateAutosizeSettings(uint8_t*);

struct Vol1423b6af0_148_uint8_t
{
    uint8_t pad0[0x148];
    uint8_t volatile f;
};

void fl_text_TextField_multilineSet(uint8_t* self, uint8_t* a1, bool a2)
{
    uint64_t t0;
    uint64_t t1;
    t0 = *(uint64_t*)(self + 0x60);
    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0xe0);
    if (((uint8_t)((uint8_t)((uint8_t)((Vol1423b6af0_148_uint8_t*)((uint8_t*)(uint8_t*)t1))->f >> (uint8_t)0x2) & (uint8_t)0x1) != (uint8_t)a2)) {
        if (((uint8_t)a2 != (uint8_t)0x0)) {
            *(uint8_t*)((uint8_t*)(uint8_t*)t1 + 0x148) = (uint8_t)(*(uint8_t*)((uint8_t*)(uint8_t*)t1 + 0x148) | (uint8_t)0x4);
            fl_text_TextField_UpdateAutosizeSettings(self);
            GFx_TextField_SetDirtyFlag((uint8_t*)t0);
            return;
        } else {
            *(uint8_t*)((uint8_t*)(uint8_t*)t1 + 0x148) = (uint8_t)(*(uint8_t*)((uint8_t*)(uint8_t*)t1 + 0x148) & (uint8_t)0xfb);
            fl_text_TextField_UpdateAutosizeSettings(self);
            GFx_TextField_SetDirtyFlag((uint8_t*)t0);
            return;
        }
    } else {
        GFx_TextField_SetDirtyFlag((uint8_t*)t0);
        return;
    }
}
}   // namespace f4m_1423b6af0

// @f4 0x1423b6b40
// Scaleform::GFx::AS3::Instances::fl_text::TextField::numLinesGet   as3_obj_text_textfield.cpp:602
namespace f4m_1423b6b50 {
uint64_t Text_DocView_GetLinesCount(uint64_t);

uint64_t fl_text_TextField_numLinesGet(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x60);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0xe0);
    const uint64_t callResult1 = Text_DocView_GetLinesCount(value2);
    *reinterpret_cast<uint32_t*>(arg2) = static_cast<uint32_t>(callResult1);
    return callResult1;
}
}   // namespace f4m_1423b6b50

// @f4 0x1423b6b70
// Scaleform::GFx::AS3::Instances::fl_text::StyleSheet::parseCSS   as3_obj_text_stylesheet.cpp:455
namespace f4m_1423b6b80 {
uint64_t Text_StyleManager_ParseCSS(uint64_t, uint64_t, uint32_t);

uint64_t fl_text_StyleSheet_parseCSS(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg3);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x20);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value1);
    const uint64_t callResult1 = Text_StyleManager_ParseCSS((arg1 + 0x58), value3, value2);
    if (!(static_cast<uint8_t>(callResult1) == 0)) {
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
        *reinterpret_cast<uint32_t*>(arg1 + 0x80) = 2;
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value5 + 0x80);
        const uint64_t value8 = *reinterpret_cast<const uint64_t*>(value7 + 0x2d0);
        const uint64_t value9 = *reinterpret_cast<const uint64_t*>(value8 + 0x10);
        *reinterpret_cast<uint32_t*>(value9 + 0x2f80) = (*reinterpret_cast<const uint32_t*>(value9 + 0x2f80) | 0x80000);
        return value8;
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x80) = 3;
    return callResult1;
}
}   // namespace f4m_1423b6b80

// @f4 0x1423b6e60
// Scaleform::GFx::AS3::CSSTextFormatLoader::processSub   as3_obj_text_stylesheet.cpp:119
namespace f4m_1423b6e70 {
long strtol(const char* str, char** endPtr, int base);
int strncmp(const char* a, const char* b, size_t n);

extern void* Scaleform_Memory_pGlobalHeap;

struct ASStringNode {
    const char* pData;
};

struct ASString {
    ASStringNode* pNode;
};

struct StringBuffer {
    const char* pData;
    size_t size;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
};

struct ASValue {
    struct ValueUnion {
        union {
            uint32_t u32;
            uint64_t raw0;
        };
        uint64_t raw1;

        ValueUnion() {}
        explicit ValueUnion(uint32_t v) : u32(v) {}
    };

    uint32_t flags;
    uint32_t pad04;
    uint64_t field08;
    ValueUnion value;

    void Release();
    void SetUInt32(uint32_t v);
};

void Scaleform_StringBuffer_ctor(StringBuffer* buf, void* heap);
void Scaleform_StringBuffer_dtor(StringBuffer* buf);
void AS3_Value_Convert2String_2(const ASValue* val, bool* ok, StringBuffer* outBuf);
void AS3_Value_ReleaseWeakRef(ASValue* val);
void AS3_Value_ReleaseInternal(ASValue* val);
void AS3_Value_Assign(ASValue* dst, const ASValue* src);
double Scaleform_SFstrtod(const char* str, char** endPtr);
void AS3_Value_SetBool(ASValue* dst, bool v);
void AS3_Value_SetNumber(ASValue* dst, double v);

inline void ASValue::Release() {
    uint32_t f = flags;
    if (static_cast<int32_t>(f & 0x1f) > 9) {
        if (static_cast<uint8_t>(f >> 9) & 1) {
            AS3_Value_ReleaseWeakRef(this);
        } else {
            AS3_Value_ReleaseInternal(this);
        }
    }
}

inline void ASValue::SetUInt32(uint32_t v) {
    Release();
    flags = (flags & ~0x1fu) | 3u;
    ValueUnion vu(v);
    value = vu;
}

struct TextFormat {
    ASValue field00;
    ASValue field20;
    ASValue textAlign;      // +0x40
    ASValue field60;
    ASValue field80;
    ASValue bold;           // +0xa0
    ASValue color;          // +0xc0
    ASValue fontFamily;     // +0xe0
    ASValue italic;         // +0x100
    ASValue textIndent;     // +0x120
    ASValue kerning;        // +0x140
    ASValue leading;        // +0x160
    ASValue marginLeft;     // +0x180
    ASValue marginRight;    // +0x1a0
    ASValue letterSpacing;  // +0x1c0
    ASValue fontSize;       // +0x1e0
    ASValue field200;
    uint64_t field220;
    ASValue underline;      // +0x228

    void AS3_CSSTextFormatLoader_processSub(const ASString* propName, const ASValue* val);
};

static inline size_t MinSize(size_t a, size_t b) {
    return (a < b) ? a : b;
}

void TextFormat::AS3_CSSTextFormatLoader_processSub(const ASString* propName, const ASValue* val) {
    StringBuffer strBuf;
    Scaleform_StringBuffer_ctor(&strBuf, Scaleform_Memory_pGlobalHeap);
    bool ok;
    AS3_Value_Convert2String_2(val, &ok, &strBuf);

    const char* str = strBuf.pData ? strBuf.pData : "";
    size_t len = strBuf.size;
    char* endPtr = 0;
    const char* name = propName->pNode->pData;

    if (strcmp(name, "color") == 0) {
        uint32_t rgb = static_cast<uint32_t>(strtol(str + 1, &endPtr, 16));
        color.SetUInt32(rgb);
    } else if (strcmp(name, "display") == 0) {
    } else if (strcmp(name, "fontFamily") == 0) {
        AS3_Value_Assign(&fontFamily, val);
    } else if (strcmp(name, "fontSize") == 0) {
        float v = static_cast<float>(Scaleform_SFstrtod(str, &endPtr));
        AS3_Value_SetNumber(&fontSize, v);
    } else if (strcmp(name, "fontStyle") == 0) {
        if (strncmp("normal", str, MinSize(len, 4)) == 0) {
            AS3_Value_SetBool(&italic, false);
        } else if (strncmp("italic", str, MinSize(len, 9)) == 0) {
            AS3_Value_SetBool(&italic, true);
        }
    } else if (strcmp(name, "fontWeight") == 0) {
        if (strncmp("normal", str, MinSize(len, 6)) == 0) {
            AS3_Value_SetBool(&bold, false);
        } else if (strncmp("bold", str, MinSize(len, 4)) == 0) {
            AS3_Value_SetBool(&bold, true);
        }
    } else if (strcmp(name, "kerning") == 0) {
        if (strncmp("false", str, MinSize(len, 5)) == 0) {
            AS3_Value_SetBool(&kerning, false);
        } else if (strncmp("true", str, MinSize(len, 4)) == 0) {
            AS3_Value_SetBool(&kerning, true);
        }
    } else if (strcmp(name, "leading") == 0) {
        float v = static_cast<float>(Scaleform_SFstrtod(str, &endPtr));
        AS3_Value_SetNumber(&leading, v);
    } else if (strcmp(name, "letterSpacing") == 0) {
        float v = static_cast<float>(Scaleform_SFstrtod(str, &endPtr));
        AS3_Value_SetNumber(&letterSpacing, v);
    } else if (strcmp(name, "marginLeft") == 0) {
        float v = static_cast<float>(Scaleform_SFstrtod(str, &endPtr));
        AS3_Value_SetNumber(&marginLeft, v);
    } else if (strcmp(name, "marginRight") == 0) {
        float v = static_cast<float>(Scaleform_SFstrtod(str, &endPtr));
        AS3_Value_SetNumber(&marginRight, v);
    } else if (strcmp(name, "textAlign") == 0) {
        AS3_Value_Assign(&textAlign, val);
    } else if (strcmp(name, "textDecoration") == 0) {
        if (strncmp("none", str, MinSize(len, 4)) == 0) {
            AS3_Value_SetBool(&underline, false);
        } else if (strncmp("underline", str, MinSize(len, 9)) == 0) {
            AS3_Value_SetBool(&underline, true);
        }
    } else if (strcmp(name, "textIndent") == 0) {
        float v = static_cast<float>(Scaleform_SFstrtod(str, &endPtr));
        AS3_Value_SetNumber(&textIndent, v);
    }

    Scaleform_StringBuffer_dtor(&strBuf);
}
}   // namespace f4m_1423b6e70

// @f4 0x1423b7b10
// Scaleform::GFx::AS3::Instances::fl_text::TextField::restrictSet   as3_obj_text_textfield.cpp:618
namespace f4m_1423b7b20 {
namespace Scaleform {
namespace GFx {

class ASStringManager
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60;
    uint8_t emptyNode;
};
struct ASStringNode
{
    const char* pData;
    ASStringManager* pManager;
};

class ASString
{
public:
    bool IsEmpty() const { return pNode == reinterpret_cast<const ASStringNode*>(&pNode->pManager->emptyNode); }

    ASStringNode* pNode;
};

class TextField
{
public:
    void GFx_TextField_ClearRestrict();       // no restriction: every character may be entered
    bool SetRestrict(const ASString& characters);
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_text {

class TextField
{
public:
    void restrictSet(const Value& result, const ASString& value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    GFx::TextField* pField;
};

// src: STRING "restrict" (property setter of the ActionScript class flash.text.TextField)
void TextField::restrictSet(const Value&, const ASString& value)
{
    if (value.IsEmpty())
        pField->GFx_TextField_ClearRestrict();
    else
        pField->SetRestrict(value);
}

}
}
}
}
}
}   // namespace f4m_1423b7b20

// @f4 0x1423b7b30
// Scaleform::GFx::AS3::Instances::fl_text::TextFormat::rightMarginGet   as3_obj_text_textformat.cpp:310
namespace f4m_1423b7b40 {
namespace Scaleform {
namespace GFx {

class ASString;

namespace AS3 {

class Value
{
public:
    void Assign(const Value& other);
    void Assign(const ASString& text);

    uint64_t unk00, unk08, unk10, unk18;
};

namespace Instances {
namespace fl_text {

class TextFormat
{
public:
    void rightMarginGet(Value& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198;
    Value rightMargin;
};

// src: STRING "rightMargin" (property getter of the ActionScript class flash.text.TextFormat)
void TextFormat::rightMarginGet(Value& result)
{
    result.Assign(rightMargin);
}

}
}
}
}
}
}   // namespace f4m_1423b7b40

// @f4 0x1423b7b50
// Scaleform::GFx::AS3::Instances::fl_text::TextFormat::rightMarginSet   as3_obj_text_textformat.cpp:317
#pragma push_macro("AS3_VALUE_ASSIGN_DECL")
namespace f4m_1423b7b60 {
#ifndef AS3_VALUE_ASSIGN_DECL
#define AS3_VALUE_ASSIGN_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value
{
public:
    void Assign_142080fd0(const Value&);
};
}}}
#endif
struct Binding_1423b7b60
{
    unsigned char unknown[0x1a0];
    Scaleform::GFx::AS3::Value value;
};

void fl_text_TextFormat_rightMarginSet(Binding_1423b7b60* self, void*, const Scaleform::GFx::AS3::Value& source)
{
    self->value.Assign_142080fd0(source);
}
}   // namespace f4m_1423b7b60
#pragma pop_macro("AS3_VALUE_ASSIGN_DECL")

// @f4 0x1423b7b60
// Scaleform::GFx::AS3::Instances::fl_text::TextField::scrollHGet   as3_obj_text_textfield.cpp:629
namespace f4m_1423b7b70 {
uint64_t Text_DocView_GetHScrollOffset(uint64_t);

extern double DAT_142d46b20;

int32_t fl_text_TextField_scrollHGet(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x60);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0xe0);
    const uint64_t callResult1 = Text_DocView_GetHScrollOffset(value2);
    const double value4 = DAT_142d46b20;
    *reinterpret_cast<uint32_t*>(arg2) = static_cast<uint32_t>(static_cast<int32_t>((static_cast<double>(static_cast<int64_t>(static_cast<uint64_t>(static_cast<uint32_t>(callResult1)))) * value4)));
    return static_cast<int32_t>((static_cast<double>(static_cast<int64_t>(static_cast<uint64_t>(static_cast<uint32_t>(callResult1)))) * value4));
}
}   // namespace f4m_1423b7b70

// @f4 0x1423b7ba0
// Scaleform::GFx::AS3::Instances::fl_text::TextField::scrollHSet   as3_obj_text_textfield.cpp:635
namespace f4m_1423b7bb0 {
struct Movie_1423b7bb0
{
    char pad000[0xe0];
    void* timeline;             // 0xE0
};

struct Player_1423b7bb0
{
    char pad00[0x60];
    Movie_1423b7bb0* movie;     // 0x60
};

void Text_DocView_SetHScrollOffset(void* timeline, __int64 ticks);
void GFx_TextField_SetDirtyFlag(Movie_1423b7bb0* movie);

// Seeks the movie to the given frame (negative clamps to 0; 20 ticks per frame) and refreshes it.
void fl_text_TextField_scrollHSet(Player_1423b7bb0* player, void* unused, int frame)
{
    Movie_1423b7bb0* movie = player->movie;
    if (frame < 0)
        frame = 0;
    Text_DocView_SetHScrollOffset(movie->timeline, (__int64)(frame * 20.0));
    GFx_TextField_SetDirtyFlag(movie);
}
}   // namespace f4m_1423b7bb0

// @f4 0x1423b7bf0
// Scaleform::GFx::AS3::Instances::fl_text::TextField::scrollVGet   as3_obj_text_textfield.cpp:645
namespace f4m_1423b7c00 {
extern "C" {
    uint32_t Text_DocView_GetVScrollOffset(void* param1);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    void* unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_a;
    uint64_t unk_field_b;
    uint64_t unk_field_c;
    uint64_t unk_field_d;
    uint64_t unk_field_e;
    void* unk_field_f;
};

void fl_text_TextField_scrollVGet(TargetObject* self, uint32_t* out_param) {
    void* unk_ptr = *(void**)((uint8_t*)self + 0x60);
    void* arg_rcx = *(void**)((uint8_t*)unk_ptr + 0xe0);
    
    uint32_t result = Text_DocView_GetVScrollOffset(arg_rcx);
    
    out_param[0] = result + 1;
}
}   // namespace f4m_1423b7c00

// @f4 0x1423b7c20
// Scaleform::GFx::AS3::Instances::fl_text::TextField::scrollVSet   as3_obj_text_textfield.cpp:651
namespace f4m_1423b7c30 {
extern "C" void Text_DocView_SetVScrollOffset(void* self, int index);
extern "C" void GFx_TextField_SetDirtyFlag(void* self);

extern "C" void fl_text_TextField_scrollVSet(void* self, int unused, int count)
{
    void* obj = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x60);
    void* target = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0xE0);
    if (count < 1) {
        count = 1;
    }
    Text_DocView_SetVScrollOffset(target, count - 1);
    GFx_TextField_SetDirtyFlag(obj);
}
}   // namespace f4m_1423b7c30

// @f4 0x1423b7c60
// Scaleform::GFx::AS3::Instances::fl_text::TextField::selectableGet   as3_obj_text_textfield.cpp:661
namespace f4m_1423b7c70 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x60];
	unsigned __int64 u60;
};

struct Arg1
{
	unsigned char u0;
};

unsigned char GFx_TextField_IsSelectable(unsigned __int64);

void fl_text_TextField_selectableGet(Object* apThis, Arg1* apArg1)
{
	unsigned char r0 = GFx_TextField_IsSelectable(apThis->u60);
	unsigned __int64 v0 = r0;
	apArg1->u0 = (unsigned char)v0;
}
}   // namespace f4m_1423b7c70

// @f4 0x1423b7c80
// Scaleform::GFx::AS3::Instances::fl_text::TextField::selectableSet   as3_obj_text_textfield.cpp:667
namespace f4m_1423b7c90 {
namespace Scaleform {
namespace GFx {

// The text field on the stage that belongs to the ActionScript object.
class TextField
{
public:
    void SetSelectable(bool value);
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_text {

class TextField
{
public:
    void selectableSet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    GFx::TextField* pTextField;
};

// src: STRING "selectable" (property setter of the ActionScript class flash.text.TextField)
void TextField::selectableSet(const Value&, bool value)
{
    pTextField->SetSelectable(value);
}

}
}
}
}
}
}   // namespace f4m_1423b7c90

// @f4 0x1423b7c90
// Scaleform::GFx::AS3::Instances::fl_text::TextField::selectionBeginIndexGet   as3_obj_text_textfield.cpp:674
namespace f4m_1423b7ca0 {
extern "C" {
    int32_t GFx_TextField_GetBeginIndex(void* param);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    void* member;
};

void fl_text_TextField_selectionBeginIndexGet(TargetObject* self, void* out_ptr) {
    void* target = *(void**)((uint8_t*)self + 0x60);
    int32_t result = GFx_TextField_GetBeginIndex(target);
    *(int32_t*)out_ptr = result;
}
}   // namespace f4m_1423b7ca0

// @f4 0x1423b7cb0
// Scaleform::GFx::AS3::Instances::fl_text::TextField::selectionEndIndexGet   as3_obj_text_textfield.cpp:681
namespace f4m_1423b7cc0 {
extern "C" {
    int32_t GFx_TextField_GetEndIndex(void* param);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    void* member;
};

void fl_text_TextField_selectionEndIndexGet(TargetObject* self, void* out_ptr) {
    void* target = *(void**)((uint8_t*)self + 0x60);
    int32_t result = GFx_TextField_GetEndIndex(target);
    *(int32_t*)out_ptr = result;
}
}   // namespace f4m_1423b7cc0

// @f4 0x1423b7cd0
// Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot::setSelectColor   as3_obj_text_textsnapshot.cpp:240
namespace f4m_1423b7ce0 {
void GFx_StaticTextSnapshotData_SetSelectColor(void*, void*);

void fl_text_TextSnapshot_setSelectColor(void* obj, void* unused, uint32_t value)
{
    uint32_t temp = value;
    ((uint8_t*)&temp)[3] = 0xff;
    GFx_StaticTextSnapshotData_SetSelectColor((uint8_t*)obj + 0x40, &temp);
}
}   // namespace f4m_1423b7ce0

// @f4 0x1423b7d00
// Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot::setSelected   as3_obj_text_textsnapshot.cpp:251
namespace f4m_1423b7d10 {
namespace Scaleform { namespace GFx {
class StaticTextSnapshotData { public: void SetSelected(uint64_t, uint64_t, bool) const; };
}}
struct SnapshotBinding { unsigned char unknown[0x40]; Scaleform::GFx::StaticTextSnapshotData snapshot; };

void fl_text_TextSnapshot_setSelected(const SnapshotBinding* self, void*, int start, int end, bool selected)
{
    if (end <= start) end = start + 1;
    self->snapshot.SetSelected(start, end, selected);
}
}   // namespace f4m_1423b7d10

// @f4 0x1423b7d30
// Scaleform::GFx::AS3::Instances::fl_text::TextField::setSelection   as3_obj_text_textfield.cpp:1163
namespace f4m_1423b7d40 {
namespace Scaleform { namespace GFx { class TextField { public: void SetSelection(int64_t, int64_t); }; }}
struct Record_1423b7d40 { unsigned char unknown[0x60]; Scaleform::GFx::TextField* field; };

void fl_text_TextField_setSelection(Record_1423b7d40* self, void*, int start, int end)
{
    self->field->SetSelection(start, end);
}
}   // namespace f4m_1423b7d40

// @f4 0x1423b7d40
// Scaleform::GFx::AS3::Instances::fl_text::StyleSheet::setStyle   as3_obj_text_stylesheet.cpp:487
namespace f4m_1423b7d50 {
// Global heap interface (virtual slots in table order).
struct MemoryHeap
{
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void* Alloc(size_t size, const void* info);
    virtual void Unk11();
    virtual void Free(void* block);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// Reference-counted UTF-8 string; the low two bits of the data pointer are flags.
struct StringData
{
    uint64_t size;
    long refCount;
    char data[1];
};

struct String
{
    uintptr_t dataPointer;

    String() { Scaleform_String_ctor_2(); }
    String* Scaleform_String_ctor_2();
    void Scaleform_String_AppendChar(uint32_t ch);
    void Scaleform_String_AppendString(const char* text, intptr_t length);

    StringData* GetData() const { return reinterpret_cast<StringData*>(dataPointer & ~static_cast<uintptr_t>(3)); }
    const char* ToCStr() const { return GetData()->data; }
    size_t GetSize() const { return static_cast<size_t>(GetData()->size & 0x7fffffffffffffffULL); }
    void Release()
    {
        StringData* data = GetData();
        long count = _InterlockedExchangeAdd(&data->refCount, -1);
        if (--count == 0)
            Scaleform_Memory_pGlobalHeap->Free(data);
    }
};

// Interned script string node.
struct ASStringNode
{
    const char* text;
    void* manager;
    void* nextAlloc;
    uint32_t refCount;
    uint32_t hashFlags;
    uint32_t size;
};

struct ASString
{
    ASStringNode* node;

    const char* ToCStr() const { return node->text; }
    uint32_t GetSize() const { return node->size; }
};

struct ScriptObject;

// Script value: kind in the low five bits of the flags word.
struct Value
{
    uint32_t flags;
    uint32_t unk04;
    uint64_t unk08;
    ScriptObject* object;

    uint32_t GetKind() const { return flags & 0x1f; }
    bool IsObject() const { return GetKind() >= 12 && GetKind() <= 15; }
    bool IsNull() const { return (IsObject() || GetKind() == 10) && object == 0; }
};

void AS3_CSSStringBuilder_Process(String& out, ScriptObject* object);

struct TextWriter
{
    void Text_StyleManager_ClearStyle(int member, const char* text, intptr_t length);
    bool Text_StyleManager_ParseCSS(const char* text, size_t length);
};

struct MemberWriter
{
    uint8_t unk00[0x58];
    TextWriter writer;

    void fl_text_StyleSheet_setStyle(const void* owner, const ASString& name, const Value& value);
};

// Writes one named member: a null value as its bare name (names starting with '.' are
// marked), an object value as "name{...}" with the object's contents in braces.
void MemberWriter::fl_text_StyleSheet_setStyle(const void* owner, const ASString& name, const Value& value)
{
    if (name.GetSize() == 0)
        return;
    if (value.IsNull())
    {
        if (name.GetSize() > 0)
        {
            if (name.ToCStr()[0] == '.')
                writer.Text_StyleManager_ClearStyle(1, name.ToCStr(), -1);
            else
                writer.Text_StyleManager_ClearStyle(0, name.ToCStr(), -1);
        }
        return;
    }

    if (value.IsObject())
    {
        ScriptObject* object = value.object;
        String text;
        text.Scaleform_String_AppendString(name.ToCStr(), -1);
        text.Scaleform_String_AppendChar('{');
        AS3_CSSStringBuilder_Process(text, object);
        text.Scaleform_String_AppendChar('}');
        writer.Text_StyleManager_ParseCSS(text.ToCStr(), text.GetSize());
        text.Release();
    }
}
}   // namespace f4m_1423b7d50

// @f4 0x1423b7e70
// Scaleform::GFx::AS3::Instances::fl_text::TextField::setTextFormat   as3_obj_text_textfield.cpp:1170
namespace f4m_1423b7e80 {
// src: PC_PDB_2019 0x1423b7e80 (declaration types; members are read and written at byte offsets)

void Text_TextFormat_ctor(uint8_t*, uint8_t*);
void Text_ParagraphFormat_dtor(uint8_t*);
void Text_TextFormat_dtor(uint8_t*);
void Text_DocView_SetParagraphFormat(uint8_t*, uint8_t*, uint64_t, uint64_t);
void Text_DocView_SetTextFormat(uint8_t*, uint8_t*, uint64_t, uint64_t);
void GFx_TextField_SetDirtyFlag(uint8_t*);
void fl_text_TextFormat_GetTextFormat(uint8_t*, uint8_t*, uint8_t*);

void fl_text_TextField_setTextFormat(uint8_t* self, uint8_t* a1, uint8_t* a2, int32_t a3, int32_t a4)
{
    uint64_t l88[6];
    uint64_t l58[10];
    uint64_t t0;
    uint64_t t1;
    uint64_t t2;
    uint64_t t3;
    uint64_t t4;
    uint64_t t5;
    uint64_t r6;
    if (((uint64_t)a2 != (uint64_t)0)) {
        if (((int32_t)(((uint32_t)a3 == 0xffffffffu) ? 0 : (uint32_t)a3) <= (int32_t)(((uint32_t)a4 == 0xffffffffu) ? 0x7fffffff : (uint32_t)a4))) {
            t0 = *(uint64_t*)(self + 0x28);
            t1 = *(uint64_t*)(self + 0x60);
            t2 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x80);
            t3 = *(uint64_t*)((uint8_t*)(uint8_t*)t2 + 0x2d0);
            t4 = *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x10);
            t5 = *(uint64_t*)((uint8_t*)(uint8_t*)t4);
            r6 = ((uint64_t (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)t5 + 0x180))(t4);
            Text_TextFormat_ctor(((uint8_t*)l58), (uint8_t*)r6);
            *(uint64_t*)((uint8_t*)l88) = (uint64_t)0;
            *(uint32_t*)((uint8_t*)l88 + 0x8) = 1;
            *(uint64_t*)((uint8_t*)l88 + 0x10) = (uint64_t)0;
            *(uint64_t*)((uint8_t*)l88 + 0x18) = (uint64_t)0;
            *(uint32_t*)((uint8_t*)l88 + 0x20) = 0;
            fl_text_TextFormat_GetTextFormat(a2, ((uint8_t*)l88), ((uint8_t*)l58));
            Text_DocView_SetTextFormat((uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t1 + 0xe0), ((uint8_t*)l58), (uint64_t)(((uint32_t)a3 == 0xffffffffu) ? 0 : (uint32_t)a3), (uint64_t)(((uint32_t)a4 == 0xffffffffu) ? 0x7fffffff : (uint32_t)a4));
            Text_DocView_SetParagraphFormat((uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t1 + 0xe0), ((uint8_t*)l88), (uint64_t)(((uint32_t)a3 == 0xffffffffu) ? 0 : (uint32_t)a3), (uint64_t)(((uint32_t)a4 == 0xffffffffu) ? 0x7fffffff : (uint32_t)a4));
            GFx_TextField_SetDirtyFlag((uint8_t*)t1);
            Text_ParagraphFormat_dtor(((uint8_t*)l88));
            Text_TextFormat_dtor(((uint8_t*)l58));
            return;
        } else {
            return;
        }
    } else {
        return;
    }
}
}   // namespace f4m_1423b7e80

// @f4 0x1423b7fa0
// Scaleform::GFx::AS3::Instances::fl_text::TextField::sharpnessGet   as3_obj_text_textfield.cpp:688
namespace f4m_1423b7fb0 {
struct Log_1423b7fb0
{
    virtual ~Log_1423b7fb0();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1423b7fb0 { unsigned char unknown[0x20]; Log_1423b7fb0* log; };
struct Runtime_1423b7fb0 { unsigned char unknown[0x80]; Services_1423b7fb0* services; };
struct Binding_1423b7fb0 { unsigned char unknown[0x28]; Runtime_1423b7fb0* runtime; };
extern const char DAT_142f04f68[];

void fl_text_TextField_sharpnessGet(const Binding_1423b7fb0* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f04f68);
}
}   // namespace f4m_1423b7fb0

// @f4 0x1423b7fd0
// Scaleform::GFx::AS3::Instances::fl_text::TextField::sharpnessSet   as3_obj_text_textfield.cpp:695
namespace f4m_1423b7fe0 {
struct Log_1423b7fe0
{
    virtual ~Log_1423b7fe0();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1423b7fe0 { unsigned char unknown[0x20]; Log_1423b7fe0* log; };
struct Runtime_1423b7fe0 { unsigned char unknown[0x80]; Services_1423b7fe0* services; };
struct Binding_1423b7fe0 { unsigned char unknown[0x28]; Runtime_1423b7fe0* runtime; };
extern const char DAT_142f04fa8[];

void fl_text_TextField_sharpnessSet(const Binding_1423b7fe0* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f04fa8);
}
}   // namespace f4m_1423b7fe0

// @f4 0x1423b8000
// Scaleform::GFx::AS3::Instances::fl_text::TextFormat::sizeGet   as3_obj_text_textformat.cpp:324
#pragma push_macro("AS3_VALUE_ASSIGN_DECL")
namespace f4m_1423b8010 {
#ifndef AS3_VALUE_ASSIGN_DECL
#define AS3_VALUE_ASSIGN_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value
{
public:
    void Assign_142080fd0(const Value&);
};
}}}
#endif
struct Binding_1423b8010
{
    unsigned char unknown[0x1e0];
    Scaleform::GFx::AS3::Value value;
};

void fl_text_TextFormat_sizeGet(const Binding_1423b8010* self, Scaleform::GFx::AS3::Value& result)
{
    result.Assign_142080fd0(self->value);
}
}   // namespace f4m_1423b8010
#pragma pop_macro("AS3_VALUE_ASSIGN_DECL")

// @f4 0x1423b8020
// Scaleform::GFx::AS3::Instances::fl_text::TextFormat::sizeSet   as3_obj_text_textformat.cpp:331
#pragma push_macro("AS3_VALUE_ASSIGN_DECL")
namespace f4m_1423b8030 {
#ifndef AS3_VALUE_ASSIGN_DECL
#define AS3_VALUE_ASSIGN_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value
{
public:
    void Assign_142080fd0(const Value&);
};
}}}
#endif
struct Binding_1423b8030
{
    unsigned char unknown[0x1e0];
    Scaleform::GFx::AS3::Value value;
};

void fl_text_TextFormat_sizeSet(Binding_1423b8030* self, void*, const Scaleform::GFx::AS3::Value& source)
{
    self->value.Assign_142080fd0(source);
}
}   // namespace f4m_1423b8030
#pragma pop_macro("AS3_VALUE_ASSIGN_DECL")

// @f4 0x1423b8030
// Scaleform::GFx::AS3::Instances::fl_text::StyleSheet::styleNamesGet   as3_obj_text_stylesheet.cpp:576
namespace f4m_1423b8040 {
struct Self;
struct Result;
void fl_text_StyleSheet_styleNamesGet(Self* self, Result** out);

// Clears the out pointer, lets the helper fill it, and returns it.
Result** fl_text_StyleSheet_styleNamesGet_2(Self* self, Result** out)
{
    *out = 0;
    fl_text_StyleSheet_styleNamesGet(self, out);
    return out;
}
}   // namespace f4m_1423b8040

// @f4 0x1423b82c0
// Scaleform::GFx::AS3::Instances::fl_text::TextField::styleSheetGet   as3_obj_text_textfield.cpp:1202
namespace f4m_1423b82d0 {
// The virtual interface the lookup goes through.
// src: reasoned name
struct LookupInterface
{
    virtual void Unused();     // vtable slot 0
    virtual void* GetEntry();  // vtable slot 1
};

// The map that carries the interface index.
// src: reasoned name
struct LookupMap
{
    char pad0[0x6D];
    unsigned char m_ucInterfaceIndex;  // +0x6D
};

// The owner of the map.
// src: reasoned name
struct LookupOwner
{
    char pad0[0x60];
    LookupMap* m_pField60;  // +0x60
};

// The object the interface resolves to (base sub-object at +0x38).
// src: reasoned name
struct LookupTarget
{
    char pad0[0x18];
    void* m_pField18;  // +0x18
};

// The record returned by GFx_TextField_GetCSSData.
// src: reasoned name
struct LookupRecord
{
    char pad0[0x28];
    void* m_pField28;  // +0x28
};

// The result handed back to the caller.
// src: reasoned name
struct LookupResult
{
    void* m_pField0;  // +0x00
};

// Resolves the record from the object.  src: reasoned name
extern "C" void* GFx_TextField_GetCSSData(void* aSource);

// Stores the record in the result.  src: reasoned name
extern "C" void AS3_SPtr_op_assign(LookupResult* aResult, void** aField);

// Resolves and stores the lookup record for the object.
// src: reasoned name
LookupResult* fl_text_TextField_styleSheetGet(LookupOwner* self, LookupResult* out)
{
    out->m_pField0 = NULL;

    LookupMap* map = self->m_pField60;
    LookupInterface* iface = (LookupInterface*)((char*)map + (size_t)map->m_ucInterfaceIndex * 4);
    void* entry = iface->GetEntry();

    LookupTarget* target = NULL;
    if (entry)
        target = (LookupTarget*)((char*)entry - 0x38);

    if (GFx_TextField_GetCSSData(target->m_pField18) != NULL &&
        ((LookupRecord*)GFx_TextField_GetCSSData(target->m_pField18))->m_pField28 != NULL)
    {
        LookupRecord* record = (LookupRecord*)GFx_TextField_GetCSSData(target->m_pField18);
        AS3_SPtr_op_assign(out, &record->m_pField28);
    }
    return out;
}
}   // namespace f4m_1423b82d0

// @f4 0x1423b8330
// Scaleform::GFx::AS3::Instances::fl_text::TextField::styleSheetGet   as3_obj_text_textfield.cpp:702
namespace f4m_1423b8340 {
// src: PC_PDB_2019 0x1423b8340
// Scaleform::GFx::AS3::Instances::fl_text::TextField::styleSheetGet (the AS3 TextField.styleSheet getter):
// hands out the style sheet object kept with the text field's CSS data, if there is one.

namespace Scaleform { namespace GFx {

    class DisplayObject
    {
    public:
        virtual ~DisplayObject();
    };

    class TextField : public DisplayObject
    {
    public:
        struct CSSHolderBase
        {
            virtual ~CSSHolderBase();
        };

        CSSHolderBase* GetCSSData() const;
    };

namespace AS3 {

    template <class T>
    class SPtr
    {
    public:
        SPtr& operator=(const SPtr& other);

        T* pObject;    // 00
    };

    namespace Instances { namespace fl_text {
        class StyleSheet;
    } }

    // CSS data of an AS3 text field: keeps the AS3 StyleSheet object it came from.
    struct CSSHolder : public GFx::TextField::CSSHolderBase
    {
        char unk08[0x28 - 0x08];
        SPtr<Instances::fl_text::StyleSheet> pASStyleSheet;    // 28
    };

    class AvmTextFieldBase
    {
    public:
        virtual ~AvmTextFieldBase();
    };

    class AvmDisplayObjBase
    {
    public:
        virtual ~AvmDisplayObjBase();
        virtual AvmTextFieldBase* ToAvmTextFieldBase();
    };

    class AvmDisplayObj : public AvmDisplayObjBase
    {
    public:
        char unk08[0x18 - 0x08];
        DisplayObject* pDispObj;    // 18
        char unk20[0x38 - 0x20];
    };

    class AvmTextField : public AvmDisplayObj, public AvmTextFieldBase
    {
    public:
        GFx::TextField* GetTextField() const { return static_cast<GFx::TextField*>(pDispObj); }
    };

    // the AVM part of a display object lives AvmObjOffset * 4 bytes into it
    class DisplayObjectBaseView
    {
    public:
        AvmDisplayObjBase* GetAvmObjImpl() const { return (AvmDisplayObjBase*)((const unsigned int*)this + AvmObjOffset); }

        char unk00[0x6d];
        unsigned char AvmObjOffset;    // 6d
    };

    namespace Instances { namespace fl_text {
        class TextField
        {
        public:
            AvmTextField* GetAvmTextField() const
            {
                return static_cast<AvmTextField*>(pDispObj->GetAvmObjImpl()->ToAvmTextFieldBase());
            }

            void styleSheetGet(SPtr<StyleSheet>& result);

            char unk00[0x60];
            DisplayObjectBaseView* pDispObj;    // 60
        };

        void TextField::styleSheetGet(SPtr<StyleSheet>& result)
        {
            AvmTextField* ptxtDisp = GetAvmTextField();
            if (ptxtDisp->GetTextField()->GetCSSData() && static_cast<CSSHolder*>(ptxtDisp->GetTextField()->GetCSSData())->pASStyleSheet.pObject)
                result = static_cast<CSSHolder*>(ptxtDisp->GetTextField()->GetCSSData())->pASStyleSheet;
        }
    } }
}
} }
}   // namespace f4m_1423b8340

// @f4 0x1423b83a0
// Scaleform::GFx::AS3::Instances::fl_text::TextField::styleSheetSet   as3_obj_text_textfield.cpp:722
namespace f4m_1423b83b0 {
namespace Scaleform {
extern "C" const void* const DAT_142f04e80[];

class MemoryHeap {
public:
    struct AllocInfo;

private:
    struct VirtualMethods {
        void (*precedingMethods[10])();
        void* (*Alloc)(MemoryHeap*, size_t, const AllocInfo*);
    };
    const VirtualMethods* methods;

public:
    void* Alloc(size_t size, const AllocInfo* info) { return methods->Alloc(this, size, info); }
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace GFx { namespace Text {
class EditorKit {
    unsigned char editorState[0xa0];
    unsigned short Flags;

public:
    void SetReadOnly() { Flags |= 1; }
};
class StyleManager;
}}

namespace Render { namespace Text {
class DocView {
    unsigned char documentState[0xd8];
    GFx::Text::EditorKit* pEditorKit;

public:
    GFx::Text::EditorKit* GetEditorKit() const { return pEditorKit; }
};
}}

namespace GFx {
class AvmInteractiveObjBase;
class AvmDisplayObjBase {
public:
    virtual ~AvmDisplayObjBase();
    virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase();
};

class AvmInteractiveObjBase {
public:
    virtual ~AvmInteractiveObjBase();
};

class TextField {
public:
    struct CSSHolderBase {
        struct UrlZone;

        CSSHolderBase(const void* vt) : UrlZones(), Mice() { vftable = vt; }

    private:
        const void* vftable;
        struct UrlZoneArray {
            UrlZone* Data;
            size_t Size;
            size_t Capacity;

            UrlZoneArray() : Data(nullptr), Size(0), Capacity(0) {}
        };

        UrlZoneArray UrlZones;
        struct MouseState {
            unsigned Zone;
            bool Hovered;
            bool Pressed;

            MouseState() : Zone(0), Hovered(false), Pressed(false) {}
        };
        MouseState Mice[1];
    };

    CSSHolderBase* GetCSSData() const;
    void SetCSSData(CSSHolderBase* holder);
    void SetDirtyFlag();
    void CollectUrlZones();
    void UpdateUrlStyles();
    Render::Text::DocView* GetDocument() const { return pDocument; }
    void SetStyleSheetChanged() { TextFlags |= StyleSheetChanged; }

    AvmDisplayObjBase* GetAvmObj()
    {
        return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned char*>(this) +
                                                     AvmObjOffset * sizeof(uint32_t));
    }

private:
    enum { StyleSheetChanged = 0x10000 };
    unsigned char characterState[0x6d];
    unsigned char AvmObjOffset;
    unsigned char textState[0x72];
    Render::Text::DocView* pDocument;
    unsigned char documentState[0x14];
    unsigned TextFlags;
};

namespace AS3 {
template <int Stat> class RefCountBaseGC {
    unsigned char gcState[0x20];
    mutable unsigned long RefCount;
    void ReleaseInternal() const;

public:
    void Release() const
    {
        if (RefCount & 0x3fffff) {
            --RefCount;
            ReleaseInternal();
        }
    }
};

template <class T> class SPtr {
    T* pObject;

public:
    SPtr() : pObject(nullptr) {}
    ~SPtr() { Clear(); }
    SPtr& SetPtr(T* next);
    void Clear()
    {
        if (pObject) {
            if (reinterpret_cast<uintptr_t>(pObject) & 1)
                pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
            else
                pObject->Release();
            pObject = nullptr;
        }
    }
};

class AvmDisplayObj : public AvmDisplayObjBase {
    unsigned char avatarState[0x10];

protected:
    GFx::TextField* pDispObj;
};

class AvmInteractiveObj : public AvmDisplayObj {
    unsigned char interactiveState[0x18];
};

class AvmTextField : public AvmInteractiveObj, public AvmInteractiveObjBase {
public:
    GFx::TextField* GetTextField() const { return pDispObj; }
};

class Value;
namespace Instances { namespace fl_text {
class StyleSheet : public RefCountBaseGC<328> {};

struct CSSHolder : GFx::TextField::CSSHolderBase {
    SPtr<StyleSheet> pStyleSheet;

    CSSHolder() : GFx::TextField::CSSHolderBase(DAT_142f04e80) {}
};

class TextField {
    unsigned char objectState[0x60];
    GFx::TextField* pTextField;

public:
    void styleSheetSet(const Value&, StyleSheet* styleSheet);
};

// src: PC_PDB_2019 0x1423b83b0
void TextField::styleSheetSet(const Value&, StyleSheet* styleSheet)
{
    GFx::TextField* field = pTextField;
    AvmTextField* avm = static_cast<AvmTextField*>(field->GetAvmObj()->ToAvmInteractiveObjBase());
    if (styleSheet) {
        if (!field->GetCSSData()) {
            void* storage = Scaleform_Memory_pGlobalHeap->Alloc(sizeof(CSSHolder), nullptr);
            CSSHolder* holder = storage ? new (storage) CSSHolder : nullptr;
            field->SetCSSData(holder);
        }
        static_cast<CSSHolder*>(avm->GetTextField()->GetCSSData())->pStyleSheet.SetPtr(styleSheet);
        GFx::Text::EditorKit* editor = field->GetDocument()->GetEditorKit();
        if (editor)
            editor->SetReadOnly();
        avm->GetTextField()->SetDirtyFlag();
    } else if (avm->GetTextField()->GetCSSData()) {
        static_cast<CSSHolder*>(avm->GetTextField()->GetCSSData())->pStyleSheet.Clear();
    }
    field->CollectUrlZones();
    field->UpdateUrlStyles();
    field->SetStyleSheetChanged();
}
}}
}
}
}
}   // namespace f4m_1423b83b0

// @f4 0x1423b84f0
// Scaleform::GFx::AS3::Instances::fl_text::TextFormat::tabStopsGet   as3_obj_text_textformat.cpp:395
namespace f4m_1423b8500 {
struct Self;
struct Result;
void fl_text_TextFormat_tabStopsGet(Self* self, Result** out);

// Clears the out pointer, lets the helper fill it, and returns it.
Result** fl_text_TextFormat_tabStopsGet_2(Self* self, Result** out)
{
    *out = 0;
    fl_text_TextFormat_tabStopsGet(self, out);
    return out;
}
}   // namespace f4m_1423b8500

// @f4 0x1423b8510
// Scaleform::GFx::AS3::Instances::fl_text::TextFormat::tabStopsGet   as3_obj_text_textformat.cpp:338
namespace f4m_1423b8520 {
// Releases one reference on a refcounted object.  src: reasoned name
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(void* object);

// A refcounted object: the count and flag bits share the word at +0x20.
// src: reasoned name
struct TaggedObject
{
    uint8_t unknown000[0x20];   // 0x000
    uint32_t countAndFlags;     // 0x020
};

// The object that owns a tagged reference slot at +0x200.  src: reasoned name
struct TaggedOwner
{
    uint8_t unknown000[0x200];  // 0x000
    void* slot;                 // 0x200
};

// Copies the owner's tagged slot into another slot, taking one reference on the
// new object and releasing the slot's old value.  src: reasoned name
void fl_text_TextFormat_tabStopsGet(TaggedOwner* self, void** other)
{
    if (&self->slot != other) {
        void* current = self->slot;
        if (current != NULL) {
            TaggedObject* object = (TaggedObject*)current;
            object->countAndFlags = (object->countAndFlags + 1) & 0x8fbfffff;
        }

        void* value = *other;
        if (value != NULL) {
            if (((uintptr_t)value & 1) != 0) {
                *other = (void*)((uintptr_t)value - 1);
            } else {
                TaggedObject* object = (TaggedObject*)value;
                if ((object->countAndFlags & 0x3fffff) != 0) {
                    object->countAndFlags = object->countAndFlags - 1;
                    AS3_RefCountBaseGC_ReleaseInternal(object);
                }
            }
        }

        *other = self->slot;
    }
}
}   // namespace f4m_1423b8520

// @f4 0x1423b8590
// Scaleform::GFx::AS3::Instances::fl_text::TextFormat::tabStopsSet   as3_obj_text_textformat.cpp:345
namespace f4m_1423b85a0 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

class Value;

// Counted pointer to an ActionScript object.
template <class T>
class SPtr
{
public:
    SPtr& SetPtr(T* object);

    T* pObject;
};

namespace Instances {
namespace fl { class Array; }
namespace fl_text {

class TextFormat
{
public:
    void tabStopsSet(const Value& result, fl::Array* value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    SPtr<fl::Array> tabStops;
};

// src: STRING "tabStops" (property setter of the ActionScript class flash.text.TextFormat)
void TextFormat::tabStopsSet(const Value&, fl::Array* value)
{
    tabStops.SetPtr(value);
}

}
}
}
}
}
}   // namespace f4m_1423b85a0

// @f4 0x1423b85a0
// Scaleform::GFx::AS3::Instances::fl_text::TextFormat::targetGet   as3_obj_text_textformat.cpp:352
namespace f4m_1423b85b0 {
// src: PC_PDB_2019 0x1423b85b0
// Scaleform::GFx::AS3::Instances::fl_text::TextFormat::targetGet (the AS3 TextFormat.target getter):
// a null target reads as the null string, anything else as the stored string.

namespace Scaleform { namespace GFx {

    class ASStringManager;

    // src: Scaleform GFx 4 (ASStringNode)
    class ASStringNode
    {
    public:
        void AddRef() { ++RefCount; }
        void Release()
        {
            if (--RefCount == 0)
                ReleaseNode();
        }
        void ReleaseNode();

        const char* pData;              // 00
        ASStringManager* pManager;      // 08
        ASStringNode* pNextAlloc;       // 10
        unsigned int RefCount;          // 18
        unsigned int HashFlags;         // 1C
        unsigned int Size;              // 20
        ASStringNode* pLower;           // 28
    };

    // src: Scaleform GFx 4 (ASStringManager, reduced)
    class ASStringManager
    {
    public:
        char unk00[0x68];
        ASStringNode NullStringNode;    // 68
    };

    // src: Scaleform GFx 4 (ASConstString / ASString)
    class ASConstString
    {
    public:
        ASStringManager* GetManager() const { return pNode->pManager; }

    protected:
        void AssignNode(ASStringNode* pnode)
        {
            pnode->AddRef();
            pNode->Release();
            pNode = pnode;
        }

        ASStringNode* pNode;    // 00
    };

    class ASString : public ASConstString
    {
    public:
        void SetNull() { AssignNode(&GetManager()->NullStringNode); }
        void SetNode(ASStringNode* pnode) { AssignNode(pnode); }
    };

namespace AS3 {

    // src: Scaleform GFx 4 (AS3::Value, reduced)
    class Value
    {
    public:
        enum KindType
        {
            kString = 10,
            kObject = 12,
            kClass = 13,
            kFunction = 14,
            kThunkFunction = 15
        };

        KindType GetKind() const { return (KindType)(Flags & 0x1f); }
        bool IsString() const { return GetKind() == kString; }
        bool IsObject() const { return (unsigned int)(GetKind() - kObject) <= kThunkFunction - kObject; }
        bool IsNull() const { return (IsObject() || IsString()) && pValue == 0; }
        ASStringNode* GetStringNode() const { return (ASStringNode*)pValue; }

        unsigned int Flags;     // 00
        void* Bonus;            // 08
        void* pValue;           // 10
        void* pValue2;          // 18
    };

namespace Instances { namespace fl_text {

    class TextFormat
    {
    public:
        void targetGet(ASString& result);

        char unk00[0x208];
        Value mTarget;    // 208
    };

    void TextFormat::targetGet(ASString& result)
    {
        if (mTarget.IsNull())
            result.SetNull();
        else
            result.SetNode(mTarget.GetStringNode());
    }

} }
}
} }
}   // namespace f4m_1423b85b0

// @f4 0x1423b8600
// Scaleform::GFx::AS3::Instances::fl_text::TextFormat::targetSet   as3_obj_text_textformat.cpp:359
namespace f4m_1423b8610 {
namespace Scaleform {
namespace GFx {

class ASString;

namespace AS3 {

class Value
{
public:
    void Assign(const Value& other);
    void Assign(const ASString& text);

    uint64_t unk00, unk08, unk10, unk18;
};

namespace Instances {
namespace fl_text {

class TextFormat
{
public:
    void targetSet(const Value& result, const ASString& value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200;
    Value target;
};

// src: STRING "target" (property setter of the ActionScript class flash.text.TextFormat)
void TextFormat::targetSet(const Value&, const ASString& value)
{
    target.Assign(value);
}

}
}
}
}
}
}   // namespace f4m_1423b8610

// @f4 0x1423b8610
// Scaleform::GFx::AS3::Instances::fl_text::TextField::textColorGet   as3_obj_text_textfield.cpp:777
namespace f4m_1423b8620 {
extern "C" {
    int32_t GFx_TextField_GetTextColor32(void* param);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    void* member;
};

void fl_text_TextField_textColorGet(TargetObject* self, void* out_ptr) {
    void* target = *(void**)((uint8_t*)self + 0x60);
    int32_t result = GFx_TextField_GetTextColor32(target);
    *(int32_t*)out_ptr = result;
}
}   // namespace f4m_1423b8620

// @f4 0x1423b8630
// Scaleform::GFx::AS3::Instances::fl_text::TextField::textColorSet   as3_obj_text_textfield.cpp:783
#pragma push_macro("F4_TEXT_FIELD_DECL")
namespace f4m_1423b8640 {
#ifndef F4_TEXT_FIELD_DECL
#define F4_TEXT_FIELD_DECL
namespace Scaleform { namespace GFx {
class TextField
{
public:
    void SetBackgroundColor(unsigned long);
    void SetBorderColor(unsigned long);
    void SetTextColor(unsigned long);
};
}}
#endif
struct Binding_1423b8640 { unsigned char unknown[0x60]; Scaleform::GFx::TextField* field; };

void fl_text_TextField_textColorSet(Binding_1423b8640* self, void*, unsigned long color)
{
    self->field->SetTextColor(color);
}
}   // namespace f4m_1423b8640
#pragma pop_macro("F4_TEXT_FIELD_DECL")

// @f4 0x1423b8640
// Scaleform::GFx::AS3::Instances::fl_text::StaticText::textGet   as3_obj_text_statictext.cpp:48
namespace f4m_1423b8650 {
struct Block_1423b8650
{
    uint64_t handle;
    long refCount;
    uint32_t unk0c;
};

struct RefObject_1423b8650
{
    uint8_t unk00[0x18];
    long refCount;
};

struct LocalRef_1423b8650
{
    uintptr_t tag;
};

struct Record_1423b8650
{
    uint8_t unk00[0x18];
    uintptr_t blockTag;
};

struct Provider_1423b8650
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void* find(uint32_t code, uint32_t flags) = 0;
};

struct SubC_1423b8650
{
    uint8_t unk00[0x208];
    void* factory;
};

struct SubB_1423b8650
{
    uint8_t unk00[0x10];
    SubC_1423b8650* subC;
    uint8_t unk18[0x18];
    Provider_1423b8650* provider;
};

struct SubA_1423b8650
{
    uint8_t unk00[0x80];
    SubB_1423b8650* subB;
};

struct Context_1423b8650
{
    uint8_t unk00[0x28];
    SubA_1423b8650* subA;
    uint8_t unk30[0x30];
    void* data60;
};

struct Allocator_1423b8650
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void Deallocate(void* ptr) = 0;
};

extern Allocator_1423b8650* Scaleform_Memory_pGlobalHeap;

Record_1423b8650* GFx_StaticTextSnapshotData_ctor(void* source);
void GFx_StaticTextSnapshotData_Add(Record_1423b8650* record, void* data);
void* GFx_StaticTextSnapshotData_GetCharCount(Record_1423b8650* record);
LocalRef_1423b8650* GFx_StaticTextSnapshotData_GetSubString(Record_1423b8650* record, LocalRef_1423b8650* out, uint32_t flags, void* context, bool cached);
RefObject_1423b8650* GFx_ASStringManager_CreateStringNode_2(void* factory, void* target, uint64_t handle);
void GFx_ASStringNode_ReleaseNode(RefObject_1423b8650* ref);
void Scaleform_ArrayDataBase_dtor_2(Record_1423b8650* record);

void fl_text_StaticText_textGet(Context_1423b8650* self, RefObject_1423b8650** out)
{
    SubA_1423b8650* subA = self->subA;
    void* data60 = self->data60;
    Context_1423b8650* savedSelf = self;
    SubB_1423b8650* subB = subA->subB;
    RefObject_1423b8650** outSlot = out;

    Provider_1423b8650* provider = subB->provider;
    void* found = provider->find(0x28, 0);

    Record_1423b8650* record;
    if (found != 0)
        record = GFx_StaticTextSnapshotData_ctor(found);
    else
        record = 0;

    GFx_StaticTextSnapshotData_Add(record, data60);
    void* context = GFx_StaticTextSnapshotData_GetCharCount(record);

    SubB_1423b8650* subB2 = savedSelf->subA->subB;
    SubC_1423b8650* subC = subB2->subC;
    LocalRef_1423b8650 local;
    LocalRef_1423b8650* result = GFx_StaticTextSnapshotData_GetSubString(record, &local, 0, context, true);

    void* factory = subC->factory;
    Block_1423b8650* block = (Block_1423b8650*)(result->tag & ~3ull);
    RefObject_1423b8650* fresh = GFx_ASStringManager_CreateStringNode_2(factory, &block->unk0c, block->handle & 0x7fffffffffffffffULL);

    fresh->refCount += 2;
    RefObject_1423b8650* previous = *outSlot;
    if (--previous->refCount != 0)
    {
    }
    else
        GFx_ASStringNode_ReleaseNode(previous);
    *outSlot = fresh;
    if (--fresh->refCount != 0)
    {
    }
    else
        GFx_ASStringNode_ReleaseNode(fresh);

    Block_1423b8650* localBlock = (Block_1423b8650*)(local.tag & ~3ull);
    if (_InterlockedDecrement(&localBlock->refCount) != 0)
    {
    }
    else
        Scaleform_Memory_pGlobalHeap->Deallocate(localBlock);

    if (record != 0)
    {
        Block_1423b8650* recordBlock = (Block_1423b8650*)(record->blockTag & ~3ull);
        if (_InterlockedDecrement(&recordBlock->refCount) != 0)
        {
        }
        else
            Scaleform_Memory_pGlobalHeap->Deallocate(recordBlock);
        Scaleform_ArrayDataBase_dtor_2(record);
        Scaleform_Memory_pGlobalHeap->Deallocate(record);
    }
}
}   // namespace f4m_1423b8650

// @f4 0x1423b8780
// Scaleform::GFx::AS3::Instances::fl_text::TextField::textGet   as3_obj_text_textfield.cpp:762
namespace f4m_1423b8790 {
// AS3 text field string node: data at 0x00, manager 0x08,
// lower|next at 0x10, refcount at 0x18 // src: PDB 1.10.155
struct ASStringNode {
    const char     *data;
    void           *manager;
    union {
        ASStringNode *lower;
        ASStringNode *next;
    };
    unsigned int   refCount;
};

// Scaleform::GFx::ASString holds the wrapped node at pNode // src: PDB 1.10.155
struct ASString {
    ASStringNode *pNode;
};

// game functions called by the unit // src: PDB 1.10.155
ASString *GFx_TextField_GetText(void *pDispObj, ASString *outStr, bool ignoreFlag);
void GFx_ASStringNode_ReleaseNode(ASStringNode *pNode);

// Scaleform::GFx::AS3::Instances::fl_text::TextField::textGet // src: PDB 1.10.155
void __fastcall fl_text_TextField_textGet(void *pTextField, ASString *result)
{
    ASString textLocal;
    ASString *textOut =
        GFx_TextField_GetText(*(void **)((uint8_t *)pTextField + 0x60), &textLocal, false);
    ASStringNode *pNode = textOut->pNode;
    ++pNode->refCount;
    ASStringNode *oldNode = result->pNode;
    if (--oldNode->refCount == 0) {
        GFx_ASStringNode_ReleaseNode(oldNode);
    }
    result->pNode = pNode;
    ASStringNode *tempNode = textLocal.pNode;
    if (--tempNode->refCount == 0) {
        GFx_ASStringNode_ReleaseNode(tempNode);
    }
}
}   // namespace f4m_1423b8790

// @f4 0x1423b87d0
// Scaleform::GFx::AS3::Instances::fl_text::TextField::textHeightGet   as3_obj_text_textfield.cpp:790
namespace f4m_1423b87e0 {
extern "C" {
    double GFx_TextField_GetTextHeight(void* param);
}

struct TargetObject {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint64_t unk_0x10;
    uint64_t unk_0x18;
    uint64_t unk_0x20;
    uint64_t unk_0x28;
    uint64_t unk_0x30;
    uint64_t unk_0x38;
    uint64_t unk_0x40;
    uint64_t unk_0x48;
    uint64_t unk_0x50;
    uint64_t unk_0x58;
    void* member_0x60;
};

void fl_text_TextField_textHeightGet(TargetObject* self, double* out_ptr) {
    void* target = *(void**)((uint8_t*)self + 0x60);
    double result = GFx_TextField_GetTextHeight(target);
    out_ptr[0] = result;
}
}   // namespace f4m_1423b87e0

// @f4 0x1423b87f0
// Scaleform::GFx::AS3::Instances::fl_text::TextField::textSet   as3_obj_text_textfield.cpp:768
namespace f4m_1423b8800 {
namespace Scaleform {
namespace GFx {

// src: ASStringNode::ReleaseNode symbols and the string reference count.
class ASStringNode
{
public:
    const char* pData;
    const void* pManager;
    ASStringNode* pLower;
    unsigned long RefCount;
};

// src: PC_PDB_2019 0x1423b8800
class ASConstString
{
protected:
    ASStringNode* pNode;
};

// src: PC_PDB_2019 0x1423b8800
class ASString : public ASConstString
{
public:
    ASString(const ASString& string)
    {
        pNode = string.pNode;
        ++pNode->RefCount;
    }

    ~ASString() throw();

    const char* ToCStr() const
    {
        return pNode->pData;
    }
};

void GFx_ASStringNode_ReleaseNode(ASStringNode* node) throw();

inline ASString::~ASString() throw()
{
    if (--pNode->RefCount == 0) {
        GFx_ASStringNode_ReleaseNode(pNode);
    }
}

// src: SetTextValue symbols and the HTML flag cleared for plain text.
class TextField
{
    // Unrecovered members.
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint32_t : 32;

public:
    unsigned long TextFlags;

    enum
    {
        Html = 1 << 1
    };
};

bool GFx_TextField_SetTextValue(TextField* field, const char* text, bool html, bool notify) throw();

namespace AS3 {

class Value;

namespace Instances {
namespace fl_display {

// src: PC_PDB_2019 0x1423b8800
class InteractiveObject
{
    // Unrecovered members.
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;

protected:
    // src: Native text field used to update the displayed text.
    GFx::TextField* pDispObj;
};

} // namespace fl_display

namespace fl_text {

// src: PC_PDB_2019 0x1423b8800
class TextField : public fl_display::InteractiveObject
{
public:
    void textSet(const Value& result, const ASString& value);
};

// src: PC_PDB_2019 0x1423b8800
void TextField::textSet(const Value&, const ASString& value)
{
    GFx::TextField* field = pDispObj;
    field->TextFlags &= ~GFx::TextField::Html;

    ASString text(value);
    unsigned long flags = field->TextFlags;
    const char* contents = text.ToCStr();
    unsigned char html = static_cast<unsigned char>(flags >> 1) & 1;
    if (html == 1) {
        field->TextFlags = flags & ~(static_cast<unsigned long>(html) << 1);
    }
    GFx_TextField_SetTextValue(field, contents, false, true);
}

} // namespace fl_text
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1423b8800

// @f4 0x1423b8850
// Scaleform::GFx::AS3::Instances::fl_text::TextField::textWidthGet   as3_obj_text_textfield.cpp:796
namespace f4m_1423b8860 {
extern "C" {
    double GFx_TextField_GetTextWidth(void* param);
}

struct TargetObject {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint64_t unk_0x10;
    uint64_t unk_0x18;
    uint64_t unk_0x20;
    uint64_t unk_0x28;
    uint64_t unk_0x30;
    uint64_t unk_0x38;
    uint64_t unk_0x40;
    uint64_t unk_0x48;
    uint64_t unk_0x50;
    uint64_t unk_0x58;
    void* member_0x60;
};

void fl_text_TextField_textWidthGet(TargetObject* self, double* out_ptr) {
    void* target = *(void**)((uint8_t*)self + 0x60);
    double result = GFx_TextField_GetTextWidth(target);
    out_ptr[0] = result;
}
}   // namespace f4m_1423b8860

// @f4 0x1423b8870
// Scaleform::GFx::AS3::Instances::fl_text::TextField::thicknessGet   as3_obj_text_textfield.cpp:802
namespace f4m_1423b8880 {
struct Log_1423b8880
{
    virtual ~Log_1423b8880();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1423b8880 { unsigned char unknown[0x20]; Log_1423b8880* log; };
struct Runtime_1423b8880 { unsigned char unknown[0x80]; Services_1423b8880* services; };
struct Binding_1423b8880 { unsigned char unknown[0x28]; Runtime_1423b8880* runtime; };
extern const char DAT_142f04fe8[];

void fl_text_TextField_thicknessGet(const Binding_1423b8880* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f04fe8);
}
}   // namespace f4m_1423b8880

// @f4 0x1423b88a0
// Scaleform::GFx::AS3::Instances::fl_text::TextField::thicknessSet   as3_obj_text_textfield.cpp:809
namespace f4m_1423b88b0 {
struct Log_1423b88b0
{
    virtual ~Log_1423b88b0();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1423b88b0 { unsigned char unknown[0x20]; Log_1423b88b0* log; };
struct Runtime_1423b88b0 { unsigned char unknown[0x80]; Services_1423b88b0* services; };
struct Binding_1423b88b0 { unsigned char unknown[0x28]; Runtime_1423b88b0* runtime; };
extern const char DAT_142f05028[];

void fl_text_TextField_thicknessSet(const Binding_1423b88b0* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f05028);
}
}   // namespace f4m_1423b88b0

// @f4 0x1423b88d0
// Scaleform::GFx::AS3::Instances::fl_text::StyleSheet::transform   as3_obj_text_stylesheet.cpp:582
namespace f4m_1423b88e0 {
struct Self;
struct Result;
void fl_text_StyleSheet_transform(Self* self, Result** out);

// Clears the out pointer, lets the helper fill it, and returns it.
Result** fl_text_StyleSheet_transform_2(Self* self, Result** out)
{
    *out = 0;
    fl_text_StyleSheet_transform(self, out);
    return out;
}
}   // namespace f4m_1423b88e0

// @f4 0x1423b88f0
// Scaleform::GFx::AS3::Instances::fl_text::StyleSheet::transform   as3_obj_text_stylesheet.cpp:541
namespace f4m_1423b8900 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

template<int Stat>
class RefCountBaseGC {
    void ReleaseInternal() const throw();
public:
    char pad00[0x20];
    mutable unsigned int RefCount;

    void Release() const {
        unsigned int rc = RefCount;
        if (rc & 0x3FFFFFu) {
            RefCount = rc - 1;
            ReleaseInternal();
        }
    }
};

class Object : public RefCountBaseGC<328> {
};

template<class T>
class SPtr {
public:
    T* pObject;

    SPtr() : pObject(0) {}
    ~SPtr() {
        if (pObject) {
            if ((unsigned __int64)pObject & 1) {
                pObject = (T*)((unsigned __int64)pObject - 1);
            } else {
                pObject->Release();
            }
        }
    }

    SPtr& operator=(const SPtr& other) {
        T* p = other.pObject;
        if (&other != this) {
            if (p) {
                ++p->RefCount;
                p->RefCount &= 0x8FBFFFFFu;
                p = other.pObject;
            }
            if (pObject) {
                if ((unsigned __int64)pObject & 1) {
                    pObject = (T*)((unsigned __int64)pObject - 1);
                } else {
                    pObject->Release();
                    p = other.pObject;
                }
            }
            pObject = p;
        }
        return *this;
    }
};

namespace Instances {
namespace fl_text {
class TextFormat : public Object {
};
}
}

class CheckResult {
public:
    bool Result;
};

class Value {
public:
    unsigned int Flags;
    unsigned int pad04;
    void* VWeak;
    Object* VObj;
    void* VObj2;
};

struct StyleSheet_1423b8900;

class VM {
    friend struct StyleSheet_1423b8900;
    CheckResult constructBuiltinObject(SPtr<Object>& result, const char* name, unsigned int argc, const Value* argv) throw();
};

class CSSTextFormatLoader {
public:
    static void Process(Instances::fl_text::TextFormat* tf, Object* styleObject) throw();
};

struct Traits_1423b8900 {
    char pad00[0x80];
    VM* pVM;
};

struct StyleSheet_1423b8900 {
    char pad00[0x28];
    Traits_1423b8900* pTraits;

    void transform_1423b8900(SPtr<Object>& result, const Value& styleObject);
};

void StyleSheet_1423b8900::transform_1423b8900(SPtr<Object>& result, const Value& styleObject) {
    unsigned int kind = styleObject.Flags & 0x1Fu;
    if (kind < 12u || kind > 15u) {
        return;
    }
    Object* obj = styleObject.VObj;
    if (!obj) {
        return;
    }
    SPtr<Object> tf;
    pTraits->pVM->constructBuiltinObject(tf, "flash.text.TextFormat", 0, 0);
    CSSTextFormatLoader::Process(static_cast<Instances::fl_text::TextFormat*>(tf.pObject), obj);
    result = tf;
}

}
}
}
}   // namespace f4m_1423b8900

// @f4 0x1423b89e0
// Scaleform::GFx::AS3::Instances::fl_text::TextField::typeGet   as3_obj_text_textfield.cpp:816
namespace f4m_1423b89f0 {
struct Obj_1423b89f0
{
    char pad00[0x18];
    int refCount;
};

struct Pool_1423b89f0
{
    char pad00[0x208];
    void* factory;                  // 0x208
};

struct Inner_1423b89f0
{
    char pad00[0x10];
    Pool_1423b89f0* pool;           // 0x10
};

struct Mid_1423b89f0
{
    char pad00[0x80];
    Inner_1423b89f0* inner;         // 0x80
};

void GFx_ASStringNode_ReleaseNode(Obj_1423b89f0* obj);
Obj_1423b89f0* GFx_ASStringManager_CreateConstStringNode(void* factory, const char* name, size_t length, int flags);
bool GFx_TextField_IsReadOnly(void* source);

struct Owner_1423b89f0
{
    void fl_text_TextField_typeGet(Obj_1423b89f0** out);

    char pad00[0x28];
    Mid_1423b89f0* mid;             // 0x28
    char pad30[0x30];
    void* source;                   // 0x60
};

void Owner_1423b89f0::fl_text_TextField_typeGet(Obj_1423b89f0** out)
{
    Pool_1423b89f0* pool = mid->inner->pool;
    const char* name = GFx_TextField_IsReadOnly(source) ? "dynamic" : "input";
    Obj_1423b89f0* result = GFx_ASStringManager_CreateConstStringNode(pool->factory, name, strlen(name), 0);
    result->refCount += 2;
    Obj_1423b89f0* old = *out;
    if (--old->refCount == 0)
        GFx_ASStringNode_ReleaseNode(old);
    *out = result;
    if (--result->refCount == 0)
        GFx_ASStringNode_ReleaseNode(result);
}
}   // namespace f4m_1423b89f0

// @f4 0x1423b8a70
// Scaleform::GFx::AS3::Instances::fl_text::TextField::typeSet   as3_obj_text_textfield.cpp:823
namespace f4m_1423b8a80 {
struct Flags_1423b8a80
{
    char pad00[0xa0];
    uint16_t flags;                 // 0xa0
};

struct Part_1423b8a80
{
    char pad00[0xd8];
    Flags_1423b8a80* flagsOwner;    // 0xd8
    char pad0e0[0x14b - 0xe0];
    uint8_t stateFlags;             // 0x14b
};

struct Target_1423b8a80
{
    char pad00[0xe0];
    Part_1423b8a80* part;           // 0xe0
};

struct Temp_1423b8a80
{
    void* object;                   // 0x00
};

struct Message_1423b8a80
{
    const char* name;
};

bool GFx_TextField_HasStyleSheet(Target_1423b8a80* target) throw();
Flags_1423b8a80** GFx_TextField_CreateEditorKit(Target_1423b8a80* target, Temp_1423b8a80* temp) throw();
void Scaleform_RefCountImpl_Release(void* object) throw();

struct Handler_1423b8a80
{
    void fl_text_TextField_typeSet(void* unused, Message_1423b8a80** message);

    char pad00[0x60];
    Target_1423b8a80* target;       // 0x60
};

void Handler_1423b8a80::fl_text_TextField_typeSet(void* unused, Message_1423b8a80** message)
{
    const char* name = (*message)->name;
    Target_1423b8a80* t = target;
    if (strcmp(name, "dynamic") == 0)
    {
        Flags_1423b8a80* f = t->part->flagsOwner;
        if (f)
            f->flags |= 1;
    }
    else if (strcmp(name, "input") == 0)
    {
        if (!GFx_TextField_HasStyleSheet(t))
        {
            Temp_1423b8a80 temp;
            Flags_1423b8a80* f = *GFx_TextField_CreateEditorKit(t, &temp);
            if (temp.object)
                Scaleform_RefCountImpl_Release(temp.object);
            f->flags &= 0xfffe;
        }
    }
    t->part->stateFlags |= 1;
}
}   // namespace f4m_1423b8a80

// @f4 0x1423b8b40
// Scaleform::GFx::AS3::Instances::fl_text::TextFormat::underlineGet   as3_obj_text_textformat.cpp:366
#pragma push_macro("AS3_VALUE_ASSIGN_DECL")
namespace f4m_1423b8b50 {
#ifndef AS3_VALUE_ASSIGN_DECL
#define AS3_VALUE_ASSIGN_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value
{
public:
    void Assign_142080fd0(const Value&);
};
}}}
#endif
struct Binding_1423b8b50
{
    unsigned char unknown[0x228];
    Scaleform::GFx::AS3::Value value;
};

void fl_text_TextFormat_underlineGet(const Binding_1423b8b50* self, Scaleform::GFx::AS3::Value& result)
{
    result.Assign_142080fd0(self->value);
}
}   // namespace f4m_1423b8b50
#pragma pop_macro("AS3_VALUE_ASSIGN_DECL")

// @f4 0x1423b8b60
// Scaleform::GFx::AS3::Instances::fl_text::TextFormat::underlineSet   as3_obj_text_textformat.cpp:373
#pragma push_macro("AS3_VALUE_ASSIGN_DECL")
namespace f4m_1423b8b70 {
#ifndef AS3_VALUE_ASSIGN_DECL
#define AS3_VALUE_ASSIGN_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value
{
public:
    void Assign_142080fd0(const Value&);
};
}}}
#endif
struct Binding_1423b8b70
{
    unsigned char unknown[0x228];
    Scaleform::GFx::AS3::Value value;
};

void fl_text_TextFormat_underlineSet(Binding_1423b8b70* self, void*, const Scaleform::GFx::AS3::Value& source)
{
    self->value.Assign_142080fd0(source);
}
}   // namespace f4m_1423b8b70
#pragma pop_macro("AS3_VALUE_ASSIGN_DECL")

// @f4 0x1423b8b70
// Scaleform::GFx::AS3::Instances::fl_text::TextFormat::urlGet   as3_obj_text_textformat.cpp:380
namespace f4m_1423b8b80 {
namespace Scaleform { namespace GFx {
class ASStringManager;
class ASStringNode {
public:
    void AddRef() { ++RefCount; }
    void Release() { if (--RefCount == 0) ReleaseNode(); }
    void ReleaseNode();
    const char* pData;          // 00
    ASStringManager* pManager;  // 08
    uint64_t unk10;
    int RefCount;               // 18
};
class ASStringManager {
public:
    ASStringNode* GetNullStringNode() { return &NullStringNode; }
    uint8_t pad[0x68];
    ASStringNode NullStringNode;   // 68
};
class ASString {
public:
    ASStringManager* GetManager() const { return pNode->pManager; }
    void AssignNode(ASStringNode* node) {
        node->AddRef();
        pNode->Release();
        pNode = node;
    }
    ASStringNode* pNode;
};
namespace AS3 {
class Value {
public:
    unsigned GetKindRaw() const { return Flags & 0x1f; }
    bool IsNullObject() const {
        unsigned k = GetKindRaw();
        return (k - 12 <= 3 || k == 10) && pNode == 0;
    }
    uint32_t Flags;     // 00
    void* Bonus;        // 08
    ASStringNode* pNode;   // 10 (string node / object pointer)
    void* v2;           // 18
};
namespace Instances { namespace fl_text {
class TextFormat {
public:
    void urlGet(ASString& result);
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
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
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
    Value url;   // 248
};
}}
}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1423b8b80
void Instances::fl_text::TextFormat::urlGet(ASString& result) {
    if (url.IsNullObject())
        result.AssignNode(result.GetManager()->GetNullStringNode());
    else
        result.AssignNode(url.pNode);
}
}   // namespace f4m_1423b8b80

// @f4 0x1423b8bd0
// Scaleform::GFx::AS3::Instances::fl_text::TextFormat::urlSet   as3_obj_text_textformat.cpp:387
namespace f4m_1423b8be0 {
namespace Scaleform {
namespace GFx {

class ASString;

namespace AS3 {

class Value
{
public:
    void Assign(const Value& other);
    void Assign(const ASString& text);

    uint64_t unk00, unk08, unk10, unk18;
};

namespace Instances {
namespace fl_text {

class TextFormat
{
public:
    void urlSet(const Value& result, const ASString& value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240;
    Value url;
};

// src: STRING "url" (property setter of the ActionScript class flash.text.TextFormat)
void TextFormat::urlSet(const Value&, const ASString& value)
{
    url.Assign(value);
}

}
}
}
}
}
}   // namespace f4m_1423b8be0

// @f4 0x1423b8be0
// Scaleform::GFx::AS3::Instances::fl_text::TextField::useRichTextClipboardGet   as3_obj_text_textfield.cpp:841
namespace f4m_1423b8bf0 {
struct Data_1423b8bf0 { unsigned char unknown[0xfc]; unsigned flags; };
struct Binding_1423b8bf0 { unsigned char unknown[0x60]; Data_1423b8bf0* data; };

void fl_text_TextField_useRichTextClipboardGet(const Binding_1423b8bf0* self, unsigned char* result)
{
    *result = (self->data->flags & 0x100u) != 0;
}
}   // namespace f4m_1423b8bf0

// @f4 0x1423b8c00
// Scaleform::GFx::AS3::Instances::fl_text::TextField::useRichTextClipboardSet   as3_obj_text_textfield.cpp:847
namespace f4m_1423b8c10 {
namespace Scaleform {
namespace GFx {

class EditorKit
{
public:
    enum { Flag_RichClipboard = 0x04 };

    void SetRichClipboard(bool enabled)
    {
        if (enabled)
            flags |= Flag_RichClipboard;
        else
            flags &= ~Flag_RichClipboard;
    }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98;
    uint16_t flags;
};

// Layout and look of the text.
class TextDocView
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0;
    EditorKit* pEditorKit;
};

class TextField
{
public:
    enum { Flag_RichClipboard = 0x100 };

    bool UsesRichClipboard() const { return (flags >> 8) & 1; }
    void SetUseRichClipboard(bool enabled)
    {
        if (enabled)
            flags |= Flag_RichClipboard;
        else
            flags &= ~Flag_RichClipboard;
        if (pDocument->pEditorKit)
            pDocument->pEditorKit->SetRichClipboard(UsesRichClipboard());
    }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8;
    TextDocView* pDocument;
    uint64_t unkE8, unkF0;
    uint32_t unkF8;
    uint32_t flags;
};

namespace AS3 {

class Value;

namespace Instances {
namespace fl_text {

class TextField
{
public:
    void useRichTextClipboardSet(const Value& result, bool value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    GFx::TextField* pField;
};

// src: STRING "useRichTextClipboard" (property setter of the ActionScript class flash.text.TextField)
void TextField::useRichTextClipboardSet(const Value&, bool value)
{
    pField->SetUseRichClipboard(value);
}

}
}
}
}
}
}   // namespace f4m_1423b8c10

// @f4 0x1423b8c60
// Scaleform::GFx::AS3::Instances::fl_text::TextField::wordWrapGet   as3_obj_text_textfield.cpp:862
namespace f4m_1423b8c70 {
namespace Scaleform {
namespace GFx {

// Lays out and draws the text of a text field.
class TextDocumentView
{
public:
    enum { Flag_WordWrap = 0x08 };
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140;
    uint8_t flags;
};

// The text field on the stage that belongs to the ActionScript object.
class TextField
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8;
    TextDocumentView* pDocument;
};

namespace AS3 {

namespace Instances {
namespace fl_text {

class TextField
{
public:
    void wordWrapGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58;
    GFx::TextField* pTextField;
};

// src: STRING "wordWrap" (property getter of the ActionScript class flash.text.TextField)
void TextField::wordWrapGet(bool& result)
{
    result = (pTextField->pDocument->flags & TextDocumentView::Flag_WordWrap) != 0;
}

}
}
}
}
}
}   // namespace f4m_1423b8c70

// @f4 0x1423b8c80
// Scaleform::GFx::AS3::Instances::fl_text::TextField::wordWrapSet   as3_obj_text_textfield.cpp:868
namespace f4m_1423b8c90 {
uint64_t GFx_TextField_SetDirtyFlag(uint64_t);
uint64_t Text_DocView_ClearWordWrap(uint64_t);
uint64_t fl_text_TextField_UpdateAutosizeSettings(uint64_t);
uint64_t Text_DocView_SetWordWrap(uint64_t);

uint64_t fl_text_TextField_wordWrapSet(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x60);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0xe0);
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>(value2 + 0x148);
    if (!(((static_cast<uint8_t>(static_cast<uint32_t>(value3)) >> 3) & 1) == static_cast<uint8_t>(arg3))) {
        if (!(static_cast<uint8_t>(arg3) == 0)) {
            const uint64_t callResult1 = Text_DocView_SetWordWrap(value2);
            const uint64_t callResult2 = fl_text_TextField_UpdateAutosizeSettings(arg1);
            return GFx_TextField_SetDirtyFlag(value1);
        }
        const uint64_t callResult1 = Text_DocView_ClearWordWrap(value2);
        const uint64_t callResult2 = fl_text_TextField_UpdateAutosizeSettings(arg1);
        return GFx_TextField_SetDirtyFlag(value1);
    }
    return GFx_TextField_SetDirtyFlag(value1);
}
}   // namespace f4m_1423b8c90

// @f4 0x142b31ac0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_hash.h:1209
namespace f4m_142b31ad0 {
struct Matrix3x4
{
    float rows[3][4];
};

extern Matrix3x4 Render_Matrix3x4_Identity;

// src: reasoned name, twin of 0x142b212d0 (zeroes a 3x4 float matrix and sets its diagonal to 1)
void InitIdentityMatrix142b31ad0()
{
    memset(&Render_Matrix3x4_Identity, 0, sizeof(Render_Matrix3x4_Identity));
    Render_Matrix3x4_Identity.rows[0][0] = 1.0f;
    Render_Matrix3x4_Identity.rows[1][1] = 1.0f;
    Render_Matrix3x4_Identity.rows[2][2] = 1.0f;
}
}   // namespace f4m_142b31ad0

// @f4 0x142b31b00
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::Font,1,Scaleform::GFx::AS3::Value>::Method''   as3_obj_text_font.cpp:38
namespace f4m_142b31b10 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_text_Font_fontStyleGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_15)();

// stores a pointer to member
void init_Method()
{
    AS3_ThunkFunc0_Method_15 = &PmfOwner::fl_text_Font_fontStyleGet;
}
}   // namespace f4m_142b31b10

// @f4 0x142b31b30
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::Font,2,Scaleform::GFx::AS3::Value>::Method''   as3_obj_text_font.cpp:39
namespace f4m_142b31b40 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_text_Font_fontTypeGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_17)();

// stores a pointer to member
void init_Method_2()
{
    AS3_ThunkFunc0_Method_17 = &PmfOwner::fl_text_Font_fontTypeGet;
}
}   // namespace f4m_142b31b40

// @f4 0x142b31b60
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::Font,0,Scaleform::GFx::AS3::Value>::Method''   as3_obj_text_font.cpp:37
namespace f4m_142b31b70 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_text_Font_fontNameGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_9)();

// stores a pointer to member
void init_Method_3()
{
    AS3_ThunkFunc0_Method_9 = &PmfOwner::fl_text_Font_fontNameGet;
}
}   // namespace f4m_142b31b70

// @f4 0x142b31b90
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::StaticText,0,Scaleform::GFx::ASString>::Method''   as3_obj_text_statictext.cpp:34
namespace f4m_142b31ba0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_text_StaticText_textGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_11)();

// stores a pointer to member
void init_Method_4()
{
    AS3_ThunkFunc0_Method_11 = &PmfOwner::fl_text_StaticText_textGet;
}
}   // namespace f4m_142b31ba0

// @f4 0x142b31bc0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet,1,Scaleform::GFx::AS3::Value const >::Method''   as3_obj_text_stylesheet.cpp:218
namespace f4m_142b31bd0 {
struct StaticDispatchReceiver_142b31bd0State {};
struct StaticDispatchReceiver_142b31bd0Target {};
class StaticDispatchReceiver_142b31bd0 : public StaticDispatchReceiver_142b31bd0State, public StaticDispatchReceiver_142b31bd0Target {
public:
    void fl_text_StyleSheet_clear(void* event);
};

extern void (StaticDispatchReceiver_142b31bd0::*AS3_ThunkFunc0_Method_21)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_5() {
    AS3_ThunkFunc0_Method_21 = &StaticDispatchReceiver_142b31bd0::fl_text_StyleSheet_clear;
}
}   // namespace f4m_142b31bd0

// @f4 0x142b31bf0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet,0,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array> >::Method''   as3_obj_text_stylesheet.cpp:217
namespace f4m_142b31c00 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_text_StyleSheet_styleNamesGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_20)();

// stores a pointer to member
void init_Method_6()
{
    AS3_ThunkFunc0_Method_20 = &PmfOwner::fl_text_StyleSheet_styleNamesGet;
}
}   // namespace f4m_142b31c00

// @f4 0x142b31c20
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField,2,Scaleform::GFx::ASString>::Method''   as3_obj_text_textfield.cpp:165
namespace f4m_142b31c30 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_text_TextField_antiAliasTypeGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_3)();

// stores a pointer to member
void init_Method_7()
{
    AS3_ThunkFunc0_Method_3 = &PmfOwner::fl_text_TextField_antiAliasTypeGet;
}
}   // namespace f4m_142b31c30

// @f4 0x142b31c50
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField,4,Scaleform::GFx::ASString>::Method''   as3_obj_text_textfield.cpp:167
namespace f4m_142b31c60 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_text_TextField_autoSizeGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_6)();

// stores a pointer to member
void init_Method_8()
{
    AS3_ThunkFunc0_Method_6 = &PmfOwner::fl_text_TextField_autoSizeGet;
}
}   // namespace f4m_142b31c60

// @f4 0x142b31c80
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField,6,bool>::Method''   as3_obj_text_textfield.cpp:169
namespace f4m_142b31c90 {
struct StaticDispatchReceiver_142b31c90State {};
struct StaticDispatchReceiver_142b31c90Target {};
class StaticDispatchReceiver_142b31c90 : public StaticDispatchReceiver_142b31c90State, public StaticDispatchReceiver_142b31c90Target {
public:
    void fl_text_TextField_backgroundGet(void* event);
};

extern void (StaticDispatchReceiver_142b31c90::*AS3_ThunkFunc0_Method_10)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_9() {
    AS3_ThunkFunc0_Method_10 = &StaticDispatchReceiver_142b31c90::fl_text_TextField_backgroundGet;
}
}   // namespace f4m_142b31c90

// @f4 0x142b31cb0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField,8,unsigned long>::Method''   as3_obj_text_textfield.cpp:171
namespace f4m_142b31cc0 {
struct StaticDispatchReceiver_142b31cc0State {};
struct StaticDispatchReceiver_142b31cc0Target {};
class StaticDispatchReceiver_142b31cc0 : public StaticDispatchReceiver_142b31cc0State, public StaticDispatchReceiver_142b31cc0Target {
public:
    void fl_text_TextField_backgroundColorGet(void* event);
};

extern void (StaticDispatchReceiver_142b31cc0::*AS3_ThunkFunc0_Method_16)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_10() {
    AS3_ThunkFunc0_Method_16 = &StaticDispatchReceiver_142b31cc0::fl_text_TextField_backgroundColorGet;
}
}   // namespace f4m_142b31cc0

// @f4 0x142b31ce0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField,10,bool>::Method''   as3_obj_text_textfield.cpp:173
namespace f4m_142b31cf0 {
struct StaticDispatchReceiver_142b31cf0State {};
struct StaticDispatchReceiver_142b31cf0Target {};
class StaticDispatchReceiver_142b31cf0 : public StaticDispatchReceiver_142b31cf0State, public StaticDispatchReceiver_142b31cf0Target {
public:
    void fl_text_TextField_borderGet(void* event);
};

extern void (StaticDispatchReceiver_142b31cf0::*AS3_ThunkFunc0_Method_19)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_11() {
    AS3_ThunkFunc0_Method_19 = &StaticDispatchReceiver_142b31cf0::fl_text_TextField_borderGet;
}
}   // namespace f4m_142b31cf0

// @f4 0x142b31d10
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField,0,bool>::Method''   as3_obj_text_textfield.cpp:163
namespace f4m_142b31d20 {
struct StaticDispatchReceiver_142b31d20State {};
struct StaticDispatchReceiver_142b31d20Target {};
class StaticDispatchReceiver_142b31d20 : public StaticDispatchReceiver_142b31d20State, public StaticDispatchReceiver_142b31d20Target {
public:
    void fl_text_TextField_alwaysShowSelectionGet(void* event);
};

extern void (StaticDispatchReceiver_142b31d20::*AS3_ThunkFunc0_Method_62)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_12() {
    AS3_ThunkFunc0_Method_62 = &StaticDispatchReceiver_142b31d20::fl_text_TextField_alwaysShowSelectionGet;
}
}   // namespace f4m_142b31d20

// @f4 0x142b31d40
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField,16,bool>::Method''   as3_obj_text_textfield.cpp:179
namespace f4m_142b31d50 {
struct StaticDispatchReceiver_142b31d50State {};
struct StaticDispatchReceiver_142b31d50Target {};
class StaticDispatchReceiver_142b31d50 : public StaticDispatchReceiver_142b31d50State, public StaticDispatchReceiver_142b31d50Target {
public:
    void fl_text_TextField_condenseWhiteGet(void* event);
};

extern void (StaticDispatchReceiver_142b31d50::*AS3_ThunkFunc0_Method_31)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_13() {
    AS3_ThunkFunc0_Method_31 = &StaticDispatchReceiver_142b31d50::fl_text_TextField_condenseWhiteGet;
}
}   // namespace f4m_142b31d50

// @f4 0x142b31d70
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField,18,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::NativeMenu> >::Met   as3_obj_text_textfield.cpp:181
namespace f4m_142b31d80 {
struct StaticDispatchReceiver_142b31d80State {};
struct StaticDispatchReceiver_142b31d80Target {};
class StaticDispatchReceiver_142b31d80 : public StaticDispatchReceiver_142b31d80State, public StaticDispatchReceiver_142b31d80Target {
public:
    void fl_text_TextField_contextMenuGet(void* event);
};

extern void (StaticDispatchReceiver_142b31d80::*AS3_ThunkFunc0_Method_63)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_14() {
    AS3_ThunkFunc0_Method_63 = &StaticDispatchReceiver_142b31d80::fl_text_TextField_contextMenuGet;
}
}   // namespace f4m_142b31d80

// @f4 0x142b31da0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField,19,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextFormat> >::Method   as3_obj_text_textfield.cpp:182
namespace f4m_142b31db0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_text_TextField_defaultTextFormatGet_2();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_35)();

// stores a pointer to member
void init_Method_15()
{
    AS3_ThunkFunc0_Method_35 = &PmfOwner::fl_text_TextField_defaultTextFormatGet_2;
}
}   // namespace f4m_142b31db0

// @f4 0x142b31dd0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField,21,bool>::Method''   as3_obj_text_textfield.cpp:184
namespace f4m_142b31de0 {
struct StaticDispatchReceiver_142b31de0State {};
struct StaticDispatchReceiver_142b31de0Target {};
class StaticDispatchReceiver_142b31de0 : public StaticDispatchReceiver_142b31de0State, public StaticDispatchReceiver_142b31de0Target {
public:
    void fl_text_TextField_displayAsPasswordGet(void* event);
};

extern void (StaticDispatchReceiver_142b31de0::*AS3_ThunkFunc0_Method_37)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_16() {
    AS3_ThunkFunc0_Method_37 = &StaticDispatchReceiver_142b31de0::fl_text_TextField_displayAsPasswordGet;
}
}   // namespace f4m_142b31de0

// @f4 0x142b31e00
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField,23,bool>::Method''   as3_obj_text_textfield.cpp:186
namespace f4m_142b31e10 {
struct StaticDispatchReceiver_142b31e10State {};
struct StaticDispatchReceiver_142b31e10Target {};
class StaticDispatchReceiver_142b31e10 : public StaticDispatchReceiver_142b31e10State, public StaticDispatchReceiver_142b31e10Target {
public:
    void fl_text_TextField_embedFontsGet(void* event);
};

extern void (StaticDispatchReceiver_142b31e10::*AS3_ThunkFunc0_Method_39)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_17() {
    AS3_ThunkFunc0_Method_39 = &StaticDispatchReceiver_142b31e10::fl_text_TextField_embedFontsGet;
}
}   // namespace f4m_142b31e10

// @f4 0x142b31e30
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField,25,Scaleform::GFx::ASString>::Method''   as3_obj_text_textfield.cpp:188
namespace f4m_142b31e40 {
struct StaticDispatchReceiver_142b31e40State {};
struct StaticDispatchReceiver_142b31e40Target {};
class StaticDispatchReceiver_142b31e40 : public StaticDispatchReceiver_142b31e40State, public StaticDispatchReceiver_142b31e40Target {
public:
    void fl_text_TextField_gridFitTypeGet(void* event);
};

extern void (StaticDispatchReceiver_142b31e40::*AS3_ThunkFunc0_Method_42)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_18() {
    AS3_ThunkFunc0_Method_42 = &StaticDispatchReceiver_142b31e40::fl_text_TextField_gridFitTypeGet;
}
}   // namespace f4m_142b31e40

// @f4 0x142b31e60
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField,27,Scaleform::GFx::ASString>::Method''   as3_obj_text_textfield.cpp:190
namespace f4m_142b31e70 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_text_TextField_htmlTextGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_44)();

// stores a pointer to member
void init_Method_19()
{
    AS3_ThunkFunc0_Method_44 = &PmfOwner::fl_text_TextField_htmlTextGet;
}
}   // namespace f4m_142b31e70

// @f4 0x142b31e90
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField,29,long>::Method''   as3_obj_text_textfield.cpp:192
namespace f4m_142b31ea0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_text_TextField_lengthGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_46)();

// stores a pointer to member
void init_Method_20()
{
    AS3_ThunkFunc0_Method_46 = &PmfOwner::fl_text_TextField_lengthGet;
}
}   // namespace f4m_142b31ea0

// @f4 0x142b31ec0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField,30,long>::Method''   as3_obj_text_textfield.cpp:193
namespace f4m_142b31ed0 {
struct StaticDispatchReceiver_142b31ed0State {};
struct StaticDispatchReceiver_142b31ed0Target {};
class StaticDispatchReceiver_142b31ed0 : public StaticDispatchReceiver_142b31ed0State, public StaticDispatchReceiver_142b31ed0Target {
public:
    void fl_text_TextField_maxCharsGet(void* event);
};

extern void (StaticDispatchReceiver_142b31ed0::*AS3_ThunkFunc0_Method_48)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_21() {
    AS3_ThunkFunc0_Method_48 = &StaticDispatchReceiver_142b31ed0::fl_text_TextField_maxCharsGet;
}
}   // namespace f4m_142b31ed0

// @f4 0x142b31ef0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField,32,long>::Method''   as3_obj_text_textfield.cpp:195
namespace f4m_142b31f00 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_text_TextField_maxScrollHGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_50)();

// stores a pointer to member
void init_Method_22()
{
    AS3_ThunkFunc0_Method_50 = &PmfOwner::fl_text_TextField_maxScrollHGet;
}
}   // namespace f4m_142b31f00

// @f4 0x142b31f20
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField,33,long>::Method''   as3_obj_text_textfield.cpp:196
namespace f4m_142b31f30 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_text_TextField_maxScrollVGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_52)();

// stores a pointer to member
void init_Method_23()
{
    AS3_ThunkFunc0_Method_52 = &PmfOwner::fl_text_TextField_maxScrollVGet;
}
}   // namespace f4m_142b31f30

// @f4 0x142b31f50
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField,34,bool>::Method''   as3_obj_text_textfield.cpp:197
namespace f4m_142b31f60 {
struct StaticDispatchReceiver_142b31f60State {};
struct StaticDispatchReceiver_142b31f60Target {};
class StaticDispatchReceiver_142b31f60 : public StaticDispatchReceiver_142b31f60State, public StaticDispatchReceiver_142b31f60Target {
public:
    void fl_text_TextField_mouseWheelEnabledGet(void* event);
};

extern void (StaticDispatchReceiver_142b31f60::*AS3_ThunkFunc0_Method_53)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_24() {
    AS3_ThunkFunc0_Method_53 = &StaticDispatchReceiver_142b31f60::fl_text_TextField_mouseWheelEnabledGet;
}
}   // namespace f4m_142b31f60

// @f4 0x142b31f80
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField,36,bool>::Method''   as3_obj_text_textfield.cpp:199
namespace f4m_142b31f90 {
struct StaticDispatchReceiver_142b31f90State {};
struct StaticDispatchReceiver_142b31f90Target {};
class StaticDispatchReceiver_142b31f90 : public StaticDispatchReceiver_142b31f90State, public StaticDispatchReceiver_142b31f90Target {
public:
    void fl_text_TextField_multilineGet(void* event);
};

extern void (StaticDispatchReceiver_142b31f90::*AS3_ThunkFunc0_Method_55)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_25() {
    AS3_ThunkFunc0_Method_55 = &StaticDispatchReceiver_142b31f90::fl_text_TextField_multilineGet;
}
}   // namespace f4m_142b31f90

// @f4 0x142b31fb0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField,38,long>::Method''   as3_obj_text_textfield.cpp:201
namespace f4m_142b31fc0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_text_TextField_numLinesGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_57)();

// stores a pointer to member
void init_Method_26()
{
    AS3_ThunkFunc0_Method_57 = &PmfOwner::fl_text_TextField_numLinesGet;
}
}   // namespace f4m_142b31fc0

// @f4 0x142b31fe0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField,39,Scaleform::GFx::ASString>::Method''   as3_obj_text_textfield.cpp:202
namespace f4m_142b31ff0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_text_TextField_restrictGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_59)();

// stores a pointer to member
void init_Method_27()
{
    AS3_ThunkFunc0_Method_59 = &PmfOwner::fl_text_TextField_restrictGet;
}
}   // namespace f4m_142b31ff0

// @f4 0x142b32010
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField,41,long>::Method''   as3_obj_text_textfield.cpp:204
namespace f4m_142b32020 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_text_TextField_scrollHGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_61)();

// stores a pointer to member
void init_Method_28()
{
    AS3_ThunkFunc0_Method_61 = &PmfOwner::fl_text_TextField_scrollHGet;
}
}   // namespace f4m_142b32020

// @f4 0x142b32040
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField,43,long>::Method''   as3_obj_text_textfield.cpp:206
namespace f4m_142b32050 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_text_TextField_scrollVGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_2)();

// stores a pointer to member
void init_Method_29()
{
    AS3_ThunkFunc0_Method_2 = &PmfOwner::fl_text_TextField_scrollVGet;
}
}   // namespace f4m_142b32050

// @f4 0x142b32070
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField,45,bool>::Method''   as3_obj_text_textfield.cpp:208
namespace f4m_142b32080 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_text_TextField_selectableGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_5)();

// stores a pointer to member
void init_Method_30()
{
    AS3_ThunkFunc0_Method_5 = &PmfOwner::fl_text_TextField_selectableGet;
}
}   // namespace f4m_142b32080

// @f4 0x142b320a0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField,47,long>::Method''   as3_obj_text_textfield.cpp:210
namespace f4m_142b320b0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_text_TextField_selectionBeginIndexGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_8)();

// stores a pointer to member
void init_Method_31()
{
    AS3_ThunkFunc0_Method_8 = &PmfOwner::fl_text_TextField_selectionBeginIndexGet;
}
}   // namespace f4m_142b320b0

// @f4 0x142b320d0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField,48,long>::Method''   as3_obj_text_textfield.cpp:211
namespace f4m_142b320e0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_text_TextField_selectionEndIndexGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_12)();

// stores a pointer to member
void init_Method_32()
{
    AS3_ThunkFunc0_Method_12 = &PmfOwner::fl_text_TextField_selectionEndIndexGet;
}
}   // namespace f4m_142b320e0

// @f4 0x142b32100
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField,49,double>::Method''   as3_obj_text_textfield.cpp:212
namespace f4m_142b32110 {
struct StaticDispatchReceiver_142b32110State {};
struct StaticDispatchReceiver_142b32110Target {};
class StaticDispatchReceiver_142b32110 : public StaticDispatchReceiver_142b32110State, public StaticDispatchReceiver_142b32110Target {
public:
    void fl_text_TextField_sharpnessGet(void* event);
};

extern void (StaticDispatchReceiver_142b32110::*AS3_ThunkFunc0_Method_14)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_33() {
    AS3_ThunkFunc0_Method_14 = &StaticDispatchReceiver_142b32110::fl_text_TextField_sharpnessGet;
}
}   // namespace f4m_142b32110

// @f4 0x142b32130
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField,51,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet> >::Method   as3_obj_text_textfield.cpp:214
namespace f4m_142b32140 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_text_TextField_styleSheetGet_2();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_64)();

// stores a pointer to member
void init_Method_34()
{
    AS3_ThunkFunc0_Method_64 = &PmfOwner::fl_text_TextField_styleSheetGet_2;
}
}   // namespace f4m_142b32140

// @f4 0x142b32160
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField,53,Scaleform::GFx::ASString>::Method''   as3_obj_text_textfield.cpp:216
namespace f4m_142b32170 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_text_TextField_textGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_23)();

// stores a pointer to member
void init_Method_35()
{
    AS3_ThunkFunc0_Method_23 = &PmfOwner::fl_text_TextField_textGet;
}
}   // namespace f4m_142b32170

// @f4 0x142b32190
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField,55,unsigned long>::Method''   as3_obj_text_textfield.cpp:218
namespace f4m_142b321a0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_text_TextField_textColorGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_26)();

// stores a pointer to member
void init_Method_36()
{
    AS3_ThunkFunc0_Method_26 = &PmfOwner::fl_text_TextField_textColorGet;
}
}   // namespace f4m_142b321a0

// @f4 0x142b321c0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField,57,double>::Method''   as3_obj_text_textfield.cpp:220
namespace f4m_142b321d0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_text_TextField_textHeightGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_30)();

// stores a pointer to member
void init_Method_37()
{
    AS3_ThunkFunc0_Method_30 = &PmfOwner::fl_text_TextField_textHeightGet;
}
}   // namespace f4m_142b321d0

// @f4 0x142b321f0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField,58,double>::Method''   as3_obj_text_textfield.cpp:221
namespace f4m_142b32200 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_text_TextField_textWidthGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_32)();

// stores a pointer to member
void init_Method_38()
{
    AS3_ThunkFunc0_Method_32 = &PmfOwner::fl_text_TextField_textWidthGet;
}
}   // namespace f4m_142b32200

// @f4 0x142b32220
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField,59,double>::Method''   as3_obj_text_textfield.cpp:222
namespace f4m_142b32230 {
struct StaticDispatchReceiver_142b32230State {};
struct StaticDispatchReceiver_142b32230Target {};
class StaticDispatchReceiver_142b32230 : public StaticDispatchReceiver_142b32230State, public StaticDispatchReceiver_142b32230Target {
public:
    void fl_text_TextField_thicknessGet(void* event);
};

extern void (StaticDispatchReceiver_142b32230::*AS3_ThunkFunc0_Method_33)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_39() {
    AS3_ThunkFunc0_Method_33 = &StaticDispatchReceiver_142b32230::fl_text_TextField_thicknessGet;
}
}   // namespace f4m_142b32230

// @f4 0x142b32250
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField,61,Scaleform::GFx::ASString>::Method''   as3_obj_text_textfield.cpp:224
namespace f4m_142b32260 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_text_TextField_typeGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_36)();

// stores a pointer to member
void init_Method_40()
{
    AS3_ThunkFunc0_Method_36 = &PmfOwner::fl_text_TextField_typeGet;
}
}   // namespace f4m_142b32260

// @f4 0x142b32280
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField,63,bool>::Method''   as3_obj_text_textfield.cpp:226
namespace f4m_142b32290 {
struct StaticDispatchReceiver_142b32290State {};
struct StaticDispatchReceiver_142b32290Target {};
class StaticDispatchReceiver_142b32290 : public StaticDispatchReceiver_142b32290State, public StaticDispatchReceiver_142b32290Target {
public:
    void fl_text_TextField_useRichTextClipboardGet(void* event);
};

extern void (StaticDispatchReceiver_142b32290::*AS3_ThunkFunc0_Method_38)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_41() {
    AS3_ThunkFunc0_Method_38 = &StaticDispatchReceiver_142b32290::fl_text_TextField_useRichTextClipboardGet;
}
}   // namespace f4m_142b32290

// @f4 0x142b322b0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField,65,bool>::Method''   as3_obj_text_textfield.cpp:228
namespace f4m_142b322c0 {
struct StaticDispatchReceiver_142b322c0State {};
struct StaticDispatchReceiver_142b322c0Target {};
class StaticDispatchReceiver_142b322c0 : public StaticDispatchReceiver_142b322c0State, public StaticDispatchReceiver_142b322c0Target {
public:
    void fl_text_TextField_wordWrapGet(void* event);
};

extern void (StaticDispatchReceiver_142b322c0::*AS3_ThunkFunc0_Method_40)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_42() {
    AS3_ThunkFunc0_Method_40 = &StaticDispatchReceiver_142b322c0::fl_text_TextField_wordWrapGet;
}
}   // namespace f4m_142b322c0

// @f4 0x142b322e0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField,12,unsigned long>::Method''   as3_obj_text_textfield.cpp:175
namespace f4m_142b322f0 {
struct StaticDispatchReceiver_142b322f0State {};
struct StaticDispatchReceiver_142b322f0Target {};
class StaticDispatchReceiver_142b322f0 : public StaticDispatchReceiver_142b322f0State, public StaticDispatchReceiver_142b322f0Target {
public:
    void fl_text_TextField_borderColorGet(void* event);
};

extern void (StaticDispatchReceiver_142b322f0::*AS3_ThunkFunc0_Method_24)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_43() {
    AS3_ThunkFunc0_Method_24 = &StaticDispatchReceiver_142b322f0::fl_text_TextField_borderColorGet;
}
}   // namespace f4m_142b322f0

// @f4 0x142b32310
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField,14,long>::Method''   as3_obj_text_textfield.cpp:177
namespace f4m_142b32320 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_text_TextField_bottomScrollVGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_27)();

// stores a pointer to member
void init_Method_44()
{
    AS3_ThunkFunc0_Method_27 = &PmfOwner::fl_text_TextField_bottomScrollVGet;
}
}   // namespace f4m_142b32320

// @f4 0x142b32340
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextField,15,long>::Method''   as3_obj_text_textfield.cpp:178
namespace f4m_142b32350 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_text_TextField_caretIndexGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_28)();

// stores a pointer to member
void init_Method_45()
{
    AS3_ThunkFunc0_Method_28 = &PmfOwner::fl_text_TextField_caretIndexGet;
}
}   // namespace f4m_142b32350

// @f4 0x142b32370
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextFormat,2,Scaleform::GFx::AS3::Value>::Method''   as3_obj_text_textformat.cpp:72
namespace f4m_142b32380 {
struct StaticDispatchReceiver_142b32380State {};
struct StaticDispatchReceiver_142b32380Target {};
class StaticDispatchReceiver_142b32380 : public StaticDispatchReceiver_142b32380State, public StaticDispatchReceiver_142b32380Target {
public:
    void fl_text_TextFormat_blockIndentGet(void* event);
};

extern void (StaticDispatchReceiver_142b32380::*AS3_ThunkFunc0_Method_43)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_46() {
    AS3_ThunkFunc0_Method_43 = &StaticDispatchReceiver_142b32380::fl_text_TextFormat_blockIndentGet;
}
}   // namespace f4m_142b32380

// @f4 0x142b323a0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextFormat,4,Scaleform::GFx::AS3::Value>::Method''   as3_obj_text_textformat.cpp:74
namespace f4m_142b323b0 {
struct StaticDispatchReceiver_142b323b0State {};
struct StaticDispatchReceiver_142b323b0Target {};
class StaticDispatchReceiver_142b323b0 : public StaticDispatchReceiver_142b323b0State, public StaticDispatchReceiver_142b323b0Target {
public:
    void fl_text_TextFormat_boldGet(void* event);
};

extern void (StaticDispatchReceiver_142b323b0::*AS3_ThunkFunc0_Method_45)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_47() {
    AS3_ThunkFunc0_Method_45 = &StaticDispatchReceiver_142b323b0::fl_text_TextFormat_boldGet;
}
}   // namespace f4m_142b323b0

// @f4 0x142b323d0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextFormat,6,Scaleform::GFx::AS3::Value>::Method''   as3_obj_text_textformat.cpp:76
namespace f4m_142b323e0 {
struct StaticDispatchReceiver_142b323e0State {};
struct StaticDispatchReceiver_142b323e0Target {};
class StaticDispatchReceiver_142b323e0 : public StaticDispatchReceiver_142b323e0State, public StaticDispatchReceiver_142b323e0Target {
public:
    void fl_text_TextFormat_bulletGet(void* event);
};

extern void (StaticDispatchReceiver_142b323e0::*AS3_ThunkFunc0_Method_49)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_48() {
    AS3_ThunkFunc0_Method_49 = &StaticDispatchReceiver_142b323e0::fl_text_TextFormat_bulletGet;
}
}   // namespace f4m_142b323e0

// @f4 0x142b32400
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextFormat,8,Scaleform::GFx::AS3::Value>::Method''   as3_obj_text_textformat.cpp:78
namespace f4m_142b32410 {
struct StaticDispatchReceiver_142b32410State {};
struct StaticDispatchReceiver_142b32410Target {};
class StaticDispatchReceiver_142b32410 : public StaticDispatchReceiver_142b32410State, public StaticDispatchReceiver_142b32410Target {
public:
    void fl_text_TextFormat_colorGet(void* event);
};

extern void (StaticDispatchReceiver_142b32410::*AS3_ThunkFunc0_Method_51)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_49() {
    AS3_ThunkFunc0_Method_51 = &StaticDispatchReceiver_142b32410::fl_text_TextFormat_colorGet;
}
}   // namespace f4m_142b32410

// @f4 0x142b32430
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextFormat,10,Scaleform::GFx::ASString>::Method''   as3_obj_text_textformat.cpp:80
namespace f4m_142b32440 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_text_TextFormat_fontGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_54)();

// stores a pointer to member
void init_Method_50()
{
    AS3_ThunkFunc0_Method_54 = &PmfOwner::fl_text_TextFormat_fontGet;
}
}   // namespace f4m_142b32440

// @f4 0x142b32460
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextFormat,0,Scaleform::GFx::ASString>::Method''   as3_obj_text_textformat.cpp:70
namespace f4m_142b32470 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_text_TextFormat_alignGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_41)();

// stores a pointer to member
void init_Method_51()
{
    AS3_ThunkFunc0_Method_41 = &PmfOwner::fl_text_TextFormat_alignGet;
}
}   // namespace f4m_142b32470

// @f4 0x142b32490
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextFormat,16,Scaleform::GFx::AS3::Value>::Method''   as3_obj_text_textformat.cpp:86
namespace f4m_142b324a0 {
struct StaticDispatchReceiver_142b324a0State {};
struct StaticDispatchReceiver_142b324a0Target {};
class StaticDispatchReceiver_142b324a0 : public StaticDispatchReceiver_142b324a0State, public StaticDispatchReceiver_142b324a0Target {
public:
    void fl_text_TextFormat_kerningGet(void* event);
};

extern void (StaticDispatchReceiver_142b324a0::*AS3_ThunkFunc0_Method_60)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_52() {
    AS3_ThunkFunc0_Method_60 = &StaticDispatchReceiver_142b324a0::fl_text_TextFormat_kerningGet;
}
}   // namespace f4m_142b324a0

// @f4 0x142b324c0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextFormat,18,Scaleform::GFx::AS3::Value>::Method''   as3_obj_text_textformat.cpp:88
namespace f4m_142b324d0 {
struct StaticDispatchReceiver_142b324d0State {};
struct StaticDispatchReceiver_142b324d0Target {};
class StaticDispatchReceiver_142b324d0 : public StaticDispatchReceiver_142b324d0State, public StaticDispatchReceiver_142b324d0Target {
public:
    void fl_text_TextFormat_leadingGet(void* event);
};

extern void (StaticDispatchReceiver_142b324d0::*AS3_ThunkFunc0_Method)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_53() {
    AS3_ThunkFunc0_Method = &StaticDispatchReceiver_142b324d0::fl_text_TextFormat_leadingGet;
}
}   // namespace f4m_142b324d0

// @f4 0x142b324f0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextFormat,20,Scaleform::GFx::AS3::Value>::Method''   as3_obj_text_textformat.cpp:90
namespace f4m_142b32500 {
struct StaticDispatchReceiver_142b32500State {};
struct StaticDispatchReceiver_142b32500Target {};
class StaticDispatchReceiver_142b32500 : public StaticDispatchReceiver_142b32500State, public StaticDispatchReceiver_142b32500Target {
public:
    void fl_text_TextFormat_leftMarginGet(void* event);
};

extern void (StaticDispatchReceiver_142b32500::*AS3_ThunkFunc0_Method_4)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_54() {
    AS3_ThunkFunc0_Method_4 = &StaticDispatchReceiver_142b32500::fl_text_TextFormat_leftMarginGet;
}
}   // namespace f4m_142b32500

// @f4 0x142b32520
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextFormat,22,Scaleform::GFx::AS3::Value>::Method''   as3_obj_text_textformat.cpp:92
namespace f4m_142b32530 {
struct StaticDispatchReceiver_142b32530State {};
struct StaticDispatchReceiver_142b32530Target {};
class StaticDispatchReceiver_142b32530 : public StaticDispatchReceiver_142b32530State, public StaticDispatchReceiver_142b32530Target {
public:
    void fl_text_TextFormat_letterSpacingGet(void* event);
};

extern void (StaticDispatchReceiver_142b32530::*AS3_ThunkFunc0_Method_7)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_55() {
    AS3_ThunkFunc0_Method_7 = &StaticDispatchReceiver_142b32530::fl_text_TextFormat_letterSpacingGet;
}
}   // namespace f4m_142b32530

// @f4 0x142b32550
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextFormat,24,Scaleform::GFx::AS3::Value>::Method''   as3_obj_text_textformat.cpp:94
namespace f4m_142b32560 {
struct StaticDispatchReceiver_142b32560State {};
struct StaticDispatchReceiver_142b32560Target {};
class StaticDispatchReceiver_142b32560 : public StaticDispatchReceiver_142b32560State, public StaticDispatchReceiver_142b32560Target {
public:
    void fl_text_TextFormat_rightMarginGet(void* event);
};

extern void (StaticDispatchReceiver_142b32560::*AS3_ThunkFunc0_Method_13)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_56() {
    AS3_ThunkFunc0_Method_13 = &StaticDispatchReceiver_142b32560::fl_text_TextFormat_rightMarginGet;
}
}   // namespace f4m_142b32560

// @f4 0x142b32580
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextFormat,26,Scaleform::GFx::AS3::Value>::Method''   as3_obj_text_textformat.cpp:96
namespace f4m_142b32590 {
struct StaticDispatchReceiver_142b32590State {};
struct StaticDispatchReceiver_142b32590Target {};
class StaticDispatchReceiver_142b32590 : public StaticDispatchReceiver_142b32590State, public StaticDispatchReceiver_142b32590Target {
public:
    void fl_text_TextFormat_sizeGet(void* event);
};

extern void (StaticDispatchReceiver_142b32590::*AS3_ThunkFunc0_Method_18)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_57() {
    AS3_ThunkFunc0_Method_18 = &StaticDispatchReceiver_142b32590::fl_text_TextFormat_sizeGet;
}
}   // namespace f4m_142b32590

// @f4 0x142b325b0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextFormat,28,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array> >::Method''   as3_obj_text_textformat.cpp:98
namespace f4m_142b325c0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_text_TextFormat_tabStopsGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_22)();

// stores a pointer to member
void init_Method_58()
{
    AS3_ThunkFunc0_Method_22 = &PmfOwner::fl_text_TextFormat_tabStopsGet;
}
}   // namespace f4m_142b325c0

// @f4 0x142b325e0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextFormat,30,Scaleform::GFx::ASString>::Method''   as3_obj_text_textformat.cpp:100
namespace f4m_142b325f0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_text_TextFormat_targetGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_25)();

// stores a pointer to member
void init_Method_59()
{
    AS3_ThunkFunc0_Method_25 = &PmfOwner::fl_text_TextFormat_targetGet;
}
}   // namespace f4m_142b325f0

// @f4 0x142b32610
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextFormat,32,Scaleform::GFx::AS3::Value>::Method''   as3_obj_text_textformat.cpp:102
namespace f4m_142b32620 {
struct StaticDispatchReceiver_142b32620State {};
struct StaticDispatchReceiver_142b32620Target {};
class StaticDispatchReceiver_142b32620 : public StaticDispatchReceiver_142b32620State, public StaticDispatchReceiver_142b32620Target {
public:
    void fl_text_TextFormat_underlineGet(void* event);
};

extern void (StaticDispatchReceiver_142b32620::*AS3_ThunkFunc0_Method_29)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_60() {
    AS3_ThunkFunc0_Method_29 = &StaticDispatchReceiver_142b32620::fl_text_TextFormat_underlineGet;
}
}   // namespace f4m_142b32620

// @f4 0x142b32640
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextFormat,34,Scaleform::GFx::ASString>::Method''   as3_obj_text_textformat.cpp:104
namespace f4m_142b32650 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_text_TextFormat_urlGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_34)();

// stores a pointer to member
void init_Method_61()
{
    AS3_ThunkFunc0_Method_34 = &PmfOwner::fl_text_TextFormat_urlGet;
}
}   // namespace f4m_142b32650

// @f4 0x142b32670
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextFormat,12,Scaleform::GFx::AS3::Value>::Method''   as3_obj_text_textformat.cpp:82
namespace f4m_142b32680 {
struct StaticDispatchReceiver_142b32680State {};
struct StaticDispatchReceiver_142b32680Target {};
class StaticDispatchReceiver_142b32680 : public StaticDispatchReceiver_142b32680State, public StaticDispatchReceiver_142b32680Target {
public:
    void fl_text_TextFormat_indentGet(void* event);
};

extern void (StaticDispatchReceiver_142b32680::*AS3_ThunkFunc0_Method_56)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_62() {
    AS3_ThunkFunc0_Method_56 = &StaticDispatchReceiver_142b32680::fl_text_TextFormat_indentGet;
}
}   // namespace f4m_142b32680

// @f4 0x142b326a0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextFormat,14,Scaleform::GFx::AS3::Value>::Method''   as3_obj_text_textformat.cpp:84
namespace f4m_142b326b0 {
struct StaticDispatchReceiver_142b326b0State {};
struct StaticDispatchReceiver_142b326b0Target {};
class StaticDispatchReceiver_142b326b0 : public StaticDispatchReceiver_142b326b0State, public StaticDispatchReceiver_142b326b0Target {
public:
    void fl_text_TextFormat_italicGet(void* event);
};

extern void (StaticDispatchReceiver_142b326b0::*AS3_ThunkFunc0_Method_58)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_63() {
    AS3_ThunkFunc0_Method_58 = &StaticDispatchReceiver_142b326b0::fl_text_TextFormat_italicGet;
}
}   // namespace f4m_142b326b0

// @f4 0x142b326d0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot,0,long>::Method''   as3_obj_text_textsnapshot.cpp:137
namespace f4m_142b326e0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_text_TextSnapshot_charCountGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_47)();

// stores a pointer to member
void init_Method_64()
{
    AS3_ThunkFunc0_Method_47 = &PmfOwner::fl_text_TextSnapshot_charCountGet;
}
}   // namespace f4m_142b326e0

// @f4 0x142b32700
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Classes::fl_text::Font,1,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Class *>::Method''   as3_obj_text_font.cpp:372
namespace f4m_142b32710 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_text_Font_registerFont();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_24)();

// stores a pointer to member
void init_Method_65()
{
    AS3_ThunkFunc1_Method_24 = &PmfOwner::fl_text_Font_registerFont;
}
}   // namespace f4m_142b32710

// @f4 0x142b32730
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Classes::fl_text::Font,0,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array>,bool>::Method''   as3_obj_text_font.cpp:371
namespace f4m_142b32740 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_text_Font_enumerateFonts();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_14)();

// stores a pointer to member
void init_Method_66()
{
    AS3_ThunkFunc1_Method_14 = &PmfOwner::fl_text_Font_enumerateFonts;
}
}   // namespace f4m_142b32740

// @f4 0x142b32760
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::Font,3,bool,Scaleform::GFx::ASString const &>::Method''   as3_obj_text_font.cpp:40
namespace f4m_142b32770 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_text_Font_hasGlyphs();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_25)();

// stores a pointer to member
void init_Method_67()
{
    AS3_ThunkFunc1_Method_25 = &PmfOwner::fl_text_Font_hasGlyphs;
}
}   // namespace f4m_142b32770

// @f4 0x142b32790
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet,2,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object>,Scaleform::GFx::AS   as3_obj_text_stylesheet.cpp:219
namespace f4m_142b327a0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_text_StyleSheet_getStyle();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_26)();

// stores a pointer to member
void init_Method_68()
{
    AS3_ThunkFunc1_Method_26 = &PmfOwner::fl_text_StyleSheet_getStyle;
}
}   // namespace f4m_142b327a0

// @f4 0x142b327c0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet,3,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &>::Method''   as3_obj_text_stylesheet.cpp:220
namespace f4m_142b327d0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_text_StyleSheet_parseCSS();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_27)();

// stores a pointer to member
void init_Method_69()
{
    AS3_ThunkFunc1_Method_27 = &PmfOwner::fl_text_StyleSheet_parseCSS;
}
}   // namespace f4m_142b327d0

// @f4 0x142b327f0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet,5,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextFormat>,Scaleform   as3_obj_text_stylesheet.cpp:222
namespace f4m_142b32800 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_text_StyleSheet_transform();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_28)();

// stores a pointer to member
void init_Method_70()
{
    AS3_ThunkFunc1_Method_28 = &PmfOwner::fl_text_StyleSheet_transform;
}
}   // namespace f4m_142b32800

// @f4 0x142b32820
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField,1,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_text_textfield.cpp:164
namespace f4m_142b32830 {
struct StaticDispatchReceiver_142b32830State {};
struct StaticDispatchReceiver_142b32830Target {};
class StaticDispatchReceiver_142b32830 : public StaticDispatchReceiver_142b32830State, public StaticDispatchReceiver_142b32830Target {
public:
    void fl_text_TextField_alwaysShowSelectionSet(void* event);
};

extern void (StaticDispatchReceiver_142b32830::*AS3_ThunkFunc1_Method_2)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_71() {
    AS3_ThunkFunc1_Method_2 = &StaticDispatchReceiver_142b32830::fl_text_TextField_alwaysShowSelectionSet;
}
}   // namespace f4m_142b32830

// @f4 0x142b32850
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField,3,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &>::Method''   as3_obj_text_textfield.cpp:166
namespace f4m_142b32860 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_text_TextField_antiAliasTypeSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_29)();

// stores a pointer to member
void init_Method_72()
{
    AS3_ThunkFunc1_Method_29 = &PmfOwner::fl_text_TextField_antiAliasTypeSet;
}
}   // namespace f4m_142b32860

// @f4 0x142b32880
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField,5,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &>::Method''   as3_obj_text_textfield.cpp:168
namespace f4m_142b32890 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_text_TextField_autoSizeSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_30)();

// stores a pointer to member
void init_Method_73()
{
    AS3_ThunkFunc1_Method_30 = &PmfOwner::fl_text_TextField_autoSizeSet;
}
}   // namespace f4m_142b32890

// @f4 0x142b328b0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField,7,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_text_textfield.cpp:170
namespace f4m_142b328c0 {
struct StaticDispatchReceiver_142b328c0State {};
struct StaticDispatchReceiver_142b328c0Target {};
class StaticDispatchReceiver_142b328c0 : public StaticDispatchReceiver_142b328c0State, public StaticDispatchReceiver_142b328c0Target {
public:
    void fl_text_TextField_backgroundSet(void* event);
};

extern void (StaticDispatchReceiver_142b328c0::*AS3_ThunkFunc1_Method_5)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_74() {
    AS3_ThunkFunc1_Method_5 = &StaticDispatchReceiver_142b328c0::fl_text_TextField_backgroundSet;
}
}   // namespace f4m_142b328c0

// @f4 0x142b328e0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField,9,Scaleform::GFx::AS3::Value const ,unsigned long>::Method''   as3_obj_text_textfield.cpp:172
namespace f4m_142b328f0 {
struct StaticDispatchReceiver_142b328f0State {};
struct StaticDispatchReceiver_142b328f0Target {};
class StaticDispatchReceiver_142b328f0 : public StaticDispatchReceiver_142b328f0State, public StaticDispatchReceiver_142b328f0Target {
public:
    void fl_text_TextField_backgroundColorSet(void* event);
};

extern void (StaticDispatchReceiver_142b328f0::*AS3_ThunkFunc1_Method_7)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_75() {
    AS3_ThunkFunc1_Method_7 = &StaticDispatchReceiver_142b328f0::fl_text_TextField_backgroundColorSet;
}
}   // namespace f4m_142b328f0

// @f4 0x142b32910
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField,17,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_text_textfield.cpp:180
namespace f4m_142b32920 {
struct StaticDispatchReceiver_142b32920State {};
struct StaticDispatchReceiver_142b32920Target {};
class StaticDispatchReceiver_142b32920 : public StaticDispatchReceiver_142b32920State, public StaticDispatchReceiver_142b32920Target {
public:
    void fl_text_TextField_condenseWhiteSet(void* event);
};

extern void (StaticDispatchReceiver_142b32920::*AS3_ThunkFunc1_Method_11)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_76() {
    AS3_ThunkFunc1_Method_11 = &StaticDispatchReceiver_142b32920::fl_text_TextField_condenseWhiteSet;
}
}   // namespace f4m_142b32920

// @f4 0x142b32940
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField,20,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_text::TextFormat *>   as3_obj_text_textfield.cpp:183
namespace f4m_142b32950 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_text_TextField_defaultTextFormatSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_31)();

// stores a pointer to member
void init_Method_77()
{
    AS3_ThunkFunc1_Method_31 = &PmfOwner::fl_text_TextField_defaultTextFormatSet;
}
}   // namespace f4m_142b32950

// @f4 0x142b32970
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField,22,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_text_textfield.cpp:185
namespace f4m_142b32980 {
struct StaticDispatchReceiver_142b32980State {};
struct StaticDispatchReceiver_142b32980Target {};
class StaticDispatchReceiver_142b32980 : public StaticDispatchReceiver_142b32980State, public StaticDispatchReceiver_142b32980Target {
public:
    void fl_text_TextField_displayAsPasswordSet(void* event);
};

extern void (StaticDispatchReceiver_142b32980::*AS3_ThunkFunc1_Method_13)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_78() {
    AS3_ThunkFunc1_Method_13 = &StaticDispatchReceiver_142b32980::fl_text_TextField_displayAsPasswordSet;
}
}   // namespace f4m_142b32980

// @f4 0x142b329a0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField,24,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_text_textfield.cpp:187
namespace f4m_142b329b0 {
struct StaticDispatchReceiver_142b329b0State {};
struct StaticDispatchReceiver_142b329b0Target {};
class StaticDispatchReceiver_142b329b0 : public StaticDispatchReceiver_142b329b0State, public StaticDispatchReceiver_142b329b0Target {
public:
    void fl_text_TextField_embedFontsSet(void* event);
};

extern void (StaticDispatchReceiver_142b329b0::*AS3_ThunkFunc1_Method_16)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_79() {
    AS3_ThunkFunc1_Method_16 = &StaticDispatchReceiver_142b329b0::fl_text_TextField_embedFontsSet;
}
}   // namespace f4m_142b329b0

// @f4 0x142b329d0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField,26,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &>::Method''   as3_obj_text_textfield.cpp:189
namespace f4m_142b329e0 {
struct StaticDispatchReceiver_142b329e0State {};
struct StaticDispatchReceiver_142b329e0Target {};
class StaticDispatchReceiver_142b329e0 : public StaticDispatchReceiver_142b329e0State, public StaticDispatchReceiver_142b329e0Target {
public:
    void fl_text_TextField_gridFitTypeSet(void* event);
};

extern void (StaticDispatchReceiver_142b329e0::*AS3_ThunkFunc1_Method_32)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_80() {
    AS3_ThunkFunc1_Method_32 = &StaticDispatchReceiver_142b329e0::fl_text_TextField_gridFitTypeSet;
}
}   // namespace f4m_142b329e0

// @f4 0x142b32a00
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField,28,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &>::Method''   as3_obj_text_textfield.cpp:191
namespace f4m_142b32a10 {
struct StaticDispatchReceiver_142b32a10State {};
struct StaticDispatchReceiver_142b32a10Target {};
class StaticDispatchReceiver_142b32a10 : public StaticDispatchReceiver_142b32a10State, public StaticDispatchReceiver_142b32a10Target {
public:
    void fl_text_TextField_htmlTextSet(void* event);
};

extern void (StaticDispatchReceiver_142b32a10::*AS3_ThunkFunc1_Method_33)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_81() {
    AS3_ThunkFunc1_Method_33 = &StaticDispatchReceiver_142b32a10::fl_text_TextField_htmlTextSet;
}
}   // namespace f4m_142b32a10

// @f4 0x142b32a30
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField,31,Scaleform::GFx::AS3::Value const ,long>::Method''   as3_obj_text_textfield.cpp:194
namespace f4m_142b32a40 {
struct StaticDispatchReceiver_142b32a40State {};
struct StaticDispatchReceiver_142b32a40Target {};
class StaticDispatchReceiver_142b32a40 : public StaticDispatchReceiver_142b32a40State, public StaticDispatchReceiver_142b32a40Target {
public:
    void fl_text_TextField_maxCharsSet(void* event);
};

extern void (StaticDispatchReceiver_142b32a40::*AS3_ThunkFunc1_Method_19)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_82() {
    AS3_ThunkFunc1_Method_19 = &StaticDispatchReceiver_142b32a40::fl_text_TextField_maxCharsSet;
}
}   // namespace f4m_142b32a40

// @f4 0x142b32a60
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField,35,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_text_textfield.cpp:198
namespace f4m_142b32a70 {
struct StaticDispatchReceiver_142b32a70State {};
struct StaticDispatchReceiver_142b32a70Target {};
class StaticDispatchReceiver_142b32a70 : public StaticDispatchReceiver_142b32a70State, public StaticDispatchReceiver_142b32a70Target {
public:
    void fl_text_TextField_mouseWheelEnabledSet(void* event);
};

extern void (StaticDispatchReceiver_142b32a70::*AS3_ThunkFunc1_Method_21)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_83() {
    AS3_ThunkFunc1_Method_21 = &StaticDispatchReceiver_142b32a70::fl_text_TextField_mouseWheelEnabledSet;
}
}   // namespace f4m_142b32a70

// @f4 0x142b32a90
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField,37,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_text_textfield.cpp:200
namespace f4m_142b32aa0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_text_TextField_multilineSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_22)();

// stores a pointer to member
void init_Method_84()
{
    AS3_ThunkFunc1_Method_22 = &PmfOwner::fl_text_TextField_multilineSet;
}
}   // namespace f4m_142b32aa0

// @f4 0x142b32ac0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField,40,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &>::Method''   as3_obj_text_textfield.cpp:203
namespace f4m_142b32ad0 {
struct StaticDispatchReceiver_142b32ad0State {};
struct StaticDispatchReceiver_142b32ad0Target {};
class StaticDispatchReceiver_142b32ad0 : public StaticDispatchReceiver_142b32ad0State, public StaticDispatchReceiver_142b32ad0Target {
public:
    void fl_text_TextField_restrictSet(void* event);
};

extern void (StaticDispatchReceiver_142b32ad0::*AS3_ThunkFunc1_Method_34)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_85() {
    AS3_ThunkFunc1_Method_34 = &StaticDispatchReceiver_142b32ad0::fl_text_TextField_restrictSet;
}
}   // namespace f4m_142b32ad0

// @f4 0x142b32af0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField,42,Scaleform::GFx::AS3::Value const ,long>::Method''   as3_obj_text_textfield.cpp:205
namespace f4m_142b32b00 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_text_TextField_scrollHSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method)();

// stores a pointer to member
void init_Method_86()
{
    AS3_ThunkFunc1_Method = &PmfOwner::fl_text_TextField_scrollHSet;
}
}   // namespace f4m_142b32b00

// @f4 0x142b32b20
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField,44,Scaleform::GFx::AS3::Value const ,long>::Method''   as3_obj_text_textfield.cpp:207
namespace f4m_142b32b30 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_text_TextField_scrollVSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_3)();

// stores a pointer to member
void init_Method_87()
{
    AS3_ThunkFunc1_Method_3 = &PmfOwner::fl_text_TextField_scrollVSet;
}
}   // namespace f4m_142b32b30

// @f4 0x142b32b50
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField,46,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_text_textfield.cpp:209
namespace f4m_142b32b60 {
struct StaticDispatchReceiver_142b32b60State {};
struct StaticDispatchReceiver_142b32b60Target {};
class StaticDispatchReceiver_142b32b60 : public StaticDispatchReceiver_142b32b60State, public StaticDispatchReceiver_142b32b60Target {
public:
    void fl_text_TextField_selectableSet(void* event);
};

extern void (StaticDispatchReceiver_142b32b60::*AS3_ThunkFunc1_Method_4)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_88() {
    AS3_ThunkFunc1_Method_4 = &StaticDispatchReceiver_142b32b60::fl_text_TextField_selectableSet;
}
}   // namespace f4m_142b32b60

// @f4 0x142b32b80
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField,50,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_text_textfield.cpp:213
namespace f4m_142b32b90 {
struct StaticDispatchReceiver_142b32b90State {};
struct StaticDispatchReceiver_142b32b90Target {};
class StaticDispatchReceiver_142b32b90 : public StaticDispatchReceiver_142b32b90State, public StaticDispatchReceiver_142b32b90Target {
public:
    void fl_text_TextField_sharpnessSet(void* event);
};

extern void (StaticDispatchReceiver_142b32b90::*AS3_ThunkFunc1_Method_6)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_89() {
    AS3_ThunkFunc1_Method_6 = &StaticDispatchReceiver_142b32b90::fl_text_TextField_sharpnessSet;
}
}   // namespace f4m_142b32b90

// @f4 0x142b32bb0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField,52,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_text::StyleSheet *>   as3_obj_text_textfield.cpp:215
namespace f4m_142b32bc0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_text_TextField_styleSheetSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_35)();

// stores a pointer to member
void init_Method_90()
{
    AS3_ThunkFunc1_Method_35 = &PmfOwner::fl_text_TextField_styleSheetSet;
}
}   // namespace f4m_142b32bc0

// @f4 0x142b32be0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField,54,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &>::Method''   as3_obj_text_textfield.cpp:217
namespace f4m_142b32bf0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_text_TextField_textSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_36)();

// stores a pointer to member
void init_Method_91()
{
    AS3_ThunkFunc1_Method_36 = &PmfOwner::fl_text_TextField_textSet;
}
}   // namespace f4m_142b32bf0

// @f4 0x142b32c10
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField,56,Scaleform::GFx::AS3::Value const ,unsigned long>::Method''   as3_obj_text_textfield.cpp:219
namespace f4m_142b32c20 {
struct StaticDispatchReceiver_142b32c20State {};
struct StaticDispatchReceiver_142b32c20Target {};
class StaticDispatchReceiver_142b32c20 : public StaticDispatchReceiver_142b32c20State, public StaticDispatchReceiver_142b32c20Target {
public:
    void fl_text_TextField_textColorSet(void* event);
};

extern void (StaticDispatchReceiver_142b32c20::*AS3_ThunkFunc1_Method_10)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_92() {
    AS3_ThunkFunc1_Method_10 = &StaticDispatchReceiver_142b32c20::fl_text_TextField_textColorSet;
}
}   // namespace f4m_142b32c20

// @f4 0x142b32c40
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField,60,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_text_textfield.cpp:223
namespace f4m_142b32c50 {
struct StaticDispatchReceiver_142b32c50State {};
struct StaticDispatchReceiver_142b32c50Target {};
class StaticDispatchReceiver_142b32c50 : public StaticDispatchReceiver_142b32c50State, public StaticDispatchReceiver_142b32c50Target {
public:
    void fl_text_TextField_thicknessSet(void* event);
};

extern void (StaticDispatchReceiver_142b32c50::*AS3_ThunkFunc1_Method_12)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_93() {
    AS3_ThunkFunc1_Method_12 = &StaticDispatchReceiver_142b32c50::fl_text_TextField_thicknessSet;
}
}   // namespace f4m_142b32c50

// @f4 0x142b32c70
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField,62,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &>::Method''   as3_obj_text_textfield.cpp:225
namespace f4m_142b32c80 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_text_TextField_typeSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_37)();

// stores a pointer to member
void init_Method_94()
{
    AS3_ThunkFunc1_Method_37 = &PmfOwner::fl_text_TextField_typeSet;
}
}   // namespace f4m_142b32c80

// @f4 0x142b32ca0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField,64,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_text_textfield.cpp:227
namespace f4m_142b32cb0 {
struct StaticDispatchReceiver_142b32cb0State {};
struct StaticDispatchReceiver_142b32cb0Target {};
class StaticDispatchReceiver_142b32cb0 : public StaticDispatchReceiver_142b32cb0State, public StaticDispatchReceiver_142b32cb0Target {
public:
    void fl_text_TextField_useRichTextClipboardSet(void* event);
};

extern void (StaticDispatchReceiver_142b32cb0::*AS3_ThunkFunc1_Method_15)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_95() {
    AS3_ThunkFunc1_Method_15 = &StaticDispatchReceiver_142b32cb0::fl_text_TextField_useRichTextClipboardSet;
}
}   // namespace f4m_142b32cb0

// @f4 0x142b32cd0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField,66,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_text_textfield.cpp:229
namespace f4m_142b32ce0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_text_TextField_wordWrapSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_17)();

// stores a pointer to member
void init_Method_96()
{
    AS3_ThunkFunc1_Method_17 = &PmfOwner::fl_text_TextField_wordWrapSet;
}
}   // namespace f4m_142b32ce0

// @f4 0x142b32d00
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField,67,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &>::Method''   as3_obj_text_textfield.cpp:230
namespace f4m_142b32d10 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_text_TextField_appendText();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_38)();

// stores a pointer to member
void init_Method_97()
{
    AS3_ThunkFunc1_Method_38 = &PmfOwner::fl_text_TextField_appendText;
}
}   // namespace f4m_142b32d10

// @f4 0x142b32d30
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField,68,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle>,long>::Met   as3_obj_text_textfield.cpp:231
namespace f4m_142b32d40 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_text_TextField_getCharBoundaries();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_18)();

// stores a pointer to member
void init_Method_98()
{
    AS3_ThunkFunc1_Method_18 = &PmfOwner::fl_text_TextField_getCharBoundaries;
}
}   // namespace f4m_142b32d40

// @f4 0x142b32d60
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField,70,long,long>::Method''   as3_obj_text_textfield.cpp:233
namespace f4m_142b32d70 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_text_TextField_getFirstCharInParagraph();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_39)();

// stores a pointer to member
void init_Method_99()
{
    AS3_ThunkFunc1_Method_39 = &PmfOwner::fl_text_TextField_getFirstCharInParagraph;
}
}   // namespace f4m_142b32d70

// @f4 0x142b32d90
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField,71,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject>,Sca   as3_obj_text_textfield.cpp:234
namespace f4m_142b32da0 {
struct StaticDispatchReceiver_142b32da0State {};
struct StaticDispatchReceiver_142b32da0Target {};
class StaticDispatchReceiver_142b32da0 : public StaticDispatchReceiver_142b32da0State, public StaticDispatchReceiver_142b32da0Target {
public:
    void fl_text_TextField_getImageReference(void* event);
};

extern void (StaticDispatchReceiver_142b32da0::*AS3_ThunkFunc1_Method_40)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_100() {
    AS3_ThunkFunc1_Method_40 = &StaticDispatchReceiver_142b32da0::fl_text_TextField_getImageReference;
}
}   // namespace f4m_142b32da0

// @f4 0x142b32dc0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField,73,long,long>::Method''   as3_obj_text_textfield.cpp:236
namespace f4m_142b32dd0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_text_TextField_getLineIndexOfChar();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_41)();

// stores a pointer to member
void init_Method_101()
{
    AS3_ThunkFunc1_Method_41 = &PmfOwner::fl_text_TextField_getLineIndexOfChar;
}
}   // namespace f4m_142b32dd0

// @f4 0x142b32df0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField,74,long,long>::Method''   as3_obj_text_textfield.cpp:237
namespace f4m_142b32e00 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_text_TextField_getLineLength();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_42)();

// stores a pointer to member
void init_Method_102()
{
    AS3_ThunkFunc1_Method_42 = &PmfOwner::fl_text_TextField_getLineLength;
}
}   // namespace f4m_142b32e00

// @f4 0x142b32e20
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField,75,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextLineMetrics>,long   as3_obj_text_textfield.cpp:238
namespace f4m_142b32e30 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_text_TextField_getLineMetrics();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_20)();

// stores a pointer to member
void init_Method_103()
{
    AS3_ThunkFunc1_Method_20 = &PmfOwner::fl_text_TextField_getLineMetrics;
}
}   // namespace f4m_142b32e30

// @f4 0x142b32e50
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField,76,long,long>::Method''   as3_obj_text_textfield.cpp:239
namespace f4m_142b32e60 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_text_TextField_getLineOffset();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_43)();

// stores a pointer to member
void init_Method_104()
{
    AS3_ThunkFunc1_Method_43 = &PmfOwner::fl_text_TextField_getLineOffset;
}
}   // namespace f4m_142b32e60

// @f4 0x142b32e80
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField,77,Scaleform::GFx::ASString,long>::Method''   as3_obj_text_textfield.cpp:240
namespace f4m_142b32e90 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_text_TextField_getLineText();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_44)();

// stores a pointer to member
void init_Method_105()
{
    AS3_ThunkFunc1_Method_44 = &PmfOwner::fl_text_TextField_getLineText;
}
}   // namespace f4m_142b32e90

// @f4 0x142b32eb0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField,78,long,long>::Method''   as3_obj_text_textfield.cpp:241
namespace f4m_142b32ec0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_text_TextField_getParagraphLength();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_45)();

// stores a pointer to member
void init_Method_106()
{
    AS3_ThunkFunc1_Method_45 = &PmfOwner::fl_text_TextField_getParagraphLength;
}
}   // namespace f4m_142b32ec0

// @f4 0x142b32ee0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField,80,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &>::Method''   as3_obj_text_textfield.cpp:243
namespace f4m_142b32ef0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_text_TextField_replaceSelectedText();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_46)();

// stores a pointer to member
void init_Method_107()
{
    AS3_ThunkFunc1_Method_46 = &PmfOwner::fl_text_TextField_replaceSelectedText;
}
}   // namespace f4m_142b32ef0

// @f4 0x142b32f10
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField,11,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_text_textfield.cpp:174
namespace f4m_142b32f20 {
struct StaticDispatchReceiver_142b32f20State {};
struct StaticDispatchReceiver_142b32f20Target {};
class StaticDispatchReceiver_142b32f20 : public StaticDispatchReceiver_142b32f20State, public StaticDispatchReceiver_142b32f20Target {
public:
    void fl_text_TextField_borderSet(void* event);
};

extern void (StaticDispatchReceiver_142b32f20::*AS3_ThunkFunc1_Method_8)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_108() {
    AS3_ThunkFunc1_Method_8 = &StaticDispatchReceiver_142b32f20::fl_text_TextField_borderSet;
}
}   // namespace f4m_142b32f20

// @f4 0x142b32f40
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField,13,Scaleform::GFx::AS3::Value const ,unsigned long>::Method''   as3_obj_text_textfield.cpp:176
namespace f4m_142b32f50 {
struct StaticDispatchReceiver_142b32f50State {};
struct StaticDispatchReceiver_142b32f50Target {};
class StaticDispatchReceiver_142b32f50 : public StaticDispatchReceiver_142b32f50State, public StaticDispatchReceiver_142b32f50Target {
public:
    void fl_text_TextField_borderColorSet(void* event);
};

extern void (StaticDispatchReceiver_142b32f50::*AS3_ThunkFunc1_Method_9)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_109() {
    AS3_ThunkFunc1_Method_9 = &StaticDispatchReceiver_142b32f50::fl_text_TextField_borderColorSet;
}
}   // namespace f4m_142b32f50

// @f4 0x142b32f70
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextFormat,1,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &>::Method''   as3_obj_text_textformat.cpp:71
namespace f4m_142b32f80 {
struct StaticDispatchReceiver_142b32f80State {};
struct StaticDispatchReceiver_142b32f80Target {};
class StaticDispatchReceiver_142b32f80 : public StaticDispatchReceiver_142b32f80State, public StaticDispatchReceiver_142b32f80Target {
public:
    void fl_text_TextFormat_alignSet(void* event);
};

extern void (StaticDispatchReceiver_142b32f80::*AS3_ThunkFunc1_Method_47)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_110() {
    AS3_ThunkFunc1_Method_47 = &StaticDispatchReceiver_142b32f80::fl_text_TextFormat_alignSet;
}
}   // namespace f4m_142b32f80

// @f4 0x142b32fa0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextFormat,3,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Value const &>::Method''   as3_obj_text_textformat.cpp:73
namespace f4m_142b32fb0 {
struct StaticDispatchReceiver_142b32fb0State {};
struct StaticDispatchReceiver_142b32fb0Target {};
class StaticDispatchReceiver_142b32fb0 : public StaticDispatchReceiver_142b32fb0State, public StaticDispatchReceiver_142b32fb0Target {
public:
    void fl_text_TextFormat_blockIndentSet(void* event);
};

extern void (StaticDispatchReceiver_142b32fb0::*AS3_ThunkFunc1_Method_48)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_111() {
    AS3_ThunkFunc1_Method_48 = &StaticDispatchReceiver_142b32fb0::fl_text_TextFormat_blockIndentSet;
}
}   // namespace f4m_142b32fb0

// @f4 0x142b32fd0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextFormat,5,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Value const &>::Method''   as3_obj_text_textformat.cpp:75
namespace f4m_142b32fe0 {
struct StaticDispatchReceiver_142b32fe0State {};
struct StaticDispatchReceiver_142b32fe0Target {};
class StaticDispatchReceiver_142b32fe0 : public StaticDispatchReceiver_142b32fe0State, public StaticDispatchReceiver_142b32fe0Target {
public:
    void fl_text_TextFormat_boldSet(void* event);
};

extern void (StaticDispatchReceiver_142b32fe0::*AS3_ThunkFunc1_Method_49)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_112() {
    AS3_ThunkFunc1_Method_49 = &StaticDispatchReceiver_142b32fe0::fl_text_TextFormat_boldSet;
}
}   // namespace f4m_142b32fe0

// @f4 0x142b33000
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextFormat,7,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Value const &>::Method''   as3_obj_text_textformat.cpp:77
namespace f4m_142b33010 {
struct StaticDispatchReceiver_142b33010State {};
struct StaticDispatchReceiver_142b33010Target {};
class StaticDispatchReceiver_142b33010 : public StaticDispatchReceiver_142b33010State, public StaticDispatchReceiver_142b33010Target {
public:
    void fl_text_TextFormat_bulletSet(void* event);
};

extern void (StaticDispatchReceiver_142b33010::*AS3_ThunkFunc1_Method_50)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_113() {
    AS3_ThunkFunc1_Method_50 = &StaticDispatchReceiver_142b33010::fl_text_TextFormat_bulletSet;
}
}   // namespace f4m_142b33010

// @f4 0x142b33030
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextFormat,9,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Value const &>::Method''   as3_obj_text_textformat.cpp:79
namespace f4m_142b33040 {
struct StaticDispatchReceiver_142b33040State {};
struct StaticDispatchReceiver_142b33040Target {};
class StaticDispatchReceiver_142b33040 : public StaticDispatchReceiver_142b33040State, public StaticDispatchReceiver_142b33040Target {
public:
    void fl_text_TextFormat_colorSet(void* event);
};

extern void (StaticDispatchReceiver_142b33040::*AS3_ThunkFunc1_Method_51)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_114() {
    AS3_ThunkFunc1_Method_51 = &StaticDispatchReceiver_142b33040::fl_text_TextFormat_colorSet;
}
}   // namespace f4m_142b33040

// @f4 0x142b33060
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextFormat,17,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Value const &>::Method''   as3_obj_text_textformat.cpp:87
namespace f4m_142b33070 {
struct StaticDispatchReceiver_142b33070State {};
struct StaticDispatchReceiver_142b33070Target {};
class StaticDispatchReceiver_142b33070 : public StaticDispatchReceiver_142b33070State, public StaticDispatchReceiver_142b33070Target {
public:
    void fl_text_TextFormat_kerningSet(void* event);
};

extern void (StaticDispatchReceiver_142b33070::*AS3_ThunkFunc1_Method_52)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_115() {
    AS3_ThunkFunc1_Method_52 = &StaticDispatchReceiver_142b33070::fl_text_TextFormat_kerningSet;
}
}   // namespace f4m_142b33070

// @f4 0x142b33090
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextFormat,19,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Value const &>::Method''   as3_obj_text_textformat.cpp:89
namespace f4m_142b330a0 {
struct StaticDispatchReceiver_142b330a0State {};
struct StaticDispatchReceiver_142b330a0Target {};
class StaticDispatchReceiver_142b330a0 : public StaticDispatchReceiver_142b330a0State, public StaticDispatchReceiver_142b330a0Target {
public:
    void fl_text_TextFormat_leadingSet(void* event);
};

extern void (StaticDispatchReceiver_142b330a0::*AS3_ThunkFunc1_Method_53)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_116() {
    AS3_ThunkFunc1_Method_53 = &StaticDispatchReceiver_142b330a0::fl_text_TextFormat_leadingSet;
}
}   // namespace f4m_142b330a0

// @f4 0x142b330c0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextFormat,21,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Value const &>::Method''   as3_obj_text_textformat.cpp:91
namespace f4m_142b330d0 {
struct StaticDispatchReceiver_142b330d0State {};
struct StaticDispatchReceiver_142b330d0Target {};
class StaticDispatchReceiver_142b330d0 : public StaticDispatchReceiver_142b330d0State, public StaticDispatchReceiver_142b330d0Target {
public:
    void fl_text_TextFormat_leftMarginSet(void* event);
};

extern void (StaticDispatchReceiver_142b330d0::*AS3_ThunkFunc1_Method_54)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_117() {
    AS3_ThunkFunc1_Method_54 = &StaticDispatchReceiver_142b330d0::fl_text_TextFormat_leftMarginSet;
}
}   // namespace f4m_142b330d0

// @f4 0x142b330f0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextFormat,23,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Value const &>::Method''   as3_obj_text_textformat.cpp:93
namespace f4m_142b33100 {
struct StaticDispatchReceiver_142b33100State {};
struct StaticDispatchReceiver_142b33100Target {};
class StaticDispatchReceiver_142b33100 : public StaticDispatchReceiver_142b33100State, public StaticDispatchReceiver_142b33100Target {
public:
    void fl_text_TextFormat_letterSpacingSet(void* event);
};

extern void (StaticDispatchReceiver_142b33100::*AS3_ThunkFunc1_Method_55)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_118() {
    AS3_ThunkFunc1_Method_55 = &StaticDispatchReceiver_142b33100::fl_text_TextFormat_letterSpacingSet;
}
}   // namespace f4m_142b33100

// @f4 0x142b33120
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextFormat,25,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Value const &>::Method''   as3_obj_text_textformat.cpp:95
namespace f4m_142b33130 {
struct StaticDispatchReceiver_142b33130State {};
struct StaticDispatchReceiver_142b33130Target {};
class StaticDispatchReceiver_142b33130 : public StaticDispatchReceiver_142b33130State, public StaticDispatchReceiver_142b33130Target {
public:
    void fl_text_TextFormat_rightMarginSet(void* event);
};

extern void (StaticDispatchReceiver_142b33130::*AS3_ThunkFunc1_Method_56)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_119() {
    AS3_ThunkFunc1_Method_56 = &StaticDispatchReceiver_142b33130::fl_text_TextFormat_rightMarginSet;
}
}   // namespace f4m_142b33130

// @f4 0x142b33150
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextFormat,27,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Value const &>::Method''   as3_obj_text_textformat.cpp:97
namespace f4m_142b33160 {
struct StaticDispatchReceiver_142b33160State {};
struct StaticDispatchReceiver_142b33160Target {};
class StaticDispatchReceiver_142b33160 : public StaticDispatchReceiver_142b33160State, public StaticDispatchReceiver_142b33160Target {
public:
    void fl_text_TextFormat_sizeSet(void* event);
};

extern void (StaticDispatchReceiver_142b33160::*AS3_ThunkFunc1_Method_57)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_120() {
    AS3_ThunkFunc1_Method_57 = &StaticDispatchReceiver_142b33160::fl_text_TextFormat_sizeSet;
}
}   // namespace f4m_142b33160

// @f4 0x142b33180
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextFormat,29,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl::Array *>::Method'   as3_obj_text_textformat.cpp:99
namespace f4m_142b33190 {
struct StaticDispatchReceiver_142b33190State {};
struct StaticDispatchReceiver_142b33190Target {};
class StaticDispatchReceiver_142b33190 : public StaticDispatchReceiver_142b33190State, public StaticDispatchReceiver_142b33190Target {
public:
    void fl_text_TextFormat_tabStopsSet(void* event);
};

extern void (StaticDispatchReceiver_142b33190::*AS3_ThunkFunc1_Method_58)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_121() {
    AS3_ThunkFunc1_Method_58 = &StaticDispatchReceiver_142b33190::fl_text_TextFormat_tabStopsSet;
}
}   // namespace f4m_142b33190

// @f4 0x142b331b0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextFormat,31,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &>::Method''   as3_obj_text_textformat.cpp:101
namespace f4m_142b331c0 {
struct StaticDispatchReceiver_142b331c0State {};
struct StaticDispatchReceiver_142b331c0Target {};
class StaticDispatchReceiver_142b331c0 : public StaticDispatchReceiver_142b331c0State, public StaticDispatchReceiver_142b331c0Target {
public:
    void fl_text_TextFormat_targetSet(void* event);
};

extern void (StaticDispatchReceiver_142b331c0::*AS3_ThunkFunc1_Method_59)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_122() {
    AS3_ThunkFunc1_Method_59 = &StaticDispatchReceiver_142b331c0::fl_text_TextFormat_targetSet;
}
}   // namespace f4m_142b331c0

// @f4 0x142b331e0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextFormat,33,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Value const &>::Method''   as3_obj_text_textformat.cpp:103
namespace f4m_142b331f0 {
struct StaticDispatchReceiver_142b331f0State {};
struct StaticDispatchReceiver_142b331f0Target {};
class StaticDispatchReceiver_142b331f0 : public StaticDispatchReceiver_142b331f0State, public StaticDispatchReceiver_142b331f0Target {
public:
    void fl_text_TextFormat_underlineSet(void* event);
};

extern void (StaticDispatchReceiver_142b331f0::*AS3_ThunkFunc1_Method_60)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_123() {
    AS3_ThunkFunc1_Method_60 = &StaticDispatchReceiver_142b331f0::fl_text_TextFormat_underlineSet;
}
}   // namespace f4m_142b331f0

// @f4 0x142b33210
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextFormat,35,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &>::Method''   as3_obj_text_textformat.cpp:105
namespace f4m_142b33220 {
struct StaticDispatchReceiver_142b33220State {};
struct StaticDispatchReceiver_142b33220Target {};
class StaticDispatchReceiver_142b33220 : public StaticDispatchReceiver_142b33220State, public StaticDispatchReceiver_142b33220Target {
public:
    void fl_text_TextFormat_urlSet(void* event);
};

extern void (StaticDispatchReceiver_142b33220::*AS3_ThunkFunc1_Method_61)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_124() {
    AS3_ThunkFunc1_Method_61 = &StaticDispatchReceiver_142b33220::fl_text_TextFormat_urlSet;
}
}   // namespace f4m_142b33220

// @f4 0x142b33240
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextFormat,11,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &>::Method''   as3_obj_text_textformat.cpp:81
namespace f4m_142b33250 {
struct StaticDispatchReceiver_142b33250State {};
struct StaticDispatchReceiver_142b33250Target {};
class StaticDispatchReceiver_142b33250 : public StaticDispatchReceiver_142b33250State, public StaticDispatchReceiver_142b33250Target {
public:
    void fl_text_TextFormat_fontSet(void* event);
};

extern void (StaticDispatchReceiver_142b33250::*AS3_ThunkFunc1_Method_62)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_125() {
    AS3_ThunkFunc1_Method_62 = &StaticDispatchReceiver_142b33250::fl_text_TextFormat_fontSet;
}
}   // namespace f4m_142b33250

// @f4 0x142b33270
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextFormat,13,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Value const &>::Method''   as3_obj_text_textformat.cpp:83
namespace f4m_142b33280 {
struct StaticDispatchReceiver_142b33280State {};
struct StaticDispatchReceiver_142b33280Target {};
class StaticDispatchReceiver_142b33280 : public StaticDispatchReceiver_142b33280State, public StaticDispatchReceiver_142b33280Target {
public:
    void fl_text_TextFormat_indentSet(void* event);
};

extern void (StaticDispatchReceiver_142b33280::*AS3_ThunkFunc1_Method_63)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_126() {
    AS3_ThunkFunc1_Method_63 = &StaticDispatchReceiver_142b33280::fl_text_TextFormat_indentSet;
}
}   // namespace f4m_142b33280

// @f4 0x142b332a0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextFormat,15,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Value const &>::Method''   as3_obj_text_textformat.cpp:85
namespace f4m_142b332b0 {
struct StaticDispatchReceiver_142b332b0State {};
struct StaticDispatchReceiver_142b332b0Target {};
class StaticDispatchReceiver_142b332b0 : public StaticDispatchReceiver_142b332b0State, public StaticDispatchReceiver_142b332b0Target {
public:
    void fl_text_TextFormat_italicSet(void* event);
};

extern void (StaticDispatchReceiver_142b332b0::*AS3_ThunkFunc1_Method_64)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_127() {
    AS3_ThunkFunc1_Method_64 = &StaticDispatchReceiver_142b332b0::fl_text_TextFormat_italicSet;
}
}   // namespace f4m_142b332b0

// @f4 0x142b332d0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot,3,Scaleform::GFx::ASString,bool>::Method''   as3_obj_text_textsnapshot.cpp:140
namespace f4m_142b332e0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_text_TextSnapshot_getSelectedText();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_65)();

// stores a pointer to member
void init_Method_128()
{
    AS3_ThunkFunc1_Method_65 = &PmfOwner::fl_text_TextSnapshot_getSelectedText;
}
}   // namespace f4m_142b332e0

// @f4 0x142b33300
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot,7,Scaleform::GFx::AS3::Value const ,unsigned long>::Method''   as3_obj_text_textsnapshot.cpp:144
namespace f4m_142b33310 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_text_TextSnapshot_setSelectColor();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_23)();

// stores a pointer to member
void init_Method_129()
{
    AS3_ThunkFunc1_Method_23 = &PmfOwner::fl_text_TextSnapshot_setSelectColor;
}
}   // namespace f4m_142b33310

// @f4 0x142b33330
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_text::StyleSheet,4,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &,Scaleform::GFx::AS3::   as3_obj_text_stylesheet.cpp:221
namespace f4m_142b33340 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_text_StyleSheet_setStyle();
};

extern void (PmfOwner::*AS3_ThunkFunc2_Method_3)();

// stores a pointer to member
void init_Method_130()
{
    AS3_ThunkFunc2_Method_3 = &PmfOwner::fl_text_StyleSheet_setStyle;
}
}   // namespace f4m_142b33340

// @f4 0x142b33360
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_text::TextField,69,long,double,double>::Method''   as3_obj_text_textfield.cpp:232
namespace f4m_142b33370 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_text_TextField_getCharIndexAtPoint();
};

extern void (PmfOwner::*AS3_ThunkFunc2_Method_4)();

// stores a pointer to member
void init_Method_131()
{
    AS3_ThunkFunc2_Method_4 = &PmfOwner::fl_text_TextField_getCharIndexAtPoint;
}
}   // namespace f4m_142b33370

// @f4 0x142b33390
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_text::TextField,72,long,double,double>::Method''   as3_obj_text_textfield.cpp:235
namespace f4m_142b333a0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_text_TextField_getLineIndexAtPoint();
};

extern void (PmfOwner::*AS3_ThunkFunc2_Method_5)();

// stores a pointer to member
void init_Method_132()
{
    AS3_ThunkFunc2_Method_5 = &PmfOwner::fl_text_TextField_getLineIndexAtPoint;
}
}   // namespace f4m_142b333a0

// @f4 0x142b333c0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_text::TextField,79,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_text::TextFormat>,long,long   as3_obj_text_textfield.cpp:242
namespace f4m_142b333d0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_text_TextField_getTextFormat();
};

extern void (PmfOwner::*AS3_ThunkFunc2_Method_2)();

// stores a pointer to member
void init_Method_133()
{
    AS3_ThunkFunc2_Method_2 = &PmfOwner::fl_text_TextField_getTextFormat;
}
}   // namespace f4m_142b333d0

// @f4 0x142b333f0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_text::TextField,82,Scaleform::GFx::AS3::Value const ,long,long>::Method''   as3_obj_text_textfield.cpp:245
namespace f4m_142b33400 {
struct StaticDispatchReceiver_142b33400State {};
struct StaticDispatchReceiver_142b33400Target {};
class StaticDispatchReceiver_142b33400 : public StaticDispatchReceiver_142b33400State, public StaticDispatchReceiver_142b33400Target {
public:
    void fl_text_TextField_setSelection(void* event);
};

extern void (StaticDispatchReceiver_142b33400::*AS3_ThunkFunc2_Method)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_134() {
    AS3_ThunkFunc2_Method = &StaticDispatchReceiver_142b33400::fl_text_TextField_setSelection;
}
}   // namespace f4m_142b33400

// @f4 0x142b33420
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot,2,bool,long,long>::Method''   as3_obj_text_textsnapshot.cpp:139
namespace f4m_142b33430 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_text_TextSnapshot_getSelected();
};

extern void (PmfOwner::*AS3_ThunkFunc2_Method_6)();

// stores a pointer to member
void init_Method_135()
{
    AS3_ThunkFunc2_Method_6 = &PmfOwner::fl_text_TextSnapshot_getSelected;
}
}   // namespace f4m_142b33430

// @f4 0x142b33450
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot,5,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Array>,long,long>::Metho   as3_obj_text_textsnapshot.cpp:142
namespace f4m_142b33460 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_text_TextSnapshot_getTextRunInfo();
};

extern void (PmfOwner::*AS3_ThunkFunc2_Method_7)();

// stores a pointer to member
void init_Method_136()
{
    AS3_ThunkFunc2_Method_7 = &PmfOwner::fl_text_TextSnapshot_getTextRunInfo;
}
}   // namespace f4m_142b33460

// @f4 0x142b33480
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc3<Scaleform::GFx::AS3::Instances::fl_text::TextField,81,Scaleform::GFx::AS3::Value const ,long,long,Scaleform::GFx::ASString const &>::Method''   as3_obj_text_textfield.cpp:244
namespace f4m_142b33490 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_text_TextField_replaceText();
};

extern void (PmfOwner::*AS3_ThunkFunc3_Method_2)();

// stores a pointer to member
void init_Method_137()
{
    AS3_ThunkFunc3_Method_2 = &PmfOwner::fl_text_TextField_replaceText;
}
}   // namespace f4m_142b33490

// @f4 0x142b334b0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc3<Scaleform::GFx::AS3::Instances::fl_text::TextField,83,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_text::TextFormat *,   as3_obj_text_textfield.cpp:246
namespace f4m_142b334c0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_text_TextField_setTextFormat();
};

extern void (PmfOwner::*AS3_ThunkFunc3_Method_3)();

// stores a pointer to member
void init_Method_138()
{
    AS3_ThunkFunc3_Method_3 = &PmfOwner::fl_text_TextField_setTextFormat;
}
}   // namespace f4m_142b334c0

// @f4 0x142b334e0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc3<Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot,1,long,long,Scaleform::GFx::ASString const &,bool>::Method''   as3_obj_text_textsnapshot.cpp:138
namespace f4m_142b334f0 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_text_TextSnapshot_findText();
};

extern void (PmfOwner::*AS3_ThunkFunc3_Method_4)();

// stores a pointer to member
void init_Method_139()
{
    AS3_ThunkFunc3_Method_4 = &PmfOwner::fl_text_TextSnapshot_findText;
}
}   // namespace f4m_142b334f0

// @f4 0x142b33510
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc3<Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot,4,Scaleform::GFx::ASString,long,long,bool>::Method''   as3_obj_text_textsnapshot.cpp:141
namespace f4m_142b33520 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_text_TextSnapshot_getText();
};

extern void (PmfOwner::*AS3_ThunkFunc3_Method_5)();

// stores a pointer to member
void init_Method_140()
{
    AS3_ThunkFunc3_Method_5 = &PmfOwner::fl_text_TextSnapshot_getText;
}
}   // namespace f4m_142b33520

// @f4 0x142b33540
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc3<Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot,6,double,double,double,double>::Method''   as3_obj_text_textsnapshot.cpp:143
namespace f4m_142b33550 {
class PmfBaseA
{
public:
    int iA;
};

class PmfBaseB
{
public:
    int iB;
};

// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void fl_text_TextSnapshot_hitTestTextNearPos();
};

extern void (PmfOwner::*AS3_ThunkFunc3_Method_6)();

// stores a pointer to member
void init_Method_141()
{
    AS3_ThunkFunc3_Method_6 = &PmfOwner::fl_text_TextSnapshot_hitTestTextNearPos;
}
}   // namespace f4m_142b33550

// @f4 0x142b33570
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc3<Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot,8,Scaleform::GFx::AS3::Value const ,long,long,bool>::Method''   as3_obj_text_textsnapshot.cpp:145
namespace f4m_142b33580 {
struct StaticDispatchReceiver_142b33580State {};
struct StaticDispatchReceiver_142b33580Target {};
class StaticDispatchReceiver_142b33580 : public StaticDispatchReceiver_142b33580State, public StaticDispatchReceiver_142b33580Target {
public:
    void fl_text_TextSnapshot_setSelected(void* event);
};

extern void (StaticDispatchReceiver_142b33580::*AS3_ThunkFunc3_Method)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_142() {
    AS3_ThunkFunc3_Method = &StaticDispatchReceiver_142b33580::fl_text_TextSnapshot_setSelected;
}
}   // namespace f4m_142b33580
