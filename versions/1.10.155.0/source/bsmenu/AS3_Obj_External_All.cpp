#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <type_traits>

// @f4 0x142400610
// Scaleform::GFx::AS3::ClassTraits::fl_external::ExtensionContext::MakeClassTraits   as3_obj_external_extensioncontext.cpp:305
namespace f4m_142400620 {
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

extern char AS3_fl_external_ExtensionContextCI;
extern char DAT_142f10200;
extern char DAT_142f10180;
extern char DAT_142f10260;

void fl_events_EventDispatcher_ctor(SubObject* object, ConstructionParams* params, void* baseTable);
void fl_events_EventDispatcher_ctor_2(SubObject* object, ConstructionParams* params, void* baseTable);
void ClassTraits_Traits_SetInstanceTraits(SubObject* primary, SubObject* secondary);
void AS3_Class_ctor(SubObject* object, SubObject* primary);

// Builds the primary object and attaches two helper objects to it, all from the caller's allocator.
ObjectHolder fl_external_ExtensionContext_MakeClassTraits(ConstructionParams* params)
{
    ObjectAllocator* allocator = params->allocator;

    SubObject* primary = allocator->Allocate(0xd0, 0);
    if (primary) {
        fl_events_EventDispatcher_ctor(primary, params, &AS3_fl_external_ExtensionContextCI);
        primary->vtable = &DAT_142f10200;
    }
    else
        primary = 0;
    ObjectHolder holder(primary);

    SubObject* secondary = allocator->Allocate(0xf0, 0);
    if (secondary) {
        fl_events_EventDispatcher_ctor_2(secondary, params, &AS3_fl_external_ExtensionContextCI);
        secondary->vtable = &DAT_142f10180;
    }
    else
        secondary = 0;
    ClassTraits_Traits_SetInstanceTraits(holder.primary, secondary);

    SubObject* detail = allocator->Allocate(0x50, 0);
    if (detail) {
        AS3_Class_ctor(detail, holder.primary);
        detail->vtable = &DAT_142f10260;
    }
    return holder;
}
}   // namespace f4m_142400620

// @f4 0x142400700
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext,0,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object> >::Func   as3_marshalling.h:2626
namespace f4m_142400710 {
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
extern int32_t DAT_1465934c8;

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
    AS3_ThunkFunc0_Method(holder->unk10 + DAT_1465934c8, &l.obj);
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
}   // namespace f4m_142400710

// @f4 0x1424008f0
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext,2,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Func   as3_marshalling.h:1402
namespace f4m_142400900 {
extern "C" int32_t DAT_1465934e8;
extern "C" void (*AS3_ThunkFunc2_Method)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void AS3_ThunkFunc2_Func(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    AS3_ThunkFunc2_Method(DAT_1465934e8 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_142400900

// @f4 0x142400910
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext,3,Scaleform::GFx::AS3::Value const >::Func   as3_marshalling.h:2626
namespace f4m_142400920 {
extern int DAT_1465934f8;
extern void (*AS3_ThunkFunc0_Method_2)(void*, void*);

void AS3_ThunkFunc0_Func_2(void* apA, void* apB, char* apC, void* apD)
{
	AS3_ThunkFunc0_Method_2(*reinterpret_cast<char**>(apC + 0x10) + DAT_1465934f8, apD);
}
}   // namespace f4m_142400920

// @f4 0x142400ba0
// Scaleform::GFx::AS3::ClassTraits::fl_external::ExternalInterface::MakeClassTraits   as3_obj_external_externalinterface.cpp:251
namespace f4m_142400bb0 {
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
extern const ClassInfo AS3_fl_external_ExternalInterfaceCI;
extern const void* const DAT_142f0ff10[];
extern const void* const DAT_142f0ff70[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_external {
class ExternalInterface
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    ExternalInterface(VM& vm, const ClassInfo& ci)
    {
        fl_Object_ctor(this, vm, ci);
        vtable = DAT_142f0ff10;
    }
    static Pickable<ExternalInterface> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_external {
class ExternalInterface;
}}

namespace Classes { namespace fl_external {
class ExternalInterface
{
public:
    const void* const* vtable;
    char body[0x48];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    ExternalInterface(ClassTraits::fl_external::ExternalInterface& traits)
    {
        AS3_Class_ctor(this, &traits);
        vtable = DAT_142f0ff70;
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f0fd20 (TypeInfo "ExternalInterface", package "flash.external"; its factory slot is this function)
Pickable<ClassTraits::fl_external::ExternalInterface> ClassTraits::fl_external::ExternalInterface::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<ExternalInterface> ctr(new (mh) ExternalInterface(vm, AS3_fl_external_ExternalInterfaceCI));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_external::ExternalInterface> itr(static_cast<InstanceTraits::fl_external::ExternalInterface*>(itrMemory ? fl_Object_ctor_2(itrMemory, vm, AS3_fl_external_ExternalInterfaceCI) : 0));
    ClassTraits_Traits_SetInstanceTraits(ctr.pV, itr.pV);
    Pickable<Classes::fl_external::ExternalInterface> cl(new (mh) Classes::fl_external::ExternalInterface(*ctr.pV));
    return ctr;
}
}   // namespace f4m_142400bb0

// @f4 0x142400c90
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_external::ExternalInterface,0,bool>::Func   as3_marshalling.h:2626
namespace f4m_142400ca0 {
// Bound native method: the target object derives from two bases, so the stored member pointer carries a this adjustment.
struct NativeBaseA_142400ca0
{
    virtual ~NativeBaseA_142400ca0();
};

struct NativeBaseB_142400ca0
{
    virtual ~NativeBaseB_142400ca0();
};

struct NativeTarget_142400ca0 : NativeBaseA_142400ca0, NativeBaseB_142400ca0
{
};

extern void (NativeTarget_142400ca0::*AS3_ThunkFunc0_Method_3)(bool& result);

struct CallState_142400ca0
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

struct CallArgs_142400ca0
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget_142400ca0* target;  // 0x10
};

struct ResultValue_142400ca0
{
    bool flag;
    uint64_t extra;

    explicit ResultValue_142400ca0(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot_142400ca0
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue_142400ca0 value;  // 0x10
};

// The call keeps its inputs and the returned flag together; the method writes the flag through a reference.
struct CallContext
{
    CallState_142400ca0* state;
    ResultSlot_142400ca0* out;
    bool result;
};

void AS3_ThunkFunc0_Func_3(void* self, CallState_142400ca0* state, CallArgs_142400ca0* args, ResultSlot_142400ca0* out)
{
    CallContext context = { state, out, false };
    (args->target->*AS3_ThunkFunc0_Method_3)(context.result);
    if (!context.state->failed)
    {
        ResultSlot_142400ca0* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue_142400ca0(flag);
    }
}
}   // namespace f4m_142400ca0

// @f4 0x142400d00
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_external::ExternalInterface,1,bool>::Func   as3_marshalling.h:2626
namespace f4m_142400d10 {
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_external::ExternalInterface,1,bool>::Func
// Unboxes no arguments, calls the native method at its thunk offset and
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

extern void (*AS3_ThunkFunc0_Method_4)(char* instance, bool* result);
extern int DAT_146593478;

void AS3_ThunkFunc0_Func_4(const void* formal, VM* vm, const Value* obj, Value* result)
{
    UnboxArgV0<bool> args;

    args.Vm = vm;
    char* instance = (char*)obj->value.VS._1.VStr + DAT_146593478;
    args.Result = result;
    args.r = false;
    AS3_ThunkFunc0_Method_4(instance, &args.r);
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
}   // namespace f4m_142400d10

// @f4 0x142400d70
// Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Classes::fl_external::ExternalInterface,2,Scaleform::GFx::AS3::Value const ,bool>::Func   as3_marshalling.h:2636
namespace f4m_142400d80 {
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
extern int DAT_146593488;
extern void (*AS3_ThunkFunc1_Method)(char* destination, char* text, bool flag);

void AS3_ThunkFunc1_Func(void* unused, Source* source, Entry* entry, char* text, unsigned int count, Unknown* arg) {
    char* data = entry->data;
    bool flag = false;
    if (count > 0)
        flag = AS3_Value_Convert2Boolean(arg);
    if (!source->locked)
        AS3_ThunkFunc1_Method(data + DAT_146593488, text, flag);
}
}   // namespace f4m_142400d80

// @f4 0x142400dd0
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_external::ExternalInterface,3,Scaleform::GFx::ASString>::Func   as3_marshalling.h:2626
namespace f4m_142400de0 {
extern void (*AS3_ThunkFunc0_Method_5)(void* target, void* slot);
extern int32_t DAT_146593498;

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

void AS3_ThunkFunc0_Func_5(void* owner, SceneObject* object, AnimationContext* context, void* target) {
    char* anchor = context->anchor;
    Frame frame;
    frame.object = object;
    frame.target = target;
    frame.ref = &frame.object->node->attachment->object;
    ++frame.ref->refCount;
    AS3_ThunkFunc0_Method_5(anchor + DAT_146593498, &frame.ref);
    if (!frame.object->visible)
        AS3_Value_AssignUnsafe_2(frame.target, &frame.ref);
    frame.ref->Release();
}
}   // namespace f4m_142400de0

// @f4 0x142401030
// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Classes::fl_external::ExternalInterface,5,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Func   as3_marshalling.h:1402
namespace f4m_142401040 {
extern "C" int32_t DAT_1465934b8;
extern "C" void (*AS3_ThunkFunc2_Method_2)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void AS3_ThunkFunc2_Func_2(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    AS3_ThunkFunc2_Method_2(DAT_1465934b8 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_142401040

// @f4 0x142401050
// Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext>   as3_value.h:712
namespace f4m_142401060 {
struct RefCountedPtr;

void AS3_Value_Pick(RefCountedPtr* self, void* src);

// Stand-in for the pointer-like object whose assignment this forwards.
struct RefCountedPtr {
    void set(void* src);
};

RefCountedPtr* AS3_Value_op_assign(RefCountedPtr* self, void* src) {
    AS3_Value_Pick(self, src);
    return self;
}
}   // namespace f4m_142401060

// @f4 0x1424010a0
// Scaleform::GFx::AS3::ConvertUnsafe<Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext> >   as3_marshalling.h:1201
namespace f4m_1424010b0 {
// A garbage-collected script object: the low 22 bits of the word at 0x20 count its references.
struct CollectedObject {
    void AS3_RefCountBaseGC_ReleaseInternal() throw();

    void AddRef() throw() { refCount = (refCount + 1) & 0x8FBFFFFF; }

    void Release() throw()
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
    CollectedPointer(const CollectedPointer& other) throw() : object(other.object)
    {
        if (object) {
            object->AddRef();
        }
    }

    ~CollectedPointer() throw()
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
    void AS3_Value_AssignUnsafe(CollectedObject* object) throw();
    void GFx_AS3_ConvertUnsafe(const CollectedPointer& reference);
};

// Passes the referenced object on, holding an extra reference to it for the duration of the call.
void ScriptInstance::GFx_AS3_ConvertUnsafe(const CollectedPointer& reference)
{
    CollectedPointer held(reference);
    AS3_Value_AssignUnsafe(held.object);
}
}   // namespace f4m_1424010b0

// @f4 0x142401160
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext,1,0,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_142401170 {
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
}   // namespace f4m_142401170

// @f4 0x1424011d0
// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Classes::fl_external::ExternalInterface,4,1,Scaleform::GFx::AS3::Value const &>   as3_marshalling.h:195
namespace f4m_1424011e0 {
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
}   // namespace f4m_1424011e0

// @f4 0x142401250
// Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext>   as3_value.h:675
namespace f4m_142401260 {
// AS3_Value_Pick_2: a sort entry point: passes the range and the (empty) comparison object on to AS3_Value_Pick. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_142401260 {
};

void AS3_Value_Pick(void* a_first, void* a_last, Less_142401260 a_pred);

void AS3_Value_Pick_2(void* a_first, void* a_last, Less_142401260 a_pred)
{
    AS3_Value_Pick(a_first, a_last, a_pred);
}
}   // namespace f4m_142401260

// @f4 0x142401260
// Scaleform::GFx::AS3::Impl::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext>,Scaleform::GFx::AS3::Value>::ConvertUnsafe<Scaleform::GFx::AS3::SPtr<S   as3_marshalling.h:683
namespace f4m_142401270 {
// Forwards a tagged handle to a setter, then releases the by-value handle.

struct HandleEntry_142401270
{
    void* vtable;
    void* owner;
    void* data;
    unsigned long long flags;
    unsigned int refCount;
};

void AS3_Value_AssignUnsafe(void* target, HandleEntry_142401270* entry) throw();
void AS3_RefCountBaseGC_ReleaseInternal(HandleEntry_142401270* entry);

struct TaggedHandle_142401270
{
    HandleEntry_142401270* entry;

    TaggedHandle_142401270(const TaggedHandle_142401270& other) : entry(other.entry) {}

    ~TaggedHandle_142401270()
    {
        HandleEntry_142401270* current = entry;
        if (current) {
            if ((unsigned long long)current & 1) {
                entry = (HandleEntry_142401270*)((char*)current - 1);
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

struct HandleSink_142401270
{
    HandleSink_142401270* Impl_ConvertUnsafe_ctor(void* target, TaggedHandle_142401270 handle);
};

HandleSink_142401270* HandleSink_142401270::Impl_ConvertUnsafe_ctor(void* target, TaggedHandle_142401270 handle)
{
    AS3_Value_AssignUnsafe(target, handle.entry);
    return this;
}
}   // namespace f4m_142401270

// @f4 0x142401340
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext>,Scaleform::GFx::ASString const &>::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scalefo   as3_marshalling.h:2268
namespace f4m_142401350 {
struct ASStringNode_142401350;

void GFx_ASStringNode_ReleaseNode(ASStringNode_142401350* node);

// src: Scaleform GFx SDK (public) string node and AS3 value layout
struct ASStringNode_142401350
{
    const char* data;
    char* manager;
    ASStringNode_142401350* nextAlloc;
    uint32_t refCount;

    void AddRef() { ++refCount; }
    void Release()
    {
        if (--refCount == 0)
            GFx_ASStringNode_ReleaseNode(this);
    }
};

struct ASString_142401350
{
    ASStringNode_142401350* node;

    ASString_142401350(const ASString_142401350& other) : node(other.node) { node->AddRef(); }

    void SetEmpty()
    {
        ASStringNode_142401350* empty = reinterpret_cast<ASStringNode_142401350*>(node->manager + 0x68);
        empty->AddRef();
        node->Release();
        node = empty;
    }
};

struct CheckResult_142401350
{
    bool result;
    CheckResult_142401350(bool r) : result(r) {}
};

struct Value
{
    uint32_t flags;
    uint32_t unk04;
    void* unk08;
    void* object;

    CheckResult_142401350 AS3_Value_Convert2String(ASString_142401350& result) const;
};

struct StringConverter_142401350
{
    void* unk00;
    void* unk08;
    void* unk10;
    ASString_142401350 str;

    StringConverter_142401350(void* a, void* b, int convert, const Value& value, const ASString_142401350& init);
};

// src: reasoned name; keeps a string that is optionally converted from a value
StringConverter_142401350::StringConverter_142401350(void* a, void* b, int convert, const Value& value, const ASString_142401350& init)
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
}   // namespace f4m_142401350

// @f4 0x1424013f0
// Scaleform::GFx::AS3::UnboxArgV2<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext>,Scaleform::GFx::ASString const &,Scaleform::GFx::ASString const &>::UnboxArgV2<   as3_marshalling.h:2342
namespace f4m_142401400 {
// src: PC_PDB_2019 0x142401400

namespace Scaleform {
namespace GFx {

struct ASStringNode {
    unsigned char pad00[8];
    ASStringNode* pLower;
    unsigned char pad10[8];
    long RefCount;
    void ReleaseNode();
    __forceinline void AddRef() { ++RefCount; }
    __forceinline void Release() { if (--RefCount == 0) ReleaseNode(); }
};

class ASString;

namespace AS3 {

class CheckResult {
public:
    bool Result;
    __forceinline CheckResult(bool r) : Result(r) {}
    __forceinline operator bool() const { return Result; }
};

class Value {
public:
    unsigned long Flags;
    unsigned char pad04[4];
    unsigned __int64 Bonus;
    struct VU { unsigned __int64 v[2]; } value;
    CheckResult Convert2String(Scaleform::GFx::ASString& str) const;
    __forceinline unsigned int GetKind() const { return Flags & 0x1f; }
};

} // namespace AS3

class ASString {
public:
    ASStringNode* pNode;
    __forceinline ASString(ASString const& other) : pNode(other.pNode) { pNode->AddRef(); }
    __forceinline ASString& operator=(AS3::Value const& v) {
        unsigned int kind = v.GetKind();
        if (((kind - 0xc <= 3) || kind == 0xa) && v.value.v[0] == 0) {
            ASStringNode* pNew = (ASStringNode*)((char*)pNode->pLower + 0x68);
            pNew->AddRef();
            pNode->Release();
            pNode = pNew;
        } else {
            v.Convert2String(*this);
        }
        return *this;
    }
};

namespace AS3 {

class VM {
public:
    unsigned char pad00[0xa8];
    bool HandleException;
};

template <class T> class SPtr {
public:
    T* p;
    __forceinline SPtr() : p(0) {}
};

namespace Instances {
namespace fl_external { class ExtensionContext; }
}

template <class T> struct Clean { typedef T type; };
template <class T> struct Clean<T const&> { typedef T type; };

template <class A0> struct DefArgs1 {
    typename Clean<A0>::type _0;
};
template <class A0, class A1> struct DefArgs2 : DefArgs1<A0> {
    typename Clean<A1>::type _1;
};

template <class R> class UnboxArgV0 {
public:
    VM& Vm;
    Value& r;
    R result;
    __forceinline UnboxArgV0(VM& vm, Value& res) : Vm(vm), r(res) {}
};

template <class R, class A0> class UnboxArgV1 : public UnboxArgV0<R> {
public:
    Scaleform::GFx::ASString a0;
    __forceinline UnboxArgV1(VM& vm, Value& res, unsigned int argc, Value const* argv, DefArgs1<A0> const& da)
        : UnboxArgV0<R>(vm, res), a0(da._0) {
        if (argc)
            a0 = argv[0];
    }
};

template <class R, class A0, class A1> class UnboxArgV2 : public UnboxArgV1<R, A0> {
public:
    Scaleform::GFx::ASString a1;
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, Value const* argv, DefArgs2<A0, A1> const& da);
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

template <>
Scaleform::GFx::AS3::UnboxArgV2<
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext>,
    Scaleform::GFx::ASString const&,
    Scaleform::GFx::ASString const&>::UnboxArgV2(
        Scaleform::GFx::AS3::VM& vm,
        Scaleform::GFx::AS3::Value& result,
        unsigned int argc,
        Scaleform::GFx::AS3::Value const* argv,
        Scaleform::GFx::AS3::DefArgs2<Scaleform::GFx::ASString const&, Scaleform::GFx::ASString const&> const& da)
    : UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext>,
                 Scaleform::GFx::ASString const&>(vm, result, argc, argv, da),
      a1(da._1)
{
    if (!vm.HandleException && argc > 1)
        a1 = argv[1];
}
}   // namespace f4m_142401400

// @f4 0x142401520
// Scaleform::GFx::AS3::ClassTraits::fl_external::ExtensionContext::ExtensionContext   as3_obj_external_extensioncontext.cpp:298
namespace f4m_142401530 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void fl_events_EventDispatcher_ctor(ConstructedObject* object);

extern const char DAT_142f10200;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* fl_external_ExtensionContext_ctor(ConstructedObject* object)
{
    fl_events_EventDispatcher_ctor(object);
    object->vtable = &DAT_142f10200;
    return object;
}
}   // namespace f4m_142401530

// @f4 0x142401550
// Scaleform::GFx::AS3::Classes::fl_external::ExtensionContext::ExtensionContext   as3_obj_external_extensioncontext.cpp:230
namespace f4m_142401560 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f10260[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_external_ExtensionContext_ctor_2();
};
// Base class constructor.
void AS3_Class_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_external_ExtensionContext_ctor_2()
{
    AS3_Class_ctor(this);
    vftable = DAT_142f10260;
    return this;
}
}   // namespace f4m_142401560

// @f4 0x142401580
// Scaleform::GFx::AS3::InstanceTraits::fl_external::ExtensionContext::ExtensionContext   as3_obj_external_extensioncontext.cpp:210
namespace f4m_142401590 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f10180[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_external_ExtensionContext_ctor_3();
};
// Base class constructor.
void fl_events_EventDispatcher_ctor_2(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_external_ExtensionContext_ctor_3()
{
    fl_events_EventDispatcher_ctor_2(this);
    vftable = DAT_142f10180;
    return this;
}
}   // namespace f4m_142401590

// @f4 0x1424015b0
// Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext::ExtensionContext   as3_obj_external_extensioncontext.cpp:50
namespace f4m_1424015c0 {
// A reference-counted engine object; the count sits at +0x18.  src: reasoned name
struct Referenced {
    char pad00[0x18];
    int32_t refCount;  // +0x18
};

// Holds a pointer to the shared default object.  src: reasoned name
struct DefaultSlot {
    Referenced* value;  // +0x00
};

// The source record reached through the owner.  src: reasoned name
struct DefaultSource {
    char pad00[0x10];
    DefaultSlot* slot;  // +0x10
};

// The owner record reached from the derived object.  src: reasoned name
struct Owner {
    char pad00[0x80];
    DefaultSource* source;  // +0x80
};

// The constructed object: two references to the default object.  src: reasoned name
struct Derived {
    void* vfptr;             // +0x00
    char pad08[0x20];        // +0x08
    Owner* owner;            // +0x28
    char pad30[0x28];        // +0x30
    Referenced* first;       // +0x58
    Referenced* second;      // +0x60
};

extern "C" void fl_events_EventDispatcher_ctor_3(Derived* self);
extern "C" char DAT_142f100e0[];

// src: reasoned name
Derived* fl_external_ExtensionContext_ctor_4(Derived* self)
{
    fl_events_EventDispatcher_ctor_3(self);
    self->vfptr = DAT_142f100e0;

    Referenced* first = self->owner->source->slot->value;
    self->first = first;
    first->refCount++;

    Referenced* second = self->owner->source->slot->value;
    self->second = second;
    second->refCount++;

    return self;
}
}   // namespace f4m_1424015c0

// @f4 0x142401610
// Scaleform::GFx::AS3::ClassTraits::fl_external::ExternalInterface::ExternalInterface   as3_obj_external_externalinterface.cpp:244
namespace f4m_142401620 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0ff10[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_external_ExternalInterface_ctor();
};
// Base class constructor.
void fl_Object_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_external_ExternalInterface_ctor()
{
    fl_Object_ctor(this);
    vftable = DAT_142f0ff10;
    return this;
}
}   // namespace f4m_142401620

// @f4 0x142401640
// Scaleform::GFx::AS3::Classes::fl_external::ExternalInterface::ExternalInterface   as3_obj_external_externalinterface.cpp:37
namespace f4m_142401650 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142f0ff70[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* fl_external_ExternalInterface_ctor_2();
};
// Base class constructor.
void AS3_Class_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::fl_external_ExternalInterface_ctor_2()
{
    AS3_Class_ctor(this);
    vftable = DAT_142f0ff70;
    return this;
}
}   // namespace f4m_142401650

// @f4 0x1424016a0
// Scaleform::GFx::AS3::UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext> >::~UnboxArgV0<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_ext   as3_marshalling.h:2156
namespace f4m_1424016b0 {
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
}   // namespace f4m_1424016b0

// @f4 0x142401740
// Scaleform::GFx::AS3::UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext>,Scaleform::GFx::ASString const &>::~UnboxArgV1<Scaleform::GFx::AS3::SPtr<Scalef
namespace f4m_142401750 {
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

void AS3_UnboxArgV1_dtor(TargetObject* target) {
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
}   // namespace f4m_142401750

// @f4 0x1424017f0
// Scaleform::GFx::AS3::UnboxArgV2<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext>,Scaleform::GFx::ASString const &,Scaleform::GFx::ASString const &>::~UnboxArgV2
namespace f4m_142401800 {
struct FUN_142401800_Shared
{
    uint8_t  unk00[0x18];
    int32_t  refCount; // 0x18
};

void GFx_ASStringNode_ReleaseNode(FUN_142401800_Shared* shared);
struct FUN_142401800_Object;
void AS3_UnboxArgV1_dtor(FUN_142401800_Object* object);

// Reasoned: releases the shared data (0x20), then the rest.
struct FUN_142401800_Object
{
    void AS3_UnboxArgV2_dtor();

    uint8_t               unk00[0x20];
    FUN_142401800_Shared* shared; // 0x20
};

void FUN_142401800_Object::AS3_UnboxArgV2_dtor()
{
    FUN_142401800_Shared* s = shared;
    if (--s->refCount == 0)
        GFx_ASStringNode_ReleaseNode(s);
    AS3_UnboxArgV1_dtor(this);
}
}   // namespace f4m_142401800

// @f4 0x142401820
// Scaleform::GFx::AS3::ClassTraits::fl_external::ExtensionContext::~ExtensionContext
namespace f4m_142401830 {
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

void fl_external_ExtensionContext_dtor(Host* self) {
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
}   // namespace f4m_142401830

// @f4 0x1424018a0
// Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext::~ExtensionContext   as3_obj_external_extensioncontext.cpp:181
namespace f4m_1424018b0 {
extern "C" void* DAT_142f100e0;
extern "C" void GFx_ASStringNode_ReleaseNode(void* self);
extern "C" void fl_events_EventDispatcher_dtor(void* self);

struct Cls_1424018b0 {
    void* vtable;
    uint8_t unk08[0x50];
    void* ptr58;
    void* ptr60;
};

extern "C" void fl_external_ExtensionContext_dtor_2(Cls_1424018b0* self)
{
    self->vtable = &DAT_142f100e0;
    void* p60 = self->ptr60;
    if (--*reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(p60) + 0x18) == 0) {
        GFx_ASStringNode_ReleaseNode(p60);
    }
    void* p58 = self->ptr58;
    if (--*reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(p58) + 0x18) == 0) {
        GFx_ASStringNode_ReleaseNode(p58);
    }
    fl_events_EventDispatcher_dtor(self);
}
}   // namespace f4m_1424018b0

// @f4 0x1424018e0
// Scaleform::GFx::AS3::ClassTraits::fl_external::ExternalInterface::~ExternalInterface
namespace f4m_1424018f0 {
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

void fl_external_ExternalInterface_dtor(Host* self) {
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
}   // namespace f4m_1424018f0

// @f4 0x142401970
// Scaleform::GFx::AS3::ClassTraits::fl_external::ExtensionContext::`scalar deleting destructor'
namespace f4m_142401980 {
extern unsigned __int64 Scaleform_Memory_pGlobalHeap;

// Reference-counted traits object; RefCount sits at offset 0x20. // src: PDB 1.10.155
struct TraitsRefObject
{
    char pad0[0x20];
    uint32_t RefCount;
};

// Heap object with a vtable; the Free slot sits at vtable offset 0x60.
struct GlobalHeapVtable
{
    char pad0[0x60];
    void (*Free)(void* heap, void* ptr);
};

struct GlobalHeap
{
    GlobalHeapVtable* vtable;
};

// ClassTraits object; the managed object pointer sits at offset 0xc8. // src: PDB 1.10.155
struct ExtensionContextTraits
{
    char pad0[0xc8];
    TraitsRefObject* pObject;
};

// ReleaseInternal of the GC reference-counted base. // src: PDB 1.10.155
extern "C" void AS3_RefCountBaseGC_ReleaseInternal(TraitsRefObject* pObject);
// Traits base destructor. // src: PDB 1.10.155
extern "C" void AS3_Traits_dtor(ExtensionContextTraits* pTraits);

// ClassTraits::fl_external::ExtensionContext scalar deleting destructor. // src: PDB 1.10.155
ExtensionContextTraits* fl_external_ExtensionContext_scalar_deleting_destructor(ExtensionContextTraits* this_ptr, int flags)
{
    TraitsRefObject* pObject = this_ptr->pObject;
    if (pObject != nullptr)
    {
        if (((uintptr_t)pObject & 1) != 0)
        {
            this_ptr->pObject = (TraitsRefObject*)((char*)pObject - 1);
        }
        else
        {
            uint32_t refCount = pObject->RefCount;
            if ((refCount & 0x3fffffu) != 0)
            {
                pObject->RefCount = refCount - 1;
                AS3_RefCountBaseGC_ReleaseInternal(pObject);
            }
        }
    }
    AS3_Traits_dtor(this_ptr);
    if ((flags & 1) != 0)
    {
        GlobalHeap* heap = (GlobalHeap*)Scaleform_Memory_pGlobalHeap;
        heap->vtable->Free(heap, this_ptr);
    }
    return this_ptr;
}
}   // namespace f4m_142401980

// @f4 0x1424019e0
// Scaleform::GFx::AS3::Classes::fl_external::ExtensionContext::`scalar deleting destructor'
namespace f4m_1424019f0 {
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

void* fl_external_ExtensionContext_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1424019f0

// @f4 0x142401a20
// Scaleform::GFx::AS3::InstanceTraits::fl_external::ExtensionContext::`scalar deleting destructor'
namespace f4m_142401a30 {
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
void* Owner_Destroy_142401a30(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        Scaleform_Memory_pGlobalHeap->Free(object);
    return object;
}
}   // namespace f4m_142401a30

// @f4 0x142401a60
// Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext::`scalar deleting destructor'
namespace f4m_142401a70 {
extern char DAT_142f100e0;
extern void* Scaleform_Memory_pGlobalHeap;

void GFx_ASStringNode_ReleaseNode(void* object);
void fl_events_EventDispatcher_dtor(void* object);

struct Owner_142401a70;

struct RefCountedBlock_142401a70 {
    char pad00[0x18];
    int refCount;
};

struct Subsystem_142401a70 {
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
    virtual void unk60(void* object);
};

struct Owner_142401a70 {
    void* vtable;
    char pad08[0x50];
    RefCountedBlock_142401a70* block58;
    RefCountedBlock_142401a70* block60;
};

Owner_142401a70* fl_external_ExtensionContext_scalar_deleting_destructor_3(Owner_142401a70* self, int freeFlags)
{
    self->vtable = (void*)&DAT_142f100e0;

    RefCountedBlock_142401a70* block60 = self->block60;
    if (--block60->refCount == 0) {
        GFx_ASStringNode_ReleaseNode(block60);
    }

    RefCountedBlock_142401a70* block58 = self->block58;
    if (--block58->refCount == 0) {
        GFx_ASStringNode_ReleaseNode(block58);
    }

    fl_events_EventDispatcher_dtor(self);

    if (freeFlags & 1) {
        Subsystem_142401a70* subsystem = (Subsystem_142401a70*)Scaleform_Memory_pGlobalHeap;
        subsystem->unk60(self);
    }

    return self;
}
}   // namespace f4m_142401a70

// @f4 0x142401ad0
// Scaleform::GFx::AS3::ClassTraits::fl_external::ExternalInterface::`scalar deleting destructor'
namespace f4m_142401ae0 {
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
Object* fl_external_ExternalInterface_scalar_deleting_destructor(Object* object, uint32_t flags)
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
}   // namespace f4m_142401ae0

// @f4 0x142401b40
// Scaleform::GFx::AS3::Classes::fl_external::ExternalInterface::`scalar deleting destructor'
namespace f4m_142401b50 {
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

void* fl_external_ExternalInterface_scalar_deleting_destructor_2(void* apThis, unsigned int auiFlags)
{
	AS3_Class_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142401b50

// @f4 0x142401bf0
// Scaleform::GFx::AS3::InstanceTraits::fl_external::ExtensionContext::MakeInstance   as3_obj_external_extensioncontext.h:145
namespace f4m_142401c00 {
extern "C" const void* const DAT_142f100e0[];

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
struct ASStringNode
{
    char nodeState[0x18];
    volatile int RefCount;
};

struct ASStringNodeHolder
{
    ASStringNode* pNode;

    ASStringNodeHolder& operator=(const ASStringNodeHolder& other)
    {
        pNode = other.pNode;
        ASStringNode* node = pNode;
        ++node->RefCount;
        return *this;
    }
};

struct ASString : ASStringNodeHolder
{
    using ASStringNodeHolder::operator=;
};

struct StringManager
{
    ASStringNodeHolder Builtins[1];
};

namespace AS3
{
struct VM
{
    char vmState[0x10];
    StringManager& StringManagerRef;
};

class Traits
{
public:
    void* Alloc() const;

    char traitsState[0x80];
    VM* pVM;
};

namespace Instances { namespace fl_external { class ExtensionContext; } }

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
namespace fl_external
{
class ExtensionContext : public fl_events::EventDispatcher
{
public:
    static Pickable<Instances::fl_external::ExtensionContext> MakeInstance(ExtensionContext& t);
};
}
}

namespace Instances
{
namespace fl_events
{
class EventDispatcher
{
protected:
    __declspec(nothrow) EventDispatcher(InstanceTraits::Traits& traits);
    const void* const* vtable;

    char eventState[0x20];
    AS3::Traits* pTraits;
    char eventTail[0x28];
};
}

namespace fl_external
{
class ExtensionContext : public fl_events::EventDispatcher
{
public:
    __forceinline __declspec(nothrow) explicit ExtensionContext(InstanceTraits::Traits& traits) : EventDispatcher(traits)
    {
        const void* const** vt = (const void* const**)this;
        *vt = DAT_142f100e0;
        field58 = pTraits->pVM->StringManagerRef.Builtins[0];
        field60 = pTraits->pVM->StringManagerRef.Builtins[0];
    }

private:
    ASString field58;
    ASString field60;
};
}
}

namespace InstanceTraits
{
namespace fl_external
{
// src: PC_PDB_2019 0x142401c00
Pickable<Instances::fl_external::ExtensionContext> ExtensionContext::MakeInstance(ExtensionContext& t)
{
    void* storage = t.Alloc();
    return Pickable<Instances::fl_external::ExtensionContext>(
        storage ? new (storage) Instances::fl_external::ExtensionContext(t) : 0);
}
}
}
}
}
}
}   // namespace f4m_142401c00

// @f4 0x142401d50
// Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext::actionScriptDataGet   as3_obj_external_extensioncontext.cpp:56
namespace f4m_142401d60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_external_ExtensionContext_actionScriptDataGet()
{
}
}   // namespace f4m_142401d60

// @f4 0x142401d60
// Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext::actionScriptDataSet   as3_obj_external_extensioncontext.cpp:80
namespace f4m_142401d70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_external_ExtensionContext_actionScriptDataSet()
{
}
}   // namespace f4m_142401d70

// @f4 0x142401d70
// Scaleform::GFx::AS3::Classes::fl_external::ExternalInterface::addCallback   as3_obj_external_externalinterface.cpp:109
namespace f4m_142401d80 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_142401d80;
struct Object2_142401d80;
struct Object3_142401d80;

struct Object_142401d80
{
    uint8_t pad0[0x28];
    Object2_142401d80* m28; // +0x28
};

struct Object2_142401d80
{
    uint8_t pad0[0x80];
    Object3_142401d80* m80; // +0x80
};

struct Object3_142401d80
{
    uint8_t pad0[0x2d0];
    void* m2d0; // +0x2d0
};

void AS3_MovieRoot_AddInvokeAlias(void*, void*, void*);

void fl_external_ExternalInterface_addCallback(Object_142401d80* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    AS3_MovieRoot_AddInvokeAlias(apArg1->m28->m80->m2d0, apArg3, apArg4);
}
}   // namespace f4m_142401d80

// @f4 0x142401d90
// Scaleform::GFx::AS3::Classes::fl_external::ExternalInterface::availableGet   as3_obj_external_externalinterface.cpp:42
namespace f4m_142401da0 {
namespace Scaleform { namespace GFx {

class ExternalInterface;

class MovieImpl
{
public:
    ExternalInterface* GetExternalInterface() const { return externalInterface; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0, unkD8, unkE0, unkE8;
    uint64_t unkF0, unkF8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188;
    uint64_t unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8, unk1C0, unk1C8, unk1D0, unk1D8;
    uint64_t unk1E0, unk1E8, unk1F0, unk1F8, unk200, unk208, unk210, unk218, unk220, unk228;
    uint64_t unk230;
    ExternalInterface* externalInterface;   // +0x238
};

namespace AS3 {

class MovieRoot
{
public:
    MovieImpl* GetMovieImpl() const { return movieImpl; }

    uint64_t unk00, unk08;
    MovieImpl* movieImpl;   // +0x10
};

class VM
{
public:
    MovieRoot& GetMovieRoot() const { return *movieRoot; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0, unkD8, unkE0, unkE8;
    uint64_t unkF0, unkF8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188;
    uint64_t unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8, unk1C0, unk1C8, unk1D0, unk1D8;
    uint64_t unk1E0, unk1E8, unk1F0, unk1F8, unk200, unk208, unk210, unk218, unk220, unk228;
    uint64_t unk230, unk238, unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8, unk2C0, unk2C8;
    MovieRoot* movieRoot;   // +0x2D0
};

class Traits
{
public:
    VM& GetVM() const { return *vm; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    uint64_t unk50, unk58, unk60, unk68, unk70, unk78;
    VM* vm;   // +0x80
};

namespace Classes { namespace fl_external {

class ExternalInterface
{
public:
    void availableGet(bool& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* traits;   // +0x28
};

// src: STRING "available" (property getter of the ActionScript class ExternalInterface)
void ExternalInterface::availableGet(bool& result)
{
    result = traits->GetVM().GetMovieRoot().GetMovieImpl()->GetExternalInterface() != NULL;
}

} }   // namespace Classes::fl_external

} } }   // namespace Scaleform::GFx::AS3
}   // namespace f4m_142401da0

// @f4 0x142401dc0
// Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext::call   as3_obj_external_extensioncontext.cpp:101
namespace f4m_142401dd0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_external_ExtensionContext_call()
{
}
}   // namespace f4m_142401dd0

// @f4 0x142401fe0
// Scaleform::GFx::AS3::Classes::fl_external::ExtensionContext::createExtensionContext   as3_obj_external_extensioncontext.cpp:235
namespace f4m_142401ff0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_external_ExtensionContext_createExtensionContext()
{
}
}   // namespace f4m_142401ff0

// @f4 0x142401ff0
// Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext::dispose   as3_obj_external_extensioncontext.cpp:158
namespace f4m_142402000 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_external_ExtensionContext_dispose()
{
}
}   // namespace f4m_142402000

// @f4 0x142402000
// Scaleform::GFx::AS3::Classes::fl_external::ExtensionContext::getExtensionDirectory   as3_obj_external_extensioncontext.cpp:260
namespace f4m_142402010 {
// Same code as 0x140043a30 (matched). Original name unknown.

void fl_external_ExtensionContext_getExtensionDirectory()
{
}
}   // namespace f4m_142402010

// @f4 0x142402010
// Scaleform::GFx::AS3::Classes::fl_external::ExternalInterface::marshallExceptionsGet   as3_obj_external_externalinterface.cpp:62
namespace f4m_142402020 {
struct Arg1;
struct Object;
struct Local8;
struct Type3_28;
struct Type4_80;
struct Type5_2d0;
struct Type6_10;
struct Result0;
struct Type8_0;

struct Arg1
{
	unsigned char u0;
};

struct Object
{
	char pad00[0x28];
	Type3_28* p28;
};

struct Local8
{
	unsigned __int64 u0;
};

struct Type3_28
{
	char pad00[0x80];
	Type4_80* p80;
};

struct Type4_80
{
	char pad00[0x2d0];
	Type5_2d0* p2d0;
};

struct Type5_2d0
{
	char pad00[0x10];
	Type6_10* p10;
};

struct Member10_Type6_10
{
	char data[0x8];
};

struct Type6_10
{
	char pad00[0x10];
	Member10_Type6_10 k10;
};

struct Result0
{
	Type8_0* p0;
};

struct Member18_Type8_0
{
	char data[0x8];
};

struct Type8_0
{
	char pad00[0x18];
	Member18_Type8_0 k18;
};

extern char DAT_142f10038[];
Result0* GFx_StateBag_GetLogState(void*, void*);
void Scaleform_RefCountImpl_Release(unsigned __int64);
void GFx_LogBase_LogWarning(void*, void*);

void fl_external_ExternalInterface_marshallExceptionsGet(Object* apThis, Arg1* apArg1)
{
	Local8 kLocal8;
	apArg1->u0 = 0;
	Result0* r0 = GFx_StateBag_GetLogState(&apThis->p28->p80->p2d0->p10->k10, &kLocal8);
	unsigned __int64 v0 = kLocal8.u0;
	Type8_0* v1 = r0->p0;
	if (v0)
	{
	Scaleform_RefCountImpl_Release(v0);
	}
	if (v1)
	{
	GFx_LogBase_LogWarning(&v1->k18, DAT_142f10038);
	}
}
}   // namespace f4m_142402020

// @f4 0x142402070
// Scaleform::GFx::AS3::Classes::fl_external::ExternalInterface::marshallExceptionsSet   as3_obj_external_externalinterface.cpp:78
namespace f4m_142402080 {
struct Object;
struct Local8;
struct Type2_28;
struct Type3_80;
struct Type4_2d0;
struct Type5_10;
struct Result0;
struct Type7_0;

struct Object
{
	char pad00[0x28];
	Type2_28* p28;
};

struct Local8
{
	unsigned __int64 u0;
};

struct Type2_28
{
	char pad00[0x80];
	Type3_80* p80;
};

struct Type3_80
{
	char pad00[0x2d0];
	Type4_2d0* p2d0;
};

struct Type4_2d0
{
	char pad00[0x10];
	Type5_10* p10;
};

struct Member10_Type5_10
{
	char data[0x8];
};

struct Type5_10
{
	char pad00[0x10];
	Member10_Type5_10 k10;
};

struct Result0
{
	Type7_0* p0;
};

struct Member18_Type7_0
{
	char data[0x8];
};

struct Type7_0
{
	char pad00[0x18];
	Member18_Type7_0 k18;
};

extern char DAT_142f10038[];
Result0* GFx_StateBag_GetLogState(void*, void*);
void Scaleform_RefCountImpl_Release(unsigned __int64);
void GFx_LogBase_LogWarning(void*, void*);

void fl_external_ExternalInterface_marshallExceptionsSet(Object* apThis)
{
	Local8 kLocal8;
	Result0* r0 = GFx_StateBag_GetLogState(&apThis->p28->p80->p2d0->p10->k10, &kLocal8);
	unsigned __int64 v0 = kLocal8.u0;
	Type7_0* v1 = r0->p0;
	if (v0)
	{
	Scaleform_RefCountImpl_Release(v0);
	}
	if (v1)
	{
	GFx_LogBase_LogWarning(&v1->k18, DAT_142f10038);
	}
}
}   // namespace f4m_142402080

// @f4 0x1424020d0
// Scaleform::GFx::AS3::Classes::fl_external::ExternalInterface::objectIDGet   as3_obj_external_externalinterface.cpp:94
namespace f4m_1424020e0 {
void Scaleform_RefCountImpl_Release(void* object);   // Scaleform::RefCountVImpl::Release

namespace Scaleform {

template <class T> class Ptr
{
public:
    Ptr() : pObject(0) {}
    ~Ptr() { if (pObject) Scaleform_RefCountImpl_Release(pObject); }
    T* GetPtr() const { return pObject; }
    T* pObject;
};

namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release() { if (--RefCount == 0) ReleaseNode(); }
    char pad00[0x18];
    int RefCount;       // 0x18
};

class ASConstString { };
class ASString : public ASConstString
{
public:
    ASString& operator=(const ASString& src)
    {
        src.pNode->AddRef();
        pNode->Release();
        pNode = src.pNode;
        return *this;
    }
    ASStringNode* pNode;
};

class LogState;
template <class T> class LogBase
{
public:
    void LogWarning(const char* fmt, ...) const;
};
struct LogStateHeader { void* vptr; char pad08[0x10]; };
class LogState : public LogStateHeader, public LogBase<LogState>
{
};

class StateBag
{
public:
    Ptr<LogState> GetLogState() const;
};

struct LogOwner { char pad00[0x10]; StateBag bag; };
struct LogHolder { char pad00[0x10]; LogOwner* pOwner; };
struct StrHolder { char pad00[0x10]; ASStringNode* pEmpty; };
struct Root
{
    char pad00[0x10];
    StrHolder* pStrings;        // 0x10
    char pad18[0x2d0 - 0x18];
    LogHolder* pLog;            // 0x2d0
};
struct VMBase { char pad00[0x80]; Root* pRoot; };

namespace AS3 {
class Class { public: virtual void v0(); char pad08[0x20]; VMBase* pVM; };

namespace Classes { namespace fl_external {

class ExternalInterface : public Class
{
public:
    void objectIDGet(ASString& result);
};

}}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace Classes { namespace fl_external {

// src: PC_PDB_2019 0x1424020e0
void ExternalInterface::objectIDGet(ASString& result)
{
    ASStringNode* empty = pVM->pRoot->pStrings->pEmpty;
    empty->AddRef();
    result.pNode->Release();
    result.pNode = empty;
    LogState* pLog = pVM->pRoot->pLog->pOwner->bag.GetLogState().GetPtr();
    if (pLog)
        pLog->LogWarning("ExternalInterface::objectID is not supported.");
}

}}}}}
}   // namespace f4m_1424020e0

// @f4 0x142b36620
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_hash.h:1209
namespace f4m_142b36630 {
struct Matrix3x4
{
    float rows[3][4];
};

extern Matrix3x4 Render_Matrix3x4_Identity;

// src: reasoned name, twin of 0x142b212d0 (zeroes a 3x4 float matrix and sets its diagonal to 1)
void InitIdentityMatrix142b36630()
{
    memset(&Render_Matrix3x4_Identity, 0, sizeof(Render_Matrix3x4_Identity));
    Render_Matrix3x4_Identity.rows[0][0] = 1.0f;
    Render_Matrix3x4_Identity.rows[1][1] = 1.0f;
    Render_Matrix3x4_Identity.rows[2][2] = 1.0f;
}
}   // namespace f4m_142b36630

// @f4 0x142b36660
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext,3,Scaleform::GFx::AS3::Value const >::Method''   as3_obj_external_extensioncontext.cpp:41
namespace f4m_142b36670 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_external_ExtensionContext_dispose();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_2)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method()
{
	AS3_ThunkFunc0_Method_2 = &MemberOwner::fl_external_ExtensionContext_dispose;
}
}   // namespace f4m_142b36670

// @f4 0x142b36690
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext,0,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object> >::Metho   as3_obj_external_extensioncontext.cpp:38
namespace f4m_142b366a0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_external_ExtensionContext_actionScriptDataGet();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_2()
{
	AS3_ThunkFunc0_Method = &MemberOwner::fl_external_ExtensionContext_actionScriptDataGet;
}
}   // namespace f4m_142b366a0

// @f4 0x142b366c0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_external::ExternalInterface,1,bool>::Method''   as3_obj_external_externalinterface.cpp:214
namespace f4m_142b366d0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_external_ExternalInterface_marshallExceptionsGet();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_4)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_3()
{
	AS3_ThunkFunc0_Method_4 = &MemberOwner::fl_external_ExternalInterface_marshallExceptionsGet;
}
}   // namespace f4m_142b366d0

// @f4 0x142b366f0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_external::ExternalInterface,3,Scaleform::GFx::ASString>::Method''   as3_obj_external_externalinterface.cpp:216
namespace f4m_142b36700 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_external_ExternalInterface_objectIDGet();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_5)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_4()
{
	AS3_ThunkFunc0_Method_5 = &MemberOwner::fl_external_ExternalInterface_objectIDGet;
}
}   // namespace f4m_142b36700

// @f4 0x142b36720
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_external::ExternalInterface,0,bool>::Method''   as3_obj_external_externalinterface.cpp:213
namespace f4m_142b36730 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_external_ExternalInterface_availableGet();
};

extern void (MemberOwner::*AS3_ThunkFunc0_Method_3)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_5()
{
	AS3_ThunkFunc0_Method_3 = &MemberOwner::fl_external_ExternalInterface_availableGet;
}
}   // namespace f4m_142b36730

// @f4 0x142b36750
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Classes::fl_external::ExtensionContext,1,Scaleform::GFx::ASString,Scaleform::GFx::ASString const &>::Method''   as3_obj_external_extensioncontext.cpp:280
namespace f4m_142b36760 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_external_ExtensionContext_getExtensionDirectory();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_2)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_6()
{
	AS3_ThunkFunc1_Method_2 = &MemberOwner::fl_external_ExtensionContext_getExtensionDirectory;
}
}   // namespace f4m_142b36760

// @f4 0x142b36780
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext,1,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::AS3::Value const &>::Method'   as3_obj_external_extensioncontext.cpp:39
namespace f4m_142b36790 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_external_ExtensionContext_actionScriptDataSet();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method_3)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_7()
{
	AS3_ThunkFunc1_Method_3 = &MemberOwner::fl_external_ExtensionContext_actionScriptDataSet;
}
}   // namespace f4m_142b36790

// @f4 0x142b367b0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Classes::fl_external::ExternalInterface,2,Scaleform::GFx::AS3::Value const ,bool>::Method''   as3_obj_external_externalinterface.cpp:215
namespace f4m_142b367c0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_external_ExternalInterface_marshallExceptionsSet();
};

extern void (MemberOwner::*AS3_ThunkFunc1_Method)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_8()
{
	AS3_ThunkFunc1_Method = &MemberOwner::fl_external_ExternalInterface_marshallExceptionsSet;
}
}   // namespace f4m_142b367c0

// @f4 0x142b367e0
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Classes::fl_external::ExtensionContext,0,Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_external::Extension   as3_obj_external_extensioncontext.cpp:279
namespace f4m_142b367f0 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_external_ExtensionContext_createExtensionContext();
};

extern void (MemberOwner::*AS3_ThunkFunc2_Method_3)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_9()
{
	AS3_ThunkFunc2_Method_3 = &MemberOwner::fl_external_ExtensionContext_createExtensionContext;
}
}   // namespace f4m_142b367f0

// @f4 0x142b36810
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext,2,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::M   as3_obj_external_extensioncontext.cpp:40
namespace f4m_142b36820 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_external_ExtensionContext_call();
};

extern void (MemberOwner::*AS3_ThunkFunc2_Method)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_10()
{
	AS3_ThunkFunc2_Method = &MemberOwner::fl_external_ExtensionContext_call;
}
}   // namespace f4m_142b36820

// @f4 0x142b36840
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Classes::fl_external::ExternalInterface,4,Scaleform::GFx::AS3::Value const ,Scaleform::GFx::ASString const &,Scaleform::G   as3_obj_external_externalinterface.cpp:217
namespace f4m_142b36850 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_external_ExternalInterface_addCallback();
};

extern void (MemberOwner::*AS3_ThunkFunc2_Method_4)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_11()
{
	AS3_ThunkFunc2_Method_4 = &MemberOwner::fl_external_ExternalInterface_addCallback;
}
}   // namespace f4m_142b36850

// @f4 0x142b36870
// `dynamic initializer for 'Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Classes::fl_external::ExternalInterface,5,Scaleform::GFx::AS3::Value,unsigned int,Scaleform::GFx::AS3::Value const *>::Me   as3_obj_external_externalinterface.cpp:218
namespace f4m_142b36880 {
struct MemberOwnerBase0 {};
struct MemberOwnerBase1 {};

// Two bases make a pointer to member of this class the 16-byte {function, this adjustment} pair.
class MemberOwner : public MemberOwnerBase0, public MemberOwnerBase1
{
public:
	void fl_external_ExternalInterface_call();
};

extern void (MemberOwner::*AS3_ThunkFunc2_Method_2)();

// Dynamic initialiser: stores a member function pointer into its global.
void init_Method_12()
{
	AS3_ThunkFunc2_Method_2 = &MemberOwner::fl_external_ExternalInterface_call;
}
}   // namespace f4m_142b36880
