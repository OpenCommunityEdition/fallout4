#include "f4_common.h"
#include <stdint.h>
#include <type_traits>
#include <atomic>
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <math.h>
#include <new>
#include <string.h>

// @f4 0x1423bd4a0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D,11,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D> >::Func   as3_marshalling.h:2626
namespace f4m_1423bd4b0 {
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

extern LookupFn AS3_ThunkFunc0_Method;
extern int32_t DAT_146592788;

void AS3_Value_AssignUnsafe(void* target, RefObject* obj);
void AS3_RefCountBaseGC_ReleaseInternal(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        AS3_RefCountBaseGC_ReleaseInternal(obj);
    }
}

void AS3_ThunkFunc0_Func(void* unused, Context* ctx, Holder* holder, void* target)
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
    AS3_ThunkFunc0_Method(holder->unk10 + DAT_146592788, &l.obj);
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
}   // namespace f4m_1423bd4b0

// @f4 0x1423bd550
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle,4,double>::Func   as3_marshalling.h:2626
namespace f4m_1423bd560 {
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
void CallNumberMethodThunk_1423bd560(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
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
}   // namespace f4m_1423bd560

// @f4 0x1423bd5c0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Point,7,Scaleform::GFx::ASString>::Func   as3_marshalling.h:2626
namespace f4m_1423bd5d0 {
extern void (*AS3_ThunkFunc0_Method_3)(void* target, void* slot);
extern int32_t DAT_146592ba8;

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

void AS3_ThunkFunc0_Func_2(void* owner, SceneObject* object, AnimationContext* context, void* target) {
    char* anchor = context->anchor;
    Frame frame;
    frame.object = object;
    frame.target = target;
    frame.ref = &frame.object->node->attachment->object;
    ++frame.ref->refCount;
    AS3_ThunkFunc0_Method_3(anchor + DAT_146592ba8, &frame.ref);
    if (!frame.object->visible)
        AS3_Value_AssignUnsafe_2(frame.target, &frame.ref);
    frame.ref->Release();
}
}   // namespace f4m_1423bd5d0

// @f4 0x1423bd630
// Scaleform::GFx::AS3::ThunkFunc3<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D,19,Scaleform::GFx::AS3::Value const ,double,double,double>::Func   as3_marshalling.h:2671
namespace f4m_1423bd640 {
struct AS3Value_1423bd640 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;
};

struct CheckResult_1423bd640 {
    bool ok;
};

extern "C" {
double GFx_NumberUtil_NaN();
CheckResult_1423bd640* AS3_Value_Convert2Number(const AS3Value_1423bd640* self, CheckResult_1423bd640* out, double& v);
}

struct ThunkInfo_1423bd640 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_1423bd640 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_1423bd640 {
    void (*fn)(void*, AS3Value_1423bd640&, double, double, double);
    int32_t adj;
};

extern "C" MemberFnPtr_1423bd640 AS3_ThunkFunc3_Method;

struct UnboxArgV0_1423bd640 {
    VM_1423bd640* vm;
    AS3Value_1423bd640* result;

    UnboxArgV0_1423bd640(VM_1423bd640& v, AS3Value_1423bd640& r) : vm(&v), result(&r) {}
};

struct UnboxArgV1_1423bd640 : public UnboxArgV0_1423bd640 {
    double v1;

    UnboxArgV1_1423bd640(VM_1423bd640& vm, AS3Value_1423bd640& r, uint32_t argc, const AS3Value_1423bd640* argv, double def)
        : UnboxArgV0_1423bd640(vm, r), v1(def) {
        if (argc > 0) {
            CheckResult_1423bd640 cr;
            AS3_Value_Convert2Number(&argv[0], &cr, v1);
        }
    }
};

struct UnboxArgV2_1423bd640 : public UnboxArgV1_1423bd640 {
    double v2;

    UnboxArgV2_1423bd640(VM_1423bd640& vm, AS3Value_1423bd640& r, uint32_t argc, const AS3Value_1423bd640* argv, double def1, double def2)
        : UnboxArgV1_1423bd640(vm, r, argc, argv, def1), v2(def2) {
        if (!vm.ExceptionThrown && argc > 1) {
            CheckResult_1423bd640 cr;
            AS3_Value_Convert2Number(&argv[1], &cr, v2);
        }
    }
};

struct UnboxArgV3_1423bd640 : public UnboxArgV2_1423bd640 {
    double v3;

    UnboxArgV3_1423bd640(VM_1423bd640& vm, AS3Value_1423bd640& r, uint32_t argc, const AS3Value_1423bd640* argv, double def1, double def2, double def3)
        : UnboxArgV2_1423bd640(vm, r, argc, argv, def1, def2), v3(def3) {
        if (!vm.ExceptionThrown && argc > 2) {
            CheckResult_1423bd640 cr;
            AS3_Value_Convert2Number(&argv[2], &cr, v3);
        }
    }
};

// src: PC_PDB_2019 0x1423bd640
void AS3_ThunkFunc3_Func(
    const void*,
    VM_1423bd640& vm,
    const ThunkInfo_1423bd640& ti,
    AS3Value_1423bd640& result,
    uint32_t argc,
    const AS3Value_1423bd640* argv
) {
    void* obj = ti.obj;
    double d3 = GFx_NumberUtil_NaN();
    double d2 = GFx_NumberUtil_NaN();
    double d1 = GFx_NumberUtil_NaN();
    UnboxArgV3_1423bd640 args(vm, result, argc, argv, d1, d2, d3);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc3_Method.adj;
        AS3_ThunkFunc3_Method.fn(self, *args.result, args.v1, args.v2, args.v3);
    }
}
}   // namespace f4m_1423bd640

// @f4 0x1423bd8a0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle,5,Scaleform::GFx::AS3::Value const ,double>::Func   as3_marshalling.h:2636
namespace f4m_1423bd8b0 {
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
extern int DAT_146592c38;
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
        AS3_ThunkFunc1_Method(DAT_146592c38 + base, request.target, request.amount);
    }
}
}   // namespace f4m_1423bd8b0

// @f4 0x1423bd930
// Scaleform::GFx::AS3::ClassTraits::fl_geom::Matrix::MakeClassTraits   as3_obj_geom_matrix.cpp:459
namespace f4m_1423bd940 {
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

extern const void* const DAT_142f0b330[];
extern const void* const DAT_142f0b2b0[];
extern const ObjectDefinition AS3_fl_geom_MatrixCI;

void fl_Object_ctor(MovieRoot*, MovieLoadContext*, const ObjectDefinition*);
void fl_Object_ctor_2(MovieChild*, MovieLoadContext*, const ObjectDefinition*);
void ClassTraits_Traits_SetInstanceTraits(MovieRoot*, MovieChild*);
void AS3_Class_ctor(MovieWrapper*, MovieRoot*);

struct MovieInstance
{
    MovieRoot* root;

    MovieInstance* fl_geom_Matrix_MakeClassTraits(MovieLoadContext* context);
};

MovieInstance* MovieInstance::fl_geom_Matrix_MakeClassTraits(MovieLoadContext* context)
{
    MovieHeap* heap = context->heap;
    MovieRoot* newRoot = static_cast<MovieRoot*>(heap->Allocate(0xd0));
    if (newRoot)
    {
        fl_Object_ctor(newRoot, context, &AS3_fl_geom_MatrixCI);
        newRoot->dispatch = DAT_142f0b330;
    }
    else
        newRoot = nullptr;
    const HeapDispatch* dispatch = heap->dispatch;
    root = newRoot;
    MovieChild* child = static_cast<MovieChild*>(dispatch->allocate(heap, 0xf0, nullptr));
    if (child)
    {
        fl_Object_ctor_2(child, context, &AS3_fl_geom_MatrixCI);
        child->dispatch = DAT_142f0b2b0;
    }
    else
        child = nullptr;
    ClassTraits_Traits_SetInstanceTraits(root, child);

    MovieWrapper* wrapper = static_cast<MovieWrapper*>(heap->Allocate(0x50));
    if (wrapper)
        AS3_Class_ctor(wrapper, root);
    return this;
}
}   // namespace f4m_1423bd940

// @f4 0x1423bda10
// Scaleform::GFx::AS3::ThunkFunc3<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D,20,Scaleform::GFx::AS3::Value const ,double,double,double>::Func   as3_marshalling.h:2671
namespace f4m_1423bda20 {
struct AS3Value_1423bda20 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;
};

struct CheckResult_1423bda20 {
    bool ok;
};

extern "C" {
double GFx_NumberUtil_NaN();
CheckResult_1423bda20* AS3_Value_Convert2Number(const AS3Value_1423bda20* self, CheckResult_1423bda20* out, double& v);
}

struct ThunkInfo_1423bda20 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_1423bda20 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_1423bda20 {
    void (*fn)(void*, AS3Value_1423bda20&, double, double, double);
    int32_t adj;
};

extern "C" MemberFnPtr_1423bda20 AS3_ThunkFunc3_Method_2;

struct UnboxArgV0_1423bda20 {
    VM_1423bda20* vm;
    AS3Value_1423bda20* result;

    UnboxArgV0_1423bda20(VM_1423bda20& v, AS3Value_1423bda20& r) : vm(&v), result(&r) {}
};

struct UnboxArgV1_1423bda20 : public UnboxArgV0_1423bda20 {
    double v1;

    UnboxArgV1_1423bda20(VM_1423bda20& vm, AS3Value_1423bda20& r, uint32_t argc, const AS3Value_1423bda20* argv, double def)
        : UnboxArgV0_1423bda20(vm, r), v1(def) {
        if (argc > 0) {
            CheckResult_1423bda20 cr;
            AS3_Value_Convert2Number(&argv[0], &cr, v1);
        }
    }
};

struct UnboxArgV2_1423bda20 : public UnboxArgV1_1423bda20 {
    double v2;

    UnboxArgV2_1423bda20(VM_1423bda20& vm, AS3Value_1423bda20& r, uint32_t argc, const AS3Value_1423bda20* argv, double def1, double def2)
        : UnboxArgV1_1423bda20(vm, r, argc, argv, def1), v2(def2) {
        if (!vm.ExceptionThrown && argc > 1) {
            CheckResult_1423bda20 cr;
            AS3_Value_Convert2Number(&argv[1], &cr, v2);
        }
    }
};

struct UnboxArgV3_1423bda20 : public UnboxArgV2_1423bda20 {
    double v3;

    UnboxArgV3_1423bda20(VM_1423bda20& vm, AS3Value_1423bda20& r, uint32_t argc, const AS3Value_1423bda20* argv, double def1, double def2, double def3)
        : UnboxArgV2_1423bda20(vm, r, argc, argv, def1, def2), v3(def3) {
        if (!vm.ExceptionThrown && argc > 2) {
            CheckResult_1423bda20 cr;
            AS3_Value_Convert2Number(&argv[2], &cr, v3);
        }
    }
};

// src: PC_PDB_2019 0x1423bda20
void AS3_ThunkFunc3_Func_2(
    const void*,
    VM_1423bda20& vm,
    const ThunkInfo_1423bda20& ti,
    AS3Value_1423bda20& result,
    uint32_t argc,
    const AS3Value_1423bda20* argv
) {
    void* obj = ti.obj;
    double d3 = GFx_NumberUtil_NaN();
    double d2 = GFx_NumberUtil_NaN();
    double d1 = GFx_NumberUtil_NaN();
    UnboxArgV3_1423bda20 args(vm, result, argc, argv, d1, d2, d3);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc3_Method_2.adj;
        AS3_ThunkFunc3_Method_2.fn(self, *args.result, args.v1, args.v2, args.v3);
    }
}
}   // namespace f4m_1423bda20

// @f4 0x1423bdb40
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle,6,double>::Func   as3_marshalling.h:2626
namespace f4m_1423bdb50 {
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
void CallNumberMethodThunk_1423bdb50(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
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
}   // namespace f4m_1423bdb50

// @f4 0x1423bdc60
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle,7,Scaleform::GFx::AS3::Value const ,double>::Func   as3_marshalling.h:2636
namespace f4m_1423bdc70 {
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
extern int DAT_146592c58;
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
        AS3_ThunkFunc1_Method_2(DAT_146592c58 + base, request.target, request.amount);
    }
}
}   // namespace f4m_1423bdc70

// @f4 0x1423bdf00
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle,8,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Point> >::Func   as3_marshalling.h:2626
namespace f4m_1423bdf10 {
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

extern LookupFn AS3_ThunkFunc0_Method_5;
extern int32_t DAT_146592c68;

void AS3_Value_AssignUnsafe(void* target, RefObject* obj);
void AS3_RefCountBaseGC_ReleaseInternal(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        AS3_RefCountBaseGC_ReleaseInternal(obj);
    }
}

void AS3_ThunkFunc0_Func_3(void* unused, Context* ctx, Holder* holder, void* target)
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
    AS3_ThunkFunc0_Method_5(holder->unk10 + DAT_146592c68, &l.obj);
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
}   // namespace f4m_1423bdf10

// @f4 0x1423be2c0
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D,23,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_vec::Vector_double *,Scaleform::GFx::AS3::Inst   as3_marshalling.h:2653
namespace f4m_1423be2d0 {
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

extern int32_t DAT_1465929e8;
extern void (*AS3_ThunkFunc2_Method)(uint8_t*, uint64_t, uint64_t, uint64_t);

void AS3_ThunkFunc2_Func(void* context, Object* object, Source* source, uint64_t value, int32_t count, uint64_t extra)
{
    uint8_t* data = source->unknown010;
    Result result;
    Aux aux = {};
    AS3_UnboxArgV2_ctor(&result, object, value, count, extra, &aux);
    if (object->unknown0a8 != 0)
        return;
    AS3_ThunkFunc2_Method(data + DAT_1465929e8, result.unknown008, result.unknown010, result.unknown018);
}
}   // namespace f4m_1423be2d0

// @f4 0x1423be3f0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle,10,double>::Func   as3_marshalling.h:2626
namespace f4m_1423be400 {
struct NumericCallContext;
struct NumericCallArguments {
    void* values;
    uint32_t count;
    void* receiver;
};
struct NumericCallResult;
// src: modding community; AS3 values use a number or a pair of object references.
union NumericPayload {
    double number;
    struct { void* first; void* second; } objects;
};
struct NumericCallResult {
    uint32_t flags;
    void* typeInfo;
    NumericPayload payload;
};

extern double GFx_NumberUtil_NaN();
extern void (*AS3_ThunkFunc0_Method_6)(void* receiver, double* value);
extern int32_t DAT_146592c88;

struct NumericInvocation {
    NumericCallContext* context;
    NumericCallResult* output;
    double value;
    NumericInvocation(NumericCallContext* context, NumericCallResult* output)
        : context(context), output(output), value(GFx_NumberUtil_NaN()) {}
};

// src: reasoned name; invokes a numeric binding and stores its result when the context allows it.
void InvokeBoundNumericValue(void* environment, NumericCallContext* context,
                            const NumericCallArguments* arguments, NumericCallResult* output)
{
    (void)environment;
    void* receiver = arguments->receiver;
    NumericInvocation invocation(context, output);
    AS3_ThunkFunc0_Method_6(static_cast<char*>(receiver) + DAT_146592c88, &invocation.value);
    if (!reinterpret_cast<const uint8_t*>(invocation.context)[0xa8]) {
        NumericCallResult* result = invocation.output;
        NumericPayload payload;
        payload.number = invocation.value;
        result->flags = (result->flags & ~0x1bU) | 4U;
        result->payload = payload;
    }
}
}   // namespace f4m_1423be400

// @f4 0x1423be460
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D,24,Scaleform::GFx::AS3::Value const >::Func   as3_marshalling.h:2626
namespace f4m_1423be470 {
extern int DAT_1465929f8;
extern void (*AS3_ThunkFunc0_Method_7)(void*, void*);

void AS3_ThunkFunc0_Func_4(void* apA, void* apB, char* apC, void* apD)
{
	AS3_ThunkFunc0_Method_7(*reinterpret_cast<char**>(apC + 0x10) + DAT_1465929f8, apD);
}
}   // namespace f4m_1423be470

// @f4 0x1423be5e0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle,11,Scaleform::GFx::AS3::Value const ,double>::Func   as3_marshalling.h:2636
namespace f4m_1423be5f0 {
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
extern int DAT_146592c98;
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
        AS3_ThunkFunc1_Method_3(DAT_146592c98 + base, request.target, request.amount);
    }
}
}   // namespace f4m_1423be5f0

// @f4 0x1423be670
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D,18,Scaleform::GFx::AS3::Value const >::Func   as3_marshalling.h:2626
namespace f4m_1423be680 {
extern int DAT_1465927f8;
extern void (*AS3_ThunkFunc0_Method_8)(void*, void*);

void AS3_ThunkFunc0_Func_5(void* apA, void* apB, char* apC, void* apD)
{
	AS3_ThunkFunc0_Method_8(*reinterpret_cast<char**>(apC + 0x10) + DAT_1465927f8, apD);
}
}   // namespace f4m_1423be680

// @f4 0x1423be690
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle,12,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Point> >::Func   as3_marshalling.h:2626
namespace f4m_1423be6a0 {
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

extern LookupFn AS3_ThunkFunc0_Method_9;
extern int32_t DAT_146592ca8;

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
    AS3_ThunkFunc0_Method_9(holder->unk10 + DAT_146592ca8, &l.obj);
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
}   // namespace f4m_1423be6a0

// @f4 0x1423be740
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D,19,double>::Func   as3_marshalling.h:2626
namespace f4m_1423be750 {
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

extern NumberSetterMethod AS3_ThunkFunc0_Method_10;
double GFx_NumberUtil_NaN(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_1423be750(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = GFx_NumberUtil_NaN(context);
    (object->*AS3_ThunkFunc0_Method_10)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423be750

// @f4 0x1423be920
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D,20,Scaleform::GFx::AS3::Value const >::Func   as3_marshalling.h:2626
namespace f4m_1423be930 {
extern int DAT_146592818;
extern void (*AS3_ThunkFunc0_Method_11)(void*, void*);

void AS3_ThunkFunc0_Func_7(void* apA, void* apB, char* apC, void* apD)
{
	AS3_ThunkFunc0_Method_11(*reinterpret_cast<char**>(apC + 0x10) + DAT_146592818, apD);
}
}   // namespace f4m_1423be930

// @f4 0x1423be940
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle,14,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle> >::Func   as3_marshalling.h:2626
namespace f4m_1423be950 {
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

extern LookupFn AS3_ThunkFunc0_Method_12;
extern int32_t DAT_146592cc8;

void AS3_Value_AssignUnsafe(void* target, RefObject* obj);
void AS3_RefCountBaseGC_ReleaseInternal(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        AS3_RefCountBaseGC_ReleaseInternal(obj);
    }
}

void AS3_ThunkFunc0_Func_8(void* unused, Context* ctx, Holder* holder, void* target)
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
    AS3_ThunkFunc0_Method_12(holder->unk10 + DAT_146592cc8, &l.obj);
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
}   // namespace f4m_1423be950

// @f4 0x1423beb60
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D,21,Scaleform::GFx::AS3::Value const ,double>::Func   as3_marshalling.h:2636
namespace f4m_1423beb70 {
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
extern int DAT_146592828;
extern void (*AS3_ThunkFunc1_Method_4)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void AS3_ThunkFunc1_Func_4(void* first, Object* object, Source* source, void* target, uint32_t count, void* context)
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
        AS3_ThunkFunc1_Method_4(DAT_146592828 + base, request.target, request.amount);
    }
}
}   // namespace f4m_1423beb70

// @f4 0x1423befd0
// Scaleform::GFx::AS3::ClassTraits::fl_geom::Transform::MakeClassTraits   as3_obj_geom_transform.cpp:544
namespace f4m_1423befe0 {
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
extern const ClassInfo AS3_fl_geom_TransformCI;
extern const void* const DAT_142f0ba30[];
extern const void* const DAT_142f0b9b0[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_geom {
class Transform
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    Transform(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor(this, vm, ci);
        vtable = DAT_142f0ba30;
    }
    static Pickable<Transform> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_geom {
class Transform
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    Transform(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor_2(this, vm, ci);
        vtable = DAT_142f0b9b0;
    }
};
}}

namespace Classes { namespace fl_geom {
class Transform;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f090f0 (TypeInfo "Transform", package "flash.geom"; its factory slot is this function)
Pickable<ClassTraits::fl_geom::Transform> ClassTraits::fl_geom::Transform::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<Transform> ctr(new (mh) Transform(vm, AS3_fl_geom_TransformCI));
    Pickable<InstanceTraits::fl_geom::Transform> itr(new (mh) InstanceTraits::fl_geom::Transform(vm, AS3_fl_geom_TransformCI));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_1423befe0

// @f4 0x1423bf0b0
// Scaleform::GFx::AS3::ClassTraits::fl_geom::Point::MakeClassTraits   as3_obj_geom_point.cpp:288
namespace f4m_1423bf0c0 {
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

extern char AS3_fl_geom_PointCI;
extern char DAT_142f0b4b0;
extern char DAT_142f0b430;
extern char DAT_142f0b510;

void fl_Object_ctor(SubObject* object, ConstructionParams* params, void* baseTable);
void fl_Object_ctor_2(SubObject* object, ConstructionParams* params, void* baseTable);
void ClassTraits_Traits_SetInstanceTraits(SubObject* primary, SubObject* secondary);
void AS3_Class_ctor(SubObject* object, SubObject* primary);

// Builds the primary object and attaches two helper objects to it, all from the caller's allocator.
ObjectHolder fl_geom_Point_MakeClassTraits(ConstructionParams* params)
{
    ObjectAllocator* allocator = params->allocator;

    SubObject* primary = allocator->Allocate(0xd0, 0);
    if (primary) {
        fl_Object_ctor(primary, params, &AS3_fl_geom_PointCI);
        primary->vtable = &DAT_142f0b4b0;
    }
    else
        primary = 0;
    ObjectHolder holder(primary);

    SubObject* secondary = allocator->Allocate(0xf0, 0);
    if (secondary) {
        fl_Object_ctor_2(secondary, params, &AS3_fl_geom_PointCI);
        secondary->vtable = &DAT_142f0b430;
    }
    else
        secondary = 0;
    ClassTraits_Traits_SetInstanceTraits(holder.primary, secondary);

    SubObject* detail = allocator->Allocate(0x50, 0);
    if (detail) {
        AS3_Class_ctor(detail, holder.primary);
        detail->vtable = &DAT_142f0b510;
    }
    return holder;
}
}   // namespace f4m_1423bf0c0

// @f4 0x1423bf290
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D,23,Scaleform::GFx::ASString>::Func   as3_marshalling.h:2626
namespace f4m_1423bf2a0 {
extern void (*AS3_ThunkFunc0_Method_13)(void* target, void* slot);
extern int32_t DAT_146592848;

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

void AS3_ThunkFunc0_Func_9(void* owner, SceneObject* object, AnimationContext* context, void* target) {
    char* anchor = context->anchor;
    Frame frame;
    frame.object = object;
    frame.target = target;
    frame.ref = &frame.object->node->attachment->object;
    ++frame.ref->refCount;
    AS3_ThunkFunc0_Method_13(anchor + DAT_146592848, &frame.ref);
    if (!frame.object->visible)
        AS3_Value_AssignUnsafe_2(frame.target, &frame.ref);
    frame.ref->Release();
}
}   // namespace f4m_1423bf2a0

// @f4 0x1423bf300
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle,17,bool,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *>::Func   as3_marshalling.h:2636
namespace f4m_1423bf310 {
// Bound native method taking one handle argument; the target object derives from two bases, so the stored member
// pointer carries a this adjustment.
struct NativeBaseA_1423bf310
{
    virtual ~NativeBaseA_1423bf310();
};

struct NativeBaseB_1423bf310
{
    virtual ~NativeBaseB_1423bf310();
};

struct NativeTarget_1423bf310 : NativeBaseA_1423bf310, NativeBaseB_1423bf310
{
};

extern void (NativeTarget_1423bf310::*AS3_ThunkFunc1_Method_5)(bool& result, uint64_t handle);

struct CallState_1423bf310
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

struct CallArgs_1423bf310
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget_1423bf310* target;  // 0x10
};

struct ResultValue_1423bf310
{
    bool flag;
    uint64_t extra;

    explicit ResultValue_1423bf310(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot_1423bf310
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue_1423bf310 value;  // 0x10
};

// Temporary argument value; releases what it holds when it goes out of scope.
struct ArgValue_1423bf310;
void AS3_Value_ReleaseWeakRef(ArgValue_1423bf310* value) throw();
void AS3_Value_ReleaseInternal(ArgValue_1423bf310* value) throw();

struct ArgValue_1423bf310
{
    uint32_t type;
    uint64_t data;
    uint64_t handle;
    uint64_t unknown18;

    ArgValue_1423bf310() : type(0), data(0) {}
    ~ArgValue_1423bf310()
    {
        const uint32_t flags = type;
        if ((int)(flags & 0x1F) > 9)
        {
            if ((char)(flags >> 9) & 1)
                AS3_Value_ReleaseWeakRef(this);
            else
                AS3_Value_ReleaseInternal(this);
        }
    }
};

extern const char AS3_fl_geom_RectangleTI[];
void AS3_Impl_CoerceInternal(CallState_1423bf310* state, const char* name, ArgValue_1423bf310* out, void* extra) throw();

// The call keeps its inputs, the returned flag and the argument together.
struct CallContext_1423bf310
{
    CallState_1423bf310* state;
    ResultSlot_1423bf310* out;
    bool result;
    uint64_t handle;
};

void AS3_ThunkFunc1_Func_5(void* self, CallState_1423bf310* state, CallArgs_1423bf310* args, ResultSlot_1423bf310* out,
                   uint32_t argCount, void* extra)
{
    NativeTarget_1423bf310* target = args->target;
    CallContext_1423bf310 context = { state, out, false, 0 };
    if (argCount > 0)
    {
        ArgValue_1423bf310 arg;
        AS3_Impl_CoerceInternal(state, AS3_fl_geom_RectangleTI, &arg, extra);
        context.handle = arg.handle;
    }
    if (!state->failed)
        (target->*AS3_ThunkFunc1_Method_5)(context.result, context.handle);
    if (!context.state->failed)
    {
        ResultSlot_1423bf310* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue_1423bf310(flag);
    }
}
}   // namespace f4m_1423bf310

// @f4 0x1423bf4e0
// Scaleform::GFx::AS3::ClassTraits::fl_geom::PerspectiveProjection::MakeClassTraits   as3_obj_geom_perspectiveprojection.cpp:289
namespace f4m_1423bf4f0 {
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
extern const ClassInfo AS3_fl_geom_PerspectiveProjectionCI;
extern const void* const DAT_142f0b710[];
extern const void* const DAT_142f0b690[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_geom {
class PerspectiveProjection
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    PerspectiveProjection(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor(this, vm, ci);
        vtable = DAT_142f0b710;
    }
    static Pickable<PerspectiveProjection> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_geom {
class PerspectiveProjection
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    PerspectiveProjection(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor_2(this, vm, ci);
        vtable = DAT_142f0b690;
    }
};
}}

namespace Classes { namespace fl_geom {
class PerspectiveProjection;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f08d88 (TypeInfo "PerspectiveProjection", package "flash.geom"; its factory slot is this function)
Pickable<ClassTraits::fl_geom::PerspectiveProjection> ClassTraits::fl_geom::PerspectiveProjection::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<PerspectiveProjection> ctr(new (mh) PerspectiveProjection(vm, AS3_fl_geom_PerspectiveProjectionCI));
    Pickable<InstanceTraits::fl_geom::PerspectiveProjection> itr(new (mh) InstanceTraits::fl_geom::PerspectiveProjection(vm, AS3_fl_geom_PerspectiveProjectionCI));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_1423bf4f0

// @f4 0x1423bf5c0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Transform,0,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::ColorTransform> >::Func   as3_marshalling.h:2626
namespace f4m_1423bf5d0 {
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

extern LookupFn AS3_ThunkFunc0_Method_14;
extern int32_t DAT_146592db8;

void AS3_Value_AssignUnsafe(void* target, RefObject* obj);
void AS3_RefCountBaseGC_ReleaseInternal(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        AS3_RefCountBaseGC_ReleaseInternal(obj);
    }
}

void AS3_ThunkFunc0_Func_10(void* unused, Context* ctx, Holder* holder, void* target)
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
    AS3_ThunkFunc0_Method_14(holder->unk10 + DAT_146592db8, &l.obj);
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
}   // namespace f4m_1423bf5d0

// @f4 0x1423bf670
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle,19,Scaleform::GFx::AS3::Value const ,double,double>::Func   as3_marshalling.h:2653
namespace f4m_1423bf680 {
struct CallContext;

struct Machine
{
    uint8_t executionState[0xa8];
    bool parsing;
};

struct ObjectValue
{
    uint32_t flags;
    void* reference;
    uint8_t* object;
};

struct Value
{
    uint32_t flags;
    void* reference;
    uint64_t payload;
    uint64_t extra;
};

struct CallArguments
{
    Machine* machine;
    CallContext* context;
    double first;
    double second;
};

extern int32_t DAT_146592d18;
extern void (*AS3_ThunkFunc2_Method_2)(void* object, CallContext* context, double first, double second);

double GFx_NumberUtil_NaN();
bool* AS3_Value_Convert2Number(const Value* value, bool* converted, double* result);

void AS3_ThunkFunc2_Func_2(void* binding, Machine* machine, const ObjectValue* receiver, CallContext* context,
                   uint32_t argumentCount, const Value* values)
{
    uint8_t* object = receiver->object;
    double defaultSecond = GFx_NumberUtil_NaN();
    double defaultFirst = GFx_NumberUtil_NaN();
    CallArguments arguments;
    arguments.machine = machine;
    arguments.context = context;
    arguments.first = defaultFirst;
    if (argumentCount > 0)
    {
        bool parsed;
        AS3_Value_Convert2Number(values, &parsed, &arguments.first);
    }

    arguments.second = defaultSecond;
    if (!machine->parsing)
    {
        if (argumentCount > 1)
        {
            bool parsed;
            AS3_Value_Convert2Number(values + 1, &parsed, &arguments.second);
            defaultSecond = arguments.second;
        }
        if (!machine->parsing)
            AS3_ThunkFunc2_Method_2(object + DAT_146592d18, arguments.context, arguments.first, defaultSecond);
    }
}
}   // namespace f4m_1423bf680

// @f4 0x1423bf7f0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle,20,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_geom::Point *>::Func   as3_marshalling.h:2636
namespace f4m_1423bf800 {
extern "C" void AS3_Impl_CoerceInternal(void* manager, void* table, void* out, void* arg);
extern "C" void AS3_Value_ReleaseInternal(void* handle);
extern "C" void AS3_Value_ReleaseWeakRef(void* handle);

extern "C" char AS3_fl_geom_PointTI[];
extern "C" int DAT_146592d28;
extern "C" void (*AS3_ThunkFunc1_Method_6)(void*, void*, void*);

// A value handle filled by the lookup: a type tag followed by object pointers.  src: layout of the released handle
struct Handle {
    int type;       // 0x00
    void* ptr08;    // 0x08
    void* ptr10;    // 0x10
    void* ptr18;    // 0x18
};

// The object that owns the lookup table and the dispatch flag.
struct Manager {
    uint64_t f000, f008, f010, f018, f020, f028, f030, f038;
    uint64_t f040, f048, f050, f058, f060, f068, f070, f078;
    uint64_t f080, f088, f090, f098, f0a0;
    uint8_t dispatchFlag;   // 0xa8
};

// The object holding a pointer to the dispatch table.
struct Holder {
    uint64_t f00, f08;
    void* tableBase;        // 0x10
};

// Looks up a handle, releases it when required, then dispatches to the callback.
void AS3_ThunkFunc1_Func_6(void* unused, Manager* manager, Holder* holder, void* arg4,
                   uint32_t count, void* arg6)
{
    void* base = holder->tableBase;
    Handle handle;
    void* payload = 0;
    if (count > 0) {
        handle.type = 0;
        handle.ptr08 = 0;
        AS3_Impl_CoerceInternal(manager, AS3_fl_geom_PointTI, &handle, arg6);
        int tag = handle.type;
        payload = handle.ptr10;
        if ((tag & 0x1f) > 9) {
            uint8_t releaseFlag = (uint8_t)((uint32_t)tag >> 9);
            if (releaseFlag & 1)
                AS3_Value_ReleaseWeakRef(&handle);
            else
                AS3_Value_ReleaseInternal(&handle);
        }
    }
    if (manager->dispatchFlag == 0)
        AS3_ThunkFunc1_Method_6((char*)base + DAT_146592d28, arg4, payload);
}
}   // namespace f4m_1423bf800

// @f4 0x1423bf8a0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::PerspectiveProjection,0,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Point> >::Func   as3_marshalling.h:2626
namespace f4m_1423bf8b0 {
struct ScriptObject
{
    const void* dispatch;
    uintptr_t collector;
    ScriptObject* next;
    ScriptObject* previous;
    volatile uint32_t referenceState;
};

void AS3_RefCountBaseGC_ReleaseInternal(ScriptObject* object);

struct ScriptReference
{
    ScriptObject* object;

    void Release()
    {
        ScriptObject* target = object;
        if (target && !(reinterpret_cast<uintptr_t>(target) & 1))
        {
            const uint32_t state = target->referenceState;
            if (state & 0x3fffff)
            {
                target->referenceState = state - 1;
                AS3_RefCountBaseGC_ReleaseInternal(target);
            }
        }
    }

    ScriptReference Copy() const
    {
        ScriptReference copy = { object };
        if (copy.object)
        {
            ++copy.object->referenceState;
            copy.object->referenceState &= 0x8fbfffff;
        }
        return copy;
    }
};

struct LoadState
{
    std::aligned_storage<0xa8, 8>::type state;
    bool cancelled;
};

struct ResultReceiver;

struct ScriptSource
{
    const void* dispatch;
    uint64_t flags;
    char* object;
};

struct ScriptCallbackState
{
    LoadState* load;
    ResultReceiver* receiver;
    ScriptReference result;
};

extern void (*AS3_ThunkFunc0_Method_15)(void* receiver, ScriptReference* result);
extern int32_t DAT_146592ac8;

void AS3_Value_AssignUnsafe(ResultReceiver* receiver, ScriptObject* object);

void AS3_ThunkFunc0_Func_11(void* unusedContext, LoadState* load, const ScriptSource* source, ResultReceiver* receiver)
{
    ScriptCallbackState callback = { load, receiver, { 0 } };
    AS3_ThunkFunc0_Method_15(source->object + DAT_146592ac8, &callback.result);
    if (!callback.load->cancelled)
    {
        ResultReceiver* destination = callback.receiver;
        ScriptReference result = callback.result.Copy();
        AS3_Value_AssignUnsafe(destination, result.object);
        result.Release();
    }
    callback.result.Release();
}
}   // namespace f4m_1423bf8b0

// @f4 0x1423bf950
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Transform,2,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::ColorTransform> >::Func   as3_marshalling.h:2626
namespace f4m_1423bf960 {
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

extern LookupFn AS3_ThunkFunc0_Method_16;
extern int32_t DAT_146592dd8;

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
    AS3_ThunkFunc0_Method_16(holder->unk10 + DAT_146592dd8, &l.obj);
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
}   // namespace f4m_1423bf960

// @f4 0x1423bfbf0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Transform,3,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Matrix> >::Func   as3_marshalling.h:2626
namespace f4m_1423bfc00 {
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

extern LookupFn AS3_ThunkFunc0_Method_17;
extern int32_t DAT_146592de8;

void AS3_Value_AssignUnsafe(void* target, RefObject* obj);
void AS3_RefCountBaseGC_ReleaseInternal(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        AS3_RefCountBaseGC_ReleaseInternal(obj);
    }
}

void AS3_ThunkFunc0_Func_13(void* unused, Context* ctx, Holder* holder, void* target)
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
    AS3_ThunkFunc0_Method_17(holder->unk10 + DAT_146592de8, &l.obj);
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
}   // namespace f4m_1423bfc00

// @f4 0x1423bfd90
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::PerspectiveProjection,2,double>::Func   as3_marshalling.h:2626
namespace f4m_1423bfda0 {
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
extern void (Listener::*AS3_ThunkFunc0_Method_18)(double*);

void AS3_ThunkFunc0_Func_14(void* handler, MovieContext* context, const CallbackTarget* target,
                  ActionValue* result)
{
    Listener* listener = target->listener;
    CallbackArguments callback;
    callback.context = context;
    callback.result.value = result;
    callback.number = GFx_NumberUtil_NaN();

    (listener->*AS3_ThunkFunc0_Method_18)(&callback.number);
    if (!callback.context->blockCallbacks)
    {
        ActionValue* value = callback.result.value;
        const uint32_t type = value->type;
        value->number = callback.number;
        value->type = (type & ~0x1bu) | 4;
        value->auxiliary = callback.result.storage;
    }
}
}   // namespace f4m_1423bfda0

// @f4 0x1423bfe00
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Transform,4,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Matrix> >::Func   as3_marshalling.h:2626
namespace f4m_1423bfe10 {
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

extern LookupFn AS3_ThunkFunc0_Method_19;
extern int32_t DAT_146592df8;

void AS3_Value_AssignUnsafe(void* target, RefObject* obj);
void AS3_RefCountBaseGC_ReleaseInternal(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        AS3_RefCountBaseGC_ReleaseInternal(obj);
    }
}

void AS3_ThunkFunc0_Func_15(void* unused, Context* ctx, Holder* holder, void* target)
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
    AS3_ThunkFunc0_Method_19(holder->unk10 + DAT_146592df8, &l.obj);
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
}   // namespace f4m_1423bfe10

// @f4 0x1423bfeb0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle,23,bool>::Func   as3_marshalling.h:2626
namespace f4m_1423bfec0 {
// Bound native method: the target object derives from two bases, so the stored member pointer carries a this adjustment.
struct NativeBaseA_1423bfec0
{
    virtual ~NativeBaseA_1423bfec0();
};

struct NativeBaseB_1423bfec0
{
    virtual ~NativeBaseB_1423bfec0();
};

struct NativeTarget_1423bfec0 : NativeBaseA_1423bfec0, NativeBaseB_1423bfec0
{
};

extern void (NativeTarget_1423bfec0::*AS3_ThunkFunc0_Method_20)(bool& result);

struct CallState_1423bfec0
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

struct CallArgs_1423bfec0
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget_1423bfec0* target;  // 0x10
};

struct ResultValue_1423bfec0
{
    bool flag;
    uint64_t extra;

    explicit ResultValue_1423bfec0(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot_1423bfec0
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue_1423bfec0 value;  // 0x10
};

// The call keeps its inputs and the returned flag together; the method writes the flag through a reference.
struct CallContext
{
    CallState_1423bfec0* state;
    ResultSlot_1423bfec0* out;
    bool result;
};

void AS3_ThunkFunc0_Func_16(void* self, CallState_1423bfec0* state, CallArgs_1423bfec0* args, ResultSlot_1423bfec0* out)
{
    CallContext context = { state, out, false };
    (args->target->*AS3_ThunkFunc0_Method_20)(context.result);
    if (!context.state->failed)
    {
        ResultSlot_1423bfec0* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue_1423bfec0(flag);
    }
}
}   // namespace f4m_1423bfec0

// @f4 0x1423bff20
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::PerspectiveProjection,3,Scaleform::GFx::AS3::Value const ,double>::Func   as3_marshalling.h:2636
namespace f4m_1423bff30 {
// The object whose flag decides whether the value is passed on.  src: reasoned
// name (call site; flag byte at +0xA8)
struct SampleTarget {
    uint8_t pad00[0xA8];  // 0x00
    uint8_t enabled;      // 0xA8
};

// The record that carries a byte offset into the hook block.  src: reasoned
// name (call site; pointer-sized offset at +0x10)
struct SampleRecord {
    uint8_t pad00[0x10];  // 0x00
    intptr_t offset;      // 0x10
};

extern "C" double GFx_NumberUtil_NaN(void* a, void* b, void* c, void* d);
extern "C" void* AS3_Value_Convert2Number(void* context, uint32_t* count, double* value);

// Function hook used for the sampled value, with its base offset next to it.
extern "C" void (*AS3_ThunkFunc1_Method_7)(intptr_t address, void* userData, double value);
extern "C" int32_t DAT_146592af8;

// Samples a value and passes it to the engine hook when the target has not
// disabled sampling.  src: reasoned name (call site; hook pair in .data)
void Sample_InvokeHook(void* owner, SampleTarget* target, SampleRecord* record,
                       void* userData, uint32_t count, void* context)
{
    intptr_t offset = record->offset;
    double value = GFx_NumberUtil_NaN(owner, target, record, userData);
    struct SampleCall {
        SampleTarget* target;  // 0x00
        void* userData;        // 0x08
        double value;          // 0x10
    } call;
    call.target = target;
    call.userData = userData;
    call.value = value;
    if (count > 0)
        AS3_Value_Convert2Number(context, &count, &call.value);
    if (target->enabled == 0)
        AS3_ThunkFunc1_Method_7(offset + DAT_146592af8, call.userData, call.value);
}
}   // namespace f4m_1423bff30

// @f4 0x1423bffb0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Matrix,0,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Matrix> >::Func   as3_marshalling.h:2626
namespace f4m_1423bffc0 {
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

extern LookupFn AS3_ThunkFunc0_Method_21;
extern int32_t DAT_146592a08;

void AS3_Value_AssignUnsafe(void* target, RefObject* obj);
void AS3_RefCountBaseGC_ReleaseInternal(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        AS3_RefCountBaseGC_ReleaseInternal(obj);
    }
}

void AS3_ThunkFunc0_Func_17(void* unused, Context* ctx, Holder* holder, void* target)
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
    AS3_ThunkFunc0_Method_21(holder->unk10 + DAT_146592a08, &l.obj);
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
}   // namespace f4m_1423bffc0

// @f4 0x1423c0110
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle,24,Scaleform::GFx::AS3::Value const ,double,double>::Func   as3_marshalling.h:2653
namespace f4m_1423c0120 {
// The result of a value conversion (a class with a constructor, so it is returned through a hidden pointer).
class CheckResult {
public:
    CheckResult(bool ok) : result(ok) {}
    bool result;
};

// An ActionScript 3 value: kind flags (low five bits), a bonus word and a two-word payload (0x20 bytes).
struct Value {
    uint32_t flags;
    void* bonus;
    void* object;
    void* unk18;

    CheckResult AS3_Value_Convert2Number(double& number) const;
};

// The virtual machine; only its pending-exception flag is used here.
struct VM {
    bool IsException() const { return *(reinterpret_cast<const uint8_t*>(this) + 0xa8) != 0; }
};

struct ThunkInfo;

struct InstanceBase {
    void* unk00;
};
struct InstanceInterface {
    void* unk00;
};
// The native object the thunk calls into (more than one base, so its member pointers carry a this adjustment).
struct Instance : InstanceBase, InstanceInterface {
};

double GFx_NumberUtil_NaN();

extern void (Instance::*AS3_ThunkFunc2_Method_3)(Value& result, double a0, double a1);

struct DefaultArgs {
    DefaultArgs(double first, double second) : a0(first), a1(second) {}
    double a0;
    double a1;
};

struct UnboxArgs0 {
    UnboxArgs0(VM& machine, Value& returned) : vm(machine), result(returned) {}
    VM& vm;
    Value& result;
};

struct UnboxArgs1 : UnboxArgs0 {
    UnboxArgs1(VM& machine, Value& returned, unsigned argc, const Value* argv, const DefaultArgs& defaults)
        : UnboxArgs0(machine, returned), a0(defaults.a0)
    {
        if (argc > 0)
            argv[0].AS3_Value_Convert2Number(a0);
    }
    double a0;
};

struct UnboxArgs2 : UnboxArgs1 {
    UnboxArgs2(VM& machine, Value& returned, unsigned argc, const Value* argv, const DefaultArgs& defaults)
        : UnboxArgs1(machine, returned, argc, argv, defaults), a1(defaults.a1)
    {
        if (!machine.IsException() && argc > 1)
            argv[1].AS3_Value_Convert2Number(a1);
    }
    double a1;
};

// Native method thunk taking two Numbers: unboxes the arguments (NaN when missing) and, unless the VM has a pending
// exception, calls the bound method with the result value and both numbers.
void AS3_ThunkFunc2_Func_3(const ThunkInfo& info, VM& vm, const Value& self, Value& result, unsigned argc, const Value* argv)
{
    Instance* object = static_cast<Instance*>(self.object);
    UnboxArgs2 args(vm, result, argc, argv, DefaultArgs(GFx_NumberUtil_NaN(), GFx_NumberUtil_NaN()));
    if (!vm.IsException())
        (object->*AS3_ThunkFunc2_Method_3)(args.result, args.a0, args.a1);
}
}   // namespace f4m_1423c0120

// @f4 0x1423c01e0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::PerspectiveProjection,4,double>::Func   as3_marshalling.h:2626
namespace f4m_1423c01f0 {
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

extern NumberSetterMethod AS3_ThunkFunc0_Method_22;
double GFx_NumberUtil_NaN(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_1423c01f0(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = GFx_NumberUtil_NaN(context);
    (object->*AS3_ThunkFunc0_Method_22)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423c01f0

// @f4 0x1423c0300
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D,0,double>::Func   as3_marshalling.h:2626
namespace f4m_1423c0310 {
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

extern NumberSetterMethod AS3_ThunkFunc0_Method_23;
double GFx_NumberUtil_NaN(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_1423c0310(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = GFx_NumberUtil_NaN(context);
    (object->*AS3_ThunkFunc0_Method_23)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423c0310

// @f4 0x1423c0370
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Transform,6,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D> >::Func   as3_marshalling.h:2626
namespace f4m_1423c0380 {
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
extern int32_t DAT_146592e18;

void AS3_Value_AssignUnsafe(void* target, RefObject* obj);
void AS3_RefCountBaseGC_ReleaseInternal(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        AS3_RefCountBaseGC_ReleaseInternal(obj);
    }
}

void AS3_ThunkFunc0_Func_18(void* unused, Context* ctx, Holder* holder, void* target)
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
    AS3_ThunkFunc0_Method_24(holder->unk10 + DAT_146592e18, &l.obj);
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
}   // namespace f4m_1423c0380

// @f4 0x1423c04d0
// Scaleform::GFx::AS3::ClassTraits::fl_geom::Vector3D::MakeClassTraits   as3_obj_geom_vector3d.cpp:553
namespace f4m_1423c04e0 {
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
extern "C" void fl_geom_Vector3D_ctor(void* cls, void* classTraits);
extern const ClassInfo AS3_fl_geom_Vector3DCI;
extern const void* const DAT_142f0af50[];
extern const void* const DAT_142f0aed0[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_geom {
class Vector3D
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    Vector3D(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor(this, vm, ci);
        vtable = DAT_142f0af50;
    }
    static Pickable<Vector3D> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_geom {
class Vector3D
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    Vector3D(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor_2(this, vm, ci);
        vtable = DAT_142f0aed0;
    }
};
}}

namespace Classes { namespace fl_geom {
class Vector3D;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f08de8 (TypeInfo "Vector3D", package "flash.geom"; its factory slot is this function)
Pickable<ClassTraits::fl_geom::Vector3D> ClassTraits::fl_geom::Vector3D::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<Vector3D> ctr(new (mh) Vector3D(vm, AS3_fl_geom_Vector3DCI));
    Pickable<InstanceTraits::fl_geom::Vector3D> itr(new (mh) InstanceTraits::fl_geom::Vector3D(vm, AS3_fl_geom_Vector3DCI));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x68, 0);
    if (cl)
        fl_geom_Vector3D_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_1423c04e0

// @f4 0x1423c05b0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::PerspectiveProjection,5,Scaleform::GFx::AS3::Value const ,double>::Func   as3_marshalling.h:2636
namespace f4m_1423c05c0 {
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
extern int DAT_146592b18;
extern void (*AS3_ThunkFunc1_Method_8)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void AS3_ThunkFunc1_Func_7(void* first, Object* object, Source* source, void* target, uint32_t count, void* context)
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
        AS3_ThunkFunc1_Method_8(DAT_146592b18 + base, request.target, request.amount);
    }
}
}   // namespace f4m_1423c05c0

// @f4 0x1423c0640
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D,1,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D> >::Func   as3_marshalling.h:2626
namespace f4m_1423c0650 {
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

extern LookupFn AS3_ThunkFunc0_Method_25;
extern int32_t DAT_146592888;

void AS3_Value_AssignUnsafe(void* target, RefObject* obj);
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
    AS3_ThunkFunc0_Method_25(holder->unk10 + DAT_146592888, &l.obj);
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
}   // namespace f4m_1423c0650

// @f4 0x1423c07a0
// Scaleform::GFx::AS3::ThunkFunc5<Scaleform::GFx::AS3::Instances::fl_geom::Matrix,2,Scaleform::GFx::AS3::Value const ,double,double,double,double,double>::Func   as3_marshalling.h:2710
namespace f4m_1423c07b0 {
extern double GFx_NumberUtil_NaN();
struct CheckResult_1423c07b0 { bool result; };
struct Value_1423c07b0;
extern CheckResult_1423c07b0* AS3_Value_Convert2Number(const Value_1423c07b0* val, CheckResult_1423c07b0* cr, double& out);

struct VU_1423c07b0 {
    union {
        bool vbool;
        int32_t vint;
        uint32_t vuint;
        double vnumber;
        struct {
            void* p1;
            void* p2;
        } vptr;
    };
    
};

struct Value_1423c07b0 {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    VU_1423c07b0 value;

};

struct VM_1423c07b0 {
    uint8_t unk00[0xA8];
    bool handleException;
};

struct BaseA_1423c07b0 { uint64_t a; };
struct BaseB_1423c07b0 { uint64_t b; };
struct Target_1423c07b0 : BaseA_1423c07b0, BaseB_1423c07b0 {};

typedef void (Target_1423c07b0::*MethodPtr_1423c07b0)(Value_1423c07b0&, double, double, double, double, double);
extern MethodPtr_1423c07b0 AS3_ThunkFunc5_Method;

struct UnboxBase_1423c07b0 {
    VM_1423c07b0* vm;
    Value_1423c07b0* result;

    __forceinline UnboxBase_1423c07b0(VM_1423c07b0& v, Value_1423c07b0& res)
        : vm(&v), result(&res) {}
};
struct UnboxArgV1_1423c07b0 : UnboxBase_1423c07b0 {
    double a1;

    __forceinline UnboxArgV1_1423c07b0(VM_1423c07b0& v, Value_1423c07b0& res, uint32_t argc, const Value_1423c07b0* argv, double d1)
        : UnboxBase_1423c07b0(v, res), a1(d1) {
        if (argc > 0) {
            CheckResult_1423c07b0 cr; AS3_Value_Convert2Number(&argv[0], &cr, a1);
        }
    }
};
struct UnboxArgV2_1423c07b0 : UnboxArgV1_1423c07b0 {
    double a2;

    __forceinline UnboxArgV2_1423c07b0(VM_1423c07b0& v, Value_1423c07b0& res, uint32_t argc, const Value_1423c07b0* argv, double d1, double d2)
        : UnboxArgV1_1423c07b0(v, res, argc, argv, d1), a2(d2) {
        if (!v.handleException && argc > 1) {
            CheckResult_1423c07b0 cr; AS3_Value_Convert2Number(&argv[1], &cr, a2);
        }
    }
};
struct UnboxArgV3_1423c07b0 : UnboxArgV2_1423c07b0 {
    double a3;

    __forceinline UnboxArgV3_1423c07b0(VM_1423c07b0& v, Value_1423c07b0& res, uint32_t argc, const Value_1423c07b0* argv, double d1, double d2, double d3)
        : UnboxArgV2_1423c07b0(v, res, argc, argv, d1, d2), a3(d3) {
        if (!v.handleException && argc > 2) {
            CheckResult_1423c07b0 cr; AS3_Value_Convert2Number(&argv[2], &cr, a3);
        }
    }
};
struct UnboxArgV4_1423c07b0 : UnboxArgV3_1423c07b0 {
    double a4;

    __forceinline UnboxArgV4_1423c07b0(VM_1423c07b0& v, Value_1423c07b0& res, uint32_t argc, const Value_1423c07b0* argv, double d1, double d2, double d3, double d4)
        : UnboxArgV3_1423c07b0(v, res, argc, argv, d1, d2, d3), a4(d4) {
        if (!v.handleException && argc > 3) {
            CheckResult_1423c07b0 cr; AS3_Value_Convert2Number(&argv[3], &cr, a4);
        }
    }
};
struct UnboxArgV5_1423c07b0 : UnboxArgV4_1423c07b0 {
    double a5;

    __forceinline UnboxArgV5_1423c07b0(VM_1423c07b0& v, Value_1423c07b0& res, uint32_t argc, const Value_1423c07b0* argv, double d1, double d2, double d3, double d4, double d5)
        : UnboxArgV4_1423c07b0(v, res, argc, argv, d1, d2, d3, d4), a5(d5) {
        if (!v.handleException && argc > 4) {
            CheckResult_1423c07b0 cr; AS3_Value_Convert2Number(&argv[4], &cr, a5);
        }
    }
};

struct ThunkInfo_1423c07b0 {};

struct ThunkFunc5_1423c07b0 {
    static void Func(const ThunkInfo_1423c07b0& ti, VM_1423c07b0& vm, const Value_1423c07b0& _this, Value_1423c07b0& result, uint32_t argc, const Value_1423c07b0* argv);
};

// src: PC_PDB_2019 0x1423c07b0
void ThunkFunc5_1423c07b0::Func(const ThunkInfo_1423c07b0& ti, VM_1423c07b0& vm, const Value_1423c07b0& _this, Value_1423c07b0& result, uint32_t argc, const Value_1423c07b0* argv) {
    Target_1423c07b0* obj = (Target_1423c07b0*)_this.value.vptr.p1;
    UnboxArgV5_1423c07b0 args(vm, result, argc, argv, GFx_NumberUtil_NaN(), GFx_NumberUtil_NaN(), 0.0, 0.0, 0.0);
    if (!vm.handleException) {
        (obj->*AS3_ThunkFunc5_Method)(*args.result, args.a1, args.a2, args.a3, args.a4, args.a5);
    }
}
}   // namespace f4m_1423c07b0

// @f4 0x1423c0930
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle,26,Scaleform::GFx::AS3::Value const >::Func   as3_marshalling.h:2626
namespace f4m_1423c0940 {
extern int DAT_146592d88;
extern void (*AS3_ThunkFunc0_Method_26)(void*, void*);

void AS3_ThunkFunc0_Func_20(void* apA, void* apB, char* apC, void* apD)
{
	AS3_ThunkFunc0_Method_26(*reinterpret_cast<char**>(apC + 0x10) + DAT_146592d88, apD);
}
}   // namespace f4m_1423c0940

// @f4 0x1423c0950
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::PerspectiveProjection,6,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D> >::Func   as3_marshalling.h:2626
namespace f4m_1423c0960 {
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

extern LookupFn AS3_ThunkFunc0_Method_27;
extern int32_t DAT_146592b28;

void AS3_Value_AssignUnsafe(void* target, RefObject* obj);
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
    AS3_ThunkFunc0_Method_27(holder->unk10 + DAT_146592b28, &l.obj);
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
}   // namespace f4m_1423c0960

// @f4 0x1423c0ab0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Transform,8,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::PerspectiveProjection> >::Func   as3_marshalling.h:2626
namespace f4m_1423c0ac0 {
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

extern LookupFn AS3_ThunkFunc0_Method_28;
extern int32_t DAT_146592e38;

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
    AS3_ThunkFunc0_Method_28(holder->unk10 + DAT_146592e38, &l.obj);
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
}   // namespace f4m_1423c0ac0

// @f4 0x1423c0b60
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle,27,Scaleform::GFx::ASString>::Func   as3_marshalling.h:2626
namespace f4m_1423c0b70 {
extern void (*AS3_ThunkFunc0_Method_29)(void* target, void* slot);
extern int32_t DAT_146592d98;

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

void AS3_ThunkFunc0_Func_23(void* owner, SceneObject* object, AnimationContext* context, void* target) {
    char* anchor = context->anchor;
    Frame frame;
    frame.object = object;
    frame.target = target;
    frame.ref = &frame.object->node->attachment->object;
    ++frame.ref->refCount;
    AS3_ThunkFunc0_Method_29(anchor + DAT_146592d98, &frame.ref);
    if (!frame.object->visible)
        AS3_Value_AssignUnsafe_2(frame.target, &frame.ref);
    frame.ref->Release();
}
}   // namespace f4m_1423c0b70

// @f4 0x1423c0bd0
// Scaleform::GFx::AS3::ThunkFunc5<Scaleform::GFx::AS3::Instances::fl_geom::Matrix,3,Scaleform::GFx::AS3::Value const ,double,double,double,double,double>::Func   as3_marshalling.h:2710
namespace f4m_1423c0be0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// src: reasoned from the callback signature.
struct ThunkInfo;
class __multiple_inheritance Instance;

// src: reasoned from the conversion's status return.
struct CheckResult {
    bool succeeded;
};

// src: reasoned from the argument stride and receiver payload.
struct Value {
    std::aligned_storage<16, 8>::type metadata;
    Instance* object;
    uintptr_t auxiliaryPayload;

    CheckResult AS3_Value_Convert2Number(double& number) const;
};

// src: reasoned from the exception check during argument conversion.
struct VM {
    std::aligned_storage<0xa8, 8>::type runtimeState;
    bool handlingException;
};

}
}
}

using namespace Scaleform::GFx::AS3;

extern double GFx_NumberUtil_NaN();
extern void (Instance::*AS3_ThunkFunc5_Method_2)(Value&, double, double, double, double, double);

// src: reasoned from converting up to five numeric arguments and invoking the bound method.
void InvokeFiveNumberThunk(const ThunkInfo&, VM& vm, const Value& receiver, Value& result,
                          unsigned count, const Value* values)
{
    Instance* instance = receiver.object;
    double secondDefault = GFx_NumberUtil_NaN();
    // src: reasoned from the result buffer and converted positional arguments.
    struct Arguments {
        VM* vm;
        Value* result;
        double first;
        double second;
        double third;
        double fourth;
        double fifth;
    };
    double firstDefault = GFx_NumberUtil_NaN();
    Arguments args;
    args.result = &result;
    unsigned supplied = count;
    args.vm = &vm;
    args.first = firstDefault;
    if (supplied > 0)
        values[0].AS3_Value_Convert2Number(args.first);
    args.second = secondDefault;
    if (!vm.handlingException && supplied > 1)
        values[1].AS3_Value_Convert2Number(args.second);
    args.third = 0.0;
    if (!vm.handlingException && supplied > 2)
        values[2].AS3_Value_Convert2Number(args.third);
    args.fourth = 0.0;
    if (!vm.handlingException && supplied > 3)
        values[3].AS3_Value_Convert2Number(args.fourth);
    args.fifth = 0.0;
    if (!vm.handlingException) {
        if (supplied > 4)
            values[4].AS3_Value_Convert2Number(args.fifth);
        if (!vm.handlingException)
            (instance->*AS3_ThunkFunc5_Method_2)(*args.result, args.first, args.second, args.third,
                                     args.fourth, args.fifth);
    }
}
}   // namespace f4m_1423c0be0

// @f4 0x1423c0d60
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D,3,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double> >::Func   as3_marshalling.h:2626
namespace f4m_1423c0d70 {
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

extern LookupFn AS3_ThunkFunc0_Method_30;
extern int32_t DAT_1465928a8;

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
    AS3_ThunkFunc0_Method_30(holder->unk10 + DAT_1465928a8, &l.obj);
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
}   // namespace f4m_1423c0d70

// @f4 0x1423c11f0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Transform,10,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle> >::Func   as3_marshalling.h:2626
namespace f4m_1423c1200 {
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

extern LookupFn AS3_ThunkFunc0_Method_31;
extern int32_t DAT_146592e58;

void AS3_Value_AssignUnsafe(void* target, RefObject* obj);
void AS3_RefCountBaseGC_ReleaseInternal(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        AS3_RefCountBaseGC_ReleaseInternal(obj);
    }
}

void AS3_ThunkFunc0_Func_25(void* unused, Context* ctx, Holder* holder, void* target)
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
    AS3_ThunkFunc0_Method_31(holder->unk10 + DAT_146592e58, &l.obj);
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
}   // namespace f4m_1423c1200

// @f4 0x1423c1360
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Matrix,5,Scaleform::GFx::AS3::Value const >::Func   as3_marshalling.h:2626
namespace f4m_1423c1370 {
extern int DAT_146592a58;
extern void (*AS3_ThunkFunc0_Method_32)(void*, void*);

void AS3_ThunkFunc0_Func_26(void* apA, void* apB, char* apC, void* apD)
{
	AS3_ThunkFunc0_Method_32(*reinterpret_cast<char**>(apC + 0x10) + DAT_146592a58, apD);
}
}   // namespace f4m_1423c1370

// @f4 0x1423c1630
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Matrix,6,Scaleform::GFx::AS3::Value const >::Func   as3_marshalling.h:2626
namespace f4m_1423c1640 {
extern int DAT_146592a68;
extern void (*AS3_ThunkFunc0_Method_33)(void*, void*);

void AS3_ThunkFunc0_Func_27(void* apA, void* apB, char* apC, void* apD)
{
	AS3_ThunkFunc0_Method_33(*reinterpret_cast<char**>(apC + 0x10) + DAT_146592a68, apD);
}
}   // namespace f4m_1423c1640

// @f4 0x1423c17b0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::Matrix,7,Scaleform::GFx::AS3::Value const ,double>::Func   as3_marshalling.h:2636
namespace f4m_1423c17c0 {
struct Obj_1423c17c0 {
    char pad[0xa8];
    uint8_t disabled;
};

struct Rec_1423c17c0 {
    char pad[0x10];
    int64_t index;
};

struct Args_1423c17c0 {
    Obj_1423c17c0* self;
    void* key;
    double value;
};

extern double GFx_NumberUtil_NaN(void* a);
extern void AS3_Value_Convert2Number(void* ctx, uint32_t* count, double* value);
extern void (*AS3_ThunkFunc1_Method_9)(int64_t index, void* key, double value);
extern int DAT_146592a78;

void AS3_ThunkFunc1_Func_8(void* a, Obj_1423c17c0* self, Rec_1423c17c0* rec, void* key, uint32_t count, void* ctx) {
    int64_t index = rec->index;
    Args_1423c17c0 args;
    args.value = GFx_NumberUtil_NaN(a);
    args.self = self;
    args.key = key;
    if (count > 0) {
        AS3_Value_Convert2Number(ctx, &count, &args.value);
    }
    if (!self->disabled) {
        AS3_ThunkFunc1_Method_9(DAT_146592a78 + index, args.key, args.value);
    }
}
}   // namespace f4m_1423c17c0

// @f4 0x1423c1840
// Scaleform::GFx::AS3::ThunkFunc3<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D,7,Scaleform::GFx::AS3::Value const ,double,double,double>::Func   as3_marshalling.h:2671
namespace f4m_1423c1850 {
struct AS3Value_1423c1850 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;
};

struct CheckResult_1423c1850 {
    bool ok;
};

extern "C" {
double GFx_NumberUtil_NaN();
CheckResult_1423c1850* AS3_Value_Convert2Number(const AS3Value_1423c1850* self, CheckResult_1423c1850* out, double& v);
}

struct ThunkInfo_1423c1850 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_1423c1850 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_1423c1850 {
    void (*fn)(void*, AS3Value_1423c1850&, double, double, double);
    int32_t adj;
};

extern "C" MemberFnPtr_1423c1850 AS3_ThunkFunc3_Method_3;

struct UnboxArgV0_1423c1850 {
    VM_1423c1850* vm;
    AS3Value_1423c1850* result;

    UnboxArgV0_1423c1850(VM_1423c1850& v, AS3Value_1423c1850& r) : vm(&v), result(&r) {}
};

struct UnboxArgV1_1423c1850 : public UnboxArgV0_1423c1850 {
    double v1;

    UnboxArgV1_1423c1850(VM_1423c1850& vm, AS3Value_1423c1850& r, uint32_t argc, const AS3Value_1423c1850* argv, double def)
        : UnboxArgV0_1423c1850(vm, r), v1(def) {
        if (argc > 0) {
            CheckResult_1423c1850 cr;
            AS3_Value_Convert2Number(&argv[0], &cr, v1);
        }
    }
};

struct UnboxArgV2_1423c1850 : public UnboxArgV1_1423c1850 {
    double v2;

    UnboxArgV2_1423c1850(VM_1423c1850& vm, AS3Value_1423c1850& r, uint32_t argc, const AS3Value_1423c1850* argv, double def1, double def2)
        : UnboxArgV1_1423c1850(vm, r, argc, argv, def1), v2(def2) {
        if (!vm.ExceptionThrown && argc > 1) {
            CheckResult_1423c1850 cr;
            AS3_Value_Convert2Number(&argv[1], &cr, v2);
        }
    }
};

struct UnboxArgV3_1423c1850 : public UnboxArgV2_1423c1850 {
    double v3;

    UnboxArgV3_1423c1850(VM_1423c1850& vm, AS3Value_1423c1850& r, uint32_t argc, const AS3Value_1423c1850* argv, double def1, double def2, double def3)
        : UnboxArgV2_1423c1850(vm, r, argc, argv, def1, def2), v3(def3) {
        if (!vm.ExceptionThrown && argc > 2) {
            CheckResult_1423c1850 cr;
            AS3_Value_Convert2Number(&argv[2], &cr, v3);
        }
    }
};

// src: PC_PDB_2019 0x1423c1850
void AS3_ThunkFunc3_Func_3(
    const void*,
    VM_1423c1850& vm,
    const ThunkInfo_1423c1850& ti,
    AS3Value_1423c1850& result,
    uint32_t argc,
    const AS3Value_1423c1850* argv
) {
    void* obj = ti.obj;
    double d3 = GFx_NumberUtil_NaN();
    double d2 = GFx_NumberUtil_NaN();
    double d1 = GFx_NumberUtil_NaN();
    UnboxArgV3_1423c1850 args(vm, result, argc, argv, d1, d2, d3);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc3_Method_3.adj;
        AS3_ThunkFunc3_Method_3.fn(self, *args.result, args.v1, args.v2, args.v3);
    }
}
}   // namespace f4m_1423c1850

// @f4 0x1423c1970
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_geom::Matrix,8,Scaleform::GFx::AS3::Value const ,double,double>::Func   as3_marshalling.h:2653
namespace f4m_1423c1980 {
// AS3_ThunkFunc2_Func_4: the script-side entry of a native method that takes two numbers: reads the first two arguments as
// numbers (GFx_NumberUtil_NaN's value for each that is missing), stopping once the call has raised an exception, and
// unless it has, calls the method held in AS3_ThunkFunc2_Method_4 on the target object. Written after the Scaleform GFx source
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

extern void (ScriptObject::*AS3_ThunkFunc2_Method_4)(ScriptValue& result, double first, double second);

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

void AS3_ThunkFunc2_Func_4(const CallInfo& info, ScriptMachine& machine, const ScriptValue& self, ScriptValue& result,
                   uint32_t count, const ScriptValue* arguments)
{
    ScriptObject* object = self.object;
    TwoNumberArguments values(machine, result, count, arguments, GFx_NumberUtil_NaN(), GFx_NumberUtil_NaN());
    if (!machine.exceptionPending)
        (object->*AS3_ThunkFunc2_Method_4)(values.result, values.first, values.second);
}
}   // namespace f4m_1423c1980

// @f4 0x1423c1a40
// Scaleform::GFx::AS3::ThunkFunc3<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D,8,Scaleform::GFx::AS3::Value const ,double,double,double>::Func   as3_marshalling.h:2671
namespace f4m_1423c1a50 {
struct AS3Value_1423c1a50 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;
};

struct CheckResult_1423c1a50 {
    bool ok;
};

extern "C" {
double GFx_NumberUtil_NaN();
CheckResult_1423c1a50* AS3_Value_Convert2Number(const AS3Value_1423c1a50* self, CheckResult_1423c1a50* out, double& v);
}

struct ThunkInfo_1423c1a50 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_1423c1a50 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_1423c1a50 {
    void (*fn)(void*, AS3Value_1423c1a50&, double, double, double);
    int32_t adj;
};

extern "C" MemberFnPtr_1423c1a50 AS3_ThunkFunc3_Method_4;

struct UnboxArgV0_1423c1a50 {
    VM_1423c1a50* vm;
    AS3Value_1423c1a50* result;

    UnboxArgV0_1423c1a50(VM_1423c1a50& v, AS3Value_1423c1a50& r) : vm(&v), result(&r) {}
};

struct UnboxArgV1_1423c1a50 : public UnboxArgV0_1423c1a50 {
    double v1;

    UnboxArgV1_1423c1a50(VM_1423c1a50& vm, AS3Value_1423c1a50& r, uint32_t argc, const AS3Value_1423c1a50* argv, double def)
        : UnboxArgV0_1423c1a50(vm, r), v1(def) {
        if (argc > 0) {
            CheckResult_1423c1a50 cr;
            AS3_Value_Convert2Number(&argv[0], &cr, v1);
        }
    }
};

struct UnboxArgV2_1423c1a50 : public UnboxArgV1_1423c1a50 {
    double v2;

    UnboxArgV2_1423c1a50(VM_1423c1a50& vm, AS3Value_1423c1a50& r, uint32_t argc, const AS3Value_1423c1a50* argv, double def1, double def2)
        : UnboxArgV1_1423c1a50(vm, r, argc, argv, def1), v2(def2) {
        if (!vm.ExceptionThrown && argc > 1) {
            CheckResult_1423c1a50 cr;
            AS3_Value_Convert2Number(&argv[1], &cr, v2);
        }
    }
};

struct UnboxArgV3_1423c1a50 : public UnboxArgV2_1423c1a50 {
    double v3;

    UnboxArgV3_1423c1a50(VM_1423c1a50& vm, AS3Value_1423c1a50& r, uint32_t argc, const AS3Value_1423c1a50* argv, double def1, double def2, double def3)
        : UnboxArgV2_1423c1a50(vm, r, argc, argv, def1, def2), v3(def3) {
        if (!vm.ExceptionThrown && argc > 2) {
            CheckResult_1423c1a50 cr;
            AS3_Value_Convert2Number(&argv[2], &cr, v3);
        }
    }
};

// src: PC_PDB_2019 0x1423c1a50
void AS3_ThunkFunc3_Func_4(
    const void*,
    VM_1423c1a50& vm,
    const ThunkInfo_1423c1a50& ti,
    AS3Value_1423c1a50& result,
    uint32_t argc,
    const AS3Value_1423c1a50* argv
) {
    void* obj = ti.obj;
    double d3 = GFx_NumberUtil_NaN();
    double d2 = GFx_NumberUtil_NaN();
    double d1 = GFx_NumberUtil_NaN();
    UnboxArgV3_1423c1a50 args(vm, result, argc, argv, d1, d2, d3);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + AS3_ThunkFunc3_Method_4.adj;
        AS3_ThunkFunc3_Method_4.fn(self, *args.result, args.v1, args.v2, args.v3);
    }
}
}   // namespace f4m_1423c1a50

// @f4 0x1423c1b70
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Matrix,9,Scaleform::GFx::ASString>::Func   as3_marshalling.h:2626
namespace f4m_1423c1b80 {
extern void (*AS3_ThunkFunc0_Method_34)(void* target, void* slot);
extern int32_t DAT_146592a98;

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

void AS3_ThunkFunc0_Func_28(void* owner, SceneObject* object, AnimationContext* context, void* target) {
    char* anchor = context->anchor;
    Frame frame;
    frame.object = object;
    frame.target = target;
    frame.ref = &frame.object->node->attachment->object;
    ++frame.ref->refCount;
    AS3_ThunkFunc0_Method_34(anchor + DAT_146592a98, &frame.ref);
    if (!frame.object->visible)
        AS3_Value_AssignUnsafe_2(frame.target, &frame.ref);
    frame.ref->Release();
}
}   // namespace f4m_1423c1b80

// @f4 0x1423c1be0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D,0,double>::Func   as3_marshalling.h:2626
namespace f4m_1423c1bf0 {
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
void CallNumberMethodThunk_1423c1bf0(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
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
}   // namespace f4m_1423c1bf0

// @f4 0x1423c1c50
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::ColorTransform,0,unsigned long>::Func   as3_marshalling.h:2626
namespace f4m_1423c1c60 {
extern int DAT_146592698;
extern void (*AS3_ThunkFunc0_Method_36)(long long, unsigned int*);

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
void AS3_ThunkFunc0_Func_29(void* unused, Context* context, Source* source, Record* record)
{
    Lookup lookup;
    lookup.context = context;
    lookup.record = record;
    lookup.code = 0;
    AS3_ThunkFunc0_Method_36(static_cast<long long>(DAT_146592698) + source->offset, &lookup.code);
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
}   // namespace f4m_1423c1c60

// @f4 0x1423c1cc0
// Scaleform::GFx::AS3::ClassTraits::fl_geom::Rectangle::MakeClassTraits   as3_obj_geom_rectangle.cpp:644
namespace f4m_1423c1cd0 {
struct PoolVTable {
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
    void* (__fastcall* allocate)(void* self, uint32_t byteCount, uint32_t flags);
};

struct Pool {
    PoolVTable* vtable;
};

struct Context {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    Pool* pool;
};

struct Handle {
    void* first;
};

extern "C" {
extern char AS3_fl_geom_RectangleCI[];
extern char DAT_142f0b8a0[];
extern char DAT_142f0b820[];
void fl_Object_ctor(void* object, Context* context, const void* tag);
void fl_Object_ctor_2(void* object, Context* context, const void* tag);
void ClassTraits_Traits_SetInstanceTraits(void* first, void* second);
void AS3_Class_ctor(void* object, void* first);
}

Handle* fl_geom_Rectangle_MakeClassTraits(Handle* out, Context* context) {
    void* first;
    void* second;
    Pool* pool = context->pool;
    if (void* p = pool->vtable->allocate(pool, 0xd0, 0)) {
        fl_Object_ctor(p, context, &AS3_fl_geom_RectangleCI);
        *(void**)p = &DAT_142f0b8a0;
        first = p;
    } else {
        first = nullptr;
    }
    PoolVTable* vtable = pool->vtable;
    out->first = first;
    if (void* q = vtable->allocate(pool, 0xf0, 0)) {
        fl_Object_ctor_2(q, context, &AS3_fl_geom_RectangleCI);
        *(void**)q = &DAT_142f0b820;
        second = q;
    } else {
        second = nullptr;
    }
    ClassTraits_Traits_SetInstanceTraits(out->first, second);
    if (void* r = pool->vtable->allocate(pool, 0x50, 0)) {
        AS3_Class_ctor(r, out->first);
    }
    return out;
}
}   // namespace f4m_1423c1cd0

// @f4 0x1423c1da0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D,9,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D> >::Func   as3_marshalling.h:2626
namespace f4m_1423c1db0 {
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
extern int32_t DAT_146592908;

void AS3_Value_AssignUnsafe(void* target, RefObject* obj);
void AS3_RefCountBaseGC_ReleaseInternal(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        AS3_RefCountBaseGC_ReleaseInternal(obj);
    }
}

void AS3_ThunkFunc0_Func_30(void* unused, Context* ctx, Holder* holder, void* target)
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
    AS3_ThunkFunc0_Method_37(holder->unk10 + DAT_146592908, &l.obj);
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
}   // namespace f4m_1423c1db0

// @f4 0x1423c1f90
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D,1,double>::Func   as3_marshalling.h:2626
namespace f4m_1423c1fa0 {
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
void CallNumberMethodThunk_1423c1fa0(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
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
}   // namespace f4m_1423c1fa0

// @f4 0x1423c2120
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D,2,Scaleform::GFx::AS3::Value const ,double>::Func   as3_marshalling.h:2636
namespace f4m_1423c2130 {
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
extern int DAT_1465926f8;
extern void (*AS3_ThunkFunc1_Method_10)(int64_t base, void* target, double amount);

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
        AS3_ThunkFunc1_Method_10(DAT_1465926f8 + base, request.target, request.amount);
    }
}
}   // namespace f4m_1423c2130

// @f4 0x1423c21b0
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_geom::Matrix,11,Scaleform::GFx::AS3::Value const ,double,double>::Func   as3_marshalling.h:2653
namespace f4m_1423c21c0 {
// AS3_ThunkFunc2_Func_5: the script-side entry of a native method that takes two numbers: reads the first two arguments as
// numbers (GFx_NumberUtil_NaN's value for each that is missing), stopping once the call has raised an exception, and
// unless it has, calls the method held in AS3_ThunkFunc2_Method_5 on the target object. Written after the Scaleform GFx source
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

extern void (ScriptObject::*AS3_ThunkFunc2_Method_5)(ScriptValue& result, double first, double second);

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

void AS3_ThunkFunc2_Func_5(const CallInfo& info, ScriptMachine& machine, const ScriptValue& self, ScriptValue& result,
                   uint32_t count, const ScriptValue* arguments)
{
    ScriptObject* object = self.object;
    TwoNumberArguments values(machine, result, count, arguments, GFx_NumberUtil_NaN(), GFx_NumberUtil_NaN());
    if (!machine.exceptionPending)
        (object->*AS3_ThunkFunc2_Method_5)(values.result, values.first, values.second);
}
}   // namespace f4m_1423c21c0

// @f4 0x1423c2280
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::ColorTransform,1,Scaleform::GFx::AS3::Value const ,unsigned long>::Func   as3_marshalling.h:2636
namespace f4m_1423c2290 {

struct ConvertResult_1423c2290
{
    bool ok;
    ConvertResult_1423c2290() {}
};

struct GFxValue
{
    ConvertResult_1423c2290 AS3_Value_Convert2UInt32(uint32_t* out) const;
};

struct HandlerBaseA_1423c2290
{
    virtual ~HandlerBaseA_1423c2290();
};

struct HandlerBaseB_1423c2290
{
    virtual ~HandlerBaseB_1423c2290();
};

struct Handler : public HandlerBaseA_1423c2290, public HandlerBaseB_1423c2290
{
};

typedef void (Handler::*HandlerMethod)(void* data, uint32_t value);

extern HandlerMethod AS3_ThunkFunc1_Method_11;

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

struct CallArgs_1423c2290
{
    Caller* caller;
    void* data;
    uint32_t value;
};

void AS3_ThunkFunc1_Func_10(void* self, Caller* caller, Owner* owner, void* data, uint32_t argCount, const GFxValue* args)
{
    Handler* handler = owner->handler;
    CallArgs_1423c2290 call = { caller, data, 0 };
    if (argCount > 0)
    {
        args->AS3_Value_Convert2UInt32(&call.value);
    }
    if (!caller->disabled)
    {
        (handler->*AS3_ThunkFunc1_Method_11)(call.data, call.value);
    }
}
}   // namespace f4m_1423c2290

// @f4 0x1423c2430
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D,3,double>::Func   as3_marshalling.h:2626
namespace f4m_1423c2440 {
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

extern NumberSetterMethod AS3_ThunkFunc0_Method_39;
double GFx_NumberUtil_NaN(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_1423c2440(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = GFx_NumberUtil_NaN(context);
    (object->*AS3_ThunkFunc0_Method_39)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423c2440

// @f4 0x1423c2550
// Scaleform::GFx::AS3::ClassTraits::fl_geom::Matrix3D::MakeClassTraits   as3_obj_geom_matrix3d.cpp:695
namespace f4m_1423c2560 {
// A memory allocator exposing Allocate in virtual slot 0x50.  src: reasoned name (vtable slot).
struct Allocator {
    virtual void slot00() = 0;
    virtual void slot01() = 0;
    virtual void slot02() = 0;
    virtual void slot03() = 0;
    virtual void slot04() = 0;
    virtual void slot05() = 0;
    virtual void slot06() = 0;
    virtual void slot07() = 0;
    virtual void slot08() = 0;
    virtual void slot09() = 0;
    virtual void* Allocate(uint32_t size, uint32_t flags) = 0;
};

// The object that owns the allocator.  src: reasoned name (allocator at +0x30).
struct Creator {
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    Allocator* allocator;       // +0x30
};

// The pair of created objects returned by the factory.  src: reasoned name.
struct Result {
    void* first;                // +0x00
};

extern "C" char AS3_fl_geom_Matrix3DCI;
extern "C" char DAT_142f0b1b0;
extern "C" char DAT_142f0b130;
extern "C" void fl_Object_ctor(void* object, void* creator, void* info);
extern "C" void fl_Object_ctor_2(void* object, void* creator, void* info);
extern "C" void ClassTraits_Traits_SetInstanceTraits(void* first, void* second);
extern "C" void AS3_Class_ctor(void* object, void* first);

// Creates the two paired objects, links them, and registers a third helper.  src: reasoned name (call site).
Result* fl_geom_Matrix3D_MakeClassTraits(Result* __restrict result, Creator* __restrict creator)
{
    void* first;
    Allocator* allocator = creator->allocator;
    first = allocator->Allocate(0xd0, 0);
    if (first)
    {
        fl_Object_ctor(first, creator, &AS3_fl_geom_Matrix3DCI);
        *(void**)first = &DAT_142f0b1b0;
    }
    else
    {
        first = nullptr;
    }

    result->first = first;

    void* second;
    second = allocator->Allocate(0xf0, 0);
    if (second)
    {
        fl_Object_ctor_2(second, creator, &AS3_fl_geom_Matrix3DCI);
        *(void**)second = &DAT_142f0b130;
    }
    else
    {
        second = nullptr;
    }

    ClassTraits_Traits_SetInstanceTraits(result->first, second);

    void* helper = allocator->Allocate(0x50, 0);
    if (helper)
        AS3_Class_ctor(helper, result->first);

    return result;
}
}   // namespace f4m_1423c2560

// @f4 0x1423c2630
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D,12,Scaleform::GFx::AS3::Value const >::Func   as3_marshalling.h:2626
namespace f4m_1423c2640 {
extern int DAT_146592938;
extern void (*AS3_ThunkFunc0_Method_40)(void*, void*);

void AS3_ThunkFunc0_Func_31(void* apA, void* apB, char* apC, void* apD)
{
	AS3_ThunkFunc0_Method_40(*reinterpret_cast<char**>(apC + 0x10) + DAT_146592938, apD);
}
}   // namespace f4m_1423c2640

// @f4 0x1423c2650
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Point,0,double>::Func   as3_marshalling.h:2626
namespace f4m_1423c2660 {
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
void CallNumberMethodThunk_1423c2660(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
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
}   // namespace f4m_1423c2660

// @f4 0x1423c26c0
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D,4,Scaleform::GFx::AS3::Value const ,double>::Func   as3_marshalling.h:2636
namespace f4m_1423c26d0 {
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
extern int DAT_146592718;
extern void (*AS3_ThunkFunc1_Method_12)(int64_t base, void* target, double amount);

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
        AS3_ThunkFunc1_Method_12(DAT_146592718 + base, request.target, request.amount);
    }
}
}   // namespace f4m_1423c26d0

// @f4 0x1423c2750
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::ColorTransform,3,Scaleform::GFx::ASString>::Func   as3_marshalling.h:2626
namespace f4m_1423c2760 {
extern void (*AS3_ThunkFunc0_Method_42)(void* target, void* slot);
extern int32_t DAT_1465926c8;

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

void AS3_ThunkFunc0_Func_32(void* owner, SceneObject* object, AnimationContext* context, void* target) {
    char* anchor = context->anchor;
    Frame frame;
    frame.object = object;
    frame.target = target;
    frame.ref = &frame.object->node->attachment->object;
    ++frame.ref->refCount;
    AS3_ThunkFunc0_Method_42(anchor + DAT_1465926c8, &frame.ref);
    if (!frame.object->visible)
        AS3_Value_AssignUnsafe_2(frame.target, &frame.ref);
    frame.ref->Release();
}
}   // namespace f4m_1423c2760

// @f4 0x1423c2900
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D,5,double>::Func   as3_marshalling.h:2626
namespace f4m_1423c2910 {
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

extern NumberSetterMethod AS3_ThunkFunc0_Method_43;
double GFx_NumberUtil_NaN(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = GFx_NumberUtil_NaN(context);
    (object->*AS3_ThunkFunc0_Method_43)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423c2910

// @f4 0x1423c2970
// Scaleform::GFx::AS3::ThunkFunc3<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D,13,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D>,Scaleform::GFx::AS3::Instances::fl_geo   as3_marshalling.h:2671
namespace f4m_1423c2980 {
struct Counted {
    char pad00[0x20];
    uint32_t refBits;
};

struct Target {
    char pad00[0xa8];
    bool locked;
};

struct Region {
    char pad00[0x10];
    char* base;
};

struct Holder {
    char pad00[0x40];
    char slots[1];
};

struct Result {
    Target* target;
    void* link;
    Counted* object;
    uint64_t extra0;
    uint64_t extra1;
};

struct Frame {
    double now;
    Result result;
    double stamp;
};

struct Pair {
    uint64_t first;
    uint64_t second;
};

typedef void (*ApplyFn)(char* where, Counted** object, uint64_t extra0, uint64_t extra1, double stamp);

extern int32_t DAT_146592948;
extern ApplyFn AS3_ThunkFunc3_Method_5;

double GFx_NumberUtil_NaN();
void AS3_UnboxArgV2_ctor_2(Result* out, Target* target, void* arg, uint32_t mode, Holder* holder, Pair* pair);
void AS3_Value_Convert2Number(char* slots, Target** target, double* stamp);
void AS3_Value_AssignUnsafe(void* link, Counted* object);
void AS3_RefCountBaseGC_ReleaseInternal(Counted* object);

inline bool IsPointerTagged(const void* p) { return ((uintptr_t)p & 1) != 0; }

inline void ReleaseRef(Counted* object)
{
    if (object && !IsPointerTagged(object) && (object->refBits & 0x3fffff) != 0) {
        object->refBits = object->refBits - 1;
        AS3_RefCountBaseGC_ReleaseInternal(object);
    }
}

void AS3_ThunkFunc3_Func_5(void* context, Target* target, Region* region, void* arg, uint32_t mode, Holder* holder)
{
    char* base = region->base;
    Pair pair = { 0, 0 };
    Frame frame;
    frame.now = GFx_NumberUtil_NaN();
    double stamp = frame.now;
    Result& result = frame.result;
    AS3_UnboxArgV2_ctor_2(&result, target, arg, mode, holder, &pair);
    frame.stamp = stamp;
    if (!target->locked) {
        if (mode > 2) {
            Target* scratch;
            AS3_Value_Convert2Number(holder->slots, &scratch, &frame.stamp);
            stamp = frame.stamp;
        }
        if (!target->locked)
            AS3_ThunkFunc3_Method_5(base + DAT_146592948, &result.object, result.extra0, result.extra1, stamp);
    }
    if (!result.target->locked) {
        Counted* object = result.object;
        void* link = result.link;
        if (object) {
            object->refBits = object->refBits + 1;
            object->refBits &= 0x8fbfffff;
        }
        AS3_Value_AssignUnsafe(link, object);
        if (object && !IsPointerTagged(object) && (object->refBits & 0x3fffff) != 0) {
            object->refBits = object->refBits - 1;
            AS3_RefCountBaseGC_ReleaseInternal(object);
        }
    }
    ReleaseRef(result.object);
}
}   // namespace f4m_1423c2980

// @f4 0x1423c2ae0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Point,2,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Point> >::Func   as3_marshalling.h:2626
namespace f4m_1423c2af0 {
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

extern LookupFn AS3_ThunkFunc0_Method_44;
extern int32_t DAT_146592b58;

void AS3_Value_AssignUnsafe(void* target, RefObject* obj);
void AS3_RefCountBaseGC_ReleaseInternal(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        AS3_RefCountBaseGC_ReleaseInternal(obj);
    }
}

void AS3_ThunkFunc0_Func_33(void* unused, Context* ctx, Holder* holder, void* target)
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
    AS3_ThunkFunc0_Method_44(holder->unk10 + DAT_146592b58, &l.obj);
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
}   // namespace f4m_1423c2af0

// @f4 0x1423c2b90
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D,6,Scaleform::GFx::AS3::Value const ,double>::Func   as3_marshalling.h:2636
namespace f4m_1423c2ba0 {
struct CallbackObject;
struct ScriptValue;
struct NativeCallback;

struct MovieContext
{
    uint8_t movieState[0xa8];
    bool suppressCallback;
};

struct CallbackTarget
{
    void* dispatch;
    void* movie;
    char* object;
};

struct CallbackInvocation
{
    MovieContext* movie;
    CallbackObject* callback;
    double number;
};

double GFx_NumberUtil_NaN();
bool* AS3_Value_Convert2Number(const ScriptValue* value, bool* converted, double* number);
extern int32_t DAT_146592738;
extern void (*AS3_ThunkFunc1_Method_13)(void* receiver, CallbackObject* callback, double number);

void AS3_ThunkFunc1_Func_12(NativeCallback*, MovieContext* movie, const CallbackTarget* target,
                   CallbackObject* callback, uint32_t argumentCount, const ScriptValue* arguments)
{
    char* receiver = target->object;
    double defaultNumber = GFx_NumberUtil_NaN();
    CallbackInvocation invocation = {movie, callback, defaultNumber};
    if (argumentCount > 0)
    {
        bool converted;
        AS3_Value_Convert2Number(arguments, &converted, &invocation.number);
    }
    if (!movie->suppressCallback)
        AS3_ThunkFunc1_Method_13(receiver + DAT_146592738, invocation.callback, invocation.number);
}
}   // namespace f4m_1423c2ba0

// @f4 0x1423c2e20
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D,7,double>::Func   as3_marshalling.h:2626
namespace f4m_1423c2e30 {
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
void CallNumberMethodThunk_1423c2e30(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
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
}   // namespace f4m_1423c2e30

// @f4 0x1423c2e90
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle,0,double>::Func   as3_marshalling.h:2626
namespace f4m_1423c2ea0 {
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
void CallNumberMethodThunk_1423c2ea0(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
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
}   // namespace f4m_1423c2ea0

// @f4 0x1423c2f00
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D,15,bool>::Func   as3_marshalling.h:2626
namespace f4m_1423c2f10 {
// Bound native method: the target object derives from two bases, so the stored member pointer carries a this adjustment.
struct NativeBaseA_1423c2f10
{
    virtual ~NativeBaseA_1423c2f10();
};

struct NativeBaseB_1423c2f10
{
    virtual ~NativeBaseB_1423c2f10();
};

struct NativeTarget_1423c2f10 : NativeBaseA_1423c2f10, NativeBaseB_1423c2f10
{
};

extern void (NativeTarget_1423c2f10::*AS3_ThunkFunc0_Method_47)(bool& result);

struct CallState_1423c2f10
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

struct CallArgs_1423c2f10
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget_1423c2f10* target;  // 0x10
};

struct ResultValue_1423c2f10
{
    bool flag;
    uint64_t extra;

    explicit ResultValue_1423c2f10(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot_1423c2f10
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue_1423c2f10 value;  // 0x10
};

// The call keeps its inputs and the returned flag together; the method writes the flag through a reference.
struct CallContext
{
    CallState_1423c2f10* state;
    ResultSlot_1423c2f10* out;
    bool result;
};

void AS3_ThunkFunc0_Func_34(void* self, CallState_1423c2f10* state, CallArgs_1423c2f10* args, ResultSlot_1423c2f10* out)
{
    CallContext context = { state, out, false };
    (args->target->*AS3_ThunkFunc0_Method_47)(context.result);
    if (!context.state->failed)
    {
        ResultSlot_1423c2f10* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue_1423c2f10(flag);
    }
}
}   // namespace f4m_1423c2f10

// @f4 0x1423c2f70
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::Point,4,Scaleform::GFx::AS3::Value const ,double>::Func   as3_marshalling.h:2636
namespace f4m_1423c2f80 {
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
extern int DAT_146592b78;
extern void (*AS3_ThunkFunc1_Method_14)(int64_t base, void* target, double amount);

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
        AS3_ThunkFunc1_Method_14(DAT_146592b78 + base, request.target, request.amount);
    }
}
}   // namespace f4m_1423c2f80

// @f4 0x1423c3000
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D,8,Scaleform::GFx::AS3::Value const ,double>::Func   as3_marshalling.h:2636
namespace f4m_1423c3010 {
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
extern int DAT_146592758;
extern void (*AS3_ThunkFunc1_Method_15)(int64_t base, void* target, double amount);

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
        AS3_ThunkFunc1_Method_15(DAT_146592758 + base, request.target, request.amount);
    }
}
}   // namespace f4m_1423c3010

// @f4 0x1423c3090
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle,1,Scaleform::GFx::AS3::Value const ,double>::Func   as3_marshalling.h:2636
namespace f4m_1423c30a0 {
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
extern int DAT_146592bf8;
extern void (*AS3_ThunkFunc1_Method_16)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void AS3_ThunkFunc1_Func_15(void* first, Object* object, Source* source, void* target, uint32_t count, void* context)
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
        AS3_ThunkFunc1_Method_16(DAT_146592bf8 + base, request.target, request.amount);
    }
}
}   // namespace f4m_1423c30a0

// @f4 0x1423c3120
// Scaleform::GFx::AS3::ThunkFunc3<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D,16,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *,Scaleform::GFx::AS3::Instance   as3_marshalling.h:2671
namespace f4m_1423c3130 {
// src: PC_PDB_2019 0x1423c3130

struct Value
{
    enum Kind
    {
        LastPrimitive = 9,
        KindMask = 31
    };

    union VU
    {
        struct
        {
            void* VStr;   // +0x10
            void* VObj;   // +0x18
        } VS;
        double VNumber;
    };

    unsigned int Flags;   // +0x00
    int pad_04;           // +0x04
    void* Bonus;          // +0x08
    VU value;             // +0x10
};

struct VM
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
    uint64_t unknowna0;
    bool HandleException;   // +0xa8
};

// Default argument block handed to the unbox constructor.
struct DefArgs3
{
    void* Default0;   // +0x00
    void* Default1;   // +0x08
    void* Default2;   // +0x10
};

// Unboxed arguments handed to the script method.
struct __declspec(align(16)) UnboxArgV2
{
    VM* Vm;        // +0x00
    Value* Result; // +0x08
    void* Arg0;    // +0x10
    void* Arg1;    // +0x18
    uint64_t unknown20;
    uint64_t unknown28;
};

extern const unsigned char AS3_fl_geom_Vector3DTI[];   // Vector3D type info
extern void (*AS3_ThunkFunc3_Method_6)(void* self, Value* result, void* arg0, void* arg1, void* arg2);
extern int DAT_146592978;                     // this-adjust delta for the method

void AS3_UnboxArgV2_ctor_3(UnboxArgV2* self, VM* vm, Value* result, unsigned int argc, const Value* argv,
                   const DefArgs3* defaults);
void AS3_Impl_CoerceInternal(VM* vm, const void* type, Value* out, const Value* in);
void AS3_Value_ReleaseInternal(Value* value);
void AS3_Value_ReleaseWeakRef(Value* value);

// Scaleform::GFx::AS3::ThunkFunc3<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D,16,
//     Scaleform::GFx::AS3::Value const, Scaleform::GFx::AS3::Instances::fl_geom::Vector3D*,
//     Scaleform::GFx::AS3::Instances::fl_geom::Vector3D*,
//     Scaleform::GFx::AS3::Instances::fl_geom::Vector3D*>::Func
void AS3_ThunkFunc3_Func_6(const void* formal, VM* vm, const Value* obj, Value* result, unsigned int argc,
                   const Value* argv)
{
    void* instance = obj->value.VS.VStr;
    void* extra = 0;

    UnboxArgV2 args;
    {
        DefArgs3 defaults = { 0, 0, 0 };
        AS3_UnboxArgV2_ctor_3(&args, vm, result, argc, argv, &defaults);
    }

    if (!vm->HandleException && argc > 2)
    {
        Value value;
        Value* coerced = &value;
        coerced->Flags = 0;
        coerced->Bonus = 0;
        AS3_Impl_CoerceInternal(vm, AS3_fl_geom_Vector3DTI, coerced, argv + 2);
        extra = coerced->value.VS.VStr;
        int flags = coerced->Flags;
        if ((flags & 0x1f) > 9)
        {
            if ((unsigned char)(coerced->Flags >> 9) & 1)
                AS3_Value_ReleaseWeakRef(coerced);
            else
                AS3_Value_ReleaseInternal(coerced);
        }
    }

    if (!vm->HandleException)
        AS3_ThunkFunc3_Method_6((char*)instance + DAT_146592978, args.Result, args.Arg0, args.Arg1, extra);
}
}   // namespace f4m_1423c3130

// @f4 0x1423c3220
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D,9,double>::Func   as3_marshalling.h:2626
namespace f4m_1423c3230 {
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
void CallNumberMethodThunk_1423c3230(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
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
}   // namespace f4m_1423c3230

// @f4 0x1423c3290
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle,2,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Point> >::Func   as3_marshalling.h:2626
namespace f4m_1423c32a0 {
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
extern int32_t DAT_146592c08;

void AS3_Value_AssignUnsafe(void* target, RefObject* obj);
void AS3_RefCountBaseGC_ReleaseInternal(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        AS3_RefCountBaseGC_ReleaseInternal(obj);
    }
}

void AS3_ThunkFunc0_Func_35(void* unused, Context* ctx, Holder* holder, void* target)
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
    AS3_ThunkFunc0_Method_49(holder->unk10 + DAT_146592c08, &l.obj);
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
}   // namespace f4m_1423c32a0

// @f4 0x1423c3340
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_geom::Point,5,Scaleform::GFx::AS3::Value const ,double,double>::Func   as3_marshalling.h:2653
namespace f4m_1423c3350 {
// AS3_ThunkFunc2_Func_6: the script-side entry of a native method that takes two numbers: reads the first two arguments as
// numbers (GFx_NumberUtil_NaN's value for each that is missing), stopping once the call has raised an exception, and
// unless it has, calls the method held in AS3_ThunkFunc2_Method_6 on the target object. Written after the Scaleform GFx source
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

extern void (ScriptObject::*AS3_ThunkFunc2_Method_6)(ScriptValue& result, double first, double second);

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
        (object->*AS3_ThunkFunc2_Method_6)(values.result, values.first, values.second);
}
}   // namespace f4m_1423c3350

// @f4 0x1423c36b0
// Scaleform::GFx::AS3::ClassTraits::fl_geom::ColorTransform::MakeClassTraits   as3_obj_geom_colortransform.cpp:265
namespace f4m_1423c36c0 {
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
extern const ClassInfo AS3_fl_geom_ColorTransformCI;
extern const void* const DAT_142f0ad40[];
extern const void* const DAT_142f0acc0[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_geom {
class ColorTransform
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    ColorTransform(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor(this, vm, ci);
        vtable = DAT_142f0ad40;
    }
    static Pickable<ColorTransform> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_geom {
class ColorTransform
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    ColorTransform(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor_2(this, vm, ci);
        vtable = DAT_142f0acc0;
    }
};
}}

namespace Classes { namespace fl_geom {
class ColorTransform;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f0a0a0 (TypeInfo "ColorTransform", package "flash.geom"; its factory slot is this function)
Pickable<ClassTraits::fl_geom::ColorTransform> ClassTraits::fl_geom::ColorTransform::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<ColorTransform> ctr(new (mh) ColorTransform(vm, AS3_fl_geom_ColorTransformCI));
    Pickable<InstanceTraits::fl_geom::ColorTransform> itr(new (mh) InstanceTraits::fl_geom::ColorTransform(vm, AS3_fl_geom_ColorTransformCI));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        AS3_Class_ctor(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_1423c36c0

// @f4 0x1423c38d0
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_geom::ColorTransform>   as3_value.h:712
namespace f4m_1423c38e0 {
void AS3_Value_Pick(void* apThis);

void* AS3_Value_op_assign(void* apThis)
{
	AS3_Value_Pick(apThis);
	return apThis;
}
}   // namespace f4m_1423c38e0

// @f4 0x1423c38f0
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D>   as3_value.h:712
namespace f4m_1423c3900 {
void AS3_Value_Pick(void* apThis);

void* AS3_Value_op_assign_2(void* apThis)
{
	AS3_Value_Pick(apThis);
	return apThis;
}
}   // namespace f4m_1423c3900

// @f4 0x1423c3910
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_geom::Matrix>   as3_value.h:712
namespace f4m_1423c3920 {
void AS3_Value_Pick(void* apThis);

void* AS3_Value_op_assign_3(void* apThis)
{
	AS3_Value_Pick(apThis);
	return apThis;
}
}   // namespace f4m_1423c3920

// @f4 0x1423c3930
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_geom::PerspectiveProjection>   as3_value.h:712
namespace f4m_1423c3940 {
void AS3_Value_Pick(void* apThis);

void* AS3_Value_op_assign_4(void* apThis)
{
	AS3_Value_Pick(apThis);
	return apThis;
}
}   // namespace f4m_1423c3940

// @f4 0x1423c3950
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_geom::Point>   as3_value.h:712
namespace f4m_1423c3960 {
void AS3_Value_Pick(void* apThis);

void* AS3_Value_op_assign_5(void* apThis)
{
	AS3_Value_Pick(apThis);
	return apThis;
}
}   // namespace f4m_1423c3960

// @f4 0x1423c3970
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle>   as3_value.h:712
namespace f4m_1423c3980 {
void AS3_Value_Pick(void* apThis);

void* AS3_Value_op_assign_6(void* apThis)
{
	AS3_Value_Pick(apThis);
	return apThis;
}
}   // namespace f4m_1423c3980

// @f4 0x1423c3990
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_geom::Transform>   as3_value.h:712
namespace f4m_1423c39a0 {
void AS3_Value_Pick(void* apThis);

void* AS3_Value_op_assign_7(void* apThis)
{
	AS3_Value_Pick(apThis);
	return apThis;
}
}   // namespace f4m_1423c39a0

// @f4 0x1423c39b0
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D>   as3_value.h:712
namespace f4m_1423c39c0 {
void AS3_Value_Pick(void* apThis);

void* AS3_Value_op_assign_8(void* apThis)
{
	AS3_Value_Pick(apThis);
	return apThis;
}
}   // namespace f4m_1423c39c0

// @f4 0x1423c3a10
// Scaleform::GFx::AS3::VM::ConstructBuiltinObject<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D>   as3_vm.h:2400
namespace f4m_1423c3a20 {
void AS3_VM_constructBuiltinObject(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int, unsigned __int64);

unsigned __int64 AS3_VM_ConstructBuiltinObject(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned int auiArg4, unsigned __int64 auiArg5)
{
	AS3_VM_constructBuiltinObject(auiArg0, auiArg1, auiArg2, auiArg3, (unsigned int)auiArg4, auiArg5);
	return auiArg1;
}
}   // namespace f4m_1423c3a20

// @f4 0x1423c3a40
// Scaleform::GFx::AS3::VM::ConstructBuiltinObject<Scaleform::GFx::AS3::Instances::fl_geom::Matrix>   as3_vm.h:2400
namespace f4m_1423c3a50 {
void AS3_VM_constructBuiltinObject(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int, unsigned __int64);

unsigned __int64 AS3_VM_ConstructBuiltinObject_2(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned int auiArg4, unsigned __int64 auiArg5)
{
	AS3_VM_constructBuiltinObject(auiArg0, auiArg1, auiArg2, auiArg3, (unsigned int)auiArg4, auiArg5);
	return auiArg1;
}
}   // namespace f4m_1423c3a50

// @f4 0x1423c3a70
// Scaleform::GFx::AS3::VM::ConstructBuiltinObject<Scaleform::GFx::AS3::Instances::fl_geom::Point>   as3_vm.h:2400
namespace f4m_1423c3a80 {
void AS3_VM_constructBuiltinObject(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int, unsigned __int64);

unsigned __int64 AS3_VM_ConstructBuiltinObject_3(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned int auiArg4, unsigned __int64 auiArg5)
{
	AS3_VM_constructBuiltinObject(auiArg0, auiArg1, auiArg2, auiArg3, (unsigned int)auiArg4, auiArg5);
	return auiArg1;
}
}   // namespace f4m_1423c3a80

// @f4 0x1423c3aa0
// Scaleform::GFx::AS3::VM::ConstructBuiltinObject<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D>   as3_vm.h:2400
namespace f4m_1423c3ab0 {
void AS3_VM_constructBuiltinObject(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int, unsigned __int64);

unsigned __int64 AS3_VM_ConstructBuiltinObject_4(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned int auiArg4, unsigned __int64 auiArg5)
{
	AS3_VM_constructBuiltinObject(auiArg0, auiArg1, auiArg2, auiArg3, (unsigned int)auiArg4, auiArg5);
	return auiArg1;
}
}   // namespace f4m_1423c3ab0

// @f4 0x1423c3b30
// Scaleform::GFx::AS3::Convert<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D *,Scaleform::GFx::AS3::Value>   as3_marshalling.h:1209
namespace f4m_1423c3b40 {
struct ScriptContext;
struct PropertyName;
struct ScriptValue;

extern const PropertyName AS3_fl_geom_Matrix3DTI;
void AS3_Impl_CoerceInternal(ScriptContext* context, const PropertyName* name,
                  ScriptValue* result, const ScriptValue* argument) throw();
void AS3_Value_ReleaseInternal(ScriptValue* value) throw();
void AS3_Value_ReleaseWeakRef(ScriptValue* value) throw();

struct ScriptValue
{
    int32_t flags;
    void* reference;
    uint64_t payload;
    uint64_t extendedPayload;

    ScriptValue() : flags(0), reference(0) {}

    ~ScriptValue() throw()
    {
        int32_t type = flags;
        if ((type & 0x1f) > 9)
        {
            if ((static_cast<uint8_t>(static_cast<uint32_t>(type) >> 9) & 1) ? true : false)
                AS3_Value_ReleaseWeakRef(this);
            else
                AS3_Value_ReleaseInternal(this);
        }
    }
};

void GFx_AS3_Convert(ScriptContext* context, uint64_t& payload, const ScriptValue* argument)
{
    ScriptValue value;
    AS3_Impl_CoerceInternal(context, &AS3_fl_geom_Matrix3DTI, &value, argument);
    payload = value.payload;
}
}   // namespace f4m_1423c3b40

// @f4 0x1423c3b90
// Scaleform::GFx::AS3::Convert<Scaleform::GFx::AS3::Instances::fl_geom::PerspectiveProjection *,Scaleform::GFx::AS3::Value>   as3_marshalling.h:1209
namespace f4m_1423c3ba0 {
extern const unsigned char AS3_fl_geom_PerspectiveProjectionTI[];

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

extern "C" void AS3_Impl_CoerceInternal(void* vm, const unsigned char* typeInfo, AS3Value* to,
                              const AS3Value* from);
extern "C" void AS3_Value_ReleaseInternal(AS3Value* value);
extern "C" void AS3_Value_ReleaseWeakRef(AS3Value* value);

// Scaleform::GFx::AS3::Convert<Scaleform::GFx::AS3::Instances::fl_geom::PerspectiveProjection *,Scaleform::GFx::AS3::Value>
// src: PDB 1.10.155
void GFx_AS3_Convert_2(void* vm, void** to, const AS3Value* from)
{
    AS3Value v;
    v.Flags = 0;
    v.pWeakProxy = nullptr;
    AS3_Impl_CoerceInternal(vm, AS3_fl_geom_PerspectiveProjectionTI, &v, from);
    int flags = v.Flags;
    *to = v.value.VS.VStr;
    if ((flags & 0x1f) > 9)
    {
        if (((unsigned char)((unsigned int)flags >> 9)) & 1)
            AS3_Value_ReleaseWeakRef(&v);
        else
            AS3_Value_ReleaseInternal(&v);
    }
}
}   // namespace f4m_1423c3ba0

// @f4 0x1423c3bf0
// Scaleform::GFx::AS3::ConvertUnsafe<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::ColorTransform> >   as3_marshalling.h:1201
namespace f4m_1423c3c00 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// Reference-counted garbage-collected base, 328th generation.
// src: PDB 1.10.155
class RefCountBaseGC
{
public:
    void* __vftable;
    void* _pRCC;
    const RefCountBaseGC* pNext;
    const RefCountBaseGC* pPrev;
    unsigned int RefCount;
};

// src: PDB 1.10.155
template <class T>
class SPtr
{
public:
    T* pObject;
};

class Value;

namespace Instances {
namespace fl_geom {

// src: PDB 1.10.155
class ColorTransform : public RefCountBaseGC
{
};

} // namespace fl_geom
} // namespace Instances

// Value::AssignUnsafe  // src: PDB 1.10.155
void AS3_Value_AssignUnsafe(Value* to, RefCountBaseGC* pobject);

// RefCountBaseGC<328>::ReleaseInternal  // src: PDB 1.10.155
void AS3_RefCountBaseGC_ReleaseInternal(RefCountBaseGC* self);

// ConvertUnsafe<Value, SPtr<ColorTransform>>  // src: PDB 1.10.155
void GFx_AS3_ConvertUnsafe(Value* to, const SPtr<Instances::fl_geom::ColorTransform>* from)
{
    Instances::fl_geom::ColorTransform* pObject = from->pObject;

    if (pObject != nullptr)
        pObject->RefCount = (pObject->RefCount + 1) & 0x8FBFFFFF;

    AS3_Value_AssignUnsafe(to, pObject);

    if (pObject != nullptr && ((uintptr_t)pObject & 1) == 0)
    {
        unsigned int refCount = pObject->RefCount;
        if ((refCount & 0x3FFFFF) != 0)
        {
            pObject->RefCount = refCount - 1;
            AS3_RefCountBaseGC_ReleaseInternal(pObject);
        }
    }
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1423c3c00

// @f4 0x1423c3c40
// Scaleform::GFx::AS3::ConvertUnsafe<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D> >   as3_marshalling.h:1201
namespace f4m_1423c3c50 {
struct GCObject1423c3c50;
extern void AS3_RefCountBaseGC_ReleaseInternal(GCObject1423c3c50* object) throw();

// A garbage-collected object: the low 22 bits of refCount count references, the high bits are collector flags.
struct GCObject1423c3c50 {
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
struct GCPtr1423c3c50 {
    GCObject1423c3c50* object;

    GCPtr1423c3c50(const GCPtr1423c3c50& other) : object(other.object)
    {
        if (object) {
            object->AddRef();
        }
    }
    ~GCPtr1423c3c50()
    {
        if (object && !(reinterpret_cast<uintptr_t>(object) & 1)) {
            object->Release();
        }
    }
};

struct GCHolder1423c3c50;
extern void AS3_Value_AssignUnsafe(GCHolder1423c3c50* holder, GCObject1423c3c50* object) throw();

// src: reasoned name (holds a reference to the object across the call)
void GCHolder1423c3c50_Set(GCHolder1423c3c50* holder, const GCPtr1423c3c50& value)
{
    GCPtr1423c3c50 held(value);
    AS3_Value_AssignUnsafe(holder, held.object);
}
}   // namespace f4m_1423c3c50

// @f4 0x1423c3c90
// Scaleform::GFx::AS3::ConvertUnsafe<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Matrix> >   as3_marshalling.h:1201
namespace f4m_1423c3ca0 {
struct GCObject1423c3ca0;
extern void AS3_RefCountBaseGC_ReleaseInternal(GCObject1423c3ca0* object) throw();

// A garbage-collected object: the low 22 bits of refCount count references, the high bits are collector flags.
struct GCObject1423c3ca0 {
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
struct GCPtr1423c3ca0 {
    GCObject1423c3ca0* object;

    GCPtr1423c3ca0(const GCPtr1423c3ca0& other) : object(other.object)
    {
        if (object) {
            object->AddRef();
        }
    }
    ~GCPtr1423c3ca0()
    {
        if (object && !(reinterpret_cast<uintptr_t>(object) & 1)) {
            object->Release();
        }
    }
};

struct GCHolder1423c3ca0;
extern void AS3_Value_AssignUnsafe(GCHolder1423c3ca0* holder, GCObject1423c3ca0* object) throw();

// src: reasoned name (holds a reference to the object across the call)
void GCHolder1423c3ca0_Set(GCHolder1423c3ca0* holder, const GCPtr1423c3ca0& value)
{
    GCPtr1423c3ca0 held(value);
    AS3_Value_AssignUnsafe(holder, held.object);
}
}   // namespace f4m_1423c3ca0

// @f4 0x1423c3ce0
// Scaleform::GFx::AS3::ConvertUnsafe<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::PerspectiveProjection> >   as3_marshalling.h:1201
namespace f4m_1423c3cf0 {
struct GCObject1423c3cf0;
extern void AS3_RefCountBaseGC_ReleaseInternal(GCObject1423c3cf0* object) throw();

// A garbage-collected object: the low 22 bits of refCount count references, the high bits are collector flags.
struct GCObject1423c3cf0 {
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
struct GCPtr1423c3cf0 {
    GCObject1423c3cf0* object;

    GCPtr1423c3cf0(const GCPtr1423c3cf0& other) : object(other.object)
    {
        if (object) {
            object->AddRef();
        }
    }
    ~GCPtr1423c3cf0()
    {
        if (object && !(reinterpret_cast<uintptr_t>(object) & 1)) {
            object->Release();
        }
    }
};

struct GCHolder1423c3cf0;
extern void AS3_Value_AssignUnsafe(GCHolder1423c3cf0* holder, GCObject1423c3cf0* object) throw();

// src: reasoned name (holds a reference to the object across the call)
void GCHolder1423c3cf0_Set(GCHolder1423c3cf0* holder, const GCPtr1423c3cf0& value)
{
    GCPtr1423c3cf0 held(value);
    AS3_Value_AssignUnsafe(holder, held.object);
}
}   // namespace f4m_1423c3cf0

// @f4 0x1423c3e70
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D,10,0,Scaleform::GFx::ASString const &>   as3_obj_geom_matrix3d.cpp:43
namespace f4m_1423c3e80 {
uint64_t GFx_ASStringManager_CreateConstStringNode(uint64_t, uint64_t, uint32_t, uint32_t);

extern unsigned char DAT_142ebe640[];

uint64_t AS3_Impl_GetMethodDefArg(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x208);
    const uint64_t callResult1 = GFx_ASStringManager_CreateConstStringNode(value1, reinterpret_cast<uintptr_t>(DAT_142ebe640), static_cast<uint32_t>(static_cast<uint64_t>(0) + 0xb), 0);
    *reinterpret_cast<uint64_t*>(arg1) = callResult1;
    *reinterpret_cast<uint32_t*>(callResult1 + 0x18) = (*reinterpret_cast<const uint32_t*>(callResult1 + 0x18) + 1);
    return arg1;
}
}   // namespace f4m_1423c3e80

// @f4 0x1423c3f80
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D,21,1,Scaleform::GFx::ASString const &>   as3_obj_geom_matrix3d.cpp:50
namespace f4m_1423c3f90 {
// Reference-counted modifier produced by the factory; +0x18 is its count.
struct Modifier {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;       // +0x18
};

// Component whose factory at +0x208 creates named modifiers.  src: reasoned name.
struct CameraComponent {
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078, unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8, unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138, unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8, unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8, unk200;
    void* modifierFactory;  // +0x208
};

// Holder that keeps the produced modifier at +0x00.  src: reasoned name ("eulerAngles" member).
struct EulerAngleModifierHolder {
    Modifier* modifier;     // +0x00
};

// Looks up a named modifier through the component's factory.
extern "C" Modifier* GFx_ASStringManager_CreateConstStringNode(void* factory, const char* name, int nameLength, int flags);

EulerAngleModifierHolder* CreateEulerAngleModifier(EulerAngleModifierHolder* self, CameraComponent* component)
{
    void* factory = component->modifierFactory;
    Modifier* modifier = GFx_ASStringManager_CreateConstStringNode(factory, "eulerAngles", 11, 0);
    self->modifier = modifier;
    ++modifier->refCount;
    return self;
}
}   // namespace f4m_1423c3f90

// @f4 0x1423c4560
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_geom::ColorTransform>   as3_value.h:675
namespace f4m_1423c4570 {
// AS3_Value_Pick_2: a sort entry point: passes the range and the (empty) comparison object on to AS3_Value_Pick. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_1423c4570 {
};

void AS3_Value_Pick(void* a_first, void* a_last, Less_1423c4570 a_pred);

void AS3_Value_Pick_2(void* a_first, void* a_last, Less_1423c4570 a_pred)
{
    AS3_Value_Pick(a_first, a_last, a_pred);
}
}   // namespace f4m_1423c4570

// @f4 0x1423c4570
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D>   as3_value.h:675
namespace f4m_1423c4580 {
// AS3_Value_Pick_3: a sort entry point: passes the range and the (empty) comparison object on to AS3_Value_Pick. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_1423c4580 {
};

void AS3_Value_Pick(void* a_first, void* a_last, Less_1423c4580 a_pred);

void AS3_Value_Pick_3(void* a_first, void* a_last, Less_1423c4580 a_pred)
{
    AS3_Value_Pick(a_first, a_last, a_pred);
}
}   // namespace f4m_1423c4580

// @f4 0x1423c4580
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_geom::Matrix>   as3_value.h:675
namespace f4m_1423c4590 {
// AS3_Value_Pick_4: a sort entry point: passes the range and the (empty) comparison object on to AS3_Value_Pick. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_1423c4590 {
};

void AS3_Value_Pick(void* a_first, void* a_last, Less_1423c4590 a_pred);

void AS3_Value_Pick_4(void* a_first, void* a_last, Less_1423c4590 a_pred)
{
    AS3_Value_Pick(a_first, a_last, a_pred);
}
}   // namespace f4m_1423c4590

// @f4 0x1423c4590
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_geom::PerspectiveProjection>   as3_value.h:675
namespace f4m_1423c45a0 {
// AS3_Value_Pick_5: a sort entry point: passes the range and the (empty) comparison object on to AS3_Value_Pick. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_1423c45a0 {
};

void AS3_Value_Pick(void* a_first, void* a_last, Less_1423c45a0 a_pred);

void AS3_Value_Pick_5(void* a_first, void* a_last, Less_1423c45a0 a_pred)
{
    AS3_Value_Pick(a_first, a_last, a_pred);
}
}   // namespace f4m_1423c45a0

// @f4 0x1423c45a0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_geom::Point>   as3_value.h:675
namespace f4m_1423c45b0 {
// Sets a handle's payload pointer and the value that goes with it.
void AS3_Value_Pick(void* handle, void* value);

// The pointer a payload record carries; the whole record is passed by value.
struct HandlePayload
{
    void* pointer;  // 0x00
};

// Rebinds a handle to the payload record and value it is given.
void AS3_Value_Pick_6(HandlePayload payload, void* value)
{
    AS3_Value_Pick(payload.pointer, value);
}
}   // namespace f4m_1423c45b0

// @f4 0x1423c45b0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle>   as3_value.h:675
namespace f4m_1423c45c0 {
// AS3_Value_Pick_7: a sort entry point: passes the range and the (empty) comparison object on to AS3_Value_Pick. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_1423c45c0 {
};

void AS3_Value_Pick(void* a_first, void* a_last, Less_1423c45c0 a_pred);

void AS3_Value_Pick_7(void* a_first, void* a_last, Less_1423c45c0 a_pred)
{
    AS3_Value_Pick(a_first, a_last, a_pred);
}
}   // namespace f4m_1423c45c0

// @f4 0x1423c45c0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_geom::Transform>   as3_value.h:675
namespace f4m_1423c45d0 {
// AS3_Value_Pick_8: a sort entry point: passes the range and the (empty) comparison object on to AS3_Value_Pick. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_1423c45d0 {
};

void AS3_Value_Pick(void* a_first, void* a_last, Less_1423c45d0 a_pred);

void AS3_Value_Pick_8(void* a_first, void* a_last, Less_1423c45d0 a_pred)
{
    AS3_Value_Pick(a_first, a_last, a_pred);
}
}   // namespace f4m_1423c45d0

// @f4 0x1423c45d0
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D>   as3_value.h:675
namespace f4m_1423c45e0 {
// AS3_Value_Pick_9: a sort entry point: passes the range and the (empty) comparison object on to AS3_Value_Pick. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_1423c45e0 {
};

void AS3_Value_Pick(void* a_first, void* a_last, Less_1423c45e0 a_pred);

void AS3_Value_Pick_9(void* a_first, void* a_last, Less_1423c45e0 a_pred)
{
    AS3_Value_Pick(a_first, a_last, a_pred);
}
}   // namespace f4m_1423c45e0

// @f4 0x1423c45e0
// Scaleform::GFx::AS3::ReadArg<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D *>   as3_marshalling.h:2617
namespace f4m_1423c45f0 {

struct Result {
    uint32_t flags;    // +0x00
    uint32_t pad_04;
    void* field_08;    // +0x08
    void* field_10;    // +0x10
}; // sizeof 0x18

extern void AS3_Impl_CoerceInternal(void* a, void* descriptor, Result* out, uint64_t key);
extern void AS3_Value_ReleaseWeakRef(Result* r);
extern void AS3_Value_ReleaseInternal(Result* r);
extern char AS3_fl_geom_Matrix3DTI;

void GFx_AS3_ReadArg(void* a, uint32_t b, void** c, uint32_t d, uint64_t e)
{
    if (d <= b)
        return;

    Result result;
    result.flags = 0;
    result.field_08 = 0;
    AS3_Impl_CoerceInternal(a, &AS3_fl_geom_Matrix3DTI, &result, e + ((uint64_t)b << 5));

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
}   // namespace f4m_1423c45f0

// @f4 0x1423c4650
// Scaleform::GFx::AS3::ReadArg<Scaleform::GFx::AS3::Instances::fl_geom::PerspectiveProjection *>   as3_marshalling.h:2617
namespace f4m_1423c4660 {
// A 32-byte script value: flags (the kind in the low five bits), a spare word, and the value itself.
struct Value {
    // The kinds of value; kinds above KIND_LAST_PLAIN hold a reference.
    enum Kind { KIND_LAST_PLAIN = 9 };

    Value() throw() : flags(0), bonus(0) {}
    ~Value() throw()
    {
        if (GetKind() > KIND_LAST_PLAIN) {
            if (IsWeakRef()) {
                AS3_Value_ReleaseWeakRef();
            } else {
                AS3_Value_ReleaseInternal();
            }
        }
    }

    Kind GetKind() const throw() { return static_cast<Kind>(flags & 0x1F); }
    // Whether the reference held is a weak one.
    bool IsWeakRef() const throw() { return (flags >> 9) & 1; }

    void AS3_Value_ReleaseWeakRef() throw();
    void AS3_Value_ReleaseInternal() throw();

    uint32_t flags;
    void* bonus;
    void* object;
    void* extra;
};

struct TypeTraits;
extern TypeTraits AS3_fl_geom_PerspectiveProjectionTI;

struct ScriptObject {
    void AS3_Impl_CoerceInternal(TypeTraits* traits, Value* result, const Value* source) throw();
    void GFx_AS3_ReadArg_2(uint32_t index, void** object, uint32_t argCount, const Value* args);
};

// Reads the argument at `index`, when the call has that many, as an object of the fixed type and stores it in
// `object`.
void ScriptObject::GFx_AS3_ReadArg_2(uint32_t index, void** object, uint32_t argCount, const Value* args)
{
    if (argCount > index) {
        Value converted;
        AS3_Impl_CoerceInternal(&AS3_fl_geom_PerspectiveProjectionTI, &converted, &args[index]);
        *object = converted.object;
    }
}
}   // namespace f4m_1423c4660

// @f4 0x1423c46c0
// Scaleform::GFx::AS3::Impl::Coerce<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D *>::Coerce<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D *   as3_marshalling.h:999
namespace f4m_1423c46d0 {
namespace Scaleform { namespace GFx { namespace AS3 {

class Value;
void AS3_Value_ReleaseInternal(Value* value) throw();  // ReleaseInternal
void AS3_Value_ReleaseWeakRef(Value* value) throw();  // ReleaseWeakRef

// src: Scaleform SDK (AS3::Value: flags with the kind in the low 5 bits, bonus, value)
class Value
{
public:
    Value() : flags(0), bonus(0) {}
    ~Value() throw()
    {
        if ((int)kind > 9)
        {
            if (IsWeakRef())
                AS3_Value_ReleaseWeakRef(this);
            else
                AS3_Value_ReleaseInternal(this);
        }
    }

    union
    {
        uint32_t flags;  // 00
        struct
        {
            uint32_t kind : 5;
            uint32_t unknown : 4;
            uint32_t weakRef : 1;
        };
    };
    bool IsWeakRef() const { return weakRef != 0; }

    void* bonus;     // 08
    void* value;     // 10
};

class Object;
extern const char AS3_fl_geom_Matrix3DTI[];

void AS3_Impl_CoerceInternal(Object* object, const char* name, Value& result) throw();

struct ObjectSlot
{
    ObjectSlot& Impl_Coerce_ctor(Object* object, void** result);
};

ObjectSlot& ObjectSlot::Impl_Coerce_ctor(Object* object, void** result)
{
    Value value;
    AS3_Impl_CoerceInternal(object, AS3_fl_geom_Matrix3DTI, value);
    *result = value.value;
    return *this;
}

}}}
}   // namespace f4m_1423c46d0

// @f4 0x1423c4740
// Scaleform::GFx::AS3::Impl::Coerce<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Instances::fl_geom::PerspectiveProjection *>::Coerce<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Instances::fl_geo   as3_marshalling.h:999
namespace f4m_1423c4750 {
// Reads a named weak-handle variant member into an output slot; the temporary variant releases its value on scope exit.

struct Variant_1423c4750;
void AS3_Value_ReleaseWeakRef(Variant_1423c4750* v) throw();
void AS3_Value_ReleaseInternal(Variant_1423c4750* v) throw();

struct Variant_1423c4750
{
    unsigned int type;
    unsigned __int64 data;
    unsigned __int64 aux;

    Variant_1423c4750() : type(0), data(0) {}
    ~Variant_1423c4750()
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

extern const char AS3_fl_geom_PerspectiveProjectionTI[];
void AS3_Impl_CoerceInternal(void* source, const char* name, Variant_1423c4750* out) throw();

void* Impl_Coerce_ctor_2(void* self, void* source, unsigned __int64* out)
{
    Variant_1423c4750 value;
    AS3_Impl_CoerceInternal(source, AS3_fl_geom_PerspectiveProjectionTI, &value);
    *out = value.aux;
    return self;
}
}   // namespace f4m_1423c4750

// @f4 0x1423c47c0
// Scaleform::GFx::AS3::Impl::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::ColorTransform>,Scaleform::GFx::AS3::Value>::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<Scalefo   as3_marshalling.h:683
namespace f4m_1423c47d0 {
// Forwards a tagged handle to a setter, then releases the by-value handle.

struct HandleEntry_1423c47d0
{
    void* vtable;
    void* owner;
    void* data;
    unsigned long long flags;
    unsigned int refCount;
};

void AS3_Value_AssignUnsafe(void* target, HandleEntry_1423c47d0* entry) throw();
void AS3_RefCountBaseGC_ReleaseInternal(HandleEntry_1423c47d0* entry);

struct TaggedHandle_1423c47d0
{
    HandleEntry_1423c47d0* entry;

    TaggedHandle_1423c47d0(const TaggedHandle_1423c47d0& other) : entry(other.entry) {}

    ~TaggedHandle_1423c47d0()
    {
        HandleEntry_1423c47d0* current = entry;
        if (current) {
            if ((unsigned long long)current & 1) {
                entry = (HandleEntry_1423c47d0*)((char*)current - 1);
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

struct HandleSink_1423c47d0
{
    HandleSink_1423c47d0* Impl_ConvertUnsafe_ctor(void* target, TaggedHandle_1423c47d0 handle);
};

HandleSink_1423c47d0* HandleSink_1423c47d0::Impl_ConvertUnsafe_ctor(void* target, TaggedHandle_1423c47d0 handle)
{
    AS3_Value_AssignUnsafe(target, handle.entry);
    return this;
}
}   // namespace f4m_1423c47d0

// @f4 0x1423c4830
// Scaleform::GFx::AS3::Impl::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D>,Scaleform::GFx::AS3::Value>::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<Scaleform::GF   as3_marshalling.h:683
namespace f4m_1423c4840 {
// Forwards a tagged handle to a setter, then releases the by-value handle.

struct HandleEntry_1423c4840
{
    void* vtable;
    void* owner;
    void* data;
    unsigned long long flags;
    unsigned int refCount;
};

void AS3_Value_AssignUnsafe(void* target, HandleEntry_1423c4840* entry) throw();
void AS3_RefCountBaseGC_ReleaseInternal(HandleEntry_1423c4840* entry);

struct TaggedHandle_1423c4840
{
    HandleEntry_1423c4840* entry;

    TaggedHandle_1423c4840(const TaggedHandle_1423c4840& other) : entry(other.entry) {}

    ~TaggedHandle_1423c4840()
    {
        HandleEntry_1423c4840* current = entry;
        if (current) {
            if ((unsigned long long)current & 1) {
                entry = (HandleEntry_1423c4840*)((char*)current - 1);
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

struct HandleSink_1423c4840
{
    HandleSink_1423c4840* Impl_ConvertUnsafe_ctor_2(void* target, TaggedHandle_1423c4840 handle);
};

HandleSink_1423c4840* HandleSink_1423c4840::Impl_ConvertUnsafe_ctor_2(void* target, TaggedHandle_1423c4840 handle)
{
    AS3_Value_AssignUnsafe(target, handle.entry);
    return this;
}
}   // namespace f4m_1423c4840

// @f4 0x1423c48a0
// Scaleform::GFx::AS3::Impl::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Matrix>,Scaleform::GFx::AS3::Value>::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<Scaleform::GFx:   as3_marshalling.h:683
namespace f4m_1423c48b0 {
// Forwards a tagged handle to a setter, then releases the by-value handle.

struct HandleEntry_1423c48b0
{
    void* vtable;
    void* owner;
    void* data;
    unsigned long long flags;
    unsigned int refCount;
};

void AS3_Value_AssignUnsafe(void* target, HandleEntry_1423c48b0* entry) throw();
void AS3_RefCountBaseGC_ReleaseInternal(HandleEntry_1423c48b0* entry);

struct TaggedHandle_1423c48b0
{
    HandleEntry_1423c48b0* entry;

    TaggedHandle_1423c48b0(const TaggedHandle_1423c48b0& other) : entry(other.entry) {}

    ~TaggedHandle_1423c48b0()
    {
        HandleEntry_1423c48b0* current = entry;
        if (current) {
            if ((unsigned long long)current & 1) {
                entry = (HandleEntry_1423c48b0*)((char*)current - 1);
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

struct HandleSink_1423c48b0
{
    HandleSink_1423c48b0* Impl_ConvertUnsafe_ctor_3(void* target, TaggedHandle_1423c48b0 handle);
};

HandleSink_1423c48b0* HandleSink_1423c48b0::Impl_ConvertUnsafe_ctor_3(void* target, TaggedHandle_1423c48b0 handle)
{
    AS3_Value_AssignUnsafe(target, handle.entry);
    return this;
}
}   // namespace f4m_1423c48b0

// @f4 0x1423c4910
// Scaleform::GFx::AS3::Impl::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::PerspectiveProjection>,Scaleform::GFx::AS3::Value>::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<   as3_marshalling.h:683
namespace f4m_1423c4920 {
struct GcObject {
    void* dispatch;
    uintptr_t collectorAndFlags;
    GcObject* next;
    GcObject* previous;
    uint32_t referenceState;
};

extern void AS3_RefCountBaseGC_ReleaseInternal(GcObject* object);

struct GcPointer {
    uintptr_t taggedObject;

    void Release() {
        if (taggedObject) {
            if (taggedObject & 1) {
                --taggedObject;
            } else {
                GcObject* object = reinterpret_cast<GcObject*>(taggedObject);
                if (object->referenceState & 0x3fffff) {
                    --object->referenceState;
                    AS3_RefCountBaseGC_ReleaseInternal(object);
                }
            }
        }
    }
};

struct ScriptValue;
struct ScriptBinding;

extern void AS3_Value_AssignUnsafe(ScriptValue* value, GcPointer object);

ScriptBinding* Impl_ConvertUnsafe_ctor_4(ScriptBinding* binding, ScriptValue* value, GcPointer* object) {
    AS3_Value_AssignUnsafe(value, *object);
    object->Release();
    return binding;
}
}   // namespace f4m_1423c4920

// @f4 0x1423c4c60
// Scaleform::Render::Matrix4x4<double>::Matrix4x4<double>   render_matrix4x4.h:132
namespace f4m_1423c4c70 {
void Render_Matrix4x4_MultiplyMatrix_NonOpt(void* apThis);

void* Render_Matrix4x4_ctor(void* apThis)
{
	Render_Matrix4x4_MultiplyMatrix_NonOpt(apThis);
	return apThis;
}
}   // namespace f4m_1423c4c70

// @f4 0x1423c4dd0
// Scaleform::Render::Matrix4x4<double>::Matrix4x4<double>   render_matrix4x4.h:115
namespace f4m_1423c4de0 {
uint64_t memset_f(uint64_t, uint32_t, uint32_t);

uint64_t Render_Matrix4x4_ctor_2(uint64_t arg1)
{
    memset_f(arg1, 0, 0x80);
    *reinterpret_cast<uint64_t*>(arg1) = 0x3ff0000000000000ULL;
    *reinterpret_cast<uint64_t*>(arg1 + 0x28) = 0x3ff0000000000000ULL;
    *reinterpret_cast<uint64_t*>(arg1 + 0x50) = 0x3ff0000000000000ULL;
    *reinterpret_cast<uint64_t*>(arg1 + 0x78) = 0x3ff0000000000000ULL;
    return arg1;
}
}   // namespace f4m_1423c4de0

// @f4 0x1423c5060
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_geom::ColorTransform *>::UnboxArgV1<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instance   as3_marshalling.h:2268
namespace f4m_1423c5070 {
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

extern char AS3_fl_geom_ColorTransformTI;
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
        AS3_Impl_CoerceInternal(first, &AS3_fl_geom_ColorTransformTI, &result, extra);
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
}   // namespace f4m_1423c5070

// @f4 0x1423c50f0
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D *>::UnboxArgV1<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_   as3_marshalling.h:2268
namespace f4m_1423c5100 {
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

extern char AS3_fl_geom_Matrix3DTI;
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
        AS3_Impl_CoerceInternal(first, &AS3_fl_geom_Matrix3DTI, &result, extra);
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
}   // namespace f4m_1423c5100

// @f4 0x1423c5180
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_geom::Matrix *>::UnboxArgV1<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_ge   as3_marshalling.h:2268
namespace f4m_1423c5190 {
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

extern char AS3_fl_geom_MatrixTI;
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
        AS3_Impl_CoerceInternal(first, &AS3_fl_geom_MatrixTI, &result, extra);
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
}   // namespace f4m_1423c5190

// @f4 0x1423c5210
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_geom::PerspectiveProjection *>::UnboxArgV1<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::I   as3_marshalling.h:2268
namespace f4m_1423c5220 {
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

extern char AS3_fl_geom_PerspectiveProjectionTI;
void AS3_Impl_CoerceInternal(uint64_t first, void* table, Result* result, uint64_t extra);
void AS3_Value_ReleaseInternal(Result* result);
void AS3_Value_ReleaseWeakRef(Result* result);

// Fills the record from its arguments; when the flag is set, asks a callee for a result and
// reports it through the second callee when its low flag bits are high.
Record* AS3_UnboxArgV1_ctor_4(Record* self, uint64_t first, uint64_t second, int flag, uint64_t extra, uint64_t* source) {
    self->first = first;
    self->second = second;
    self->third = *source;
    if (flag != 0) {
        Result result;
        result.flags = 0;
        result.key = 0;
        AS3_Impl_CoerceInternal(first, &AS3_fl_geom_PerspectiveProjectionTI, &result, extra);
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
}   // namespace f4m_1423c5220

// @f4 0x1423c52a0
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_geom::Point *>::UnboxArgV1<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_geo   as3_marshalling.h:2268
namespace f4m_1423c52b0 {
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

extern char AS3_fl_geom_PointTI;
void AS3_Impl_CoerceInternal(uint64_t first, void* table, Result* result, uint64_t extra);
void AS3_Value_ReleaseInternal(Result* result);
void AS3_Value_ReleaseWeakRef(Result* result);

// Fills the record from its arguments; when the flag is set, asks a callee for a result and
// reports it through the second callee when its low flag bits are high.
Record* AS3_UnboxArgV1_ctor_5(Record* self, uint64_t first, uint64_t second, int flag, uint64_t extra, uint64_t* source) {
    self->first = first;
    self->second = second;
    self->third = *source;
    if (flag != 0) {
        Result result;
        result.flags = 0;
        result.key = 0;
        AS3_Impl_CoerceInternal(first, &AS3_fl_geom_PointTI, &result, extra);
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
}   // namespace f4m_1423c52b0

// @f4 0x1423c5330
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *>::UnboxArgV1<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_   as3_marshalling.h:2268
namespace f4m_1423c5340 {
extern const unsigned char AS3_fl_geom_Vector3DTI[];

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

// src: PDB 1.10.155 - Scaleform::GFx::AS3::DefArgs1<Vector3D*>
struct DefArgs1_Vector3DPtr
{
    void* _0;  // 0x0
};

// src: PDB 1.10.155 - Scaleform::GFx::AS3::UnboxArgV1<Value const, Vector3D*>
struct UnboxArgV1_Vector3DPtr
{
    void* Vm;     // 0x0
    AS3Value* r;  // 0x8
    void* a0;     // 0x10
};

extern "C" void* AS3_Impl_CoerceInternal(void* vm, const unsigned char* typeInfo, AS3Value* result, const AS3Value* from);
extern "C" void AS3_Value_ReleaseInternal(AS3Value* value);
extern "C" void AS3_Value_ReleaseWeakRef(AS3Value* value);

// Scaleform::GFx::AS3::UnboxArgV1<Value const, Vector3D*>::UnboxArgV1  // src: PDB 1.10.155
UnboxArgV1_Vector3DPtr* AS3_UnboxArgV1_ctor_6(UnboxArgV1_Vector3DPtr* this_ptr,
                                       void* vm,
                                       AS3Value* result,
                                       unsigned int argc,
                                       const AS3Value* argv,
                                       const DefArgs1_Vector3DPtr* da)
{
    this_ptr->Vm = vm;
    this_ptr->r = result;
    this_ptr->a0 = da->_0;
    if (argc != 0)
    {
        AS3Value to;
        to.Flags = 0;
        to.pWeakProxy = nullptr;
        AS3_Impl_CoerceInternal(vm, AS3_fl_geom_Vector3DTI, &to, argv);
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
}   // namespace f4m_1423c5340

// @f4 0x1423c53c0
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_vec::Vector_double *>::UnboxArgV1<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances:   as3_marshalling.h:2268
namespace f4m_1423c53d0 {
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

extern char AS3_fl_vec_Vector_doubleTI;
void AS3_Impl_CoerceInternal(uint64_t first, void* table, Result* result, uint64_t extra);
void AS3_Value_ReleaseInternal(Result* result);
void AS3_Value_ReleaseWeakRef(Result* result);

// Fills the record from its arguments; when the flag is set, asks a callee for a result and
// reports it through the second callee when its low flag bits are high.
Record* AS3_UnboxArgV1_ctor_7(Record* self, uint64_t first, uint64_t second, int flag, uint64_t extra, uint64_t* source) {
    self->first = first;
    self->second = second;
    self->third = *source;
    if (flag != 0) {
        Result result;
        result.flags = 0;
        result.key = 0;
        AS3_Impl_CoerceInternal(first, &AS3_fl_vec_Vector_doubleTI, &result, extra);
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
}   // namespace f4m_1423c53d0

// @f4 0x1423c5500
// Scaleform::GFx::AS3::UnboxArgV1<double,Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *>::UnboxArgV1<double,Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *>   as3_marshalling.h:2268
namespace f4m_1423c5510 {
class TypeInfo;
class Instance;

extern const TypeInfo AS3_fl_geom_Vector3DTI;

// Not-a-number default for numeric arguments.
double GFx_NumberUtil_NaN();

// Script value: kind in the low five flag bits, weak-reference bit 9, payload at +0x10.
struct Value {
    union {
        uint32_t flags;
        struct {
            uint32_t kind : 5;
            uint32_t unk05 : 4;
            uint32_t weakRef : 1;
            uint32_t unk0A : 22;
        } bits;
    };
    uint32_t unk04;
    void* bonus;
    Instance* object;
    void* unk18;

    Value() : flags(0), bonus(0) {}
    int GetKind() const { return bits.kind; }
    bool IsWeakRef() const { return bits.weakRef != 0; }
    void AS3_Value_ReleaseWeakRef();
    void AS3_Value_ReleaseInternal();
    void Release() {
        if (GetKind() > 9) {
            if (IsWeakRef())
                AS3_Value_ReleaseWeakRef();
            else
                AS3_Value_ReleaseInternal();
        }
    }
};

struct VM {
    void AS3_Impl_CoerceInternal(const TypeInfo& type, Value& result, const Value& value);
};

// Unpacked arguments of a native method: a number defaulting to NaN and an object argument.
struct UnboxArgs {
    VM& vm;
    Value& result;
    double a0;
    Instance* a1;

    UnboxArgs(VM& machine, Value& returnValue, uint32_t argc, const Value* argv, Instance* const& defaultObject);
};

UnboxArgs::UnboxArgs(VM& machine, Value& returnValue, uint32_t argc, const Value* argv, Instance* const& defaultObject)
    : vm(machine), result(returnValue), a0(GFx_NumberUtil_NaN()), a1(defaultObject) {
    if (argc) {
        Value converted;
        machine.AS3_Impl_CoerceInternal(AS3_fl_geom_Vector3DTI, converted, *argv);
        a1 = converted.object;
        converted.Release();
    }
}
}   // namespace f4m_1423c5510

// @f4 0x1423c55b0
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D>,Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *>::UnboxArgV1<Scaleform::GFx::AS   as3_marshalling.h:2268
namespace f4m_1423c55c0 {
// Result of a lookup: a flags word (low 5 bits: kind; bit 9: owned flag), then two pointers.
struct LookupResult {
    int flags;
    void* reserved;
    void* found;
};

// Record that keeps the owner and reference, a cleared slot and the resolved value.
struct LookupRecord {
    void* owner;
    void* reference;
    void* cleared;
    void* value;
};

extern char AS3_fl_display_DisplayObjectTI[];

void AS3_Impl_CoerceInternal(void* owner, void* key, LookupResult* result, void* extra);
void AS3_Value_ReleaseInternal(LookupResult* result);
void AS3_Value_ReleaseWeakRef(LookupResult* result);

LookupRecord* AS3_UnboxArgV1_ctor_8(LookupRecord* self, void* owner, void* reference, int resolve, void* extra,
                            void** outValue)
{
    self->owner = owner;
    self->reference = reference;
    self->cleared = NULL;
    self->value = *outValue;
    if (resolve != 0) {
        LookupResult result;
        result.flags = 0;
        result.reserved = NULL;
        AS3_Impl_CoerceInternal(owner, AS3_fl_display_DisplayObjectTI, &result, extra);
        self->value = result.found;
        if ((result.flags & 0x1f) > 9) {
            if ((unsigned char)((unsigned)result.flags >> 9) & 1) {
                AS3_Value_ReleaseWeakRef(&result);
                return self;
            }
            AS3_Value_ReleaseInternal(&result);
        }
    }
    return self;
}
}   // namespace f4m_1423c55c0

// @f4 0x1423c5640
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D>,Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D *>::UnboxArgV1<Scaleform::GFx::AS3::SPtr<   as3_marshalling.h:2268
namespace f4m_1423c5650 {
struct Value_1423c5650
{
    uint32_t flags;         // 0x00
    void* pad;              // 0x08
    uint64_t data;          // 0x10

    int8_t GetType() const { return (int8_t)(flags & 0x1f); }
    bool IsHeap() const { return (flags >> 9) & 1; }
};

struct Node_1423c5650
{
    void* a;            // 0x00
    void* b;            // 0x08
    uint64_t c;         // 0x10
    uint64_t d;         // 0x18
};

void AS3_Impl_CoerceInternal(void* a, const void* table, Value_1423c5650* value, void* e);
void AS3_Value_ReleaseWeakRef(Value_1423c5650* v);
void AS3_Value_ReleaseInternal(Value_1423c5650* v);
extern const char AS3_fl_geom_Matrix3DTI[];

Node_1423c5650* AS3_UnboxArgV1_ctor_9(Node_1423c5650* self, void* a, void* b, int enable, void* e, const uint64_t* d)
{
    self->a = a;
    self->b = b;
    self->c = 0;
    self->d = *d;
    if (enable)
    {
        Value_1423c5650 value;
        value.flags = 0;
        value.pad = 0;
        AS3_Impl_CoerceInternal(a, AS3_fl_geom_Matrix3DTI, &value, e);
        self->d = value.data;
        int32_t t = value.flags & 0x1f;
        bool heap = value.IsHeap();
        if (t > 9)
        {
            if (heap) AS3_Value_ReleaseWeakRef(&value); else AS3_Value_ReleaseInternal(&value);
        }
    }
    return self;
}
}   // namespace f4m_1423c5650

// @f4 0x1423c56d0
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Point>,double>::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Point>,   as3_marshalling.h:2268
namespace f4m_1423c56e0 {
void AS3_Value_Convert2Number(void* target, uint32_t* result, uint64_t* value);

struct Node_1423c56e0
{
    void* a;            // 0x00
    void* b;            // 0x08
    void* c;            // 0x10
    uint64_t d;         // 0x18
};

Node_1423c56e0* AS3_UnboxArgV1_ctor_10(Node_1423c56e0* self, void* a, void* b, uint32_t flag, void* target, uint64_t* d)
{
    self->b = b;
    self->a = a;
    self->c = 0;
    self->d = *d;
    if (flag)
    {
        uint32_t result;
        AS3_Value_Convert2Number(target, &result, &self->d);
    }
    return self;
}
}   // namespace f4m_1423c56e0

// @f4 0x1423c57b0
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object>,Scaleform::GFx::ASString const &>::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx:   as3_marshalling.h:2268
namespace f4m_1423c57c0 {
struct ASStringNode;

void GFx_ASStringNode_ReleaseNode(ASStringNode* node);

// src: Scaleform GFx SDK (public) string node and AS3 value layout
struct ASStringNode
{
    const char* data;
    char* manager;
    ASStringNode* nextAlloc;
    uint32_t refCount;

    void AddRef() { ++refCount; }
    void Release()
    {
        if (--refCount == 0)
            GFx_ASStringNode_ReleaseNode(this);
    }
};

struct ASString
{
    ASStringNode* node;

    ASString(const ASString& other) : node(other.node) { node->AddRef(); }

    void SetEmpty()
    {
        ASStringNode* empty = reinterpret_cast<ASStringNode*>(node->manager + 0x68);
        empty->AddRef();
        node->Release();
        node = empty;
    }
};

struct CheckResult
{
    bool result;
    CheckResult(bool r) : result(r) {}
};

struct Value
{
    uint32_t flags;
    uint32_t unk04;
    void* unk08;
    void* object;

    CheckResult AS3_Value_Convert2String(ASString& result) const;
};

struct StringConverter
{
    void* unk00;
    void* unk08;
    void* unk10;
    ASString str;

    StringConverter(void* a, void* b, int convert, const Value& value, const ASString& init);
};

// src: reasoned name; keeps a string that is optionally converted from a value
StringConverter::StringConverter(void* a, void* b, int convert, const Value& value, const ASString& init)
    : unk00(a), unk08(b), unk10(0), str(init)
{
    if (convert)
    {
        uint32_t kind = value.flags & 0x1f;
        if (((kind >= 12 && kind <= 15) || kind == 10) && value.object == 0)
            str.SetEmpty();
        else
            value.AS3_Value_Convert2String(str);
    }
}
}   // namespace f4m_1423c57c0

// @f4 0x1423c5860
// Scaleform::GFx::AS3::UnboxArgV1<bool,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *>::UnboxArgV1<bool,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *>   as3_marshalling.h:2268
namespace f4m_1423c5870 {
struct ScriptValue {
    uint32_t flags;
    void* data;
    void* extra;
};

struct ScriptResult {
    void* owner;
    void* name;
    uint8_t resolved;
    void* handle;
};

extern char AS3_fl_geom_RectangleTI;
void AS3_Impl_CoerceInternal(void* owner, char* table, ScriptValue* value, void* argument);
void AS3_Value_ReleaseWeakRef(ScriptValue* value);
void AS3_Value_ReleaseInternal(ScriptValue* value);

ScriptResult* AS3_UnboxArgV1_ctor_11(ScriptResult* result, void* owner, void* name, int hasValue, void* argument, void** source)
{
    result->owner = owner;
    result->name = name;
    result->resolved = 0;
    result->handle = *source;
    if (hasValue != 0) {
        ScriptValue value;
        value.flags = 0;
        value.data = 0;
        AS3_Impl_CoerceInternal(owner, &AS3_fl_geom_RectangleTI, &value, argument);
        result->handle = value.extra;
        int kind = value.flags & 0x1f;
        if (kind > 9) {
            bool heap = (value.flags >> 9 & 1) != 0;
            if (heap)
                AS3_Value_ReleaseWeakRef(&value);
            else
                AS3_Value_ReleaseInternal(&value);
        }
    }
    return result;
}
}   // namespace f4m_1423c5870

// @f4 0x1423c58f0
// Scaleform::GFx::AS3::UnboxArgV1<bool,Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *>::UnboxArgV1<bool,Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *>   as3_marshalling.h:2268
namespace f4m_1423c5900 {
struct ScriptValue {
    uint32_t flags;
    void* data;
    void* extra;
};

struct ScriptResult {
    void* owner;
    void* name;
    uint8_t resolved;
    void* handle;
};

extern char AS3_fl_geom_Vector3DTI;
void AS3_Impl_CoerceInternal(void* owner, char* table, ScriptValue* value, void* argument);
void AS3_Value_ReleaseWeakRef(ScriptValue* value);
void AS3_Value_ReleaseInternal(ScriptValue* value);

ScriptResult* AS3_UnboxArgV1_ctor_12(ScriptResult* result, void* owner, void* name, int hasValue, void* argument, void** source)
{
    result->owner = owner;
    result->name = name;
    result->resolved = 0;
    result->handle = *source;
    if (hasValue != 0) {
        ScriptValue value;
        value.flags = 0;
        value.data = 0;
        AS3_Impl_CoerceInternal(owner, &AS3_fl_geom_Vector3DTI, &value, argument);
        result->handle = value.extra;
        int kind = value.flags & 0x1f;
        if (kind > 9) {
            bool heap = (value.flags >> 9 & 1) != 0;
            if (heap)
                AS3_Value_ReleaseWeakRef(&value);
            else
                AS3_Value_ReleaseInternal(&value);
        }
    }
    return result;
}
}   // namespace f4m_1423c5900

// @f4 0x1423c5980
// Scaleform::GFx::AS3::UnboxArgV1<bool,Scaleform::GFx::AS3::Instances::fl_vec::Vector_object *>::UnboxArgV1<bool,Scaleform::GFx::AS3::Instances::fl_vec::Vector_object *>   as3_marshalling.h:2268
namespace f4m_1423c5990 {
struct ScriptValue {
    uint32_t flags;
    void* data;
    void* extra;
};

struct ScriptResult {
    void* owner;
    void* name;
    uint8_t resolved;
    void* handle;
};

extern char AS3_fl_vec_Vector_objectTI;
void AS3_Impl_CoerceInternal(void* owner, char* table, ScriptValue* value, void* argument);
void AS3_Value_ReleaseWeakRef(ScriptValue* value);
void AS3_Value_ReleaseInternal(ScriptValue* value);

ScriptResult* AS3_UnboxArgV1_ctor_13(ScriptResult* result, void* owner, void* name, int hasValue, void* argument, void** source)
{
    result->owner = owner;
    result->name = name;
    result->resolved = 0;
    result->handle = *source;
    if (hasValue != 0) {
        ScriptValue value;
        value.flags = 0;
        value.data = 0;
        AS3_Impl_CoerceInternal(owner, &AS3_fl_vec_Vector_objectTI, &value, argument);
        result->handle = value.extra;
        int kind = value.flags & 0x1f;
        if (kind > 9) {
            bool heap = (value.flags >> 9 & 1) != 0;
            if (heap)
                AS3_Value_ReleaseWeakRef(&value);
            else
                AS3_Value_ReleaseInternal(&value);
        }
    }
    return result;
}
}   // namespace f4m_1423c5990

// @f4 0x1423c5ae0
// Scaleform::GFx::AS3::UnboxArgV2<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D *,double>::UnboxArgV2<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instanc   as3_marshalling.h:2342
namespace f4m_1423c5af0 {
struct Machine
{
    uint8_t executionState[0xa8];
    bool parsing;
};

struct Name;
struct Value
{
    uint32_t flags;
    void* reference;
    uint64_t payload;
    uint64_t extra;
};

struct Arguments
{
    Value first;
    Value second;
};

struct Defaults
{
    uint64_t first;
    uint64_t second;
};

struct Binding
{
    Machine* machine;
    void* receiver;
    uint64_t first;
    uint64_t second;
};

extern const Name AS3_fl_geom_Matrix3DTI;
void AS3_Impl_CoerceInternal(Machine* machine, const Name* name, Value* result, const Arguments* args);
bool* AS3_Value_Convert2Number(const Value* argument, bool* converted, uint64_t* result);
void AS3_Value_ReleaseInternal(Value* value);
void AS3_Value_ReleaseWeakRef(Value* value);

Binding* AS3_UnboxArgV2_ctor_4(Binding* binding, Machine* machine, void* receiver, uint32_t argumentCount,
                       const Arguments* arguments, const Defaults* defaults)
{
    binding->machine = machine;
    binding->receiver = receiver;
    binding->first = defaults->first;
    if (argumentCount != 0)
    {
        Value value;
        value.flags = 0;
        value.reference = 0;
        AS3_Impl_CoerceInternal(machine, &AS3_fl_geom_Matrix3DTI, &value, arguments);
        binding->first = value.payload;
        uint32_t flags = value.flags;
        if (static_cast<int32_t>(flags & 0x1f) > 9)
        {
            if ((flags & 0x200) ? true : false)
                AS3_Value_ReleaseWeakRef(&value);
            else
                AS3_Value_ReleaseInternal(&value);
        }
    }

    binding->second = defaults->second;
    if (!machine->parsing && argumentCount > 1)
    {
        bool converted;
        AS3_Value_Convert2Number(&arguments->second, &converted, &binding->second);
    }
    return binding;
}
}   // namespace f4m_1423c5af0

// @f4 0x1423c6170
// Scaleform::GFx::AS3::UnboxArgV2<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Point>,double,double>::UnboxArgV2<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::   as3_marshalling.h:2342
namespace f4m_1423c6180 {
struct Slot_1423c94a0;

struct Slot_1423c6180 {
    uint8_t unk00[0x20];
};

struct Source_1423c6180 {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct Result_1423c6180 {
    uint64_t value00;
    uint64_t value08;
    uint64_t value10;
    uint64_t value18;
    uint64_t value20;
};
uint8_t* AS3_Value_Convert2Number(Slot_1423c94a0*,uint32_t*,uint64_t*);

Result_1423c6180* AS3_UnboxArgV2_ctor_5(Result_1423c6180* result, uint64_t a, uint64_t b, uint32_t count,
                                Slot_1423c6180* slots, uint64_t* source)
{
    uint32_t scratch;
    result->value08 = b;
    result->value00 = a;
    result->value10 = 0;
    result->value18 = source[0];
    if (count != 0)
        AS3_Value_Convert2Number((Slot_1423c94a0*)(&slots[0]), &scratch, &result->value18);
    result->value20 = source[1];
    if (*(uint8_t*)((uint8_t*)a + 0xa8) == 0 && count > 1)
        AS3_Value_Convert2Number((Slot_1423c94a0*)(&slots[1]), &scratch, &result->value20);
    return result;
}
}   // namespace f4m_1423c6180

// @f4 0x1423c63f0
// Scaleform::GFx::AS3::UnboxArgV2<bool,Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *,bool>::UnboxArgV2<bool,Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *,bool>   as3_marshalling.h:2342
namespace f4m_1423c6400 {
extern char AS3_fl_geom_Vector3DTI;

struct Variable_1423c6400
{
    uint32_t flags;             // 0x00 (low 5 bits: type, bit 9: kind)
    uint32_t pad04;
    void* data;                 // 0x08
    void* result;               // 0x10

    int8_t Type() const { return flags & 0x1f; }
    bool IsHeap() const { return (flags >> 9) & 1; }
};

struct Owner_1423c6400
{
    char pad00[0xa8];
    uint8_t flag;               // 0xa8
};

struct Settings_1423c6400
{
    void* value;                // 0x00
    uint8_t option;             // 0x08
};

struct Extra_1423c6400
{
    char pad00[0x20];
    char member[1];             // 0x20
};

void AS3_Impl_CoerceInternal(Owner_1423c6400* owner, void* name, Variable_1423c6400* out, Extra_1423c6400* extra);
void AS3_Value_ReleaseWeakRef(Variable_1423c6400* variable);
void AS3_Value_ReleaseInternal(Variable_1423c6400* variable);
uint8_t AS3_Value_Convert2Boolean(void* member);

struct Binding_1423c6400
{
    Owner_1423c6400* owner;     // 0x00
    void* second;               // 0x08
    uint8_t unused10;           // 0x10
    void* value;                // 0x18
    uint8_t option;             // 0x20

    Binding_1423c6400* AS3_UnboxArgV2_ctor_6(Owner_1423c6400* ownerIn, void* secondIn, uint32_t count, Extra_1423c6400* extra, Settings_1423c6400* settings);
};

Binding_1423c6400* Binding_1423c6400::AS3_UnboxArgV2_ctor_6(Owner_1423c6400* ownerIn, void* secondIn, uint32_t count, Extra_1423c6400* extra, Settings_1423c6400* settings)
{
    owner = ownerIn;
    second = secondIn;
    unused10 = 0;
    value = settings->value;
    if (count)
    {
        Variable_1423c6400 variable;
        variable.flags = 0;
        variable.data = 0;
        AS3_Impl_CoerceInternal(ownerIn, &AS3_fl_geom_Vector3DTI, &variable, extra);
        value = variable.result;
        int32_t type = variable.flags & 0x1f;
        bool heap = variable.IsHeap();
        if (type > 9)
        {
            if (heap)
                AS3_Value_ReleaseWeakRef(&variable);
            else
                AS3_Value_ReleaseInternal(&variable);
        }
    }
    option = settings->option;
    if (!ownerIn->flag && count > 1)
        option = AS3_Value_Convert2Boolean(extra->member);
    return this;
}
}   // namespace f4m_1423c6400

// @f4 0x1423c65f0
// Scaleform::GFx::AS3::UnboxArgV3<Scaleform::GFx::AS3::Value const ,double,Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *,Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *>::UnboxArgV3<Scaleform:   as3_marshalling.h:2442
namespace f4m_1423c6600 {
// src: reasoned name
struct Result_1423c6600 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

// src: reasoned name
struct Context_1423c6600 {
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
struct Source_1423c6600 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

// src: reasoned name
struct Frame_1423c6600 {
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
struct Variant_1423c6600 {
    int32_t bits;
    uint64_t value;
    uint64_t extra;

    inline void Release();
};

Result_1423c6600* AS3_UnboxArgV2_ctor_7(Result_1423c6600* self, Context_1423c6600* context, void* arg3, uint32_t count, Frame_1423c6600* frame, Source_1423c6600* source);
void AS3_Impl_CoerceInternal(Context_1423c6600* context, const void* name, Variant_1423c6600* out, uint64_t* slot);
void AS3_Value_ReleaseWeakRef(Variant_1423c6600* variant);
void AS3_Value_ReleaseInternal(Variant_1423c6600* variant);
extern char AS3_fl_geom_Vector3DTI;

inline void Variant_1423c6600::Release()
{
    int bitsCopy = bits;
    if ((bitsCopy & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
            AS3_Value_ReleaseWeakRef(this);
        else
            AS3_Value_ReleaseInternal(this);
    }
}

Result_1423c6600* AS3_UnboxArgV3_ctor(Result_1423c6600* self, Context_1423c6600* context, void* arg3, uint32_t count, Frame_1423c6600* frame, Source_1423c6600* source)
{
    AS3_UnboxArgV2_ctor_7(self, context, arg3, count, frame, source);
    self->unk20 = source->unk10;
    if (context->flag == 0 && count > 2) {
        Variant_1423c6600 variant;
        variant.bits = 0;
        variant.value = 0;
        AS3_Impl_CoerceInternal(context, &AS3_fl_geom_Vector3DTI, &variant, &frame->unk40);
        self->unk20 = variant.extra;
        variant.Release();
    }
    return self;
}
}   // namespace f4m_1423c6600

// @f4 0x1423c66c0
// Scaleform::GFx::AS3::UnboxArgV3<Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *,Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *,Scaleform::GFx::AS3::Instances   as3_marshalling.h:2442
namespace f4m_1423c66d0 {
struct PropertyName;
struct ScriptContext;
struct CallReceiver;
struct CallArguments;
struct ScriptValue;

extern const PropertyName AS3_fl_geom_Vector3DTI;
void AS3_Impl_CoerceInternal(ScriptContext* context, const PropertyName* name,
                   ScriptValue* result, const ScriptValue* argument) throw();
void AS3_Value_ReleaseInternal(ScriptValue* value) throw();
void AS3_Value_ReleaseWeakRef(ScriptValue* value) throw();

struct ScriptValue
{
    int32_t flags;
    void* weakReference;
    void* payload;
    void* extendedPayload;

    ScriptValue() : flags(0), weakReference(0) {}

    ~ScriptValue() throw()
    {
        if ((flags & 0x1f) > 9)
        {
            if ((static_cast<uint8_t>(static_cast<uint32_t>(flags) >> 9) & 1) ? true : false)
                AS3_Value_ReleaseWeakRef(this);
            else
                AS3_Value_ReleaseInternal(this);
        }
    }
};

struct ScriptContext
{
    static const size_t PropertyReadDisabledOffset = 0xa8;

    bool PropertyReadDisabled() const
    {
        const char* storage = reinterpret_cast<const char*>(this);
        return *reinterpret_cast<const bool*>(storage + PropertyReadDisabledOffset);
    }
};

struct ScriptCall
{
    ScriptContext* context;
    CallReceiver* receiver;
    void* result;
    const ScriptValue* arguments;
    void* member;

    ScriptCall* AS3_UnboxArgV3_ctor_2(ScriptContext* context, CallReceiver* receiver,
                           uint32_t argumentCount, const ScriptValue* arguments,
                           const ScriptValue* defaultMember);
};

void AS3_UnboxArgV2_ctor_3(ScriptCall* call, ScriptContext* context, CallReceiver* receiver,
                   uint32_t argumentCount, const ScriptValue* arguments,
                   const ScriptValue* defaultMember);

ScriptCall* ScriptCall::AS3_UnboxArgV3_ctor_2(ScriptContext* context, CallReceiver* receiver,
                                    uint32_t argumentCount, const ScriptValue* arguments,
                                    const ScriptValue* defaultMember)
{
    AS3_UnboxArgV2_ctor_3(this, context, receiver, argumentCount, arguments, defaultMember);
    member = defaultMember->payload;
    if (!context->PropertyReadDisabled() && argumentCount > 2)
    {
        ScriptValue property;
        AS3_Impl_CoerceInternal(context, &AS3_fl_geom_Vector3DTI, &property, &arguments[2]);
        member = property.payload;
    }
    return this;
}
}   // namespace f4m_1423c66d0

// @f4 0x1423c6790
// Scaleform::GFx::AS3::UnboxArgV3<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D>,Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D *,Scaleform::GFx::AS3::Instances::fl_geom   as3_marshalling.h:2442
namespace f4m_1423c67a0 {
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
    U _1;                                   // +0x08
};

template <class T, class U, class V>
struct DefArgs3 : DefArgs2<T, U>
{
    V _2;                                   // +0x10
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<double>(const Value& arValue, double& arOut)
{
    CheckResult check;
    AS3_Value_Convert2Number(&arValue, &check, &arOut);
}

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
class Matrix3D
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
    UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs3<T1, T2, T3>& da)
        : UnboxArgV2<Leading, T1, T2>(vm, result, argc, argv, da), a2(da._2)
    {
        if (!vm.HandleException && argc > 2)
            UnboxValue<T3>(argv[2], a2);
    }

    T3 a2;                                  // +0x28
};

template class UnboxArgV3<SPtr<Instances::fl_geom::Matrix3D>, Instances::fl_geom::Matrix3D*,
                          Instances::fl_geom::Matrix3D*, double>;
}
}
}

// src: PC_PDB_2019 0x1423c67a0
}   // namespace f4m_1423c67a0

// @f4 0x1423c6820
// Scaleform::GFx::AS3::UnboxArgV3<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Point>,Scaleform::GFx::AS3::Instances::fl_geom::Point *,Scaleform::GFx::AS3::Instances::fl_geom::Poin   as3_marshalling.h:2442
namespace f4m_1423c6830 {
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

namespace Instances { namespace fl_geom { class Point; } }

template <class T>
class SPtr
{
public:
    T* pObject;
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

// src: PC_PDB_2019 0x1423c6830
template <class T0, class T1, class T2, class T3>
UnboxArgV3<T0, T1, T2, T3>::UnboxArgV3(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs3<T1, T2, T3>& da)
    : UnboxArgV2<T0, T1, T2>(vm, result, argc, argv, da), a2(da._2)
{
    if (!vm.HandleException && argc > 2)
        argv[2].Convert2Number(a2);
}

template class UnboxArgV3<SPtr<Instances::fl_geom::Point>, Instances::fl_geom::Point*, Instances::fl_geom::Point*, double>;

}}}
}   // namespace f4m_1423c6830

// @f4 0x1423c68b0
// Scaleform::GFx::AS3::UnboxArgV3<bool,Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *,double,bool>::UnboxArgV3<bool,Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *,double,bool>   as3_marshalling.h:2442
namespace f4m_1423c68c0 {
// src: PDB 1.10.155
struct Value
{
    char data[0x20];
};

// src: PDB 1.10.155
struct DefArgs3
{
    char pad[0x10];
    bool _2;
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
    char pad[0x28];
    bool a2;
};

extern "C" void AS3_UnboxArgV2_ctor_8(UnboxArgV3* self, VM* vm, Value* result, unsigned int argc, const Value* argv, const DefArgs3* da);
extern "C" bool AS3_Value_Convert2Boolean(const Value* value);

extern "C" UnboxArgV3* AS3_UnboxArgV3_ctor_3(UnboxArgV3* self, VM* vm, Value* result, unsigned int argc, const Value* argv, const DefArgs3* da)
{
    AS3_UnboxArgV2_ctor_8(self, vm, result, argc, argv, da);
    self->a2 = da->_2;
    if (!vm->HandleException && argc > 2)
        self->a2 = AS3_Value_Convert2Boolean(argv + 2);
    return self;
}
}   // namespace f4m_1423c68c0

// @f4 0x1423c6930
// Scaleform::GFx::AS3::ClassTraits::fl_geom::ColorTransform::ColorTransform   as3_obj_geom_colortransform.cpp:258
namespace f4m_1423c6940 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void fl_Object_ctor(ConstructedObject* object);

extern const char DAT_142f0ad40;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* fl_geom_ColorTransform_ctor(ConstructedObject* object)
{
    fl_Object_ctor(object);
    object->vtable = &DAT_142f0ad40;
    return object;
}
}   // namespace f4m_1423c6940

// @f4 0x1423c6960
// Scaleform::GFx::AS3::InstanceTraits::fl_geom::ColorTransform::ColorTransform   as3_obj_geom_colortransform.cpp:236
namespace f4m_1423c6970 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0acc0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_geom_ColorTransform_ctor_2();
};
// Base class constructor.
void fl_Object_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_geom_ColorTransform_ctor_2()
{
    fl_Object_ctor_2(this);
    vftable = DAT_142f0acc0;
    return this;
}
}   // namespace f4m_1423c6970

// @f4 0x1423c6990
// Scaleform::GFx::AS3::Instances::fl_geom::ColorTransform::ColorTransform   as3_obj_geom_colortransform.cpp:54
namespace f4m_1423c69a0 {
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
	unsigned __int64 u70;
	unsigned __int64 u78;
};
void fl_Object_ctor_3(Object* apThis);
extern void* DAT_142f0ac20[];

Object* fl_geom_ColorTransform_ctor_3(Object* apThis)
{
	fl_Object_ctor_3(apThis);
	apThis->pVtable = DAT_142f0ac20;
	apThis->u70 = 0x3ff0000000000000;
	apThis->u60 = 0x3ff0000000000000;
	apThis->u50 = 0x3ff0000000000000;
	apThis->u40 = 0x3ff0000000000000;
	apThis->u78 = 0;
	apThis->u68 = 0;
	apThis->u58 = 0;
	apThis->u48 = 0;
	return apThis;
}
}   // namespace f4m_1423c69a0

// @f4 0x1423c69e0
// Scaleform::GFx::AS3::ClassTraits::fl_geom::Matrix3D::Matrix3D   as3_obj_geom_matrix3d.cpp:688
namespace f4m_1423c69f0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0b1b0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_geom_Matrix3D_ctor();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_geom_Matrix3D_ctor()
{
    fl_Object_ctor(this);
    vftable = DAT_142f0b1b0;
    return this;
}
}   // namespace f4m_1423c69f0

// @f4 0x1423c6a10
// Scaleform::GFx::AS3::InstanceTraits::fl_geom::Matrix3D::Matrix3D   as3_obj_geom_matrix3d.cpp:666
namespace f4m_1423c6a20 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0b130[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_geom_Matrix3D_ctor_2();
};
// Base class constructor.
void fl_Object_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_geom_Matrix3D_ctor_2()
{
    fl_Object_ctor_2(this);
    vftable = DAT_142f0b130;
    return this;
}
}   // namespace f4m_1423c6a20

// @f4 0x1423c6a40
// Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D::Matrix3D   as3_obj_geom_matrix3d.cpp:116
namespace f4m_1423c6a50 {
// The class's vftable.
extern const void* const DAT_142f0b090[];
// The CRT memset linked into the game.
void memset_f(void* destination, int value, size_t size);

// A 4x4 double matrix (Scaleform Matrix4x4<double>).
struct Matrix1423c6a50 {
    double m[4][4];

    void SetIdentity()
    {
        memset_f(m, 0, sizeof(m));
        m[0][0] = 1.0;
        m[1][1] = 1.0;
        m[2][2] = 1.0;
        m[3][3] = 1.0;
    }
};

struct Object1423c6a50 {
    const void* const* vftable;  // 00
    char pad08[0x38];
    Matrix1423c6a50 matrix;      // 40
    void* extra;                 // C0

    Object1423c6a50* fl_geom_Matrix3D_ctor_3();
};
// Base class constructor.
void fl_Object_ctor_3(Object1423c6a50* object);

// Constructor: identity matrix, no extra data.
Object1423c6a50* Object1423c6a50::fl_geom_Matrix3D_ctor_3()
{
    fl_Object_ctor_3(this);
    vftable = DAT_142f0b090;
    matrix.SetIdentity();
    extra = NULL;
    return this;
}
}   // namespace f4m_1423c6a50

// @f4 0x1423c6ab0
// Scaleform::GFx::AS3::ClassTraits::fl_geom::Matrix::Matrix   as3_obj_geom_matrix.cpp:452
namespace f4m_1423c6ac0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0b330[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_geom_Matrix_ctor();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_geom_Matrix_ctor()
{
    fl_Object_ctor(this);
    vftable = DAT_142f0b330;
    return this;
}
}   // namespace f4m_1423c6ac0

// @f4 0x1423c6ae0
// Scaleform::GFx::AS3::InstanceTraits::fl_geom::Matrix::Matrix   as3_obj_geom_matrix.cpp:430
namespace f4m_1423c6af0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0b2b0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_geom_Matrix_ctor_2();
};
// Base class constructor.
void fl_Object_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_geom_Matrix_ctor_2()
{
    fl_Object_ctor_2(this);
    vftable = DAT_142f0b2b0;
    return this;
}
}   // namespace f4m_1423c6af0

// @f4 0x1423c6b10
// Scaleform::GFx::AS3::Instances::fl_geom::Matrix::Matrix   as3_obj_geom_matrix.cpp:120
namespace f4m_1423c6b20 {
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
extern void* DAT_142f0b210[];
void fl_Object_ctor_3(Object* apThis);

Object* fl_geom_Matrix_ctor_3(Object* apThis)
{
	fl_Object_ctor_3(apThis);
	apThis->pVtable = DAT_142f0b210;
	apThis->u40 = 0;
	apThis->u48 = 0;
	apThis->u50 = 0;
	apThis->u58 = 0;
	apThis->u60 = 0;
	apThis->u68 = 0;
	return apThis;
}
}   // namespace f4m_1423c6b20

// @f4 0x1423c6b50
// Scaleform::GFx::AS3::ClassTraits::fl_geom::PerspectiveProjection::PerspectiveProjection   as3_obj_geom_perspectiveprojection.cpp:282
namespace f4m_1423c6b60 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0b710[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_geom_PerspectiveProjection_ctor();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_geom_PerspectiveProjection_ctor()
{
    fl_Object_ctor(this);
    vftable = DAT_142f0b710;
    return this;
}
}   // namespace f4m_1423c6b60

// @f4 0x1423c6b80
// Scaleform::GFx::AS3::InstanceTraits::fl_geom::PerspectiveProjection::PerspectiveProjection   as3_obj_geom_perspectiveprojection.cpp:260
namespace f4m_1423c6b90 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0b690[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_geom_PerspectiveProjection_ctor_2();
};
// Base class constructor.
void fl_Object_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_geom_PerspectiveProjection_ctor_2()
{
    fl_Object_ctor_2(this);
    vftable = DAT_142f0b690;
    return this;
}
}   // namespace f4m_1423c6b90

// @f4 0x1423c6bb0
// Scaleform::GFx::AS3::Instances::fl_geom::PerspectiveProjection::PerspectiveProjection   as3_obj_geom_perspectiveprojection.cpp:63
namespace f4m_1423c6bc0 {
uint64_t fl_Object_ctor_3();
double tan_f(double);

extern double DAT_142f0ba98;
extern unsigned char DAT_142f0b5f0[];
extern double DAT_142f0baa8;

uint64_t fl_geom_PerspectiveProjection_ctor_3(uint64_t arg1)
{
    fl_Object_ctor_3();
    const double value2 = DAT_142f0ba98;
    *reinterpret_cast<uint64_t*>(arg1 + 0x58) = 0;
    *reinterpret_cast<uint32_t*>(arg1 + 0x40) = 0x437a0000;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142f0b5f0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x44) = 0x437a0000;
    *reinterpret_cast<uint64_t*>(arg1 + 0x50) = 0x404b800000000000ULL;
    const double callResult2 = tan_f(value2);
    const double value9 = DAT_142f0baa8;
    *reinterpret_cast<double*>(arg1 + 0x48) = (value9 / callResult2);
    return arg1;
}
}   // namespace f4m_1423c6bc0

// @f4 0x1423c6c20
// Scaleform::GFx::AS3::ClassTraits::fl_geom::Point::Point   as3_obj_geom_point.cpp:281
namespace f4m_1423c6c30 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0b4b0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_geom_Point_ctor();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_geom_Point_ctor()
{
    fl_Object_ctor(this);
    vftable = DAT_142f0b4b0;
    return this;
}
}   // namespace f4m_1423c6c30

// @f4 0x1423c6c50
// Scaleform::GFx::AS3::Classes::fl_geom::Point::Point   as3_obj_geom_point.cpp:225
namespace f4m_1423c6c60 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0b510[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_geom_Point_ctor_2();
};
// Base class constructor.
void AS3_Class_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_geom_Point_ctor_2()
{
    AS3_Class_ctor(this);
    vftable = DAT_142f0b510;
    return this;
}
}   // namespace f4m_1423c6c60

// @f4 0x1423c6c80
// Scaleform::GFx::AS3::InstanceTraits::fl_geom::Point::Point   as3_obj_geom_point.cpp:205
namespace f4m_1423c6c90 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0b430[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_geom_Point_ctor_3();
};
// Base class constructor.
void fl_Object_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_geom_Point_ctor_3()
{
    fl_Object_ctor_2(this);
    vftable = DAT_142f0b430;
    return this;
}
}   // namespace f4m_1423c6c90

// @f4 0x1423c6cb0
// Scaleform::GFx::AS3::Instances::fl_geom::Point::Point   as3_obj_geom_point.cpp:56
namespace f4m_1423c6cc0 {
struct Object
{
	void** pVtable;
	char pad08[0x38];
	unsigned __int64 u40;
	unsigned __int64 u48;
};
extern void* DAT_142f0b390[];
void fl_Object_ctor_3(Object* apThis);

Object* fl_geom_Point_ctor_4(Object* apThis)
{
	fl_Object_ctor_3(apThis);
	apThis->pVtable = DAT_142f0b390;
	apThis->u40 = 0;
	apThis->u48 = 0;
	return apThis;
}
}   // namespace f4m_1423c6cc0

// @f4 0x1423c6ce0
// Scaleform::GFx::AS3::ClassTraits::fl_geom::Rectangle::Rectangle   as3_obj_geom_rectangle.cpp:637
namespace f4m_1423c6cf0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0b8a0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_geom_Rectangle_ctor();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_geom_Rectangle_ctor()
{
    fl_Object_ctor(this);
    vftable = DAT_142f0b8a0;
    return this;
}
}   // namespace f4m_1423c6cf0

// @f4 0x1423c6d10
// Scaleform::GFx::AS3::InstanceTraits::fl_geom::Rectangle::Rectangle   as3_obj_geom_rectangle.cpp:615
namespace f4m_1423c6d20 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0b820[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_geom_Rectangle_ctor_2();
};
// Base class constructor.
void fl_Object_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_geom_Rectangle_ctor_2()
{
    fl_Object_ctor_2(this);
    vftable = DAT_142f0b820;
    return this;
}
}   // namespace f4m_1423c6d20

// @f4 0x1423c6d40
// Scaleform::GFx::AS3::Instances::fl_geom::Rectangle::Rectangle   as3_obj_geom_rectangle.cpp:101
namespace f4m_1423c6d50 {
struct Object
{
	void** pVtable;
	char pad08[0x38];
	unsigned __int64 u40;
	unsigned __int64 u48;
	unsigned __int64 u50;
	unsigned __int64 u58;
};
extern void* DAT_142f0b780[];
void fl_Object_ctor_3(Object* apThis);

Object* fl_geom_Rectangle_ctor_3(Object* apThis)
{
	fl_Object_ctor_3(apThis);
	apThis->pVtable = DAT_142f0b780;
	apThis->u40 = 0;
	apThis->u48 = 0;
	apThis->u50 = 0;
	apThis->u58 = 0;
	return apThis;
}
}   // namespace f4m_1423c6d50

// @f4 0x1423c6d80
// Scaleform::GFx::AS3::ClassTraits::fl_geom::Transform::Transform   as3_obj_geom_transform.cpp:537
namespace f4m_1423c6d90 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0ba30[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_geom_Transform_ctor();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_geom_Transform_ctor()
{
    fl_Object_ctor(this);
    vftable = DAT_142f0ba30;
    return this;
}
}   // namespace f4m_1423c6d90

// @f4 0x1423c6db0
// Scaleform::GFx::AS3::InstanceTraits::fl_geom::Transform::Transform   as3_obj_geom_transform.cpp:515
namespace f4m_1423c6dc0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0b9b0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_geom_Transform_ctor_2();
};
// Base class constructor.
void fl_Object_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_geom_Transform_ctor_2()
{
    fl_Object_ctor_2(this);
    vftable = DAT_142f0b9b0;
    return this;
}
}   // namespace f4m_1423c6dc0

// @f4 0x1423c6de0
// Scaleform::GFx::AS3::Instances::fl_geom::Transform::Transform   as3_obj_geom_transform.cpp:70
namespace f4m_1423c6df0 {
struct Object
{
	void** pVtable;
	char pad08[0x38];
	unsigned __int64 uiValue;
};
extern void* DAT_142f0b910[];
void fl_Object_ctor_3(Object* apThis);

Object* fl_geom_Transform_ctor_3(Object* apThis)
{
	fl_Object_ctor_3(apThis);
	apThis->pVtable = DAT_142f0b910;
	apThis->uiValue = 0;
	return apThis;
}
}   // namespace f4m_1423c6df0

// @f4 0x1423c6e10
// Scaleform::GFx::AS3::ClassTraits::fl_geom::Vector3D::Vector3D   as3_obj_geom_vector3d.cpp:546
namespace f4m_1423c6e20 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0af50[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_geom_Vector3D_ctor_2();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_geom_Vector3D_ctor_2()
{
    fl_Object_ctor(this);
    vftable = DAT_142f0af50;
    return this;
}
}   // namespace f4m_1423c6e20

// @f4 0x1423c6e40
// Scaleform::GFx::AS3::Classes::fl_geom::Vector3D::Vector3D   as3_obj_geom_vector3d.cpp:481
namespace f4m_1423c6e50 {
struct Object2
{
    uint8_t pad0[0xc8];
    void* mc8;
};

struct Object3
{
    void* __restrict m0;
    uint8_t pad8[0x38];
    int64_t m40;
    uint64_t m48;
    uint64_t m50;
    uint64_t m58;
};

struct Object4
{
    uint8_t pad0[0x20];
    uint32_t m20;
};

extern "C" void* DAT_142f0afb0;
extern "C" void* DAT_142f0ae30;

void AS3_RefCountBaseGC_ReleaseInternal(void*);
void AS3_Class_ctor(void*) throw();
void* AS3_Traits_Alloc(void*);
void fl_Object_ctor_3(void*, void*);

static inline void release_ref(Object4*& ref, void* __restrict newValue)
{
    Object4* old = ref;
    if (newValue != old)
    {
        if (old)
        {
            if (0 != ((uintptr_t)old & 1))
            {
                ref = (Object4*)((uint8_t*)old - 1);
            }
            else
            {
                uint32_t count;
                count = (&old->m20)[0];
                if (0 != (count & 0x3fffff))
                {
                    (&old->m20)[0] = count - 1;
                    AS3_RefCountBaseGC_ReleaseInternal(old);
                }
            }
        }
        ref = (Object4*)newValue;
    }
}

void* fl_geom_Vector3D_ctor(void* __restrict apArg1)
{
    AS3_Class_ctor(apArg1);
    auto t2 = (void**)apArg1;
    (t2)[0] = (void*)&DAT_142f0afb0;
    ((void**)apArg1)[10] = 0;
    ((void**)apArg1)[11] = 0;
    auto t1 = (void**)apArg1;
    (t1)[12] = 0;
    Object3* traits = (Object3*)((Object2*)((void**)apArg1)[5])->mc8;

    void* __restrict inst = AS3_Traits_Alloc(traits);
    void* value;
    if (nullptr != inst)
    {
        fl_Object_ctor_3(inst, traits);
        ((void**)inst)[0] = (void*)&DAT_142f0ae30;
        ((Object3*)inst)->m40 = 0;
        ((Object3*)inst)->m48 = 0;
        ((Object3*)inst)->m50 = 0;
        ((Object3*)inst)->m58 = 0;
        value = inst;
    }
    else
    {
        value = 0;
    }
    release_ref(*(Object4**)&((void**)apArg1)[10], value);

    inst = AS3_Traits_Alloc(traits);
    if (inst)
    {
        fl_Object_ctor_3(inst, traits);
        (((void**)inst))[0] = (void*)&DAT_142f0ae30;
        ((Object3*)inst)->m40 = 0;
        ((Object3*)inst)->m48 = 0;
        ((Object3*)inst)->m50 = 0;
        ((Object3*)inst)->m58 = 0;
        value = inst;
    }
    else
    {
        value = 0;
    }
    release_ref(*(Object4**)&((void**)apArg1)[11], value);

    inst = AS3_Traits_Alloc(traits);
    if (0 != inst) {
        fl_Object_ctor_3(inst, traits);
        ((void**)inst)[0] = (void*)&DAT_142f0ae30;
        ((Object3*)inst)->m40 = 0;
        ((((Object3*)inst)))->m48 = 0;
        ((Object3*)inst)->m50 = 0;
        ((Object3*)inst)->m58 = 0;
        value = inst;
    } else {
        value = 0;
    }
    release_ref(*(Object4**)&((void**)apArg1)[12], value);

    ((Object3*)*(void**)&((void**)apArg1)[10])->m40 = 0x3ff0000000000000ui64;
    ((Object3*)*(void**)&((void**)apArg1)[11])->m48 = 0x3ff0000000000000ui64;
    ((Object3*)*(void**)&((void**)apArg1)[12])->m50 = 0x3ff0000000000000ui64;
    return apArg1;
}
}   // namespace f4m_1423c6e50

// @f4 0x1423c7010
// Scaleform::GFx::AS3::InstanceTraits::fl_geom::Vector3D::Vector3D   as3_obj_geom_vector3d.cpp:461
namespace f4m_1423c7020 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0aed0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_geom_Vector3D_ctor_3();
};
// Base class constructor.
void fl_Object_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_geom_Vector3D_ctor_3()
{
    fl_Object_ctor_2(this);
    vftable = DAT_142f0aed0;
    return this;
}
}   // namespace f4m_1423c7020

// @f4 0x1423c7040
// Scaleform::GFx::AS3::Instances::fl_geom::Vector3D::Vector3D   as3_obj_geom_vector3d.cpp:97
namespace f4m_1423c7050 {
struct ListenerBase
{
    const void* dispatch;
    uint8_t listenerState[0x38];
};

struct Listener : ListenerBase
{
    void* source;
    void* target;
    void* callback;
    void* context;
};

extern const void* DAT_142f0ae30[];
void fl_Object_ctor_3(ListenerBase* listener);

Listener* fl_geom_Vector3D_ctor_4(Listener* listener)
{
    fl_Object_ctor_3(listener);
    listener->dispatch = DAT_142f0ae30;
    listener->source = 0;
    listener->target = 0;
    listener->callback = 0;
    listener->context = 0;
    return listener;
}
}   // namespace f4m_1423c7050

// @f4 0x1423c7150
// Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::ColorTransform> >::~UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Col   as3_marshalling.h:2156
namespace f4m_1423c7160 {
// Tagged reference: bit 0 set marks a non-refcounted reference; clear marks a heap
// object whose packed reference count lives at offset 0x20.
struct RefCounted {
    char reserved[0x20];
    uint32_t refCount;
};

struct FlagObj {
    char reserved[0xa8];
    uint8_t flag;
};

struct Manager {};

struct Owner {
    FlagObj* obj;         // +0x00
    Manager* manager;     // +0x08
    uintptr_t reference;  // +0x10
};

void AS3_Value_AssignUnsafe(Manager* mgr, uintptr_t ref);
void AS3_RefCountBaseGC_ReleaseInternal(uintptr_t ref);

void AS3_UnboxArgV0_dtor(Owner* self) {  // flagged: Q9
    if (self->obj->flag == 0) {
        Manager* mgr = self->manager;
        uintptr_t ref = self->reference;
        if (ref) {
            RefCounted* p = (RefCounted*)ref;
            p->refCount = (p->refCount + 1) & 0x8fbfffffu;
        }
        AS3_Value_AssignUnsafe(mgr, ref);
        if (ref) {
            if (!(ref & 1)) {
                RefCounted* p = (RefCounted*)ref;
                if (p->refCount & 0x3fffffu) {
                    p->refCount--;
                    AS3_RefCountBaseGC_ReleaseInternal(ref);
                }
            }
        }
    }
    uintptr_t ref = self->reference;
    if (ref) {
        if (ref & 1) {
            self->reference = ref - 1;
            return;
        }
        RefCounted* p = (RefCounted*)ref;
        if (p->refCount & 0x3fffffu) {
            p->refCount--;
            AS3_RefCountBaseGC_ReleaseInternal(ref);
        }
    }
}
}   // namespace f4m_1423c7160

// @f4 0x1423c71f0
// Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D> >::~UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D>   as3_marshalling.h:2156
namespace f4m_1423c7200 {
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
void AS3_UnboxArgV0_dtor_2(Holder* holder)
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
}   // namespace f4m_1423c7200

// @f4 0x1423c7290
// Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Matrix> >::~UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Matrix> >   as3_marshalling.h:2156
namespace f4m_1423c72a0 {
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
void AS3_UnboxArgV0_dtor_3(Holder* holder)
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
}   // namespace f4m_1423c72a0

// @f4 0x1423c7330
// Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::PerspectiveProjection> >::~UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_ge   as3_marshalling.h:2156
namespace f4m_1423c7340 {
// Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::PerspectiveProjection> >::~UnboxArgV0
// src: PDB 1.10.155

// ActionScript value: type flags and a 16-byte payload. // src: PDB 1.10.155
struct Value
{
    unsigned int Flags; // +0x00
    int pad04;          // +0x04
    void* pad08;        // +0x08
    void* pad10;        // +0x10
};

// ActionScript virtual machine: HandleException is set while an ActionScript
// exception is pending and no result may be produced. // src: PDB 1.10.155
struct Vm
{
    char pad00[0xa8];
    bool HandleException; // +0xa8
};

// Garbage-collected ActionScript object: the reference count keeps the count in
// the low 22 bits and the collector state and flags above it. // src: PDB 1.10.155
struct GcObject
{
    void* pVtable;         // +0x00
    void* pCollector;      // +0x08
    void* pNext;           // +0x10
    void* pPrev;           // +0x18
    unsigned int RefCount; // +0x20
};

// Temporary reference the unboxing helper holds for one argument. // src: PDB 1.10.155
struct UnboxArgV0
{
    Vm* Vm;         // +0x00
    Value* Result;  // +0x08
    GcObject* r;    // +0x10
};

// src: PDB 1.10.155
void AS3_Value_AssignUnsafe(Value* pResult, GcObject* pObject);
// src: PDB 1.10.155
void AS3_RefCountBaseGC_ReleaseInternal(GcObject* pObject);

enum
{
    Mask_RefCount = 0x3FFFFF,        // src: PDB 1.10.155
    Mask_AddRef = 0x8FBFFFFF         // src: PDB 1.10.155
};

// Stores the held reference into the result value, then drops the reference the
// helper owns.
void AS3_UnboxArgV0_dtor_4(UnboxArgV0* self)
{
    if (!self->Vm->HandleException)
    {
        Value* pResult = self->Result;
        GcObject* pObject = self->r;
        if (pObject != nullptr)
            pObject->RefCount = (pObject->RefCount + 1) & Mask_AddRef;
        AS3_Value_AssignUnsafe(pResult, pObject);
        if (pObject != nullptr && ((uintptr_t)pObject & 1) == 0)
        {
            unsigned int refCount = pObject->RefCount;
            if ((refCount & Mask_RefCount) != 0)
            {
                pObject->RefCount = refCount - 1;
                AS3_RefCountBaseGC_ReleaseInternal(pObject);
            }
        }
    }

    GcObject* pStored = self->r;
    if (pStored != nullptr)
    {
        if ((uintptr_t)pStored & 1)
        {
            self->r = (GcObject*)((char*)pStored - 1);
        }
        else
        {
            unsigned int refCount = pStored->RefCount;
            if ((refCount & Mask_RefCount) != 0)
            {
                pStored->RefCount = refCount - 1;
                AS3_RefCountBaseGC_ReleaseInternal(pStored);
            }
        }
    }
}
}   // namespace f4m_1423c7340

// @f4 0x1423c7440
// Scaleform::GFx::AS3::UnboxArgV1<double,Scaleform::GFx::AS3::Instances::fl_geom::Point *>::~UnboxArgV1<double,Scaleform::GFx::AS3::Instances::fl_geom::Point *>
namespace f4m_1423c7450 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// An ActionScript 3 value.  src: modding community (Buffout 4 PDB)
class Value {
public:
    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kInt = 2, kUInt = 3, kNumber = 4 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        VU() {}
        VU(double value) : VNumber(value) {}

        double VNumber;
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    void SetKind(uint32_t kind) { flags = (flags & ~kKindMask) | kind; }

    void SetNumber(double v)
    {
        SetKind(kNumber);
        value = VU(v);
    }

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

namespace Instances {
namespace fl_geom {
class Point;
}
}

// The script result of a native method and the native value it is set from when the holder goes away.
// src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    ~UnboxArgV0();

    VM& vm;
    Value& result;
    R r;
};

template <class R>
inline UnboxArgV0<R>::~UnboxArgV0()
{
    if (!vm.IsException()) {
        Value& value = result;
        value.SetNumber(r);
    }
}

// The arguments of a one-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 : UnboxArgV0<R> {
    ~UnboxArgV1();

    A0 a0;
};


// The holder's destructor.  src: modding community (Buffout 4 PDB)
template <>
UnboxArgV1<double, Instances::fl_geom::Point*>::~UnboxArgV1()
{
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1423c7450

// @f4 0x1423c7480
// Scaleform::GFx::AS3::UnboxArgV1<double,Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *>::~UnboxArgV1<double,Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *>
namespace f4m_1423c7490 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// An ActionScript 3 value.  src: modding community (Buffout 4 PDB)
class Value {
public:
    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kInt = 2, kUInt = 3, kNumber = 4 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        VU() {}
        VU(double value) : VNumber(value) {}

        double VNumber;
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    void SetKind(uint32_t kind) { flags = (flags & ~kKindMask) | kind; }

    void SetNumber(double v)
    {
        SetKind(kNumber);
        value = VU(v);
    }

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

namespace Instances {
namespace fl_geom {
class Vector3D;
}
}

// The script result of a native method and the native value it is set from when the holder goes away.
// src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    ~UnboxArgV0();

    VM& vm;
    Value& result;
    R r;
};

template <class R>
inline UnboxArgV0<R>::~UnboxArgV0()
{
    if (!vm.IsException()) {
        Value& value = result;
        value.SetNumber(r);
    }
}

// The arguments of a one-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 : UnboxArgV0<R> {
    ~UnboxArgV1();

    A0 a0;
};


// The holder's destructor.  src: modding community (Buffout 4 PDB)
template <>
UnboxArgV1<double, Instances::fl_geom::Vector3D*>::~UnboxArgV1()
{
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1423c7490

// @f4 0x1423c74c0
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D>,Scaleform::GFx::AS3::Instances::fl_display::DisplayObject *>::~UnboxArgV1<Scaleform::GFx::A
namespace f4m_1423c74d0 {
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
void AS3_UnboxArgV1_dtor(Holder* holder)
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
}   // namespace f4m_1423c74d0

// @f4 0x1423c7560
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D>,Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D *>::~UnboxArgV1<Scaleform::GFx::AS3::SPtr
namespace f4m_1423c7570 {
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
void AS3_UnboxArgV1_dtor_2(Holder* holder)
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
}   // namespace f4m_1423c7570

// @f4 0x1423c7600
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Point>,double>::~UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Point>
namespace f4m_1423c7610 {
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
void AS3_UnboxArgV1_dtor_3(Holder* holder)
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
}   // namespace f4m_1423c7610

// @f4 0x1423c76a0
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D>,Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *>::~UnboxArgV1<Scaleform::GFx::AS3::SPtr
namespace f4m_1423c76b0 {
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
void AS3_UnboxArgV1_dtor_4(Holder* holder)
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
}   // namespace f4m_1423c76b0

// @f4 0x1423c7740
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object>,Scaleform::GFx::ASString const &>::~UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx
namespace f4m_1423c7750 {
struct RefCounted {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint32_t refCountAndFlags;
};

struct SharedCounter {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint32_t count;
};

struct VtableObject {
    uint8_t leadingBytes[0xa8];
    uint8_t flag_a8;
};

struct TargetObject {
    VtableObject* vtableObject;
    uint64_t field_08;
    RefCounted* refObject;
    SharedCounter* counter;
};

void GFx_ASStringNode_ReleaseNode(SharedCounter* counter);
void AS3_Value_AssignUnsafe(uint64_t arg1, RefCounted* refObject);
void AS3_RefCountBaseGC_ReleaseInternal(RefCounted* refObject);

void AS3_UnboxArgV1_dtor_5(TargetObject* target) {
    SharedCounter* counter = target->counter;
    counter->count -= 1;
    if (counter->count == 0) {
        GFx_ASStringNode_ReleaseNode(counter);
    }

    VtableObject* vtableObject = target->vtableObject;
    if (vtableObject->flag_a8 == 0) {
        uint64_t arg1 = target->field_08;
        RefCounted* refObject = target->refObject;
        if (refObject) {
            refObject->refCountAndFlags = (refObject->refCountAndFlags + 1) & 0x8fbfffff;
        }
        AS3_Value_AssignUnsafe(arg1, refObject);
        if (refObject) {
            if (!(reinterpret_cast<uintptr_t>(refObject) & 1)) {
                uint32_t count = refObject->refCountAndFlags;
                if (count & 0x3fffff) {
                    refObject->refCountAndFlags = count - 1;
                    AS3_RefCountBaseGC_ReleaseInternal(refObject);
                }
            }
        }
    }

    RefCounted* refObject = target->refObject;
    if (refObject) {
        if (reinterpret_cast<uintptr_t>(refObject) & 1) {
            target->refObject = reinterpret_cast<RefCounted*>(reinterpret_cast<uintptr_t>(refObject) - 1);
        } else {
            uint32_t count = refObject->refCountAndFlags;
            if (count & 0x3fffff) {
                refObject->refCountAndFlags = count - 1;
                AS3_RefCountBaseGC_ReleaseInternal(refObject);
            }
        }
    }
}
}   // namespace f4m_1423c7750

// @f4 0x1423c77f0
// Scaleform::GFx::AS3::UnboxArgV1<bool,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *>::~UnboxArgV1<bool,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *>
namespace f4m_1423c7800 {
struct Config_1423c7800
{
    char pad00[0xa8];
    uint8_t locked;         // 0xa8
};

struct Payload_1423c7800
{
    uint8_t value;
    uint64_t extra;
};

struct Dest_1423c7800
{
    uint32_t flags;         // 0x00
    char pad04[0x0c];
    Payload_1423c7800 payload;  // 0x10
};

struct Source_1423c7800
{
    Config_1423c7800* config;   // 0x00
    Dest_1423c7800* dest;       // 0x08
    uint8_t value;              // 0x10

    void AS3_UnboxArgV1_dtor_6();
};

void Source_1423c7800::AS3_UnboxArgV1_dtor_6()
{
    if (!config->locked)
    {
        Dest_1423c7800* d = dest;
        uint8_t v = value;
        d->flags = (d->flags & 0xffffffe1) | 1;   // mark set, clear kind bits
        Payload_1423c7800 p;
        p.value = v;
        d->payload = p;
    }
}
}   // namespace f4m_1423c7800

// @f4 0x1423c7830
// Scaleform::GFx::AS3::UnboxArgV1<bool,Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *>::~UnboxArgV1<bool,Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *>
namespace f4m_1423c7840 {
// Stores a boolean into a typed value slot unless the owner is locked (reasoned name kept as FUN_).

struct ValueOwner
{
    void* vtable;
    unsigned long long fields[20];
    bool locked;
};

struct ValuePayload_1423c7840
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
    ValuePayload_1423c7840 payload;
};

struct SetBoolContext_1423c7840
{
    ValueOwner* owner;
    ValueSlot* slot;
    bool value;
};

inline void StoreBool(ValueSlot* slot, bool value)
{
    slot->typeFlags = (slot->typeFlags & ~0x1eu) | 1u;
    ValuePayload_1423c7840 p;
    p.b = value;
    slot->payload = p;
}

void AS3_UnboxArgV1_dtor_7(SetBoolContext_1423c7840* ctx)
{
    if (!ctx->owner->locked)
    {
        ValueSlot* slot = ctx->slot;
        bool value = ctx->value;
        StoreBool(slot, value);
    }
}
}   // namespace f4m_1423c7840

// @f4 0x1423c7870
// Scaleform::GFx::AS3::UnboxArgV1<bool,Scaleform::GFx::AS3::Instances::fl_vec::Vector_object *>::~UnboxArgV1<bool,Scaleform::GFx::AS3::Instances::fl_vec::Vector_object *>
namespace f4m_1423c7880 {
// Stores a boolean into a typed value slot unless the owner is locked (reasoned name kept as FUN_).

struct ValueOwner
{
    void* vtable;
    unsigned long long fields[20];
    bool locked;
};

struct ValuePayload_1423c7880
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
    ValuePayload_1423c7880 payload;
};

struct SetBoolContext_1423c7880
{
    ValueOwner* owner;
    ValueSlot* slot;
    bool value;
};

inline void StoreBool(ValueSlot* slot, bool value)
{
    slot->typeFlags = (slot->typeFlags & ~0x1eu) | 1u;
    ValuePayload_1423c7880 p;
    p.b = value;
    slot->payload = p;
}

void AS3_UnboxArgV1_dtor_8(SetBoolContext_1423c7880* ctx)
{
    if (!ctx->owner->locked)
    {
        ValueSlot* slot = ctx->slot;
        bool value = ctx->value;
        StoreBool(slot, value);
    }
}
}   // namespace f4m_1423c7880

// @f4 0x1423c78f0
// Scaleform::GFx::AS3::UnboxArgV2<double,Scaleform::GFx::AS3::Instances::fl_geom::Point *,Scaleform::GFx::AS3::Instances::fl_geom::Point *>::~UnboxArgV2<double,Scaleform::GFx::AS3::Instances::fl_geom::P
namespace f4m_1423c7900 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// An ActionScript 3 value.  src: modding community (Buffout 4 PDB)
class Value {
public:
    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kInt = 2, kUInt = 3, kNumber = 4 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        VU() {}
        VU(double value) : VNumber(value) {}

        double VNumber;
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    void SetKind(uint32_t kind) { flags = (flags & ~kKindMask) | kind; }

    void SetNumber(double v)
    {
        SetKind(kNumber);
        value = VU(v);
    }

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

namespace Instances {
namespace fl_geom {
class Point;
}
}

// The script result of a native method and the native value it is set from when the holder goes away.
// src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    ~UnboxArgV0();

    VM& vm;
    Value& result;
    R r;
};

template <class R>
inline UnboxArgV0<R>::~UnboxArgV0()
{
    if (!vm.IsException()) {
        Value& value = result;
        value.SetNumber(r);
    }
}

// The arguments of a one-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 : UnboxArgV0<R> {
    ~UnboxArgV1();

    A0 a0;
};

template <class R, class A0>
inline UnboxArgV1<R, A0>::~UnboxArgV1()
{
}

// The arguments of a two-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1>
struct UnboxArgV2 : UnboxArgV1<R, A0> {
    ~UnboxArgV2();

    A1 a1;
};


// The holder's destructor.  src: modding community (Buffout 4 PDB)
template <>
UnboxArgV2<double, Instances::fl_geom::Point*, Instances::fl_geom::Point*>::~UnboxArgV2()
{
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1423c7900

// @f4 0x1423c7930
// Scaleform::GFx::AS3::UnboxArgV2<double,Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *,Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *>::~UnboxArgV2<double,Scaleform::GFx::AS3::Instances::fl_g
namespace f4m_1423c7940 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// An ActionScript 3 value.  src: modding community (Buffout 4 PDB)
class Value {
public:
    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kInt = 2, kUInt = 3, kNumber = 4 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        VU() {}
        VU(double value) : VNumber(value) {}

        double VNumber;
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    void SetKind(uint32_t kind) { flags = (flags & ~kKindMask) | kind; }

    void SetNumber(double v)
    {
        SetKind(kNumber);
        value = VU(v);
    }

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

namespace Instances {
namespace fl_geom {
class Vector3D;
}
}

// The script result of a native method and the native value it is set from when the holder goes away.
// src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    ~UnboxArgV0();

    VM& vm;
    Value& result;
    R r;
};

template <class R>
inline UnboxArgV0<R>::~UnboxArgV0()
{
    if (!vm.IsException()) {
        Value& value = result;
        value.SetNumber(r);
    }
}

// The arguments of a one-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 : UnboxArgV0<R> {
    ~UnboxArgV1();

    A0 a0;
};

template <class R, class A0>
inline UnboxArgV1<R, A0>::~UnboxArgV1()
{
}

// The arguments of a two-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1>
struct UnboxArgV2 : UnboxArgV1<R, A0> {
    ~UnboxArgV2();

    A1 a1;
};


// The holder's destructor.  src: modding community (Buffout 4 PDB)
template <>
UnboxArgV2<double, Instances::fl_geom::Vector3D*, Instances::fl_geom::Vector3D*>::~UnboxArgV2()
{
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1423c7940

// @f4 0x1423c79a0
// Scaleform::GFx::AS3::UnboxArgV2<bool,Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *,double>::~UnboxArgV2<bool,Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *,double>
namespace f4m_1423c79b0 {
// Stores a boolean into a typed value slot unless the owner is locked (reasoned name kept as FUN_).

struct ValueOwner
{
    void* vtable;
    unsigned long long fields[20];
    bool locked;
};

struct ValuePayload_1423c79b0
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
    ValuePayload_1423c79b0 payload;
};

struct SetBoolContext_1423c79b0
{
    ValueOwner* owner;
    ValueSlot* slot;
    bool value;
};

inline void StoreBool(ValueSlot* slot, bool value)
{
    slot->typeFlags = (slot->typeFlags & ~0x1eu) | 1u;
    ValuePayload_1423c79b0 p;
    p.b = value;
    slot->payload = p;
}

void AS3_UnboxArgV2_dtor(SetBoolContext_1423c79b0* ctx)
{
    if (!ctx->owner->locked)
    {
        ValueSlot* slot = ctx->slot;
        bool value = ctx->value;
        StoreBool(slot, value);
    }
}
}   // namespace f4m_1423c79b0

// @f4 0x1423c79e0
// Scaleform::GFx::AS3::UnboxArgV2<bool,Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *,bool>::~UnboxArgV2<bool,Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *,bool>
namespace f4m_1423c79f0 {
// Stores a boolean into a typed value slot unless the owner is locked (reasoned name kept as FUN_).

struct ValueOwner
{
    void* vtable;
    unsigned long long fields[20];
    bool locked;
};

struct ValuePayload_1423c79f0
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
    ValuePayload_1423c79f0 payload;
};

struct SetBoolContext_1423c79f0
{
    ValueOwner* owner;
    ValueSlot* slot;
    bool value;
};

inline void StoreBool(ValueSlot* slot, bool value)
{
    slot->typeFlags = (slot->typeFlags & ~0x1eu) | 1u;
    ValuePayload_1423c79f0 p;
    p.b = value;
    slot->payload = p;
}

void AS3_UnboxArgV2_dtor_2(SetBoolContext_1423c79f0* ctx)
{
    if (!ctx->owner->locked)
    {
        ValueSlot* slot = ctx->slot;
        bool value = ctx->value;
        StoreBool(slot, value);
    }
}
}   // namespace f4m_1423c79f0

// @f4 0x1423c7a20
// Scaleform::GFx::AS3::UnboxArgV2<bool,Scaleform::GFx::AS3::Instances::fl_vec::Vector_object *,Scaleform::GFx::ASString const &>::~UnboxArgV2<bool,Scaleform::GFx::AS3::Instances::fl_vec::Vector_object *
namespace f4m_1423c7a30 {
// Scaleform::GFx::AS3::UnboxArgV2<bool,Scaleform::GFx::AS3::Instances::fl_vec::Vector_object *,Scaleform::GFx::ASString const &>::~UnboxArgV2  // src: PDB 1.10.155

namespace Scaleform {
    namespace GFx {
        struct ASStringNode {
            const char* pData;
            void* pManager;
            ASStringNode* pNext;
            uint32_t refCount;
            uint32_t hashFlags;
            uint32_t size;
        };

        struct ASString {
            ASStringNode* pNode;
        };

        namespace AS3 {
            struct VM {
                char pad00[0xa8];
                bool HandleException;
            };

            struct Value {
                union V1U {
                    bool VBool;
                    uint64_t pad;
                };

                union V2U {
                    void* VObj;
                    uint64_t pad;
                };

                struct VStruct {
                    V1U _1;
                    V2U _2;
                };

                union VU {
                    long double VNumber;
                    VStruct VS;
                };

                uint32_t Flags;
                char pad04[4];
                void* Bonus;
                VU value;
            };

            struct UnboxArgV2 {
                VM* Vm;
                Value* Result;
                bool r;
                char pad11[7];
                void* a0;
                ASString a1;
            };
        }
    }
}

extern void GFx_ASStringNode_ReleaseNode(Scaleform::GFx::ASStringNode* pNode);

void AS3_UnboxArgV2_dtor_3(Scaleform::GFx::AS3::UnboxArgV2* thisPtr)
{
    Scaleform::GFx::ASStringNode* pNode = thisPtr->a1.pNode;
    if (--pNode->refCount == 0)
        GFx_ASStringNode_ReleaseNode(pNode);

    if (!thisPtr->Vm->HandleException)
    {
        Scaleform::GFx::AS3::Value* result = thisPtr->Result;
        bool r = thisPtr->r;
        result->Flags = (result->Flags & 0xFFFFFFE1) | 1;
        Scaleform::GFx::AS3::Value::VStruct vs;
        vs._1.VBool = r;
        result->value.VS = vs;
    }
}
}   // namespace f4m_1423c7a30

// @f4 0x1423c7ac0
// Scaleform::GFx::AS3::UnboxArgV3<bool,Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *,double,bool>::~UnboxArgV3<bool,Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *,double,bool>
namespace f4m_1423c7ad0 {
// Stores a boolean into a typed value slot unless the owner is locked (reasoned name kept as FUN_).

struct ValueOwner
{
    void* vtable;
    unsigned long long fields[20];
    bool locked;
};

struct ValuePayload_1423c7ad0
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
    ValuePayload_1423c7ad0 payload;
};

struct SetBoolContext_1423c7ad0
{
    ValueOwner* owner;
    ValueSlot* slot;
    bool value;
};

inline void StoreBool(ValueSlot* slot, bool value)
{
    slot->typeFlags = (slot->typeFlags & ~0x1eu) | 1u;
    ValuePayload_1423c7ad0 p;
    p.b = value;
    slot->payload = p;
}

void AS3_UnboxArgV3_dtor(SetBoolContext_1423c7ad0* ctx)
{
    if (!ctx->owner->locked)
    {
        ValueSlot* slot = ctx->slot;
        bool value = ctx->value;
        StoreBool(slot, value);
    }
}
}   // namespace f4m_1423c7ad0

// @f4 0x1423c7b00
// Scaleform::GFx::AS3::ClassTraits::fl_geom::ColorTransform::~ColorTransform
namespace f4m_1423c7b10 {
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
void fl_geom_ColorTransform_dtor(HandleOwner* object) {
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
}   // namespace f4m_1423c7b10

// @f4 0x1423c7b80
// Scaleform::GFx::AS3::ClassTraits::fl_geom::Matrix3D::~Matrix3D
namespace f4m_1423c7b90 {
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
void fl_geom_Matrix3D_dtor(HandleOwner* object) {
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
}   // namespace f4m_1423c7b90

// @f4 0x1423c7c00
// Scaleform::GFx::AS3::ClassTraits::fl_geom::Matrix::~Matrix
namespace f4m_1423c7c10 {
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
void fl_geom_Matrix_dtor(HandleOwner* object) {
    uintptr_t handle = object->handle;
    if (handle != 0) {
        if (handle & 1) {
            object->handle = handle - 1;
            return AS3_Traits_dtor(object);
        }
        HandleTarget* target = reinterpret_cast<HandleTarget*>(handle);
        if ((target->refCount & 0x3fffff) != 0) {
            target->refCount -= 1;
            AS3_RefCountBaseGC_ReleaseInternal(target);
        }
    }
    return AS3_Traits_dtor(object);
}
}   // namespace f4m_1423c7c10

// @f4 0x1423c7c80
// Scaleform::GFx::AS3::ClassTraits::fl_geom::PerspectiveProjection::~PerspectiveProjection
namespace f4m_1423c7c90 {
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
void fl_geom_PerspectiveProjection_dtor(HandleOwner* object) {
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
}   // namespace f4m_1423c7c90

// @f4 0x1423c7d00
// Scaleform::GFx::AS3::ClassTraits::fl_geom::Point::~Point
namespace f4m_1423c7d10 {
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
void fl_geom_Point_dtor(HandleOwner* object) {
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
}   // namespace f4m_1423c7d10

// @f4 0x1423c7d90
// Scaleform::GFx::AS3::ClassTraits::fl_geom::Rectangle::~Rectangle
namespace f4m_1423c7da0 {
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
void fl_geom_Rectangle_dtor(HandleOwner* object) {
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
}   // namespace f4m_1423c7da0

// @f4 0x1423c7e10
// Scaleform::GFx::AS3::ClassTraits::fl_geom::Transform::~Transform
namespace f4m_1423c7e20 {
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
void fl_geom_Transform_dtor(HandleOwner* object) {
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
}   // namespace f4m_1423c7e20

// @f4 0x1423c7e90
// Scaleform::GFx::AS3::ClassTraits::fl_geom::Vector3D::~Vector3D
namespace f4m_1423c7ea0 {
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
void fl_geom_Vector3D_dtor(HandleOwner* object) {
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
}   // namespace f4m_1423c7ea0

// @f4 0x1423c7ef0
// Scaleform::GFx::AS3::Classes::fl_geom::Vector3D::~Vector3D
namespace f4m_1423c7f00 {
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(void* self);
extern "C" void AS3_Class_dtor(void* self);

struct Cls_1423c7f00 {
    uint8_t unk00[0x50];
    void* unk50;
    void* unk58;
    void* unk60;
};

extern "C" void fl_geom_Vector3D_dtor_2(Cls_1423c7f00* self)
{
    void* p60 = self->unk60;
    if (p60 != nullptr) {
        if ((reinterpret_cast<uintptr_t>(p60) & 1) != 0) {
            self->unk60 = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(p60) - 1);
        } else {
            uint32_t v = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p60) + 0x20);
            if ((v & 0x3fffff) != 0) {
                *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p60) + 0x20) = v - 1;
                AS3_RefCountBaseGC_ReleaseInternal(p60);
            }
        }
    }
    void* p58 = self->unk58;
    if (p58 != nullptr) {
        if ((reinterpret_cast<uintptr_t>(p58) & 1) != 0) {
            self->unk58 = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(p58) - 1);
        } else {
            uint32_t v = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p58) + 0x20);
            if ((v & 0x3fffff) != 0) {
                *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p58) + 0x20) = v - 1;
                AS3_RefCountBaseGC_ReleaseInternal(p58);
            }
        }
    }
    void* p50 = self->unk50;
    if (p50 != nullptr) {
        if ((reinterpret_cast<uintptr_t>(p50) & 1) != 0) {
            self->unk50 = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(p50) - 1);
            AS3_Class_dtor(self);
            return;
        }
        uint32_t v = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p50) + 0x20);
        if ((v & 0x3fffff) != 0) {
            *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p50) + 0x20) = v - 1;
            AS3_RefCountBaseGC_ReleaseInternal(p50);
        }
    }
    AS3_Class_dtor(self);
}
}   // namespace f4m_1423c7f00

// @f4 0x1423c8070
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::ColorTransform>::operator=   as3_abc_type.h:193
namespace f4m_1423c8080 {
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
}   // namespace f4m_1423c8080

// @f4 0x1423c80e0
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D>::operator=   as3_abc_type.h:193
namespace f4m_1423c80f0 {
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
}   // namespace f4m_1423c80f0

// @f4 0x1423c8150
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Matrix>::operator=   as3_abc_type.h:193
namespace f4m_1423c8160 {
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
CountedHandle* AS3_SPtr_op_assign_3(CountedHandle* destination, const CountedHandle* source) {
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
}   // namespace f4m_1423c8160

// @f4 0x1423c81c0
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::PerspectiveProjection>::operator=   as3_abc_type.h:193
namespace f4m_1423c81d0 {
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
CountedHandle* AS3_SPtr_op_assign_4(CountedHandle* destination, const CountedHandle* source) {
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
}   // namespace f4m_1423c81d0

// @f4 0x1423c8230
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle>::operator=   as3_abc_type.h:193
namespace f4m_1423c8240 {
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
CountedHandle* AS3_SPtr_op_assign_5(CountedHandle* destination, const CountedHandle* source) {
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
}   // namespace f4m_1423c8240

// @f4 0x1423c82a0
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D>::operator=   as3_abc_type.h:201
namespace f4m_1423c82b0 {
namespace Scaleform
{
	typedef uintptr_t UPInt;

	template <class T>
	class Pickable
	{
	public:
		T* GetPtr() const { return pV; }

		T* pV;
	};

	namespace GFx
	{
		namespace AS3
		{
			// Garbage-collected object; the low 22 bits of RefCount count references.
			template <int Stat>
			class RefCountBaseGC
			{
			public:
				void Release()
				{
					if ((RefCount & 0x3FFFFF) == 0)
						return;
					--RefCount;
					ReleaseInternal();
				}

			private:
				void ReleaseInternal() const;

			public:
				void* unk00;
				void* unk08;
				void* unk10;
				void* unk18;
				uint32_t RefCount;  // 20
			};

			namespace Instances
			{
				namespace fl_geom
				{
					class Vector3D : public RefCountBaseGC<328>
					{
					};
				}
			}

			// Strong pointer; an odd value is a tagged pointer that holds no reference.
			template <class T>
			class SPtr
			{
			public:
				SPtr& operator=(Pickable<T> v);

				SPtr& Pick(Pickable<T> v)
				{
					if (v.GetPtr() != pObject)
					{
						Release();
						pObject = v.GetPtr();
					}
					return *this;
				}

				void Release()
				{
					if (pObject)
					{
						if (reinterpret_cast<UPInt>(pObject) & 1)
							pObject = reinterpret_cast<T*>(reinterpret_cast<UPInt>(pObject) - 1);
						else
							pObject->Release();
					}
				}

				T* pObject;
			};

			// src: PC_PDB_2019 0x1423c82b0
			template <>
			SPtr<Instances::fl_geom::Vector3D>& SPtr<Instances::fl_geom::Vector3D>::operator=(Pickable<Instances::fl_geom::Vector3D> v)
			{
				return Pick(v);
			}
		}
	}
}
}   // namespace f4m_1423c82b0

// @f4 0x1423c8420
// Scaleform::Render::operator*   render_matrix3x4.h:194
namespace f4m_1423c8430 {
void Render_Matrix3x4_MultiplyMatrix(void* apThis);

void* Scaleform_Render_op_times(void* apThis)
{
	Render_Matrix3x4_MultiplyMatrix(apThis);
	return apThis;
}
}   // namespace f4m_1423c8430

// @f4 0x1423c8480
// Scaleform::operator+   as3_abc_type.h:109
namespace f4m_1423c8490 {
uint64_t Scaleform_String_ctor(uint64_t, uint64_t, uint32_t);
uint64_t Scaleform_String_op_plus(uint64_t, uint64_t, uint64_t);
class DispatchInterface1423c8490_4b {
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

uint64_t Scaleform_op_plus(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    uint64_t outputValue1;
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg3);
    const uint32_t value191 = *reinterpret_cast<const uint32_t*>(value101 + 0x20);
    const uint64_t value231 = *reinterpret_cast<const uint64_t*>(value101);
    const uint64_t callResult311 = Scaleform_String_ctor(reinterpret_cast<uintptr_t>(&outputValue1), value231, value191);
    Scaleform_String_op_plus(arg2, arg1, callResult311);
    const uint64_t value501 = outputValue1;
    const uint32_t atomicValue591 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>((value501 & 0xfffffffffffffffcULL) + 0x8)->fetch_sub(1) - 1);
    if (!(atomicValue591 != 0)) {
        const uint64_t value651 = Scaleform_Memory_pGlobalHeap;
        const uint64_t value721 = *reinterpret_cast<const uint64_t*>(value651);
        reinterpret_cast<DispatchInterface1423c8490_4b*>(value651)->Invoke((value501 & 0xfffffffffffffffcULL));
    }
    return arg1;
}
}   // namespace f4m_1423c8490

// @f4 0x1423c84e0
// Scaleform::GFx::AS3::ClassTraits::fl_geom::ColorTransform::`scalar deleting destructor'
namespace f4m_1423c84f0 {
// fl_geom_ColorTransform_scalar_deleting_destructor: deleting destructor: drops the tagged value reference (a tagged pointer just
// loses its tag bit's extra count; an object loses one reference and is checked for release),
// runs the base teardown and frees the object through the global heap when asked.

struct TaggedTarget
{
    void AS3_RefCountBaseGC_ReleaseInternal();

    unsigned char pad00[0x20];
    unsigned int refBits;
};

struct GlobalHeap
{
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
    virtual void Free(void* a_block);
};

extern GlobalHeap* Scaleform_Memory_pGlobalHeap;

struct TaggedHolder
{
    TaggedHolder* fl_geom_ColorTransform_scalar_deleting_destructor(unsigned int a_flags);
    void AS3_Traits_dtor();

    unsigned char pad00[0xc8];
    unsigned long long tagged;
};

TaggedHolder* TaggedHolder::fl_geom_ColorTransform_scalar_deleting_destructor(unsigned int a_flags)
{
    unsigned long long value = tagged;
    if (value) {
        if (value & 1) {
            tagged = value - 1;
        } else {
            TaggedTarget* target = reinterpret_cast<TaggedTarget*>(value);
            unsigned int bits = target->refBits;
            if (bits & 0x3fffff) {
                target->refBits = bits - 1;
                target->AS3_RefCountBaseGC_ReleaseInternal();
            }
        }
    }
    AS3_Traits_dtor();
    if (a_flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(this);
    }
    return this;
}
}   // namespace f4m_1423c84f0

// @f4 0x1423c8550
// Scaleform::GFx::AS3::InstanceTraits::fl_geom::ColorTransform::`scalar deleting destructor'
namespace f4m_1423c8560 {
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
void* Owner_Destroy_1423c8560(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1423c8560

// @f4 0x1423c8590
// Scaleform::GFx::AS3::Instances::fl_geom::ColorTransform::`scalar deleting destructor'
namespace f4m_1423c85a0 {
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

void* fl_geom_ColorTransform_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	AS3_Instance_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423c85a0

// @f4 0x1423c85d0
// Scaleform::GFx::AS3::ClassTraits::fl_geom::Matrix3D::`scalar deleting destructor'
namespace f4m_1423c85e0 {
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
        if (taggedObject)
        {
            if (taggedObject & 1)
            {
                taggedObject -= 1;
            }
            else
            {
                GcObject* object = reinterpret_cast<GcObject*>(taggedObject);
                if (object->referenceState & 0x3fffff)
                {
                    --object->referenceState;
                    AS3_RefCountBaseGC_ReleaseInternal(object);
                }
            }
        }
    }
};

struct ScaleformHeap
{
    enum { kFreeSlot = 12 };
    void** dispatch;

    void Free(void* memory)
    {
        typedef void (*FreeFunction)(ScaleformHeap*, void*);
        reinterpret_cast<FreeFunction>(dispatch[kFreeSlot])(this, memory);
    }
};

extern ScaleformHeap* Scaleform_Memory_pGlobalHeap;

struct ScriptObject
{
    void* dispatch;
    uintptr_t collectorAndFlags;
    GcObject* next;
    GcObject* previous;
    uint32_t referenceState;
    uint32_t objectFlags;
    uint64_t objectData28;
    uint64_t objectData30;
    uint64_t propertyData38;
    uint64_t propertyData40;
    uint64_t propertyData48;
    uint64_t propertyData50;
    uint64_t propertyData58;
    uint64_t propertyData60;
    uint64_t propertyData68;
    uint64_t propertyData70;
    uint64_t propertyData78;
    uint64_t propertyData80;
    GcPointer objectLink;
    GcPointer ownerLink;
    uint64_t memberData98;
    uint64_t memberDataA0;
    void* memberStorage;
    uint64_t memberStorageSize;
    uint64_t objectDataB8;
    uint64_t objectDataC0;
    GcPointer retainedObject;

    ScriptObject* fl_geom_Matrix3D_scalar_deleting_destructor(unsigned deleteFlags);
};

void AS3_Traits_dtor(ScriptObject* object);

ScriptObject* ScriptObject::fl_geom_Matrix3D_scalar_deleting_destructor(unsigned deleteFlags)
{
    retainedObject.Release();
    AS3_Traits_dtor(this);
    if (deleteFlags & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);
    return this;
}
}   // namespace f4m_1423c85e0

// @f4 0x1423c8640
// Scaleform::GFx::AS3::InstanceTraits::fl_geom::Matrix3D::`scalar deleting destructor'
namespace f4m_1423c8650 {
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
void* Owner_Destroy_1423c8650(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1423c8650

// @f4 0x1423c8680
// Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D::`scalar deleting destructor'
namespace f4m_1423c8690 {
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

void* fl_geom_Matrix3D_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	AS3_Instance_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423c8690

// @f4 0x1423c86c0
// Scaleform::GFx::AS3::ClassTraits::fl_geom::Matrix::`scalar deleting destructor'
namespace f4m_1423c86d0 {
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
Object* fl_geom_Matrix_scalar_deleting_destructor(Object* object, uint32_t flags)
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
}   // namespace f4m_1423c86d0

// @f4 0x1423c8730
// Scaleform::GFx::AS3::InstanceTraits::fl_geom::Matrix::`scalar deleting destructor'
namespace f4m_1423c8740 {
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
void* Owner_Destroy_1423c8740(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1423c8740

// @f4 0x1423c8770
// Scaleform::GFx::AS3::Instances::fl_geom::Matrix::`scalar deleting destructor'
namespace f4m_1423c8780 {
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

void* fl_geom_Matrix_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	AS3_Instance_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423c8780

// @f4 0x1423c87b0
// Scaleform::GFx::AS3::ClassTraits::fl_geom::PerspectiveProjection::`scalar deleting destructor'
namespace f4m_1423c87c0 {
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
Object* fl_geom_PerspectiveProjection_scalar_deleting_destructor(Object* object, uint32_t flags)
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
}   // namespace f4m_1423c87c0

// @f4 0x1423c8820
// Scaleform::GFx::AS3::InstanceTraits::fl_geom::PerspectiveProjection::`scalar deleting destructor'
namespace f4m_1423c8830 {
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
void* Owner_Destroy_1423c8830(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1423c8830

// @f4 0x1423c8860
// Scaleform::GFx::AS3::Instances::fl_geom::PerspectiveProjection::`scalar deleting destructor'
namespace f4m_1423c8870 {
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

void* fl_geom_PerspectiveProjection_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	AS3_Instance_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423c8870

// @f4 0x1423c88a0
// Scaleform::GFx::AS3::ClassTraits::fl_geom::Point::`scalar deleting destructor'
namespace f4m_1423c88b0 {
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
Object* fl_geom_Point_scalar_deleting_destructor(Object* object, uint32_t flags)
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
}   // namespace f4m_1423c88b0

// @f4 0x1423c8910
// Scaleform::GFx::AS3::Classes::fl_geom::Point::`scalar deleting destructor'
namespace f4m_1423c8920 {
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

void* fl_geom_Point_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423c8920

// @f4 0x1423c8950
// Scaleform::GFx::AS3::InstanceTraits::fl_geom::Point::`scalar deleting destructor'
namespace f4m_1423c8960 {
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
void* Owner_Destroy_1423c8960(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1423c8960

// @f4 0x1423c8990
// Scaleform::GFx::AS3::Instances::fl_geom::Point::`scalar deleting destructor'
namespace f4m_1423c89a0 {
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

void* fl_geom_Point_scalar_deleting_destructor_3(void* apThis, unsigned int auiFlags)
{
	AS3_Instance_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423c89a0

// @f4 0x1423c89d0
// Scaleform::GFx::AS3::ClassTraits::fl_geom::Rectangle::`scalar deleting destructor'
namespace f4m_1423c89e0 {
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
Object* fl_geom_Rectangle_scalar_deleting_destructor(Object* object, uint32_t flags)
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
}   // namespace f4m_1423c89e0

// @f4 0x1423c8a40
// Scaleform::GFx::AS3::InstanceTraits::fl_geom::Rectangle::`scalar deleting destructor'
namespace f4m_1423c8a50 {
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
void* Owner_Destroy_1423c8a50(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1423c8a50

// @f4 0x1423c8a80
// Scaleform::GFx::AS3::Instances::fl_geom::Rectangle::`scalar deleting destructor'
namespace f4m_1423c8a90 {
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

void* fl_geom_Rectangle_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	AS3_Instance_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423c8a90

// @f4 0x1423c8ac0
// Scaleform::GFx::AS3::ClassTraits::fl_geom::Transform::`scalar deleting destructor'
namespace f4m_1423c8ad0 {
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
Object* fl_geom_Transform_scalar_deleting_destructor(Object* object, uint32_t flags)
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
}   // namespace f4m_1423c8ad0

// @f4 0x1423c8b30
// Scaleform::GFx::AS3::InstanceTraits::fl_geom::Transform::`scalar deleting destructor'
namespace f4m_1423c8b40 {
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
void* Owner_Destroy_1423c8b40(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1423c8b40

// @f4 0x1423c8b70
// Scaleform::GFx::AS3::Instances::fl_geom::Transform::`scalar deleting destructor'
namespace f4m_1423c8b80 {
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

void* fl_geom_Transform_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	AS3_Instance_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423c8b80

// @f4 0x1423c8bb0
// Scaleform::GFx::AS3::ClassTraits::fl_geom::Vector3D::`scalar deleting destructor'
namespace f4m_1423c8bc0 {
// Reference-counted pool entry: the low 22 bits of refCount hold the count.
struct PoolEntry {
    void* vtable;
    PoolEntry* next;
    void* data;
    uint64_t hash;
    uint32_t refCount;
};

// Heap interface reached through the global memory manager.
struct ScrapHeap {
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
    virtual void Deallocate(void* block);
};

struct FUN_1423c8bc0_Owner {
    uint8_t base[0xc8];
    PoolEntry* entry;
};

extern ScrapHeap* Scaleform_Memory_pGlobalHeap;
void AS3_RefCountBaseGC_ReleaseInternal(PoolEntry* entry);
void AS3_Traits_dtor(FUN_1423c8bc0_Owner* object);

// Scalar deleting destructor: drops the entry reference, runs the base destructor and frees the object on request.
FUN_1423c8bc0_Owner* fl_geom_Vector3D_scalar_deleting_destructor(FUN_1423c8bc0_Owner* object, uint32_t flags)
{
    PoolEntry* entry = object->entry;
    if (entry) {
        if ((uintptr_t)entry & 1) {
            object->entry = (PoolEntry*)((uintptr_t)entry - 1);
        } else if (entry->refCount & 0x3fffff) {
            --entry->refCount;
            AS3_RefCountBaseGC_ReleaseInternal(entry);
        }
    }
    AS3_Traits_dtor(object);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Deallocate(object);
    }
    return object;
}
}   // namespace f4m_1423c8bc0

// @f4 0x1423c8c20
// Scaleform::GFx::AS3::Classes::fl_geom::Vector3D::`scalar deleting destructor'
namespace f4m_1423c8c30 {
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
void fl_geom_Vector3D_dtor_2(void* apThis);

void* fl_geom_Vector3D_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	fl_geom_Vector3D_dtor_2(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423c8c30

// @f4 0x1423c8c60
// Scaleform::GFx::AS3::InstanceTraits::fl_geom::Vector3D::`scalar deleting destructor'
namespace f4m_1423c8c70 {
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
void* Owner_Destroy_1423c8c70(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_1423c8c70

// @f4 0x1423c8ca0
// Scaleform::GFx::AS3::Instances::fl_geom::Vector3D::`scalar deleting destructor'
namespace f4m_1423c8cb0 {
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

void* fl_geom_Vector3D_scalar_deleting_destructor_3(void* apThis, unsigned int auiFlags)
{
	AS3_Instance_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423c8cb0

// @f4 0x1423c8ce0
// Scaleform::GFx::AS3::Instances::fl_geom::ColorTransform::AS3Constructor   as3_obj_geom_colortransform.cpp:140
namespace f4m_1423c8cf0 {
struct Slot_1423c8cf0 {
    uint8_t unk00[0x20];
};

struct Owner_1423c8cf0 {
    uint8_t unk00[0x40];
    uint64_t value40;
    uint64_t value48;
    uint64_t value50;
    uint64_t value58;
    uint64_t value60;
    uint64_t value68;
    uint64_t value70;
    uint64_t value78;
};

uint8_t* AS3_Value_Convert2Number(Slot_1423c8cf0* slot, uint32_t* scratch, uint64_t* value);

void fl_geom_ColorTransform_AS3Constructor(Owner_1423c8cf0* owner, uint32_t count, Slot_1423c8cf0* slots)
{
    uint32_t scratch;
    if (count == 0)
        return;
    if (!*AS3_Value_Convert2Number(&slots[0], &scratch, &owner->value70) || count <= 1)
        return;
    if (!*AS3_Value_Convert2Number(&slots[1], &scratch, &owner->value60) || count <= 2)
        return;
    if (!*AS3_Value_Convert2Number(&slots[2], &scratch, &owner->value50) || count <= 3)
        return;
    if (!*AS3_Value_Convert2Number(&slots[3], &scratch, &owner->value40) || count <= 4)
        return;
    if (!*AS3_Value_Convert2Number(&slots[4], &scratch, &owner->value78) || count <= 5)
        return;
    if (!*AS3_Value_Convert2Number(&slots[5], &scratch, &owner->value68) || count <= 6)
        return;
    if (!*AS3_Value_Convert2Number(&slots[6], &scratch, &owner->value58) || count <= 7)
        return;
    AS3_Value_Convert2Number(&slots[7], &scratch, &owner->value48);
}
}   // namespace f4m_1423c8cf0

// @f4 0x1423c9140
// Scaleform::GFx::AS3::Instances::fl_geom::Matrix::AS3Constructor   as3_obj_geom_matrix.cpp:329
namespace f4m_1423c9150 {
// src: PC_PDB_2019 0x1423c9150
namespace Scaleform { namespace GFx { namespace AS3 {
class CheckResult {
public:
    bool ok;
    CheckResult(bool b) throw() : ok(b) {}
    operator bool() const throw() { return ok; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const throw();
    unsigned long long Flags;
    unsigned long long Bonus;
    unsigned long long v0;
    unsigned long long v1;
};
namespace Instances {
namespace fl {
class Object {
public:
    virtual void vslot0();
    char pad[0x38];
};
}
namespace fl_geom {
class Matrix : public fl::Object {
public:
    double a, b, c, d, tx, ty;
    virtual void AS3Constructor(unsigned int argc, const Value* argv);
};
void Matrix::AS3Constructor(unsigned int argc, const Value* argv)
{
    a = 1.0;
    b = 0.0;
    c = 0.0;
    d = 1.0;
    tx = 0.0;
    ty = 0.0;
    if (argc > 0 && argv[0].Convert2Number(a)
        && argc > 1 && argv[1].Convert2Number(b)
        && argc > 2 && argv[2].Convert2Number(c)
        && argc > 3 && argv[3].Convert2Number(d)
        && argc > 4 && argv[4].Convert2Number(tx)
        && argc > 5)
        argv[5].Convert2Number(ty);
}
}}}}}
}   // namespace f4m_1423c9150

// @f4 0x1423c9260
// Scaleform::GFx::AS3::Instances::fl_geom::PerspectiveProjection::AS3Constructor   as3_obj_geom_perspectiveprojection.cpp:198
namespace f4m_1423c9270 {
namespace Scaleform { namespace GFx {
namespace NumberUtil { bool IsNaN(double number); }
namespace AS3 {
class CheckResult {
    bool Result;
public:
    operator bool() const { return Result; }
};
class Value {
    uint64_t Storage[4];
public:
    CheckResult Convert2Number(double& number) const;
};
namespace Instances { namespace fl_geom {
class PerspectiveProjection {
protected:
    virtual void AS3Constructor(unsigned argc, const Value* argv);
private:
    char ObjectState[0x38];
    float ProjectionCenterX;
    float ProjectionCenterY;
    double FocalLength;
    double FieldOfView;
};

// src: reasoned from the registered constructor and its numeric conversions
void PerspectiveProjection::AS3Constructor(unsigned argc, const Value* argv)
{
    if (argc > 0) {
        double number;
        if (argv[0].Convert2Number(number)) {
            if (number != 0.0)
                FieldOfView = number;
            if (argc > 1 && argv[1].Convert2Number(number)) {
                if (number != 0.0)
                    FocalLength = number;
                double y;
                double x;
                if (argc > 2 && argv[2].Convert2Number(x) && argv[3].Convert2Number(y)) {
                    const double centerX = x;
                    if (!NumberUtil::IsNaN(centerX) && !NumberUtil::IsNaN(y)) {
                        ProjectionCenterX = static_cast<float>(centerX);
                        ProjectionCenterY = static_cast<float>(y);
                    }
                }
            }
        }
    }
}
}}}}}
}   // namespace f4m_1423c9270

// @f4 0x1423c9380
// Scaleform::GFx::AS3::Instances::fl_geom::Point::AS3Constructor   as3_obj_geom_point.cpp:149
namespace f4m_1423c9390 {
struct Slot_1423c9390 {
    uint8_t unk00[0x20];
};

struct Owner_1423c9390 {
    uint8_t unk00[0x40];
    uint64_t value40;
    uint64_t value48;
};

uint8_t* AS3_Value_Convert2Number(Slot_1423c9390* slot, uint32_t* scratch, uint64_t* value);

void fl_geom_Point_AS3Constructor(Owner_1423c9390* owner, uint32_t count, Slot_1423c9390* slots)
{
    uint32_t scratch;
    if (count == 0)
        return;
    if (!*AS3_Value_Convert2Number(&slots[0], &scratch, &owner->value40) || count <= 1)
        return;
    AS3_Value_Convert2Number(&slots[1], &scratch, &owner->value48);
}
}   // namespace f4m_1423c9390

// @f4 0x1423c93e0
// Scaleform::GFx::AS3::Instances::fl_geom::Rectangle::AS3Constructor   as3_obj_geom_rectangle.cpp:502
namespace f4m_1423c93f0 {
struct Slot_1423c93f0 {
    uint8_t unk00[0x20];
};

struct Owner_1423c93f0 {
    uint8_t unk00[0x40];
    uint64_t value40;
    uint64_t value48;
    uint64_t value50;
    uint64_t value58;
};

uint8_t* AS3_Value_Convert2Number(Slot_1423c93f0* slot, uint32_t* scratch, uint64_t* value);

void fl_geom_Rectangle_AS3Constructor(Owner_1423c93f0* owner, uint32_t count, Slot_1423c93f0* slots)
{
    uint32_t scratch;
    if (count == 0)
        return;
    if (!*AS3_Value_Convert2Number(&slots[0], &scratch, &owner->value50) || count <= 1)
        return;
    if (!*AS3_Value_Convert2Number(&slots[1], &scratch, &owner->value58) || count <= 2)
        return;
    if (!*AS3_Value_Convert2Number(&slots[2], &scratch, &owner->value48) || count <= 3)
        return;
    AS3_Value_Convert2Number(&slots[3], &scratch, &owner->value40);
}
}   // namespace f4m_1423c93f0

// @f4 0x1423c9480
// Scaleform::GFx::AS3::Instances::fl_geom::Transform::AS3Constructor   as3_obj_geom_transform.cpp:472
namespace f4m_1423c9490 {
// Does nothing (an empty override or callback).
void fl_geom_Transform_AS3Constructor()
{
}
}   // namespace f4m_1423c9490

// @f4 0x1423c9490
// Scaleform::GFx::AS3::Instances::fl_geom::Vector3D::AS3Constructor   as3_obj_geom_vector3d.cpp:364
namespace f4m_1423c94a0 {
struct Slot_1423c94a0 {
    uint8_t unk00[0x20];
};

struct Owner_1423c94a0 {
    uint8_t unk00[0x40];
    uint64_t value40;
    uint64_t value48;
    uint64_t value50;
    uint64_t value58;
};

uint8_t* AS3_Value_Convert2Number(Slot_1423c94a0* slot, uint32_t* scratch, uint64_t* value);

void fl_geom_Vector3D_AS3Constructor(Owner_1423c94a0* owner, uint32_t count, Slot_1423c94a0* slots)
{
    uint32_t scratch;
    if (count == 0)
        return;
    if (!*AS3_Value_Convert2Number(&slots[0], &scratch, &owner->value40) || count <= 1)
        return;
    if (!*AS3_Value_Convert2Number(&slots[1], &scratch, &owner->value48) || count <= 2)
        return;
    if (!*AS3_Value_Convert2Number(&slots[2], &scratch, &owner->value50) || count <= 3)
        return;
    AS3_Value_Convert2Number(&slots[3], &scratch, &owner->value58);
}
}   // namespace f4m_1423c94a0

// @f4 0x1423c95c0
// Scaleform::Render::Matrix4x4<double>::Append   render_matrix4x4.h:252
namespace f4m_1423c95d0 {
// 0x80-byte value: sixteen named qwords keep the copy unrolled.
struct Src141 {
    uint64_t a;             // +0x00
    uint64_t b;             // +0x08
    uint64_t c;             // +0x10
    uint64_t d;             // +0x18
    uint64_t e;             // +0x20
    uint64_t f;             // +0x28
    uint64_t g;             // +0x30
    uint64_t h;             // +0x38
    uint64_t i;             // +0x40
    uint64_t j;             // +0x48
    uint64_t k;             // +0x50
    uint64_t l;             // +0x58
    uint64_t m;             // +0x60
    uint64_t n;             // +0x68
    uint64_t o;             // +0x70
    uint64_t p;             // +0x78
};

extern void Render_Matrix4x4_MultiplyMatrix_NonOpt(void*, void*, void*);

void Render_Matrix4x4_Append(Src141* src, void* p2)
{
    Src141 local;
    local.a = src->a;
    local.b = src->b;
    local.c = src->c;
    local.d = src->d;
    local.e = src->e;
    local.f = src->f;
    local.g = src->g;
    local.h = src->h;
    local.i = src->i;
    local.j = src->j;
    local.k = src->k;
    local.l = src->l;
    local.m = src->m;
    local.n = src->n;
    local.o = src->o;
    local.p = src->p;
    Render_Matrix4x4_MultiplyMatrix_NonOpt(src, p2, &local);
}
}   // namespace f4m_1423c95d0

// @f4 0x1423c9660
// Scaleform::Render::Matrix2x4<double>::AppendRotation   render_matrix2x4.h:689
namespace f4m_1423c9670 {
namespace Scaleform
{
namespace Render
{

template<typename T>
class Matrix2x4
{
public:
    Matrix2x4() {}

    Matrix2x4(const Matrix2x4& m)
    {
        M[0][0] = m.M[0][0];
        M[0][1] = m.M[0][1];
        M[0][2] = m.M[0][2];
        M[0][3] = m.M[0][3];
        M[1][0] = m.M[1][0];
        M[1][1] = m.M[1][1];
        M[1][2] = m.M[1][2];
        M[1][3] = m.M[1][3];
    }

    Matrix2x4(T sx, T shx, T tx, T shy, T sy, T ty)
    {
        M[0][0] = sx;
        M[0][1] = shx;
        M[0][2] = 0;
        M[0][3] = tx;
        M[1][0] = shy;
        M[1][1] = sy;
        M[1][2] = 0;
        M[1][3] = ty;
    }

    static Matrix2x4 Scaling(T sx, T sy) { return Matrix2x4(sx, 0, 0, 0, sy, 0); }

    // Multiplies m in before this matrix (this = this * m).
    Matrix2x4& Prepend(const Matrix2x4& m)
    {
        Matrix2x4 t(*this);
        M[0][0] = t.M[0][0] * m.M[0][0] + t.M[0][1] * m.M[1][0];
        M[1][0] = t.M[1][0] * m.M[0][0] + t.M[1][1] * m.M[1][0];
        M[0][1] = t.M[0][0] * m.M[0][1] + t.M[0][1] * m.M[1][1];
        M[1][1] = t.M[1][0] * m.M[0][1] + t.M[1][1] * m.M[1][1];
        M[1][2] = 0;
        M[0][2] = 0;
        M[0][3] = t.M[0][0] * m.M[0][3] + t.M[0][1] * m.M[1][3] + t.M[0][3];
        M[1][3] = t.M[1][0] * m.M[0][3] + t.M[1][1] * m.M[1][3] + t.M[1][3];
        return *this;
    }

    Matrix2x4& PrependScaling(T sx, T sy)
    {
        return Prepend(Scaling(sx, sy));
    }

    void SetIdentity()
    {
        M[0][0] = 1;
        M[0][1] = 0;
        M[0][2] = 0;
        M[0][3] = 0;
        M[1][0] = 0;
        M[1][1] = 1;
        M[1][2] = 0;
        M[1][3] = 0;
    }

    void SetInverse(const Matrix2x4& m);

    void Invert()
    {
        Matrix2x4 m(*this);
        SetInverse(m);
    }

    Matrix2x4 GetInverse() const
    {
        Matrix2x4 m(*this);
        m.Invert();
        return m;
    }

    static Matrix2x4 Rotation(T angle)
    {
        T cosAngle = cos(angle);
        T sinAngle = sin(angle);
        return Matrix2x4(cosAngle, -sinAngle, 0, sinAngle, cosAngle, 0);
    }

    // Applies m after this matrix (this = m * this).
    Matrix2x4& Append(const Matrix2x4& m)
    {
        Matrix2x4 t(*this);
        M[0][0] = m.M[0][0] * t.M[0][0] + m.M[0][1] * t.M[1][0];
        M[1][0] = m.M[1][0] * t.M[0][0] + m.M[1][1] * t.M[1][0];
        M[0][1] = m.M[0][0] * t.M[0][1] + m.M[0][1] * t.M[1][1];
        M[1][1] = m.M[1][0] * t.M[0][1] + m.M[1][1] * t.M[1][1];
        M[0][2] = 0;
        M[1][2] = 0;
        M[0][3] = m.M[0][0] * t.M[0][3] + m.M[0][1] * t.M[1][3] + m.M[0][3];
        M[1][3] = m.M[1][0] * t.M[0][3] + m.M[1][1] * t.M[1][3] + m.M[1][3];
        return *this;
    }

    // Rotates by angle radians after this matrix.
    // src: PC_PDB_2019 0x1423c9670
    Matrix2x4& AppendRotation(T angle)
    {
        return Append(Rotation(angle));
    }

    T M[2][4];
};

template Matrix2x4<double>& Matrix2x4<double>::AppendRotation(double angle);

}
}
}   // namespace f4m_1423c9670

// @f4 0x1423c98f0
// Scaleform::GFx::AS3::Instances::fl_geom::PerspectiveProjection::CalculateFOV   as3_obj_geom_perspectiveprojection.cpp:193
namespace f4m_1423c9900 {
// The arc tangent.  src: reasoned name
extern "C" double atan(double aValue);

// The measured object.  src: reasoned name
struct Self
{
    char pad000[0x48];
    double m_d48;  // 0x48
};

// Reports the angle in degrees from the ratio.
// src: reasoned name
double fl_geom_PerspectiveProjection_CalculateFOV(Self* self, float a2)
{
    return atan((double)a2 / (self->m_d48 * 2.0)) * 114.59155902616465;
}
}   // namespace f4m_1423c9900

// @f4 0x1423c9920
// Scaleform::GFx::AS3::Instances::fl_geom::PerspectiveProjection::CalculateFocalLength   as3_obj_geom_perspectiveprojection.cpp:188
namespace f4m_1423c9930 {
double tan_f(double radians);

struct Projection
{
    uint8_t projectionState[0x50];
    double fieldOfViewDegrees;

    double fl_geom_PerspectiveProjection_CalculateFocalLength(float viewportHeight) const;
};

double Projection::fl_geom_PerspectiveProjection_CalculateFocalLength(float viewportHeight) const
{
    const double halfHeight = viewportHeight * 0.5f;
    const double halfAngle = fieldOfViewDegrees * 0.5;
    const double angleRadians = halfAngle * 3.141592653589793 / 180.0;
    return halfHeight / tan_f(angleRadians);
}
}   // namespace f4m_1423c9930

// @f4 0x1423c9a50
// Scaleform::GFx::AS3::ClassTraits::fl_geom::ColorTransform::GetCxformFromColorTransform   as3_obj_geom_colortransform.cpp:279
namespace f4m_1423c9a60 {
extern "C" void Render_Cxform_ctor(void* self);
extern "C" void Render_Cxform_Normalize(void* self);

struct Cls_1423c9a60 {
    float unk00;
    float unk04;
    float unk08;
    float unk0c;
    float unk10;
    float unk14;
    float unk18;
    float unk1c;
};

struct Src_1423c9a60 {
    uint8_t unk00[0x40];
    double unk40;
    double unk48;
    double unk50;
    double unk58;
    double unk60;
    double unk68;
    double unk70;
    double unk78;
};

extern "C" Cls_1423c9a60* fl_geom_ColorTransform_GetCxformFromColorTransform(Cls_1423c9a60* self, Src_1423c9a60* src)
{
    Render_Cxform_ctor(self);
    if (src != nullptr) {
        self->unk00 = static_cast<float>(src->unk70);
        self->unk04 = static_cast<float>(src->unk60);
        self->unk08 = static_cast<float>(src->unk50);
        self->unk0c = static_cast<float>(src->unk40);
        self->unk10 = static_cast<float>(src->unk78);
        self->unk14 = static_cast<float>(src->unk68);
        self->unk18 = static_cast<float>(src->unk58);
        self->unk1c = static_cast<float>(src->unk48);
        Render_Cxform_Normalize(self);
    }
    return self;
}
}   // namespace f4m_1423c9a60

// @f4 0x1423c9af0
// Scaleform::Render::Matrix4x4<double>::GetDeterminant   render_matrix4x4.h:1314
namespace f4m_1423c9b00 {
namespace Scaleform
{
namespace Render
{

template<typename T>
class Matrix4x4
{
public:
    // Determinant, by expansion along the first row.
    // src: PC_PDB_2019 0x1423c9b00
    T GetDeterminant() const
    {
        return M[0][0] * GetMinor(*this, 1, 2, 3, 1, 2, 3) -
               M[0][1] * GetMinor(*this, 1, 2, 3, 0, 2, 3) +
               M[0][2] * GetMinor(*this, 1, 2, 3, 0, 1, 3) -
               M[0][3] * GetMinor(*this, 1, 2, 3, 0, 1, 2);
    }

    T M[4][4];

private:
    // Determinant of the 3x3 submatrix of m on rows r0..r2 and columns c0..c2.
    T GetMinor(const Matrix4x4& m, size_t r0, size_t r1, size_t r2, size_t c0, size_t c1, size_t c2) const
    {
        return m.M[r0][c0] * (m.M[r1][c1] * m.M[r2][c2] - m.M[r2][c1] * m.M[r1][c2]) -
               m.M[r0][c1] * (m.M[r1][c0] * m.M[r2][c2] - m.M[r2][c0] * m.M[r1][c2]) +
               m.M[r0][c2] * (m.M[r1][c0] * m.M[r2][c1] - m.M[r2][c0] * m.M[r1][c1]);
    }
};

template double Matrix4x4<double>::GetDeterminant() const;

}
}
}   // namespace f4m_1423c9b00

// @f4 0x1423c9ce0
// Scaleform::Render::Matrix4x4<double>::GetInverse   render_matrix4x4.h:1325
namespace f4m_1423c9cf0 {
// src: PC_PDB_2019 0x1423c9cf0 (function name)
// src: PDB 1.10.155 (class, member, method, parameter and local names, layouts, template arguments)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (member)
        template <class Element>
        class Matrix4x4Data
        {
        public:
            Element M[4][4];
        };

        // src: PDB 1.10.155 (base, constructors and their parameters, assignment, Set, SetIdentity, Clear,
        // Tx / Ty / Tz, GetInverse)
        template <class Element>
        class Matrix4x4 : public Matrix4x4Data<Element>
        {
        public:
            Matrix4x4() { SetIdentity(); }
            Matrix4x4(const Matrix4x4& mat) { *this = mat; }
            Matrix4x4(Element v1, Element v2, Element v3, Element v4, Element v5, Element v6, Element v7, Element v8,
                      Element v9, Element v10, Element v11, Element v12, Element v13, Element v14, Element v15,
                      Element v16)
            {
                this->M[0][0] = v1;
                this->M[0][1] = v2;
                this->M[0][2] = v3;
                this->M[0][3] = v4;
                this->M[1][0] = v5;
                this->M[1][1] = v6;
                this->M[1][2] = v7;
                this->M[1][3] = v8;
                this->M[2][0] = v9;
                this->M[2][1] = v10;
                this->M[2][2] = v11;
                this->M[2][3] = v12;
                this->M[3][0] = v13;
                this->M[3][1] = v14;
                this->M[3][2] = v15;
                this->M[3][3] = v16;
            }

            const Matrix4x4& operator=(const Matrix4x4& mat)
            {
                Set(mat);
                return *this;
            }

            void Set(const Element* pVals, int count) { memcpy(this->M, pVals, count * sizeof(Element)); }
            void Set(const Matrix4x4& mat) { Set(&mat.M[0][0], 16); }
            void Clear() { memset(this->M, 0, sizeof(this->M)); }

            void SetIdentity()
            {
                Clear();
                this->M[0][0] = 1;
                this->M[1][1] = 1;
                this->M[2][2] = 1;
                this->M[3][3] = 1;
            }

            Element& Tx() { return this->M[0][3]; }
            Element& Ty() { return this->M[1][3]; }
            Element& Tz() { return this->M[2][3]; }
            const Element& Tx() const { return this->M[0][3]; }
            const Element& Ty() const { return this->M[1][3]; }
            const Element& Tz() const { return this->M[2][3]; }

            Matrix4x4 GetInverse() const;
        };

        // The inverse by cofactors: the 2x2 determinants of the lower rows give the first column's cofactors and
        // the determinant; those of other row pairs give the rest. A matrix that cannot be inverted gives the
        // identity with the translation negated.
        template <>
        Matrix4x4<double> Matrix4x4<double>::GetInverse() const
        {
            double a00 = M[0][0], a01 = M[0][1], a02 = M[0][2], a03 = M[0][3];
            double a10 = M[1][0], a11 = M[1][1], a12 = M[1][2], a13 = M[1][3];
            double a20 = M[2][0], a21 = M[2][1], a22 = M[2][2], a23 = M[2][3];
            double a30 = M[3][0], a31 = M[3][1], a32 = M[3][2], a33 = M[3][3];

            double pair0 = a20 * a31 - a21 * a30;
            double pair1 = a20 * a32 - a22 * a30;
            double pair2 = a20 * a33 - a23 * a30;
            double pair3 = a21 * a32 - a22 * a31;
            double pair4 = a21 * a33 - a23 * a31;
            double pair5 = a22 * a33 - a23 * a32;

            double c00 = +(pair5 * a11 - pair4 * a12 + pair3 * a13);
            double c10 = -(pair5 * a10 - pair2 * a12 + pair1 * a13);
            double c20 = +(pair4 * a10 - pair2 * a11 + pair0 * a13);
            double c30 = -(pair3 * a10 - pair1 * a11 + pair0 * a12);

            double determinant = (c00 * a00 + c10 * a01 + c20 * a02 + c30 * a03);
            if (determinant == 0)
            {
                Matrix4x4<double> tmp;
                tmp.Tx() = -Tx();
                tmp.Ty() = -Ty();
                tmp.Tz() = -Tz();
                return tmp;
            }
            double scale = 1 / determinant;

            double r00 = c00 * scale;
            double r10 = c10 * scale;
            double r20 = c20 * scale;
            double r30 = c30 * scale;

            double r01 = -(pair5 * a01 - pair4 * a02 + pair3 * a03) * scale;
            double r11 = +(pair5 * a00 - pair2 * a02 + pair1 * a03) * scale;
            double r21 = -(pair4 * a00 - pair2 * a01 + pair0 * a03) * scale;
            double r31 = +(pair3 * a00 - pair1 * a01 + pair0 * a02) * scale;

            pair0 = a10 * a31 - a11 * a30;
            pair1 = a10 * a32 - a12 * a30;
            pair2 = a10 * a33 - a13 * a30;
            pair3 = a11 * a32 - a12 * a31;
            pair4 = a11 * a33 - a13 * a31;
            pair5 = a12 * a33 - a13 * a32;

            double r02 = +(pair5 * a01 - pair4 * a02 + pair3 * a03) * scale;
            double r12 = -(pair5 * a00 - pair2 * a02 + pair1 * a03) * scale;
            double r22 = +(pair4 * a00 - pair2 * a01 + pair0 * a03) * scale;
            double r32 = -(pair3 * a00 - pair1 * a01 + pair0 * a02) * scale;

            pair0 = a21 * a10 - a20 * a11;
            pair1 = a22 * a10 - a20 * a12;
            pair2 = a23 * a10 - a20 * a13;
            pair3 = a22 * a11 - a21 * a12;
            pair4 = a23 * a11 - a21 * a13;
            pair5 = a23 * a12 - a22 * a13;

            double r03 = -(pair5 * a01 - pair4 * a02 + pair3 * a03) * scale;
            double r13 = +(pair5 * a00 - pair2 * a02 + pair1 * a03) * scale;
            double r23 = -(pair4 * a00 - pair2 * a01 + pair0 * a03) * scale;
            double r33 = +(pair3 * a00 - pair1 * a01 + pair0 * a02) * scale;

            return Matrix4x4<double>(r00, r01, r02, r03, r10, r11, r12, r13, r20, r21, r22, r23, r30, r31, r32, r33);
        }
    }
}
}   // namespace f4m_1423c9cf0

// @f4 0x1423ca3e0
// Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D::GetMatrix3DF   as3_obj_geom_matrix3d.cpp:555
namespace f4m_1423ca3f0 {
// src: PC_PDB_2019 0x1423ca3f0

namespace Scaleform {
namespace Render {

template <class T>
class Matrix4x4Data {
public:
    T M[4][4];
};

template <class T>
class Matrix4x4 : public Matrix4x4Data<T> {
public:
    Matrix4x4() {
        SetIdentity();
    }
    void SetIdentity() {
        memset(this->M, 0, sizeof(this->M));
        this->M[0][0] = 1;
        this->M[1][1] = 1;
        this->M[2][2] = 1;
        this->M[3][3] = 1;
    }
    const T* Data() const { return &this->M[0][0]; }
    T* Data() { return &this->M[0][0]; }
};

} // namespace Render

namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {
class Object {
public:
    char pad[64];
};
}
namespace fl_geom {

class Matrix3D : public fl::Object {
public:
    Scaleform::Render::Matrix4x4<double> mat4;
    void* pDispObj;

    Scaleform::Render::Matrix4x4<float> GetMatrix3DF() const;
};

Scaleform::Render::Matrix4x4<float> Matrix3D::GetMatrix3DF() const {
    Scaleform::Render::Matrix4x4<float> result;
    for (int i = 0; i < 16; ++i) result.Data()[i] = (float)mat4.Data()[i];
    return result;
}

}
}
}
}
}
}   // namespace f4m_1423ca3f0

// @f4 0x1423ca4c0
// Scaleform::GFx::AS3::Instances::fl_geom::Matrix::GetMatrix   as3_obj_geom_matrix.cpp:301
namespace f4m_1423ca4d0 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned __int64 u38;
};

struct Object
{
	char pad00[0x40];
	unsigned __int64 u40;
	unsigned __int64 u48;
	unsigned __int64 u50;
	unsigned __int64 u58;
	unsigned __int64 u60;
	unsigned __int64 u68;
};



Arg1* fl_geom_Matrix_GetMatrix(Object* apThis, Arg1* apArg1)
{
	apArg1->u10 = 0;
	apArg1->u30 = 0;
	apArg1->u0 = apThis->u40;
	apArg1->u20 = apThis->u48;
	apArg1->u8 = apThis->u50;
	apArg1->u28 = apThis->u58;
	apArg1->u18 = apThis->u60;
	apArg1->u38 = apThis->u68;
	return apArg1;
}
}   // namespace f4m_1423ca4d0

// @f4 0x1423ca500
// Scaleform::GFx::AS3::Instances::fl_geom::Matrix::GetMatrixF   as3_obj_geom_matrix.cpp:315
namespace f4m_1423ca510 {
struct Matrix2F
{
	float M[2][4];
};

class DoubleTransform
{
public:
	Matrix2F fl_geom_Matrix_GetMatrixF() const;

	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
	uint64_t unk38;  // 38
	double   a;      // 40
	double   b;      // 48
	double   c;      // 50
	double   d;      // 58
	double   tx;     // 60
	double   ty;     // 68
};

Matrix2F DoubleTransform::fl_geom_Matrix_GetMatrixF() const
{
	Matrix2F result;
	result.M[0][2] = 0.0f;
	result.M[1][2] = 0.0f;
	result.M[0][0] = (float)a;
	result.M[1][0] = (float)b;
	result.M[0][1] = (float)c;
	result.M[1][1] = (float)d;
	result.M[0][3] = (float)tx;
	result.M[1][3] = (float)ty;
	return result;
}
}   // namespace f4m_1423ca510

// @f4 0x1423ca560
// Scaleform::Render::Matrix4x4<double>::GetMinor   render_matrix4x4.h:1278
namespace f4m_1423ca570 {
namespace Scaleform
{
namespace Render
{

template<typename T>
class Matrix4x4
{
public:
    T M[4][4];

private:
    // Determinant of the 3x3 submatrix of m on rows r0..r2 and columns c0..c2.
    // src: PC_PDB_2019 0x1423ca570
    T GetMinor(const Matrix4x4& m, size_t r0, size_t r1, size_t r2, size_t c0, size_t c1, size_t c2) const
    {
        return m.M[r0][c0] * (m.M[r1][c1] * m.M[r2][c2] - m.M[r2][c1] * m.M[r1][c2]) -
               m.M[r0][c1] * (m.M[r1][c0] * m.M[r2][c2] - m.M[r2][c0] * m.M[r1][c2]) +
               m.M[r0][c2] * (m.M[r1][c0] * m.M[r2][c1] - m.M[r2][c0] * m.M[r1][c1]);
    }
};

template double Matrix4x4<double>::GetMinor(const Matrix4x4<double>& m, size_t r0, size_t r1, size_t r2, size_t c0, size_t c1, size_t c2) const;

}
}
}   // namespace f4m_1423ca570

// @f4 0x1423ca7a0
// Scaleform::Render::Matrix2x4<double>::Invert   render_matrix2x4.h:513
namespace f4m_1423ca7b0 {
struct Matrix8 {
    double a, b, c, d, e, f, g, h;
    Matrix8(const Matrix8& o) : a(o.a), b(o.b), c(o.c), d(o.d), e(o.e), f(o.f), g(o.g), h(o.h) {}
};

struct Holder {
    Matrix8 data;
};

Holder* Render_Matrix2x4_SetInverse(Holder* self, Matrix8 value);

Holder* Render_Matrix2x4_Invert(Holder* self) {
    Render_Matrix2x4_SetInverse(self, self->data);
    return self;
}
}   // namespace f4m_1423ca7b0

// @f4 0x1423ca810
// Scaleform::Render::Matrix4x4<double>::Invert   render_matrix4x4.h:338
namespace f4m_1423ca820 {
// Reasoned: a 128-byte value (copied as a whole).
struct FUN_1423ca820_Value
{
    uint64_t data[16];
};

struct FUN_1423ca820_Object
{
    FUN_1423ca820_Value Render_Matrix4x4_GetInverse(); // computes the value from the current state
    void                Render_Matrix4x4_Invert();

    FUN_1423ca820_Value value; // 0x00
};

// Replaces the object with the value it computes.
void FUN_1423ca820_Object::Render_Matrix4x4_Invert()
{
    value = Render_Matrix4x4_GetInverse();
}
}   // namespace f4m_1423ca820

// @f4 0x1423ca8e0
// Scaleform::GFx::AS3::InstanceTraits::fl_geom::ColorTransform::MakeInstance   as3_obj_geom_colortransform.h:160
namespace f4m_1423ca8f0 {
extern "C" void* AS3_Traits_Alloc(void* arg);
extern "C" void fl_Object_ctor_3(void* self, void* arg);
extern "C" void* DAT_142f0ac20;

struct Cls_1423ca8f0 {
    uint8_t unk00[0x40];
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
};

extern "C" void** fl_geom_ColorTransform_MakeInstance(void** out, void* arg)
{
    void* rbx = AS3_Traits_Alloc(arg);
    if (rbx != nullptr) {
        fl_Object_ctor_3(rbx, arg);
        void* vtbl = &DAT_142f0ac20;
        *out = rbx;
        *reinterpret_cast<void**>(rbx) = vtbl;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        Cls_1423ca8f0* obj = static_cast<Cls_1423ca8f0*>(rbx);
        obj->unk70 = 0x3ff0000000000000ULL;
        obj->unk60 = 0x3ff0000000000000ULL;
        obj->unk50 = 0x3ff0000000000000ULL;
        obj->unk40 = 0x3ff0000000000000ULL;
        obj->unk78 = 0;
        obj->unk68 = 0;
        obj->unk58 = 0;
        obj->unk48 = 0;
        return out;
    }
    *out = rbx;
    return out;
}
}   // namespace f4m_1423ca8f0

// @f4 0x1423ca980
// Scaleform::GFx::AS3::InstanceTraits::fl_geom::Matrix3D::MakeInstance   as3_obj_geom_matrix3d.h:300
namespace f4m_1423ca990 {
struct MovieContext;
struct TransformState;

void* AS3_Traits_Alloc(MovieContext* context);
TransformState* fl_geom_Matrix3D_ctor_3(void* storage, MovieContext* context);

TransformState** fl_geom_Matrix3D_MakeInstance(TransformState** result, MovieContext* context)
{
    void* storage = AS3_Traits_Alloc(context);
    *result = storage ? fl_geom_Matrix3D_ctor_3(storage, context) : 0;
    return result;
}
}   // namespace f4m_1423ca990

// @f4 0x1423ca9d0
// Scaleform::GFx::AS3::InstanceTraits::fl_geom::Matrix::MakeInstance   as3_obj_geom_matrix.h:217
namespace f4m_1423ca9e0 {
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

extern void* DAT_142f0b210;
TargetObj* AS3_Traits_Alloc(void* arg);
void fl_Object_ctor_3(TargetObj* obj, void* arg);

OutHolder fl_geom_Matrix_MakeInstance(void* arg) {
    TargetObj* obj = AS3_Traits_Alloc(arg);
    if (obj) {
        fl_Object_ctor_3(obj, arg);
        obj->vtable = &DAT_142f0b210;
        obj->unk_40 = 0;
        obj->unk_48 = 0;
        obj->unk_50 = 0;
        obj->unk_58 = 0;
        obj->unk_60 = 0;
        obj->unk_68 = 0;
    }
    return OutHolder(obj);
}
}   // namespace f4m_1423ca9e0

// @f4 0x1423caa50
// Scaleform::GFx::AS3::InstanceTraits::fl_geom::PerspectiveProjection::MakeInstance   as3_obj_geom_perspectiveprojection.h:192
namespace f4m_1423caa60 {
uint64_t AS3_Traits_Alloc(uint64_t);
uint64_t fl_Object_ctor_3(uint64_t, uint64_t);
double tan_f(double);

extern unsigned char DAT_142f0b5f0[];
extern double DAT_142f0ba98;
extern double DAT_142f0baa8;

uint64_t fl_geom_PerspectiveProjection_MakeInstance(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = AS3_Traits_Alloc(arg2);
    if (!(callResult1 == 0)) {
        fl_Object_ctor_3(callResult1, arg2);
        *reinterpret_cast<uint64_t*>(callResult1 + 0x58) = 0;
        const double value4 = DAT_142f0ba98;
        *reinterpret_cast<uint64_t*>(callResult1) = reinterpret_cast<uintptr_t>(DAT_142f0b5f0);
        *reinterpret_cast<uint32_t*>(callResult1 + 0x40) = 0x437a0000;
        *reinterpret_cast<uint64_t*>(callResult1 + 0x50) = 0x404b800000000000ULL;
        *reinterpret_cast<uint32_t*>(callResult1 + 0x44) = 0x437a0000;
        const double callResult3 = tan_f(value4);
        const double value10 = DAT_142f0baa8;
        *reinterpret_cast<uint64_t*>(arg1) = callResult1;
        *reinterpret_cast<double*>(callResult1 + 0x48) = (value10 / callResult3);
        return arg1;
    }
    *reinterpret_cast<uint64_t*>(arg1) = 0;
    return arg1;
}
}   // namespace f4m_1423caa60

// @f4 0x1423cab00
// Scaleform::GFx::AS3::InstanceTraits::fl_geom::Point::MakeInstance   as3_obj_geom_point.h:193
namespace f4m_1423cab10 {
extern "C" const void* const DAT_142f0b390[];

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
}

namespace Instances
{
namespace fl
{
class Object
{
public:
protected:
    __declspec(nothrow) explicit Object(InstanceTraits::Traits& traits);

    const void* const* vtable;

private:
    char objectState[0x38];
};
}
namespace fl_geom
{
class Point : public fl::Object
{
public:
    explicit Point(InstanceTraits::Traits& traits) : fl::Object(traits)
    {
        vtable = DAT_142f0b390;
        x = 0.0;
        y = 0.0;
    }

private:
    double x;
    double y;
};
}
}

namespace InstanceTraits
{
namespace fl_geom
{
class Point : public fl::Object
{
public:
    static Pickable<Instances::fl_geom::Point> MakeInstance(Point& t);
};

// src: PC_PDB_2019 0x1423cab10
Pickable<Instances::fl_geom::Point> Point::MakeInstance(Point& t)
{
    void* storage = t.Alloc();
    return Pickable<Instances::fl_geom::Point>(
        storage ? new (storage) Instances::fl_geom::Point(t) : 0);
}
}
}
}
}
}
}   // namespace f4m_1423cab10

// @f4 0x1423cab70
// Scaleform::GFx::AS3::InstanceTraits::fl_geom::Rectangle::MakeInstance   as3_obj_geom_rectangle.h:337
namespace f4m_1423cab80 {
namespace Scaleform {
template <class T>
class Pickable_3cab80
{
public:
    Pickable_3cab80(T* p) : pV(p) {}
    T* pV;
};

namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_geom {
class Rectangle;
}
}
namespace InstanceTraits {
namespace fl_geom {
class Rectangle
{
public:
    static Pickable_3cab80<Instances::fl_geom::Rectangle> MakeInstance(Rectangle& t);
    uint8_t pad0[0xf0];
};
}
}
}
}
}

void* AS3_Traits_Alloc(void* t);
void fl_Object_ctor_3(void* obj, void* t);

extern const uint8_t DAT_142f0b780[];

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace InstanceTraits {
namespace fl_geom {

// src: PC_PDB_2019 0x1423cab80
Pickable_3cab80<Instances::fl_geom::Rectangle> Rectangle::MakeInstance(Rectangle& t)
{
    Instances::fl_geom::Rectangle* instance = (Instances::fl_geom::Rectangle*)AS3_Traits_Alloc(&t);
    if (instance != 0)
    {
        fl_Object_ctor_3(instance, &t);
        *(const uint8_t**)instance = DAT_142f0b780;
        *(uint64_t*)((uint8_t*)instance + 0x40) = 0;
        *(uint64_t*)((uint8_t*)instance + 0x48) = 0;
        *(uint64_t*)((uint8_t*)instance + 0x50) = 0;
        *(uint64_t*)((uint8_t*)instance + 0x58) = 0;
    }
    return Pickable_3cab80<Instances::fl_geom::Rectangle>(instance);
}

}
}
}
}
}
}   // namespace f4m_1423cab80

// @f4 0x1423cabf0
// Scaleform::GFx::AS3::InstanceTraits::fl_geom::Transform::MakeInstance   as3_obj_geom_transform.h:196
namespace f4m_1423cac00 {
uint64_t AS3_Traits_Alloc(uint64_t);
uint64_t fl_Object_ctor_3(uint64_t, uint64_t);

extern unsigned char DAT_142f0b910[];

uint64_t fl_geom_Transform_MakeInstance(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = AS3_Traits_Alloc(arg2);
    if (!(callResult1 == 0)) {
        fl_Object_ctor_3(callResult1, arg2);
        *reinterpret_cast<uint64_t*>(callResult1 + 0x40) = 0;
        *reinterpret_cast<uint64_t*>(callResult1) = reinterpret_cast<uintptr_t>(DAT_142f0b910);
        *reinterpret_cast<uint64_t*>(arg1) = callResult1;
        return arg1;
    }
    *reinterpret_cast<uint64_t*>(arg1) = 0;
    return arg1;
}
}   // namespace f4m_1423cac00

// @f4 0x1423cac70
// Scaleform::GFx::AS3::InstanceTraits::fl_geom::Vector3D::MakeInstance   as3_obj_geom_vector3d.h:306
namespace f4m_1423cac80 {
extern "C" const void* const DAT_142f0ae30[];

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
}

namespace Instances
{
namespace fl
{
class Object
{
public:
protected:
    __declspec(nothrow) explicit Object(InstanceTraits::Traits& traits);

    const void* const* vtable;

private:
    char objectState[0x38];
};
}
namespace fl_geom
{
class Vector3D : public fl::Object
{
public:
    explicit Vector3D(InstanceTraits::Traits& traits) : fl::Object(traits)
    {
        vtable = DAT_142f0ae30;
        x = 0.0;
        y = 0.0;
        z = 0.0;
        w = 0.0;
    }

private:
    double x;
    double y;
    double z;
    double w;
};
}
}

namespace InstanceTraits
{
namespace fl_geom
{
class Vector3D : public fl::Object
{
public:
    static Pickable<Instances::fl_geom::Vector3D> MakeInstance(Vector3D& t);
};

// src: PC_PDB_2019 0x1423cac80
Pickable<Instances::fl_geom::Vector3D> Vector3D::MakeInstance(Vector3D& t)
{
    void* storage = t.Alloc();
    return Pickable<Instances::fl_geom::Vector3D>(
        storage ? new (storage) Instances::fl_geom::Vector3D(t) : 0);
}
}
}
}
}
}
}   // namespace f4m_1423cac80

// @f4 0x1423cacf0
// Scaleform::GFx::AS3::InstanceTraits::fl_geom::ColorTransform::MakeObject   as3_obj_geom_colortransform.cpp:243
namespace f4m_1423cad00 {
class ScriptHeap;
class TransformOwner;

// A scale and offset pair; the identity is scale 1, offset 0.
struct LinearMap {
    double scale;
    double offset;
};

struct ColorTransform {
    const void* const* vtable;
    uint8_t unk08[0x38];
    LinearMap red;
    LinearMap green;
    LinearMap blue;
    LinearMap alpha;
};

extern const void* const DAT_142f0ac20[];

ColorTransform* AS3_Traits_Alloc(ScriptHeap* heap);
void fl_Object_ctor_3(ColorTransform* transform, ScriptHeap* heap);
void AS3_Value_Pick(TransformOwner* owner, ColorTransform* transform);

// Constructs an identity colour transform in memory.
inline ColorTransform* InitIdentity(ColorTransform* transform, ScriptHeap* heap) {
    fl_Object_ctor_3(transform, heap);
    transform->vtable = DAT_142f0ac20;
    transform->alpha.scale = 1.0;
    transform->blue.scale = 1.0;
    transform->green.scale = 1.0;
    transform->red.scale = 1.0;
    transform->alpha.offset = 0.0;
    transform->blue.offset = 0.0;
    transform->green.offset = 0.0;
    transform->red.offset = 0.0;
    return transform;
}

// Creates an identity colour transform on heap and hands it to owner.
void fl_geom_ColorTransform_MakeObject(void* unused, TransformOwner* owner, ScriptHeap* heap) {
    ColorTransform* memory = AS3_Traits_Alloc(heap);
    ColorTransform* transform = memory ? InitIdentity(memory, heap) : 0;
    AS3_Value_Pick(owner, transform);
}
}   // namespace f4m_1423cad00

// @f4 0x1423cad80
// Scaleform::GFx::AS3::InstanceTraits::fl_geom::Matrix3D::MakeObject   as3_obj_geom_matrix3d.cpp:673
namespace f4m_1423cad90 {
void* AS3_Traits_Alloc(void* object);
void* fl_geom_Matrix3D_ctor_3(void* object, void* source);
void* AS3_Value_Pick(void* destination, void* value);

void* fl_geom_Matrix3D_MakeObject(void* object, void* destination, void* source)
{
    void* found = AS3_Traits_Alloc(source);
    if (found)
        found = fl_geom_Matrix3D_ctor_3(found, source);
    return AS3_Value_Pick(destination, found);
}
}   // namespace f4m_1423cad90

// @f4 0x1423cadc0
// Scaleform::GFx::AS3::InstanceTraits::fl_geom::Matrix::MakeObject   as3_obj_geom_matrix.cpp:437
namespace f4m_1423cadd0 {
extern unsigned char DAT_142f0b210[];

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

void* fl_geom_Matrix_MakeObject(void* output, void* source, void* context)
{
    CreatedObject* created = AS3_Traits_Alloc(context);
    if (created != NULL)
    {
        fl_Object_ctor_3(created, context);
        created->unknown000 = DAT_142f0b210;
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
}   // namespace f4m_1423cadd0

// @f4 0x1423cae40
// Scaleform::GFx::AS3::InstanceTraits::fl_geom::PerspectiveProjection::MakeObject   as3_obj_geom_perspectiveprojection.cpp:267
namespace f4m_1423cae50 {
extern "C" void* AS3_Traits_Alloc(void* self);
extern "C" void fl_Object_ctor_3(void* self, void* a);
extern "C" double tan_f(double x);
extern "C" void AS3_Value_Pick(void* self, void* a);
extern "C" double DAT_142f0ba98;
extern "C" double DAT_142f0baa8;
extern "C" float DAT_142f0b5f0[];

struct Cls_1423cae50 {
    void* unk00;
    uint8_t unk08[0x38];
    uint32_t unk40;
    uint32_t unk44;
    double unk48;
    uint64_t unk50;
    uint64_t unk58;
};

extern "C" void fl_geom_PerspectiveProjection_MakeObject(void* self, void* a, void* b)
{
    void* rbx = AS3_Traits_Alloc(b);
    if (rbx != nullptr) {
        fl_Object_ctor_3(rbx, b);
        Cls_1423cae50* obj = static_cast<Cls_1423cae50*>(rbx);
        obj->unk58 = 0;
        double xmm0 = DAT_142f0ba98;
        obj->unk00 = DAT_142f0b5f0;
        obj->unk40 = 0x437a0000U;
        obj->unk50 = 0x404b800000000000ULL;
        obj->unk44 = 0x437a0000U;
        double t = tan_f(xmm0);
        obj->unk48 = DAT_142f0baa8 / t;
    } else {
        rbx = nullptr;
    }
    AS3_Value_Pick(a, rbx);
}
}   // namespace f4m_1423cae50

// @f4 0x1423caee0
// Scaleform::GFx::AS3::InstanceTraits::fl_geom::Point::MakeObject   as3_obj_geom_point.cpp:212
namespace f4m_1423caef0 {
struct Result0;

struct Result0
{
	char* p0;
	char pad08[0x38];
	unsigned __int64 u40;
	unsigned __int64 u48;
};

extern char DAT_142f0b390[];
Result0* AS3_Traits_Alloc(unsigned __int64);
void fl_Object_ctor_3(Result0*, unsigned __int64);
void AS3_Value_Pick(unsigned __int64, Result0*);

void fl_geom_Point_MakeObject(void*, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	Result0* r0 = AS3_Traits_Alloc(auiArg2);
	Result0* v0;
	if (r0)
	{
	fl_Object_ctor_3(r0, auiArg2);
	r0->u40 = 0;
	r0->p0 = DAT_142f0b390;
	r0->u48 = 0;
	v0 = r0;
	}
	else
	{
	v0 = 0;
	}
	AS3_Value_Pick(auiArg1, v0);
}
}   // namespace f4m_1423caef0

// @f4 0x1423caf50
// Scaleform::GFx::AS3::InstanceTraits::fl_geom::Rectangle::MakeObject   as3_obj_geom_rectangle.cpp:622
namespace f4m_1423caf60 {
extern unsigned char DAT_142f0b780[];

struct CreatedObject
{
    void* unknown000;
    uint8_t unknown008[0x38];
    uint64_t unknown040;
    uint64_t unknown048;
    uint64_t unknown050;
    uint64_t unknown058;
};

CreatedObject* AS3_Traits_Alloc(void* source);
void fl_Object_ctor_3(CreatedObject* object, void* source);
void* AS3_Value_Pick(void* output, CreatedObject* object);

void* fl_geom_Rectangle_MakeObject(void* context, void* output, void* source)
{
    CreatedObject* created = AS3_Traits_Alloc(source);
    if (created != NULL)
    {
        fl_Object_ctor_3(created, source);
        created->unknown000 = &DAT_142f0b780;
        created->unknown040 = 0;
        created->unknown048 = 0;
        created->unknown050 = 0;
        created->unknown058 = 0;
    }
    else
    {
        created = NULL;
    }
    return AS3_Value_Pick(output, created);
}
}   // namespace f4m_1423caf60

// @f4 0x1423cafc0
// Scaleform::GFx::AS3::InstanceTraits::fl_geom::Transform::MakeObject   as3_obj_geom_transform.cpp:522
namespace f4m_1423cafd0 {
struct Result0;

struct Result0
{
	char* p0;
	char pad08[0x38];
	unsigned __int64 u40;
};

extern char DAT_142f0b910[];
Result0* AS3_Traits_Alloc(unsigned __int64);
void fl_Object_ctor_3(Result0*, unsigned __int64);
void AS3_Value_Pick(unsigned __int64, Result0*);

void fl_geom_Transform_MakeObject(void*, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	Result0* r0 = AS3_Traits_Alloc(auiArg2);
	Result0* v0;
	if (r0)
	{
	fl_Object_ctor_3(r0, auiArg2);
	r0->u40 = 0;
	r0->p0 = DAT_142f0b910;
	v0 = r0;
	}
	else
	{
	v0 = 0;
	}
	AS3_Value_Pick(auiArg1, v0);
}
}   // namespace f4m_1423cafd0

// @f4 0x1423cb020
// Scaleform::GFx::AS3::InstanceTraits::fl_geom::Vector3D::MakeObject   as3_obj_geom_vector3d.cpp:468
namespace f4m_1423cb030 {
extern unsigned char DAT_142f0ae30[];

struct CreatedObject
{
    void* unknown000;
    uint8_t unknown008[0x38];
    uint64_t unknown040;
    uint64_t unknown048;
    uint64_t unknown050;
    uint64_t unknown058;
};

CreatedObject* AS3_Traits_Alloc(void* source);
void fl_Object_ctor_3(CreatedObject* object, void* source);
void* AS3_Value_Pick(void* output, CreatedObject* object);

void* fl_geom_Vector3D_MakeObject(void* context, void* output, void* source)
{
    CreatedObject* created = AS3_Traits_Alloc(source);
    if (created != NULL)
    {
        fl_Object_ctor_3(created, source);
        created->unknown000 = &DAT_142f0ae30;
        created->unknown040 = 0;
        created->unknown048 = 0;
        created->unknown050 = 0;
        created->unknown058 = 0;
    }
    else
    {
        created = NULL;
    }
    return AS3_Value_Pick(output, created);
}
}   // namespace f4m_1423cb030

// @f4 0x1423cb0a0
// Scaleform::Render::Matrix4x4<double>::MultiplyMatrix_NonOpt   render_matrix4x4.h:695
namespace f4m_1423cb0b0 {
// src: PC_PDB_2019 0x1423cb0b0

namespace Scaleform {
namespace Render {

// src: PC_PDB_2019 0x1423cb0b0
template <typename T>
class Matrix4x4Data {
public:
    T M[4][4];
};

// src: PC_PDB_2019 0x1423cb0b0
template <typename T>
class Matrix4x4 : public Matrix4x4Data<T> {
public:
    void MultiplyMatrix_NonOpt(const Matrix4x4<T>& m1, const Matrix4x4<T>& m2);
};

// src: PC_PDB_2019 0x1423cb0b0
template <typename T>
void Matrix4x4<T>::MultiplyMatrix_NonOpt(const Matrix4x4<T>& m1, const Matrix4x4<T>& m2) {
    this->M[0][0] = m1.M[0][0] * m2.M[0][0] + m1.M[0][1] * m2.M[1][0] + m1.M[0][2] * m2.M[2][0] + m1.M[0][3] * m2.M[3][0];
    this->M[0][1] = m1.M[0][0] * m2.M[0][1] + m1.M[0][1] * m2.M[1][1] + m1.M[0][2] * m2.M[2][1] + m1.M[0][3] * m2.M[3][1];
    this->M[0][2] = m1.M[0][0] * m2.M[0][2] + m1.M[0][1] * m2.M[1][2] + m1.M[0][2] * m2.M[2][2] + m1.M[0][3] * m2.M[3][2];
    this->M[0][3] = m1.M[0][0] * m2.M[0][3] + m1.M[0][1] * m2.M[1][3] + m1.M[0][2] * m2.M[2][3] + m1.M[0][3] * m2.M[3][3];

    this->M[1][0] = m1.M[1][0] * m2.M[0][0] + m1.M[1][1] * m2.M[1][0] + m1.M[1][2] * m2.M[2][0] + m1.M[1][3] * m2.M[3][0];
    this->M[1][1] = m1.M[1][0] * m2.M[0][1] + m1.M[1][1] * m2.M[1][1] + m1.M[1][2] * m2.M[2][1] + m1.M[1][3] * m2.M[3][1];
    this->M[1][2] = m1.M[1][0] * m2.M[0][2] + m1.M[1][1] * m2.M[1][2] + m1.M[1][2] * m2.M[2][2] + m1.M[1][3] * m2.M[3][2];
    this->M[1][3] = m1.M[1][0] * m2.M[0][3] + m1.M[1][1] * m2.M[1][3] + m1.M[1][2] * m2.M[2][3] + m1.M[1][3] * m2.M[3][3];

    this->M[2][0] = m1.M[2][0] * m2.M[0][0] + m1.M[2][1] * m2.M[1][0] + m1.M[2][2] * m2.M[2][0] + m1.M[2][3] * m2.M[3][0];
    this->M[2][1] = m1.M[2][0] * m2.M[0][1] + m1.M[2][1] * m2.M[1][1] + m1.M[2][2] * m2.M[2][1] + m1.M[2][3] * m2.M[3][1];
    this->M[2][2] = m1.M[2][0] * m2.M[0][2] + m1.M[2][1] * m2.M[1][2] + m1.M[2][2] * m2.M[2][2] + m1.M[2][3] * m2.M[3][2];
    this->M[2][3] = m1.M[2][0] * m2.M[0][3] + m1.M[2][1] * m2.M[1][3] + m1.M[2][2] * m2.M[2][3] + m1.M[2][3] * m2.M[3][3];

    this->M[3][0] = m1.M[3][0] * m2.M[0][0] + m1.M[3][1] * m2.M[1][0] + m1.M[3][2] * m2.M[2][0] + m1.M[3][3] * m2.M[3][0];
    this->M[3][1] = m1.M[3][0] * m2.M[0][1] + m1.M[3][1] * m2.M[1][1] + m1.M[3][2] * m2.M[2][1] + m1.M[3][3] * m2.M[3][1];
    this->M[3][2] = m1.M[3][0] * m2.M[0][2] + m1.M[3][1] * m2.M[1][2] + m1.M[3][2] * m2.M[2][2] + m1.M[3][3] * m2.M[3][2];
    this->M[3][3] = m1.M[3][0] * m2.M[0][3] + m1.M[3][1] * m2.M[1][3] + m1.M[3][2] * m2.M[2][3] + m1.M[3][3] * m2.M[3][3];
}

template void Matrix4x4<double>::MultiplyMatrix_NonOpt(const Matrix4x4<double>& m1, const Matrix4x4<double>& m2);

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1423cb0b0

// @f4 0x1423cb470
// Scaleform::Render::Point3<double>::Normalize   render_point3.h:68
namespace f4m_1423cb480 {
double sqrt_f(double, double, double);

double Render_Point3_Normalize(uint64_t arg1)
{
    const double value111 = *reinterpret_cast<const double*>(arg1);
    const double value201 = *reinterpret_cast<const double*>(arg1 + 0x8);
    const double value371 = *reinterpret_cast<const double*>(arg1 + 0x10);
    const double callResult711 = sqrt_f((((value111 * value111) + (value201 * value201)) + (value371 * value371)), (value201 * value201), (value371 * value371));
    *reinterpret_cast<double*>(arg1) = (value111 / callResult711);
    *reinterpret_cast<double*>(arg1 + 0x8) = (value201 / callResult711);
    *reinterpret_cast<double*>(arg1 + 0x10) = (value371 / callResult711);
    return callResult711;
}
}   // namespace f4m_1423cb480

// @f4 0x1423cb4f0
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D>::Pick   as3_abc_type.h:223
namespace f4m_1423cb500 {
// AS3_SPtr_Pick
struct Obj_1423cb500 {
    char pad[0x20];
    uint32_t refs;
};

struct TaggedPtr_1423cb500 {
    uintptr_t value;
};

void AS3_RefCountBaseGC_ReleaseInternal(Obj_1423cb500* p);

TaggedPtr_1423cb500* AS3_SPtr_Pick(TaggedPtr_1423cb500* self, TaggedPtr_1423cb500 other)
{
    uintptr_t old = self->value;
    if (other.value == old)
        return self;
    if (old) {
        if (old & 1) {
            self->value = old - 1;
        }
        else {
        Obj_1423cb500* obj = (Obj_1423cb500*)old;
        uint32_t count = obj->refs;
        if (count & 0x3fffff) {
            obj->refs = count - 1;
            AS3_RefCountBaseGC_ReleaseInternal(obj);
        }
        }
    }
    self->value = other.value;
    return self;
}
}   // namespace f4m_1423cb500

// @f4 0x1423cb550
// Scaleform::Render::Matrix4x4<double>::Prepend   render_matrix4x4.h:234
namespace f4m_1423cb560 {
struct Object;
struct Localm88;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned __int64 u48;
	unsigned __int64 u50;
	unsigned __int64 u58;
	unsigned __int64 u60;
	unsigned __int64 u68;
	unsigned __int64 u70;
	unsigned __int64 u78;
};

struct Localm88
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned __int64 u48;
	unsigned __int64 u50;
	unsigned __int64 u58;
	unsigned __int64 u60;
	unsigned __int64 u68;
	unsigned __int64 u70;
	unsigned __int64 u78;
};

void Render_Matrix4x4_MultiplyMatrix_NonOpt(Object*, void*, unsigned __int64);

void Render_Matrix4x4_Prepend(Object* apThis, unsigned __int64 auiArg1)
{
	Localm88 kLocalm88;
	kLocalm88.u0 = apThis->u0;
	kLocalm88.u8 = apThis->u8;
	kLocalm88.u10 = apThis->u10;
	kLocalm88.u18 = apThis->u18;
	kLocalm88.u20 = apThis->u20;
	kLocalm88.u28 = apThis->u28;
	kLocalm88.u30 = apThis->u30;
	kLocalm88.u38 = apThis->u38;
	kLocalm88.u40 = apThis->u40;
	kLocalm88.u48 = apThis->u48;
	kLocalm88.u50 = apThis->u50;
	kLocalm88.u58 = apThis->u58;
	kLocalm88.u60 = apThis->u60;
	kLocalm88.u68 = apThis->u68;
	kLocalm88.u70 = apThis->u70;
	kLocalm88.u78 = apThis->u78;
	Render_Matrix4x4_MultiplyMatrix_NonOpt(apThis, &kLocalm88, auiArg1);
}
}   // namespace f4m_1423cb560

// @f4 0x1423cb6b0
// Scaleform::Render::Matrix2x4<double>::Rotation   render_matrix2x4.h:617
namespace f4m_1423cb6c0 {
// A 2x4 matrix of doubles.  src: reasoned name
struct Matrix
{
    double m[2][4];
};

// Builds the rotation matrix for the given angle.
extern "C" Matrix* Render_Matrix2x4_Rotation(Matrix* result, double angle)
{
    double c = cos(angle);
    double s = sin(angle);
    result->m[0][0] = c;
    result->m[0][1] = -s;
    result->m[0][2] = 0.0;
    result->m[0][3] = 0.0;
    result->m[1][0] = s;
    result->m[1][1] = c;
    result->m[1][2] = 0.0;
    result->m[1][3] = 0.0;
    return result;
}
}   // namespace f4m_1423cb6c0

// @f4 0x1423cb720
// Scaleform::Render::Matrix4x4<double>::Rotation   render_matrix4x4.h:955
namespace f4m_1423cb730 {
// src: PC_PDB_2019 0x1423cb730 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts, template arguments)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (members)
        template <class Element>
        class Point3
        {
        public:
            Element x;
            Element y;
            Element z;
        };

        // src: PDB 1.10.155 (member)
        template <class Element>
        class Matrix4x4Data
        {
        public:
            Element M[4][4];
        };

        // src: PDB 1.10.155 (base, constructors and their parameters, assignment, Set, SetIdentity, Clear,
        // MultiplyMatrix, MultiplyMatrix_NonOpt and its parameters, Translation, Rotation and its parameters)
        template <class Element>
        class Matrix4x4 : public Matrix4x4Data<Element>
        {
        public:
            Matrix4x4() { SetIdentity(); }
            Matrix4x4(const Matrix4x4& mat) { *this = mat; }
            Matrix4x4(const Matrix4x4& m1, const Matrix4x4& m2) { MultiplyMatrix(m1, m2); }

            const Matrix4x4& operator=(const Matrix4x4& mat)
            {
                Set(mat);
                return *this;
            }

            void Set(const Element* pVals, int count) { memcpy(this->M, pVals, count * sizeof(Element)); }
            void Set(const Matrix4x4& mat) { Set(&mat.M[0][0], 16); }
            void Clear() { memset(this->M, 0, sizeof(this->M)); }

            void SetIdentity()
            {
                Clear();
                this->M[0][0] = 1;
                this->M[1][1] = 1;
                this->M[2][2] = 1;
                this->M[3][3] = 1;
            }

            // MultiplyMatrix_NonOpt and the two-argument Rotation are defined here in the class; the game's code calls
            // their out-of-line copies (src: PC_PDB_2019 0x1423cb0b0, 0x1423cb890).
            void MultiplyMatrix(const Matrix4x4& m1, const Matrix4x4& m2) { MultiplyMatrix_NonOpt(m1, m2); }

            // this = m1 * m2
            void MultiplyMatrix_NonOpt(const Matrix4x4& m1, const Matrix4x4& m2)
            {
                this->M[0][0] = m1.M[0][0] * m2.M[0][0] + m1.M[0][1] * m2.M[1][0] + m1.M[0][2] * m2.M[2][0] + m1.M[0][3] * m2.M[3][0];
                this->M[0][1] = m1.M[0][0] * m2.M[0][1] + m1.M[0][1] * m2.M[1][1] + m1.M[0][2] * m2.M[2][1] + m1.M[0][3] * m2.M[3][1];
                this->M[0][2] = m1.M[0][0] * m2.M[0][2] + m1.M[0][1] * m2.M[1][2] + m1.M[0][2] * m2.M[2][2] + m1.M[0][3] * m2.M[3][2];
                this->M[0][3] = m1.M[0][0] * m2.M[0][3] + m1.M[0][1] * m2.M[1][3] + m1.M[0][2] * m2.M[2][3] + m1.M[0][3] * m2.M[3][3];

                this->M[1][0] = m1.M[1][0] * m2.M[0][0] + m1.M[1][1] * m2.M[1][0] + m1.M[1][2] * m2.M[2][0] + m1.M[1][3] * m2.M[3][0];
                this->M[1][1] = m1.M[1][0] * m2.M[0][1] + m1.M[1][1] * m2.M[1][1] + m1.M[1][2] * m2.M[2][1] + m1.M[1][3] * m2.M[3][1];
                this->M[1][2] = m1.M[1][0] * m2.M[0][2] + m1.M[1][1] * m2.M[1][2] + m1.M[1][2] * m2.M[2][2] + m1.M[1][3] * m2.M[3][2];
                this->M[1][3] = m1.M[1][0] * m2.M[0][3] + m1.M[1][1] * m2.M[1][3] + m1.M[1][2] * m2.M[2][3] + m1.M[1][3] * m2.M[3][3];

                this->M[2][0] = m1.M[2][0] * m2.M[0][0] + m1.M[2][1] * m2.M[1][0] + m1.M[2][2] * m2.M[2][0] + m1.M[2][3] * m2.M[3][0];
                this->M[2][1] = m1.M[2][0] * m2.M[0][1] + m1.M[2][1] * m2.M[1][1] + m1.M[2][2] * m2.M[2][1] + m1.M[2][3] * m2.M[3][1];
                this->M[2][2] = m1.M[2][0] * m2.M[0][2] + m1.M[2][1] * m2.M[1][2] + m1.M[2][2] * m2.M[2][2] + m1.M[2][3] * m2.M[3][2];
                this->M[2][3] = m1.M[2][0] * m2.M[0][3] + m1.M[2][1] * m2.M[1][3] + m1.M[2][2] * m2.M[2][3] + m1.M[2][3] * m2.M[3][3];

                this->M[3][0] = m1.M[3][0] * m2.M[0][0] + m1.M[3][1] * m2.M[1][0] + m1.M[3][2] * m2.M[2][0] + m1.M[3][3] * m2.M[3][0];
                this->M[3][1] = m1.M[3][0] * m2.M[0][1] + m1.M[3][1] * m2.M[1][1] + m1.M[3][2] * m2.M[2][1] + m1.M[3][3] * m2.M[3][1];
                this->M[3][2] = m1.M[3][0] * m2.M[0][2] + m1.M[3][1] * m2.M[1][2] + m1.M[3][2] * m2.M[2][2] + m1.M[3][3] * m2.M[3][2];
                this->M[3][3] = m1.M[3][0] * m2.M[0][3] + m1.M[3][1] * m2.M[1][3] + m1.M[3][2] * m2.M[2][3] + m1.M[3][3] * m2.M[3][3];

            }

            static Matrix4x4 Translation(Element shiftX, Element shiftY, Element shiftZ)
            {
                Matrix4x4 shifted;
                shifted.M[0][3] = shiftX;
                shifted.M[1][3] = shiftY;
                shifted.M[2][3] = shiftZ;
                return shifted;
            }

            static Matrix4x4 Rotation(Element angle, const Point3<Element>& axis)
            {
                Matrix4x4 turned;
                Element cosine = cosf((float)angle);
                Element sine = sinf((float)angle);
                Element versine = 1.0f - cosine;
                Element squareX = axis.x * axis.x;
                Element squareY = axis.y * axis.y;
                Element squareZ = axis.z * axis.z;
                Element versineXY = axis.x * axis.y * versine;
                Element versineXZ = axis.x * axis.z * versine;
                Element versineYZ = axis.y * axis.z * versine;
                Element sineX = axis.x * sine;
                Element sineY = axis.y * sine;
                Element sineZ = axis.z * sine;
                turned.M[0][0] = squareX * versine + cosine;
                turned.M[0][1] = versineXY - sineZ;
                turned.M[0][2] = versineXZ + sineY;
                turned.M[1][0] = versineXY + sineZ;
                turned.M[1][1] = squareY * versine + cosine;
                turned.M[1][2] = versineYZ - sineX;
                turned.M[2][0] = versineXZ - sineY;
                turned.M[2][1] = versineYZ + sineX;
                turned.M[2][2] = squareZ * versine + cosine;
                return turned;
            }

            static Matrix4x4 Rotation(Element angle, const Point3<Element>& axis, const Point3<Element>& pivot);
        };

        // The rotation by angle about axis through pivot: move pivot to the origin, rotate, move it back.
        template <>
        Matrix4x4<double> Matrix4x4<double>::Rotation(double angle, const Point3<double>& axis,
                                                      const Point3<double>& pivot)
        {
            return Matrix4x4<double>(Translation(-pivot.x, -pivot.y, -pivot.z),
                                     Matrix4x4<double>(Rotation(angle, axis), Translation(pivot.x, pivot.y, pivot.z)));
        }
    }
}
}   // namespace f4m_1423cb730

// @f4 0x1423cb880
// Scaleform::Render::Matrix4x4<double>::Rotation   render_matrix4x4.h:923
namespace f4m_1423cb890 {
// src: PC_PDB_2019 0x1423cb890 (function name, class names)
// src: PDB 1.10.155 (members, parameter and helper names, layouts, base classes, template arguments)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (members)
        template <class T>
        class Point3
        {
        public:
            T x;
            T y;
            T z;
        };

        // src: PDB 1.10.155 (member)
        template <class T>
        class Matrix4x4Data
        {
        public:
            T M[4][4];
        };

        template <class T> class Matrix4x4;

        // src: PDB 1.10.155 (base, constructor, Clear, SetIdentity, Rotation)
        template <>
        class Matrix4x4<double> : public Matrix4x4Data<double>
        {
        public:
            Matrix4x4() { SetIdentity(); }

            void Clear() { memset(M, 0, sizeof(M)); }
            void SetIdentity()
            {
                Clear();
                M[0][0] = 1;
                M[1][1] = 1;
                M[2][2] = 1;
                M[3][3] = 1;
            }

            static Matrix4x4 Rotation(double angle, const Point3<double>& axis);
        };

        Matrix4x4<double> Matrix4x4<double>::Rotation(double angle, const Point3<double>& axis)
        {
            Matrix4x4<double> result;

            // the rotation by angle about the unit axis
            double cosine = cosf((float)angle);
            double sine = sinf((float)angle);
            double versine = 1.0f - cosine;
            double xSq = axis.x * axis.x;
            double ySq = axis.y * axis.y;
            double zSq = axis.z * axis.z;
            double xyV = axis.x * axis.y * versine;
            double xzV = axis.x * axis.z * versine;
            double yzV = axis.y * axis.z * versine;
            double xSin = axis.x * sine;
            double ySin = axis.y * sine;
            double zSin = axis.z * sine;

            result.M[0][0] = xSq * versine + cosine;
            result.M[0][1] = xyV - zSin;
            result.M[0][2] = xzV + ySin;
            result.M[1][0] = xyV + zSin;
            result.M[1][1] = ySq * versine + cosine;
            result.M[1][2] = yzV - xSin;
            result.M[2][0] = xzV - ySin;
            result.M[2][1] = yzV + xSin;
            result.M[2][2] = zSq * versine + cosine;

            return result;
        }
    }
}
}   // namespace f4m_1423cb890

// @f4 0x1423cba00
// Scaleform::Render::Matrix4x4<double>::Scaling   render_matrix4x4.h:994
namespace f4m_1423cba10 {
struct Transform128_1423cba10 {
    double x;
    uint8_t unk08[0x20];
    double y;
    uint8_t unk30[0x20];
    double z;
    uint8_t unk58[0x20];
    double scale;
};

Transform128_1423cba10* Render_Matrix4x4_Scaling(Transform128_1423cba10* transform, double x, double y, double z, double w)
{
    memset(transform, 0, 0x80);
    transform->x = x;
    transform->y = y;
    transform->z = z;
    transform->scale = 1.0;
    return transform;
}
}   // namespace f4m_1423cba10

// @f4 0x1423cbb00
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::ColorTransform>::Set   as3_abc_type.h:265
namespace f4m_1423cbb10 {
// A reference-counted object: the intrusive counter lives at offset 0x20.
struct RefCounted {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    uint32_t refCount;
};

// A smart pointer holding one reference-counted object.
struct Handle {
    RefCounted* ptr;
};

// Releases one strong reference held by a RefCounted object.
void AS3_RefCountBaseGC_ReleaseInternal(RefCounted* object);

// src: reasoned from intrusive refcount at 0x20 and the release call.
// Rebinds a smart pointer to the object held by another, keeping both
// reference counts consistent. The low bit of a held pointer marks a weak
// reference, which is cleared instead of released.
Handle* RefCountedHandle_Assign(Handle* self, const Handle* other)
{
    if (other != self) {
        RefCounted* incoming = other->ptr;
        if (incoming)
            incoming->refCount = (incoming->refCount + 1) & 0x8fbfffffu;

        RefCounted* held = self->ptr;
        if (held) {
            if ((uintptr_t)held & 1) {
                self->ptr = (RefCounted*)((uintptr_t)held - 1);
            } else if (held->refCount & 0x3fffffu) {
                held->refCount--;
                AS3_RefCountBaseGC_ReleaseInternal(held);
            }
        }

        self->ptr = other->ptr;
    }
    return self;
}
}   // namespace f4m_1423cbb10

// @f4 0x1423cbb70
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D>::Set   as3_abc_type.h:265
namespace f4m_1423cbb80 {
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
}   // namespace f4m_1423cbb80

// @f4 0x1423cbbe0
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Matrix>::Set   as3_abc_type.h:265
namespace f4m_1423cbbf0 {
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
}   // namespace f4m_1423cbbf0

// @f4 0x1423cbc50
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::PerspectiveProjection>::Set   as3_abc_type.h:265
namespace f4m_1423cbc60 {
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
CountedHandle* AS3_SPtr_Set_3(CountedHandle* destination, const CountedHandle* source) {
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
}   // namespace f4m_1423cbc60

// @f4 0x1423cbcc0
// Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle>::Set   as3_abc_type.h:265
namespace f4m_1423cbcd0 {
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
CountedHandle* AS3_SPtr_Set_4(CountedHandle* destination, const CountedHandle* source) {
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
}   // namespace f4m_1423cbcd0

// @f4 0x1423cbd40
// Scaleform::Render::Matrix4x4<double>::SetIdentity   render_matrix4x4.h:608
namespace f4m_1423cbd50 {
uint64_t memset_f(uint64_t, uint32_t, uint32_t);

uint64_t Render_Matrix4x4_SetIdentity(uint64_t arg1)
{
    memset_f(arg1, 0, 0x80);
    *reinterpret_cast<uint64_t*>(arg1) = 0x3ff0000000000000ULL;
    *reinterpret_cast<uint64_t*>(arg1 + 0x28) = 0x3ff0000000000000ULL;
    *reinterpret_cast<uint64_t*>(arg1 + 0x50) = 0x3ff0000000000000ULL;
    *reinterpret_cast<uint64_t*>(arg1 + 0x78) = 0x3ff0000000000000ULL;
    return 0x3ff0000000000000ULL;
}
}   // namespace f4m_1423cbd50

// @f4 0x1423cbd80
// Scaleform::Render::Matrix2x4<double>::SetInverse   render_matrix2x4.h:907
namespace f4m_1423cbd90 {
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4 {
public:
    void SetIdentity() {
        M[0][0] = T(1); M[0][1] = T(0); M[0][2] = T(0); M[0][3] = T(0);
        M[1][0] = T(0); M[1][1] = T(1); M[1][2] = T(0); M[1][3] = T(0);
    }
    void SetInverse(const Matrix2x4<T>& m);
    T M[2][4];
};
}}

// src: PC_PDB_2019 0x1423cbd90
template <>
void Scaleform::Render::Matrix2x4<double>::SetInverse(const Matrix2x4<double>& m) {
    double det = m.M[0][0] * m.M[1][1] - m.M[0][1] * m.M[1][0];
    if (det == 0) {
        SetIdentity();
        M[0][3] = -m.M[0][3];
        M[1][3] = -m.M[1][3];
    } else {
        double invDet = 1.0 / det;
        M[0][0] = m.M[1][1] * invDet;
        M[1][1] = m.M[0][0] * invDet;
        M[0][1] = -m.M[0][1] * invDet;
        M[1][0] = -m.M[1][0] * invDet;
        M[0][3] = -(M[0][0] * m.M[0][3] + M[0][1] * m.M[1][3]);
        M[1][3] = -(M[1][0] * m.M[0][3] + M[1][1] * m.M[1][3]);
    }
}
}   // namespace f4m_1423cbd90

// @f4 0x1423cbfd0
// Scaleform::Render::Matrix4x4<double>::Transform   render_matrix4x4.h:343
namespace f4m_1423cbfe0 {
namespace Scaleform
{
namespace Render
{

template<typename T>
class Point3
{
public:
    Point3(T x0, T y0, T z0) : x(x0), y(y0), z(z0) {}

    T x;
    T y;
    T z;
};

template<typename T>
class Matrix4x4
{
public:
    // Transforms p as the point (x, y, z, 1).
    // src: PC_PDB_2019 0x1423cbfe0
    Point3<T> Transform(const Point3<T>& p) const
    {
        return Point3<T>(M[0][0] * p.x + M[0][1] * p.y + M[0][2] * p.z + M[0][3],
                         M[1][0] * p.x + M[1][1] * p.y + M[1][2] * p.z + M[1][3],
                         M[2][0] * p.x + M[2][1] * p.y + M[2][2] * p.z + M[2][3]);
    }

    T M[4][4];
};

template Point3<double> Matrix4x4<double>::Transform(const Point3<double>& p) const;

}
}
}   // namespace f4m_1423cbfe0

// @f4 0x1423cc070
// Scaleform::Render::Matrix4x4<double>::Translation   render_matrix4x4.h:969
namespace f4m_1423cc080 {
struct TransformState_1423cc080 {
    double unk00;
    double unk08;
    double unk10;
    double unk18;
    double unk20;
    double unk28;
    double unk30;
    double unk38;
    double unk40;
    double unk48;
    double unk50;
    double unk58;
    double unk60;
    double unk68;
    double unk70;
    double unk78;
};

TransformState_1423cc080* Render_Matrix4x4_Translation(TransformState_1423cc080* state, double a, double b, double c)
{
    memset(state, 0, 0x80);
    state->unk18 = a;
    state->unk38 = b;
    state->unk58 = c;
    state->unk00 = 1.0;
    state->unk28 = 1.0;
    state->unk50 = 1.0;
    state->unk78 = 1.0;
    return state;
}
}   // namespace f4m_1423cc080

// @f4 0x1423cc0f0
// Scaleform::Render::Matrix4x4<double>::Transpose   render_matrix4x4.h:596
namespace f4m_1423cc100 {
namespace Scaleform
{
namespace Render
{

template<typename T>
class Matrix4x4
{
public:
    Matrix4x4() {}

    Matrix4x4 GetTranspose() const
    {
        Matrix4x4 m;
        for (int i = 0; i < 4; ++i)
        {
            for (int j = 0; j < 4; ++j)
            {
                m.M[j][i] = M[i][j];
            }
        }
        return m;
    }

    // Swaps rows and columns.
    // src: PC_PDB_2019 0x1423cc100
    void Transpose()
    {
        *this = GetTranspose();
    }

    T M[4][4];
};

template void Matrix4x4<double>::Transpose();

}
}
}   // namespace f4m_1423cc100

// @f4 0x1423cc2a0
// Scaleform::Render::Matrix3x4<double>::View   render_matrix3x4.h:804
namespace f4m_1423cc2b0 {
namespace Scaleform
{
namespace Render
{

template<typename T>
class Point3
{
public:
    T Dot(const Point3& p) const { return x * p.x + y * p.y + z * p.z; }

    // Sets this point to the cross product a x b.
    void Cross(const Point3& a, const Point3& b)
    {
        x = a.y * b.z - a.z * b.y;
        y = a.z * b.x - a.x * b.z;
        z = a.x * b.y - a.y * b.x;
    }

    void Normalize()
    {
        T length = sqrt(x * x + y * y + z * z);
        x /= length;
        y /= length;
        z /= length;
    }

    T x;
    T y;
    T z;
};

template<typename T>
class Matrix3x4
{
public:
    // View (camera) matrix for a camera at eyePt looking along zAxis, with upVec giving the up direction.
    // src: PC_PDB_2019 0x1423cc2b0
    void View(const Point3<T>& eyePt, const Point3<T>& zAxis, const Point3<T>& upVec)
    {
        Point3<T> xAxis;
        xAxis.Cross(upVec, zAxis);
        xAxis.Normalize();
        Point3<T> yAxis;
        yAxis.Cross(zAxis, xAxis);

        M[0][0] = xAxis.x;
        M[0][1] = xAxis.y;
        M[0][2] = xAxis.z;
        M[0][3] = -xAxis.Dot(eyePt);
        M[1][0] = yAxis.x;
        M[1][1] = yAxis.y;
        M[1][2] = yAxis.z;
        M[1][3] = -yAxis.Dot(eyePt);
        M[2][0] = zAxis.x;
        M[2][1] = zAxis.y;
        M[2][2] = zAxis.z;
        M[2][3] = -zAxis.Dot(eyePt);
    }

    T M[3][4];
};

template void Matrix3x4<double>::View(const Point3<double>& eyePt, const Point3<double>& zAxis, const Point3<double>& upVec);

}
}
}   // namespace f4m_1423cc2b0

// @f4 0x1423cc490
// Scaleform::Render::Matrix4x4<double>::View   render_matrix4x4.h:1036
namespace f4m_1423cc4a0 {
namespace Scaleform
{
namespace Render
{

template<typename T>
class Point3
{
public:
    T x;
    T y;
    T z;
};

template<typename T>
class Matrix4x4;

template<typename T>
class Matrix3x4
{
public:
    Matrix3x4() {}

    Matrix3x4(const Matrix4x4<T>& m)
    {
        M[0][0] = m.M[0][0];
        M[0][1] = m.M[0][1];
        M[0][2] = m.M[0][2];
        M[0][3] = m.M[0][3];
        M[1][0] = m.M[1][0];
        M[1][1] = m.M[1][1];
        M[1][2] = m.M[1][2];
        M[1][3] = m.M[1][3];
        M[2][0] = m.M[2][0];
        M[2][1] = m.M[2][1];
        M[2][2] = m.M[2][2];
        M[2][3] = m.M[2][3];
    }

    void View(const Point3<T>& eye, const Point3<T>& lookAt, const Point3<T>& up);

    T M[3][4];
};

template<typename T>
class Matrix4x4
{
public:
    Matrix4x4() {}

    // View (camera) matrix: the 3x4 view transform in the top three rows, then (0, 0, 0, 1).
    // src: PC_PDB_2019 0x1423cc4a0
    void View(const Point3<T>& eye, const Point3<T>& lookAt, const Point3<T>& up)
    {
        // The top three rows are viewed as a Matrix3x4 constructed in place (from an unset matrix; View overwrites them).
        Matrix4x4<T> m;
        Matrix3x4<T>* m34 = new (this) Matrix3x4<T>(m);
        m34->View(eye, lookAt, up);
        M[3][0] = 0;
        M[3][1] = 0;
        M[3][2] = 0;
        M[3][3] = 1;
    }

    T M[4][4];
};

template void Matrix4x4<double>::View(const Point3<double>& eye, const Point3<double>& lookAt, const Point3<double>& up);

}
}
}   // namespace f4m_1423cc4a0

// @f4 0x1423cc550
// Scaleform::Render::Matrix4x4<double>::ViewRH   render_matrix4x4.h:1017
namespace f4m_1423cc560 {
struct Vec3_1423cc560 {
    double x;
    double y;
    double z;
};

void Render_Matrix4x4_View(void* self, const Vec3_1423cc560* point, const Vec3_1423cc560* direction, void* arg);

void Render_Matrix4x4_ViewRH(void* self, const Vec3_1423cc560* point, const Vec3_1423cc560* origin, void* arg)
{
    const double* p = &point->x;
    const double* o = &origin->x;

    double d0 = p[0] - o[0];
    double d1 = p[1] - o[1];
    double d2 = p[2] - o[2];

    double sum = d0 * d0;
    sum += d1 * d1;
    sum += d2 * d2;

    double length = sqrt(sum);

    Vec3_1423cc560 direction;
    double* dir = &direction.x;
    dir[0] = d0 / length;
    dir[1] = d1 / length;
    dir[2] = d2 / length;

    Render_Matrix4x4_View(self, point, &direction, arg);
}
}   // namespace f4m_1423cc560

// @f4 0x1423cc750
// Scaleform::GFx::AS3::Instances::fl_geom::Vector3D::add   as3_obj_geom_vector3d.cpp:167
namespace f4m_1423cc760 {
// src: PC_PDB_2019 0x1423cc760

extern "C" char DAT_142f0ae30[];
extern "C" void fl_Object_ctor_3(void* obj, void* traits) throw();

namespace Scaleform {
namespace GFx {

class ASStringNode {
    char pad[0x18];
public:
    unsigned int RefCount;
    void ReleaseNode() throw();
};

class ASString {
public:
    ASStringNode* pNode;
    ~ASString() throw() {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0)
            node->ReleaseNode();
    }
};

namespace AS3 {

class VM {
public:
    enum ErrorID { eUninitializedVarError = 0x3f1 };
    class Error {
    public:
        char pad[8];
        ASString String;
        Error(ErrorID id, VM& vm) throw();
    };
    void ThrowUninitializedError(const Error& e) throw();
};

template <unsigned int N>
class RefCountBaseGC {
public:
    void* pVTable;              // +0x00
    char pad0[0x18];
    unsigned int RefCount;      // +0x20
private:
    void ReleaseInternal() const throw();
    friend class Vector3D_friend;
public:
    void callReleaseInternal() const throw() { ReleaseInternal(); }
};

class Traits {
public:
    char pad[0x80];
    VM* pVM;                    // +0x80
    void* Alloc() const throw();
};

namespace InstanceTraits {
class Traits : public Scaleform::GFx::AS3::Traits {
};
}

namespace Instances {
namespace fl {

class Object : public RefCountBaseGC<328> {
protected:
    Object(InstanceTraits::Traits& t) throw();
public:
    InstanceTraits::Traits* pTraits;   // +0x28
    char pad1[0x10];                    // +0x30..+0x3f
};

} // namespace fl
} // namespace Instances

template <class T>
class SPtr {
public:
    T* pObject;
};

namespace Instances {
namespace fl_geom {

class Vector3D : public Instances::fl::Object {
public:
    double x;   // +0x40
    double y;   // +0x48
    double z;   // +0x50
    double w;   // +0x58

    void add(SPtr<Vector3D>& result, Vector3D* v);
};

} // namespace fl_geom
} // namespace Instances

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

using namespace Scaleform::GFx::AS3;
using Scaleform::GFx::AS3::Instances::fl_geom::Vector3D;

// src: PC_PDB_2019 0x1423cc760
void Vector3D::add(SPtr<Vector3D>& result, Vector3D* v) throw()
{
    if (!v) {
        VM& vm = *pTraits->pVM;
        vm.ThrowUninitializedError(VM::Error(VM::eUninitializedVarError, vm));
        return;
    }

    InstanceTraits::Traits* traits = pTraits;
    void* mem = traits->Alloc();
    Vector3D* res;
    if (mem) {
        fl_Object_ctor_3(mem, traits);
        *((void**)mem) = DAT_142f0ae30;
        res = (Vector3D*)mem;
        res->x = 0.0;
        res->y = 0.0;
        res->z = 0.0;
        res->w = 0.0;
    } else
        res = 0;

    res->x = x + v->x;
    res->y = y + v->y;
    res->z = z + v->z;

    if (res != result.pObject) {
        Vector3D* old = result.pObject;
        if (old) {
            if ((size_t)old & 1)
                result.pObject = (Vector3D*)((size_t)old - 1);
            else if ((old->RefCount & 0x3fffff) != 0) {
                --old->RefCount;
                old->callReleaseInternal();
            }
        }
        result.pObject = res;
    }
}
}   // namespace f4m_1423cc760

// @f4 0x1423cc880
// Scaleform::GFx::AS3::Classes::fl_geom::Vector3D::angleBetween   as3_obj_geom_vector3d.cpp:495
namespace f4m_1423cc890 {
struct Vector3d_1423cc890 {
    uint64_t unk00;     
    uint64_t unk08;     
    uint64_t unk10;     
    uint64_t unk18;     
    uint64_t unk20;     
    uint64_t unk28;     
    uint64_t unk30;     
    uint64_t unk38;     
    double x;           
    double y;           
    double z;           
};

void fl_geom_Vector3D_angleBetween(void* unused, double* result, const Vector3d_1423cc890* a, const Vector3d_1423cc890* b)
{
    double ay = a->y;
    double ax = a->x;
    double az = a->z;
    double by = b->y;
    double bx = b->x;
    double bz = b->z;

    double dot = ay * by + ax * bx + az * bz;
    double lenA = sqrt(ay * ay + ax * ax + az * az);
    double lenB = sqrt(bx * bx + by * by + bz * bz);

    *result = acos(dot / (lenA * lenB));
}
}   // namespace f4m_1423cc890

// @f4 0x1423cd3b0
// Scaleform::GFx::AS3::Instances::fl_geom::Rectangle::bottomGet   as3_obj_geom_rectangle.cpp:107
namespace f4m_1423cd3c0 {
struct Record_1423cd3c0 { unsigned char unknown[0x40]; double origin; double unknown2[2]; double extent; };

void fl_geom_Rectangle_bottomGet(const Record_1423cd3c0* self, double* result)
{
    *result = self->origin + self->extent;
}
}   // namespace f4m_1423cd3c0

// @f4 0x1423cd3c0
// Scaleform::GFx::AS3::Instances::fl_geom::Rectangle::bottomRightGet   as3_obj_geom_rectangle.cpp:483
namespace f4m_1423cd3d0 {
void fl_geom_Rectangle_bottomRightGet(void* apThis, void** apOut);

void** fl_geom_Rectangle_bottomRightGet_2(void* apThis, void** apOut)
{
	*apOut = 0;
	fl_geom_Rectangle_bottomRightGet(apThis, apOut);
	return apOut;
}
}   // namespace f4m_1423cd3d0

// @f4 0x1423cd4a0
// Scaleform::GFx::AS3::Instances::fl_geom::Rectangle::bottomRightSet   as3_obj_geom_rectangle.cpp:127
namespace f4m_1423cd4b0 {
struct EventPayload;
struct DisplayEvent
{
    EventPayload* payload;
    struct EventReference* reference;
};

struct EventReference
{
    void* vtable;
    void* movie;
    void* owner;
    uint32_t references;
};

struct MovieRoot;

struct MovieState
{
    void* stateSlots[16];
    MovieRoot* root;
};

struct PointerEvent
{
    uint64_t eventState[8];
    double x;
    double y;
};

struct DragHandler
{
    void* vtable;
    void* owner;
    void* callback;
    void* target;
    void* state;
    MovieState* movie;
    void* capture;
    void* dragTarget;
    double dragY;
    double dragX;
    double originX;
    double originY;

    void fl_geom_Rectangle_bottomRightSet(void* sender, const PointerEvent* position);
};

DisplayEvent* VM_Error_ctor(DisplayEvent* event, unsigned eventId, MovieRoot* root);
void AS3_VM_ThrowTypeError(MovieRoot* root, DisplayEvent* event);
void GFx_ASStringNode_ReleaseNode(EventReference* reference);

void DragHandler::fl_geom_Rectangle_bottomRightSet(void* sender, const PointerEvent* position)
{
    if (!position)
    {
        MovieRoot* root = movie->root;
        DisplayEvent event;
        AS3_VM_ThrowTypeError(root, VM_Error_ctor(&event, 0x3f1, root));
        EventReference* reference = event.reference;
        if (--reference->references == 0)
            GFx_ASStringNode_ReleaseNode(reference);
    }
    else
    {
        dragX = position->x - originX;
        dragY = position->y - originY;
    }
}
}   // namespace f4m_1423cd4b0

// @f4 0x1423cd520
// Scaleform::GFx::AS3::Instances::fl_geom::Rectangle::bottomSet   as3_obj_geom_rectangle.cpp:113
namespace f4m_1423cd530 {
struct Record_1423cd530 { unsigned char unknown[0x40]; double value; unsigned char gap[16]; double offset; };

void fl_geom_Rectangle_bottomSet(Record_1423cd530* self, void*, double value)
{
    self->value = value - self->offset;
}
}   // namespace f4m_1423cd530

// @f4 0x1423cd7d0
// Scaleform::GFx::AS3::Instances::fl_geom::Point::clone   as3_obj_geom_point.cpp:82
namespace f4m_1423cd7e0 {
// src: reasoned name
struct Variant_1423c6600;

struct Value_1423cd7e0 {
    int32_t type;        
    uint32_t unk04;      
    uint64_t data;       
    double number;       
    uint64_t unk18;      
};
void AS3_Value_ReleaseWeakRef(Variant_1423c6600*);
void AS3_Value_ReleaseInternal(Variant_1423c6600*);

static inline void ReleaseValue_1423cd7e0(Value_1423cd7e0* value, int bitsCopy)
{
    if ((bitsCopy & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
            AS3_Value_ReleaseWeakRef(reinterpret_cast<Variant_1423c6600*>(value));
        else
            AS3_Value_ReleaseInternal(reinterpret_cast<Variant_1423c6600*>(value));
    }
}

struct Inner_1423cd7e0 {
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
    void* target;      
};

struct Holder_1423cd7e0 {
    uint64_t unk00;           
    uint64_t unk08;           
    uint64_t unk10;           
    uint64_t unk18;           
    uint64_t unk20;           
    Inner_1423cd7e0* inner;   
    uint64_t unk30;           
    uint64_t unk38;           
    double x;                 
    double y;                 
};

extern "C" char DAT_142eb3c50;

void AS3_VM_constructBuiltinObject(void* obj, void* output, void* arg, const char* className, uint32_t count, Value_1423cd7e0* values);

void fl_geom_Point_clone(Holder_1423cd7e0* holder, void* arg)
{
    Value_1423cd7e0 values[2];
    values[0].type = 4;
    values[0].data = 0;
    values[0].number = holder->x;
    values[1].type = 4;
    values[1].data = 0;
    values[1].number = holder->y;

    void* result;
    AS3_VM_constructBuiltinObject(holder->inner->target, &result, arg, &DAT_142eb3c50, 2, values);

    Value_1423cd7e0* p = values + 2;
    for (int i = 1; i >= 0; --i) {
        p -= 1;
        ReleaseValue_1423cd7e0(p, p->type);
    }
}
}   // namespace f4m_1423cd7e0

// @f4 0x1423cdab0
// Scaleform::GFx::AS3::Instances::fl_geom::ColorTransform::colorGet   as3_obj_geom_colortransform.cpp:62
namespace f4m_1423cdac0 {
namespace Scaleform {
typedef unsigned long UInt32;
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl_geom {

class ColorTransform
{
public:
    void colorGet(UInt32& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    double alphaMultiplier;
    double alphaOffset;
    double blueMultiplier;
    double blueOffset;
    double greenMultiplier;
    double greenOffset;
    double redMultiplier;
    double redOffset;
};

// src: STRING "color" (property getter of the ActionScript class flash.geom.ColorTransform)
void ColorTransform::colorGet(UInt32& result)
{
    result = (static_cast<uint8_t>(redOffset) << 16) | (static_cast<uint8_t>(greenOffset) << 8) | static_cast<uint8_t>(blueOffset);
}

}
}
}
}
}
}   // namespace f4m_1423cdac0

// @f4 0x1423cdae0
// Scaleform::GFx::AS3::Instances::fl_geom::ColorTransform::colorSet   as3_obj_geom_colortransform.cpp:72
namespace f4m_1423cdaf0 {
namespace Scaleform {
typedef unsigned long UInt32;
namespace GFx {

namespace AS3 {

class Value;

namespace Instances {
namespace fl_geom {

class ColorTransform
{
public:
    void colorSet(const Value& result, UInt32 value);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    double alphaMultiplier;
    double alphaOffset;
    double blueMultiplier;
    double blueOffset;
    double greenMultiplier;
    double greenOffset;
    double redMultiplier;
    double redOffset;
};

// src: STRING "color" (property setter of the ActionScript class flash.geom.ColorTransform)
void ColorTransform::colorSet(const Value&, UInt32 value)
{
    redMultiplier = greenMultiplier = blueMultiplier = 0.0;
    redOffset = static_cast<float>((value >> 16) & 0xFF);
    greenOffset = static_cast<float>((value >> 8) & 0xFF);
    blueOffset = static_cast<float>(value & 0xFF);
}

}
}
}
}
}
}   // namespace f4m_1423cdaf0

// @f4 0x1423cdb40
// Scaleform::GFx::AS3::Instances::fl_geom::Transform::colorTransformGet   as3_obj_geom_transform.cpp:423
namespace f4m_1423cdb50 {
void fl_geom_Transform_colorTransformGet(void* apThis, void** apOut);

void** fl_geom_Transform_colorTransformGet_2(void* apThis, void** apOut)
{
	*apOut = 0;
	fl_geom_Transform_colorTransformGet(apThis, apOut);
	return apOut;
}
}   // namespace f4m_1423cdb50

// @f4 0x1423ce070
// Scaleform::GFx::AS3::Instances::fl_geom::ColorTransform::concat   as3_obj_geom_colortransform.cpp:94
namespace f4m_1423ce080 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

class Value;

namespace Instances {
namespace fl_geom {

class ColorTransform
{
public:
    void concat(const Value& result, fl_geom::ColorTransform* second);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    double alphaMultiplier;
    double alphaOffset;
    double blueMultiplier;
    double blueOffset;
    double greenMultiplier;
    double greenOffset;
    double redMultiplier;
    double redOffset;
};

// src: STRING "concat" (method of the ActionScript class flash.geom.ColorTransform)
void ColorTransform::concat(const Value&, fl_geom::ColorTransform* second)
{
    redOffset += redMultiplier * second->redOffset;
    blueOffset += blueMultiplier * second->blueOffset;
    greenOffset += greenMultiplier * second->greenOffset;
    alphaOffset += alphaMultiplier * second->alphaOffset;
    redMultiplier *= second->redMultiplier;
    greenMultiplier *= second->greenMultiplier;
    blueMultiplier *= second->blueMultiplier;
    alphaMultiplier *= second->alphaMultiplier;
}

}
}
}
}
}
}   // namespace f4m_1423ce080

// @f4 0x1423ce280
// Scaleform::GFx::AS3::Instances::fl_geom::Transform::concatenatedColorTransformGet   as3_obj_geom_transform.cpp:429
namespace f4m_1423ce290 {
void fl_geom_Transform_concatenatedColorTransformGet(void* apThis, void** apOut);

void** fl_geom_Transform_concatenatedColorTransformGet_2(void* apThis, void** apOut)
{
	*apOut = 0;
	fl_geom_Transform_concatenatedColorTransformGet(apThis, apOut);
	return apOut;
}
}   // namespace f4m_1423ce290

// @f4 0x1423ce6c0
// Scaleform::GFx::AS3::Instances::fl_geom::Transform::concatenatedMatrixGet   as3_obj_geom_transform.cpp:435
namespace f4m_1423ce6d0 {
void fl_geom_Transform_concatenatedMatrixGet(void* apThis, void** apOut);

void** fl_geom_Transform_concatenatedMatrixGet_2(void* apThis, void** apOut)
{
	*apOut = 0;
	fl_geom_Transform_concatenatedMatrixGet(apThis, apOut);
	return apOut;
}
}   // namespace f4m_1423ce6d0

// @f4 0x1423cea60
// Scaleform::GFx::AS3::Instances::fl_geom::Rectangle::contains   as3_obj_geom_rectangle.cpp:228
namespace f4m_1423cea70 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_1423cea70;
struct Object2_1423cea70;

struct Object_1423cea70
{
    uint8_t pad0[0x40];
    double m40; // +0x40
    double m48; // +0x48
    double m50; // +0x50
    double m58; // +0x58
};

struct Object2_1423cea70
{
    unsigned char m0; // +0x0
};


void fl_geom_Rectangle_contains(Object_1423cea70* apArg1, Object2_1423cea70* apArg2, double apArg3, double apArg4)
{
    if ((apArg1->m50 + apArg1->m48) > apArg3)
    {
        if (apArg3 >= apArg1->m50)
        {
            if ((apArg1->m58 + apArg1->m40) > apArg4)
            {
                if (apArg4 >= apArg1->m58)
                {
                    apArg2->m0 = 1;
                    return;
                }
            }
        }
    }
    apArg2->m0 = 0;
}
}   // namespace f4m_1423cea70

// @f4 0x1423ceaa0
// Scaleform::GFx::AS3::Instances::fl_geom::Rectangle::containsPoint   as3_obj_geom_rectangle.cpp:237
namespace f4m_1423ceab0 {
// src: PC_PDB_2019 0x1423ceab0
namespace Scaleform { namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode();
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    int RefCount; // 0x18
};

class ASString
{
public:
    ~ASString() { pNode->Release(); }
    ASStringNode* pNode;
};

namespace AS3 {

class VM
{
public:
    enum ErrorID { eNullPointerError = 1009 };
    class Error
    {
    public:
        Error(ErrorID id, VM& vm);
        int ID;
        ASString Message;
    };
    void ThrowUninitializedError(const Error& e) throw();
};

class Traits
{
public:
    char pad[0x80];
    VM* pVM; // +0x80
    VM& GetVM() const { return *pVM; }
};

namespace Instances { namespace fl {
class Object
{
public:
    virtual ~Object();
    char pad08[0x20];
    Traits* pTraits; // +0x28
    char pad30[0x10];
    Traits& GetTraits() const { return *pTraits; }
    VM& GetVM() const { return GetTraits().GetVM(); }
};
} }

namespace Instances { namespace fl_geom {

class Point : public fl::Object
{
public:
    double x; // +0x40
    double y; // +0x48
};

class Rectangle : public fl::Object
{
public:
    double height; // +0x40
    double width;  // +0x48
    double x;      // +0x50
    double y;      // +0x58
    void equals(bool& result, Rectangle* toCompare);
    void containsPoint(bool& result, Point* point);
};

void Rectangle::containsPoint(bool& result, Point* point)
{
    if (!point)
    {
        VM& vm = GetVM();
        vm.ThrowUninitializedError(VM::Error(VM::eNullPointerError, vm));
        return;
    }
    const double px = point->x;
    const double py = point->y;
    result = x + width > px && px >= x && y + height > py && py >= y;
}

} }

} } }
}   // namespace f4m_1423ceab0

// @f4 0x1423cec50
// Scaleform::GFx::AS3::Instances::fl_geom::Matrix::createBox   as3_obj_geom_matrix.cpp:146
namespace f4m_1423cec60 {
namespace Scaleform {
namespace Render {

template<class T>
class Matrix2x4 {
public:
    T M[2][4];

    Matrix2x4(T v0, T v1, T v2, T v3, T v4, T v5) {
        M[0][2] = 0.0;
        M[1][2] = 0.0;
        M[0][0] = v0;
        M[1][0] = v1;
        M[0][1] = v2;
        M[1][1] = v3;
        M[0][3] = v4;
        M[1][3] = v5;
    }

    Matrix2x4& AppendRotation(T radians) throw();

    Matrix2x4& AppendScaling(T sx, T sy) {
        M[0][0] *= sx;
        M[0][1] *= sx;
        M[0][3] *= sx;
        M[1][0] *= sy;
        M[1][1] *= sy;
        M[1][3] *= sy;
        return *this;
    }

    Matrix2x4& AppendTranslation(T dx, T dy) {
        M[0][3] += dx;
        M[1][3] += dy;
        return *this;
    }
};

}

namespace GFx {
namespace AS3 {

struct Matrix_1423cec60 {
    char pad00[0x40];
    double a;  // +0x40
    double b;  // +0x48
    double c;  // +0x50
    double d;  // +0x58
    double tx; // +0x60
    double ty; // +0x68

    void createBox_1423cec60(void* result, double scaleX, double scaleY, double rotation, double tx_, double ty_);
};

void Matrix_1423cec60::createBox_1423cec60(void* result, double scaleX, double scaleY, double rotation, double tx_, double ty_) {
    Render::Matrix2x4<double> m(a, b, c, d, tx, ty);
    m.AppendRotation(rotation);
    m.AppendScaling(scaleX, scaleY);
    m.AppendTranslation(tx_, ty_);
    a = m.M[0][0];
    b = m.M[1][0];
    c = m.M[0][1];
    d = m.M[1][1];
    tx = m.M[0][3];
    ty = m.M[1][3];
}

}
}
}
}   // namespace f4m_1423cec60

// @f4 0x1423ced50
// Scaleform::GFx::AS3::Instances::fl_geom::Matrix::createGradientBox   as3_obj_geom_matrix.cpp:157
namespace f4m_1423ced60 {
namespace Scaleform
{
    namespace Render
    {
        template <class T>
        class Matrix2x4
        {
        public:
            Matrix2x4() { SetIdentity(); }

            void SetIdentity()
            {
                M[0][0] = 1;
                M[0][1] = 0;
                M[0][2] = 0;
                M[0][3] = 0;
                M[1][0] = 0;
                M[1][1] = 1;
                M[1][2] = 0;
                M[1][3] = 0;
            }

            Matrix2x4& AppendRotation(T radians);

            Matrix2x4& AppendScaling(T sx, T sy)
            {
                M[0][0] *= sx;
                M[0][1] *= sx;
                M[0][2] *= sx;
                M[0][3] *= sx;
                M[1][0] *= sy;
                M[1][1] *= sy;
                M[1][2] *= sy;
                M[1][3] *= sy;
                return *this;
            }

            Matrix2x4& AppendTranslation(T tx, T ty)
            {
                M[0][3] += tx;
                M[1][3] += ty;
                return *this;
            }

            __declspec(align(16)) T M[2][4];
        };
    }

    namespace GFx
    {
        namespace AS3
        {
            class Value;

            namespace Instances
            {
                namespace fl
                {
                    class Object
                    {
                    public:
                        virtual ~Object();

                        void* unk08[7];
                    };
                }

                namespace fl_geom
                {
                    class Matrix : public fl::Object
                    {
                    public:
                        void createGradientBox(const Value& result, double width, double height, double rotation, double tx, double ty);

                        void SetMatrix(const Render::Matrix2x4<double>& m)
                        {
                            a = m.M[0][0];
                            b = m.M[1][0];
                            c = m.M[0][1];
                            d = m.M[1][1];
                            this->tx = m.M[0][3];
                            this->ty = m.M[1][3];
                        }

                        double a;
                        double b;
                        double c;
                        double d;
                        double tx;
                        double ty;
                    };

                    // src: PC_PDB_2019 0x1423ced60
                    void Matrix::createGradientBox(const Value& result, double width, double height, double rotation, double tx, double ty)
                    {
                        float w = (float)width;
                        float h = (float)height;
                        Render::Matrix2x4<double> m;
                        m.AppendRotation((float)rotation);
                        m.AppendScaling(w * 0.0006103515625f, h * 0.0006103515625f);
                        m.AppendTranslation((float)tx + w * 0.5f, (float)ty + h * 0.5f);
                        SetMatrix(m);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1423ced60

// @f4 0x1423ceec0
// Scaleform::GFx::AS3::Instances::fl_geom::Vector3D::crossProduct   as3_obj_geom_vector3d.cpp:190
namespace f4m_1423ceed0 {
namespace Scaleform {
namespace GFx {

class ASStringNode {
public:
    void ReleaseNode() throw();
    uint8_t pad[0x18];
    int RefCount;
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
};

class ASString {
public:
    ~ASString() throw() { pNode->Release(); }
    ASStringNode* pNode;
};

namespace AS3 {

class VM;

template <unsigned N> class RefCountBaseGC {
private:
    void ReleaseInternal() const throw();
public:
    void Release() throw()
    {
        if (RefCount & 0x3fffff) {
            --RefCount;
            ReleaseInternal();
        }
    }
    virtual ~RefCountBaseGC();
    uint8_t pad[0x18];
    mutable uint32_t RefCount;
    uint32_t pad2;
};

class Traits {
public:
    void* Alloc() const throw();
    uint8_t pad[0x80];
    VM* pVM;
};

namespace InstanceTraits {
class Traits : public AS3::Traits {};
}

class VM {
public:
    enum ErrorID {
        eConvertNullToObjectError = 0x3f1
    };
    class Error {
    public:
        Error(ErrorID id, VM& vm) throw();
        int ID;
        ASString Message;
    };
    void ThrowUninitializedError(const Error& e) throw();
};

namespace Instances { namespace fl {

class Object : public RefCountBaseGC<328> {
public:
    Object(InstanceTraits::Traits& t) throw();
    InstanceTraits::Traits* pTraits;
    uint8_t pad3[0x40 - 0x30];
    VM& GetVM() const { return *pTraits->pVM; }
};

} }

template <class T> class Pickable {
public:
    T* pObject;
    Pickable(T* p) throw()
    {
        if (p)
            pObject = p;
        else
            pObject = 0;
    }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }
};

template <class T> class SPtr {
public:
    void Release()
    {
        if ((uintptr_t)pObject & 1)
            pObject = (T*)((char*)pObject - 1);
        else
            pObject->Release();
    }
    void SetPtr(T* p)
    {
        if (p != pObject) {
            if (pObject)
                Release();
            pObject = p;
        }
    }
    T* pObject;
};

namespace Instances { namespace fl_geom {

class Vector3D : public fl::Object {
public:
    virtual ~Vector3D();
    Vector3D(InstanceTraits::Traits& t) throw() : fl::Object(t), x(0), y(0), z(0), w(0) {}
    void crossProduct(SPtr<Vector3D>& result, Vector3D* v) throw();
    double x, y, z, w;
};

extern "C" void AS3_VM_ThrowTypeError(VM& vm, void* error) throw();
extern "C" void fl_Object_ctor_3(void* obj, const InstanceTraits::Traits& t) throw();
extern const void* const DAT_142f0ae30[];

// src: PC_PDB_2019 0x1423ceed0
void Vector3D::crossProduct(SPtr<Vector3D>& result, Vector3D* v) throw()
{
    if (!v)
        return (GetVM().ThrowUninitializedError(VM::Error(VM::eConvertNullToObjectError, GetVM())));

    InstanceTraits::Traits& tr = *pTraits;
    Pickable<Vector3D> r = (Vector3D*)tr.Alloc();
    if (r.pObject) {
        fl_Object_ctor_3(r.pObject, tr);
        *(const void**&)r.pObject = DAT_142f0ae30;
        r->x = 0;
        r->y = 0;
        r->z = 0;
        r->w = 0;
    }

    double tx = (y * v->z - z * v->y);
    double ty = (z * v->x - x * v->z);
    double tz = (x * v->y - y * v->x);

    r->x = tx;
    r->y = ty;
    r->z = tz;

    result.SetPtr(r.pObject);
}

} } } } }
}   // namespace f4m_1423ceed0

// @f4 0x1423cf080
// Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D::decompose   as3_obj_geom_matrix3d.cpp:291
namespace f4m_1423cf090 {
struct RefObj {
    char pad[0x18];
    int refCount;
};

struct Status {
    int code;
    RefObj* obj;
};

struct Source {
    char pad[0x28];
    void* ptr;
};

struct Holder {
    char pad[0x80];
    void* obj;
};

Status* VM_Error_ctor(Status* out, int code, void* obj);
void AS3_VM_ThrowError(void* a, Status* b);
void GFx_ASStringNode_ReleaseNode(RefObj* obj);

void fl_geom_Matrix3D_decompose(Source* src) {
    Status st;
    void* o = ((Holder*)src->ptr)->obj;
    AS3_VM_ThrowError(o, VM_Error_ctor(&st, 1001, o));
    RefObj* obj = st.obj;
    if (--obj->refCount == 0)
        GFx_ASStringNode_ReleaseNode(obj);
}
}   // namespace f4m_1423cf090

// @f4 0x1423cf0d0
// Scaleform::GFx::AS3::Instances::fl_geom::Vector3D::decrementBy   as3_obj_geom_vector3d.cpp:223
namespace f4m_1423cf0e0 {
struct Vec3_1423cf0e0 {
    double x;
    double y;
    double z;
};

struct Obj_1423cf0e0 {
    uint8_t unk00[0x28];
    void* unk28;
    uint8_t unk30[0x10];
    Vec3_1423cf0e0 position;
};

struct Ref_1423cf0e0 {
    uint8_t unk00[0x18];
    int refCount;
};

struct Holder_1423cf0e0 {
    uint8_t unk00[8];
    Ref_1423cf0e0* ref;
};

void* VM_Error_ctor(void* out, int type, void* arg);
void AS3_VM_ThrowTypeError(void* arg, void* result);
void GFx_ASStringNode_ReleaseNode(Ref_1423cf0e0* ref);

void fl_geom_Vector3D_decrementBy(Obj_1423cf0e0* obj, void* unused, Obj_1423cf0e0* other)
{
    if (other == 0)
    {
        void* inner = *(void**)((uint8_t*)obj->unk28 + 0x80);
        Holder_1423cf0e0 holder;
        void* result = VM_Error_ctor(&holder, 0x3f1, inner);
        AS3_VM_ThrowTypeError(inner, result);
        Ref_1423cf0e0* ref = holder.ref;
        if (--ref->refCount == 0)
            GFx_ASStringNode_ReleaseNode(ref);
    }
    else
    {
        obj->position.x -= other->position.x;
        obj->position.y -= other->position.y;
        obj->position.z -= other->position.z;
    }
}
}   // namespace f4m_1423cf0e0

// @f4 0x1423cf160
// Scaleform::GFx::AS3::Instances::fl_geom::Matrix::deltaTransformPoint   as3_obj_geom_matrix.cpp:273
namespace f4m_1423cf170 {
void fl_geom_Matrix_deltaTransformPoint(void* apThis, void** apOut);

void** fl_geom_Matrix_deltaTransformPoint_2(void* apThis, void** apOut)
{
	*apOut = 0;
	fl_geom_Matrix_deltaTransformPoint(apThis, apOut);
	return apOut;
}
}   // namespace f4m_1423cf170

// @f4 0x1423cf2b0
// Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D::deltaTransformVector   as3_obj_geom_matrix3d.cpp:541
namespace f4m_1423cf2c0 {
void fl_geom_Matrix3D_deltaTransformVector(void* apThis, void** apOut);

void** fl_geom_Matrix3D_deltaTransformVector_2(void* apThis, void** apOut)
{
	*apOut = 0;
	fl_geom_Matrix3D_deltaTransformVector(apThis, apOut);
	return apOut;
}
}   // namespace f4m_1423cf2c0

// @f4 0x1423cf2d0
// Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D::deltaTransformVector   as3_obj_geom_matrix3d.cpp:298
namespace f4m_1423cf2e0 {
extern const void* const DAT_142f0ae30[];

namespace Scaleform
{
namespace Render
{
// src: PC_PDB_2019 0x1423cbfe0
template <class T>
class Point3
{
public:
    Point3() {}
    template <class V> explicit Point3(const V& o) : x(o.x), y(o.y), z(o.z) {}
    Point3(T x, T y, T z) : x(x), y(y), z(z) {}
    T x, y, z;
};

// src: PC_PDB_2019 0x1423cbfe0
template <class T>
class Matrix4x4
{
public:

    Matrix4x4(const Matrix4x4& mat) { Set(&mat.M[0][0], 16); }
    void Set(const T* pVals, int count) { memcpy(M, pVals, count * sizeof(T)); }
    void SetTranslation(const Point3<T>& p) { M[0][3] = p.x; M[1][3] = p.y; M[2][3] = p.z; }
    T& Tx() { return M[0][3]; }
    T& Ty() { return M[1][3]; }
    T& Tz() { return M[2][3]; }

    Point3<T> Transform(const Point3<T>& point) const
    {
        const T x = M[0][0] * point.x + M[0][1] * point.y + M[0][2] * point.z + M[0][3];
        const T y = M[1][0] * point.x + M[1][1] * point.y + M[1][2] * point.z + M[1][3];
        const T z = M[2][0] * point.x + M[2][1] * point.y + M[2][2] * point.z + M[2][3];
        return Point3<T>(x, y, z);
    }

    T M[4][4];
};
}

namespace GFx
{
class DisplayObject;

// src: PC_PDB_2019 0x1421aca00
struct ASStringNode
{
    const char* pData;
    void* pManager;
    ASStringNode* pLower;
    unsigned refCount;

    void ReleaseNode();
};

struct ASString
{
    ASStringNode* pNode;

    ~ASString()
    {
        ASStringNode* node = pNode;
        if (--node->refCount == 0)
            node->ReleaseNode();
    }
};

namespace AS3
{
// src: PC_PDB_2019 0x1420d8800
class VM
{
public:
    enum ErrorID
    {
        NullPointerError = 1009
    };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm);

    private:
        ErrorID id;
        ASString message;
    };

    void ThrowUninitializedError(const Error& error) throw();
};

// src: PC_PDB_2019 0x142080150
class Traits
{
public:
    void* Alloc() const;

    const void* vftable;
    void* pMemoryHeap;
    void* pAllocator;
    void* pCollector;
    unsigned refCount;
    unsigned flags;
    void* pParent;
    void* pConstructor;
    void* pNamespace;
    void* pTypeInfo;
    void* pBindings;
    void* pSlots;
    void* pSlotNames;
    void* pVTable;
    void* pInterfaces;
    void* pDomain;
    void* pScope;
    VM* pVM;
};

namespace InstanceTraits
{
class Traits : public AS3::Traits
{};
}

// src: PC_PDB_2019 0x1420c6790
template <int Stat>
class RefCountBaseGC
{
public:
    void Release() const
    {
        if (refCount & 0x3fffff)
        {
            --refCount;
            ReleaseInternal();
        }
    }

protected:
    const void* vftable;
    void* pNext;
    void* pPrev;
    void* pCollector;
    mutable unsigned refCount;

private:
    void ReleaseInternal() const;
};

// src: PC_PDB_2019 0x1423cf2e0
template <class T>
class SPtr
{
public:
    void Pick(T* object)
    {
        if (object != pObject)
        {
            if (pObject)
            {
                uintptr_t tagged = reinterpret_cast<uintptr_t>(pObject);
                if (tagged & 1)
                    pObject = reinterpret_cast<T*>(tagged - 1);
                else
                    pObject->Release();
            }
            pObject = object;
        }
    }

private:
    T* pObject;
};

namespace Instances
{
namespace fl
{
// src: PC_PDB_2019 0x142166f40
class Object : public RefCountBaseGC<328>
{
protected:
    explicit Object(InstanceTraits::Traits& traits) throw();

public:
    InstanceTraits::Traits* pTraits;
    void* pPrototype;
    void* pDynamicSlots;
};
}

namespace fl_geom
{
// src: PC_PDB_2019 0x1423cf2e0
class Vector3D : public fl::Object
{
public:
    explicit Vector3D(InstanceTraits::Traits& traits) throw()
        : Object(traits)
    {
        vftable = DAT_142f0ae30;
        x = 0.0;
        y = 0.0;
        z = 0.0;
        w = 0.0;
    }

    double x;
    double y;
    double z;
    double w;
};

// src: PC_PDB_2019 0x1423cf2e0
class Matrix3D : public fl::Object
{
public:
    void deltaTransformVector(SPtr<Vector3D>& result, Vector3D* v);

private:
    Render::Matrix4x4<double> mat4;
    DisplayObject* pDispObj;
};

// src: PC_PDB_2019 0x1423cf2e0
void Matrix3D::deltaTransformVector(SPtr<Vector3D>& result, Vector3D* v)
{
    if (!v)
    {
        VM& vm = *pTraits->pVM;
        vm.ThrowUninitializedError(VM::Error(VM::NullPointerError, vm));
        return;
    }

    Render::Point3<double> vp; vp.x = v->x; vp.y = v->y; vp.z = v->z;
    Render::Matrix4x4<double> mat4NoTrans = mat4;
    mat4NoTrans.Tx() = mat4NoTrans.Ty() = mat4NoTrans.Tz() = 0.0;
    const Render::Point3<double> point = mat4NoTrans.Transform(vp);

    InstanceTraits::Traits& traits = *v->pTraits;
    Vector3D* transformed = new (traits.Alloc()) Vector3D(traits);
    transformed->x = point.x;
    transformed->y = point.y;
    transformed->z = point.z;
    result.Pick(transformed);
}
}
}
}
}
}
}   // namespace f4m_1423cf2e0

// @f4 0x1423cf540
// Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D::determinantGet   as3_obj_geom_matrix3d.cpp:122
namespace f4m_1423cf550 {
struct FUN_1423cf550_Part
{
    uint8_t data[8];
};

double Render_Matrix4x4_GetDeterminant(FUN_1423cf550_Part* part);

// Reasoned: writes the value of the part at 0x40.
struct FUN_1423cf550_Owner
{
    void fl_geom_Matrix3D_determinantGet(double* out);

    uint8_t            unk00[0x40];
    FUN_1423cf550_Part part; // 0x40
};

void FUN_1423cf550_Owner::fl_geom_Matrix3D_determinantGet(double* out)
{
    *out = Render_Matrix4x4_GetDeterminant(&part);
}
}   // namespace f4m_1423cf550

// @f4 0x1423cf560
// Scaleform::GFx::AS3::Classes::fl_geom::Point::distance   as3_obj_geom_point.cpp:230
namespace f4m_1423cf570 {
struct Point_1423cf570
{
    uint8_t unk00[0x40];
    double  x; // 0x40
    double  y; // 0x48
};

struct Object_1423cf570
{
    void fl_geom_Point_distance(double* distance, const Point_1423cf570* a, const Point_1423cf570* b);
};

void Object_1423cf570::fl_geom_Point_distance(double* distance, const Point_1423cf570* a, const Point_1423cf570* b)
{
    double dy = a->y - b->y;
    double dx = a->x - b->x;
    *distance = sqrt(dx * dx + dy * dy);
}
}   // namespace f4m_1423cf570

// @f4 0x1423cf5a0
// Scaleform::GFx::AS3::Classes::fl_geom::Vector3D::distance   as3_obj_geom_vector3d.cpp:504
namespace f4m_1423cf5b0 {
// Writes the distance between the double-precision positions (+40) of two points to the result.

struct DoublePoint
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
	uint64_t unk38;  // 38
	double x;        // 40
	double y;        // 48
	double z;        // 50
};

struct PointMath
{
	void fl_geom_Vector3D_distance(double* a_result, const DoublePoint* a_first, const DoublePoint* a_second);
};

void PointMath::fl_geom_Vector3D_distance(double* a_result, const DoublePoint* a_first, const DoublePoint* a_second)
{
	double dy = a_first->y - a_second->y;
	double dx = a_first->x - a_second->x;
	double dz = a_first->z - a_second->z;
	*a_result = sqrt(dx * dx + dy * dy + dz * dz);
}
}   // namespace f4m_1423cf5b0

// @f4 0x1423cf5f0
// Scaleform::GFx::AS3::Instances::fl_geom::Vector3D::dotProduct   as3_obj_geom_vector3d.cpp:238
namespace f4m_1423cf600 {
// Scaleform::GFx::AS3::Instances::fl_geom::Vector3D::dotProduct  // src: PDB 1.10.155

struct ASStringNode_1423cf600
{
	char pad[0x18];
	int RefCount;
};

struct ErrorMessage_1423cf600
{
	ASStringNode_1423cf600* pNode;
};

struct VMError_1423cf600
{
	int ID;
	char pad[4];
	ErrorMessage_1423cf600 Message;
};

struct Traits_1423cf600
{
	char pad[0x80];
	void* pVM;
};

extern "C" {
VMError_1423cf600* VM_Error_ctor(VMError_1423cf600* error, int id, void* pVM);
void AS3_VM_ThrowTypeError(void* pVM, VMError_1423cf600* error);
void GFx_ASStringNode_ReleaseNode(ASStringNode_1423cf600* pNode);
}

struct Vector3D_1423cf600
{
	char pad[0x28];
	Traits_1423cf600* pTraits;
	char pad2[0x10];
	double x;
	double y;
	double z;

	void dotProduct(double* result, Vector3D_1423cf600* a);
};

void Vector3D_1423cf600::dotProduct(double* result, Vector3D_1423cf600* a)
{
	if (!a)
	{
		void* pVM = pTraits->pVM;
		VMError_1423cf600 error;
		VMError_1423cf600* errorPtr = VM_Error_ctor(&error, 0x3f1, pVM);
		AS3_VM_ThrowTypeError(pVM, errorPtr);
		ASStringNode_1423cf600* pNode = error.Message.pNode;
		if (--pNode->RefCount == 0)
			GFx_ASStringNode_ReleaseNode(pNode);
		return;
	}
	*result = a->y * y + a->x * x + a->z * z;
}
}   // namespace f4m_1423cf600

// @f4 0x1423cf680
// Scaleform::GFx::AS3::Instances::fl_geom::Point::equals   as3_obj_geom_point.cpp:89
namespace f4m_1423cf690 {
struct FUN_1423cf690_Shared {
    char unknown0[0x18];
    int32_t count;
};

struct FUN_1423cf690_Message {
    void* unknown0;
    FUN_1423cf690_Shared* data;
};

struct FUN_1423cf690_Machine;

struct FUN_1423cf690_Context {
    char unknown0[0x80];
    FUN_1423cf690_Machine* machine;
};

struct FUN_1423cf690_Value {
    char unknown0[0x28];
    FUN_1423cf690_Context* context;
    char unknown30[0x10];
    double first;
    double second;

    void fl_geom_Point_equals(bool* result, FUN_1423cf690_Value* other);
};

void* VM_Error_ctor(FUN_1423cf690_Message* message, uint32_t code, FUN_1423cf690_Machine* machine);
void AS3_VM_ThrowTypeError(FUN_1423cf690_Machine* machine, void* error);
void GFx_ASStringNode_ReleaseNode(FUN_1423cf690_Shared* data);

// Compares the two values into the result flag; a missing other value raises the script error 0x3f1 instead.
void FUN_1423cf690_Value::fl_geom_Point_equals(bool* result, FUN_1423cf690_Value* other)
{
    if (!other) {
        FUN_1423cf690_Machine* machine = context->machine;
        FUN_1423cf690_Message message;
        AS3_VM_ThrowTypeError(machine, VM_Error_ctor(&message, 0x3f1, machine));
        FUN_1423cf690_Shared* data = message.data;
        if (--data->count == 0) {
            GFx_ASStringNode_ReleaseNode(data);
        }
        return;
    }
    *result = first == other->first && second == other->second;
}
}   // namespace f4m_1423cf690

// @f4 0x1423cf710
// Scaleform::GFx::AS3::Instances::fl_geom::Rectangle::equals   as3_obj_geom_rectangle.cpp:280
namespace f4m_1423cf720 {
// src: PC_PDB_2019 0x1423cf720
namespace Scaleform { namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode();
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    int RefCount; // 0x18
};

class ASString
{
public:
    ~ASString() { pNode->Release(); }
    ASStringNode* pNode;
};

namespace AS3 {

class VM
{
public:
    enum ErrorID { eNullPointerError = 1009 };
    class Error
    {
    public:
        Error(ErrorID id, VM& vm);
        int ID;
        ASString Message;
    };
    void ThrowUninitializedError(const Error& e) throw();
};

class Traits
{
public:
    char pad[0x80];
    VM* pVM; // +0x80
    VM& GetVM() const { return *pVM; }
};

namespace Instances { namespace fl {
class Object
{
public:
    virtual ~Object();
    char pad08[0x20];
    Traits* pTraits; // +0x28
    char pad30[0x10];
    Traits& GetTraits() const { return *pTraits; }
    VM& GetVM() const { return GetTraits().GetVM(); }
};
} }

namespace Instances { namespace fl_geom {

class Point : public fl::Object
{
public:
    double x; // +0x40
    double y; // +0x48
};

class Rectangle : public fl::Object
{
public:
    double height; // +0x40
    double width;  // +0x48
    double x;      // +0x50
    double y;      // +0x58
    void equals(bool& result, Rectangle* toCompare);
    void containsPoint(bool& result, Point* point);
};

void Rectangle::equals(bool& result, Rectangle* toCompare)
{
    if (!toCompare)
    {
        VM& vm = GetVM();
        vm.ThrowUninitializedError(VM::Error(VM::eNullPointerError, vm));
        return;
    }
    result = x == toCompare->x && y == toCompare->y && width == toCompare->width && height == toCompare->height;
}

} }

} } }
}   // namespace f4m_1423cf720

// @f4 0x1423cf860
// Scaleform::GFx::AS3::Instances::fl_geom::PerspectiveProjection::fieldOfViewGet   as3_obj_geom_perspectiveprojection.cpp:119
namespace f4m_1423cf870 {
struct Record_1423cf870
{
    unsigned char unknown[0x50];
    unsigned __int64 value;
};

void fl_geom_PerspectiveProjection_fieldOfViewGet(const Record_1423cf870* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_1423cf870

// @f4 0x1423cf950
// Scaleform::GFx::AS3::Instances::fl_geom::PerspectiveProjection::focalLengthGet   as3_obj_geom_perspectiveprojection.cpp:95
namespace f4m_1423cf960 {
struct Record_1423cf960
{
    unsigned char unknown[0x48];
    unsigned __int64 value;
};

void fl_geom_PerspectiveProjection_focalLengthGet(const Record_1423cf960* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_1423cf960

// @f4 0x1423cfa20
// Scaleform::GFx::AS3::Instances::fl_geom::Transform::getRelativeMatrix3D   as3_obj_geom_transform.cpp:465
namespace f4m_1423cfa30 {
void fl_geom_Transform_getRelativeMatrix3D(void* apThis, void** apOut);

void** fl_geom_Transform_getRelativeMatrix3D_2(void* apThis, void** apOut)
{
	*apOut = 0;
	fl_geom_Transform_getRelativeMatrix3D(apThis, apOut);
	return apOut;
}
}   // namespace f4m_1423cfa30

// @f4 0x1423cfec0
// Scaleform::GFx::AS3::Instances::fl_geom::Matrix::identity   as3_obj_geom_matrix.cpp:192
namespace f4m_1423cfed0 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

class Value;

namespace Instances {
namespace fl_geom {

class Matrix
{
public:
    void identity(const Value& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    double a;
    double b;
    double c;
    double d;
    double tx;
    double ty;
};

// src: STRING "identity" (method of the ActionScript class flash.geom.Matrix)
void Matrix::identity(const Value&)
{
    a = 1.0;
    b = 0.0;
    c = 0.0;
    d = 1.0;
    tx = 0.0;
    ty = 0.0;
}

}
}
}
}
}
}   // namespace f4m_1423cfed0

// @f4 0x1423cff80
// Scaleform::GFx::AS3::Instances::fl_geom::Rectangle::inflate   as3_obj_geom_rectangle.cpp:291
namespace f4m_1423cff90 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

class Value;

namespace Instances {
namespace fl_geom {

class Rectangle
{
public:
    void inflate(const Value& result, double dx, double dy);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    double height;
    double width;
    double x;
    double y;
};

// src: STRING "inflate" (method of the ActionScript class flash.geom.Rectangle)
void Rectangle::inflate(const Value&, double dx, double dy)
{
    x -= dx;
    width += dx * 2.0;
    y -= dy;
    height += dy * 2.0;
}

}
}
}
}
}
}   // namespace f4m_1423cff90

// @f4 0x1423cffd0
// Scaleform::GFx::AS3::Instances::fl_geom::Rectangle::inflatePoint   as3_obj_geom_rectangle.cpp:299
namespace f4m_1423cffe0 {
// src: reasoned name for the two incoming coordinate adjustments.
struct CoordinateUpdate {
    uintptr_t unknown00;
    uintptr_t unknown08;
    uintptr_t unknown10;
    uintptr_t unknown18;
    uintptr_t unknown20;
    uintptr_t unknown28;
    uintptr_t unknown30;
    uintptr_t unknown38;
    double horizontal;
    double vertical;
};

struct UpdateReceiver;

// src: reasoned name for the object that provides the message receiver.
struct UpdateContext {
    uintptr_t unknown00;
    uintptr_t unknown08;
    uintptr_t unknown10;
    uintptr_t unknown18;
    uintptr_t unknown20;
    uintptr_t unknown28;
    uintptr_t unknown30;
    uintptr_t unknown38;
    uintptr_t unknown40;
    uintptr_t unknown48;
    uintptr_t unknown50;
    uintptr_t unknown58;
    uintptr_t unknown60;
    uintptr_t unknown68;
    uintptr_t unknown70;
    uintptr_t unknown78;
    UpdateReceiver* receiver;
};

// src: reasoned name for the state holding the coordinates and offsets.
struct CoordinateState {
    uintptr_t unknown00;
    uintptr_t unknown08;
    uintptr_t unknown10;
    uintptr_t unknown18;
    uintptr_t unknown20;
    UpdateContext* context;
    uintptr_t unknown30;
    uintptr_t unknown38;
    double verticalOffset;
    double horizontalOffset;
    double horizontalRemaining;
    double verticalRemaining;
};

// src: reasoned name for the reference-counted message data.
struct UpdateReference {
    uintptr_t unknown00;
    uintptr_t unknown08;
    uintptr_t unknown10;
    int32_t refCount;
};

// src: reasoned name for the message passed to the receiver.
struct UpdateMessage {
    void* payload;
    UpdateReference* reference;
};

UpdateMessage* VM_Error_ctor(UpdateMessage* message, int32_t id, UpdateReceiver* receiver);
void AS3_VM_ThrowTypeError(UpdateReceiver* receiver, const UpdateMessage* message);
void GFx_ASStringNode_ReleaseNode(UpdateReference* reference);

// src: reasoned name based on the paired coordinate adjustments.
void ApplyCoordinateUpdate(CoordinateState* state, void*, const CoordinateUpdate* update)
{
    if (!update)
    {
        UpdateReceiver* receiver = state->context->receiver;
        UpdateMessage message;
        AS3_VM_ThrowTypeError(receiver, VM_Error_ctor(&message, 1009, receiver));
        UpdateReference* reference = message.reference;
        if (--reference->refCount == 0)
        {
            GFx_ASStringNode_ReleaseNode(reference);
        }
    }
    else
    {
        const double horizontal = update->horizontal;
        const double vertical = update->vertical;
        state->horizontalRemaining -= horizontal;
        state->horizontalOffset += horizontal * 2.0;
        state->verticalRemaining -= vertical;
        state->verticalOffset += vertical * 2.0;
    }
}
}   // namespace f4m_1423cffe0

// @f4 0x1423d0070
// Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D::interpolate   as3_obj_geom_matrix3d.cpp:335
namespace f4m_1423d0080 {
// An engine object with a plain reference count.  src: reasoned name
struct RefObject {
    char pad00[0x18];
    int32_t refCount;  // +0x18
};

// The 16-byte lookup entry the helper fills in: a request id and the object it
// resolved to.  src: reasoned name
struct LookupEntry {
    uint32_t id;         // +0x00
    uint32_t pad04;      // +0x04
    RefObject* object;   // +0x08
};

// The record lookup source, reached from the host object.  src: reasoned name
struct LookupTable {
    char pad00[0x80];
    void* owner;  // +0x80
};

// The object this function is a member of.  src: reasoned name
struct LookupHost {
    char pad00[0x28];
    LookupTable* table;  // +0x28
};

extern "C" LookupEntry* VM_Error_ctor(LookupEntry* entry, uint32_t id, void* owner);
extern "C" void AS3_VM_ThrowError(void* owner, LookupEntry* entry);
extern "C" void GFx_ASStringNode_ReleaseNode(RefObject* object);

// Resolves the table's entry 1001, stores it and releases the temporary
// reference.  src: reasoned name
void fl_geom_Matrix3D_interpolate(LookupHost* self)
{
    void* owner = self->table->owner;
    LookupEntry entry;
    LookupEntry* resolved = VM_Error_ctor(&entry, 0x3e9, owner);
    AS3_VM_ThrowError(owner, resolved);

    RefObject* object = entry.object;
    if (--object->refCount == 0)
        GFx_ASStringNode_ReleaseNode(object);
}
}   // namespace f4m_1423d0080

// @f4 0x1423d01a0
// Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D::interpolateTo   as3_obj_geom_matrix3d.cpp:342
namespace f4m_1423d01b0 {
struct Movie;
struct ValueStorage
{
    void* dispatch;
    void* context;
    void* value;
    uint32_t references;
};
struct MovieValue
{
    uintptr_t value;
    ValueStorage* storage;
};
struct MenuState
{
    uint8_t stateFields[0x80];
    Movie* movie;
};
struct MenuAction
{
    uint8_t actionFields[0x28];
    MenuState* state;
};

MovieValue* VM_Error_ctor(MovieValue*, uint32_t, Movie*);
void AS3_VM_ThrowError(Movie*, MovieValue*);
void GFx_ASStringNode_ReleaseNode(ValueStorage*);

void fl_geom_Matrix3D_interpolateTo(MenuAction* action)
{
    Movie* movie = action->state->movie;
    MovieValue value;
    AS3_VM_ThrowError(movie, VM_Error_ctor(&value, 1001, movie));
    ValueStorage* storage = value.storage;
    if (!--storage->references)
        GFx_ASStringNode_ReleaseNode(storage);
}
}   // namespace f4m_1423d01b0

// @f4 0x1423d06e0
// Scaleform::GFx::AS3::Instances::fl_geom::Matrix::invert   as3_obj_geom_matrix.cpp:199
namespace f4m_1423d06f0 {
// 2x4 affine matrix of doubles (rows: x, y; columns: x, y, z, translation).
struct Matrix2x4d
{
    double M[2][4];

    Matrix2x4d(double v0, double v1, double v2, double v3, double v4, double v5)
    {
        M[0][0] = v0;
        M[0][1] = v1;
        M[0][2] = 0;
        M[0][3] = v2;
        M[1][0] = v3;
        M[1][1] = v4;
        M[1][2] = 0;
        M[1][3] = v5;
    }

    Matrix2x4d& Render_Matrix2x4_SetInverse(const Matrix2x4d& m);
};

// AS3 flash.geom.Matrix instance: a, b, c, d, tx, ty.
struct GeomMatrix
{
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    double a;
    double b;
    double c;
    double d;
    double tx;
    double ty;

    Matrix2x4d GetMatrix() const { return Matrix2x4d(a, c, tx, b, d, ty); }
    void SetMatrix(const Matrix2x4d& m)
    {
        a = m.M[0][0];
        b = m.M[1][0];
        c = m.M[0][1];
        d = m.M[1][1];
        tx = m.M[0][3];
        ty = m.M[1][3];
    }

    void fl_geom_Matrix_invert();
};

// Replaces the matrix with its inverse.
void GeomMatrix::fl_geom_Matrix_invert()
{
    Matrix2x4d m(GetMatrix());
    m.Render_Matrix2x4_SetInverse(GetMatrix());
    SetMatrix(m);
}
}   // namespace f4m_1423d06f0

// @f4 0x1423d07d0
// Scaleform::GFx::AS3::Instances::fl_geom::Rectangle::isEmpty   as3_obj_geom_rectangle.cpp:387
namespace f4m_1423d07e0 {
struct Bounds_1423d07e0 { unsigned char unknown[0x40]; double width, height; };

void fl_geom_Rectangle_isEmpty(const Bounds_1423d07e0* self, bool* result)
{
    *result = self->height <= 0.0 || self->width <= 0.0;
}
}   // namespace f4m_1423d07e0

// @f4 0x1423d07f0
// Scaleform::GFx::AS3::Instances::fl_geom::Rectangle::leftGet   as3_obj_geom_rectangle.cpp:139
namespace f4m_1423d0800 {
struct Record_1423d0800
{
    unsigned char unknown[0x50];
    unsigned __int64 value;
};

void fl_geom_Rectangle_leftGet(const Record_1423d0800* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_1423d0800

// @f4 0x1423d0800
// Scaleform::GFx::AS3::Instances::fl_geom::Rectangle::leftSet   as3_obj_geom_rectangle.cpp:145
namespace f4m_1423d0810 {
struct Bounds_1423d0810 { unsigned char unknown[0x48]; double extent; double position; };

void fl_geom_Rectangle_leftSet(Bounds_1423d0810* self, void*, double position)
{
    double old = self->position;
    self->position = position;
    self->extent += old - position;
}
}   // namespace f4m_1423d0810

// @f4 0x1423d0820
// Scaleform::GFx::AS3::Instances::fl_geom::Point::lengthGet   as3_obj_geom_point.cpp:62
namespace f4m_1423d0830 {
// The square root.  src: reasoned name
extern "C" double sqrt(double aValue);

// The measured object.  src: reasoned name
struct Self
{
    char pad000[0x40];
    double m_d40;  // 0x40
    double m_d48;  // 0x48
};

// Reports the length of the two components.
// src: reasoned name
void fl_geom_Point_lengthGet(Self* self, double* out)
{
    *out = sqrt(self->m_d40 * self->m_d40 + self->m_d48 * self->m_d48);
}
}   // namespace f4m_1423d0830

// @f4 0x1423d0850
// Scaleform::GFx::AS3::Instances::fl_geom::Vector3D::lengthGet   as3_obj_geom_vector3d.cpp:103
namespace f4m_1423d0860 {
extern "C" double sqrt_f(double value);

struct FUN_1423d0860_Struct {
    uint64_t unk00[8];
    double x;
    double y;
    double z;
};

extern "C" void fl_geom_Vector3D_lengthGet(FUN_1423d0860_Struct* self, double* out)
{
    double y = self->y;
    double x = self->x;
    double z = self->z;
    *out = sqrt_f(x * x + y * y + z * z);
}
}   // namespace f4m_1423d0860

// @f4 0x1423d0890
// Scaleform::GFx::AS3::Instances::fl_geom::Vector3D::lengthSquaredGet   as3_obj_geom_vector3d.cpp:109
namespace f4m_1423d08a0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_1423d08a0;
struct Object2_1423d08a0;

struct Object_1423d08a0
{
    uint8_t pad0[0x40];
    double m40; // +0x40
    double m48; // +0x48
    double m50; // +0x50
};

struct Object2_1423d08a0
{
    double m0; // +0x0
};


double fl_geom_Vector3D_lengthSquaredGet(Object_1423d08a0* apArg1, Object2_1423d08a0* apArg2)
{
    double value = apArg1->m48 * apArg1->m48;
    apArg2->m0 = ((apArg1->m40 * apArg1->m40) + (apArg1->m48 * apArg1->m48)) + (apArg1->m50 * apArg1->m50);
    return value;
}
}   // namespace f4m_1423d08a0

// @f4 0x1423d08c0
// Scaleform::GFx::AS3::Instances::fl_geom::Transform::matrix3DGet   as3_obj_geom_transform.cpp:447
namespace f4m_1423d08d0 {
struct Self;
struct Result;
void fl_geom_Transform_matrix3DGet(Self* self, Result** out);

// Clears the out pointer, lets the helper fill it, and returns it.
Result** fl_geom_Transform_matrix3DGet_2(Self* self, Result** out)
{
    *out = 0;
    fl_geom_Transform_matrix3DGet(self, out);
    return out;
}
}   // namespace f4m_1423d08d0

// @f4 0x1423d0e90
// Scaleform::GFx::AS3::Instances::fl_geom::Transform::matrixGet   as3_obj_geom_transform.cpp:441
namespace f4m_1423d0ea0 {
struct Self;
struct Result;
void fl_geom_Transform_matrixGet(Self* self, Result** out);

// Clears the out pointer, lets the helper fill it, and returns it.
Result** fl_geom_Transform_matrixGet_2(Self* self, Result** out)
{
    *out = 0;
    fl_geom_Transform_matrixGet(self, out);
    return out;
}
}   // namespace f4m_1423d0ea0

// @f4 0x1423d1410
// Scaleform::GFx::AS3::Instances::fl_geom::Vector3D::nearEquals   as3_obj_geom_vector3d.cpp:275
namespace f4m_1423d1420 {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    char pad00[0x18];
    unsigned int RefCount; // +0x18
    void ReleaseNode();
};

class ASString {
public:
    ASStringNode* pNode;
    ~ASString() {
        ASStringNode* n = pNode;
        if (--n->RefCount == 0) {
            n->ReleaseNode();
        }
    }
};

namespace AS3 {

class VM {
public:
    enum ErrorID {
        eNullPointerError = 0x3f1
    };

    class Error {
    public:
        int ID;
        int pad04;
        ASString Message;

        Error(ErrorID id, VM& vm) throw();
    };

    void ThrowUninitializedError(const Error& e) throw();
};

static inline double Abs_1423d1420(double v) {
    if (v < 0.0) {
        v = -v;
    }
    return v;
}

class Vector3D {
public:
    char pad00[0x28];
    char* pTraits; // +0x28
    char pad30[0x10];
    double x;      // +0x40
    double y;      // +0x48
    double z;      // +0x50
    double w;      // +0x58

    void nearEquals_1423d1420(bool& result, Vector3D* toCompare, double tolerance, bool allFour);
};

void Vector3D::nearEquals_1423d1420(bool& result, Vector3D* toCompare, double tolerance, bool allFour) {
    if (!toCompare) {
        VM* vm = *reinterpret_cast<VM**>(pTraits + 0x80);
        vm->ThrowUninitializedError(VM::Error(VM::eNullPointerError, *vm));
        return;
    }
    result = (Abs_1423d1420(x - toCompare->x) < tolerance) &&
             (Abs_1423d1420(y - toCompare->y) < tolerance) &&
             (Abs_1423d1420(z - toCompare->z) < tolerance);
    if (allFour) {
        result = result && (Abs_1423d1420(w - toCompare->w) < tolerance);
    }
}

}
}
}
}   // namespace f4m_1423d1420

// @f4 0x1423d1510
// Scaleform::GFx::AS3::Instances::fl_geom::Vector3D::negate   as3_obj_geom_vector3d.cpp:288
namespace f4m_1423d1520 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

class Value;

namespace Instances {
namespace fl_geom {

class Vector3D
{
public:
    void negate(const Value& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    double x;
    double y;
    double z;
    double w;
};

// src: STRING "negate" (method of the ActionScript class flash.geom.Vector3D)
void Vector3D::negate(const Value&)
{
    x = -x;
    y = -y;
    z = -z;
}

}
}
}
}
}
}   // namespace f4m_1423d1520

// @f4 0x1423d1550
// Scaleform::GFx::AS3::Instances::fl_geom::Point::normalize   as3_obj_geom_point.cpp:99
namespace f4m_1423d1560 {
extern "C" double sqrt(double);

struct VectorState_1423d1560 {
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
    uint64_t unk20; 
    uint64_t unk28; 
    uint64_t unk30; 
    uint64_t unk38; 
    double x;       
    double y;       
};

void fl_geom_Point_normalize(VectorState_1423d1560* state, double reservedA, double scale)
{
    double vx = state->x;
    if (vx == 0.0 && state->y == 0.0)
    {
        state->x = 0.0;
        state->y = 0.0;
        return;
    }

    double vy = state->y;
    double length = sqrt(vx * vx + vy * vy);
    double numerators[2] = { vx * scale, vy * scale };
    double results[2] = { numerators[0] / length, numerators[1] / length };
    state->y = results[1];
    state->x = results[0];
}
}   // namespace f4m_1423d1560

// @f4 0x1423d1600
// Scaleform::GFx::AS3::Instances::fl_geom::Vector3D::normalize   as3_obj_geom_vector3d.cpp:297
namespace f4m_1423d1610 {
double sqrt_f(double, double, double);

void fl_geom_Vector3D_normalize(uint64_t arg1, uint64_t arg2)
{
    const double value1 = *reinterpret_cast<const double*>(arg1 + 0x48);
    const double value2 = *reinterpret_cast<const double*>(arg1 + 0x40);
    const double value3 = *reinterpret_cast<const double*>(arg1 + 0x50);
    const double callResult1 = sqrt_f((((value2 * value2) + (value1 * value1)) + (value3 * value3)), (value1 * value1), (value3 * value3));
    *reinterpret_cast<double*>(arg2) = callResult1;
    const double value6 = *reinterpret_cast<const double*>(arg1 + 0x40);
    const double value7 = *reinterpret_cast<const double*>(arg1 + 0x48);
    *reinterpret_cast<double*>(arg1 + 0x40) = (value6 / callResult1);
    const double value9 = *reinterpret_cast<const double*>(arg2);
    const double value10 = *reinterpret_cast<const double*>(arg1 + 0x50);
    *reinterpret_cast<double*>(arg1 + 0x48) = (value7 / value9);
    const double value12 = *reinterpret_cast<const double*>(arg2);
    *reinterpret_cast<double*>(arg1 + 0x50) = (value10 / value12);
    return;
}
}   // namespace f4m_1423d1610

// @f4 0x1423d1680
// Scaleform::GFx::AS3::Instances::fl_geom::Point::offset   as3_obj_geom_point.cpp:116
namespace f4m_1423d1690 {
struct Point_1423d1690 { unsigned char unknown[0x40]; double x, y; };

void fl_geom_Point_offset(Point_1423d1690* self, void*, double dx, double dy)
{
    self->x += dx;
    self->y += dy;
}
}   // namespace f4m_1423d1690

// @f4 0x1423d16a0
// Scaleform::GFx::AS3::Instances::fl_geom::Rectangle::offset   as3_obj_geom_rectangle.cpp:398
namespace f4m_1423d16b0 {
struct Point_1423d16b0 { unsigned char unknown[0x50]; double x, y; };

void fl_geom_Rectangle_offset(Point_1423d16b0* self, void*, double dx, double dy)
{
    self->x += dx;
    self->y += dy;
}
}   // namespace f4m_1423d16b0

// @f4 0x1423d16c0
// Scaleform::GFx::AS3::Instances::fl_geom::Rectangle::offsetPoint   as3_obj_geom_rectangle.cpp:406
namespace f4m_1423d16d0 {
struct ScriptVM;

struct ScriptTraits
{
    void* dispatch;
    uint32_t references;
    uint32_t attributes;
    void* collector;
    void* objectType;
    void* baseType;
    void* parentType;
    void* namespaceName;
    void* typeName;
    void* slots;
    void* methods;
    void* interfaces;
    void* constructor;
    void* prototype;
    void* classInfo;
    void* instanceInfo;
    void* applicationDomain;
    ScriptVM* vm;
};

struct ScriptObject
{
    void* methods;
    uint32_t references;
    uint32_t flags;
    void* collector;
    void* propertyTable;
    void* prototype;
    ScriptTraits* traits;
    void* dynamicSlots;
    void* nativeData;
};

struct ScriptPoint : ScriptObject
{
    double x;
    double y;
};

struct StringNode
{
    const char* text;
    void* manager;
    StringNode* lowerCase;
    uint32_t references;
};

struct ScriptError
{
    int32_t code;
    StringNode* message;
};

void GFx_ASStringNode_ReleaseNode(StringNode* message);
ScriptError* VM_Error_ctor(ScriptError* error, int32_t code, ScriptVM* vm);
void AS3_VM_ThrowTypeError(ScriptVM* vm, const ScriptError* error);

struct ScriptPosition : ScriptObject
{
    double width;
    double height;
    double x;
    double y;

    void fl_geom_Rectangle_offsetPoint(void*, const ScriptPoint* point);
};

void ScriptPosition::fl_geom_Rectangle_offsetPoint(void*, const ScriptPoint* point)
{
    if (!point)
    {
        ScriptVM* vm = traits->vm;
        ScriptError error;
        AS3_VM_ThrowTypeError(vm, VM_Error_ctor(&error, 1009, vm));
        StringNode* message = error.message;
        if (--message->references == 0)
            GFx_ASStringNode_ReleaseNode(message);
    }
    else
    {
        x = point->x + x;
        y = point->y + y;
    }
}
}   // namespace f4m_1423d16d0

// @f4 0x1423d1740
// Scaleform::GFx::AS3::Instances::fl_geom::Transform::perspectiveProjectionGet   as3_obj_geom_transform.cpp:453
namespace f4m_1423d1750 {
struct Self;
struct Result;
void fl_geom_Transform_perspectiveProjectionGet(Self* self, Result** out);

// Clears the out pointer, lets the helper fill it, and returns it.
Result** fl_geom_Transform_perspectiveProjectionGet_2(Self* self, Result** out)
{
    *out = 0;
    fl_geom_Transform_perspectiveProjectionGet(self, out);
    return out;
}
}   // namespace f4m_1423d1750

// @f4 0x1423d1d40
// Scaleform::GFx::AS3::Instances::fl_geom::Transform::pixelBoundsGet   as3_obj_geom_transform.cpp:459
namespace f4m_1423d1d50 {
struct Self;
struct Result;
void fl_geom_Transform_pixelBoundsGet(Self* self, Result** out);

// Clears the out pointer, lets the helper fill it, and returns it.
Result** fl_geom_Transform_pixelBoundsGet_2(Self* self, Result** out)
{
    *out = 0;
    fl_geom_Transform_pixelBoundsGet(self, out);
    return out;
}
}   // namespace f4m_1423d1d50

// @f4 0x1423d2490
// Scaleform::GFx::AS3::Classes::fl_geom::Point::polar   as3_obj_geom_point.cpp:244
namespace f4m_1423d24a0 {
struct Value_1423d24a0;
void AS3_Value_ReleaseWeakRef(Value_1423d24a0* v) throw();
void AS3_Value_ReleaseInternal(Value_1423d24a0* v) throw();

struct Value_1423d24a0
{
    uint32_t flags;         // 0x00
    void* object;           // 0x08
    double number;          // 0x10
    void* pad;              // 0x18

    static bool IsHeap(uint32_t f) { return ((f >> 9) & 1) != 0; }
    void Init() { flags = 4; object = 0; }
    void Destroy()
    {
        uint32_t f = flags;
        int type = f & 0x1f;
        if ((int8_t)9 < type)
        {
            if (IsHeap(f)) AS3_Value_ReleaseWeakRef(this); else AS3_Value_ReleaseInternal(this);
        }
    }
};

struct Dummy_1423d24a0
{
    void* p;
};

struct Holder_1423d24a0
{
    char pad0[0x80];
    void* holder;           // 0x80
};

struct Owner_1423d24a0
{
    char pad0[0x28];
    Holder_1423d24a0* movie;    // 0x28
};

void AS3_VM_constructBuiltinObject(void* holder, Dummy_1423d24a0* result, void* out, const char* name, uint32_t count, Value_1423d24a0* args) throw();

void fl_geom_Point_polar(Owner_1423d24a0* self, void* out, double scale, double angle)
{
    Value_1423d24a0 args[2];
    args[0].Init();
    double x = cos(angle) * scale;
    args[0].number = x;
    args[1].Init();
    args[1].number = sin(angle) * scale;
    Dummy_1423d24a0 result;
    AS3_VM_constructBuiltinObject(self->movie->holder, &result, out, "flash.geom.Point", 2, args);
    Value_1423d24a0* p = args + 2;
    for (int i = 1; i >= 0; --i)
    {
        --p;
        p->Destroy();
    }
}
}   // namespace f4m_1423d24a0

// @f4 0x1423d2590
// Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D::positionGet   as3_obj_geom_matrix3d.cpp:523
namespace f4m_1423d25a0 {
struct Self;
struct Result;
void fl_geom_Matrix3D_positionGet(Self* self, Result** out);

// Clears the out pointer, lets the helper fill it, and returns it.
Result** fl_geom_Matrix3D_positionGet_2(Self* self, Result** out)
{
    *out = 0;
    fl_geom_Matrix3D_positionGet(self, out);
    return out;
}
}   // namespace f4m_1423d25a0

// @f4 0x1423d31e0
// Scaleform::GFx::AS3::Instances::fl_geom::Vector3D::project   as3_obj_geom_vector3d.cpp:306
namespace f4m_1423d31f0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_1423d31f0;

struct Object_1423d31f0
{
    uint8_t pad0[0x40];
    double m40; // +0x40
    double m48; // +0x48
    double m50; // +0x50
    double m58; // +0x58
};


double fl_geom_Vector3D_project(Object_1423d31f0* apArg1)
{
    double value = apArg1->m58;
    double value2 = apArg1->m48 / apArg1->m58;
    apArg1->m40 = apArg1->m40 / apArg1->m58;
    double value3 = apArg1->m50;
    apArg1->m48 = value2;
    apArg1->m50 = value3 / value;
    return value3 / value;
}
}   // namespace f4m_1423d31f0

// @f4 0x1423d3210
// Scaleform::GFx::AS3::Instances::fl_geom::PerspectiveProjection::projectionCenterGet   as3_obj_geom_perspectiveprojection.cpp:174
namespace f4m_1423d3220 {
struct Self;
struct Result;
void fl_geom_PerspectiveProjection_projectionCenterGet(Self* self, Result** out);

// Clears the out pointer, lets the helper fill it, and returns it.
Result** fl_geom_PerspectiveProjection_projectionCenterGet_2(Self* self, Result** out)
{
    *out = 0;
    fl_geom_PerspectiveProjection_projectionCenterGet(self, out);
    return out;
}
}   // namespace f4m_1423d3220

// @f4 0x1423d3230
// Scaleform::GFx::AS3::Instances::fl_geom::PerspectiveProjection::projectionCenterGet   as3_obj_geom_perspectiveprojection.cpp:76
namespace f4m_1423d3240 {
extern "C" void AS3_Value_ReleaseInternal(void* object);
extern "C" void AS3_Value_ReleaseWeakRef(void* object);
extern "C" void AS3_SPtr_SetPtr(void* destination, void* source);

// A reference-counted value passed to and returned from the query.
struct LocalValue {
    union {
        uint64_t typeAndFlags;
        uint32_t type;
    };
    void* value;
    union {
        void* pointer;
        double number;
    } extra;
    void* extension;
};

struct DispatchObject {
    void** vtable;
};

struct Bridge {
    char reserved[0x390];
    DispatchObject* manager;
};

struct Subsystem {
    char reserved[0x80];
    Bridge* bridge;
};

struct SourceObject {
    char reserved[0x28];
    Subsystem* subsystem;
    char gap[0x10];
    float first;
    float second;
};

typedef void (*QueryFn)(void*, LocalValue*, uint32_t, LocalValue*, bool);

void fl_geom_PerspectiveProjection_projectionCenterGet(SourceObject* self, void* destination) {
    LocalValue inputs[2];
    LocalValue result;
    inputs[0].type = 4;
    inputs[0].value = nullptr;
    inputs[0].extra.number = (double)self->first;
    inputs[1].type = 4;
    inputs[1].value = nullptr;
    inputs[1].extra.number = (double)self->second;
    result.type = 0;
    result.value = nullptr;

    DispatchObject* manager = self->subsystem->bridge->manager;
    ((QueryFn)manager->vtable[12])(manager, &result, 2, inputs, true);
    AS3_SPtr_SetPtr(destination, result.extra.pointer);

    uint32_t kind = result.type;
    if ((int)(kind & 0x1f) > 9) {
        uint8_t selected = (uint8_t)(kind >> 9);
        if (selected & 1)
            AS3_Value_ReleaseWeakRef(&result);
        else
            AS3_Value_ReleaseInternal(&result);
    }

    LocalValue* item = inputs + 2;
    for (int i = 1; i >= 0; --i) {
        --item;
        uint32_t k = item->type;
        if ((int)(k & 0x1f) > 9) {
            uint8_t selected = (uint8_t)(k >> 9);
            if (selected & 1)
                AS3_Value_ReleaseWeakRef(item);
            else
                AS3_Value_ReleaseInternal(item);
        }
    }
}
}   // namespace f4m_1423d3240

// @f4 0x1423d3330
// Scaleform::GFx::AS3::Instances::fl_geom::PerspectiveProjection::projectionCenterSet   as3_obj_geom_perspectiveprojection.cpp:85
namespace f4m_1423d3340 {
namespace Scaleform {
namespace Render {
template<class T> class Point {
public:
    T x, y;
    Point(T x, T y) : x(x), y(y) {}
    Point(const Point& p) : x(p.x), y(p.y) {}
};
}
namespace GFx {
class DisplayObjectBase {
private:
    virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
    virtual void slot4(); virtual void slot5(); virtual void slot6(); virtual void slot7();
    virtual void slot8(); virtual void slot9(); virtual void slot10(); virtual void slot11();
    virtual void slot12(); virtual void slot13(); virtual void slot14(); virtual void slot15();
    virtual void slot16(); virtual void slot17(); virtual void slot18(); virtual void slot19();
    virtual void slot20(); virtual void slot21(); virtual void slot22(); virtual void slot23();
    virtual void slot24(); virtual void slot25(); virtual void slot26(); virtual void slot27();
    virtual void slot28(); virtual void slot29(); virtual void slot30(); virtual void slot31();
    virtual void slot32(); virtual void slot33(); virtual void slot34(); virtual void slot35();
    virtual void slot36(); virtual void slot37(); virtual void slot38(); virtual void slot39();
    virtual void slot40(); virtual void slot41(); virtual void slot42();
public:
    virtual void SetProjectionCenter(Render::Point<float> center);
};
class DisplayObject : public DisplayObjectBase {};
namespace AS3 {
class Value;
namespace Instances {
namespace fl { class Object { unsigned char objectState[64]; }; }
namespace fl_geom {
class Point : public fl::Object { public: double x, y; };
class PerspectiveProjection : public fl::Object {
    Render::Point<float> projectionCenter;
    double focalLength, fieldOfView;
    DisplayObject* pDispObj;
public:
    void projectionCenterSet(const Value& result, Point* value);
};

// src: PC_PDB_2019 0x1423d3340
void PerspectiveProjection::projectionCenterSet(const Value&, Point* value)
{
    projectionCenter.x = static_cast<float>(value->x);
    projectionCenter.y = static_cast<float>(value->y);
    if (pDispObj) {
        Render::Point<float> twips = projectionCenter;
        twips.x *= 20.0f;
        twips.y *= 20.0f;
        pDispObj->SetProjectionCenter(twips);
    }
}
} } } } }
}   // namespace f4m_1423d3340

// @f4 0x1423d33a0
// Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D::rawDataGet   as3_obj_geom_matrix3d.cpp:529
namespace f4m_1423d33b0 {
struct Self;
struct Result;
void fl_geom_Matrix3D_rawDataGet(Self* self, Result** out);

// Clears the out pointer, lets the helper fill it, and returns it.
Result** fl_geom_Matrix3D_rawDataGet_2(Self* self, Result** out)
{
    *out = 0;
    fl_geom_Matrix3D_rawDataGet(self, out);
    return out;
}
}   // namespace f4m_1423d33b0

// @f4 0x1423d3a50
// Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D::recompose   as3_obj_geom_matrix3d.cpp:448
namespace f4m_1423d3a60 {
struct Shared_1423d3a60
{
    char pad00[0x18];
    int refCount;               // 0x18
};

struct Result_1423d3a60
{
    void* first;                // 0x00
    Shared_1423d3a60* shared;   // 0x08
};

struct Target_1423d3a60
{
    char pad00[0x80];
    void* handle;               // 0x80
};

struct Owner_1423d3a60
{
    void fl_geom_Matrix3D_recompose();

    char pad00[0x28];
    Target_1423d3a60* target;   // 0x28
};

Result_1423d3a60* VM_Error_ctor(Result_1423d3a60* out, uint32_t id, void* handle) throw();
void AS3_VM_ThrowError(void* handle, Result_1423d3a60* result) throw();
void GFx_ASStringNode_ReleaseNode(Shared_1423d3a60* shared) throw();

void Owner_1423d3a60::fl_geom_Matrix3D_recompose()
{
    void* h = target->handle;
    Result_1423d3a60 result;
    AS3_VM_ThrowError(h, VM_Error_ctor(&result, 0x3e9, h));
    Shared_1423d3a60* shared = result.shared;
    if (--shared->refCount == 0)
        GFx_ASStringNode_ReleaseNode(shared);
}
}   // namespace f4m_1423d3a60

// @f4 0x1423d3aa0
// Scaleform::GFx::AS3::Instances::fl_geom::Rectangle::rightGet   as3_obj_geom_rectangle.cpp:154
namespace f4m_1423d3ab0 {
struct Record_1423d3ab0 { unsigned char unknown[0x48]; double origin; double extent; };

void fl_geom_Rectangle_rightGet(const Record_1423d3ab0* self, double* result)
{
    *result = self->origin + self->extent;
}
}   // namespace f4m_1423d3ab0

// @f4 0x1423d3ab0
// Scaleform::GFx::AS3::Instances::fl_geom::Rectangle::rightSet   as3_obj_geom_rectangle.cpp:160
namespace f4m_1423d3ac0 {
struct Record_1423d3ac0 { unsigned char unknown[0x48]; double value; double offset; };

void fl_geom_Rectangle_rightSet(Record_1423d3ac0* self, void*, double value)
{
    self->value = value - self->offset;
}
}   // namespace f4m_1423d3ac0

// @f4 0x1423d3ac0
// Scaleform::GFx::AS3::Instances::fl_geom::Matrix::rotate   as3_obj_geom_matrix.cpp:208
namespace f4m_1423d3ad0 {
// src: reasoned name unknown; kept as the placeholder.
// Applies a transform to the object's 3x2 double matrix through a 2x4 working copy.

struct Matrix2x4_1423d3ad0
{
    double m[2][4];
};

void Render_Matrix2x4_AppendRotation(Matrix2x4_1423d3ad0* matrix, double amount);

struct Object1423d3ad0
{
    uint8_t unk00[0x40];
    double m[3][2];

    void fl_geom_Matrix_rotate(void* unused, double amount);
};

void Object1423d3ad0::fl_geom_Matrix_rotate(void* unused, double amount)
{
    Matrix2x4_1423d3ad0 work;
    work.m[0][0] = m[0][0];
    work.m[0][1] = m[1][0];
    work.m[0][2] = 0.0;
    work.m[0][3] = m[2][0];
    work.m[1][0] = m[0][1];
    work.m[1][1] = m[1][1];
    work.m[1][2] = 0.0;
    work.m[1][3] = m[2][1];
    Render_Matrix2x4_AppendRotation(&work, amount);
    m[0][0] = work.m[0][0];
    m[0][1] = work.m[1][0];
    m[1][0] = work.m[0][1];
    m[1][1] = work.m[1][1];
    m[2][0] = work.m[0][3];
    m[2][1] = work.m[1][3];
}
}   // namespace f4m_1423d3ad0

// @f4 0x1423d3b70
// Scaleform::GFx::AS3::Instances::fl_geom::Matrix::scale   as3_obj_geom_matrix.cpp:217
namespace f4m_1423d3b80 {
namespace Scaleform
{
	namespace Render
	{
		template <class T>
		class Matrix2x4
		{
		public:
			T M[2][4];

			Matrix2x4(T sx, T shx, T tx, T shy, T sy, T ty)
			{
				M[0][0] = sx;  M[0][1] = shx; M[0][2] = 0; M[0][3] = tx;
				M[1][0] = shy; M[1][1] = sy;  M[1][2] = 0; M[1][3] = ty;
			}

			void AppendScaling(T sx, T sy)
			{
				M[0][0] *= sx; M[0][1] *= sx; M[0][2] *= sx; M[0][3] *= sx;
				M[1][0] *= sy; M[1][1] *= sy; M[1][2] *= sy; M[1][3] *= sy;
			}
		};
	}

	namespace GFx
	{
		namespace AS3
		{
			class Value;

			namespace Instances
			{
				namespace fl
				{
					class Object
					{
					public:
						char pad00[0x40];
					};
				}

				namespace fl_geom
				{
					class Matrix : public fl::Object
					{
					public:
						double a;    // 40
						double b;    // 48
						double c;    // 50
						double d;    // 58
						double tx;   // 60
						double ty;   // 68

						Render::Matrix2x4<double> GetMatrixF() const
						{
							return Render::Matrix2x4<double>(a, c, tx, b, d, ty);
						}

						void SetMatrix(const Render::Matrix2x4<double>& m)
						{
							a = m.M[0][0];
							b = m.M[1][0];
							c = m.M[0][1];
							d = m.M[1][1];
							tx = m.M[0][3];
							ty = m.M[1][3];
						}

						void scale(const Value& result, double sx, double sy);
					};
				}
			}
		}
	}
}

// src: PC_PDB_2019 0x1423d3b80
void Scaleform::GFx::AS3::Instances::fl_geom::Matrix::scale(const Value& result, double sx, double sy)
{
	Render::Matrix2x4<double> m = GetMatrixF();
	m.AppendScaling(sx, sy);
	SetMatrix(m);
}
}   // namespace f4m_1423d3b80

// @f4 0x1423d3bf0
// Scaleform::GFx::AS3::Instances::fl_geom::Vector3D::scaleBy   as3_obj_geom_vector3d.cpp:315
namespace f4m_1423d3c00 {
namespace Scaleform {
namespace GFx {

namespace AS3 {

class Value;

namespace Instances {
namespace fl_geom {

class Vector3D
{
public:
    void scaleBy(const Value& result, double factor);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    double x;
    double y;
    double z;
    double w;
};

// src: STRING "scaleBy" (method of the ActionScript class flash.geom.Vector3D)
void Vector3D::scaleBy(const Value&, double factor)
{
    x *= factor;
    y *= factor;
    z *= factor;
}

}
}
}
}
}
}   // namespace f4m_1423d3c00

// @f4 0x1423d3c20
// Scaleform::GFx::AS3::Instances::fl_geom::Rectangle::setEmpty   as3_obj_geom_rectangle.cpp:418
namespace f4m_1423d3c30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_geom_Rectangle_setEmpty()
{
}
}   // namespace f4m_1423d3c30

// @f4 0x1423d3c30
// Scaleform::GFx::AS3::Instances::fl_geom::Rectangle::sizeGet   as3_obj_geom_rectangle.cpp:489
namespace f4m_1423d3c40 {
struct Self;
struct Result;
void fl_geom_Rectangle_sizeGet(Self* self, Result** out);

// Clears the out pointer, lets the helper fill it, and returns it.
Result** fl_geom_Rectangle_sizeGet_2(Self* self, Result** out)
{
    *out = 0;
    fl_geom_Rectangle_sizeGet(self, out);
    return out;
}
}   // namespace f4m_1423d3c40

// @f4 0x1423d3c50
// Scaleform::GFx::AS3::Instances::fl_geom::Rectangle::sizeGet   as3_obj_geom_rectangle.cpp:167
namespace f4m_1423d3c60 {
struct Value_1423d3c60;
void AS3_Value_ReleaseWeakRef(Value_1423d3c60* v) throw();
void AS3_Value_ReleaseInternal(Value_1423d3c60* v) throw();

struct Value_1423d3c60
{
    uint32_t flags;         // 0x00
    void* object;           // 0x08
    double number;          // 0x10
    void* pad;              // 0x18

    static bool IsHeap(uint32_t f) { return ((f >> 9) & 1) != 0; }
    void Init() { flags = 4; object = 0; }
    void Destroy()
    {
        uint32_t f = flags;
        int type = f & 0x1f;
        if ((int8_t)9 < type)
        {
            if (IsHeap(f)) AS3_Value_ReleaseWeakRef(this); else AS3_Value_ReleaseInternal(this);
        }
    }
};

struct Dummy_1423d3c60
{
    void* p;
};

struct Holder_1423d3c60
{
    char pad0[0x80];
    void* holder;           // 0x80
};

struct Rectangle_1423d3c60
{
    char pad0[0x28];
    Holder_1423d3c60* movie;    // 0x28
    char pad30[0x10];
    double height;              // 0x40
    double width;               // 0x48

    void fl_geom_Rectangle_sizeGet(void* result);
};

void AS3_VM_constructBuiltinObject(void* holder, Dummy_1423d3c60* result, void* out, const char* name, uint32_t count, Value_1423d3c60* args) throw();

void Rectangle_1423d3c60::fl_geom_Rectangle_sizeGet(void* out)
{
    Value_1423d3c60 args[2];
    args[0].Init();
    args[0].number = width;
    args[1].Init();
    args[1].number = height;
    Dummy_1423d3c60 result;
    AS3_VM_constructBuiltinObject(movie->holder, &result, out, "flash.geom.Point", 2, args);
    Value_1423d3c60* p = args + 2;
    for (int i = 1; i >= 0; --i)
    {
        --p;
        p->Destroy();
    }
}
}   // namespace f4m_1423d3c60

// @f4 0x1423d3d10
// Scaleform::GFx::AS3::Instances::fl_geom::Rectangle::sizeSet   as3_obj_geom_rectangle.cpp:174
namespace f4m_1423d3d20 {
namespace Scaleform { namespace GFx {

// A reference-counted string node.  src: PC_PDB_2019
class ASStringNode
{
public:
    void ReleaseNode();
    char m_pad000[0x18];
    int m_iRefCount;   // 0x18
};

namespace AS3 {

// A script value.  src: PC_PDB_2019
class Value
{
public:
    uint32_t Flags;                  // 0x00
    uint32_t m_pad004;               // 0x04
    GFx::ASStringNode* m_pStringNode; // 0x08
    char m_pad010[0x10];             // 0x10
};

class VM
{
public:
    // src: reasoned
    enum ErrorID
    {
        kUninitializedProperty = 0x3f1
    };

    class Error
    {
    public:
        Error(ErrorID eID, VM& arVM) throw();
        ~Error() throw()
        {
            GFx::ASStringNode* pNode = m_pMessage;
            if (--pNode->m_iRefCount == 0)
                pNode->ReleaseNode();
        }

        ErrorID eID;                    // 0x00
        uint32_t m_pad004;              // 0x04
        GFx::ASStringNode* m_pMessage;  // 0x08
    };

    void ThrowUninitializedError(Error const& arError) throw();
};

namespace Instances {

// Per-instance script traits.  src: reasoned
struct Traits
{
    char m_pad000[0x80];
    VM* m_pVM;   // 0x80
};

class Object
{
public:
    char m_pad000[0x28];
    Traits* m_pTraits;   // 0x28
    char m_pad030[0x10];

    VM& GetVM() const { return *m_pTraits->m_pVM; }
};

namespace fl_geom {

class Point : public Object
{
public:
    double x;   // 0x40
    double y;   // 0x48
};

class Rectangle : public Object
{
public:
    double height;   // 0x40
    double width;    // 0x48
    double x;        // 0x50
    double y;        // 0x58

    void sizeSet(Value const& result, Point* value);
};

}}}}}

// src: PC_PDB_2019 0x1423d3d20
void Scaleform::GFx::AS3::Instances::fl_geom::Rectangle::sizeSet(
    Scaleform::GFx::AS3::Value const& result,
    Scaleform::GFx::AS3::Instances::fl_geom::Point* value)
{
    if (value == NULL)
    {
        Scaleform::GFx::AS3::VM& vm = GetVM();
        vm.ThrowUninitializedError(
            Scaleform::GFx::AS3::VM::Error(
                Scaleform::GFx::AS3::VM::kUninitializedProperty, vm));
        return;
    }

    width = value->x;
    height = value->y;
}
}   // namespace f4m_1423d3d20

// @f4 0x1423d3ea0
// Scaleform::GFx::AS3::Instances::fl_geom::Vector3D::subtract   as3_obj_geom_vector3d.cpp:324
namespace f4m_1423d3eb0 {
// src: PC_PDB_2019 0x1423d3eb0

extern "C" char DAT_142f0ae30[];
extern "C" void fl_Object_ctor_3(void* obj, void* traits) throw();

namespace Scaleform {
namespace GFx {

class ASStringNode {
    char pad[0x18];
public:
    unsigned int RefCount;
    void ReleaseNode() throw();
};

class ASString {
public:
    ASStringNode* pNode;
    ~ASString() throw() {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0)
            node->ReleaseNode();
    }
};

namespace AS3 {

class VM {
public:
    enum ErrorID { eUninitializedVarError = 0x3f1 };
    class Error {
    public:
        char pad[8];
        ASString String;
        Error(ErrorID id, VM& vm) throw();
    };
    void ThrowUninitializedError(const Error& e) throw();
};

template <unsigned int N>
class RefCountBaseGC {
public:
    void* pVTable;              // +0x00
    char pad0[0x18];
    unsigned int RefCount;      // +0x20
private:
    void ReleaseInternal() const throw();
    friend class Vector3D_friend;
public:
    void callReleaseInternal() const throw() { ReleaseInternal(); }
};

class Traits {
public:
    char pad[0x80];
    VM* pVM;                    // +0x80
    void* Alloc() const throw();
};

namespace InstanceTraits {
class Traits : public Scaleform::GFx::AS3::Traits {
};
}

namespace Instances {
namespace fl {

class Object : public RefCountBaseGC<328> {
protected:
    Object(InstanceTraits::Traits& t) throw();
public:
    InstanceTraits::Traits* pTraits;   // +0x28
    char pad1[0x10];                    // +0x30..+0x3f
};

} // namespace fl
} // namespace Instances

template <class T>
class SPtr {
public:
    T* pObject;
};

namespace Instances {
namespace fl_geom {

class Vector3D : public Instances::fl::Object {
public:
    double x;   // +0x40
    double y;   // +0x48
    double z;   // +0x50
    double w;   // +0x58

    void subtract(SPtr<Vector3D>& result, Vector3D* v);
};

} // namespace fl_geom
} // namespace Instances

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

using namespace Scaleform::GFx::AS3;
using Scaleform::GFx::AS3::Instances::fl_geom::Vector3D;

// src: PC_PDB_2019 0x1423d3eb0
void Vector3D::subtract(SPtr<Vector3D>& result, Vector3D* v) throw()
{
    if (!v) {
        VM& vm = *pTraits->pVM;
        vm.ThrowUninitializedError(VM::Error(VM::eUninitializedVarError, vm));
        return;
    }

    InstanceTraits::Traits* traits = pTraits;
    void* mem = traits->Alloc();
    Vector3D* res;
    if (mem) {
        fl_Object_ctor_3(mem, traits);
        *((void**)mem) = DAT_142f0ae30;
        res = (Vector3D*)mem;
        res->x = 0.0;
        res->y = 0.0;
        res->z = 0.0;
        res->w = 0.0;
    } else
        res = 0;

    res->x = x - v->x;
    res->y = y - v->y;
    res->z = z - v->z;

    // original reads result.pObject only after the coordinate subtractions,
    // at the start of the if block (keep the load inside the block)
    if (res != result.pObject) {
        Vector3D* old = result.pObject;
        if (old) {
            if ((size_t)old & 1)
                result.pObject = (Vector3D*)((size_t)old - 1);
            else if ((old->RefCount & 0x3fffff) != 0) {
                --old->RefCount;
                old->callReleaseInternal();
            }
        }
        result.pObject = res;
    }
}
}   // namespace f4m_1423d3eb0

// @f4 0x1423d3fd0
// Scaleform::GFx::AS3::Instances::fl_geom::PerspectiveProjection::toMatrix3D   as3_obj_geom_perspectiveprojection.cpp:180
namespace f4m_1423d3fe0 {
struct Self;
struct Result;
void fl_geom_PerspectiveProjection_toMatrix3D(Self* self, Result** out);

// Clears the out pointer, lets the helper fill it, and returns it.
Result** fl_geom_PerspectiveProjection_toMatrix3D_2(Self* self, Result** out)
{
    *out = 0;
    fl_geom_PerspectiveProjection_toMatrix3D(self, out);
    return out;
}
}   // namespace f4m_1423d3fe0

// @f4 0x1423d4280
// Scaleform::GFx::AS3::Instances::fl_geom::ColorTransform::toString   as3_obj_geom_colortransform.cpp:110
namespace f4m_1423d4290 {
struct Node;
struct Formatter;
struct StringManager;
struct Number;
void GFx_ASStringNode_ReleaseNode(Node*);
void AS3_Value_ReleaseInternal(Number*);
void AS3_Value_ReleaseWeakRef(Number*);
Node* GFx_ASStringManager_CreateConstStringNode(StringManager*, const char*, size_t, unsigned);

struct Node {
    const char* characters;
    Node* next;
    void* owner;
    unsigned references;
};
struct Text {
    Node* node;
    Text* GFx_ASString_op_plus(Text* result, const Text& suffix) const;
    Text() {}
    void GFx_ASString_Append(const Text& source);
    template<size_t N> Text(StringManager* manager, const char (&label)[N]) {
        node = GFx_ASStringManager_CreateConstStringNode(manager, label, N - 1, 0);
        ++node->references;
    }
    void Release() {
        Node* released = node;
        if (!--released->references) GFx_ASStringNode_ReleaseNode(released);
    }
};
struct Number {
    unsigned flags;
    void* traits;
    double number;
    void* object;
    Number(double value) : flags(4), traits(0), number(value) {}
    void Release() {
        const unsigned state = flags;
        const int type = state & 0x1f;
        if (type > 9) {
            if (static_cast<unsigned char>(state >> 9) & 1) AS3_Value_ReleaseWeakRef(this);
            else AS3_Value_ReleaseInternal(this);
        }
    }
};
struct Runtime {
    StringManager* Strings() {
        return *reinterpret_cast<StringManager**>(reinterpret_cast<char*>(this) + 0x208);
    }
};
struct Formatter {
    Runtime* RuntimeObject() {
        return *reinterpret_cast<Runtime**>(reinterpret_cast<char*>(this) + 0x10);
    }
    Text* AS3_VM_AsString(Text* result, const Number& value);
};
struct Traits {
    Formatter* Format() {
        return *reinterpret_cast<Formatter**>(reinterpret_cast<char*>(this) + 0x80);
    }
};
struct ColorTransform {
    Formatter* Format() {
        return (*reinterpret_cast<Traits**>(reinterpret_cast<char*>(this) + 0x28))->Format();
    }
    struct Components { double alphaMultiplier, alphaOffset, blueMultiplier, blueOffset, greenMultiplier, greenOffset, redMultiplier, redOffset; };
    Components& Size() {
        return *reinterpret_cast<Components*>(reinterpret_cast<char*>(this) + 0x40);
    }
    template<size_t N> Text Literal(const char (&label)[N]) {
        return Text(Format()->RuntimeObject()->Strings(), label);
    }
    void fl_geom_ColorTransform_toString(Text& result);
};

void ColorTransform::fl_geom_ColorTransform_toString(Text& result)
{
    Text close = Literal(")");
    Number alphaOffsetValue(Size().alphaOffset);
    Formatter* alphaOffsetFormatter = Format();
    Text alphaOffsetLabel = Literal("alphaOffset=");
    Text alphaOffsetSeparator = Literal(", ");
    Number blueOffsetValue(Size().blueOffset);
    Formatter* blueOffsetFormatter = Format();
    Text blueOffsetLabel = Literal("blueOffset=");
    Text blueOffsetSeparator = Literal(", ");
    Number greenOffsetValue(Size().greenOffset);
    Formatter* greenOffsetFormatter = Format();
    Text greenOffsetLabel = Literal("greenOffset=");
    Text greenOffsetSeparator = Literal(", ");
    Number redOffsetValue(Size().redOffset);
    Formatter* redOffsetFormatter = Format();
    Text redOffsetLabel = Literal("redOffset=");
    Text redOffsetSeparator = Literal(", ");
    Number alphaMultiplierValue(Size().alphaMultiplier);
    Formatter* alphaMultiplierFormatter = Format();
    Text alphaMultiplierLabel = Literal("alphaMultiplier=");
    Text alphaMultiplierSeparator = Literal(", ");
    Number blueMultiplierValue(Size().blueMultiplier);
    Formatter* blueMultiplierFormatter = Format();
    Text blueMultiplierLabel = Literal("blueMultiplier=");
    Text blueMultiplierSeparator = Literal(", ");
    Number greenMultiplierValue(Size().greenMultiplier);
    Formatter* greenMultiplierFormatter = Format();
    Text greenMultiplierLabel = Literal("greenMultiplier=");
    Text greenMultiplierSeparator = Literal(", ");
    Number redMultiplierValue(Size().redMultiplier);
    Formatter* redMultiplierFormatter = Format();
    Text redMultiplierLabel = Literal("(redMultiplier=");
    Text alphaOffsetText;
    Text blueOffsetText;
    Text greenOffsetText;
    Text redOffsetText;
    Text alphaMultiplierText;
    Text blueMultiplierText;
    Text greenMultiplierText;
    Text redMultiplierText;
    Text redMultiplierField;
    Text greenMultiplierStart;
    Text greenMultiplierPrefix;
    Text greenMultiplierField;
    Text blueMultiplierStart;
    Text blueMultiplierPrefix;
    Text blueMultiplierField;
    Text alphaMultiplierStart;
    Text alphaMultiplierPrefix;
    Text alphaMultiplierField;
    Text redOffsetStart;
    Text redOffsetPrefix;
    Text redOffsetField;
    Text greenOffsetStart;
    Text greenOffsetPrefix;
    Text greenOffsetField;
    Text blueOffsetStart;
    Text blueOffsetPrefix;
    Text blueOffsetField;
    Text alphaOffsetStart;
    Text alphaOffsetPrefix;
    Text alphaOffsetField;
    Text complete;
    result.GFx_ASString_Append(*redMultiplierLabel.GFx_ASString_op_plus(&redMultiplierField, *redMultiplierFormatter->AS3_VM_AsString(&redMultiplierText, redMultiplierValue))
        ->GFx_ASString_op_plus(&greenMultiplierStart, greenMultiplierSeparator)
        ->GFx_ASString_op_plus(&greenMultiplierPrefix, greenMultiplierLabel)
        ->GFx_ASString_op_plus(&greenMultiplierField, *greenMultiplierFormatter->AS3_VM_AsString(&greenMultiplierText, greenMultiplierValue))
        ->GFx_ASString_op_plus(&blueMultiplierStart, blueMultiplierSeparator)
        ->GFx_ASString_op_plus(&blueMultiplierPrefix, blueMultiplierLabel)
        ->GFx_ASString_op_plus(&blueMultiplierField, *blueMultiplierFormatter->AS3_VM_AsString(&blueMultiplierText, blueMultiplierValue))
        ->GFx_ASString_op_plus(&alphaMultiplierStart, alphaMultiplierSeparator)
        ->GFx_ASString_op_plus(&alphaMultiplierPrefix, alphaMultiplierLabel)
        ->GFx_ASString_op_plus(&alphaMultiplierField, *alphaMultiplierFormatter->AS3_VM_AsString(&alphaMultiplierText, alphaMultiplierValue))
        ->GFx_ASString_op_plus(&redOffsetStart, redOffsetSeparator)
        ->GFx_ASString_op_plus(&redOffsetPrefix, redOffsetLabel)
        ->GFx_ASString_op_plus(&redOffsetField, *redOffsetFormatter->AS3_VM_AsString(&redOffsetText, redOffsetValue))
        ->GFx_ASString_op_plus(&greenOffsetStart, greenOffsetSeparator)
        ->GFx_ASString_op_plus(&greenOffsetPrefix, greenOffsetLabel)
        ->GFx_ASString_op_plus(&greenOffsetField, *greenOffsetFormatter->AS3_VM_AsString(&greenOffsetText, greenOffsetValue))
        ->GFx_ASString_op_plus(&blueOffsetStart, blueOffsetSeparator)
        ->GFx_ASString_op_plus(&blueOffsetPrefix, blueOffsetLabel)
        ->GFx_ASString_op_plus(&blueOffsetField, *blueOffsetFormatter->AS3_VM_AsString(&blueOffsetText, blueOffsetValue))
        ->GFx_ASString_op_plus(&alphaOffsetStart, alphaOffsetSeparator)
        ->GFx_ASString_op_plus(&alphaOffsetPrefix, alphaOffsetLabel)
        ->GFx_ASString_op_plus(&alphaOffsetField, *alphaOffsetFormatter->AS3_VM_AsString(&alphaOffsetText, alphaOffsetValue))
        ->GFx_ASString_op_plus(&complete, close));
    complete.Release();
    alphaOffsetField.Release();
    alphaOffsetPrefix.Release();
    alphaOffsetStart.Release();
    blueOffsetField.Release();
    blueOffsetPrefix.Release();
    blueOffsetStart.Release();
    greenOffsetField.Release();
    greenOffsetPrefix.Release();
    greenOffsetStart.Release();
    redOffsetField.Release();
    redOffsetPrefix.Release();
    redOffsetStart.Release();
    alphaMultiplierField.Release();
    alphaMultiplierPrefix.Release();
    alphaMultiplierStart.Release();
    blueMultiplierField.Release();
    blueMultiplierPrefix.Release();
    blueMultiplierStart.Release();
    greenMultiplierField.Release();
    greenMultiplierPrefix.Release();
    greenMultiplierStart.Release();
    redMultiplierField.Release();
    redMultiplierLabel.Release();
    redMultiplierText.Release();
    redMultiplierValue.Release();
    greenMultiplierSeparator.Release();
    greenMultiplierLabel.Release();
    greenMultiplierText.Release();
    greenMultiplierValue.Release();
    blueMultiplierSeparator.Release();
    blueMultiplierLabel.Release();
    blueMultiplierText.Release();
    blueMultiplierValue.Release();
    alphaMultiplierSeparator.Release();
    alphaMultiplierLabel.Release();
    alphaMultiplierText.Release();
    alphaMultiplierValue.Release();
    redOffsetSeparator.Release();
    redOffsetLabel.Release();
    redOffsetText.Release();
    redOffsetValue.Release();
    greenOffsetSeparator.Release();
    greenOffsetLabel.Release();
    greenOffsetText.Release();
    greenOffsetValue.Release();
    blueOffsetSeparator.Release();
    blueOffsetLabel.Release();
    blueOffsetText.Release();
    blueOffsetValue.Release();
    alphaOffsetSeparator.Release();
    alphaOffsetLabel.Release();
    alphaOffsetText.Release();
    alphaOffsetValue.Release();
    close.Release();
}
}   // namespace f4m_1423d4290

// @f4 0x1423d4d10
// Scaleform::GFx::AS3::Instances::fl_geom::Matrix::toString   as3_obj_geom_matrix.cpp:226
namespace f4m_1423d4d20 {
struct Node;
struct Formatter;
struct StringManager;
struct Number;
void GFx_ASStringNode_ReleaseNode(Node*);
void AS3_Value_ReleaseInternal(Number*);
void AS3_Value_ReleaseWeakRef(Number*);
Node* GFx_ASStringManager_CreateConstStringNode(StringManager*, const char*, size_t, unsigned);

struct Node {
    const char* characters;
    Node* next;
    void* owner;
    unsigned references;
};
struct Text {
    Node* node;
    Text* GFx_ASString_op_plus(Text* result, const Text& suffix) const;
    Text() {}
    void GFx_ASString_Append(const Text& source);
    template<size_t N> Text(StringManager* manager, const char (&label)[N]) {
        node = GFx_ASStringManager_CreateConstStringNode(manager, label, N - 1, 0);
        ++node->references;
    }
    void Release() {
        Node* released = node;
        if (!--released->references) GFx_ASStringNode_ReleaseNode(released);
    }
};
struct Number {
    unsigned flags;
    void* traits;
    double number;
    void* object;
    Number(double value) : flags(4), traits(0), number(value) {}
    void Release() {
        const unsigned state = flags;
        const int type = state & 0x1f;
        if (type > 9) {
            if (static_cast<unsigned char>(state >> 9) & 1) AS3_Value_ReleaseWeakRef(this);
            else AS3_Value_ReleaseInternal(this);
        }
    }
};
struct Runtime {
    StringManager* Strings() {
        return *reinterpret_cast<StringManager**>(reinterpret_cast<char*>(this) + 0x208);
    }
};
struct Formatter {
    Runtime* RuntimeObject() {
        return *reinterpret_cast<Runtime**>(reinterpret_cast<char*>(this) + 0x10);
    }
    Text* AS3_VM_AsString(Text* result, const Number& value);
};
struct Traits {
    Formatter* Format() {
        return *reinterpret_cast<Formatter**>(reinterpret_cast<char*>(this) + 0x80);
    }
};
struct Matrix {
    Formatter* Format() {
        return (*reinterpret_cast<Traits**>(reinterpret_cast<char*>(this) + 0x28))->Format();
    }
    struct Components { double a, b, c, d, tx, ty; };
    Components& Size() {
        return *reinterpret_cast<Components*>(reinterpret_cast<char*>(this) + 0x40);
    }
    template<size_t N> Text Literal(const char (&label)[N]) {
        return Text(Format()->RuntimeObject()->Strings(), label);
    }
    void fl_geom_Matrix_toString(Text& result);
};

void Matrix::fl_geom_Matrix_toString(Text& result)
{
    Text close = Literal(")");
    Number tyValue(Size().ty);
    Formatter* tyFormatter = Format();
    Text tyLabel = Literal("ty=");
    Text tySeparator = Literal(", ");
    Number txValue(Size().tx);
    Formatter* txFormatter = Format();
    Text txLabel = Literal("tx=");
    Text txSeparator = Literal(", ");
    Number dValue(Size().d);
    Formatter* dFormatter = Format();
    Text dLabel = Literal("d=");
    Text dSeparator = Literal(", ");
    Number cValue(Size().c);
    Formatter* cFormatter = Format();
    Text cLabel = Literal("c=");
    Text cSeparator = Literal(", ");
    Number bValue(Size().b);
    Formatter* bFormatter = Format();
    Text bLabel = Literal("b=");
    Text bSeparator = Literal(", ");
    Number aValue(Size().a);
    Formatter* aFormatter = Format();
    Text aLabel = Literal("(a=");
    Text tyText;
    Text txText;
    Text dText;
    Text cText;
    Text bText;
    Text aText;
    Text aField;
    Text bStart;
    Text bPrefix;
    Text bField;
    Text cStart;
    Text cPrefix;
    Text cField;
    Text dStart;
    Text dPrefix;
    Text dField;
    Text txStart;
    Text txPrefix;
    Text txField;
    Text tyStart;
    Text tyPrefix;
    Text tyField;
    Text complete;
    result.GFx_ASString_Append(*aLabel.GFx_ASString_op_plus(&aField, *aFormatter->AS3_VM_AsString(&aText, aValue))
        ->GFx_ASString_op_plus(&bStart, bSeparator)
        ->GFx_ASString_op_plus(&bPrefix, bLabel)
        ->GFx_ASString_op_plus(&bField, *bFormatter->AS3_VM_AsString(&bText, bValue))
        ->GFx_ASString_op_plus(&cStart, cSeparator)
        ->GFx_ASString_op_plus(&cPrefix, cLabel)
        ->GFx_ASString_op_plus(&cField, *cFormatter->AS3_VM_AsString(&cText, cValue))
        ->GFx_ASString_op_plus(&dStart, dSeparator)
        ->GFx_ASString_op_plus(&dPrefix, dLabel)
        ->GFx_ASString_op_plus(&dField, *dFormatter->AS3_VM_AsString(&dText, dValue))
        ->GFx_ASString_op_plus(&txStart, txSeparator)
        ->GFx_ASString_op_plus(&txPrefix, txLabel)
        ->GFx_ASString_op_plus(&txField, *txFormatter->AS3_VM_AsString(&txText, txValue))
        ->GFx_ASString_op_plus(&tyStart, tySeparator)
        ->GFx_ASString_op_plus(&tyPrefix, tyLabel)
        ->GFx_ASString_op_plus(&tyField, *tyFormatter->AS3_VM_AsString(&tyText, tyValue))
        ->GFx_ASString_op_plus(&complete, close));
    complete.Release();
    tyField.Release();
    tyPrefix.Release();
    tyStart.Release();
    txField.Release();
    txPrefix.Release();
    txStart.Release();
    dField.Release();
    dPrefix.Release();
    dStart.Release();
    cField.Release();
    cPrefix.Release();
    cStart.Release();
    bField.Release();
    bPrefix.Release();
    bStart.Release();
    aField.Release();
    aLabel.Release();
    aText.Release();
    aValue.Release();
    bSeparator.Release();
    bLabel.Release();
    bText.Release();
    bValue.Release();
    cSeparator.Release();
    cLabel.Release();
    cText.Release();
    cValue.Release();
    dSeparator.Release();
    dLabel.Release();
    dText.Release();
    dValue.Release();
    txSeparator.Release();
    txLabel.Release();
    txText.Release();
    txValue.Release();
    tySeparator.Release();
    tyLabel.Release();
    tyText.Release();
    tyValue.Release();
    close.Release();
}
}   // namespace f4m_1423d4d20

// @f4 0x1423d5750
// Scaleform::GFx::AS3::Instances::fl_geom::Rectangle::toString   as3_obj_geom_rectangle.cpp:428
namespace f4m_1423d5760 {
struct Node;
struct Formatter;
struct StringManager;
struct Number;
void GFx_ASStringNode_ReleaseNode(Node*);
void AS3_Value_ReleaseInternal(Number*);
void AS3_Value_ReleaseWeakRef(Number*);
Node* GFx_ASStringManager_CreateConstStringNode(StringManager*, const char*, size_t, unsigned);

struct Node {
    const char* characters;
    Node* next;
    void* owner;
    unsigned references;
};
struct Text {
    Node* node;
    Text* GFx_ASString_op_plus(Text* result, const Text& suffix) const;
    Text() {}
    void GFx_ASString_Append(const Text& source);
    template<size_t N> Text(StringManager* manager, const char (&label)[N]) {
        node = GFx_ASStringManager_CreateConstStringNode(manager, label, N - 1, 0);
        ++node->references;
    }
    void Release() {
        Node* released = node;
        if (!--released->references) GFx_ASStringNode_ReleaseNode(released);
    }
};
struct Number {
    unsigned flags;
    void* traits;
    double number;
    void* object;
    Number(double value) : flags(4), traits(0), number(value) {}
    void Release() {
        const unsigned state = flags;
        const int type = state & 0x1f;
        if (type > 9) {
            if (static_cast<unsigned char>(state >> 9) & 1) AS3_Value_ReleaseWeakRef(this);
            else AS3_Value_ReleaseInternal(this);
        }
    }
};
struct Runtime {
    StringManager* Strings() {
        return *reinterpret_cast<StringManager**>(reinterpret_cast<char*>(this) + 0x208);
    }
};
struct Formatter {
    Runtime* RuntimeObject() {
        return *reinterpret_cast<Runtime**>(reinterpret_cast<char*>(this) + 0x10);
    }
    Text* AS3_VM_AsString(Text* result, const Number& value);
};
struct Traits {
    Formatter* Format() {
        return *reinterpret_cast<Formatter**>(reinterpret_cast<char*>(this) + 0x80);
    }
};
struct Rectangle {
    Formatter* Format() {
        return (*reinterpret_cast<Traits**>(reinterpret_cast<char*>(this) + 0x28))->Format();
    }
    struct Dimensions { double height, width, x, y; };
    Dimensions& Size() {
        return *reinterpret_cast<Dimensions*>(reinterpret_cast<char*>(this) + 0x40);
    }
    template<size_t N> Text Literal(const char (&label)[N]) {
        return Text(Format()->RuntimeObject()->Strings(), label);
    }
    void fl_geom_Rectangle_toString(Text& result);
};

void Rectangle::fl_geom_Rectangle_toString(Text& result)
{
    Text close = Literal(")");
    Number heightValue(Size().height);
    Formatter* heightFormatter = Format();
    Text heightLabel = Literal("h=");
    Text heightSeparator = Literal(", ");
    Number widthValue(Size().width);
    Formatter* widthFormatter = Format();
    Text widthLabel = Literal("w=");
    Text widthSeparator = Literal(", ");
    Number yValue(Size().y);
    Formatter* yFormatter = Format();
    Text yLabel = Literal("y=");
    Text ySeparator = Literal(", ");
    Number xValue(Size().x);
    Formatter* xFormatter = Format();
    Text xLabel = Literal("(x=");
    Text heightText;
    Text* heightResult = heightFormatter->AS3_VM_AsString(&heightText, heightValue);
    Text widthText;
    Text* widthResult = widthFormatter->AS3_VM_AsString(&widthText, widthValue);
    Text yText;
    Text* yResult = yFormatter->AS3_VM_AsString(&yText, yValue);
    Text xText;
    Text* xResult = xFormatter->AS3_VM_AsString(&xText, xValue);
    Text xField;
    Text* joined = xLabel.GFx_ASString_op_plus(&xField, *xResult);
    Text afterX;
    joined = joined->GFx_ASString_op_plus(&afterX, ySeparator);
    Text yPrefix;
    joined = joined->GFx_ASString_op_plus(&yPrefix, yLabel);
    Text yField;
    joined = joined->GFx_ASString_op_plus(&yField, *yResult);
    Text afterY;
    joined = joined->GFx_ASString_op_plus(&afterY, widthSeparator);
    Text widthPrefix;
    joined = joined->GFx_ASString_op_plus(&widthPrefix, widthLabel);
    Text widthField;
    joined = joined->GFx_ASString_op_plus(&widthField, *widthResult);
    Text afterWidth;
    joined = joined->GFx_ASString_op_plus(&afterWidth, heightSeparator);
    Text heightPrefix;
    joined = joined->GFx_ASString_op_plus(&heightPrefix, heightLabel);
    Text heightField;
    joined = joined->GFx_ASString_op_plus(&heightField, *heightResult);
    Text complete;
    joined = joined->GFx_ASString_op_plus(&complete, close);
    result.GFx_ASString_Append(*joined);
    complete.Release();
    heightField.Release();
    heightPrefix.Release();
    afterWidth.Release();
    widthField.Release();
    widthPrefix.Release();
    afterY.Release();
    yField.Release();
    yPrefix.Release();
    afterX.Release();
    xField.Release();
    xLabel.Release();
    xText.Release();
    xValue.Release();
    ySeparator.Release();
    yLabel.Release();
    yText.Release();
    yValue.Release();
    widthSeparator.Release();
    widthLabel.Release();
    widthText.Release();
    widthValue.Release();
    heightSeparator.Release();
    heightLabel.Release();
    heightText.Release();
    heightValue.Release();
    close.Release();
}
}   // namespace f4m_1423d5760

// @f4 0x1423d5fb0
// Scaleform::GFx::AS3::Instances::fl_geom::Rectangle::topGet   as3_obj_geom_rectangle.cpp:186
namespace f4m_1423d5fc0 {
struct Record_1423d5fc0
{
    unsigned char unknown[0x58];
    unsigned __int64 value;
};

void fl_geom_Rectangle_topGet(const Record_1423d5fc0* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_1423d5fc0

// @f4 0x1423d5fc0
// Scaleform::GFx::AS3::Instances::fl_geom::Rectangle::topLeftGet   as3_obj_geom_rectangle.cpp:495
namespace f4m_1423d5fd0 {
struct Self;
struct Result;
void fl_geom_Rectangle_topLeftGet(Self* self, Result** out);

// Clears the out pointer, lets the helper fill it, and returns it.
Result** fl_geom_Rectangle_topLeftGet_2(Self* self, Result** out)
{
    *out = 0;
    fl_geom_Rectangle_topLeftGet(self, out);
    return out;
}
}   // namespace f4m_1423d5fd0

// @f4 0x1423d60a0
// Scaleform::GFx::AS3::Instances::fl_geom::Rectangle::topLeftSet   as3_obj_geom_rectangle.cpp:207
namespace f4m_1423d60b0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28;
    uint8_t pad30[0x10];
    double m40;
    double m48;
    double m50;
    double m58;
};

struct Object2
{
    uint8_t pad0[0x80];
    void* m80;
};

struct Object3
{
    uint8_t pad0[0x18];
    uint32_t m18;
};

struct Object4
{
    uint8_t pad0[0x40];
    double m40;
    double m48;
};

struct StackObj20
{
    uint8_t pad0[0x8];
    Object3* m8;
};

extern "C" void* VM_Error_ctor(void*, int, void*);
extern "C" void AS3_VM_ThrowTypeError(void*, void*);
void GFx_ASStringNode_ReleaseNode(Object3*);

void fl_geom_Rectangle_topLeftSet(Object* apArg1, void* apArg2, Object4* apArg3)
{
    StackObj20 tmp;
    if (apArg3 == nullptr)
    {
        void* vm = apArg1->m28->m80;
        AS3_VM_ThrowTypeError(vm, VM_Error_ctor(&tmp, 0x3f1, vm));
        Object3* node = tmp.m8;
        if (--node->m18 == 0)
        {
            GFx_ASStringNode_ReleaseNode(node);
        }
        return;
    }
    apArg1->m48 = apArg1->m50 - apArg3->m40 + apArg1->m48;
    apArg1->m40 = apArg1->m58 - apArg3->m48 + apArg1->m40;
    apArg1->m50 = apArg3->m40;
    apArg1->m58 = apArg3->m48;
}
}   // namespace f4m_1423d60b0

// @f4 0x1423d6130
// Scaleform::GFx::AS3::Instances::fl_geom::Rectangle::topSet   as3_obj_geom_rectangle.cpp:192
namespace f4m_1423d6140 {
struct Bounds_1423d6140 { unsigned char unknown[0x40]; double extent; double unknown2[2]; double position; };

void fl_geom_Rectangle_topSet(Bounds_1423d6140* self, void*, double position)
{
    double old = self->position;
    self->position = position;
    self->extent += old - position;
}
}   // namespace f4m_1423d6140

// @f4 0x1423d6150
// Scaleform::GFx::AS3::Instances::fl_geom::Matrix::transformPoint   as3_obj_geom_matrix.cpp:279
namespace f4m_1423d6160 {
struct Self;
struct Result;
void fl_geom_Matrix_transformPoint(Self* self, Result** out);

// Clears the out pointer, lets the helper fill it, and returns it.
Result** fl_geom_Matrix_transformPoint_2(Self* self, Result** out)
{
    *out = 0;
    fl_geom_Matrix_transformPoint(self, out);
    return out;
}
}   // namespace f4m_1423d6160

// @f4 0x1423d6170
// Scaleform::GFx::AS3::Instances::fl_geom::Matrix::transformPoint   as3_obj_geom_matrix.cpp:248
namespace f4m_1423d6180 {
class VM;

// Script value: kind in the low 5 bits of flags, weak-reference bit 9.
class Value {
public:
    uint32_t flags;
    void* bonus;
    double number;
    void* unk18;

    Value(double v) : flags(4), bonus(0), number(v) {}
    void Release()
    {
        if (GetKind() > 9) {
            if (IsWeakRef())
                AS3_Value_ReleaseWeakRef();
            else
                AS3_Value_ReleaseInternal();
        }
    }
    int GetKind() const { return flags & 0x1f; }
    bool IsWeakRef() const { return (flags >> 9) & 1; }
    void AS3_Value_ReleaseWeakRef();
    void AS3_Value_ReleaseInternal();
};

// Shared string node released when its count drops to zero.
struct ASStringNode {
    const char* data;
    void* manager;
    void* next;
    int32_t refCount;
    void GFx_ASStringNode_ReleaseNode();
};

struct ASString {
    ASStringNode* node;
    void Release()
    {
        ASStringNode* current = node;
        if (--current->refCount == 0)
            current->GFx_ASStringNode_ReleaseNode();
    }
};

class VMError {
public:
    int32_t id;
    ASString message;
};
VMError* VM_Error_ctor(VMError* error, int32_t id, VM* vm);

class CheckResult {
public:
    bool result;
    CheckResult(bool r) : result(r) {}
};

class PointInstance {
public:
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* traits;
    void* unk30;
    void* unk38;
    double x;
    double y;
};

class VM {
public:
    void AS3_VM_ThrowTypeError(const VMError& error);
    CheckResult AS3_VM_constructBuiltinObject(void* result, const char* className, uint32_t argc, Value* argv);
};

class Traits;

class MatrixInstance {
public:
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    Traits* traits;
    void* unk30;
    void* unk38;
    double a;
    double b;
    double c;
    double d;
    double tx;
    double ty;

    VM& GetVM() const { return **reinterpret_cast<VM**>(reinterpret_cast<uint8_t*>(traits) + 0x80); }
    void fl_geom_Matrix_transformPoint(void* result, PointInstance* point);
};

void MatrixInstance::fl_geom_Matrix_transformPoint(void* result, PointInstance* point)
{
    if (point == 0) {
        VM& vm = GetVM();
        VMError error;
        vm.AS3_VM_ThrowTypeError(*VM_Error_ctor(&error, 0x3f1, &vm));
        error.message.Release();
        return;
    }
    double x = point->x;
    double y = point->y;
    Value argv[2] = { Value(a * x + c * y + tx), Value(b * x + d * y + ty) };
    GetVM().AS3_VM_constructBuiltinObject(result, "flash.geom.Point", 2, argv);
    Value* item = argv + 2;
    for (int i = 1; i >= 0; --i) {
        --item;
        item->Release();
    }
}
}   // namespace f4m_1423d6180

// @f4 0x1423d62b0
// Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D::transformVector   as3_obj_geom_matrix3d.cpp:547
namespace f4m_1423d62c0 {
struct Self;
struct Result;
void fl_geom_Matrix3D_transformVector(Self* self, Result** out);

// Clears the out pointer, lets the helper fill it, and returns it.
Result** fl_geom_Matrix3D_transformVector_2(Self* self, Result** out)
{
    *out = 0;
    fl_geom_Matrix3D_transformVector(self, out);
    return out;
}
}   // namespace f4m_1423d62c0

// @f4 0x1423d62d0
// Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D::transformVector   as3_obj_geom_matrix3d.cpp:455
namespace f4m_1423d62e0 {
struct VM_1423d62e0;
struct Object_1423d62e0;

// Reference-counted string node.
struct StringNode_1423d62e0
{
    const char* pData;
    void* pManager;
    StringNode_1423d62e0* pNextAlloc;
    int32_t RefCount;   // 18

    void Release();
};

// Error raised by the script machine: an id and its message.
struct Error_1423d62e0
{
    int32_t ID;
    StringNode_1423d62e0* Message;
};

void* AS3_Traits_Alloc(void*);
Error_1423d62e0* VM_Error_ctor(Error_1423d62e0* self, int32_t id, VM_1423d62e0* vm);
void AS3_VM_ThrowTypeError(VM_1423d62e0* vm, const Error_1423d62e0& e);
void GFx_ASStringNode_ReleaseNode(StringNode_1423d62e0* node);
void fl_Object_ctor_3(void* self, Object_1423d62e0* traits);
void AS3_RefCountBaseGC_ReleaseInternal(void* self);

extern const char DAT_142f0ae30;

inline void StringNode_1423d62e0::Release()
{
    if (--RefCount == 0) {
        GFx_ASStringNode_ReleaseNode(this);
    }
}

struct TraitsHeader_1423d62e0
{
    char pad00[0x80];
    VM_1423d62e0* pVM;   // 80
};

// Script object carrying a 3-D vector.
struct Vector3D_1423d62e0
{
    const void* vtbl;
    char pad08[0x18];
    uint32_t RefCount;   // 20
    char pad24[4];
    Object_1423d62e0* pTraits;   // 28
    char pad30[0x10];
    double x;   // 40
    double y;   // 48
    double z;   // 50
    double w;   // 58

    Vector3D_1423d62e0(Object_1423d62e0* t) throw()
    {
        fl_Object_ctor_3(this, t);
        vtbl = &DAT_142f0ae30;
        x = 0;
        y = 0;
        z = 0;
        w = 0;
    }

    void Release()
    {
        if ((RefCount & 0x3FFFFF) == 0) {
            return;
        }
        --RefCount;
        AS3_RefCountBaseGC_ReleaseInternal(this);
    }
};

// Script-side strong pointer; a set low bit marks a pointer that holds no reference.
struct Object2_1423d62e0
{
    Vector3D_1423d62e0* pObject;

    void Set(Vector3D_1423d62e0* p)
    {
        if (p != pObject) {
            if (pObject) {
                if (reinterpret_cast<uintptr_t>(pObject) & 1) {
                    pObject = reinterpret_cast<Vector3D_1423d62e0*>(reinterpret_cast<uintptr_t>(pObject) - 1);
                } else {
                    pObject->Release();
                }
            }
            pObject = p;
        }
    }
};

struct Matrix3D_1423d62e0
{
    const void* vtbl;
    char pad08[0x20];
    TraitsHeader_1423d62e0* pTraits;   // 28
    char pad30[0x10];
    double mat4[4][4];   // 40
    void* pDispObj;   // c0
};

// Transforms v by the matrix (rotation, scale and translation) into a new vector object.
void fl_geom_Matrix3D_transformVector(Matrix3D_1423d62e0* self, Object2_1423d62e0& result, Vector3D_1423d62e0* v)
{
    if (!v) {
        VM_1423d62e0* vm = self->pTraits->pVM;
        Error_1423d62e0 err;
        AS3_VM_ThrowTypeError(vm, *VM_Error_ctor(&err, 1009, vm));
        err.Message->Release();
        return;
    }
    const double (*m)[4] = self->mat4;
    const double x = v->x;
    const double y = v->y;
    const double z = v->z;
    double nx = m[0][0] * x + m[0][1] * y + m[0][2] * z + m[0][3];
    double ny = m[1][0] * x + m[1][1] * y + m[1][2] * z + m[1][3];
    double nz = m[2][0] * x + m[2][1] * y + m[2][2] * z + m[2][3];
    Object_1423d62e0* tr = v->pTraits;
    Vector3D_1423d62e0* res = ::new (AS3_Traits_Alloc(tr)) Vector3D_1423d62e0(tr);
    res->x = nx;
    res->y = ny;
    res->z = nz;
    result.Set(res);
}
}   // namespace f4m_1423d62e0

// @f4 0x1423d6480
// Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D::transformVectors   as3_obj_geom_matrix3d.cpp:475
namespace f4m_1423d6490 {
struct Value;
struct VM;
struct Traits;
struct VectorBase;
struct Vector_double;
struct ArrayData;
struct RangeError;
struct StringNode;

struct CheckResult {
    bool Result;
    explicit CheckResult(bool result) : Result(result) {}
    operator bool() const { return Result; }
};

extern "C" {
RangeError* VM_Error_ctor(RangeError*, int, VM*);
void AS3_Value_ReleaseInternal(Value*);
void AS3_Value_ReleaseWeakRef(Value*);
void AS3_VM_ThrowRangeError(VM*, const RangeError*);
void GFx_ASStringNode_ReleaseNode(StringNode*);
void Scaleform_ArrayDataDH_Resize(ArrayData*, size_t);
void fl_vec_Vector_double_lengthGet(Vector_double*, int*);
}

// Value, Matrix3D, Vector_double and member names: src: PDB 1.10.155
struct Value {
    enum Kind { Number = 4, LastPrimitive = 9, KindMask = 31 };
    unsigned int Flags;
    void* Bonus;
    union Payload {
        double number;
        struct {
            double number;
            void* auxiliary;
        } pair;
    } data;

    Value() : Flags(0), Bonus(0) {}
    explicit Value(double number) : Flags(Number), Bonus(0)
    {
        data.number = number;
    }

    __forceinline void Release()
    {
        const unsigned int flags = Flags;
        if (static_cast<Kind>(flags & KindMask) > LastPrimitive) {
            if (static_cast<unsigned char>(flags >> 9) & 1)
                AS3_Value_ReleaseWeakRef(this);
            else
                AS3_Value_ReleaseInternal(this);
        }
    }

    __forceinline ~Value()
    {
        Release();
    }

    __forceinline void AssignNumber(double number)
    {
        Payload source;
        source.number = number;
        unsigned int flags = Flags;
        if (static_cast<Kind>(flags & KindMask) > LastPrimitive) {
            if (static_cast<unsigned char>(flags >> 9) & 1)
                AS3_Value_ReleaseWeakRef(this);
            else
                AS3_Value_ReleaseInternal(this);
            flags = Flags;
        }
        flags &= ~(KindMask ^ Number);
        data = source;
        Flags = flags | Number;
    }

    CheckResult AS3_Value_Convert2Number(double& number) const;
};

struct VM {
    char prefix[0x1f8];
    const Traits* TraitsNumber;
};

struct InstanceTraits {
    char prefix[0x80];
    VM* pVM;
};

struct Instance {
    char prefix[0x28];
    const InstanceTraits* pTraits;
    char suffix[0x10];
};

struct StringNode {
    char prefix[0x18];
    unsigned int RefCount;
};

struct RangeError {
    int ID;
    StringNode* Message;

    __forceinline ~RangeError()
    {
        StringNode* node = Message;
        if (--node->RefCount == 0)
            GFx_ASStringNode_ReleaseNode(node);
    }
};

struct ArrayData {
    double* Data;
    size_t Size;
    size_t Capacity;
    const void* Heap;

    __forceinline void Resize(size_t size)
    {
        const size_t oldSize = Size;
        Scaleform_ArrayDataDH_Resize(this, size);
        for (size_t index = oldSize; index < size; ++index)
            Data[index] = 0.0;
    }

};

struct VectorBase {
    void* vtable;
    bool Fixed;
    VM* VMRef;
    ArrayData ValueA;

    CheckResult AS3_ArrayBase_CheckCoerce(const Traits*, const Value&, Value&) const;
    CheckResult AS3_ArrayBase_CheckFixed() const;

    __forceinline void GetValue(unsigned int index, Value& value) const
    {
        if (index < static_cast<unsigned int>(ValueA.Size))
            value.AssignNumber(ValueA.Data[index]);
    }

    __forceinline bool Resize(size_t size)
    {
        if (!AS3_ArrayBase_CheckFixed())
            return false;
        ValueA.Resize(size);
        return true;
    }

    __forceinline bool SetValue(unsigned int index, const Traits* traits, const Value& value)
    {
        const int invalidIndex = 1125;
        if (Fixed && index >= static_cast<unsigned int>(ValueA.Size)) {
            RangeError error;
            VM* vm = VMRef;
            AS3_VM_ThrowRangeError(vm, VM_Error_ctor(&error, invalidIndex, vm));
            return false;
        }
        const unsigned int size = static_cast<unsigned int>(ValueA.Size);
        if (index > size) {
            RangeError error;
            VM* vm = VMRef;
            AS3_VM_ThrowRangeError(vm, VM_Error_ctor(&error, invalidIndex, vm));
            return false;
        }
        if (index == size && !Resize(index + 1))
            return false;
        Value coerced;
        if (!AS3_ArrayBase_CheckCoerce(traits, value, coerced))
            return false;
        ValueA.Data[index] = coerced.data.number;
        return true;
    }
};

struct Vector_double : Instance {
    VectorBase V;
};

struct Point3 {
    double x;
    double y;
    double z;
};

struct Matrix3D : Instance {
    struct {
        double M[4][4];
    } mat4;

    __forceinline Point3 TransformPoint(const Point3& point) const
    {
        const double (&m)[4][4] = mat4.M;
        Point3 result;
        result.x = point.x * m[0][0];
        result.x += point.y * m[0][1];
        result.x += point.z * m[0][2];
        result.x += m[0][3];
        result.y = point.x * m[1][0];
        result.y += point.y * m[1][1];
        result.y += point.z * m[1][2];
        result.y += m[1][3];
        result.z = point.x * m[2][0];
        result.z += point.y * m[2][1];
        result.z += point.z * m[2][2];
        result.z += m[2][3];
        return result;
    }
};

// Matrix3D::transformVectors // src: PDB 1.10.155
extern "C" void fl_geom_Matrix3D_transformVectors(const Matrix3D* matrix, const Value*, Vector_double* vin,
                             Vector_double* vout)
{
    Value xValue, yValue, zValue;
    int length;
    fl_vec_Vector_double_lengthGet(vin, &length);
    const Traits* numberTraits = vout->pTraits->pVM->TraitsNumber;
    for (unsigned int index = 0; static_cast<int>(index) < length; index += 3) {
        double x, z, y;
        vin->V.GetValue(index, xValue);
        if (!xValue.AS3_Value_Convert2Number(x))
            x = 0.0;
        const unsigned int yIndex = index + 1;
        vin->V.GetValue(yIndex, yValue);
        if (!yValue.AS3_Value_Convert2Number(y))
            y = 0.0;
        const unsigned int zIndex = index + 2;
        vin->V.GetValue(zIndex, zValue);
        if (!zValue.AS3_Value_Convert2Number(z))
            z = 0.0;

        const Point3 point = {x, y, z};
        const Point3 out = matrix->TransformPoint(point);
        {
            const Value output(out.x);
            vout->V.SetValue(index, numberTraits, output);
        }
        {
            const Value output(out.y);
            vout->V.SetValue(yIndex, numberTraits, output);
        }
        {
            const Value output(out.z);
            vout->V.SetValue(zIndex, numberTraits, output);
        }
    }
}
}   // namespace f4m_1423d6490

// @f4 0x1423d6d50
// Scaleform::GFx::AS3::Instances::fl_geom::Matrix::translate   as3_obj_geom_matrix.cpp:263
namespace f4m_1423d6d60 {
struct Point_1423d6d60 { double x, y; void move(double dx, double dy) { x += dx; y += dy; } };
struct Entry_1423d6d60 { unsigned char unknown[0x60]; Point_1423d6d60 position; };
void fl_geom_Matrix_translate(Entry_1423d6d60* self, void*, double dx, double dy)
{
    Point_1423d6d60 p = {self->position.x, self->position.y};
    p.x += dx; p.y += dy;
    self->position.x = p.x; self->position.y = p.y;
}
}   // namespace f4m_1423d6d60

// @f4 0x1423d7290
// Scaleform::GFx::AS3::Instances::fl_geom::Vector3D::wGet   as3_obj_geom_vector3d.cpp:161
namespace f4m_1423d72a0 {
struct Record_1423d72a0
{
    unsigned char unknown[0x58];
    unsigned __int64 value;
};

void fl_geom_Vector3D_wGet(const Record_1423d72a0* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_1423d72a0

// @f4 0x1423d72a0
// Scaleform::GFx::AS3::Instances::fl_geom::Vector3D::wSet   as3_obj_geom_vector3d.cpp:154
namespace f4m_1423d72b0 {
struct Record_1423d72b0
{
    unsigned char unknown[0x58];
    double value;
};

void fl_geom_Vector3D_wSet(Record_1423d72b0* self, void*, double value)
{
    self->value = value;
}
}   // namespace f4m_1423d72b0

// @f4 0x1423d72b0
// Scaleform::GFx::AS3::Instances::fl_geom::Vector3D::xGet   as3_obj_geom_vector3d.cpp:122
namespace f4m_1423d72c0 {
struct Record_1423d72c0
{
    unsigned char unknown[0x40];
    unsigned __int64 value;
};

void fl_geom_Vector3D_xGet(const Record_1423d72c0* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_1423d72c0

// @f4 0x1423d72c0
// Scaleform::GFx::AS3::Instances::fl_geom::Vector3D::xSet   as3_obj_geom_vector3d.cpp:115
namespace f4m_1423d72d0 {
struct Record_1423d72d0
{
    unsigned char unknown[0x40];
    double value;
};

void fl_geom_Vector3D_xSet(Record_1423d72d0* self, void*, double value)
{
    self->value = value;
}
}   // namespace f4m_1423d72d0

// @f4 0x1423d72d0
// Scaleform::GFx::AS3::Instances::fl_geom::Vector3D::yGet   as3_obj_geom_vector3d.cpp:135
namespace f4m_1423d72e0 {
struct Record_1423d72e0
{
    unsigned char unknown[0x48];
    unsigned __int64 value;
};

void fl_geom_Vector3D_yGet(const Record_1423d72e0* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_1423d72e0

// @f4 0x1423d72e0
// Scaleform::GFx::AS3::Instances::fl_geom::Vector3D::ySet   as3_obj_geom_vector3d.cpp:128
namespace f4m_1423d72f0 {
struct Record_1423d72f0
{
    unsigned char unknown[0x48];
    double value;
};

void fl_geom_Vector3D_ySet(Record_1423d72f0* self, void*, double value)
{
    self->value = value;
}
}   // namespace f4m_1423d72f0

// @f4 0x1423d72f0
// Scaleform::GFx::AS3::Instances::fl_geom::Vector3D::zGet   as3_obj_geom_vector3d.cpp:148
namespace f4m_1423d7300 {
struct Record_1423d7300
{
    unsigned char unknown[0x50];
    unsigned __int64 value;
};

void fl_geom_Vector3D_zGet(const Record_1423d7300* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_1423d7300

// @f4 0x1423d7300
// Scaleform::GFx::AS3::Instances::fl_geom::Vector3D::zSet   as3_obj_geom_vector3d.cpp:141
namespace f4m_1423d7310 {
struct Record_1423d7310
{
    unsigned char unknown[0x50];
    double value;
};

void fl_geom_Vector3D_zSet(Record_1423d7310* self, void*, double value)
{
    self->value = value;
}
}   // namespace f4m_1423d7310

// @f4 0x142b33af0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_hash.h:1209
namespace f4m_142b33b00 {
struct Matrix3x4
{
    float rows[3][4];
};

extern Matrix3x4 Render_Matrix3x4_Identity;

// src: reasoned name, twin of 0x142b212d0 (zeroes a 3x4 float matrix and sets its diagonal to 1)
void InitIdentityMatrix142b33b00()
{
    memset(&Render_Matrix3x4_Identity, 0, sizeof(Render_Matrix3x4_Identity));
    Render_Matrix3x4_Identity.rows[0][0] = 1.0f;
    Render_Matrix3x4_Identity.rows[1][1] = 1.0f;
    Render_Matrix3x4_Identity.rows[2][2] = 1.0f;
}
}   // namespace f4m_142b33b00

// @f4 0x142b33b30
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::ColorTransform,3,Scaleform::GFx::ASString>::Method''   as3_obj_geom_colortransform.cpp:38
namespace f4m_142b33b40 {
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
    void fl_geom_ColorTransform_toString();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_42)();

// stores a pointer to member
void init_Method()
{
    AS3_ThunkFunc0_Method_42 = &PmfOwner::fl_geom_ColorTransform_toString;
}
}   // namespace f4m_142b33b40

// @f4 0x142b33b60
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::ColorTransform,0,unsigned long>::Method''   as3_obj_geom_colortransform.cpp:35
namespace f4m_142b33b70 {
struct StaticDispatchReceiver_142b33b70State {};
struct StaticDispatchReceiver_142b33b70Target {};
class StaticDispatchReceiver_142b33b70 : public StaticDispatchReceiver_142b33b70State, public StaticDispatchReceiver_142b33b70Target {
public:
    void fl_geom_ColorTransform_colorGet(void* event);
};

extern void (StaticDispatchReceiver_142b33b70::*AS3_ThunkFunc0_Method_36)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_2() {
    AS3_ThunkFunc0_Method_36 = &StaticDispatchReceiver_142b33b70::fl_geom_ColorTransform_colorGet;
}
}   // namespace f4m_142b33b70

// @f4 0x142b33b90
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D,1,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D> >::Method''   as3_obj_geom_matrix3d.cpp:84
namespace f4m_142b33ba0 {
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
    void fl_geom_Matrix3D_positionGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_25)();

// stores a pointer to member
void init_Method_3()
{
    AS3_ThunkFunc0_Method_25 = &PmfOwner::fl_geom_Matrix3D_positionGet;
}
}   // namespace f4m_142b33ba0

// @f4 0x142b33bc0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D,3,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double> >::Method   as3_obj_geom_matrix3d.cpp:86
namespace f4m_142b33bd0 {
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
    void fl_geom_Matrix3D_rawDataGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_30)();

// stores a pointer to member
void init_Method_4()
{
    AS3_ThunkFunc0_Method_30 = &PmfOwner::fl_geom_Matrix3D_rawDataGet;
}
}   // namespace f4m_142b33bd0

// @f4 0x142b33bf0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D,9,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D> >::Method''   as3_obj_geom_matrix3d.cpp:92
namespace f4m_142b33c00 {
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
    void fl_geom_Matrix3D_clone();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_37)();

// stores a pointer to member
void init_Method_5()
{
    AS3_ThunkFunc0_Method_37 = &PmfOwner::fl_geom_Matrix3D_clone;
}
}   // namespace f4m_142b33c00

// @f4 0x142b33c20
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D,0,double>::Method''   as3_obj_geom_matrix3d.cpp:83
namespace f4m_142b33c30 {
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
    void fl_geom_Matrix3D_determinantGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_23)();

// stores a pointer to member
void init_Method_6()
{
    AS3_ThunkFunc0_Method_23 = &PmfOwner::fl_geom_Matrix3D_determinantGet;
}
}   // namespace f4m_142b33c30

// @f4 0x142b33c50
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D,24,Scaleform::GFx::AS3::Value const >::Method''   as3_obj_geom_matrix3d.cpp:107
namespace f4m_142b33c60 {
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
    void fl_geom_Matrix3D_transpose();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_7)();

// stores a pointer to member
void init_Method_7()
{
    AS3_ThunkFunc0_Method_7 = &PmfOwner::fl_geom_Matrix3D_transpose;
}
}   // namespace f4m_142b33c60

// @f4 0x142b33c80
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D,12,Scaleform::GFx::AS3::Value const >::Method''   as3_obj_geom_matrix3d.cpp:95
namespace f4m_142b33c90 {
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
    void fl_geom_Matrix3D_identity();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_40)();

// stores a pointer to member
void init_Method_8()
{
    AS3_ThunkFunc0_Method_40 = &PmfOwner::fl_geom_Matrix3D_identity;
}
}   // namespace f4m_142b33c90

// @f4 0x142b33cb0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D,15,bool>::Method''   as3_obj_geom_matrix3d.cpp:98
namespace f4m_142b33cc0 {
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
    void fl_geom_Matrix3D_invert();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_47)();

// stores a pointer to member
void init_Method_9()
{
    AS3_ThunkFunc0_Method_47 = &PmfOwner::fl_geom_Matrix3D_invert;
}
}   // namespace f4m_142b33cc0

// @f4 0x142b33ce0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Matrix,5,Scaleform::GFx::AS3::Value const >::Method''   as3_obj_geom_matrix.cpp:100
namespace f4m_142b33cf0 {
struct StaticDispatchReceiver_142b33cf0State {};
struct StaticDispatchReceiver_142b33cf0Target {};
class StaticDispatchReceiver_142b33cf0 : public StaticDispatchReceiver_142b33cf0State, public StaticDispatchReceiver_142b33cf0Target {
public:
    void fl_geom_Matrix_identity(void* event);
};

extern void (StaticDispatchReceiver_142b33cf0::*AS3_ThunkFunc0_Method_32)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_10() {
    AS3_ThunkFunc0_Method_32 = &StaticDispatchReceiver_142b33cf0::fl_geom_Matrix_identity;
}
}   // namespace f4m_142b33cf0

// @f4 0x142b33d10
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Matrix,6,Scaleform::GFx::AS3::Value const >::Method''   as3_obj_geom_matrix.cpp:101
namespace f4m_142b33d20 {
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
    void fl_geom_Matrix_invert();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_33)();

// stores a pointer to member
void init_Method_11()
{
    AS3_ThunkFunc0_Method_33 = &PmfOwner::fl_geom_Matrix_invert;
}
}   // namespace f4m_142b33d20

// @f4 0x142b33d40
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Matrix,9,Scaleform::GFx::ASString>::Method''   as3_obj_geom_matrix.cpp:104
namespace f4m_142b33d50 {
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
    void fl_geom_Matrix_toString();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_34)();

// stores a pointer to member
void init_Method_12()
{
    AS3_ThunkFunc0_Method_34 = &PmfOwner::fl_geom_Matrix_toString;
}
}   // namespace f4m_142b33d50

// @f4 0x142b33d70
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Matrix,0,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Matrix> >::Method''   as3_obj_geom_matrix.cpp:95
namespace f4m_142b33d80 {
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
    void fl_geom_Matrix_clone();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_21)();

// stores a pointer to member
void init_Method_13()
{
    AS3_ThunkFunc0_Method_21 = &PmfOwner::fl_geom_Matrix_clone;
}
}   // namespace f4m_142b33d80

// @f4 0x142b33da0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::PerspectiveProjection,2,double>::Method''   as3_obj_geom_perspectiveprojection.cpp:48
namespace f4m_142b33db0 {
struct StaticDispatchReceiver_142b33db0State {};
struct StaticDispatchReceiver_142b33db0Target {};
class StaticDispatchReceiver_142b33db0 : public StaticDispatchReceiver_142b33db0State, public StaticDispatchReceiver_142b33db0Target {
public:
    void fl_geom_PerspectiveProjection_focalLengthGet(void* event);
};

extern void (StaticDispatchReceiver_142b33db0::*AS3_ThunkFunc0_Method_18)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_14() {
    AS3_ThunkFunc0_Method_18 = &StaticDispatchReceiver_142b33db0::fl_geom_PerspectiveProjection_focalLengthGet;
}
}   // namespace f4m_142b33db0

// @f4 0x142b33dd0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::PerspectiveProjection,4,double>::Method''   as3_obj_geom_perspectiveprojection.cpp:50
namespace f4m_142b33de0 {
struct StaticDispatchReceiver_142b33de0State {};
struct StaticDispatchReceiver_142b33de0Target {};
class StaticDispatchReceiver_142b33de0 : public StaticDispatchReceiver_142b33de0State, public StaticDispatchReceiver_142b33de0Target {
public:
    void fl_geom_PerspectiveProjection_fieldOfViewGet(void* event);
};

extern void (StaticDispatchReceiver_142b33de0::*AS3_ThunkFunc0_Method_22)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_15() {
    AS3_ThunkFunc0_Method_22 = &StaticDispatchReceiver_142b33de0::fl_geom_PerspectiveProjection_fieldOfViewGet;
}
}   // namespace f4m_142b33de0

// @f4 0x142b33e00
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::PerspectiveProjection,6,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D>    as3_obj_geom_perspectiveprojection.cpp:52
namespace f4m_142b33e10 {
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
    void fl_geom_PerspectiveProjection_toMatrix3D();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_27)();

// stores a pointer to member
void init_Method_16()
{
    AS3_ThunkFunc0_Method_27 = &PmfOwner::fl_geom_PerspectiveProjection_toMatrix3D;
}
}   // namespace f4m_142b33e10

// @f4 0x142b33e30
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::PerspectiveProjection,0,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Point> >::   as3_obj_geom_perspectiveprojection.cpp:46
namespace f4m_142b33e40 {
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
    void fl_geom_PerspectiveProjection_projectionCenterGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_15)();

// stores a pointer to member
void init_Method_17()
{
    AS3_ThunkFunc0_Method_15 = &PmfOwner::fl_geom_PerspectiveProjection_projectionCenterGet;
}
}   // namespace f4m_142b33e40

// @f4 0x142b33e60
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Point,2,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Point> >::Method''   as3_obj_geom_point.cpp:41
namespace f4m_142b33e70 {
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
    void fl_geom_Point_clone();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_44)();

// stores a pointer to member
void init_Method_18()
{
    AS3_ThunkFunc0_Method_44 = &PmfOwner::fl_geom_Point_clone;
}
}   // namespace f4m_142b33e70

// @f4 0x142b33e90
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Point,7,Scaleform::GFx::ASString>::Method''   as3_obj_geom_point.cpp:46
namespace f4m_142b33ea0 {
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
    void fl_geom_Point_toString();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_3)();

// stores a pointer to member
void init_Method_19()
{
    AS3_ThunkFunc0_Method_3 = &PmfOwner::fl_geom_Point_toString;
}
}   // namespace f4m_142b33ea0

// @f4 0x142b33ec0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Point,0,double>::Method''   as3_obj_geom_point.cpp:39
namespace f4m_142b33ed0 {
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
    void fl_geom_Point_lengthGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_41)();

// stores a pointer to member
void init_Method_20()
{
    AS3_ThunkFunc0_Method_41 = &PmfOwner::fl_geom_Point_lengthGet;
}
}   // namespace f4m_142b33ed0

// @f4 0x142b33ef0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle,2,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Point> >::Method''   as3_obj_geom_rectangle.cpp:63
namespace f4m_142b33f00 {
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
    void fl_geom_Rectangle_bottomRightGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_49)();

// stores a pointer to member
void init_Method_21()
{
    AS3_ThunkFunc0_Method_49 = &PmfOwner::fl_geom_Rectangle_bottomRightGet;
}
}   // namespace f4m_142b33f00

// @f4 0x142b33f20
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle,4,double>::Method''   as3_obj_geom_rectangle.cpp:65
namespace f4m_142b33f30 {
struct StaticDispatchReceiver_142b33f30State {};
struct StaticDispatchReceiver_142b33f30Target {};
class StaticDispatchReceiver_142b33f30 : public StaticDispatchReceiver_142b33f30State, public StaticDispatchReceiver_142b33f30Target {
public:
    void fl_geom_Rectangle_leftGet(void* event);
};

extern void (StaticDispatchReceiver_142b33f30::*AS3_ThunkFunc0_Method_2)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_22() {
    AS3_ThunkFunc0_Method_2 = &StaticDispatchReceiver_142b33f30::fl_geom_Rectangle_leftGet;
}
}   // namespace f4m_142b33f30

// @f4 0x142b33f50
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle,6,double>::Method''   as3_obj_geom_rectangle.cpp:67
namespace f4m_142b33f60 {
struct StaticDispatchReceiver_142b33f60State {};
struct StaticDispatchReceiver_142b33f60Target {};
class StaticDispatchReceiver_142b33f60 : public StaticDispatchReceiver_142b33f60State, public StaticDispatchReceiver_142b33f60Target {
public:
    void fl_geom_Rectangle_rightGet(void* event);
};

extern void (StaticDispatchReceiver_142b33f60::*AS3_ThunkFunc0_Method_4)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_23() {
    AS3_ThunkFunc0_Method_4 = &StaticDispatchReceiver_142b33f60::fl_geom_Rectangle_rightGet;
}
}   // namespace f4m_142b33f60

// @f4 0x142b33f80
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle,8,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Point> >::Method''   as3_obj_geom_rectangle.cpp:69
namespace f4m_142b33f90 {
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
    void fl_geom_Rectangle_sizeGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_5)();

// stores a pointer to member
void init_Method_24()
{
    AS3_ThunkFunc0_Method_5 = &PmfOwner::fl_geom_Rectangle_sizeGet;
}
}   // namespace f4m_142b33f90

// @f4 0x142b33fb0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle,10,double>::Method''   as3_obj_geom_rectangle.cpp:71
namespace f4m_142b33fc0 {
struct StaticDispatchReceiver_142b33fc0State {};
struct StaticDispatchReceiver_142b33fc0Target {};
class StaticDispatchReceiver_142b33fc0 : public StaticDispatchReceiver_142b33fc0State, public StaticDispatchReceiver_142b33fc0Target {
public:
    void fl_geom_Rectangle_topGet(void* event);
};

extern void (StaticDispatchReceiver_142b33fc0::*AS3_ThunkFunc0_Method_6)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_25() {
    AS3_ThunkFunc0_Method_6 = &StaticDispatchReceiver_142b33fc0::fl_geom_Rectangle_topGet;
}
}   // namespace f4m_142b33fc0

// @f4 0x142b33fe0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle,0,double>::Method''   as3_obj_geom_rectangle.cpp:61
namespace f4m_142b33ff0 {
struct StaticDispatchReceiver_142b33ff0State {};
struct StaticDispatchReceiver_142b33ff0Target {};
class StaticDispatchReceiver_142b33ff0 : public StaticDispatchReceiver_142b33ff0State, public StaticDispatchReceiver_142b33ff0Target {
public:
    void fl_geom_Rectangle_bottomGet(void* event);
};

extern void (StaticDispatchReceiver_142b33ff0::*AS3_ThunkFunc0_Method_46)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_26() {
    AS3_ThunkFunc0_Method_46 = &StaticDispatchReceiver_142b33ff0::fl_geom_Rectangle_bottomGet;
}
}   // namespace f4m_142b33ff0

// @f4 0x142b34010
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle,23,bool>::Method''   as3_obj_geom_rectangle.cpp:84
namespace f4m_142b34020 {
struct StaticDispatchReceiver_142b34020State {};
struct StaticDispatchReceiver_142b34020Target {};
class StaticDispatchReceiver_142b34020 : public StaticDispatchReceiver_142b34020State, public StaticDispatchReceiver_142b34020Target {
public:
    void fl_geom_Rectangle_isEmpty(void* event);
};

extern void (StaticDispatchReceiver_142b34020::*AS3_ThunkFunc0_Method_20)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_27() {
    AS3_ThunkFunc0_Method_20 = &StaticDispatchReceiver_142b34020::fl_geom_Rectangle_isEmpty;
}
}   // namespace f4m_142b34020

// @f4 0x142b34040
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle,26,Scaleform::GFx::AS3::Value const >::Method''   as3_obj_geom_rectangle.cpp:87
namespace f4m_142b34050 {
struct StaticDispatchReceiver_142b34050State {};
struct StaticDispatchReceiver_142b34050Target {};
class StaticDispatchReceiver_142b34050 : public StaticDispatchReceiver_142b34050State, public StaticDispatchReceiver_142b34050Target {
public:
    void fl_geom_Rectangle_setEmpty(void* event);
};

extern void (StaticDispatchReceiver_142b34050::*AS3_ThunkFunc0_Method_26)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_28() {
    AS3_ThunkFunc0_Method_26 = &StaticDispatchReceiver_142b34050::fl_geom_Rectangle_setEmpty;
}
}   // namespace f4m_142b34050

// @f4 0x142b34070
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle,27,Scaleform::GFx::ASString>::Method''   as3_obj_geom_rectangle.cpp:88
namespace f4m_142b34080 {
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
    void fl_geom_Rectangle_toString();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_29)();

// stores a pointer to member
void init_Method_29()
{
    AS3_ThunkFunc0_Method_29 = &PmfOwner::fl_geom_Rectangle_toString;
}
}   // namespace f4m_142b34080

// @f4 0x142b340a0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle,12,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Point> >::Method''   as3_obj_geom_rectangle.cpp:73
namespace f4m_142b340b0 {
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
    void fl_geom_Rectangle_topLeftGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_9)();

// stores a pointer to member
void init_Method_30()
{
    AS3_ThunkFunc0_Method_9 = &PmfOwner::fl_geom_Rectangle_topLeftGet;
}
}   // namespace f4m_142b340b0

// @f4 0x142b340d0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle,14,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle> >::Method'   as3_obj_geom_rectangle.cpp:75
namespace f4m_142b340e0 {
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
    void fl_geom_Rectangle_clone();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_12)();

// stores a pointer to member
void init_Method_31()
{
    AS3_ThunkFunc0_Method_12 = &PmfOwner::fl_geom_Rectangle_clone;
}
}   // namespace f4m_142b340e0

// @f4 0x142b34100
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Transform,2,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::ColorTransform> >::Met   as3_obj_geom_transform.cpp:52
namespace f4m_142b34110 {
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
    void fl_geom_Transform_concatenatedColorTransformGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_16)();

// stores a pointer to member
void init_Method_32()
{
    AS3_ThunkFunc0_Method_16 = &PmfOwner::fl_geom_Transform_concatenatedColorTransformGet;
}
}   // namespace f4m_142b34110

// @f4 0x142b34130
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Transform,3,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Matrix> >::Method''   as3_obj_geom_transform.cpp:53
namespace f4m_142b34140 {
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
    void fl_geom_Transform_concatenatedMatrixGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_17)();

// stores a pointer to member
void init_Method_33()
{
    AS3_ThunkFunc0_Method_17 = &PmfOwner::fl_geom_Transform_concatenatedMatrixGet;
}
}   // namespace f4m_142b34140

// @f4 0x142b34160
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Transform,4,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Matrix> >::Method''   as3_obj_geom_transform.cpp:54
namespace f4m_142b34170 {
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
    void fl_geom_Transform_matrixGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_19)();

// stores a pointer to member
void init_Method_34()
{
    AS3_ThunkFunc0_Method_19 = &PmfOwner::fl_geom_Transform_matrixGet;
}
}   // namespace f4m_142b34170

// @f4 0x142b34190
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Transform,6,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D> >::Method''   as3_obj_geom_transform.cpp:56
namespace f4m_142b341a0 {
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
    void fl_geom_Transform_matrix3DGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_24)();

// stores a pointer to member
void init_Method_35()
{
    AS3_ThunkFunc0_Method_24 = &PmfOwner::fl_geom_Transform_matrix3DGet;
}
}   // namespace f4m_142b341a0

// @f4 0x142b341c0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Transform,8,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::PerspectiveProjection>   as3_obj_geom_transform.cpp:58
namespace f4m_142b341d0 {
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
    void fl_geom_Transform_perspectiveProjectionGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_28)();

// stores a pointer to member
void init_Method_36()
{
    AS3_ThunkFunc0_Method_28 = &PmfOwner::fl_geom_Transform_perspectiveProjectionGet;
}
}   // namespace f4m_142b341d0

// @f4 0x142b341f0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Transform,10,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle> >::Method'   as3_obj_geom_transform.cpp:60
namespace f4m_142b34200 {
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
    void fl_geom_Transform_pixelBoundsGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_31)();

// stores a pointer to member
void init_Method_37()
{
    AS3_ThunkFunc0_Method_31 = &PmfOwner::fl_geom_Transform_pixelBoundsGet;
}
}   // namespace f4m_142b34200

// @f4 0x142b34220
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Transform,0,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::ColorTransform> >::Met   as3_obj_geom_transform.cpp:50
namespace f4m_142b34230 {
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
    void fl_geom_Transform_colorTransformGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_14)();

// stores a pointer to member
void init_Method_38()
{
    AS3_ThunkFunc0_Method_14 = &PmfOwner::fl_geom_Transform_colorTransformGet;
}
}   // namespace f4m_142b34230

// @f4 0x142b34250
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D,1,double>::Method''   as3_obj_geom_vector3d.cpp:63
namespace f4m_142b34260 {
struct StaticDispatchReceiver_142b34260State {};
struct StaticDispatchReceiver_142b34260Target {};
class StaticDispatchReceiver_142b34260 : public StaticDispatchReceiver_142b34260State, public StaticDispatchReceiver_142b34260Target {
public:
    void fl_geom_Vector3D_lengthSquaredGet(void* event);
};

extern void (StaticDispatchReceiver_142b34260::*AS3_ThunkFunc0_Method_38)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_39() {
    AS3_ThunkFunc0_Method_38 = &StaticDispatchReceiver_142b34260::fl_geom_Vector3D_lengthSquaredGet;
}
}   // namespace f4m_142b34260

// @f4 0x142b34280
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D,3,double>::Method''   as3_obj_geom_vector3d.cpp:65
namespace f4m_142b34290 {
struct StaticDispatchReceiver_142b34290State {};
struct StaticDispatchReceiver_142b34290Target {};
class StaticDispatchReceiver_142b34290 : public StaticDispatchReceiver_142b34290State, public StaticDispatchReceiver_142b34290Target {
public:
    void fl_geom_Vector3D_xGet(void* event);
};

extern void (StaticDispatchReceiver_142b34290::*AS3_ThunkFunc0_Method_39)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_40() {
    AS3_ThunkFunc0_Method_39 = &StaticDispatchReceiver_142b34290::fl_geom_Vector3D_xGet;
}
}   // namespace f4m_142b34290

// @f4 0x142b342b0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D,5,double>::Method''   as3_obj_geom_vector3d.cpp:67
namespace f4m_142b342c0 {
struct StaticDispatchReceiver_142b342c0State {};
struct StaticDispatchReceiver_142b342c0Target {};
class StaticDispatchReceiver_142b342c0 : public StaticDispatchReceiver_142b342c0State, public StaticDispatchReceiver_142b342c0Target {
public:
    void fl_geom_Vector3D_yGet(void* event);
};

extern void (StaticDispatchReceiver_142b342c0::*AS3_ThunkFunc0_Method_43)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_41() {
    AS3_ThunkFunc0_Method_43 = &StaticDispatchReceiver_142b342c0::fl_geom_Vector3D_yGet;
}
}   // namespace f4m_142b342c0

// @f4 0x142b342e0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D,7,double>::Method''   as3_obj_geom_vector3d.cpp:69
namespace f4m_142b342f0 {
struct StaticDispatchReceiver_142b342f0State {};
struct StaticDispatchReceiver_142b342f0Target {};
class StaticDispatchReceiver_142b342f0 : public StaticDispatchReceiver_142b342f0State, public StaticDispatchReceiver_142b342f0Target {
public:
    void fl_geom_Vector3D_zGet(void* event);
};

extern void (StaticDispatchReceiver_142b342f0::*AS3_ThunkFunc0_Method_45)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_42() {
    AS3_ThunkFunc0_Method_45 = &StaticDispatchReceiver_142b342f0::fl_geom_Vector3D_zGet;
}
}   // namespace f4m_142b342f0

// @f4 0x142b34310
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D,9,double>::Method''   as3_obj_geom_vector3d.cpp:71
namespace f4m_142b34320 {
struct StaticDispatchReceiver_142b34320State {};
struct StaticDispatchReceiver_142b34320Target {};
class StaticDispatchReceiver_142b34320 : public StaticDispatchReceiver_142b34320State, public StaticDispatchReceiver_142b34320Target {
public:
    void fl_geom_Vector3D_wGet(void* event);
};

extern void (StaticDispatchReceiver_142b34320::*AS3_ThunkFunc0_Method_48)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_43() {
    AS3_ThunkFunc0_Method_48 = &StaticDispatchReceiver_142b34320::fl_geom_Vector3D_wGet;
}
}   // namespace f4m_142b34320

// @f4 0x142b34340
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D,0,double>::Method''   as3_obj_geom_vector3d.cpp:62
namespace f4m_142b34350 {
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
    void fl_geom_Vector3D_lengthGet();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_35)();

// stores a pointer to member
void init_Method_44()
{
    AS3_ThunkFunc0_Method_35 = &PmfOwner::fl_geom_Vector3D_lengthGet;
}
}   // namespace f4m_142b34350

// @f4 0x142b34370
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D,18,Scaleform::GFx::AS3::Value const >::Method''   as3_obj_geom_vector3d.cpp:80
namespace f4m_142b34380 {
struct StaticDispatchReceiver_142b34380State {};
struct StaticDispatchReceiver_142b34380Target {};
class StaticDispatchReceiver_142b34380 : public StaticDispatchReceiver_142b34380State, public StaticDispatchReceiver_142b34380Target {
public:
    void fl_geom_Vector3D_negate(void* event);
};

extern void (StaticDispatchReceiver_142b34380::*AS3_ThunkFunc0_Method_8)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_45() {
    AS3_ThunkFunc0_Method_8 = &StaticDispatchReceiver_142b34380::fl_geom_Vector3D_negate;
}
}   // namespace f4m_142b34380

// @f4 0x142b343a0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D,19,double>::Method''   as3_obj_geom_vector3d.cpp:81
namespace f4m_142b343b0 {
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
    void fl_geom_Vector3D_normalize();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_10)();

// stores a pointer to member
void init_Method_46()
{
    AS3_ThunkFunc0_Method_10 = &PmfOwner::fl_geom_Vector3D_normalize;
}
}   // namespace f4m_142b343b0

// @f4 0x142b343d0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D,20,Scaleform::GFx::AS3::Value const >::Method''   as3_obj_geom_vector3d.cpp:82
namespace f4m_142b343e0 {
struct StaticDispatchReceiver_142b343e0State {};
struct StaticDispatchReceiver_142b343e0Target {};
class StaticDispatchReceiver_142b343e0 : public StaticDispatchReceiver_142b343e0State, public StaticDispatchReceiver_142b343e0Target {
public:
    void fl_geom_Vector3D_project(void* event);
};

extern void (StaticDispatchReceiver_142b343e0::*AS3_ThunkFunc0_Method_11)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_47() {
    AS3_ThunkFunc0_Method_11 = &StaticDispatchReceiver_142b343e0::fl_geom_Vector3D_project;
}
}   // namespace f4m_142b343e0

// @f4 0x142b34400
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D,23,Scaleform::GFx::ASString>::Method''   as3_obj_geom_vector3d.cpp:85
namespace f4m_142b34410 {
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
    void fl_geom_Vector3D_toString();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method_13)();

// stores a pointer to member
void init_Method_48()
{
    AS3_ThunkFunc0_Method_13 = &PmfOwner::fl_geom_Vector3D_toString;
}
}   // namespace f4m_142b34410

// @f4 0x142b34430
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D,11,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D> >::Method''   as3_obj_geom_vector3d.cpp:73
namespace f4m_142b34440 {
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
    void fl_geom_Vector3D_clone();
};

extern void (PmfOwner::*AS3_ThunkFunc0_Method)();

// stores a pointer to member
void init_Method_49()
{
    AS3_ThunkFunc0_Method = &PmfOwner::fl_geom_Vector3D_clone;
}
}   // namespace f4m_142b34440

// @f4 0x142b34460
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::ColorTransform,1,Scaleform::GFx::AS3::Value const ,unsigned long>::Method''   as3_obj_geom_colortransform.cpp:36
namespace f4m_142b34470 {
struct StaticDispatchReceiver_142b34470State {};
struct StaticDispatchReceiver_142b34470Target {};
class StaticDispatchReceiver_142b34470 : public StaticDispatchReceiver_142b34470State, public StaticDispatchReceiver_142b34470Target {
public:
    void fl_geom_ColorTransform_colorSet(void* event);
};

extern void (StaticDispatchReceiver_142b34470::*AS3_ThunkFunc1_Method_11)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_50() {
    AS3_ThunkFunc1_Method_11 = &StaticDispatchReceiver_142b34470::fl_geom_ColorTransform_colorSet;
}
}   // namespace f4m_142b34470

// @f4 0x142b34490
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::ColorTransform,2,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_geom::ColorTran   as3_obj_geom_colortransform.cpp:37
namespace f4m_142b344a0 {
struct StaticDispatchReceiver_142b344a0State {};
struct StaticDispatchReceiver_142b344a0Target {};
class StaticDispatchReceiver_142b344a0 : public StaticDispatchReceiver_142b344a0State, public StaticDispatchReceiver_142b344a0Target {
public:
    void fl_geom_ColorTransform_concat(void* event);
};

extern void (StaticDispatchReceiver_142b344a0::*AS3_ThunkFunc1_Method_17)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_51() {
    AS3_ThunkFunc1_Method_17 = &StaticDispatchReceiver_142b344a0::fl_geom_ColorTransform_concat;
}
}   // namespace f4m_142b344a0

// @f4 0x142b344c0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D,2,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *>::Me   as3_obj_geom_matrix3d.cpp:85
namespace f4m_142b344d0 {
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
    void fl_geom_Matrix3D_positionSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_18)();

// stores a pointer to member
void init_Method_52()
{
    AS3_ThunkFunc1_Method_18 = &PmfOwner::fl_geom_Matrix3D_positionSet;
}
}   // namespace f4m_142b344d0

// @f4 0x142b344f0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D,4,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_vec::Vector_double *>   as3_obj_geom_matrix3d.cpp:87
namespace f4m_142b34500 {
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
    void fl_geom_Matrix3D_rawDataSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_19)();

// stores a pointer to member
void init_Method_53()
{
    AS3_ThunkFunc1_Method_19 = &PmfOwner::fl_geom_Matrix3D_rawDataSet;
}
}   // namespace f4m_142b34500

// @f4 0x142b34520
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D,5,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D *>::Me   as3_obj_geom_matrix3d.cpp:88
namespace f4m_142b34530 {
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
    void fl_geom_Matrix3D_append();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_20)();

// stores a pointer to member
void init_Method_54()
{
    AS3_ThunkFunc1_Method_20 = &PmfOwner::fl_geom_Matrix3D_append;
}
}   // namespace f4m_142b34530

// @f4 0x142b34550
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D,10,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object>,Scalefor   as3_obj_geom_matrix3d.cpp:93
namespace f4m_142b34560 {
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
    void fl_geom_Matrix3D_decompose();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_21)();

// stores a pointer to member
void init_Method_55()
{
    AS3_ThunkFunc1_Method_21 = &PmfOwner::fl_geom_Matrix3D_decompose;
}
}   // namespace f4m_142b34560

// @f4 0x142b34580
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D,17,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D *>::M   as3_obj_geom_matrix3d.cpp:100
namespace f4m_142b34590 {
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
    void fl_geom_Matrix3D_prepend();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_22)();

// stores a pointer to member
void init_Method_56()
{
    AS3_ThunkFunc1_Method_22 = &PmfOwner::fl_geom_Matrix3D_prepend;
}
}   // namespace f4m_142b34590

// @f4 0x142b345b0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D,22,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D>,Scaleform::G   as3_obj_geom_matrix3d.cpp:105
namespace f4m_142b345c0 {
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
    void fl_geom_Matrix3D_transformVector();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_23)();

// stores a pointer to member
void init_Method_57()
{
    AS3_ThunkFunc1_Method_23 = &PmfOwner::fl_geom_Matrix3D_transformVector;
}
}   // namespace f4m_142b345c0

// @f4 0x142b345e0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D,11,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D>,Scaleform::G   as3_obj_geom_matrix3d.cpp:94
namespace f4m_142b345f0 {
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
    void fl_geom_Matrix3D_deltaTransformVector();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_24)();

// stores a pointer to member
void init_Method_58()
{
    AS3_ThunkFunc1_Method_24 = &PmfOwner::fl_geom_Matrix3D_deltaTransformVector;
}
}   // namespace f4m_142b345f0

// @f4 0x142b34610
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::Matrix,1,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_geom::Matrix *>::Method   as3_obj_geom_matrix.cpp:96
namespace f4m_142b34620 {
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
    void fl_geom_Matrix_concat();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_25)();

// stores a pointer to member
void init_Method_59()
{
    AS3_ThunkFunc1_Method_25 = &PmfOwner::fl_geom_Matrix_concat;
}
}   // namespace f4m_142b34620

// @f4 0x142b34640
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::Matrix,4,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Point>,Scaleform::GFx::AS   as3_obj_geom_matrix.cpp:99
namespace f4m_142b34650 {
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
    void fl_geom_Matrix_deltaTransformPoint();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_26)();

// stores a pointer to member
void init_Method_60()
{
    AS3_ThunkFunc1_Method_26 = &PmfOwner::fl_geom_Matrix_deltaTransformPoint;
}
}   // namespace f4m_142b34650

// @f4 0x142b34670
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::Matrix,7,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_geom_matrix.cpp:102
namespace f4m_142b34680 {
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
    void fl_geom_Matrix_rotate();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_9)();

// stores a pointer to member
void init_Method_61()
{
    AS3_ThunkFunc1_Method_9 = &PmfOwner::fl_geom_Matrix_rotate;
}
}   // namespace f4m_142b34680

// @f4 0x142b346a0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::Matrix,10,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Point>,Scaleform::GFx::A   as3_obj_geom_matrix.cpp:105
namespace f4m_142b346b0 {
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
    void fl_geom_Matrix_transformPoint();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_27)();

// stores a pointer to member
void init_Method_62()
{
    AS3_ThunkFunc1_Method_27 = &PmfOwner::fl_geom_Matrix_transformPoint;
}
}   // namespace f4m_142b346b0

// @f4 0x142b346d0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::PerspectiveProjection,1,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_geom::Po   as3_obj_geom_perspectiveprojection.cpp:47
namespace f4m_142b346e0 {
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
    void fl_geom_PerspectiveProjection_projectionCenterSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_28)();

// stores a pointer to member
void init_Method_63()
{
    AS3_ThunkFunc1_Method_28 = &PmfOwner::fl_geom_PerspectiveProjection_projectionCenterSet;
}
}   // namespace f4m_142b346e0

// @f4 0x142b34700
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::PerspectiveProjection,3,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_geom_perspectiveprojection.cpp:49
namespace f4m_142b34710 {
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
    void fl_geom_PerspectiveProjection_focalLengthSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_7)();

// stores a pointer to member
void init_Method_64()
{
    AS3_ThunkFunc1_Method_7 = &PmfOwner::fl_geom_PerspectiveProjection_focalLengthSet;
}
}   // namespace f4m_142b34710

// @f4 0x142b34730
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::PerspectiveProjection,5,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_geom_perspectiveprojection.cpp:51
namespace f4m_142b34740 {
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
    void fl_geom_PerspectiveProjection_fieldOfViewSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_8)();

// stores a pointer to member
void init_Method_65()
{
    AS3_ThunkFunc1_Method_8 = &PmfOwner::fl_geom_PerspectiveProjection_fieldOfViewSet;
}
}   // namespace f4m_142b34740

// @f4 0x142b34760
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::Point,1,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Point>,Scaleform::GFx::AS3   as3_obj_geom_point.cpp:40
namespace f4m_142b34770 {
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
    void fl_geom_Point_add();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_29)();

// stores a pointer to member
void init_Method_66()
{
    AS3_ThunkFunc1_Method_29 = &PmfOwner::fl_geom_Point_add;
}
}   // namespace f4m_142b34770

// @f4 0x142b34790
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::Point,3,bool,Scaleform::GFx::AS3::Instances::fl_geom::Point *>::Method''   as3_obj_geom_point.cpp:42
namespace f4m_142b347a0 {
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
    void fl_geom_Point_equals();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_30)();

// stores a pointer to member
void init_Method_67()
{
    AS3_ThunkFunc1_Method_30 = &PmfOwner::fl_geom_Point_equals;
}
}   // namespace f4m_142b347a0

// @f4 0x142b347c0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::Point,4,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_geom_point.cpp:43
namespace f4m_142b347d0 {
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
    void fl_geom_Point_normalize();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_14)();

// stores a pointer to member
void init_Method_68()
{
    AS3_ThunkFunc1_Method_14 = &PmfOwner::fl_geom_Point_normalize;
}
}   // namespace f4m_142b347d0

// @f4 0x142b347f0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::Point,6,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Point>,Scaleform::GFx::AS3   as3_obj_geom_point.cpp:45
namespace f4m_142b34800 {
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
    void fl_geom_Point_subtract();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_31)();

// stores a pointer to member
void init_Method_69()
{
    AS3_ThunkFunc1_Method_31 = &PmfOwner::fl_geom_Point_subtract;
}
}   // namespace f4m_142b34800

// @f4 0x142b34820
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle,1,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_geom_rectangle.cpp:62
namespace f4m_142b34830 {
struct StaticDispatchReceiver_142b34830State {};
struct StaticDispatchReceiver_142b34830Target {};
class StaticDispatchReceiver_142b34830 : public StaticDispatchReceiver_142b34830State, public StaticDispatchReceiver_142b34830Target {
public:
    void fl_geom_Rectangle_bottomSet(void* event);
};

extern void (StaticDispatchReceiver_142b34830::*AS3_ThunkFunc1_Method_16)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Method_70() {
    AS3_ThunkFunc1_Method_16 = &StaticDispatchReceiver_142b34830::fl_geom_Rectangle_bottomSet;
}
}   // namespace f4m_142b34830

// @f4 0x142b34850
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle,3,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_geom::Point *>::Meth   as3_obj_geom_rectangle.cpp:64
namespace f4m_142b34860 {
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
    void fl_geom_Rectangle_bottomRightSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_32)();

// stores a pointer to member
void init_Method_71()
{
    AS3_ThunkFunc1_Method_32 = &PmfOwner::fl_geom_Rectangle_bottomRightSet;
}
}   // namespace f4m_142b34860

// @f4 0x142b34880
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle,5,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_geom_rectangle.cpp:66
namespace f4m_142b34890 {
struct Base1
{
	int a;
};
struct Base2
{
	int b;
};
struct Owner : Base1, Base2
{
	void fl_geom_Rectangle_leftSet();
};

extern void (Owner::*AS3_ThunkFunc1_Method)();

void init_Method_72()
{
	AS3_ThunkFunc1_Method = &Owner::fl_geom_Rectangle_leftSet;
}
}   // namespace f4m_142b34890

// @f4 0x142b348b0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle,7,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_geom_rectangle.cpp:68
namespace f4m_142b348c0 {
struct Base1
{
	int a;
};
struct Base2
{
	int b;
};
struct Owner : Base1, Base2
{
	void fl_geom_Rectangle_rightSet();
};

extern void (Owner::*AS3_ThunkFunc1_Method_2)();

void init_Method_73()
{
	AS3_ThunkFunc1_Method_2 = &Owner::fl_geom_Rectangle_rightSet;
}
}   // namespace f4m_142b348c0

// @f4 0x142b348e0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle,9,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_geom::Point *>::Meth   as3_obj_geom_rectangle.cpp:70
namespace f4m_142b348f0 {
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
    void fl_geom_Rectangle_sizeSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_33)();

// stores a pointer to member
void init_Method_74()
{
    AS3_ThunkFunc1_Method_33 = &PmfOwner::fl_geom_Rectangle_sizeSet;
}
}   // namespace f4m_142b348f0

// @f4 0x142b34910
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle,16,bool,Scaleform::GFx::AS3::Instances::fl_geom::Point *>::Method''   as3_obj_geom_rectangle.cpp:77
namespace f4m_142b34920 {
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
    void fl_geom_Rectangle_containsPoint();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_34)();

// stores a pointer to member
void init_Method_75()
{
    AS3_ThunkFunc1_Method_34 = &PmfOwner::fl_geom_Rectangle_containsPoint;
}
}   // namespace f4m_142b34920

// @f4 0x142b34940
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle,17,bool,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *>::Method''   as3_obj_geom_rectangle.cpp:78
namespace f4m_142b34950 {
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
    void fl_geom_Rectangle_containsRect();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_5)();

// stores a pointer to member
void init_Method_76()
{
    AS3_ThunkFunc1_Method_5 = &PmfOwner::fl_geom_Rectangle_containsRect;
}
}   // namespace f4m_142b34950

// @f4 0x142b34970
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle,18,bool,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *>::Method''   as3_obj_geom_rectangle.cpp:79
namespace f4m_142b34980 {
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
    void fl_geom_Rectangle_equals();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_35)();

// stores a pointer to member
void init_Method_77()
{
    AS3_ThunkFunc1_Method_35 = &PmfOwner::fl_geom_Rectangle_equals;
}
}   // namespace f4m_142b34980

// @f4 0x142b349a0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle,20,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_geom::Point *>::Met   as3_obj_geom_rectangle.cpp:81
namespace f4m_142b349b0 {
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
    void fl_geom_Rectangle_inflatePoint();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_6)();

// stores a pointer to member
void init_Method_78()
{
    AS3_ThunkFunc1_Method_6 = &PmfOwner::fl_geom_Rectangle_inflatePoint;
}
}   // namespace f4m_142b349b0

// @f4 0x142b349d0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle,21,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle>,Scaleform:   as3_obj_geom_rectangle.cpp:82
namespace f4m_142b349e0 {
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
    void fl_geom_Rectangle_intersection();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_36)();

// stores a pointer to member
void init_Method_79()
{
    AS3_ThunkFunc1_Method_36 = &PmfOwner::fl_geom_Rectangle_intersection;
}
}   // namespace f4m_142b349e0

// @f4 0x142b34a00
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle,22,bool,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle *>::Method''   as3_obj_geom_rectangle.cpp:83
namespace f4m_142b34a10 {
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
    void fl_geom_Rectangle_intersects();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_37)();

// stores a pointer to member
void init_Method_80()
{
    AS3_ThunkFunc1_Method_37 = &PmfOwner::fl_geom_Rectangle_intersects;
}
}   // namespace f4m_142b34a10

// @f4 0x142b34a30
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle,25,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_geom::Point *>::Met   as3_obj_geom_rectangle.cpp:86
namespace f4m_142b34a40 {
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
    void fl_geom_Rectangle_offsetPoint();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_38)();

// stores a pointer to member
void init_Method_81()
{
    AS3_ThunkFunc1_Method_38 = &PmfOwner::fl_geom_Rectangle_offsetPoint;
}
}   // namespace f4m_142b34a40

// @f4 0x142b34a60
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle,28,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle>,Scaleform:   as3_obj_geom_rectangle.cpp:89
namespace f4m_142b34a70 {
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
    void fl_geom_Rectangle_union();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_39)();

// stores a pointer to member
void init_Method_82()
{
    AS3_ThunkFunc1_Method_39 = &PmfOwner::fl_geom_Rectangle_union;
}
}   // namespace f4m_142b34a70

// @f4 0x142b34a90
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle,11,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_geom_rectangle.cpp:72
namespace f4m_142b34aa0 {
struct Base1
{
	int a;
};
struct Base2
{
	int b;
};
struct Owner : Base1, Base2
{
	void fl_geom_Rectangle_topSet();
};

extern void (Owner::*AS3_ThunkFunc1_Method_3)();

void init_Method_83()
{
	AS3_ThunkFunc1_Method_3 = &Owner::fl_geom_Rectangle_topSet;
}
}   // namespace f4m_142b34aa0

// @f4 0x142b34ac0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle,13,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_geom::Point *>::Met   as3_obj_geom_rectangle.cpp:74
namespace f4m_142b34ad0 {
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
    void fl_geom_Rectangle_topLeftSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_40)();

// stores a pointer to member
void init_Method_84()
{
    AS3_ThunkFunc1_Method_40 = &PmfOwner::fl_geom_Rectangle_topLeftSet;
}
}   // namespace f4m_142b34ad0

// @f4 0x142b34af0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::Transform,1,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_geom::ColorTransform   as3_obj_geom_transform.cpp:51
namespace f4m_142b34b00 {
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
    void fl_geom_Transform_colorTransformSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_41)();

// stores a pointer to member
void init_Method_85()
{
    AS3_ThunkFunc1_Method_41 = &PmfOwner::fl_geom_Transform_colorTransformSet;
}
}   // namespace f4m_142b34b00

// @f4 0x142b34b20
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::Transform,5,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_geom::Matrix *>::Met   as3_obj_geom_transform.cpp:55
namespace f4m_142b34b30 {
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
    void fl_geom_Transform_matrixSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_42)();

// stores a pointer to member
void init_Method_86()
{
    AS3_ThunkFunc1_Method_42 = &PmfOwner::fl_geom_Transform_matrixSet;
}
}   // namespace f4m_142b34b30

// @f4 0x142b34b50
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::Transform,7,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D *>::M   as3_obj_geom_transform.cpp:57
namespace f4m_142b34b60 {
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
    void fl_geom_Transform_matrix3DSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_43)();

// stores a pointer to member
void init_Method_87()
{
    AS3_ThunkFunc1_Method_43 = &PmfOwner::fl_geom_Transform_matrix3DSet;
}
}   // namespace f4m_142b34b60

// @f4 0x142b34b80
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::Transform,9,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_geom::PerspectivePro   as3_obj_geom_transform.cpp:59
namespace f4m_142b34b90 {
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
    void fl_geom_Transform_perspectiveProjectionSet();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_44)();

// stores a pointer to member
void init_Method_88()
{
    AS3_ThunkFunc1_Method_44 = &PmfOwner::fl_geom_Transform_perspectiveProjectionSet;
}
}   // namespace f4m_142b34b90

// @f4 0x142b34bb0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::Transform,11,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D>,Scaleform::   as3_obj_geom_transform.cpp:61
namespace f4m_142b34bc0 {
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
    void fl_geom_Transform_getRelativeMatrix3D();
};

extern void (PmfOwner::*AS3_ThunkFunc1_Method_45)();

// stores a pointer to member
void init_Method_89()
{
    AS3_ThunkFunc1_Method_45 = &PmfOwner::fl_geom_Transform_getRelativeMatrix3D;
}
}   // namespace f4m_142b34bc0

// @f4 0x142b34be0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D,2,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_geom_vector3d.cpp:64
namespace f4m_142b34bf0 {
struct Base1
{
	int a;
};
struct Base2
{
	int b;
};
struct Owner : Base1, Base2
{
	void fl_geom_Vector3D_xSet();
};

extern void (Owner::*AS3_ThunkFunc1_Method_10)();

void init_Method_90()
{
	AS3_ThunkFunc1_Method_10 = &Owner::fl_geom_Vector3D_xSet;
}
}   // namespace f4m_142b34bf0

// @f4 0x142b34c10
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D,4,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_geom_vector3d.cpp:66
namespace f4m_142b34c20 {
struct Base1
{
	int a;
};
struct Base2
{
	int b;
};
struct Owner : Base1, Base2
{
	void fl_geom_Vector3D_ySet();
};

extern void (Owner::*AS3_ThunkFunc1_Method_12)();

void init_Method_91()
{
	AS3_ThunkFunc1_Method_12 = &Owner::fl_geom_Vector3D_ySet;
}
}   // namespace f4m_142b34c20

// @f4 0x142b34c40
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D,6,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_geom_vector3d.cpp:68
namespace f4m_142b34c50 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_geom_Vector3D_zSet();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_13)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_92()
{
	AS3_ThunkFunc1_Method_13 = &MemberOwner::fl_geom_Vector3D_zSet;
}
}   // namespace f4m_142b34c50

// @f4 0x142b34c70
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D,8,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_geom_vector3d.cpp:70
namespace f4m_142b34c80 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_geom_Vector3D_wSet();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_15)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_93()
{
	AS3_ThunkFunc1_Method_15 = &MemberOwner::fl_geom_Vector3D_wSet;
}
}   // namespace f4m_142b34c80

// @f4 0x142b34ca0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D,10,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D>,Scaleform::G   as3_obj_geom_vector3d.cpp:72
namespace f4m_142b34cb0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_geom_Vector3D_add();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_46)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_94()
{
	AS3_ThunkFunc1_Method_46 = &MemberOwner::fl_geom_Vector3D_add;
}
}   // namespace f4m_142b34cb0

// @f4 0x142b34cd0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D,16,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *>::M   as3_obj_geom_vector3d.cpp:78
namespace f4m_142b34ce0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_geom_Vector3D_incrementBy();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_47)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_95()
{
	AS3_ThunkFunc1_Method_47 = &MemberOwner::fl_geom_Vector3D_incrementBy;
}
}   // namespace f4m_142b34ce0

// @f4 0x142b34d00
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D,21,Scaleform::GFx::AS3::Value const ,double>::Method''   as3_obj_geom_vector3d.cpp:83
namespace f4m_142b34d10 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_geom_Vector3D_scaleBy();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_4)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_96()
{
	AS3_ThunkFunc1_Method_4 = &MemberOwner::fl_geom_Vector3D_scaleBy;
}
}   // namespace f4m_142b34d10

// @f4 0x142b34d30
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D,22,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D>,Scaleform::G   as3_obj_geom_vector3d.cpp:84
namespace f4m_142b34d40 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_geom_Vector3D_subtract();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_48)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_97()
{
	AS3_ThunkFunc1_Method_48 = &MemberOwner::fl_geom_Vector3D_subtract;
}
}   // namespace f4m_142b34d40

// @f4 0x142b34d60
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D,12,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D>,Scaleform::G   as3_obj_geom_vector3d.cpp:74
namespace f4m_142b34d70 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_geom_Vector3D_crossProduct();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_49)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_98()
{
	AS3_ThunkFunc1_Method_49 = &MemberOwner::fl_geom_Vector3D_crossProduct;
}
}   // namespace f4m_142b34d70

// @f4 0x142b34d90
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D,13,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *>::M   as3_obj_geom_vector3d.cpp:75
namespace f4m_142b34da0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_geom_Vector3D_decrementBy();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_50)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_99()
{
	AS3_ThunkFunc1_Method_50 = &MemberOwner::fl_geom_Vector3D_decrementBy;
}
}   // namespace f4m_142b34da0

// @f4 0x142b34dc0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D,14,double,Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *>::Method''   as3_obj_geom_vector3d.cpp:76
namespace f4m_142b34dd0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_geom_Vector3D_dotProduct();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_51)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_100()
{
	AS3_ThunkFunc1_Method_51 = &MemberOwner::fl_geom_Vector3D_dotProduct;
}
}   // namespace f4m_142b34dd0

// @f4 0x142b34df0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D,21,bool,Scaleform::GFx::AS3::Instances::fl_vec::Vector_object *,Scaleform::GFx::ASString con   as3_obj_geom_matrix3d.cpp:104
namespace f4m_142b34e00 {
// Handler options; only the bit set is initialised.
struct HandlerFlags
{
    uint32_t bits;
    uint32_t reserved;

    HandlerFlags() : bits(0) {}
};

// Registered handler: the function and its options.
struct HandlerEntry
{
    void (*function)();
    HandlerFlags flags;  // 0x08

    explicit HandlerEntry(void (*f)()) : function(f) {}
};

extern HandlerEntry AS3_ThunkFunc2_Method_7;

void fl_geom_Matrix3D_recompose();

// Static initializer: registers the handler with default options.
void init_Method_101()
{
    AS3_ThunkFunc2_Method_7 = HandlerEntry(fl_geom_Matrix3D_recompose);
}
}   // namespace f4m_142b34e00

// @f4 0x142b34e20
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D,23,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_vec::Vector_double *   as3_obj_geom_matrix3d.cpp:106
namespace f4m_142b34e30 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_geom_Matrix3D_transformVectors();
};

extern void (MemberOwner::*AS3_ThunkFunc2_Method)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_102()
{
	AS3_ThunkFunc2_Method = &MemberOwner::fl_geom_Matrix3D_transformVectors;
}
}   // namespace f4m_142b34e30

// @f4 0x142b34e50
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D,14,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D *,dou   as3_obj_geom_matrix3d.cpp:97
namespace f4m_142b34e60 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_geom_Matrix3D_interpolateTo();
};

extern void (MemberOwner::*AS3_ThunkFunc2_Method_8)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_103()
{
	AS3_ThunkFunc2_Method_8 = &MemberOwner::fl_geom_Matrix3D_interpolateTo;
}
}   // namespace f4m_142b34e60

// @f4 0x142b34e80
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_geom::Matrix,8,Scaleform::GFx::AS3::Value const ,double,double>::Method''   as3_obj_geom_matrix.cpp:103
namespace f4m_142b34e90 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_geom_Matrix_scale();
};

extern void (MemberOwner::*AS3_ThunkFunc2_Method_4)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_104()
{
	AS3_ThunkFunc2_Method_4 = &MemberOwner::fl_geom_Matrix_scale;
}
}   // namespace f4m_142b34e90

// @f4 0x142b34eb0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_geom::Matrix,11,Scaleform::GFx::AS3::Value const ,double,double>::Method''   as3_obj_geom_matrix.cpp:106
namespace f4m_142b34ec0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_geom_Matrix_translate();
};

extern void (MemberOwner::*AS3_ThunkFunc2_Method_5)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_105()
{
	AS3_ThunkFunc2_Method_5 = &MemberOwner::fl_geom_Matrix_translate;
}
}   // namespace f4m_142b34ec0

// @f4 0x142b34ee0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Classes::fl_geom::Point,2,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Point>,double,double>::Metho   as3_obj_geom_point.cpp:261
namespace f4m_142b34ef0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_geom_Point_polar();
};

extern void (MemberOwner::*AS3_ThunkFunc2_Method_9)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_106()
{
	AS3_ThunkFunc2_Method_9 = &MemberOwner::fl_geom_Point_polar;
}
}   // namespace f4m_142b34ef0

// @f4 0x142b34f10
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Classes::fl_geom::Point,0,double,Scaleform::GFx::AS3::Instances::fl_geom::Point *,Scaleform::GFx::AS3::Instances::fl_geom   as3_obj_geom_point.cpp:259
namespace f4m_142b34f20 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_geom_Point_distance();
};

extern void (MemberOwner::*AS3_ThunkFunc2_Method_10)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_107()
{
	AS3_ThunkFunc2_Method_10 = &MemberOwner::fl_geom_Point_distance;
}
}   // namespace f4m_142b34f20

// @f4 0x142b34f40
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_geom::Point,5,Scaleform::GFx::AS3::Value const ,double,double>::Method''   as3_obj_geom_point.cpp:44
namespace f4m_142b34f50 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_geom_Point_offset();
};

extern void (MemberOwner::*AS3_ThunkFunc2_Method_6)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_108()
{
	AS3_ThunkFunc2_Method_6 = &MemberOwner::fl_geom_Point_offset;
}
}   // namespace f4m_142b34f50

// @f4 0x142b34f70
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle,19,Scaleform::GFx::AS3::Value const ,double,double>::Method''   as3_obj_geom_rectangle.cpp:80
namespace f4m_142b34f80 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_geom_Rectangle_inflate();
};

extern void (MemberOwner::*AS3_ThunkFunc2_Method_2)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_109()
{
	AS3_ThunkFunc2_Method_2 = &MemberOwner::fl_geom_Rectangle_inflate;
}
}   // namespace f4m_142b34f80

// @f4 0x142b34fa0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle,24,Scaleform::GFx::AS3::Value const ,double,double>::Method''   as3_obj_geom_rectangle.cpp:85
namespace f4m_142b34fb0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_geom_Rectangle_offset();
};

extern void (MemberOwner::*AS3_ThunkFunc2_Method_3)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_110()
{
	AS3_ThunkFunc2_Method_3 = &MemberOwner::fl_geom_Rectangle_offset;
}
}   // namespace f4m_142b34fb0

// @f4 0x142b34fd0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle,15,bool,double,double>::Method''   as3_obj_geom_rectangle.cpp:76
namespace f4m_142b34fe0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_geom_Rectangle_contains();
};

extern void (MemberOwner::*AS3_ThunkFunc2_Method_11)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_111()
{
	AS3_ThunkFunc2_Method_11 = &MemberOwner::fl_geom_Rectangle_contains;
}
}   // namespace f4m_142b34fe0

// @f4 0x142b35000
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Classes::fl_geom::Vector3D,1,double,Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *,Scaleform::GFx::AS3::Instances::f   as3_obj_geom_vector3d.cpp:522
namespace f4m_142b35010 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_geom_Vector3D_distance();
};

extern void (MemberOwner::*AS3_ThunkFunc2_Method_12)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_112()
{
	AS3_ThunkFunc2_Method_12 = &MemberOwner::fl_geom_Vector3D_distance;
}
}   // namespace f4m_142b35010

// @f4 0x142b35030
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Classes::fl_geom::Vector3D,0,double,Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *,Scaleform::GFx::AS3::Instances::f   as3_obj_geom_vector3d.cpp:521
namespace f4m_142b35040 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_geom_Vector3D_angleBetween();
};

extern void (MemberOwner::*AS3_ThunkFunc2_Method_13)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_113()
{
	AS3_ThunkFunc2_Method_13 = &MemberOwner::fl_geom_Vector3D_angleBetween;
}
}   // namespace f4m_142b35040

// @f4 0x142b35060
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D,15,bool,Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *,bool>::Method''   as3_obj_geom_vector3d.cpp:77
namespace f4m_142b35070 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_geom_Vector3D_equals();
};

extern void (MemberOwner::*AS3_ThunkFunc2_Method_14)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_114()
{
	AS3_ThunkFunc2_Method_14 = &MemberOwner::fl_geom_Vector3D_equals;
}
}   // namespace f4m_142b35070

// @f4 0x142b35090
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc3<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D,6,Scaleform::GFx::AS3::Value const ,double,Scaleform::GFx::AS3::Instances::fl_geom::Vector3D   as3_obj_geom_matrix3d.cpp:89
namespace f4m_142b350a0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_geom_Matrix3D_appendRotation();
};

extern void (MemberOwner::*AS3_ThunkFunc3_Method_7)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_115()
{
	AS3_ThunkFunc3_Method_7 = &MemberOwner::fl_geom_Matrix3D_appendRotation;
}
}   // namespace f4m_142b350a0

// @f4 0x142b350c0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc3<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D,7,Scaleform::GFx::AS3::Value const ,double,double,double>::Method''   as3_obj_geom_matrix3d.cpp:90
namespace f4m_142b350d0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_geom_Matrix3D_appendScale();
};

extern void (MemberOwner::*AS3_ThunkFunc3_Method_3)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_116()
{
	AS3_ThunkFunc3_Method_3 = &MemberOwner::fl_geom_Matrix3D_appendScale;
}
}   // namespace f4m_142b350d0

// @f4 0x142b350f0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc3<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D,8,Scaleform::GFx::AS3::Value const ,double,double,double>::Method''   as3_obj_geom_matrix3d.cpp:91
namespace f4m_142b35100 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_geom_Matrix3D_appendTranslation();
};

extern void (MemberOwner::*AS3_ThunkFunc3_Method_4)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_117()
{
	AS3_ThunkFunc3_Method_4 = &MemberOwner::fl_geom_Matrix3D_appendTranslation;
}
}   // namespace f4m_142b35100

// @f4 0x142b35120
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc3<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D,16,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *,Sca   as3_obj_geom_matrix3d.cpp:99
namespace f4m_142b35130 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_geom_Matrix3D_pointAt();
};

extern void (MemberOwner::*AS3_ThunkFunc3_Method_6)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_118()
{
	AS3_ThunkFunc3_Method_6 = &MemberOwner::fl_geom_Matrix3D_pointAt;
}
}   // namespace f4m_142b35130

// @f4 0x142b35150
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc3<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D,18,Scaleform::GFx::AS3::Value const ,double,Scaleform::GFx::AS3::Instances::fl_geom::Vector3   as3_obj_geom_matrix3d.cpp:101
namespace f4m_142b35160 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_geom_Matrix3D_prependRotation();
};

extern void (MemberOwner::*AS3_ThunkFunc3_Method_8)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_119()
{
	AS3_ThunkFunc3_Method_8 = &MemberOwner::fl_geom_Matrix3D_prependRotation;
}
}   // namespace f4m_142b35160

// @f4 0x142b35180
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc3<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D,19,Scaleform::GFx::AS3::Value const ,double,double,double>::Method''   as3_obj_geom_matrix3d.cpp:102
namespace f4m_142b35190 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_geom_Matrix3D_prependScale();
};

extern void (MemberOwner::*AS3_ThunkFunc3_Method)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_120()
{
	AS3_ThunkFunc3_Method = &MemberOwner::fl_geom_Matrix3D_prependScale;
}
}   // namespace f4m_142b35190

// @f4 0x142b351b0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc3<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D,20,Scaleform::GFx::AS3::Value const ,double,double,double>::Method''   as3_obj_geom_matrix3d.cpp:103
namespace f4m_142b351c0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_geom_Matrix3D_prependTranslation();
};

extern void (MemberOwner::*AS3_ThunkFunc3_Method_2)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_121()
{
	AS3_ThunkFunc3_Method_2 = &MemberOwner::fl_geom_Matrix3D_prependTranslation;
}
}   // namespace f4m_142b351c0

// @f4 0x142b351e0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc3<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D,13,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D>,Scaleform::G   as3_obj_geom_matrix3d.cpp:96
namespace f4m_142b351f0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_geom_Matrix3D_interpolate();
};

extern void (MemberOwner::*AS3_ThunkFunc3_Method_5)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_122()
{
	AS3_ThunkFunc3_Method_5 = &MemberOwner::fl_geom_Matrix3D_interpolate;
}
}   // namespace f4m_142b351f0

// @f4 0x142b35210
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc3<Scaleform::GFx::AS3::Classes::fl_geom::Point,1,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_geom::Point>,Scaleform::GFx::AS3::   as3_obj_geom_point.cpp:260
namespace f4m_142b35220 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_geom_Point_interpolate();
};

extern void (MemberOwner::*AS3_ThunkFunc3_Method_9)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_123()
{
	AS3_ThunkFunc3_Method_9 = &MemberOwner::fl_geom_Point_interpolate;
}
}   // namespace f4m_142b35220

// @f4 0x142b35240
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc3<Scaleform::GFx::AS3::Instances::fl_geom::Vector3D,17,bool,Scaleform::GFx::AS3::Instances::fl_geom::Vector3D *,double,bool>::Method''   as3_obj_geom_vector3d.cpp:79
namespace f4m_142b35250 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_geom_Vector3D_nearEquals();
};

extern void (MemberOwner::*AS3_ThunkFunc3_Method_10)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_124()
{
	AS3_ThunkFunc3_Method_10 = &MemberOwner::fl_geom_Vector3D_nearEquals;
}
}   // namespace f4m_142b35250

// @f4 0x142b35270
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc5<Scaleform::GFx::AS3::Instances::fl_geom::Matrix,2,Scaleform::GFx::AS3::Value const ,double,double,double,double,double>::Method''   as3_obj_geom_matrix.cpp:97
namespace f4m_142b35280 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_geom_Matrix_createBox();
};

extern void (MemberOwner::*AS3_ThunkFunc5_Method)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_125()
{
	AS3_ThunkFunc5_Method = &MemberOwner::fl_geom_Matrix_createBox;
}
}   // namespace f4m_142b35280

// @f4 0x142b352a0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc5<Scaleform::GFx::AS3::Instances::fl_geom::Matrix,3,Scaleform::GFx::AS3::Value const ,double,double,double,double,double>::Method''   as3_obj_geom_matrix.cpp:98
namespace f4m_142b352b0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_geom_Matrix_createGradientBox();
};

extern void (MemberOwner::*AS3_ThunkFunc5_Method_2)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_126()
{
	AS3_ThunkFunc5_Method_2 = &MemberOwner::fl_geom_Matrix_createGradientBox;
}
}   // namespace f4m_142b352b0
